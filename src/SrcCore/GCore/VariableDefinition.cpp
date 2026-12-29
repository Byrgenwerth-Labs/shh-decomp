// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include "VariableDefinition.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdAssert.h"
#include "StdMem_Helper.h"
// GLOBAL: SHH 0x118e3c20
const char* s_varTypeNames[] =
{
	"Bool", "Int", "Float", "String", "InstanceID", "InstancePtr"
};






















TVariableDefinition::TVariableDefinition() // FUNCTION: SHH 0x10253070 // FUNCTION: SHH360 0x823471e0
	: m_eType(VARTYPE_INVALID), m_bGlobal(true), m_nValue(0)
{}









void TVariableDefinition::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102530f0 // FUNCTION: SHH360 0x82347ac0
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("Type", typeName);

	if (f.XML_IsReading())
		m_eType = VarTypeNameToEnum(*typeName);


	f.XML_Attr("Global", m_bGlobal);

	switch (m_eType)
	{
	case VARTYPE_Bool:
		f.XML_Attr("Value", m_bValue);
		break;


	case VARTYPE_Int:
	case VARTYPE_InstanceID:
		f.XML_Attr("Value", m_nValue);
		break;


	case VARTYPE_Float:
		f.XML_Attr("Value", m_fValue);
		break;


	case VARTYPE_String:
		f.XML_Attr("Value", m_sValue);
		break;



	case VARTYPE_InstancePtr:
		m_pObjectValue = 0;
		break;


	case VARTYPE_INVALID:
		ASSERTMSG(0, TErrorString("Invalid variable type: \"%s\" for variable \"%s\".", *typeName, m_name.ToCharPtr()));
		break;
	}
}









bool TVariableDefinition::IsValid() const // FUNCTION: SHH 0x102532d0 // FUNCTION: SHH360 0x82347238
{
	if (m_name.ToUlong() == 0)
		return false;

	if (m_eType == VARTYPE_INVALID)
		return false;
	return true;

}









EVariableType TVariableDefinition::VarTypeNameToEnum(const char* pName) // FUNCTION: SHH 0x10253330 // FUNCTION: SHH360 0x82347270
{
	for (unsigned int i = 0; i < VARTYPE_COUNT; ++i)
	{
		if (StrICmp(s_varTypeNames[i], pName) == 0)
			return static_cast<EVariableType>(i);
	}

	return VARTYPE_INVALID;
}

const char* TVariableDefinition::VarTypeEnumToName(EVariableType eType) // FUNCTION: SHH 0x10253380 // FUNCTION: SHH360 0x823472c8
{
	for (unsigned int i = 0; i < VARTYPE_COUNT; ++i)
	{
		if (i == eType)
			return s_varTypeNames[i];
	}

	return "";
}
// FUNCTION: SHH 0x10253600 ??$XML_Attr@M@TXMLPropertyFormatter@@QAE_NPBDAAM@Z // FUNCTION: SHH360 0x823478d0
template bool TXMLPropertyFormatter::XML_Attr<float>(char const*, float&);
// FUNCTION: SHH 0x10253780 ??$XML_Attr@H@TXMLPropertyFormatter@@QAE_NPBDAAH@Z // FUNCTION: SHH360 0x823479c8
template bool TXMLPropertyFormatter::XML_Attr<int>(char const*, int&);
// FUNCTION: SHH 0x10253900 ??$XML_Attr@M@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAM@Z // FUNCTION: SHH360 0x823474c8
template bool TXMLPropertyTextStreamReader::XML_Attr<float>(TXMLPropertyFormatter&, char const*, float&);
// FUNCTION: SHH 0x102539a0 ??$XML_Attr@H@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAH@Z // FUNCTION: SHH360 0x823475a8
template bool TXMLPropertyTextStreamReader::XML_Attr<int>(TXMLPropertyFormatter&, char const*, int&);
// FUNCTION: SHH 0x10253a50 ??$GetIntValue@H@@YAXAAHABUTString@@@Z // Needs the GetIntValue template declaration and definition. // FUNCTION: SHH360 0x82347438
// FUNCTION: SHH 0x10253ae0 ??$SerializeAttribute@M@TXMLPropNodeLink@@QAEXPBDABM@Z // Needs the XML node attribute serialization template. // FUNCTION: SHH360 0x82347628
// FUNCTION: SHH 0x10253c90 ??$SerializeAttribute@H@TXMLPropNodeLink@@QAEXPBDABH@Z // Needs the XML node attribute serialization template. // FUNCTION: SHH360 0x82347728

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x823470e8 ?ToUlong@TIDString@@QBA_KXZ
// FUNCTION: SHH360 0x823471d0 ?XML_SerializationDelegate@@YAXAAUTString@@H@Z
// FUNCTION: SHH360 0x82347300 ??$XML_Attr@M@TXMLPropertyBinaryStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAM@Z
// FUNCTION: SHH360 0x82347338 ??$XML_Attr@M@TXMLPropertyBinaryStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAM@Z
// FUNCTION: SHH360 0x82347370 ??$XML_Attr@H@TXMLPropertyBinaryStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAH@Z
// FUNCTION: SHH360 0x823473a8 ??$XML_Attr@H@TXMLPropertyBinaryStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAH@Z
// FUNCTION: SHH360 0x823473e0 ??$DeserializeAttribute@M@TXMLPropNodeLink@@QBA_NPBDAAM@Z
// FUNCTION: SHH360 0x82347540 ?XML_DeserializationDelegate@@YAXAAHABUTString@@@Z
// FUNCTION: SHH360 0x82347548 ??$DeserializeAttribute@H@TXMLPropNodeLink@@QBA_NPBDAAH@Z
// FUNCTION: SHH360 0x82347820 ??$XML_Attr@M@TXMLPropertyTextStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAM@Z
// FUNCTION: SHH360 0x82347878 ??$XML_Attr@H@TXMLPropertyTextStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAH@Z
// FUNCTION: SHH360 0x82347100 static ValidateName
