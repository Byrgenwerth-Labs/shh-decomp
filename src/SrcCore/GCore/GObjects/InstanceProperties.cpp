// include-x360: c:\slayer\main\slayer\standard
// cwd-x360: SrcCore\GCore
// include-x360: ..\..
// include: c:\slayer\PC\Slayer\standard
// include: c:\slayer\pc
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "InstanceProperties.h"
#include <TXMLPropertyFormatter.hpp>
#else
#include "InstanceProperties.h"
#include <slayer/standard/TXMLPropertyFormatter.hpp>
#endif
#include "TProperty.h"
#include "InstanceManager.h"
namespace InstanceTemplates {
TXMLPropertyFormatter* TXMLPropertyTemplate::m_formatter; // GLOBAL: SHH 0x11a93294
void TXMLPropertyTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102b1100 // FUNCTION: SHH360 0x82391990
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("Inherits", m_inherits);
	m_formatter = &f;
	m_instance->XML_Serialize(*this);
	m_formatter = 0;
}
void TXMLPropertyTemplate::SetData(void* const dataPtr) const // FUNCTION: SHH 0x102b1170 // FUNCTION: SHH360 0x82390a70
{
	if (m_parent)
		m_parent->SetData(dataPtr);
	for (int i = 0; i < m_props.Length(); ++i)
		m_props[i]->SetData(dataPtr);
}
void TXMLPropertyTemplate::SetDefault(void* const dataPtr, void* const defaultPtr) const // FUNCTION: SHH 0x102b11f0 // FUNCTION: SHH360 0x82390b48
{
	if (m_parent)
		m_parent->SetDefault(dataPtr, defaultPtr);
	for (int i = 0; i < m_props.Length(); ++i)
		m_props[i]->SetDefault(dataPtr, defaultPtr);
}
bool TXMLPropertyTemplate::IsDefaultProperty(const TProperty* prop, void* const dataPtr) const // FUNCTION: SHH 0x102b1270 // FUNCTION: SHH360 0x82390c28
{
	short offset = prop->offset;
	for (int i = 0; i < m_props.Length(); ++i)
		if (m_props[i]->GetOffset() == offset)
			return m_props[i]->IsEqual(dataPtr);
	return false;
}
void TXMLPropertyTemplateContainer::SetDefaults(void* const dataPtr, void* const defaultPtr) const // FUNCTION: SHH 0x102b1310 // FUNCTION: SHH360 0x82390d68
{
	for (int i = 0; i < m_templates.Length(); ++i)
		m_templates.At(i).SetDefault(dataPtr, defaultPtr);
}
void TXMLPropertyTemplateContainer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102b1370 // FUNCTION: SHH360 0x823927d0
{
	f.XML_ElementList("Template", m_templates, TXMLPropertyTemplate(m_instance));
}
void TXMLPropertyTemplateContainer::XML_PostSerialize() // FUNCTION: SHH 0x102b1450 // FUNCTION: SHH360 0x82390e28
{
	TScriptDef* scriptDef = m_instance->GetScriptDef();
	for (int i = 0; i < m_templates.Length(); ++i)
	{
		TXMLPropertyTemplate& t = m_templates[i];
		if (!t.GetParentName().IsEmpty() && t.GetParentName() != t.GetName())
		{
			ASSERTMSG(t.GetParentName() != t.GetName(), TString("Template %s inherits from itself!", t.GetParentName().ToString()));
			for (TScriptDef* parentScript = scriptDef; parentScript; parentScript = parentScript->m_pScriptDefParent)
			{
				const TXMLPropertyTemplate* p = parentScript->GetPropertyTemplateContainer().FindTemplate(t.GetParentName());
				if (p)
				{
					t.SetParent(p);
					break;
				}
			}
		}
	}
}
}
#ifdef _XBOX
#include <StdDynArray.hpp>
#else
#include <slayer/standard/StdDynArray.hpp>
#endif

// FUNCTION: SHH 0x102b1ba0 ??0?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAE@XZ // FUNCTION: SHH360 0x82390468
// FUNCTION: SHH 0x102b1c20 ??1?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAE@XZ // FUNCTION: SHH360 0x82391058
// FUNCTION: SHH 0x102b1d10 ?OnHeapSwitch@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAEXXZ // FUNCTION: SHH360 0x823904c0
// FUNCTION: SHH 0x102b1d50 ?OnHeapReset@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAEXXZ // FUNCTION: SHH360 0x823910d0
// FUNCTION: SHH 0x102b2030 ?At@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QBEABQAUTXMLPropertyBase@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x82390510
// FUNCTION: SHH 0x102b2120 ?At@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEAAUTXMLPropertyTemplate@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x823905b8
// FUNCTION: SHH 0x102b2210 ?At@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QBEABUTXMLPropertyTemplate@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x82390640
// FUNCTION: SHH 0x102b26e0 ?SetLength@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXHABUTXMLPropertyTemplate@InstanceTemplates@@@Z // FUNCTION: SHH360 0x823922a0
// FUNCTION: SHH 0x102b2820 ?Add@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEHABUTXMLPropertyTemplate@InstanceTemplates@@@Z // FUNCTION: SHH360 0x82392360
// FUNCTION: SHH 0x102b2b30 ?Erase@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXPAUTXMLPropertyTemplate@InstanceTemplates@@0@Z // FUNCTION: SHH360 0x82391a70
// FUNCTION: SHH 0x102b2ce0 ?SetAllocLength@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXH@Z // FUNCTION: SHH360 0x82392050
// FUNCTION: SHH 0x102b2e40 ?Expand@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@AAEXH@Z // FUNCTION: SHH360 0x82392168
// FUNCTION: SHH 0x102b2ee0 ?MoveToNewBuffer@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@AAEXXZ // FUNCTION: SHH360 0x82392210
// FUNCTION: SHH 0x102b2f60 ??0?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82391758
// FUNCTION: SHH 0x102b30b0 ?Allocate@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@CAPAUTXMLPropertyTemplate@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x823906e0
// FUNCTION: SHH 0x102b3400 ?Reset@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXXZ // FUNCTION: SHH360 0x823907c8
// FUNCTION: SHH 0x102b34b0 ?Add@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEHABQAUTXMLPropertyBase@InstanceTemplates@@@Z // FUNCTION: SHH360 0x82391500
// FUNCTION: SHH 0x102b3610 ?Erase@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXPAPAUTXMLPropertyBase@InstanceTemplates@@0@Z // FUNCTION: SHH360 0x82390830
// FUNCTION: SHH 0x102b36f0 ??$Add@PBQAUTXMLPropertyBase@InstanceTemplates@@@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXPBQAUTXMLPropertyBase@InstanceTemplates@@0@Z // FUNCTION: SHH360 0x823915e0
// FUNCTION: SHH 0x102b3730 ?SetAllocLength@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXH@Z // FUNCTION: SHH360 0x82391188
// FUNCTION: SHH 0x102b38e0 ?Expand@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@AAEXH@Z // FUNCTION: SHH360 0x823912a0
// FUNCTION: SHH 0x102b3980 ?MoveToNewBuffer@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@AAEXXZ // FUNCTION: SHH360 0x82391348
// FUNCTION: SHH 0x102b3a30 ?Allocate@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@CAPAPAUTXMLPropertyBase@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x82390738

template TArray<InstanceTemplates::TXMLPropertyBase*>::TArray();
template TArray<InstanceTemplates::TXMLPropertyBase*>::~TArray();
template void TArray<InstanceTemplates::TXMLPropertyBase*>::OnHeapSwitch();
template void TArray<InstanceTemplates::TXMLPropertyBase*>::OnHeapReset();
template InstanceTemplates::TXMLPropertyBase* const& TArray<InstanceTemplates::TXMLPropertyBase*>::At(int)const ;
template InstanceTemplates::TXMLPropertyTemplate& TArray<InstanceTemplates::TXMLPropertyTemplate>::At(int);
template InstanceTemplates::TXMLPropertyTemplate const& TArray<InstanceTemplates::TXMLPropertyTemplate>::At(int)const ;
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::SetLength(int, InstanceTemplates::TXMLPropertyTemplate const&);
template int TArray<InstanceTemplates::TXMLPropertyTemplate>::Add(InstanceTemplates::TXMLPropertyTemplate const&);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Erase(InstanceTemplates::TXMLPropertyTemplate*, InstanceTemplates::TXMLPropertyTemplate*);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::SetAllocLength(int);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Expand(int);
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::MoveToNewBuffer();
template TArray<InstanceTemplates::TXMLPropertyBase*>::TArray(TArray<InstanceTemplates::TXMLPropertyBase*> const&);
template InstanceTemplates::TXMLPropertyTemplate* TArray<InstanceTemplates::TXMLPropertyTemplate>::Allocate(int);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Reset();
template int TArray<InstanceTemplates::TXMLPropertyBase*>::Add(InstanceTemplates::TXMLPropertyBase* const&);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Erase(InstanceTemplates::TXMLPropertyBase**, InstanceTemplates::TXMLPropertyBase**);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Add<InstanceTemplates::TXMLPropertyBase* const*>(InstanceTemplates::TXMLPropertyBase* const*, InstanceTemplates::TXMLPropertyBase* const*);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::SetAllocLength(int);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Expand(int);
template void TArray<InstanceTemplates::TXMLPropertyBase*>::MoveToNewBuffer();
template InstanceTemplates::TXMLPropertyBase** TArray<InstanceTemplates::TXMLPropertyBase*>::Allocate(int);
// FUNCTION: SHH 0x102b1ff0 ??_E?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82391138
// FUNCTION: SHH 0x102b3370 ?Add@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823916c0
template void TArray<InstanceTemplates::TXMLPropertyBase*>::Add(TArray<InstanceTemplates::TXMLPropertyBase*> const&);
// FUNCTION: SHH 0x102b3290 ??4?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823917c8
template TArray<InstanceTemplates::TXMLPropertyBase*>& TArray<InstanceTemplates::TXMLPropertyBase*>::operator=(TArray<InstanceTemplates::TXMLPropertyBase*> const&);

// FUNCTION: SHH 0x102b1a90 ??1TXMLPropertyTemplate@InstanceTemplates@@QAE@XZ // FUNCTION: SHH360 0x82391440
// FUNCTION: SHH 0x102b2a60 ??0TXMLPropertyTemplate@InstanceTemplates@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82391858
// FUNCTION: SHH 0x102b2c40 ??_GTXMLPropertyTemplate@InstanceTemplates@@QAEPAXI@Z // FUNCTION: SHH360 0x82391480
// FUNCTION: SHH 0x102b3030 ??4TXMLPropertyTemplate@InstanceTemplates@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82391908
// FUNCTION: SHH 0x102b3100 ??$UninitializedCopy@PAUTXMLPropertyTemplate@InstanceTemplates@@PAU12@@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@00@Z // FUNCTION: SHH360 0x82391fd0
// FUNCTION: SHH 0x102b31c0 ??$Move@PAUTXMLPropertyTemplate@InstanceTemplates@@PAU12@@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@00@Z // FUNCTION: SHH360 0x82392020
// FUNCTION: SHH 0x102b1e10 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x82392720
// FUNCTION: SHH 0x102b2300 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x82392440
// FUNCTION: SHH 0x102b2440 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x823925c8
// FUNCTION: SHH 0x102b2510 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z // FUNCTION: SHH360 0x82391c68
// FUNCTION: SHH 0x102b1780 static ValidateName // FUNCTION: SHH360 0x82390370 static ValidateName
#include "XMLDataLoader.hpp"

// FUNCTION: SHH360 0x82390440 ?GetOffset@TXMLPropertyBase@InstanceTemplates@@QBAFXZ
// FUNCTION: SHH360 0x82390448 ?GetName@TXMLPropertyTemplate@InstanceTemplates@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x82390450 ?GetParentName@TXMLPropertyTemplate@InstanceTemplates@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x82390458 ?SetParent@TXMLPropertyTemplate@InstanceTemplates@@QAAXPBU12@@Z
// FUNCTION: SHH360 0x82390460 ?GetPropertyTemplateContainer@TScriptDef@@QAAAAUTXMLPropertyTemplateContainer@InstanceTemplates@@XZ
// FUNCTION: SHH360 0x823904e0 ?Length@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QBAHXZ
// FUNCTION: SHH360 0x823904e8 ?Length@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QBAHXZ
// FUNCTION: SHH360 0x823904f0 ?Begin@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAAPAPAUTXMLPropertyBase@InstanceTemplates@@XZ
// FUNCTION: SHH360 0x823904f8 ?End@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAAPAPAUTXMLPropertyBase@InstanceTemplates@@XZ
// FUNCTION: SHH360 0x82390598 ?Begin@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAAPAUTXMLPropertyTemplate@InstanceTemplates@@XZ
// FUNCTION: SHH360 0x823905a0 ?End@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAAPAUTXMLPropertyTemplate@InstanceTemplates@@XZ
// FUNCTION: SHH360 0x823906c8 ??$DestroyOpt@PAPAUTXMLPropertyBase@InstanceTemplates@@@detail@opt@@YAXPAPAUTXMLPropertyBase@InstanceTemplates@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823906d0 ?IsPtrType@?$type_utils@UTXMLPropertyTemplate@InstanceTemplates@@@@SA_NXZ
// FUNCTION: SHH360 0x823906d8 ?IsInGlobalHeap@?$type_utils@UTXMLPropertyTemplate@InstanceTemplates@@@@SA_NABUTXMLPropertyTemplate@InstanceTemplates@@@Z
// FUNCTION: SHH360 0x82390708 ?Begin@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QBAPBQAUTXMLPropertyBase@InstanceTemplates@@XZ
// FUNCTION: SHH360 0x82390710 ?End@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QBAPBQAUTXMLPropertyBase@InstanceTemplates@@XZ
// FUNCTION: SHH360 0x82390728 ?IsPtrType@?$type_utils@PAUTXMLPropertyBase@InstanceTemplates@@@@SA_NXZ
// FUNCTION: SHH360 0x82390730 ?IsInGlobalHeap@?$type_utils@PAUTXMLPropertyBase@InstanceTemplates@@@@SA_NPBUTXMLPropertyBase@InstanceTemplates@@@Z
// FUNCTION: SHH360 0x82390760 ??$UninitializedCopyOpt@PAPAUTXMLPropertyBase@InstanceTemplates@@PAPAU12@@detail@opt@@YAXPAPAUTXMLPropertyBase@InstanceTemplates@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82390788 ??$MoveOpt@PAUTXMLPropertyBase@InstanceTemplates@@@detail@opt@@YAXPAPAUTXMLPropertyBase@InstanceTemplates@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823907a8 ??A?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QBAABQAUTXMLPropertyBase@InstanceTemplates@@H@Z
// FUNCTION: SHH360 0x823907b0 ??A?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAAAAUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH360 0x823907b8 ??A?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QBAABUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH360 0x823907c0 ??$Destroy@PAPAUTXMLPropertyBase@InstanceTemplates@@@opt@@YAXPAPAUTXMLPropertyBase@InstanceTemplates@@0@Z
// FUNCTION: SHH360 0x823908d8 ??$UninitializedCopy@PAPAUTXMLPropertyBase@InstanceTemplates@@PAPAU12@@opt@@YAXPAPAUTXMLPropertyBase@InstanceTemplates@@00@Z
// FUNCTION: SHH360 0x82390900 ??$Move@PAPAUTXMLPropertyBase@InstanceTemplates@@PAPAU12@@opt@@YAXPAPAUTXMLPropertyBase@InstanceTemplates@@00@Z
// FUNCTION: SHH360 0x823913d8 ??0TXMLPropertyTemplate@InstanceTemplates@@QAA@PAUIInstance@@@Z
// FUNCTION: SHH360 0x823914e8 ?Reserve@?$TArray@PAUTXMLPropertyBase@InstanceTemplates@@@@QAAXH@Z
// FUNCTION: SHH360 0x82391620 ??$DestroyOpt@PAUTXMLPropertyTemplate@InstanceTemplates@@@detail@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82391728 ??$Destroy@PAUTXMLPropertyTemplate@InstanceTemplates@@@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@0@Z
// FUNCTION: SHH360 0x82391978 ??$placement_new@UTXMLPropertyTemplate@InstanceTemplates@@U12@@@YAPAUTXMLPropertyTemplate@InstanceTemplates@@PAXABU01@@Z
// FUNCTION: SHH360 0x82391a00 ??$XML_SerializationDelegate@UTXMLPropertyTemplate@InstanceTemplates@@@@YAXAAUTXMLPropertyTemplate@InstanceTemplates@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82391b60 ??$UninitializedCopyOpt@PAUTXMLPropertyTemplate@InstanceTemplates@@PAU12@@detail@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82391bb0 ??$MoveOpt@PAUTXMLPropertyTemplate@InstanceTemplates@@PAU12@@detail@opt@@YAXPAUTXMLPropertyTemplate@InstanceTemplates@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82391ea8 ??$XML_ElementList@UTXMLPropertyTemplate@InstanceTemplates@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@ABUTXMLPropertyTemplate@InstanceTemplates@@H@Z
// FUNCTION: SHH360 0x82392348 ?Reserve@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAAXH@Z
