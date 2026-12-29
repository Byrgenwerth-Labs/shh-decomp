#include "IMessenger.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "TInstRenderData.h"









INSTANCE_IMPLEMENT(IMessenger, IEntity) // FUNCTION: SHH 0x103723e0 // FUNCTION: SHH 0x103723f0 // FUNCTION: SHH 0x10372400 // FUNCTION: SHH 0x10372410 // FUNCTION: SHH 0x10372420 // FUNCTION: SHH360 0x824196e0 // FUNCTION: SHH360 0x824196f0 // FUNCTION: SHH360 0x82419700 // FUNCTION: SHH360 0x82419708 // FUNCTION: SHH360 0x82419718


IMessenger::IMessenger() // FUNCTION: SHH 0x10372460 // FUNCTION: SHH360 0x82419fc8
{
#ifndef _XBOX
	m_dMessageTags.Add("None");
#endif


}


IMessenger::~IMessenger() // FUNCTION: SHH 0x10372530 // FUNCTION: SHH360 0x8241a168
{
}

#ifndef _XBOX
void IMessenger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x103725c0
{
	Parent::SlayEd_QueryDrawInfo(dList);
	m_dMessageTags.Clear();
	for (int i = m_dReceivers.Length() - 1; i >= 0; i--)
	{
		IObject* pObject = m_dReceivers[i];
		if (!pObject)
		{
			m_dReceivers.Remove(i);
			continue;
		}
		dList.Add(new TInstRenderDataLink(this, pObject, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
		TArray<TString> dMessages;
		pObject->QueryMessages(dMessages);
		for (int n = 0; n < dMessages.Length(); n++)
		{
			if (!m_dMessageTags.Contains(dMessages[n]))
				m_dMessageTags.Add(dMessages.At(n));
		}
	}
	if (m_dMessageTags.IsEmpty())
		m_dMessageTags.Add("None");
	dList.Add(new TInstRenderDataSprite("messenger", 32.0f));
}
#endif





























































void IMessenger::Prop_Serialize() // FUNCTION: SHH 0x103729f0 // The property serializer differs in setup and property registrations. // FUNCTION: SHH360 0x8241a330
{
	IObject::Prop_Serialize();


	TProperty* pProperty = GetClassScriptDef()->Prop_AddStr("Editable Message", m_EditableMessage, 0);
	pProperty->SetHelpText("If set this property will take precedence over \"Message Tag\".");

#ifdef _XBOX
	GetClassScriptDef()->Prop_AddStr("Message Tag", m_tag, 0);
#else
	GetClassScriptDef()->Prop_AddDataDrpStr("Message Tag", m_tag, 0, m_dMessageTags);
#endif


	GetClassScriptDef()->Prop_AddInstPtrList("Receivers", m_dReceivers, 16, 0)->nSlayEdPropType = 2;






}


bool IMessenger::Init() // FUNCTION: SHH 0x10372aa0 // FUNCTION: SHH360 0x82419748
{
	if (!IEntity::Init()) return false;
	if (!m_EditableMessage.IsEmpty())
		m_tag = m_EditableMessage;
	return true;



}


void IMessenger::Trigger() // FUNCTION: SHH 0x10372b20 // FUNCTION: SHH360 0x82419d00
{
	TTriggerMessageBoolean msg(TIDString(m_tag), true);
	if (m_dReceivers.Length() <= 0)
	{
		IObject* pObject = m_pPreviousTrigger; // NOTE: Retail resolves the previous trigger before resolving it again for dispatch.
		if (m_pPreviousTrigger)
			m_pPreviousTrigger->ReceiveMessage(&msg);
	}
	else
	{
		for (int i = 0; i < m_dReceivers.Length(); i++)
		{
			m_dReceivers[i]->ReceiveMessage(&msg);
		}
	}
}


void IMessenger::UnTrigger() // FUNCTION: SHH 0x10372c90 // FUNCTION: SHH360 0x82419e68
{
	TTriggerMessageBoolean msg(TIDString(m_tag), false);
	if (m_dReceivers.Length() <= 0)
	{
		IObject* pObject = m_pPreviousTrigger; // NOTE: Retail resolves the previous trigger before resolving it again for dispatch.
		if (m_pPreviousTrigger)
			m_pPreviousTrigger->ReceiveMessage(&msg);
	}
	else
	{
		for (int i = 0; i < m_dReceivers.Length(); i++)
		{
			m_dReceivers[i]->ReceiveMessage(&msg);
		}
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x103731b0 ??_GIMessenger@@UAEPAXI@Z // FUNCTION: SHH360 0x8241a2b8
// FUNCTION: SHH 0x10373310 ??_ETTriggerMessage@@UAEPAXI@Z // FUNCTION: SHH360 0x82419a98
// FUNCTION: SHH 0x10373490 ??_ETTriggerMessageBoolean@@UAEPAXI@Z // FUNCTION: SHH360 0x82419c30
// FUNCTION: SHH 0x10373510 ??1TTriggerMessageBoolean@@UAE@XZ // FUNCTION: SHH360 0x82419698
// FUNCTION: SHH 0x103738c0 ??_G?$TScriptDefTemplate@UIMessenger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82419908
// FUNCTION: SHH 0x10373570 ?CreateInstance@?$TScriptDefTemplate@UIMessenger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82419830
template IInstance* TScriptDefTemplate<IMessenger>::CreateInstance();
// FUNCTION: SHH 0x103736f0 ?GetTypeInfo@?$TScriptDefTemplate@UIMessenger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82419cc8
template TTypeInfoPrim TScriptDefTemplate<IMessenger>::GetTypeInfo();
// FUNCTION: SHH 0x10373720 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMessenger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8241a1c0
template IInstance* TScriptDefTemplate<IMessenger>::CreateDefaultInstance();

// FUNCTION: SHH360 0x824195a8 ??0TTriggerMessage@@QAA@ABUTIDString@@@Z
// FUNCTION: SHH360 0x824195d8 ?GetRTTIName@TTriggerMessage@@SAPBDXZ
// FUNCTION: SHH360 0x824195f8 ??1TTriggerMessage@@UAA@XZ
// FUNCTION: SHH360 0x82419638 ??0TTriggerMessageBoolean@@QAA@ABUTIDString@@_N@Z
// FUNCTION: SHH360 0x82419678 ?GetRTTIName@TTriggerMessageBoolean@@SAPBDXZ
// FUNCTION: SHH360 0x824196d8 ??1?$TScriptDefTemplate@UIMessenger@@@@UAA@XZ
// FUNCTION: SHH360 0x824197d8 ??0?$TScriptDefTemplate@UIMessenger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82419820 ?GetRTTIName@IMessenger@@SAPBDXZ
// FUNCTION: SHH360 0x82419958 ?GetRTTI@TTriggerMessage@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82419af8 ?GetRTTI@TTriggerMessageBoolean@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82419c90 ?GetRTTI@IMessenger@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x8318f798 static ??__E__s_IMessengerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de720 static ??__F__s_IMessengerScriptDef@@YAXXZ
