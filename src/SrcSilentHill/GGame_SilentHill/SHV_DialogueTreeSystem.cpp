#include "SHV_DialogueTreeSystem.h"
#include "GO.h"
#include "DialogueEngine.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "ICameraControl.h"
#include "TCharacterHeadTracker.h"
#include "../../SrcCore/GMesh/GMAnimMesh.h"
#include "SHV_ICharacterSilentHill.h"
#include "XMLDataLoader.h"
// The PDB records each trigger factory branch on one line. The macro name is unrecorded.
#define DESERIALIZE_DIALOGUE_TRIGGER(TriggerType) \
	if (StrICmp(name, TriggerType::XML_GetName()) == 0) \
	{ \
		TriggerType* pTrigger = new TriggerType; \
		pTrigger->XML_Serialize(f); \
		return pTrigger; \
	}
#include "SHV_Swarm.h"
#include "../../SrcCore/GCore/GObjects/XMLSpecialFXManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "../../SrcCore/GCore/VariableDefinition.h"
// GLOBAL: SHH 0x118f8538
const char* DIALOGUE_TREE_COMMANDS[] = { "Up", "Right", "Down", "Left", 0 };
// GLOBAL: SHH 0x118f854c
const char* NEW_DIALOGUE_TREE_COMMANDS[] = { "Y", "X", "A", "B", 0 };
struct TDialogueTreeResponseSerializer
{
	TDialogueTreeResponseSerializer();
	TDialogueTreeResponse* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

struct TDialogueTreeTopicSerializer
{
	TDialogueTreeTopicSerializer();
	TDialogueTreeTopic* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

struct TDialogueTreeConversationSerializer
{
	TDialogueTreeConversationSerializer();
	TDialogueTreeConversation* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

struct TDialogueTreeVariableListenerSerializer
{
	TDialogueTreeVariableListenerSerializer();
	TDialogueTreeVariableListener* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

struct TDialogueTreeTriggerSerializer
{
	TDialogueTreeTriggerSerializer();
	TDialogueTreeTrigger* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
TDialogueTreeResponseSerializer::TDialogueTreeResponseSerializer() // FUNCTION: SHH 0x10d3f460 // FUNCTION: SHH360 0x82a87eb8
{

}

TDialogueTreeResponse* TDialogueTreeResponseSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f470 // FUNCTION: SHH360 0x82a94a98
{
	if (StrICmp(name, TDialogueTreeResponse::XML_GetName()) == 0)
	{
		TDialogueTreeResponse* pItem = new TDialogueTreeResponse;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeTopicSerializer::TDialogueTreeTopicSerializer() // FUNCTION: SHH 0x10d3f510 // FUNCTION: SHH360 0x82a87ec0
{
}

TDialogueTreeTopic* TDialogueTreeTopicSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f520 // FUNCTION: SHH360 0x82a95df8
{
	if (StrICmp(name, TDialogueTreeTopic::XML_GetName()) == 0)
	{
		TDialogueTreeTopic* pItem = new TDialogueTreeTopic;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeConversationSerializer::TDialogueTreeConversationSerializer() // FUNCTION: SHH 0x10d3f5c0 // FUNCTION: SHH360 0x82a87ec8
{
}

TDialogueTreeConversation* TDialogueTreeConversationSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f5d0 // FUNCTION: SHH360 0x82a94b38
{
	if (StrICmp(name, TDialogueTreeConversation::XML_GetName()) == 0)
	{
		TDialogueTreeConversation* pItem = new TDialogueTreeConversation;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeVariableListenerSerializer::TDialogueTreeVariableListenerSerializer() // FUNCTION: SHH 0x10d3f670 // FUNCTION: SHH360 0x82a87ed0
{
}

TDialogueTreeVariableListener* TDialogueTreeVariableListenerSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f680 // FUNCTION: SHH360 0x82a94bd8
{
	if (StrICmp(name, TDialogueTreeVariableListener::XML_GetName()) == 0)
	{
		TDialogueTreeVariableListener* pItem = new TDialogueTreeVariableListener;
		pItem->XML_Serialize(f);
		return pItem;
	}
	return 0;
}
TDialogueTreeTriggerSerializer::TDialogueTreeTriggerSerializer() // FUNCTION: SHH 0x10d3f720 // FUNCTION: SHH360 0x82a87ed8
{
}


TDialogueTreeTrigger* TDialogueTreeTriggerSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d3f730 // FUNCTION: SHH360 0x82a8b578
{
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerStartConversation)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeTopic)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerGhostResponse)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerUnghostResponse)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerExitTree)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerGameObject)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerDisableTree)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerEnableTree)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeFirstConversation)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeFirstTopic)
	DESERIALIZE_DIALOGUE_TRIGGER(TDialogueTreeTriggerChangeRefusal)

	return 0;
}
#undef DESERIALIZE_DIALOGUE_TRIGGER



TDialogueTreeVariableListener::TDialogueTreeVariableListener() // FUNCTION: SHH 0x10d3fd10 // FUNCTION: SHH360 0x82a8fe58
{
}


TDialogueTreeVariableListener::~TDialogueTreeVariableListener() // FUNCTION: SHH 0x10d3fd70 // FUNCTION: SHH360 0x82a915a0
{
	ClearAndDelete(m_dTriggerList);
}

void TDialogueTreeVariableListener::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d3fde0 // FUNCTION: SHH360 0x82a937d0
{
	f.XML_Attr("VariableName", m_variableName);
	f.XML_ElementInstanceList(TDialogueTreeTriggerSerializer(), m_dTriggerList, INT_MAX);
}

void TDialogueTreeVariableListener::Stimulate() // FUNCTION: SHH 0x10d3fe40 // FUNCTION: SHH360 0x82a8fee8
{
	if (TestVariable() == true)
		SendTriggers();
}

bool TDialogueTreeVariableListener::TestVariable() const // FUNCTION: SHH 0x10d3fe70 // FUNCTION: SHH360 0x82a8b8c0
{
	TVariableDefinition variable;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(m_variableName, variable))
	{
		if (variable.m_eType == VARTYPE_Bool)
			return variable.m_bValue;

		Warning(WARNING_LevelDesign, TString("Dialogue Tree Testing variable which is not a boolean."));
		return false;
	}
	return false;
}


void TDialogueTreeVariableListener::SendTriggers() // FUNCTION: SHH 0x10d40000 // FUNCTION: SHH360 0x82a8cf08
{
	for (int iTrigger = 0, triggerCount = m_dTriggerList.Length(); iTrigger < triggerCount; ++iTrigger)
	{
		m_dTriggerList[iTrigger]->Trigger();
	}
}




TDialogueTreeResponse::TDialogueTreeResponse() // FUNCTION: SHH 0x10d40060 // FUNCTION: SHH360 0x82a8ff28
	: m_eCommand(DTC_A), m_bGhosted(false), m_bIsExitResponse(false)
{
}


TDialogueTreeResponse::~TDialogueTreeResponse() // FUNCTION: SHH 0x10d400f0 // FUNCTION: SHH360 0x82a915f8
{
	ClearAndDelete(m_dTriggerList);
}

void TDialogueTreeResponse::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d40170 // FUNCTION: SHH360 0x82a93830
{
	f.XML_Attr("StartGhosted", m_bGhosted);
	f.XML_Attr("IsExitResponse", m_bIsExitResponse);
	f.XML_Attr("Name", m_responseName);
	f.XML_Attr("TextTag", m_textTag);
	f.XML_EnumAttr("Command", reinterpret_cast<int&>(m_eCommand), DIALOGUE_TREE_COMMANDS);
	f.XML_EnumAttr("Button", reinterpret_cast<int&>(m_eCommand), NEW_DIALOGUE_TREE_COMMANDS);
	f.XML_ElementInstanceList(TDialogueTreeTriggerSerializer(), m_dTriggerList, INT_MAX);
}

void TDialogueTreeResponse::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10d40220 // FUNCTION: SHH360 0x82a87ee0
{
	archive << m_bGhosted;
}



#ifndef _XBOX
static const int COMMAND_INVALID = 93;
#endif

void TDialogueTreeResponse::Select() // FUNCTION: SHH 0x10d40250 // FUNCTION: SHH360 0x82a8cfc0
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_AnimateResponse(GetButton());
	for (int iTrigger = 0, triggerCount = m_dTriggerList.Length(); iTrigger < triggerCount; ++iTrigger)


	{
		m_dTriggerList[iTrigger]->Trigger();
	}
}
int TDialogueTreeResponse::GetButton() const // FUNCTION: SHH 0x10d402d0 // FUNCTION: SHH360 0x82a87f00
{
	switch (m_eCommand)
	{
	case DTC_A: return 46;
	case DTC_B: return 49;
	case DTC_X: return 54;
	case DTC_Y: return 55;
	}

	return COMMAND_INVALID;
}




TDialogueTreeConversation::TDialogueTreeConversation() // FUNCTION: SHH 0x10d40330 // FUNCTION: SHH360 0x82a8ffb8
{
}


TDialogueTreeConversation::~TDialogueTreeConversation() // FUNCTION: SHH 0x10d403d0 // FUNCTION: SHH360 0x82a91658
{
	ClearAndDelete(m_dTriggerList);
}

void TDialogueTreeConversation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d40480 // FUNCTION: SHH360 0x82a938f0
{
	f.XML_Attr("DialogueType", m_dialogueType);
	f.XML_Attr("DialogueTag", m_dialogueTag);
	f.XML_Attr("LineID", m_lineID);
	f.XML_Attr("SpeakerTag", m_speakerTag);
	f.XML_Attr("Name", m_conversationName);
	f.XML_ElementInstanceList(TDialogueTreeTriggerSerializer(), m_dTriggerList, INT_MAX);
}

void TDialogueTreeConversation::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10d40510 // FUNCTION: SHH360 0x82a87f60
{
}


void TDialogueTreeConversation::Play() // FUNCTION: SHH 0x10d40520 // FUNCTION: SHH360 0x82a8b9f8
{
	if (IsPlaying())
		return;

	IObject* pSpeaker = TGO::Interface_DialogueEngine()->GetActorFromTag(m_speakerTag);
	TString listenerTag;

	if (m_speakerTag.IsEmpty())
		TGO::Interface_DialogueEngine()->SetDialogueTreeActive(true);

	m_playingThread = TGO::Interface_DialogueEngine()->PlayDialog(pSpeaker, m_dialogueType, m_dialogueTag, listenerTag, m_speakerTag, m_lineID);
}
void TDialogueTreeConversation::End() // FUNCTION: SHH 0x10d40620 // FUNCTION: SHH360 0x82a8d0e0
{
	if (IsPlaying())
		return;



	TGO::Interface_DialogueEngine()->SetDialogueTreeActive(false);

	for (int iTrigger = 0, triggerCount = m_dTriggerList.Length(); iTrigger < triggerCount; ++iTrigger)
	{
		m_dTriggerList[iTrigger]->Trigger();
	}
}


void TDialogueTreeConversation::Abort() // FUNCTION: SHH 0x10d406a0 // FUNCTION: SHH360 0x82a8bac8
{
	if (!IsPlaying())
		return;


	TGO::Interface_DialogueEngine()->SetDialogueTreeActive(false);


	TGO::Interface_DialogueEngine()->StopDialogLine(m_playingThread, false);
}

bool TDialogueTreeConversation::IsPlaying() const // FUNCTION: SHH 0x10d406f0 // FUNCTION: SHH360 0x82a87f68
{
	return TGO::Interface_DialogueEngine()->IsThreadPlaying(m_playingThread);
}

TIDString TDialogueTreeConversation::GetNextTopicName() const // FUNCTION: SHH 0x10d40710 // FUNCTION: SHH360 0x82a8d1c0
{
	for (int i = 0; i < m_dTriggerList.Length(); ++i)
	{
		TDialogueTreeTriggerChangeTopic* pTrigger = rtti_cast<TDialogueTreeTriggerChangeTopic>(m_dTriggerList[i]);
		if (pTrigger)
			return pTrigger->GetTargetTopicName();
	}
	return TIDStringLiteral("");
}
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#ifndef _XBOX
#include <dinput.h>
#endif
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
TDialogueTreeTopic::TDialogueTreeTopic() // FUNCTION: SHH 0x10d407b0 // FUNCTION: SHH360 0x82a90068
{
	for (int i = 0; i < DTC_Count; ++i)
		m_dCurrentResponseList[i] = 0;
}


TDialogueTreeTopic::~TDialogueTreeTopic() // FUNCTION: SHH 0x10d40850 // FUNCTION: SHH360 0x82a93158
{
	ClearAndDelete(m_dResponseList);
}

void TDialogueTreeTopic::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d408d0 // FUNCTION: SHH360 0x82a95830
{
	f.XML_Attr("Name", m_topicName);
	f.XML_Attr("DescriptionTag", m_descriptionTag);
	f.XML_ElementInstanceList(TDialogueTreeResponseSerializer(), m_dResponseList, INT_MAX);
}

void TDialogueTreeTopic::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d40940 // FUNCTION: SHH360 0x82a8d2f0
{
	for (int i = 0; i < m_dResponseList.Length(); ++i)
		m_dResponseList[i]->SerializePersistentData(aArchive);
}



void TDialogueTreeTopic::Activate() // FUNCTION: SHH 0x10d409a0 // FUNCTION: SHH360 0x82a93a08
{
	UpdateResponses();


	bool bEmpty = true;


	for (int i = 0; i < DTC_Count; ++i)
		if (m_dCurrentResponseList[i])
			bEmpty = false;

	if (bEmpty)
		IObject::GlobalSendTrigger(IDialogueTreeManager::Instance()->GetActiveTree(), true, 0, 0, 0, 0);
	else
		UpdateUserInterface();
}

void TDialogueTreeTopic::Deactivate() // FUNCTION: SHH 0x10d40a20 // FUNCTION: SHH360 0x82a8bb38
{
	ClearUserInterface();
}

void TDialogueTreeTopic::UpdateResponses() // FUNCTION: SHH 0x10d40a40 // FUNCTION: SHH360 0x82a900f8
{
	for (int i = 0; i < DTC_Count; ++i)
	{
		if (!m_dCurrentResponseList[i] || m_dCurrentResponseList[i]->IsGhosted())
			m_dCurrentResponseList[i] = GetNextAvailableResponse(static_cast<TDialogueTreeCommand>(i));
	}
}

TDialogueTreeResponse* TDialogueTreeTopic::GetNextAvailableResponse(TDialogueTreeCommand eCommand) const // FUNCTION: SHH 0x10d40ab0 // FUNCTION: SHH360 0x82a8d3b8
{
	for (int i = 0, maxLength = m_dResponseList.Length(); i < maxLength; ++i)
	{
		if (m_dResponseList[i]->IsGhosted() == true)
			continue;

		if (m_dResponseList[i]->GetCommand() != eCommand)
			continue;

		bool bAlreadyUsed = false;

		for (int j = 0; j < DTC_Count; ++j)
		{
			if (m_dResponseList[i] == m_dCurrentResponseList[j])
			{
				bAlreadyUsed = true;
			}
		}

		if (bAlreadyUsed)
			continue;

		return m_dResponseList[i];
	}
	return 0;
}

void TDialogueTreeTopic::UpdateUserInterface() // FUNCTION: SHH 0x10d40bb0 // FUNCTION: SHH360 0x82a931b8
{
	TArray<TDialogueTreeUIData> dResponseList;

	for (int i = 0; i < DTC_Count; ++i)
	{
		TDialogueTreeUIData newData;
		if (m_dCurrentResponseList[i])
		{
			newData.textTag = m_dCurrentResponseList[i]->GetTextTag();
			newData.eCommand = m_dCurrentResponseList[i]->GetButton();
		}
		else
		{
			newData.textTag = TIDStringLiteral("");
			newData.eCommand = COMMAND_INVALID;
		}
		dResponseList.Add(newData);
	}
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_ActivateResponseList(dResponseList);
}

void TDialogueTreeTopic::ClearUserInterface() // FUNCTION: SHH 0x10d40d00 // FUNCTION: SHH360 0x82a87fd8
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_DeactivateResponseList();
}

bool TDialogueTreeTopic::ScanTopicInput() // FUNCTION: SHH 0x10d40d20 // FUNCTION: SHH360 0x82a8d5c0
{
#ifndef _XBOX
	bool bClicked = false;
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		bClicked = TGO::GetButton(static_cast<unsigned char>(79), static_cast<unsigned char>(INPUT_STREAM_INVALID), true);
#endif
	for (int i = 0; i < DTC_Count; ++i)
	{
		if (!m_dCurrentResponseList[i]) continue;
#ifdef _XBOX
		COMMAND eCommand = static_cast<COMMAND>(m_dCurrentResponseList[i]->GetButton());
		if (TGO::GetButton(eCommand, INPUT_STREAM_INVALID, true))
#else
		unsigned char eCommand = static_cast<unsigned char>(m_dCurrentResponseList[i]->GetButton());
		bool hovered = false;
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			TIDString hoverControllers[DTC_Count] = { TIDStringLiteral("DialogueHover_First"), TIDStringLiteral("DialogueHover_Second"), TIDStringLiteral("DialogueHover_Third"), TIDStringLiteral("DialogueHover_Fourth") };
			_UI::TUICursorHoverController* pHoverController = static_cast<_UI::TUICursorHoverController*>(_UI::IUIManager::Instance()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(hoverControllers[i]));
			if (pHoverController) hovered = pHoverController->IsHovering();
		}
		if (TGO::GetButton(eCommand, static_cast<unsigned char>(INPUT_STREAM_INVALID), true) || ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bClicked && hovered))
#endif
		{ m_dCurrentResponseList[i]->Select(); Deactivate(); return true; }
	}
	return false;
}
TDialogueTreeResponse* TDialogueTreeTopic::GetResponse(TIDString name) const // FUNCTION: SHH 0x10d40f70 // FUNCTION: SHH360 0x82a8d698
{
	for (int i = 0, maxLength = m_dResponseList.Length(); i < maxLength; ++i)
	{
		if (m_dResponseList[i]->GetResponseName() == name)
			return m_dResponseList[i];
	}
	return 0;
}

bool TDialogueTreeTopic::HasAvailableResponse() const // FUNCTION: SHH 0x10d410c0 // FUNCTION: SHH360 0x82a8d818
{
	for (int i = 0; i < m_dResponseList.Length(); ++i)
	{
		if (m_dResponseList[i] && !m_dResponseList[i]->IsGhosted())
			return true;
	}
	return false;
}

bool TDialogueTreeTopic::HasAvailableNonExitResponse() const // FUNCTION: SHH 0x10d41140 // FUNCTION: SHH360 0x82a8d940
{
	for (int i = 0; i < m_dResponseList.Length(); ++i)
	{
		if (m_dResponseList[i] && !m_dResponseList[i]->IsGhosted() && !m_dResponseList[i]->IsExitResponse())
			return true;
	}
	return false;
}





TDialogueTreeData::TDialogueTreeData() // FUNCTION: SHH 0x10d411e0 // FUNCTION: SHH360 0x82a90150
	: m_pActiveTopic(0), m_pActiveConversation(0), m_refusalThread(-1), m_bDisabled(false)
{
	m_invitationTextTag = TIDStringLiteral("IDS_DIALOGUE_TREE_TALK");
}

TDialogueTreeData::~TDialogueTreeData() // FUNCTION: SHH 0x10d41350 // FUNCTION: SHH360 0x82a93330
{
	ClearAndDelete(m_dTopicList);
	ClearAndDelete(m_dConversationList);
	ClearAndDelete(m_dVariableListenerList);
}

void TDialogueTreeData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d41480 // FUNCTION: SHH360 0x82a960a0
{
	f.XML_Attr("FirstTopic", m_firstTopic);
	f.XML_Attr("FirstConversation", m_firstConversation);
	f.XML_Attr("Name", m_treeName);
	f.XML_Attr("InvitationTextTag", m_invitationTextTag);
	f.XML_Attr("RefusalDialogueType", m_refusalDialogueType);
	f.XML_Attr("RefusalDialogueTag", m_refusalDialogueTag);
	f.XML_Attr("RefusalLineID", m_refusalLineID);
	f.XML_Attr("RefusalSpeakerTag", m_refusalSpeakerTag);
	f.XML_Attr("RefusalListenerTag", m_refusalListenerTag);
	f.XML_ElementInstanceList(TDialogueTreeTopicSerializer(), m_dTopicList, INT_MAX);
	f.XML_ElementInstanceList(TDialogueTreeConversationSerializer(), m_dConversationList, INT_MAX);
	f.XML_ElementInstanceList(TDialogueTreeVariableListenerSerializer(), m_dVariableListenerList, INT_MAX);
}



void TDialogueTreeData::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10d415b0 // FUNCTION: SHH360 0x82a8da88
{
	m_firstTopic.Serialize(archive);
	m_firstConversation.Serialize(archive);
	archive << m_bDisabled;

	for (int i = 0; i < m_dTopicList.Length(); ++i)
	{
		m_dTopicList[i]->SerializePersistentData(archive);
	}

	for (int i = 0; i < m_dConversationList.Length(); ++i)
	{
		m_dConversationList[i]->SerializePersistentData(archive);
	}
}

void TDialogueTreeData::Tick(float elapsed) // FUNCTION: SHH 0x10d41680 // FUNCTION: SHH360 0x82a916d0
{
	TickActiveConversation();
	m_minimumConversationCountdown -= elapsed;
}


void TDialogueTreeData::TickActiveConversation() // FUNCTION: SHH 0x10d416c0 // FUNCTION: SHH360 0x82a90280
{
	if (!GetActiveConversation())
		return;

	if (m_minimumConversationCountdown > 0.0)
		return;

	if (!GetActiveConversation()->IsPlaying())
		EndActiveConversation();
}


void TDialogueTreeData::EndActiveConversation() // FUNCTION: SHH 0x10d41720 // FUNCTION: SHH360 0x82a8dbd0
{
	TDialogueTreeConversation* pConversation = m_pActiveConversation;
	if (pConversation)
		pConversation->End();

	// End can trigger a change of conversation.
	if (m_pActiveConversation == pConversation)
		m_pActiveConversation = 0;
}




void TDialogueTreeData::StimulateVariableListeners() // FUNCTION: SHH 0x10d41760 // FUNCTION: SHH360 0x82a902f8
{
	for (int i = 0, nListeners = m_dVariableListenerList.Length(); i < nListeners; ++i)
		m_dVariableListenerList[i]->Stimulate();
}



bool TDialogueTreeData::IsDisabled() const // FUNCTION: SHH 0x10d417b0 // FUNCTION: SHH360 0x82a903c0
{
	if (m_bDisabled)
		return true;

	TDialogueTreeTopic* pTopic = GetFirstTopic();
	if (!pTopic)
		return true;

	if (!pTopic->HasAvailableNonExitResponse())
		return true;

	return false;
}


void TDialogueTreeData::PlayRefusal() // FUNCTION: SHH 0x10d41800 // FUNCTION: SHH360 0x82a88000
{
	IObject* pSpeaker = TGO::Interface_DialogueEngine()->GetActorFromTag(m_refusalSpeakerTag);


	if (m_refusalSpeakerTag.IsEmpty())
	{
		TGO::Interface_DialogueEngine()->SetDialogueTreeActive(true);
	}

	m_refusalThread = TGO::Interface_DialogueEngine()->PlayDialog(pSpeaker, m_refusalDialogueType, m_refusalDialogueTag,
		m_refusalListenerTag, m_refusalSpeakerTag, m_refusalLineID);

	TGO::Interface_DialogueEngine()->SetDialogueTreeActive(false);

}
bool TDialogueTreeData::IsRefusalPlaying() const // FUNCTION: SHH 0x10d418d0 // FUNCTION: SHH360 0x82a880a8
{
	if (TGO::Interface_DialogueEngine()->IsThreadPlaying(m_refusalThread))
		return true;
	return false;
}


bool TDialogueTreeData::Open() // FUNCTION: SHH 0x10d41900 // FUNCTION: SHH360 0x82a952d8
{
	if (IsRefusalPlaying())
		return false;

	StimulateVariableListeners();
	if (IsDisabled())
	{
		PlayRefusal();
		return false;
	}

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_PreEnterDialogueTree"), 0.0f, 0);

		TTargetConditionBase* pCondition = pPlayer->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
		TTC_DialogDirectorControl* pDirector = rtti_cast<TTC_DialogDirectorControl>(pCondition);
		if (pDirector)
		{
			pDirector->TurnOn(pPlayer);
			pDirector->SetDialogueTreeMode(true);
			pDirector->DisableForExpressiveHeadMovement(true, 1.0e38f);
		}
	}

	if (!m_firstConversation.IsEmpty())
		SetActiveConversation(m_firstConversation);
	else
		SetActiveTopic(m_firstTopic);

	TGO::Interface_MasterCamera()->SetCameraInputLocked(true);
	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_EnterDialogueTree"), 0.0f, 0);

	TInputStreamId inputStream = TInputStreamId(IStandard->base.pIF->pDynamicParams->inputstream);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(inputStream, true, true);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_Activate();
	return true;
}













void TDialogueTreeData::Close() // FUNCTION: SHH 0x10d41b30 // FUNCTION: SHH360 0x82a8dc28
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->DialogueTree_Deactivate();
	TGO::Interface_MasterCamera()->SetCameraInputLocked(false);

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		pPlayer->ExecuteScript(TIDStringLiteral("GUI_ExitDialogueTree"), 0.0f, 0);

		TTargetConditionBase* pCondition = pPlayer->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
		TTC_DialogDirectorControl* pDirector = rtti_cast<TTC_DialogDirectorControl>(pCondition);
		if (pDirector)
		{
			pDirector->TurnOff();
			pDirector->SetDialogueTreeMode(false);
		}
	}

	TInputStreamId inputStream = TInputStreamId(IStandard->base.pIF->pDynamicParams->inputstream);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(inputStream, false, false);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(inputStream, false);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, TCommandId(6), true);

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("CallReturnFromCommittedState"), 0.0f, 0);
}













void TDialogueTreeData::SetActiveTopic(TIDString name) // FUNCTION: SHH 0x10d41cb0 // FUNCTION: SHH360 0x82a94c88
{
	TDialogueTreeTopic* pTopic = GetTopic(name);
	SetActiveTopic(pTopic);
}
#ifdef _XBOX
void TDialogueTreeData::SetActiveTopic(TDialogueTreeTopic* pTopic) // FUNCTION: SHH360 0x82a93ac8
{
	ASSERT(pTopic);
	if (pTopic->HasAvailableNonExitResponse())
	{
		m_pActiveTopic = pTopic;
		m_pActiveTopic->Activate();
	}
	else
	{
		if (IDialogueTreeManager::Instance()->GetActiveTree())
		{
			IObject::GlobalSendTrigger(IDialogueTreeManager::Instance()->GetActiveTree(), true, 0, false, 0, false);
		}
	}
}


void TDialogueTreeData::SetActiveConversation(TIDString name) // FUNCTION: SHH360 0x82a90418
{
	TDialogueTreeConversation* pConversation = GetConversation(name);

	ASSERTMSG(pConversation != NULL, TString("Trying to activate invalid conversation %s please fix the Dialogue Trigger xml", name.ToCharPtr()));
#else


void TDialogueTreeData::SetActiveTopic(TDialogueTreeTopic* pTopic) // FUNCTION: SHH 0x10d41d30
{
	ASSERT(pTopic);
	if (pTopic->HasAvailableNonExitResponse())
	{
		m_pActiveTopic = pTopic;
		m_pActiveTopic->Activate();
	}
	else
	{
		if (IDialogueTreeManager::Instance()->GetActiveTree())
		{
			IObject::GlobalSendTrigger(IDialogueTreeManager::Instance()->GetActiveTree(), true, 0, false, 0, false);
		}
	}
}


void TDialogueTreeData::SetActiveConversation(TIDString name) // FUNCTION: SHH 0x10d41dd0
{
	TDialogueTreeConversation* pConversation = GetConversation(name);

	ASSERTMSG(pConversation != NULL, TString("Trying to activate invalid conversation %s please fix the Dialogue Trigger xml", name.ToCharPtr()));
#endif
	SetActiveConversation(pConversation);
}

void TDialogueTreeData::SetActiveConversation(TDialogueTreeConversation* pConversation) // FUNCTION: SHH 0x10d41ef0 // STUB: SHH360 0x82a8bb60
{
	ASSERT(pConversation);
	m_pActiveConversation = pConversation;
	m_pActiveConversation->Play();

	if (m_pActiveTopic)
	{
		m_pActiveTopic = 0;
	}


	m_minimumConversationCountdown = 0.5f;
}

bool TDialogueTreeData::ScanTreeInput() // FUNCTION: SHH 0x10d41f70 // FUNCTION: SHH360 0x82a8dd88
{
	if (!GetActiveTopic())
		return false;

	if (GetActiveTopic()->ScanTopicInput() == true)
		return true;
	return false;
}
TDialogueTreeTopic* TDialogueTreeData::GetTopic(TIDString name) const // FUNCTION: SHH 0x10d41fb0 // FUNCTION: SHH360 0x82a8ddd8
{
	for (int i = 0, maxLength = m_dTopicList.Length(); i < maxLength; ++i)
	{
		if (m_dTopicList[i]->GetTopicName() == name)
			return m_dTopicList[i];
	}
	return 0;
}

TDialogueTreeConversation* TDialogueTreeData::GetConversation(TIDString name) const // FUNCTION: SHH 0x10d42100 // FUNCTION: SHH360 0x82a8df58
{
	for (int i = 0, maxLength = m_dConversationList.Length(); i < maxLength; ++i)
	{
		if (m_dConversationList[i]->GetConversationName() == name)
			return m_dConversationList[i];
	}
	return 0;
}

TDialogueTreeTopic* TDialogueTreeData::GetFirstTopic() const // FUNCTION: SHH 0x10d42250 // FUNCTION: SHH360 0x82a8e0d8
{
	if (!m_firstConversation.IsEmpty())
	{
		TDialogueTreeConversation* pConversation = GetConversation(m_firstConversation);
		if (pConversation)
		{
			TIDString topicName = pConversation->GetNextTopicName();
			return GetTopic(topicName);
		}
	}

	if (!m_firstTopic.IsEmpty())
		return GetTopic(m_firstTopic);

	return 0;
}




INSTANCE_IMPLEMENT(IDialogueTree, IEntity) // FUNCTION: SHH 0x10d42380 // FUNCTION: SHH 0x10d42390 // FUNCTION: SHH 0x10d423a0 // FUNCTION: SHH 0x10d423b0 // FUNCTION: SHH 0x10d423c0 // FUNCTION: SHH360 0x82a880f8 // FUNCTION: SHH360 0x82a88108 // FUNCTION: SHH360 0x82a88118 // FUNCTION: SHH360 0x82a88120 // FUNCTION: SHH360 0x82a88130

IDialogueTree::IDialogueTree() // FUNCTION: SHH 0x10d42400 // FUNCTION: SHH360 0x82a8bbe0
	: m_pTree(0)
{
	m_timerGroup = 22;
}

IDialogueTree::~IDialogueTree() // FUNCTION: SHH 0x10d424b0 // FUNCTION: SHH360 0x82a94cd8
{
	UnloadDialogueTree();
}

void IDialogueTree::Object_Remove() // FUNCTION: SHH 0x10d42530 // FUNCTION: SHH360 0x82a8bd60
{
	if (IDialogueTreeManager::Instance()->GetActiveTree() == this)
	{

		m_pTriggerOnCloseTree = static_cast<IEntity*>(0);

		UnTrigger();
	}

	IObject::Object_Remove();
}
void IDialogueTree::Prop_Serialize() // FUNCTION: SHH 0x10d425b0 // FUNCTION: SHH360 0x82a933c8
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddStr("TreeFileName", m_treeFileName, 0);
	GetClassScriptDef()->Prop_AddInstPtr("TriggerOnOpenTree", m_pTriggerOnOpenTree, 0);
	GetClassScriptDef()->Prop_AddInstPtr("TriggerOnCloseTree", m_pTriggerOnCloseTree, 0);
}

void IDialogueTree::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10d42650 // FUNCTION: SHH360 0x82a925b0
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (m_pTriggerOnOpenTree)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerOnOpenTree, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (m_pTriggerOnCloseTree)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerOnCloseTree, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}

void IDialogueTree::PreCache() // FUNCTION: SHH 0x10d42940 // FUNCTION: SHH360 0x82a88160
{
	if (IStandard->base.pIF->pStaticParams &&
		IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(m_treeFileName, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(m_treeFileName, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(m_treeFileName, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(m_treeFileName, RESOURCETYPE_XML, 0);
	}
}



bool IDialogueTree::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d42b10 // FUNCTION: SHH360 0x82a97628
{
	if (!m_pTree)
		LoadDialogueTreeFromXML();
	m_pTree->SerializePersistentData(aArchive);
	return aArchive.errorMessage == 0;
}

bool IDialogueTree::Init() // FUNCTION: SHH 0x10d42b60 // FUNCTION: SHH360 0x82a97688
{
	if (!Parent::Init())
		return false;
	if (!m_pTree)
		LoadDialogueTreeFromXML();
	return true;
}

void IDialogueTree::TickTree(float elapsed) // FUNCTION: SHH 0x10d42ba0 // FUNCTION: SHH360 0x82a91718
{
#ifndef _XBOX
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		if (!static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			_UI::IUIManager::Instance()->EnableCursor();
#endif
	m_pTree->Tick(elapsed);
}

bool IDialogueTree::IsDialogueTreeActive() const // FUNCTION: SHH 0x10d42c20 // FUNCTION: SHH360 0x82a8bdc0
{
	return this == IDialogueTreeManager::Instance()->GetActiveTree();
}

void IDialogueTree::Trigger() // FUNCTION: SHH 0x10d42c50 // FUNCTION: SHH360 0x82a958a8
{
	IObject::Trigger();


	bool bInvitationShown = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(GetTreeData()->GetInvitationTextTag()) || static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsInQueue(GetTreeData()->GetInvitationTextTag());

	if (bInvitationShown) static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(GetTreeData()->GetInvitationTextTag());


	OpenTree();
}

void IDialogueTree::UnTrigger() // FUNCTION: SHH 0x10d42e10 // FUNCTION: SHH360 0x82a904d8
{
	g_bHackStickyHeadTracking = false;
	g_bHackForceProceduralFacial = false;
	IObject::UnTrigger();
	CloseTree();
}

void IDialogueTree::LoadDialogueTreeFromXML() // FUNCTION: SHH 0x10d42e40 // FUNCTION: SHH360 0x82a974c8
{
	m_pTree = new TDialogueTreeData;

	TXMLDataLoader::XML_Deserialize("DialogueTree", *m_pTree, TFileName(m_treeFileName), true);

	if (m_pTree->GetTreeName().IsEmpty())
	{
		Warning(WARNING_LevelDesign, TString("Invalid Dialogue Tree setup in Dialogue Tree %d with file name %s", GetID(), m_treeFileName.GetBufPtr()));
	}
}

void IDialogueTree::UnloadDialogueTree() // FUNCTION: SHH 0x10d43040 // FUNCTION: SHH360 0x82a93b70
{
	if (IDialogueTreeManager::GetSingleton() &&
		this == static_cast<IDialogueTreeManager*>(IDialogueTreeManager::GetSingleton())->GetActiveTree())
	{
		static_cast<IDialogueTreeManager*>(IDialogueTreeManager::GetSingleton())->SetActiveTree(0);
	}


	delete m_pTree;
	m_pTree = 0;
}
void IDialogueTree::OpenTree() // FUNCTION: SHH 0x10d430d0 // FUNCTION: SHH360 0x82a95560
{
	if (IDialogueTreeManager::Instance()->GetActiveTree())
	{

		return;
	}



	IDialogueTreeManager::m_spInstance->SetActiveTree(this);
	g_bHackStickyHeadTracking = true;
	g_bHackForceProceduralFacial = true;
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(true);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(true);

	if (m_pTree->Open())
	{
		if (m_pTriggerOnOpenTree.GetPtr())
			IObject::GlobalSendTrigger(m_pTriggerOnOpenTree, false, 0, 0, 0, 0);
	}
	else
	{
		IDialogueTreeManager::m_spInstance->ClearCurrentTree();
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(false);
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(false);
	}
}

void IDialogueTree::CloseTree() // FUNCTION: SHH 0x10d431d0 // FUNCTION: SHH360 0x82a8e1e8
{
	if (IDialogueTreeManager::Instance()->GetActiveTree() != this)
		return;

	g_bHackStickyHeadTracking = false;
	g_bHackForceProceduralFacial = false;
	IDialogueTreeManager::m_spInstance->ClearCurrentTree();
	m_pTree->Close();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(false);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(false);

	if (m_pTriggerOnCloseTree.GetPtr())
		IObject::GlobalSendTrigger(m_pTriggerOnCloseTree, false, 0, 0, 0, 0);

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SHVDOFHackFunction(0.0f, 0.0f, 0.0f, 0.0f, false, 0.0f, 6);

#ifndef _XBOX
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		_UI::IUIManager::Instance()->DisableCursor();
#endif
}

bool IDialogueTree::ScanTreeInput() // FUNCTION: SHH 0x10d432f0 // FUNCTION: SHH360 0x82a8e2c8
{
	if (!IsDialogueTreeActive())
		return false;

#ifndef _XBOX
	if ((IEngine()->Input()->DebugKeyState(DIK_LCONTROL) || IEngine()->Input()->DebugKeyState(DIK_RCONTROL)) &&
		(IEngine()->Input()->DebugKeyState(DIK_LALT) || IEngine()->Input()->DebugKeyState(DIK_RALT)) &&
		IEngine()->Input()->DebugKeyState(DIK_D) == 1)
	{
		UnloadDialogueTree();
		LoadDialogueTreeFromXML();
		OpenTree();
		return true;
	}
#endif

	if (m_pTree->ScanTreeInput() == true)
		return true;
	return false;
}








INSTANCE_IMPLEMENT(IDialogueTreePoint, IPoint) // FUNCTION: SHH 0x10d43550 // FUNCTION: SHH 0x10d43560 // FUNCTION: SHH 0x10d43570 // FUNCTION: SHH 0x10d43580 // FUNCTION: SHH 0x10d43590 // FUNCTION: SHH360 0x82a88280 // FUNCTION: SHH360 0x82a88290 // FUNCTION: SHH360 0x82a882a0 // FUNCTION: SHH360 0x82a882a8 // FUNCTION: SHH360 0x82a882b8


IDialogueTreePoint::IDialogueTreePoint() // FUNCTION: SHH 0x10d435d0 // FUNCTION: SHH360 0x82a8bde0
{
	m_allowedDistanceFromPlayer = 30.0f;
}

IDialogueTreePoint::~IDialogueTreePoint() // FUNCTION: SHH 0x10d43620 // FUNCTION: SHH360 0x82a8bf48
{
}


void IDialogueTreePoint::Prop_Serialize() // FUNCTION: SHH 0x10d43640 // FUNCTION: SHH360 0x82a934a8
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Linked Dialogue Tree", m_pDialogue_LinkedTree, 0);
	GetClassScriptDef()->Prop_AddFlt("Allowed Distance From Player", m_allowedDistanceFromPlayer, 0, 0.0f, 1.0e38f);
}





bool SimulateScriptInput() // FUNCTION: SHH 0x10d436b0 // FUNCTION: SHH360 0x82a882e8
{
	enum { FIRST_PERSON_COMPONENT_ID = 37 };
#ifdef _XBOX
	const COMMAND COMMAND_KICK = COMMAND(5);
	if (TGO::GetButton(COMMAND_KICK, INPUT_STREAM_INVALID, true)
#else
	enum { COMMAND_ROLL = 34 };
	if (TGO::GetButton(static_cast<unsigned char>(COMMAND_ROLL), static_cast<unsigned char>(INPUT_STREAM_INVALID), true)
#endif
		&& !TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(FIRST_PERSON_COMPONENT_ID))
		return true;

	return false;
}

INSTANCE_IMPLEMENT(IDialogueTreeManager, IEntity) // FUNCTION: SHH 0x10d436f0 // FUNCTION: SHH 0x10d43700 // FUNCTION: SHH 0x10d43710 // FUNCTION: SHH 0x10d43720 // FUNCTION: SHH 0x10d43730 // FUNCTION: SHH360 0x82a88348 // FUNCTION: SHH360 0x82a88358 // FUNCTION: SHH360 0x82a88368 // FUNCTION: SHH360 0x82a88370 // FUNCTION: SHH360 0x82a88380
// GLOBAL: SHH 0x11de9460
IDialogueTreeManager* IDialogueTreeManager::m_spInstance;




IDialogueTreeManager::IDialogueTreeManager() // FUNCTION: SHH 0x10d43770 // FUNCTION: SHH360 0x82a90520
	: m_pCurrentBestMatch(0), m_pActiveTree(0), m_elapsedSinceLastUpdate(0.0f), m_elapsedSinceLastInput(0.0f)
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_timerGroup = 22;
}

IDialogueTreeManager::~IDialogueTreeManager() // FUNCTION: SHH 0x10d43830 // FUNCTION: SHH360 0x82a906c8
{
}


bool IDialogueTreeManager::Init() // FUNCTION: SHH 0x10d43890 // FUNCTION: SHH360 0x82a883b0
{
	if (!Parent::Init())
		return false;
	m_spInstance = this;
	return true;
}



void IDialogueTreeManager::CleanupSingleton() // FUNCTION: SHH 0x10d438c0 // FUNCTION: SHH360 0x82a88410
{
	m_pActiveTree = 0;
	m_elapsedSinceLastUpdate = 0.0f;
	m_elapsedSinceLastInput = 0.0f;
	m_pCurrentBestMatch = 0;
}

void IDialogueTreeManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d43910 // FUNCTION: SHH360 0x82a94d28
{
	IObject::Tick(params);
	if (TGO::IsGameFrozen())
		return;
	if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->IsHudScreenActive())
		return;

	if (IsDialogueTreeActive())
	{
		m_pActiveTree->TickTree(params.elapsed);
		m_elapsedSinceLastInput += params.elapsed;
		if (m_elapsedSinceLastInput > 0.35f)
			ScanInput();
	}
	else
	{
		m_elapsedSinceLastUpdate += params.elapsed;
		if (m_elapsedSinceLastUpdate > 0.25f)
			UpdateBestMatch();
		if (m_pCurrentBestMatch && SimulateScriptInput() == true)
			ActivateBestMatch();
	}
}









void IDialogueTreeManager::ActivateBestMatch() // FUNCTION: SHH 0x10d43a20 // FUNCTION: SHH360 0x82a88430
{
	if (m_pCurrentBestMatch)
	{
		IObject::GlobalSendTrigger(m_pCurrentBestMatch, false, 0, 0, 0, 0);

		m_pCurrentBestMatch = 0;
	}
}

IDialogueTree* IDialogueTreeManager::GetActiveTree() const // FUNCTION: SHH 0x10d43a60 // FUNCTION: SHH360 0x82a88488
{
	return m_pActiveTree;
}

IDialogueTree* IDialogueTreeManager::GetBestMatch() const // FUNCTION: SHH 0x10d43a80 // FUNCTION: SHH360 0x82a88490
{
	return m_pCurrentBestMatch;
}

void IDialogueTreeManager::SetActiveTree(IDialogueTree* pTree) // FUNCTION: SHH 0x10d43aa0 // FUNCTION: SHH360 0x82a88498
{
	m_pActiveTree = pTree;
}

void IDialogueTreeManager::ClearCurrentTree() // FUNCTION: SHH 0x10d43ac0 // FUNCTION: SHH360 0x82a884a0
{
	m_pActiveTree = 0;
}

bool IDialogueTreeManager::IsDialogueTreeActive() const // FUNCTION: SHH 0x10d43ae0 // FUNCTION: SHH360 0x82a884b0
{
	return m_pActiveTree != 0;
}

void IDialogueTreeManager::ForceUpdateBestMatch() // FUNCTION: SHH 0x10d43b00 // FUNCTION: SHH360 0x82a94e20
{
	UpdateBestMatch();
}

void IDialogueTreeManager::UpdateBestMatch() // FUNCTION: SHH 0x10d43b20 // FUNCTION: SHH360 0x82a93c20
{



	IDialogueTree* pLastMatch = m_pCurrentBestMatch;

	m_elapsedSinceLastUpdate = 0.0f;
	m_pCurrentBestMatch = 0;

	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());



	if (pPlayer && (pPlayer->GetSwarmAttachmentManager()->IsAnyAttachmentPointOccupied() || pPlayer->m_script->GetCurrentState()->GetScore() == 5))
	{
		// Retail keeps an empty branch here: no dialogue is offered while the player is held.
	}
	else
	{
		ICharacterSilentHill* pBestCharacter = FindBestCharacter();
		IDialogueTreePoint* pBestPoint = FindBestDialoguePoint();
		if (pBestCharacter)
			m_pCurrentBestMatch = pBestCharacter->Dialogue_GetLinkedTree();
		else if (pBestPoint)
			m_pCurrentBestMatch = pBestPoint->Dialogue_GetLinkedTree();
	}

	if (!TGO::Cine_IsCutsceneRunning())
	{








		if (!pLastMatch && m_pCurrentBestMatch)
		{
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_pCurrentBestMatch->GetTreeData()->GetInvitationTextTag(), TIDStringLiteral("White"), 0.0f, 1, 3, false);
		}
		else if (pLastMatch && !m_pCurrentBestMatch)
		{
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(pLastMatch->GetTreeData()->GetInvitationTextTag());
		}
	}
}

void IDialogueTreeManager::ScanInput() // FUNCTION: SHH 0x10d43db0 // FUNCTION: SHH360 0x82a8e3a8
{
	if (!IsDialogueTreeActive())
		return;

	if (m_pActiveTree->ScanTreeInput() == true)
		m_elapsedSinceLastInput = 0.0f;
}


ICharacterSilentHill* IDialogueTreeManager::FindBestCharacter() // FUNCTION: SHH 0x10d43e00 // FUNCTION: SHH360 0x82a93530
{
	TArray<ICharacterSilentHill*> dCharacterList;
	FindCharacters(dCharacterList);
	FilterCharacters(dCharacterList);

	if (dCharacterList.Length() == 0)
		return 0;



	return dCharacterList[0];
}

IDialogueTreePoint* IDialogueTreeManager::FindBestDialoguePoint() // FUNCTION: SHH 0x10d43ea0 // FUNCTION: SHH360 0x82a93630
{
	TArray<IDialogueTreePoint*> dPointList;
	FindDialoguePoints(dPointList);
	FilterDialoguePoints(dPointList);

	if (dPointList.Length() == 0)
		return 0;



	return dPointList[0];
}
void IDialogueTreeManager::FindCharacters(TArray<ICharacterSilentHill*>& dCharacterList) // FUNCTION: SHH 0x10d43f40 // FUNCTION: SHH360 0x82a92710
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
	{

		return;
	}
	TProximity proximity(pPlayer->Mtx_GetWorld().rl, 80.0f);
	m_dObjectList.Clear();

	TGO::List_GetNearObject(m_dObjectList, proximity, ICharacterSilentHill::GetClassScriptDef(), true, (unsigned int)-1, false);

	for (int i = 0, maxLength = m_dObjectList.Length(); i < maxLength; ++i) dCharacterList.Add(rtti_cast<ICharacterSilentHill>(m_dObjectList[i]));

}

void IDialogueTreeManager::FilterCharacters(TArray<ICharacterSilentHill*>& dCharacterList) // FUNCTION: SHH 0x10d44050 // FUNCTION: SHH360 0x82a917c8
{
	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());

	for (int i = dCharacterList.Length() - 1; i >= 0; i--)
	{

		if (pPlayer == dCharacterList[i])
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->Dialogue_GetLinkedTree())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->Dialogue_GetLinkedTree()->GetTreeData())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (dCharacterList[i]->Dialogue_GetLinkedTree()->GetTreeData()->IsRefusalPlaying())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->Dialogue_IsConversationEnabled())
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!pPlayer->ObjectInFOV(dCharacterList[i], 180.0f, 120.0f, true))
		{
			dCharacterList.Remove(i);
			continue;
		}


		if (!dCharacterList[i]->ObjectInFOV(pPlayer, 180.0f, 120.0f, true))
		{
			dCharacterList.Remove(i);
			continue;
		}
	}
}

void IDialogueTreeManager::FindDialoguePoints(TArray<IDialogueTreePoint*>& dPointList) // FUNCTION: SHH 0x10d44280 // FUNCTION: SHH360 0x82a92890
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
	{

		return;
	}
	TProximity proximity(pPlayer->Mtx_GetWorld().rl, 80.0f);
	m_dObjectList.Clear();

	TGO::List_GetNearObject(m_dObjectList, proximity, IDialogueTreePoint::GetClassScriptDef(), true, (unsigned int)-1, false);

	for (int i = 0, maxLength = m_dObjectList.Length(); i < maxLength; ++i) dPointList.Add(rtti_cast<IDialogueTreePoint>(m_dObjectList[i]));

}

void IDialogueTreeManager::FilterDialoguePoints(TArray<IDialogueTreePoint*>& dPointList) // FUNCTION: SHH 0x10d44390 // FUNCTION: SHH360 0x82a91ab8
{
	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());

	for (int i = dPointList.Length() - 1; i >= 0; i--)
	{

		if (!dPointList[i]->Dialogue_GetLinkedTree())
		{
			dPointList.Remove(i);
			continue;
		}


		if (!dPointList[i]->Dialogue_GetLinkedTree()->GetTreeData())
		{
			dPointList.Remove(i);
			continue;
		}


		if (dPointList[i]->Dialogue_GetLinkedTree()->GetTreeData()->IsRefusalPlaying())
		{
			dPointList.Remove(i);
			continue;
		}

		TProximity proximity(pPlayer->Mtx_GetWorld().rl, dPointList[i]->GetAllowedDistanceFromPlayer());

		if (!proximity.InProximity(dPointList[i]->Mtx_GetWorld().GetTranslation()))
		{
			dPointList.Remove(i);
			continue;
		}


		if (!pPlayer->ObjectInFOV(dPointList[i], 180.0f, 120.0f, true))
		{
			dPointList.Remove(i);
			continue;
		}
	}
}




TDialogueTreeTrigger::TDialogueTreeTrigger() // FUNCTION: SHH 0x10d44630 // FUNCTION: SHH360 0x82a884c8
{
}


void TDialogueTreeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44690 // FUNCTION: SHH360 0x82a93e40
{
	f.XML_Attr("Name", m_triggerName);
}




TDialogueTreeTriggerStartConversation::TDialogueTreeTriggerStartConversation() // FUNCTION: SHH 0x10d446c0 // FUNCTION: SHH360 0x82a88508
{
}


void TDialogueTreeTriggerStartConversation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44720 // FUNCTION: SHH360 0x82a93e58
{
	f.XML_Attr("TargetConversation", m_targetConversationName);
}

void TDialogueTreeTriggerStartConversation::Trigger() // FUNCTION: SHH 0x10d44750 // FUNCTION: SHH360 0x82a90710
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->SetActiveConversation(m_targetConversationName);
}




TDialogueTreeTriggerChangeTopic::TDialogueTreeTriggerChangeTopic() // FUNCTION: SHH 0x10d447a0 // FUNCTION: SHH360 0x82a885e0
{
}


void TDialogueTreeTriggerChangeTopic::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44800 // FUNCTION: SHH360 0x82a93e70
{
	f.XML_Attr("TargetTopic", m_targetTopicName);
}

void TDialogueTreeTriggerChangeTopic::Trigger() // FUNCTION: SHH 0x10d44830 // FUNCTION: SHH360 0x82a94e28
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->SetActiveTopic(m_targetTopicName);
}




TDialogueTreeTriggerGhostResponse::TDialogueTreeTriggerGhostResponse() // FUNCTION: SHH 0x10d44880 // FUNCTION: SHH360 0x82a886a8
{
}


void TDialogueTreeTriggerGhostResponse::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d448f0 // FUNCTION: SHH360 0x82a93e88
{
	f.XML_Attr("TargetTopic", m_targetTopicName);
	f.XML_Attr("TargetResponse", m_targetResponseName);
}

void TDialogueTreeTriggerGhostResponse::Trigger() // FUNCTION: SHH 0x10d44930 // FUNCTION: SHH360 0x82a8e3f8
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->GetTopic(m_targetTopicName)->GetResponse(m_targetResponseName)->Ghost();
}




TDialogueTreeTriggerUnghostResponse::TDialogueTreeTriggerUnghostResponse() // FUNCTION: SHH 0x10d449b0 // FUNCTION: SHH360 0x82a88790
{
}


void TDialogueTreeTriggerUnghostResponse::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44a20 // FUNCTION: SHH360 0x82a93ee8
{
	f.XML_Attr("TargetTopic", m_targetTopicName);
	f.XML_Attr("TargetResponse", m_targetResponseName);
}

void TDialogueTreeTriggerUnghostResponse::Trigger() // FUNCTION: SHH 0x10d44a60 // FUNCTION: SHH360 0x82a8e470
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->GetTopic(m_targetTopicName)->GetResponse(m_targetResponseName)->Unghost();
}




TDialogueTreeTriggerExitTree::TDialogueTreeTriggerExitTree() // FUNCTION: SHH 0x10d44ae0 // FUNCTION: SHH360 0x82a88878
{
}


void TDialogueTreeTriggerExitTree::Trigger() // FUNCTION: SHH 0x10d44b00 // FUNCTION: SHH360 0x82a88940
{
	if (IDialogueTreeManager::Instance()->GetActiveTree())
		IObject::GlobalSendTrigger(IDialogueTreeManager::Instance()->GetActiveTree(), true, 0, 0, 0, 0);
}




TDialogueTreeTriggerGameObject::TDialogueTreeTriggerGameObject() // FUNCTION: SHH 0x10d44b50 // FUNCTION: SHH360 0x82a88970
{
}


void TDialogueTreeTriggerGameObject::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44bb0 // FUNCTION: SHH360 0x82a93f48
{
	f.XML_Attr("GameObjectName", m_gameObjectName);
}
void TDialogueTreeTriggerGameObject::Trigger() // FUNCTION: SHH 0x10d44be0 // FUNCTION: SHH360 0x82a88a48
{
	IObject* pObject = TGO::GetObjectByName(m_gameObjectName);

	if (!pObject)
		Warning(WARNING_Design, TString("GameObjectTrigger trying to trigger invalid object %s please fix the Dialogue Trigger xml", m_gameObjectName.ToCharPtr()));
	else
		IObject::GlobalSendTrigger(pObject, false, 0, 0, 0, 0);
}












TDialogueTreeTriggerDisableTree::TDialogueTreeTriggerDisableTree() // FUNCTION: SHH 0x10d44ce0 // FUNCTION: SHH360 0x82a88b30
{
}


void TDialogueTreeTriggerDisableTree::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44d00 // FUNCTION: SHH360 0x82a88bf8
{
}


void TDialogueTreeTriggerDisableTree::Trigger() // FUNCTION: SHH 0x10d44d10 // FUNCTION: SHH360 0x82a88c00
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->DisableTree();
}




TDialogueTreeTriggerEnableTree::TDialogueTreeTriggerEnableTree() // FUNCTION: SHH 0x10d44d50 // FUNCTION: SHH360 0x82a88c20
{
}


void TDialogueTreeTriggerEnableTree::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44d70 // FUNCTION: SHH360 0x82a88ce8
{
}


void TDialogueTreeTriggerEnableTree::Trigger() // FUNCTION: SHH 0x10d44d80 // FUNCTION: SHH360 0x82a88cf0
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->EnableTree();
}




TDialogueTreeTriggerChangeFirstConversation::TDialogueTreeTriggerChangeFirstConversation() // FUNCTION: SHH 0x10d44dc0 // FUNCTION: SHH360 0x82a88d10
{
}


void TDialogueTreeTriggerChangeFirstConversation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44e20 // FUNCTION: SHH360 0x82a93f60
{
	f.XML_Attr("NewFirstConversation", m_newFirstConversation);
}

void TDialogueTreeTriggerChangeFirstConversation::Trigger() // FUNCTION: SHH 0x10d44e50 // FUNCTION: SHH360 0x82a88de8
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->ChangeFirstConversation(m_newFirstConversation);
}




TDialogueTreeTriggerChangeFirstTopic::TDialogueTreeTriggerChangeFirstTopic() // FUNCTION: SHH 0x10d44ee0 // FUNCTION: SHH360 0x82a88e48
{
}


void TDialogueTreeTriggerChangeFirstTopic::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d44f40 // FUNCTION: SHH360 0x82a93f78
{
	f.XML_Attr("NewFirstTopic", m_newFirstTopic);
}

void TDialogueTreeTriggerChangeFirstTopic::Trigger() // FUNCTION: SHH 0x10d44f70 // FUNCTION: SHH360 0x82a88f20
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->ChangeFirstTopic(m_newFirstTopic);
}




TDialogueTreeTriggerChangeRefusal::TDialogueTreeTriggerChangeRefusal() // FUNCTION: SHH 0x10d45000 // FUNCTION: SHH360 0x82a88f80
{
}


void TDialogueTreeTriggerChangeRefusal::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d450a0 // FUNCTION: SHH360 0x82a93f90
{
	f.XML_Attr("NewRefusalDialogueType", m_newRefusalDialogueType);
	f.XML_Attr("NewRefusalDialogueTag", m_newRefusalDialogueTag);
	f.XML_Attr("NewRefusalLineID", m_newRefusalLineID);
	f.XML_Attr("NewRefusalSpeakerTag", m_newRefusalSpeakerTag);
	f.XML_Attr("NewRefusalListenerTag", m_newRefusalListenerTag);
}

void TDialogueTreeTriggerChangeRefusal::Trigger() // FUNCTION: SHH 0x10d45120 // FUNCTION: SHH360 0x82a89098
{
	IDialogueTreeManager::Instance()->GetActiveTree()->GetTreeData()->ChangeRefusal(m_newRefusalDialogueType, m_newRefusalDialogueTag, m_newRefusalLineID, m_newRefusalSpeakerTag, m_newRefusalListenerTag);
}

struct TDialogueTreeTrigger;
struct TDialogueTreeResponse;
struct TDialogueTreeTopic;
struct TDialogueTreeConversation;
struct TDialogueTreeVariableListener;
struct ICharacterSilentHill;
struct IDialogueTreePoint;

// FUNCTION: SHH 0x10d488b0 ??0?$TArray@PAUTDialogueTreeTrigger@@@@QAE@XZ // FUNCTION: SHH360 0x82a89578
// FUNCTION: SHH 0x10d48930 ??1?$TArray@PAUTDialogueTreeTrigger@@@@UAE@XZ // FUNCTION: SHH360 0x82a8e4e8
// FUNCTION: SHH 0x10d48a20 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeTrigger@@@@UAEXXZ // FUNCTION: SHH360 0x82a895d0
// FUNCTION: SHH 0x10d48a60 ?OnHeapReset@?$TArray@PAUTDialogueTreeTrigger@@@@UAEXXZ // FUNCTION: SHH360 0x82a8e560
// FUNCTION: SHH 0x10d48b20 ??0?$TArray@PAUTDialogueTreeResponse@@@@QAE@XZ // FUNCTION: SHH360 0x82a895f8
// FUNCTION: SHH 0x10d48ba0 ??1?$TArray@PAUTDialogueTreeResponse@@@@UAE@XZ // FUNCTION: SHH360 0x82a8e5c8
// FUNCTION: SHH 0x10d48c90 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeResponse@@@@UAEXXZ // FUNCTION: SHH360 0x82a89650
// FUNCTION: SHH 0x10d48cd0 ?OnHeapReset@?$TArray@PAUTDialogueTreeResponse@@@@UAEXXZ // FUNCTION: SHH360 0x82a8e640
// FUNCTION: SHH 0x10d48d90 ??0?$TArray@PAUTDialogueTreeTopic@@@@QAE@XZ // FUNCTION: SHH360 0x82a89678
// FUNCTION: SHH 0x10d48e10 ??1?$TArray@PAUTDialogueTreeTopic@@@@UAE@XZ // FUNCTION: SHH360 0x82a8e6a8
// FUNCTION: SHH 0x10d48f00 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeTopic@@@@UAEXXZ // FUNCTION: SHH360 0x82a896d0
// FUNCTION: SHH 0x10d48f40 ?OnHeapReset@?$TArray@PAUTDialogueTreeTopic@@@@UAEXXZ // FUNCTION: SHH360 0x82a8e720
// FUNCTION: SHH 0x10d49000 ??0?$TArray@PAUTDialogueTreeConversation@@@@QAE@XZ // FUNCTION: SHH360 0x82a896f8
// FUNCTION: SHH 0x10d49080 ??1?$TArray@PAUTDialogueTreeConversation@@@@UAE@XZ // FUNCTION: SHH360 0x82a8e788
// FUNCTION: SHH 0x10d49170 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeConversation@@@@UAEXXZ // FUNCTION: SHH360 0x82a89750
// FUNCTION: SHH 0x10d491b0 ?OnHeapReset@?$TArray@PAUTDialogueTreeConversation@@@@UAEXXZ // FUNCTION: SHH360 0x82a8e800
// FUNCTION: SHH 0x10d49270 ??0?$TArray@PAUTDialogueTreeVariableListener@@@@QAE@XZ // FUNCTION: SHH360 0x82a89778
// FUNCTION: SHH 0x10d492f0 ??1?$TArray@PAUTDialogueTreeVariableListener@@@@UAE@XZ // FUNCTION: SHH360 0x82a8e868
// FUNCTION: SHH 0x10d493e0 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeVariableListener@@@@UAEXXZ // FUNCTION: SHH360 0x82a897d0
// FUNCTION: SHH 0x10d49420 ?OnHeapReset@?$TArray@PAUTDialogueTreeVariableListener@@@@UAEXXZ // FUNCTION: SHH360 0x82a8e8e0
// FUNCTION: SHH 0x10d494e0 ??1?$IInstancePtr@UIEntity@@@@QAE@XZ // FUNCTION: SHH360 0x82a89808
// FUNCTION: SHH 0x10d4b330 ??0?$TArray@PAUICharacterSilentHill@@@@QAE@XZ // FUNCTION: SHH360 0x82a89900
// FUNCTION: SHH 0x10d4b3b0 ??1?$TArray@PAUICharacterSilentHill@@@@UAE@XZ // FUNCTION: SHH360 0x82a8e948
// FUNCTION: SHH 0x10d4b4a0 ?OnHeapSwitch@?$TArray@PAUICharacterSilentHill@@@@UAEXXZ // FUNCTION: SHH360 0x82a89958
// FUNCTION: SHH 0x10d4b4e0 ?OnHeapReset@?$TArray@PAUICharacterSilentHill@@@@UAEXXZ // FUNCTION: SHH360 0x82a8e9c0
// FUNCTION: SHH 0x10d4b5a0 ?Add@?$TArray@PAUICharacterSilentHill@@@@QAEHABQAUICharacterSilentHill@@@Z // FUNCTION: SHH360 0x82a91dd0
// FUNCTION: SHH 0x10d4b700 ?Remove@?$TArray@PAUICharacterSilentHill@@@@QAE_NH@Z // FUNCTION: SHH360 0x82a90c00
// FUNCTION: SHH 0x10d4b770 ??0?$TArray@PAUIDialogueTreePoint@@@@QAE@XZ // FUNCTION: SHH360 0x82a89980
// FUNCTION: SHH 0x10d4b7f0 ??1?$TArray@PAUIDialogueTreePoint@@@@UAE@XZ // FUNCTION: SHH360 0x82a8ea28
// FUNCTION: SHH 0x10d4b8e0 ?OnHeapSwitch@?$TArray@PAUIDialogueTreePoint@@@@UAEXXZ // FUNCTION: SHH360 0x82a899d8
// FUNCTION: SHH 0x10d4b920 ?OnHeapReset@?$TArray@PAUIDialogueTreePoint@@@@UAEXXZ // FUNCTION: SHH360 0x82a8eaa0
// FUNCTION: SHH 0x10d4b9e0 ?Add@?$TArray@PAUIDialogueTreePoint@@@@QAEHABQAUIDialogueTreePoint@@@Z // FUNCTION: SHH360 0x82a91eb0
// FUNCTION: SHH 0x10d4bb40 ?Remove@?$TArray@PAUIDialogueTreePoint@@@@QAE_NH@Z // FUNCTION: SHH360 0x82a90c60
// FUNCTION: SHH 0x10d4bc20 ??_G?$TArray@PAUTDialogueTreeTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8eb08
// FUNCTION: SHH 0x10d4bc60 ??_E?$TArray@PAUTDialogueTreeResponse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8eb58
// FUNCTION: SHH 0x10d4bca0 ??_G?$TArray@PAUTDialogueTreeTopic@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8eba8
// FUNCTION: SHH 0x10d4bce0 ??_E?$TArray@PAUTDialogueTreeConversation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8ebf8
// FUNCTION: SHH 0x10d4bd20 ??_G?$TArray@PAUTDialogueTreeVariableListener@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8ec48
// FUNCTION: SHH 0x10d4bda0 ??_G?$TArray@PAUICharacterSilentHill@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8ec98
// FUNCTION: SHH 0x10d4bde0 ??_G?$TArray@PAUIDialogueTreePoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8ece8
// FUNCTION: SHH 0x10d4be20 ?Clear@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXXZ // FUNCTION: SHH360 0x82a8ed38
// FUNCTION: SHH 0x10d4bea0 ?At@?$TArray@PAUTDialogueTreeTrigger@@@@QAEAAPAUTDialogueTreeTrigger@@H@Z // FUNCTION: SHH360 0x82a89a50
// FUNCTION: SHH 0x10d4bf90 ?At@?$TArray@PAUTDialogueTreeTrigger@@@@QBEABQAUTDialogueTreeTrigger@@H@Z // FUNCTION: SHH360 0x82a89ad8
// FUNCTION: SHH 0x10d4c080 ?Clear@?$TArray@PAUTDialogueTreeResponse@@@@QAEXXZ // FUNCTION: SHH360 0x82a8ed80
// FUNCTION: SHH 0x10d4c100 ?At@?$TArray@PAUTDialogueTreeResponse@@@@QAEAAPAUTDialogueTreeResponse@@H@Z // FUNCTION: SHH360 0x82a89b80
// FUNCTION: SHH 0x10d4c1f0 ?At@?$TArray@PAUTDialogueTreeResponse@@@@QBEABQAUTDialogueTreeResponse@@H@Z // FUNCTION: SHH360 0x82a89c08
// FUNCTION: SHH 0x10d4c2e0 ?Clear@?$TArray@PAUTDialogueTreeTopic@@@@QAEXXZ // FUNCTION: SHH360 0x82a8ee70
// FUNCTION: SHH 0x10d4c360 ?At@?$TArray@PAUTDialogueTreeTopic@@@@QAEAAPAUTDialogueTreeTopic@@H@Z // FUNCTION: SHH360 0x82a89cb0
// FUNCTION: SHH 0x10d4c450 ?At@?$TArray@PAUTDialogueTreeTopic@@@@QBEABQAUTDialogueTreeTopic@@H@Z // FUNCTION: SHH360 0x82a89d38
// FUNCTION: SHH 0x10d4c540 ?Clear@?$TArray@PAUTDialogueTreeConversation@@@@QAEXXZ // FUNCTION: SHH360 0x82a8ef60
// FUNCTION: SHH 0x10d4c5c0 ?At@?$TArray@PAUTDialogueTreeConversation@@@@QAEAAPAUTDialogueTreeConversation@@H@Z // FUNCTION: SHH360 0x82a89de0
// FUNCTION: SHH 0x10d4c6b0 ?At@?$TArray@PAUTDialogueTreeConversation@@@@QBEABQAUTDialogueTreeConversation@@H@Z // FUNCTION: SHH360 0x82a89e68
// FUNCTION: SHH 0x10d4c7a0 ?Clear@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXXZ // FUNCTION: SHH360 0x82a8efa8
// FUNCTION: SHH 0x10d4c820 ?At@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEAAPAUTDialogueTreeVariableListener@@H@Z // FUNCTION: SHH360 0x82a89f10
// FUNCTION: SHH 0x10d4cf40 ?Add@?$TArray@PAUTDialogueTreeResponse@@@@QAEHABQAUTDialogueTreeResponse@@@Z // FUNCTION: SHH360 0x82a920a8
// FUNCTION: SHH 0x10d4d7b0 ?Add@?$TArray@PAUTDialogueTreeTopic@@@@QAEHABQAUTDialogueTreeTopic@@@Z // FUNCTION: SHH360 0x82a92188
// FUNCTION: SHH 0x10d4f1c0 ?At@?$TArray@PAUICharacterSilentHill@@@@QAEAAPAUICharacterSilentHill@@H@Z // FUNCTION: SHH360 0x82a8a120
// FUNCTION: SHH 0x10d4f2b0 ?Erase@?$TArray@PAUICharacterSilentHill@@@@QAEXPAPAUICharacterSilentHill@@0@Z // FUNCTION: SHH360 0x82a8f020
// FUNCTION: SHH 0x10d4f390 ?Expand@?$TArray@PAUICharacterSilentHill@@@@AAEXH@Z // FUNCTION: SHH360 0x82a90fd0
// FUNCTION: SHH 0x10d4f430 ?MoveToNewBuffer@?$TArray@PAUICharacterSilentHill@@@@AAEXXZ // FUNCTION: SHH360 0x82a8f0c8
// FUNCTION: SHH 0x10d4f4e0 ?At@?$TArray@PAUIDialogueTreePoint@@@@QAEAAPAUIDialogueTreePoint@@H@Z // FUNCTION: SHH360 0x82a8a1c8
// FUNCTION: SHH 0x10d4f5d0 ?Erase@?$TArray@PAUIDialogueTreePoint@@@@QAEXPAPAUIDialogueTreePoint@@0@Z // FUNCTION: SHH360 0x82a8f158
// FUNCTION: SHH 0x10d4f6b0 ?Expand@?$TArray@PAUIDialogueTreePoint@@@@AAEXH@Z // FUNCTION: SHH360 0x82a91078
// FUNCTION: SHH 0x10d4f750 ?MoveToNewBuffer@?$TArray@PAUIDialogueTreePoint@@@@AAEXXZ // FUNCTION: SHH360 0x82a8f200
// FUNCTION: SHH 0x10d4fa90 ?Reset@?$TArray@PAUTDialogueTreeTopic@@@@QAEXXZ
// FUNCTION: SHH 0x10d4fbd0 ?Erase@?$TArray@PAUTDialogueTreeTopic@@@@QAEXPAPAUTDialogueTreeTopic@@0@Z // FUNCTION: SHH360 0x82a8eeb8
// FUNCTION: SHH 0x10d4fcb0 ?Add@?$TArray@PAUTDialogueTreeTrigger@@@@QAEHABQAUTDialogueTreeTrigger@@@Z // FUNCTION: SHH360 0x82a92310
// FUNCTION: SHH 0x10d4fe10 ?Expand@?$TArray@PAUTDialogueTreeResponse@@@@AAEXH@Z // FUNCTION: SHH360 0x82a91120
// FUNCTION: SHH 0x10d4feb0 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeResponse@@@@AAEXXZ // FUNCTION: SHH360 0x82a8f290
// FUNCTION: SHH 0x10d4ff60 ?Expand@?$TArray@PAUTDialogueTreeTopic@@@@AAEXH@Z // FUNCTION: SHH360 0x82a911c8
// FUNCTION: SHH 0x10d50000 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeTopic@@@@AAEXXZ // FUNCTION: SHH360 0x82a8f320
// FUNCTION: SHH 0x10d500b0 ??$Add@PBQAUTDialogueTreeTopic@@@?$TArray@PAUTDialogueTreeTopic@@@@QAEXPBQAUTDialogueTreeTopic@@0@Z
// FUNCTION: SHH 0x10d501d0 ?Add@?$TArray@PAUTDialogueTreeConversation@@@@QAEHABQAUTDialogueTreeConversation@@@Z // FUNCTION: SHH360 0x82a923f0
// FUNCTION: SHH 0x10d50410 ?Add@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEHABQAUTDialogueTreeVariableListener@@@Z // FUNCTION: SHH360 0x82a924d0
// FUNCTION: SHH 0x10d50c20 ?SetAllocLength@?$TArray@PAUICharacterSilentHill@@@@QAEXH@Z // FUNCTION: SHH360 0x82a8f400
// FUNCTION: SHH 0x10d50dd0 ?Allocate@?$TArray@PAUICharacterSilentHill@@@@CAPAPAUICharacterSilentHill@@H@Z // FUNCTION: SHH360 0x82a8a2c8
// FUNCTION: SHH 0x10d50e20 ?SetAllocLength@?$TArray@PAUIDialogueTreePoint@@@@QAEXH@Z // FUNCTION: SHH360 0x82a8f518
// FUNCTION: SHH 0x10d50fd0 ?Allocate@?$TArray@PAUIDialogueTreePoint@@@@CAPAPAUIDialogueTreePoint@@H@Z // FUNCTION: SHH360 0x82a8a2f8
// FUNCTION: SHH 0x10d51020 ?Expand@?$TArray@PAUTDialogueTreeTrigger@@@@AAEXH@Z // FUNCTION: SHH360 0x82a913a8
// FUNCTION: SHH 0x10d510c0 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeTrigger@@@@AAEXXZ // FUNCTION: SHH360 0x82a8f630
// FUNCTION: SHH 0x10d51170 ?SetAllocLength@?$TArray@PAUTDialogueTreeResponse@@@@QAEXH@Z // FUNCTION: SHH360 0x82a8f6c0
// FUNCTION: SHH 0x10d51320 ?Erase@?$TArray@PAUTDialogueTreeResponse@@@@QAEXPAPAUTDialogueTreeResponse@@0@Z // FUNCTION: SHH360 0x82a8edc8
// FUNCTION: SHH 0x10d51400 ?Allocate@?$TArray@PAUTDialogueTreeResponse@@@@CAPAPAUTDialogueTreeResponse@@H@Z // FUNCTION: SHH360 0x82a8a3a8
// FUNCTION: SHH 0x10d51450 ?SetAllocLength@?$TArray@PAUTDialogueTreeTopic@@@@QAEXH@Z // FUNCTION: SHH360 0x82a8f7d8
// FUNCTION: SHH 0x10d51600 ?Allocate@?$TArray@PAUTDialogueTreeTopic@@@@CAPAPAUTDialogueTreeTopic@@H@Z // FUNCTION: SHH360 0x82a8a3d0
// FUNCTION: SHH 0x10d51650 ?Reset@?$TArray@PAUTDialogueTreeConversation@@@@QAEXXZ
// FUNCTION: SHH 0x10d51790 ?Erase@?$TArray@PAUTDialogueTreeConversation@@@@QAEXPAPAUTDialogueTreeConversation@@0@Z // FUNCTION: SHH360 0x82a8cd68
// FUNCTION: SHH 0x10d51870 ?Expand@?$TArray@PAUTDialogueTreeConversation@@@@AAEXH@Z // FUNCTION: SHH360 0x82a91450
// FUNCTION: SHH 0x10d51910 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeConversation@@@@AAEXXZ // FUNCTION: SHH360 0x82a8f8f0
// FUNCTION: SHH 0x10d519c0 ?Reset@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXXZ
// FUNCTION: SHH 0x10d51b00 ?Erase@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXPAPAUTDialogueTreeVariableListener@@0@Z // FUNCTION: SHH360 0x82a8ce30
// FUNCTION: SHH 0x10d51be0 ?Expand@?$TArray@PAUTDialogueTreeVariableListener@@@@AAEXH@Z // FUNCTION: SHH360 0x82a914f8
// FUNCTION: SHH 0x10d51c80 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeVariableListener@@@@AAEXXZ // FUNCTION: SHH360 0x82a8f980
// FUNCTION: SHH 0x10d520e0 ?SetAllocLength@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXH@Z // FUNCTION: SHH360 0x82a8fb10
// FUNCTION: SHH 0x10d52290 ?Allocate@?$TArray@PAUTDialogueTreeTrigger@@@@CAPAPAUTDialogueTreeTrigger@@H@Z // FUNCTION: SHH360 0x82a8a490
// FUNCTION: SHH 0x10d522e0 ?SetAllocLength@?$TArray@PAUTDialogueTreeConversation@@@@QAEXH@Z // FUNCTION: SHH360 0x82a8fc28
// FUNCTION: SHH 0x10d52490 ?Allocate@?$TArray@PAUTDialogueTreeConversation@@@@CAPAPAUTDialogueTreeConversation@@H@Z // FUNCTION: SHH360 0x82a8a508
// FUNCTION: SHH 0x10d524e0 ??$Add@PBQAUTDialogueTreeConversation@@@?$TArray@PAUTDialogueTreeConversation@@@@QAEXPBQAUTDialogueTreeConversation@@0@Z
// FUNCTION: SHH 0x10d52520 ?SetAllocLength@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXH@Z // FUNCTION: SHH360 0x82a8fd40
// FUNCTION: SHH 0x10d526d0 ?Allocate@?$TArray@PAUTDialogueTreeVariableListener@@@@CAPAPAUTDialogueTreeVariableListener@@H@Z // FUNCTION: SHH360 0x82a8a530
// FUNCTION: SHH 0x10d52720 ??$Add@PBQAUTDialogueTreeVariableListener@@@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXPBQAUTDialogueTreeVariableListener@@0@Z
// FUNCTION: SHH 0x10d52aa0 ?Erase@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXPAPAUTDialogueTreeTrigger@@0@Z // FUNCTION: SHH360 0x82a8cca0

template TArray<TDialogueTreeTrigger*>::TArray();
template TArray<TDialogueTreeTrigger*>::~TArray();
template void TArray<TDialogueTreeTrigger*>::OnHeapSwitch();
template void TArray<TDialogueTreeTrigger*>::OnHeapReset();
template TArray<TDialogueTreeResponse*>::TArray();
template TArray<TDialogueTreeResponse*>::~TArray();
template void TArray<TDialogueTreeResponse*>::OnHeapSwitch();
template void TArray<TDialogueTreeResponse*>::OnHeapReset();
template TArray<TDialogueTreeTopic*>::TArray();
template TArray<TDialogueTreeTopic*>::~TArray();
template void TArray<TDialogueTreeTopic*>::OnHeapSwitch();
template void TArray<TDialogueTreeTopic*>::OnHeapReset();
template TArray<TDialogueTreeConversation*>::TArray();
template TArray<TDialogueTreeConversation*>::~TArray();
template void TArray<TDialogueTreeConversation*>::OnHeapSwitch();
template void TArray<TDialogueTreeConversation*>::OnHeapReset();
template TArray<TDialogueTreeVariableListener*>::TArray();
template TArray<TDialogueTreeVariableListener*>::~TArray();
template void TArray<TDialogueTreeVariableListener*>::OnHeapSwitch();
template void TArray<TDialogueTreeVariableListener*>::OnHeapReset();
template IInstancePtr<IEntity>::~IInstancePtr();
template TArray<ICharacterSilentHill*>::TArray();
template TArray<ICharacterSilentHill*>::~TArray();
template void TArray<ICharacterSilentHill*>::OnHeapSwitch();
template void TArray<ICharacterSilentHill*>::OnHeapReset();
template int TArray<ICharacterSilentHill*>::Add(ICharacterSilentHill* const&);
template bool TArray<ICharacterSilentHill*>::Remove(int);
template TArray<IDialogueTreePoint*>::TArray();
template TArray<IDialogueTreePoint*>::~TArray();
template void TArray<IDialogueTreePoint*>::OnHeapSwitch();
template void TArray<IDialogueTreePoint*>::OnHeapReset();
template int TArray<IDialogueTreePoint*>::Add(IDialogueTreePoint* const&);
template bool TArray<IDialogueTreePoint*>::Remove(int);
template void TArray<TDialogueTreeTrigger*>::Clear();
template TDialogueTreeTrigger*& TArray<TDialogueTreeTrigger*>::At(int);
template TDialogueTreeTrigger* const& TArray<TDialogueTreeTrigger*>::At(int)const ;
template void TArray<TDialogueTreeResponse*>::Clear();
template TDialogueTreeResponse*& TArray<TDialogueTreeResponse*>::At(int);
template TDialogueTreeResponse* const& TArray<TDialogueTreeResponse*>::At(int)const ;
template void TArray<TDialogueTreeTopic*>::Clear();
template TDialogueTreeTopic*& TArray<TDialogueTreeTopic*>::At(int);
template TDialogueTreeTopic* const& TArray<TDialogueTreeTopic*>::At(int)const ;
template void TArray<TDialogueTreeConversation*>::Clear();
template TDialogueTreeConversation*& TArray<TDialogueTreeConversation*>::At(int);
template TDialogueTreeConversation* const& TArray<TDialogueTreeConversation*>::At(int)const ;
template void TArray<TDialogueTreeVariableListener*>::Clear();
template TDialogueTreeVariableListener*& TArray<TDialogueTreeVariableListener*>::At(int);
template int TArray<TDialogueTreeResponse*>::Add(TDialogueTreeResponse* const&);
template int TArray<TDialogueTreeTopic*>::Add(TDialogueTreeTopic* const&);
template ICharacterSilentHill*& TArray<ICharacterSilentHill*>::At(int);
template void TArray<ICharacterSilentHill*>::Erase(ICharacterSilentHill**, ICharacterSilentHill**);
template void TArray<ICharacterSilentHill*>::Expand(int);
template void TArray<ICharacterSilentHill*>::MoveToNewBuffer();
template IDialogueTreePoint*& TArray<IDialogueTreePoint*>::At(int);
template void TArray<IDialogueTreePoint*>::Erase(IDialogueTreePoint**, IDialogueTreePoint**);
template void TArray<IDialogueTreePoint*>::Expand(int);
template void TArray<IDialogueTreePoint*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTopic*>::Reset();
template void TArray<TDialogueTreeTopic*>::Erase(TDialogueTreeTopic**, TDialogueTreeTopic**);
template int TArray<TDialogueTreeTrigger*>::Add(TDialogueTreeTrigger* const&);
template void TArray<TDialogueTreeResponse*>::Expand(int);
template void TArray<TDialogueTreeResponse*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTopic*>::Expand(int);
template void TArray<TDialogueTreeTopic*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTopic*>::Add<TDialogueTreeTopic* const*>(TDialogueTreeTopic* const*, TDialogueTreeTopic* const*);
template int TArray<TDialogueTreeConversation*>::Add(TDialogueTreeConversation* const&);
template int TArray<TDialogueTreeVariableListener*>::Add(TDialogueTreeVariableListener* const&);
template void TArray<ICharacterSilentHill*>::SetAllocLength(int);
template ICharacterSilentHill** TArray<ICharacterSilentHill*>::Allocate(int);
template void TArray<IDialogueTreePoint*>::SetAllocLength(int);
template IDialogueTreePoint** TArray<IDialogueTreePoint*>::Allocate(int);
template void TArray<TDialogueTreeTrigger*>::Expand(int);
template void TArray<TDialogueTreeTrigger*>::MoveToNewBuffer();
template void TArray<TDialogueTreeResponse*>::SetAllocLength(int);
template void TArray<TDialogueTreeResponse*>::Erase(TDialogueTreeResponse**, TDialogueTreeResponse**);
template TDialogueTreeResponse** TArray<TDialogueTreeResponse*>::Allocate(int);
template void TArray<TDialogueTreeTopic*>::SetAllocLength(int);
template TDialogueTreeTopic** TArray<TDialogueTreeTopic*>::Allocate(int);
template void TArray<TDialogueTreeConversation*>::Reset();
template void TArray<TDialogueTreeConversation*>::Erase(TDialogueTreeConversation**, TDialogueTreeConversation**);
template void TArray<TDialogueTreeConversation*>::Expand(int);
template void TArray<TDialogueTreeConversation*>::MoveToNewBuffer();
template void TArray<TDialogueTreeVariableListener*>::Reset();
template void TArray<TDialogueTreeVariableListener*>::Erase(TDialogueTreeVariableListener**, TDialogueTreeVariableListener**);
template void TArray<TDialogueTreeVariableListener*>::Expand(int);
template void TArray<TDialogueTreeVariableListener*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTrigger*>::SetAllocLength(int);
template TDialogueTreeTrigger** TArray<TDialogueTreeTrigger*>::Allocate(int);
template void TArray<TDialogueTreeConversation*>::SetAllocLength(int);
template TDialogueTreeConversation** TArray<TDialogueTreeConversation*>::Allocate(int);
template void TArray<TDialogueTreeConversation*>::Add<TDialogueTreeConversation* const*>(TDialogueTreeConversation* const*, TDialogueTreeConversation* const*);
template void TArray<TDialogueTreeVariableListener*>::SetAllocLength(int);
template TDialogueTreeVariableListener** TArray<TDialogueTreeVariableListener*>::Allocate(int);
template void TArray<TDialogueTreeVariableListener*>::Add<TDialogueTreeVariableListener* const*>(TDialogueTreeVariableListener* const*, TDialogueTreeVariableListener* const*);
template void TArray<TDialogueTreeTrigger*>::Erase(TDialogueTreeTrigger**, TDialogueTreeTrigger**);
// FUNCTION: SHH 0x10d49ed0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeConversation@@@@@@YAXAAU?$TArray@PAUTDialogueTreeConversation@@@@@Z // FUNCTION: SHH360 0x82a92c98
template void ClearAndDelete<TArray<TDialogueTreeConversation*> >(TArray<TDialogueTreeConversation*>&);
// FUNCTION: SHH 0x10d49fb0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeVariableListener@@@@@@YAXAAU?$TArray@PAUTDialogueTreeVariableListener@@@@@Z // FUNCTION: SHH360 0x82a92de0
template void ClearAndDelete<TArray<TDialogueTreeVariableListener*> >(TArray<TDialogueTreeVariableListener*>&);
// FUNCTION: SHH 0x10d4fb40 ?Add@?$TArray@PAUTDialogueTreeTopic@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeTopic*>::Add(TArray<TDialogueTreeTopic*> const&);
// FUNCTION: SHH 0x10d51700 ?Add@?$TArray@PAUTDialogueTreeConversation@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeConversation*>::Add(TArray<TDialogueTreeConversation*> const&);
// FUNCTION: SHH 0x10d51a70 ?Add@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeVariableListener*>::Add(TArray<TDialogueTreeVariableListener*> const&);
// FUNCTION: SHH 0x10d4f9b0 ??4?$TArray@PAUTDialogueTreeTopic@@@@QAEAAU0@ABU0@@Z
template TArray<TDialogueTreeTopic*>& TArray<TDialogueTreeTopic*>::operator=(TArray<TDialogueTreeTopic*> const&);
// FUNCTION: SHH 0x10d500f0 ??4?$TArray@PAUTDialogueTreeConversation@@@@QAEAAU0@ABU0@@Z
template TArray<TDialogueTreeConversation*>& TArray<TDialogueTreeConversation*>::operator=(TArray<TDialogueTreeConversation*> const&);
// FUNCTION: SHH 0x10d50330 ??4?$TArray@PAUTDialogueTreeVariableListener@@@@QAEAAU0@ABU0@@Z
template TArray<TDialogueTreeVariableListener*>& TArray<TDialogueTreeVariableListener*>::operator=(TArray<TDialogueTreeVariableListener*> const&);


// FUNCTION: SHH 0x10d494f0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeTrigger@@@@@@YAXAAU?$TArray@PAUTDialogueTreeTrigger@@@@@Z // FUNCTION: SHH360 0x82a90830
template void ClearAndDelete<TArray<TDialogueTreeTrigger*> >(TArray<TDialogueTreeTrigger*>&);
// FUNCTION: SHH 0x10d49710 ??$rtti_cast@UTDialogueTreeTriggerChangeTopic@@@@YAPAUTDialogueTreeTriggerChangeTopic@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a8c758
template TDialogueTreeTriggerChangeTopic* rtti_cast<TDialogueTreeTriggerChangeTopic>(TRTTI*);
// FUNCTION: SHH 0x10d49780 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeResponse@@@@@@YAXAAU?$TArray@PAUTDialogueTreeResponse@@@@@Z // FUNCTION: SHH360 0x82a92a10
template void ClearAndDelete<TArray<TDialogueTreeResponse*> >(TArray<TDialogueTreeResponse*>&);
// FUNCTION: SHH 0x10d499c0 ??0?$TArray@UTDialogueTreeUIData@@@@QAE@XZ // FUNCTION: SHH360 0x82a89870
template TArray<TDialogueTreeUIData>::TArray();
// FUNCTION: SHH 0x10d49a40 ??1?$TArray@UTDialogueTreeUIData@@@@UAE@XZ // FUNCTION: SHH360 0x82a90980
template TArray<TDialogueTreeUIData>::~TArray();
// FUNCTION: SHH 0x10d49b40 ?OnHeapSwitch@?$TArray@UTDialogueTreeUIData@@@@UAEXXZ // FUNCTION: SHH360 0x82a898c8
template void TArray<TDialogueTreeUIData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d49b80 ?OnHeapReset@?$TArray@UTDialogueTreeUIData@@@@UAEXXZ // FUNCTION: SHH360 0x82a90a20
template void TArray<TDialogueTreeUIData>::OnHeapReset();
// FUNCTION: SHH 0x10d49c50 ?Add@?$TArray@UTDialogueTreeUIData@@@@QAEHABUTDialogueTreeUIData@@@Z // FUNCTION: SHH360 0x82a92b80
template int TArray<TDialogueTreeUIData>::Add(TDialogueTreeUIData const&);
// FUNCTION: SHH 0x10d49e10 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeTopic@@@@@@YAXAAU?$TArray@PAUTDialogueTreeTopic@@@@@Z // FUNCTION: SHH360 0x82a90ab0
template void ClearAndDelete<TArray<TDialogueTreeTopic*> >(TArray<TDialogueTreeTopic*>&);
// FUNCTION: SHH 0x10d4bbb0 ??$rtti_cast@UIDialogueTreePoint@@@@YAPAUIDialogueTreePoint@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a8c7d8
template IDialogueTreePoint* rtti_cast<IDialogueTreePoint>(TRTTI*);
// FUNCTION: SHH 0x10d4d4d0 ?Expand@?$TArray@UTDialogueTreeUIData@@@@AAEXH@Z // FUNCTION: SHH360 0x82a92268
template void TArray<TDialogueTreeUIData>::Expand(int);
// FUNCTION: SHH 0x10d4d570 ?MoveToNewBuffer@?$TArray@UTDialogueTreeUIData@@@@AAEXXZ // FUNCTION: SHH360 0x82a90f20
template void TArray<TDialogueTreeUIData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d4d660 ??$Destroy@PAUTDialogueTreeUIData@@@opt@@YAXPAUTDialogueTreeUIData@@0@Z // FUNCTION: SHH360 0x82a8eff0
template void opt::Destroy<TDialogueTreeUIData*>(TDialogueTreeUIData*, TDialogueTreeUIData*);
// FUNCTION: SHH 0x10d50570 ?SetAllocLength@?$TArray@UTDialogueTreeUIData@@@@QAEXH@Z // FUNCTION: SHH360 0x82a91270
template void TArray<TDialogueTreeUIData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d50750 ?Allocate@?$TArray@UTDialogueTreeUIData@@@@CAPAUTDialogueTreeUIData@@H@Z // FUNCTION: SHH360 0x82a8a2a0
template TDialogueTreeUIData* TArray<TDialogueTreeUIData>::Allocate(int);
// FUNCTION: SHH 0x10d51d30 ?Erase@?$TArray@UTDialogueTreeUIData@@@@QAEXPAUTDialogueTreeUIData@@0@Z // FUNCTION: SHH360 0x82a8fa10
template void TArray<TDialogueTreeUIData>::Erase(TDialogueTreeUIData*, TDialogueTreeUIData*);
// FUNCTION: SHH 0x10d52b80 ?CreateInstance@?$TScriptDefTemplate@UIDialogueTree@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a89160
template IInstance* TScriptDefTemplate<IDialogueTree>::CreateInstance();
// FUNCTION: SHH 0x10d52d00 ?GetTypeInfo@?$TScriptDefTemplate@UIDialogueTree@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a8c450
template TTypeInfoPrim TScriptDefTemplate<IDialogueTree>::GetTypeInfo();
// FUNCTION: SHH 0x10d52d30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDialogueTree@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a8c488
template IInstance* TScriptDefTemplate<IDialogueTree>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d52f20 ?CreateInstance@?$TScriptDefTemplate@UIDialogueTreePoint@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a89280
template IInstance* TScriptDefTemplate<IDialogueTreePoint>::CreateInstance();
// FUNCTION: SHH 0x10d530a0 ?GetTypeInfo@?$TScriptDefTemplate@UIDialogueTreePoint@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a8c580
template TTypeInfoPrim TScriptDefTemplate<IDialogueTreePoint>::GetTypeInfo();
// FUNCTION: SHH 0x10d530d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDialogueTreePoint@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a8c5b8
template IInstance* TScriptDefTemplate<IDialogueTreePoint>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d532c0 ?CreateInstance@?$TScriptDefTemplate@UIDialogueTreeManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a893b0
template IInstance* TScriptDefTemplate<IDialogueTreeManager>::CreateInstance();
// FUNCTION: SHH 0x10d53440 ?GetTypeInfo@?$TScriptDefTemplate@UIDialogueTreeManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a8c6d0
template TTypeInfoPrim TScriptDefTemplate<IDialogueTreeManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d53470 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDialogueTreeManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a90738
template IInstance* TScriptDefTemplate<IDialogueTreeManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d4bd60 ??_E?$TArray@UTDialogueTreeUIData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a90cc0
// FUNCTION: SHH 0x10d46b60 ??_ETDialogueTreeTopic@@UAEPAXI@Z // FUNCTION: SHH360 0x82a939a0
// FUNCTION: SHH 0x10d46bf0 ??1TDialogueTreeUIData@@QAE@XZ // FUNCTION: SHH360 0x82a87fd0
// FUNCTION: SHH 0x10d46e20 ??_GIDialogueTree@@UAEPAXI@Z // FUNCTION: SHH360 0x82a954e8
// FUNCTION: SHH 0x10d47030 ??_EIDialogueTreePoint@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8e348
// FUNCTION: SHH 0x10d47190 ??_EIDialogueTreeManager@@UAEPAXI@Z // FUNCTION: SHH360 0x82a91760
// FUNCTION: SHH 0x10d471f0 ??_ETDialogueTreeTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82a87d58
// FUNCTION: SHH 0x10d47430 ??_ETDialogueTreeTriggerStartConversation@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8bf58
// FUNCTION: SHH 0x10d47620 ??_GTDialogueTreeTriggerChangeTopic@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8bfd0
// FUNCTION: SHH 0x10d47810 ??_ETDialogueTreeTriggerGhostResponse@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c048
// FUNCTION: SHH 0x10d47850 ??1TDialogueTreeTriggerGhostResponse@@UAE@XZ // FUNCTION: SHH360 0x82a88738
// FUNCTION: SHH 0x10d47a30 ??_ETDialogueTreeTriggerUnghostResponse@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c0c8
// FUNCTION: SHH 0x10d47a70 ??1TDialogueTreeTriggerUnghostResponse@@UAE@XZ // FUNCTION: SHH360 0x82a88820
// FUNCTION: SHH 0x10d47c50 ??_ETDialogueTreeTriggerExitTree@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c148
// FUNCTION: SHH 0x10d47e20 ??_GTDialogueTreeTriggerGameObject@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c1b8
// FUNCTION: SHH 0x10d48010 ??_GTDialogueTreeTriggerDisableTree@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c230
// FUNCTION: SHH 0x10d481e0 ??_ETDialogueTreeTriggerEnableTree@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c2a0
// FUNCTION: SHH 0x10d483b0 ??_GTDialogueTreeTriggerChangeFirstConversation@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c310
// FUNCTION: SHH 0x10d485a0 ??_ETDialogueTreeTriggerChangeFirstTopic@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c388
// FUNCTION: SHH 0x10d48790 ??_ETDialogueTreeTriggerChangeRefusal@@UAEPAXI@Z // FUNCTION: SHH360 0x82a8c400
// FUNCTION: SHH 0x10d487d0 ??1TDialogueTreeTriggerChangeRefusal@@UAE@XZ // FUNCTION: SHH360 0x82a89028
// FUNCTION: SHH 0x10d52ed0 ??_E?$TScriptDefTemplate@UIDialogueTree@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a89488
// FUNCTION: SHH 0x10d53270 ??_G?$TScriptDefTemplate@UIDialogueTreePoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a894d8
// FUNCTION: SHH 0x10d53610 ??_G?$TScriptDefTemplate@UIDialogueTreeManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a89528

// Compiler-generated functions
// FUNCTION: SHH 0x10d51e20 ??$Move@PAUTDialogueTreeUIData@@PAU1@@opt@@YAXPAUTDialogueTreeUIData@@00@Z // FUNCTION: SHH360 0x82a8fae0


// FUNCTION: SHH 0x10d4a4b0 ??$Prop_AddInstPtr@UIEntity@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIEntity@@@@G@Z // FUNCTION: SHH360 0x82a92f48
template TProperty* TScriptDef::Prop_AddInstPtr<IEntity>(const char*, IInstancePtr<IEntity>&, unsigned short);

// Template instances and compiler-generated functions emitted by the recovered code.
// FUNCTION: SHH 0x10d495b0 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z // FUNCTION: SHH360 0x82a93730
// FUNCTION: SHH 0x10d49860 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z // FUNCTION: SHH360 0x82a95650
// FUNCTION: SHH 0x10d4a090 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z // FUNCTION: SHH360 0x82a96000
// FUNCTION: SHH 0x10d4a1f0 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z // FUNCTION: SHH360 0x82a956f0
// FUNCTION: SHH 0x10d4a350 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyFormatter@@QAEXABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z // FUNCTION: SHH360 0x82a95790
// FUNCTION: SHH 0x10d4c910 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z // FUNCTION: SHH360 0x82a92ff0
// FUNCTION: SHH 0x10d4ce50 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z // FUNCTION: SHH360 0x82a94ea0
// FUNCTION: SHH 0x10d4d6c0 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z // FUNCTION: SHH360 0x82a95e98
// FUNCTION: SHH 0x10d4dd40 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z // FUNCTION: SHH360 0x82a95008
// FUNCTION: SHH 0x10d4e260 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z // FUNCTION: SHH360 0x82a95170
// FUNCTION: SHH 0x10d52760 ??$Serialize@UTDialogueTreeData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82a961c0
template void TXMLPropertyTextStreamWriter::Serialize<TDialogueTreeData>(TXMLPropertyFormatter&, const char*, TDialogueTreeData&, TArchive&);

// FUNCTION: SHH 0x10d4ca00 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z // FUNCTION: SHH360 0x82a930a0
// FUNCTION: SHH 0x10d4d0a0 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z // FUNCTION: SHH360 0x82a94f50
// FUNCTION: SHH 0x10d4d910 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z // FUNCTION: SHH360 0x82a95f48
// FUNCTION: SHH 0x10d4de30 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z // FUNCTION: SHH360 0x82a950b8
// FUNCTION: SHH 0x10d4e350 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z // FUNCTION: SHH360 0x82a95220
// FUNCTION: SHH 0x10d4cb20 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z // FUNCTION: SHH360 0x82a90d10
#include "XMLDataLoader.hpp"
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<TDialogueTreeTrigger, TDialogueTreeTriggerSerializer>(TXMLPropertyFormatter&, TDialogueTreeTriggerSerializer const&, TArray<TDialogueTreeTrigger*>&, int);
// FUNCTION: SHH 0x10d4cd20 ??$XML_ElementInstanceList@UTDialogueTreeTrigger@@UTDialogueTreeTriggerSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTriggerSerializer@@AAU?$TArray@PAUTDialogueTreeTrigger@@@@H@Z // FUNCTION: SHH360 0x82a8c870
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<TDialogueTreeTrigger, TDialogueTreeTriggerSerializer>(TXMLPropertyFormatter&, TDialogueTreeTriggerSerializer const&, TArray<TDialogueTreeTrigger*>&, int);
// FUNCTION: SHH 0x10d4d1c0 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z // FUNCTION: SHH360 0x82a94028
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<TDialogueTreeResponse, TDialogueTreeResponseSerializer>(TXMLPropertyFormatter&, TDialogueTreeResponseSerializer const&, TArray<TDialogueTreeResponse*>&, int);
// FUNCTION: SHH 0x10d4d3b0 ??$XML_ElementInstanceList@UTDialogueTreeResponse@@UTDialogueTreeResponseSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeResponseSerializer@@AAU?$TArray@PAUTDialogueTreeResponse@@@@H@Z // FUNCTION: SHH360 0x82a94228
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<TDialogueTreeResponse, TDialogueTreeResponseSerializer>(TXMLPropertyFormatter&, TDialogueTreeResponseSerializer const&, TArray<TDialogueTreeResponse*>&, int);
// FUNCTION: SHH 0x10d4da30 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z // FUNCTION: SHH360 0x82a95a10
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<TDialogueTreeTopic, TDialogueTreeTopicSerializer>(TXMLPropertyFormatter&, TDialogueTreeTopicSerializer const&, TArray<TDialogueTreeTopic*>&, int);
// FUNCTION: SHH 0x10d4dc20 ??$XML_ElementInstanceList@UTDialogueTreeTopic@@UTDialogueTreeTopicSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeTopicSerializer@@AAU?$TArray@PAUTDialogueTreeTopic@@@@H@Z // FUNCTION: SHH360 0x82a95c58
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<TDialogueTreeTopic, TDialogueTreeTopicSerializer>(TXMLPropertyFormatter&, TDialogueTreeTopicSerializer const&, TArray<TDialogueTreeTopic*>&, int);
// FUNCTION: SHH 0x10d4df50 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z // FUNCTION: SHH360 0x82a94388
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<TDialogueTreeConversation, TDialogueTreeConversationSerializer>(TXMLPropertyFormatter&, TDialogueTreeConversationSerializer const&, TArray<TDialogueTreeConversation*>&, int);
// FUNCTION: SHH 0x10d4e140 ??$XML_ElementInstanceList@UTDialogueTreeConversation@@UTDialogueTreeConversationSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeConversationSerializer@@AAU?$TArray@PAUTDialogueTreeConversation@@@@H@Z // FUNCTION: SHH360 0x82a94588
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<TDialogueTreeConversation, TDialogueTreeConversationSerializer>(TXMLPropertyFormatter&, TDialogueTreeConversationSerializer const&, TArray<TDialogueTreeConversation*>&, int);
// FUNCTION: SHH 0x10d4e470 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z // FUNCTION: SHH360 0x82a946e8
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<TDialogueTreeVariableListener, TDialogueTreeVariableListenerSerializer>(TXMLPropertyFormatter&, TDialogueTreeVariableListenerSerializer const&, TArray<TDialogueTreeVariableListener*>&, int);
// FUNCTION: SHH 0x10d4e660 ??$XML_ElementInstanceList@UTDialogueTreeVariableListener@@UTDialogueTreeVariableListenerSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDialogueTreeVariableListenerSerializer@@AAU?$TArray@PAUTDialogueTreeVariableListener@@@@H@Z // FUNCTION: SHH360 0x82a94910
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<TDialogueTreeVariableListener, TDialogueTreeVariableListenerSerializer>(TXMLPropertyFormatter&, TDialogueTreeVariableListenerSerializer const&, TArray<TDialogueTreeVariableListener*>&, int);
// FUNCTION: SHH 0x10d4e780 ??$Res_DeserializeBinary@UTDialogueTreeData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82a967f8
template void* TXMLDataLoader::Res_DeserializeBinary<TDialogueTreeData>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d4ec90 ??$Res_DeserializeText@UTDialogueTreeData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82a96bd0
template void* TXMLDataLoader::Res_DeserializeText<TDialogueTreeData>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d507a0 ??$XML_DeserializeBinary@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTDialogueTreeData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82a964d0
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TDialogueTreeData>(TDialogueTreeData&, TArchive&);
// FUNCTION: SHH 0x10d509f0 ??$XML_DeserializeText@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTDialogueTreeData@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82a96b08
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TDialogueTreeData>(char const*, TDialogueTreeData&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10d50b20 ??$XML_SerializeBinary@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTDialogueTreeData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82a96658
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TDialogueTreeData>(TDialogueTreeData&, TArchive&);
// FUNCTION: SHH 0x10d51ee0 ??$Serialize@UTDialogueTreeData@@@TXMLPropertyFormatter@@AAEXPBDAAUTDialogueTreeData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82a96308
template void TXMLPropertyFormatter::Serialize<TDialogueTreeData>(char const*, TDialogueTreeData&, TArchive&);
// FUNCTION: SHH 0x10d51ff0 ??$XML_DeserializeText@UTDialogueTreeData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTDialogueTreeData@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82a96738
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TDialogueTreeData>(char const*, TDialogueTreeData&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10d528c0 ??$Deserialize@UTDialogueTreeData@@@TXMLPropertyFormatter@@AAEXPBDAAUTDialogueTreeData@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82a963a0
template void TXMLPropertyFormatter::Deserialize<TDialogueTreeData>(char const*, TDialogueTreeData&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10d4a570 ??$XML_Deserialize@UTDialogueTreeData@@@TXMLDataLoader@@SA_NPBDAAUTDialogueTreeData@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82a96cf0
template bool TXMLDataLoader::XML_Deserialize<TDialogueTreeData>(const char*, TDialogueTreeData&, const TFileName&, bool);
// FUNCTION: SHH 0x10d4e920 ??$XML_DeserializeDelegate@UTDialogueTreeData@@@TXMLDataLoader@@SA_NPBDAAUTDialogueTreeData@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82a89fa0
template bool TXMLDataLoader::XML_DeserializeDelegate<TDialogueTreeData>(const char*, TDialogueTreeData&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10d4ee50 ??$XML_SerializeBinaryOnlyIfNeeded@UTDialogueTreeData@@@TXMLDataLoader@@SAXAAUTDialogueTreeData@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82a968f8
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TDialogueTreeData>(TDialogueTreeData&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x10d4f800 ??4TDialogueTreeData@@QAEAAU0@ABU0@@Z

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82a87a78 ?SetDialogueTreeActive@TDialogueEngine@@QAAX_N@Z
// FUNCTION: SHH360 0x82a87a80 ?SetCameraInputLocked@ICameraControlManager@@QAAX_N@Z
// FUNCTION: SHH360 0x82a87a88 ?XML_GetName@TDialogueTreeVariableListener@@SAPBDXZ
// FUNCTION: SHH360 0x82a87a98 ?XML_GetName@TDialogueTreeConversation@@SAPBDXZ
// FUNCTION: SHH360 0x82a87ac8 ?XML_GetName@TDialogueTreeResponse@@SAPBDXZ
// FUNCTION: SHH360 0x82a87ad8 ?Ghost@TDialogueTreeResponse@@QAAXXZ
// FUNCTION: SHH360 0x82a87ae8 ?Unghost@TDialogueTreeResponse@@QAAXXZ
// FUNCTION: SHH360 0x82a87af8 ?IsGhosted@TDialogueTreeResponse@@QBA_NXZ
// FUNCTION: SHH360 0x82a87b00 ?IsExitResponse@TDialogueTreeResponse@@QBA_NXZ
// FUNCTION: SHH360 0x82a87b48 ?GetCommand@TDialogueTreeResponse@@QBA?AW4TDialogueTreeCommand@@XZ
// FUNCTION: SHH360 0x82a87b50 ?XML_GetName@TDialogueTreeTopic@@SAPBDXZ
// FUNCTION: SHH360 0x82a87b80 ?DisableTree@TDialogueTreeData@@QAAXXZ
// FUNCTION: SHH360 0x82a87b90 ?EnableTree@TDialogueTreeData@@QAAXXZ
// FUNCTION: SHH360 0x82a87ba0 ?ChangeFirstConversation@TDialogueTreeData@@QAAXUTIDString@@@Z
// FUNCTION: SHH360 0x82a87bd8 ?ChangeFirstTopic@TDialogueTreeData@@QAAXUTIDString@@@Z
// FUNCTION: SHH360 0x82a87c10 ?ChangeRefusal@TDialogueTreeData@@QAAXABUTString@@0000@Z
// FUNCTION: SHH360 0x82a87cb0 ?GetActiveTopic@TDialogueTreeData@@QBAPAUTDialogueTreeTopic@@XZ
// FUNCTION: SHH360 0x82a87cb8 ?GetActiveConversation@TDialogueTreeData@@QBAPAUTDialogueTreeConversation@@XZ
// FUNCTION: SHH360 0x82a87cc0 ?GetTreeData@IDialogueTree@@QBAPAUTDialogueTreeData@@XZ
// FUNCTION: SHH360 0x82a87cc8 ?GetRTTIName@IDialogueTreePoint@@SAPBDXZ
// FUNCTION: SHH360 0x82a87cd8 ?GetAllowedDistanceFromPlayer@IDialogueTreePoint@@QBAMXZ
// FUNCTION: SHH360 0x82a87ce0 ?Instance@IDialogueTreeManager@@SAPAU1@XZ
// FUNCTION: SHH360 0x82a87d38 ?XML_GetName@TDialogueTreeTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82a87dc8 ?XML_GetName@TDialogueTreeTriggerStartConversation@@SAPBDXZ
// FUNCTION: SHH360 0x82a87dd8 ?XML_GetName@TDialogueTreeTriggerChangeTopic@@SAPBDXZ
// FUNCTION: SHH360 0x82a87de8 ?GetRTTIName@TDialogueTreeTriggerChangeTopic@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e18 ?XML_GetName@TDialogueTreeTriggerGhostResponse@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e28 ?XML_GetName@TDialogueTreeTriggerUnghostResponse@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e38 ?XML_GetName@TDialogueTreeTriggerExitTree@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e48 ?XML_GetName@TDialogueTreeTriggerGameObject@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e58 ?XML_GetName@TDialogueTreeTriggerDisableTree@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e68 ?XML_GetName@TDialogueTreeTriggerEnableTree@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e78 ?XML_GetName@TDialogueTreeTriggerChangeFirstConversation@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e88 ?XML_GetName@TDialogueTreeTriggerChangeFirstTopic@@SAPBDXZ
// FUNCTION: SHH360 0x82a87e98 ?XML_GetName@TDialogueTreeTriggerChangeRefusal@@SAPBDXZ
// FUNCTION: SHH360 0x82a87ea8 ?SetDialogueTreeMode@TTC_DialogDirectorControl@@QAAX_N@Z
// FUNCTION: SHH360 0x82a87eb0 ?Dialogue_IsConversationEnabled@ICharacterSilentHill@@QBA_NXZ
// FUNCTION: SHH360 0x82a87fa0 ??0TDialogueTreeUIData@@QAA@XZ
// FUNCTION: SHH360 0x82a880f0 ??1?$TScriptDefTemplate@UIDialogueTree@@@@UAA@XZ
// FUNCTION: SHH360 0x82a88278 ??1?$TScriptDefTemplate@UIDialogueTreePoint@@@@UAA@XZ
// FUNCTION: SHH360 0x82a88340 ??1?$TScriptDefTemplate@UIDialogueTreeManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82a88570 ?GetRTTIName@TDialogueTreeTriggerStartConversation@@SAPBDXZ
// FUNCTION: SHH360 0x82a88590 ??1TDialogueTreeTriggerStartConversation@@UAA@XZ
// FUNCTION: SHH360 0x82a88658 ??1TDialogueTreeTriggerChangeTopic@@UAA@XZ
// FUNCTION: SHH360 0x82a88718 ?GetRTTIName@TDialogueTreeTriggerGhostResponse@@SAPBDXZ
// FUNCTION: SHH360 0x82a88800 ?GetRTTIName@TDialogueTreeTriggerUnghostResponse@@SAPBDXZ
// FUNCTION: SHH360 0x82a888d8 ?GetRTTIName@TDialogueTreeTriggerExitTree@@SAPBDXZ
// FUNCTION: SHH360 0x82a888f8 ??1TDialogueTreeTriggerExitTree@@UAA@XZ
// FUNCTION: SHH360 0x82a889d8 ?GetRTTIName@TDialogueTreeTriggerGameObject@@SAPBDXZ
// FUNCTION: SHH360 0x82a889f8 ??1TDialogueTreeTriggerGameObject@@UAA@XZ
// FUNCTION: SHH360 0x82a88b90 ?GetRTTIName@TDialogueTreeTriggerDisableTree@@SAPBDXZ
// FUNCTION: SHH360 0x82a88bb0 ??1TDialogueTreeTriggerDisableTree@@UAA@XZ
// FUNCTION: SHH360 0x82a88c80 ?GetRTTIName@TDialogueTreeTriggerEnableTree@@SAPBDXZ
// FUNCTION: SHH360 0x82a88ca0 ??1TDialogueTreeTriggerEnableTree@@UAA@XZ
// FUNCTION: SHH360 0x82a88d78 ?GetRTTIName@TDialogueTreeTriggerChangeFirstConversation@@SAPBDXZ
// FUNCTION: SHH360 0x82a88d98 ??1TDialogueTreeTriggerChangeFirstConversation@@UAA@XZ
// FUNCTION: SHH360 0x82a88eb0 ?GetRTTIName@TDialogueTreeTriggerChangeFirstTopic@@SAPBDXZ
// FUNCTION: SHH360 0x82a88ed0 ??1TDialogueTreeTriggerChangeFirstTopic@@UAA@XZ
// FUNCTION: SHH360 0x82a89008 ?GetRTTIName@TDialogueTreeTriggerChangeRefusal@@SAPBDXZ
// FUNCTION: SHH360 0x82a89118 ??0?$TScriptDefTemplate@UIDialogueTree@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a89238 ??0?$TScriptDefTemplate@UIDialogueTreePoint@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a89358 ??0?$TScriptDefTemplate@UIDialogueTreeManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a893a0 ?GetRTTIName@IDialogueTreeManager@@SAPBDXZ
// FUNCTION: SHH360 0x82a895f0 ?Length@?$TArray@PAUTDialogueTreeTrigger@@@@QBAHXZ
// FUNCTION: SHH360 0x82a89670 ?Length@?$TArray@PAUTDialogueTreeResponse@@@@QBAHXZ
// FUNCTION: SHH360 0x82a896f0 ?Length@?$TArray@PAUTDialogueTreeTopic@@@@QBAHXZ
// FUNCTION: SHH360 0x82a89770 ?Length@?$TArray@PAUTDialogueTreeConversation@@@@QBAHXZ
// FUNCTION: SHH360 0x82a897f0 ?Length@?$TArray@PAUTDialogueTreeVariableListener@@@@QBAHXZ
// FUNCTION: SHH360 0x82a897f8 ??0?$IInstancePtr@UIEntity@@@@QAA@XZ
// FUNCTION: SHH360 0x82a89810 ??4?$IInstancePtr@UIEntity@@@@QAAAAU0@PAUIEntity@@@Z
// FUNCTION: SHH360 0x82a89868 ?GetPtr@?$IInstancePtr@UIEntity@@@@QBAPAUIEntity@@XZ
// FUNCTION: SHH360 0x82a898e8 ??$?0UIEntity@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIEntity@@@@@Z
// FUNCTION: SHH360 0x82a89978 ?Length@?$TArray@PAUICharacterSilentHill@@@@QBAHXZ
// FUNCTION: SHH360 0x82a899f8 ?Length@?$TArray@PAUIDialogueTreePoint@@@@QBAHXZ
// FUNCTION: SHH360 0x82a89a00 ?IsPtrType@?$type_utils@UTDialogueTreeUIData@@@@SA_NXZ
// FUNCTION: SHH360 0x82a89a08 ?IsInGlobalHeap@?$type_utils@UTDialogueTreeUIData@@@@SA_NABUTDialogueTreeUIData@@@Z
// FUNCTION: SHH360 0x82a89a10 ?IsPtrType@?$type_utils@PAUICharacterSilentHill@@@@SA_NXZ
// FUNCTION: SHH360 0x82a89a18 ?IsInGlobalHeap@?$type_utils@PAUICharacterSilentHill@@@@SA_NPBUICharacterSilentHill@@@Z
// FUNCTION: SHH360 0x82a89a20 ?IsPtrType@?$type_utils@PAUIDialogueTreePoint@@@@SA_NXZ
// FUNCTION: SHH360 0x82a89a28 ?IsInGlobalHeap@?$type_utils@PAUIDialogueTreePoint@@@@SA_NPBUIDialogueTreePoint@@@Z
// FUNCTION: SHH360 0x82a89a30 ?Begin@?$TArray@PAUTDialogueTreeTrigger@@@@QAAPAPAUTDialogueTreeTrigger@@XZ
// FUNCTION: SHH360 0x82a89a38 ?End@?$TArray@PAUTDialogueTreeTrigger@@@@QAAPAPAUTDialogueTreeTrigger@@XZ
// FUNCTION: SHH360 0x82a89b60 ?Begin@?$TArray@PAUTDialogueTreeResponse@@@@QAAPAPAUTDialogueTreeResponse@@XZ
// FUNCTION: SHH360 0x82a89b68 ?End@?$TArray@PAUTDialogueTreeResponse@@@@QAAPAPAUTDialogueTreeResponse@@XZ
// FUNCTION: SHH360 0x82a89c90 ?Begin@?$TArray@PAUTDialogueTreeTopic@@@@QAAPAPAUTDialogueTreeTopic@@XZ
// FUNCTION: SHH360 0x82a89c98 ?End@?$TArray@PAUTDialogueTreeTopic@@@@QAAPAPAUTDialogueTreeTopic@@XZ
// FUNCTION: SHH360 0x82a89dc0 ?Begin@?$TArray@PAUTDialogueTreeConversation@@@@QAAPAPAUTDialogueTreeConversation@@XZ
// FUNCTION: SHH360 0x82a89dc8 ?End@?$TArray@PAUTDialogueTreeConversation@@@@QAAPAPAUTDialogueTreeConversation@@XZ
// FUNCTION: SHH360 0x82a89ef0 ?Begin@?$TArray@PAUTDialogueTreeVariableListener@@@@QAAPAPAUTDialogueTreeVariableListener@@XZ
// FUNCTION: SHH360 0x82a89ef8 ?End@?$TArray@PAUTDialogueTreeVariableListener@@@@QAAPAPAUTDialogueTreeVariableListener@@XZ
// FUNCTION: SHH360 0x82a89f98 ?Begin@?$TArray@UTDialogueTreeUIData@@@@QAAPAUTDialogueTreeUIData@@XZ
// FUNCTION: SHH360 0x82a8a100 ?Begin@?$TArray@PAUICharacterSilentHill@@@@QAAPAPAUICharacterSilentHill@@XZ
// FUNCTION: SHH360 0x82a8a108 ?End@?$TArray@PAUICharacterSilentHill@@@@QAAPAPAUICharacterSilentHill@@XZ
// FUNCTION: SHH360 0x82a8a1a8 ?Begin@?$TArray@PAUIDialogueTreePoint@@@@QAAPAPAUIDialogueTreePoint@@XZ
// FUNCTION: SHH360 0x82a8a1b0 ?End@?$TArray@PAUIDialogueTreePoint@@@@QAAPAPAUIDialogueTreePoint@@XZ
// FUNCTION: SHH360 0x82a8a250 ?IsPtrType@?$type_utils@PAUTDialogueTreeResponse@@@@SA_NXZ
// FUNCTION: SHH360 0x82a8a258 ?IsInGlobalHeap@?$type_utils@PAUTDialogueTreeResponse@@@@SA_NPBUTDialogueTreeResponse@@@Z
// FUNCTION: SHH360 0x82a8a260 ?IsPtrType@?$type_utils@PAUTDialogueTreeTopic@@@@SA_NXZ
// FUNCTION: SHH360 0x82a8a268 ?IsInGlobalHeap@?$type_utils@PAUTDialogueTreeTopic@@@@SA_NPBUTDialogueTreeTopic@@@Z
// FUNCTION: SHH360 0x82a8a270 ??$DestroyOpt@PAPAUTDialogueTreeTrigger@@@detail@opt@@YAXPAPAUTDialogueTreeTrigger@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a278 ??$DestroyOpt@PAPAUTDialogueTreeResponse@@@detail@opt@@YAXPAPAUTDialogueTreeResponse@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a280 ??$DestroyOpt@PAPAUTDialogueTreeTopic@@@detail@opt@@YAXPAPAUTDialogueTreeTopic@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a288 ??$DestroyOpt@PAPAUTDialogueTreeConversation@@@detail@opt@@YAXPAPAUTDialogueTreeConversation@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a290 ??$DestroyOpt@PAPAUTDialogueTreeVariableListener@@@detail@opt@@YAXPAPAUTDialogueTreeVariableListener@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a298 ?Length@?$TArray@UTDialogueTreeUIData@@@@QBAHXZ
// FUNCTION: SHH360 0x82a8a2f0 ??$DestroyOpt@PAPAUICharacterSilentHill@@@detail@opt@@YAXPAPAUICharacterSilentHill@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a320 ??$DestroyOpt@PAPAUIDialogueTreePoint@@@detail@opt@@YAXPAPAUIDialogueTreePoint@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a328 ??_GTDialogueTreeUIData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a8a378 ?IsPtrType@?$type_utils@PAUTDialogueTreeTrigger@@@@SA_NXZ
// FUNCTION: SHH360 0x82a8a380 ?IsInGlobalHeap@?$type_utils@PAUTDialogueTreeTrigger@@@@SA_NPBUTDialogueTreeTrigger@@@Z
// FUNCTION: SHH360 0x82a8a388 ?IsPtrType@?$type_utils@PAUTDialogueTreeConversation@@@@SA_NXZ
// FUNCTION: SHH360 0x82a8a390 ?IsInGlobalHeap@?$type_utils@PAUTDialogueTreeConversation@@@@SA_NPBUTDialogueTreeConversation@@@Z
// FUNCTION: SHH360 0x82a8a398 ?IsPtrType@?$type_utils@PAUTDialogueTreeVariableListener@@@@SA_NXZ
// FUNCTION: SHH360 0x82a8a3a0 ?IsInGlobalHeap@?$type_utils@PAUTDialogueTreeVariableListener@@@@SA_NPBUTDialogueTreeVariableListener@@@Z
// FUNCTION: SHH360 0x82a8a3f8 ??$UninitializedCopyOpt@PAPAUICharacterSilentHill@@PAPAU1@@detail@opt@@YAXPAPAUICharacterSilentHill@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a420 ??$UninitializedCopyOpt@PAPAUIDialogueTreePoint@@PAPAU1@@detail@opt@@YAXPAPAUIDialogueTreePoint@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a448 ??4TDialogueTreeUIData@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a8a4b8 ??$UninitializedCopyOpt@PAPAUTDialogueTreeResponse@@PAPAU1@@detail@opt@@YAXPAPAUTDialogueTreeResponse@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a4e0 ??$UninitializedCopyOpt@PAPAUTDialogueTreeTopic@@PAPAU1@@detail@opt@@YAXPAPAUTDialogueTreeTopic@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a558 ??$placement_new@UTDialogueTreeUIData@@U1@@@YAPAUTDialogueTreeUIData@@PAXABU0@@Z
// FUNCTION: SHH360 0x82a8a590 ??$Serialize@UTDialogueTreeData@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82a8a5a8 ??$MoveOpt@PAUICharacterSilentHill@@@detail@opt@@YAXPAPAUICharacterSilentHill@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a5c8 ??$MoveOpt@PAUIDialogueTreePoint@@@detail@opt@@YAXPAPAUIDialogueTreePoint@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a5e8 ??$UninitializedCopyOpt@PAPAUTDialogueTreeTrigger@@PAPAU1@@detail@opt@@YAXPAPAUTDialogueTreeTrigger@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a610 ??$MoveOpt@PAUTDialogueTreeResponse@@@detail@opt@@YAXPAPAUTDialogueTreeResponse@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a630 ??$MoveOpt@PAUTDialogueTreeTopic@@@detail@opt@@YAXPAPAUTDialogueTreeTopic@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a650 ??$UninitializedCopyOpt@PAPAUTDialogueTreeConversation@@PAPAU1@@detail@opt@@YAXPAPAUTDialogueTreeConversation@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a678 ??$UninitializedCopyOpt@PAPAUTDialogueTreeVariableListener@@PAPAU1@@detail@opt@@YAXPAPAUTDialogueTreeVariableListener@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a6a0 ??$Deserialize@UTDialogueTreeData@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82a8a6b8 ??$Deserialize@UTDialogueTreeData@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82a8a6d0 ??$Deserialize@UTDialogueTreeData@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82a8a6e8 ??$MoveOpt@PAUTDialogueTreeTrigger@@@detail@opt@@YAXPAPAUTDialogueTreeTrigger@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a708 ??$MoveOpt@PAUTDialogueTreeConversation@@@detail@opt@@YAXPAPAUTDialogueTreeConversation@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a728 ??$MoveOpt@PAUTDialogueTreeVariableListener@@@detail@opt@@YAXPAPAUTDialogueTreeVariableListener@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a8a748 ?GetRTTI@IDialogueTreePoint@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8a780 ?GetRTTI@IDialogueTreeManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8a7b8 ?GetRTTI@TDialogueTreeTriggerStartConversation@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8a8f8 ?GetRTTI@TDialogueTreeTriggerChangeTopic@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8aa38 ?GetRTTI@TDialogueTreeTriggerGhostResponse@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8ab78 ?GetRTTI@TDialogueTreeTriggerUnghostResponse@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8acb8 ?GetRTTI@TDialogueTreeTriggerExitTree@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8adf8 ?GetRTTI@TDialogueTreeTriggerGameObject@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8af38 ?GetRTTI@TDialogueTreeTriggerDisableTree@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8b078 ?GetRTTI@TDialogueTreeTriggerEnableTree@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8b1b8 ?GetRTTI@TDialogueTreeTriggerChangeFirstConversation@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8b2f8 ?GetRTTI@TDialogueTreeTriggerChangeFirstTopic@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8b438 ?GetRTTI@TDialogueTreeTriggerChangeRefusal@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a8c708 ??A?$TArray@PAUTDialogueTreeTrigger@@@@QAAAAPAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH360 0x82a8c710 ??A?$TArray@PAUTDialogueTreeTrigger@@@@QBAABQAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH360 0x82a8c718 ??A?$TArray@PAUTDialogueTreeResponse@@@@QAAAAPAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH360 0x82a8c720 ??A?$TArray@PAUTDialogueTreeResponse@@@@QBAABQAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH360 0x82a8c728 ??A?$TArray@PAUTDialogueTreeTopic@@@@QAAAAPAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH360 0x82a8c730 ??A?$TArray@PAUTDialogueTreeTopic@@@@QBAABQAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH360 0x82a8c738 ??A?$TArray@PAUTDialogueTreeConversation@@@@QAAAAPAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH360 0x82a8c740 ??A?$TArray@PAUTDialogueTreeConversation@@@@QBAABQAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH360 0x82a8c748 ??A?$TArray@PAUTDialogueTreeVariableListener@@@@QAAAAPAUTDialogueTreeVariableListener@@H@Z
// FUNCTION: SHH360 0x82a8c7c8 ??A?$TArray@PAUICharacterSilentHill@@@@QAAAAPAUICharacterSilentHill@@H@Z
// FUNCTION: SHH360 0x82a8c7d0 ??A?$TArray@PAUIDialogueTreePoint@@@@QAAAAPAUIDialogueTreePoint@@H@Z
// FUNCTION: SHH360 0x82a8c848 ??$Destroy@PAPAUTDialogueTreeTrigger@@@opt@@YAXPAPAUTDialogueTreeTrigger@@0@Z
// FUNCTION: SHH360 0x82a8c850 ??$Destroy@PAPAUTDialogueTreeResponse@@@opt@@YAXPAPAUTDialogueTreeResponse@@0@Z
// FUNCTION: SHH360 0x82a8c858 ??$Destroy@PAPAUTDialogueTreeTopic@@@opt@@YAXPAPAUTDialogueTreeTopic@@0@Z
// FUNCTION: SHH360 0x82a8c860 ??$Destroy@PAPAUTDialogueTreeConversation@@@opt@@YAXPAPAUTDialogueTreeConversation@@0@Z
// FUNCTION: SHH360 0x82a8c868 ??$Destroy@PAPAUTDialogueTreeVariableListener@@@opt@@YAXPAPAUTDialogueTreeVariableListener@@0@Z
// FUNCTION: SHH360 0x82a8c9e0 ?End@?$TArray@UTDialogueTreeUIData@@@@QAAPAUTDialogueTreeUIData@@XZ
// FUNCTION: SHH360 0x82a8c9f8 ??$Destroy@PAPAUICharacterSilentHill@@@opt@@YAXPAPAUICharacterSilentHill@@0@Z
// FUNCTION: SHH360 0x82a8ca00 ??$Destroy@PAPAUIDialogueTreePoint@@@opt@@YAXPAPAUIDialogueTreePoint@@0@Z
// FUNCTION: SHH360 0x82a8ca08 ??$DestroyOpt@PAUTDialogueTreeUIData@@@detail@opt@@YAXPAUTDialogueTreeUIData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a8ca58 ??$UninitializedCopy@PAPAUICharacterSilentHill@@PAPAU1@@opt@@YAXPAPAUICharacterSilentHill@@00@Z
// FUNCTION: SHH360 0x82a8ca80 ??$UninitializedCopy@PAPAUIDialogueTreePoint@@PAPAU1@@opt@@YAXPAPAUIDialogueTreePoint@@00@Z
// FUNCTION: SHH360 0x82a8caa8 ??$UninitializedCopy@PAPAUTDialogueTreeResponse@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeResponse@@00@Z
// FUNCTION: SHH360 0x82a8cad0 ??$UninitializedCopy@PAPAUTDialogueTreeTopic@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeTopic@@00@Z
// FUNCTION: SHH360 0x82a8caf8 ??$UninitializedCopyOpt@PAUTDialogueTreeUIData@@PAU1@@detail@opt@@YAXPAUTDialogueTreeUIData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a8cb40 ??$Move@PAPAUICharacterSilentHill@@PAPAU1@@opt@@YAXPAPAUICharacterSilentHill@@00@Z
// FUNCTION: SHH360 0x82a8cb60 ??$Move@PAPAUIDialogueTreePoint@@PAPAU1@@opt@@YAXPAPAUIDialogueTreePoint@@00@Z
// FUNCTION: SHH360 0x82a8cb80 ??$UninitializedCopy@PAPAUTDialogueTreeTrigger@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeTrigger@@00@Z
// FUNCTION: SHH360 0x82a8cba8 ??$Move@PAPAUTDialogueTreeResponse@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeResponse@@00@Z
// FUNCTION: SHH360 0x82a8cbc8 ??$Move@PAPAUTDialogueTreeTopic@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeTopic@@00@Z
// FUNCTION: SHH360 0x82a8cbe8 ??$UninitializedCopy@PAPAUTDialogueTreeConversation@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeConversation@@00@Z
// FUNCTION: SHH360 0x82a8cc10 ??$UninitializedCopy@PAPAUTDialogueTreeVariableListener@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeVariableListener@@00@Z
// FUNCTION: SHH360 0x82a8cc38 ??$MoveOpt@PAUTDialogueTreeUIData@@PAU1@@detail@opt@@YAXPAUTDialogueTreeUIData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a8cd48 ??$Move@PAPAUTDialogueTreeTrigger@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeTrigger@@00@Z
// FUNCTION: SHH360 0x82a8ce10 ??$Move@PAPAUTDialogueTreeConversation@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeConversation@@00@Z
// FUNCTION: SHH360 0x82a8ced8 ??$Move@PAPAUTDialogueTreeVariableListener@@PAPAU1@@opt@@YAXPAPAUTDialogueTreeVariableListener@@00@Z
// FUNCTION: SHH360 0x82a8cef8 ?Dialogue_GetLinkedTree@IDialogueTreePoint@@QBAPAUIDialogueTree@@XZ
// FUNCTION: SHH360 0x82a8cf00 ?Dialogue_GetLinkedTree@ICharacterSilentHill@@QBAPAUIDialogueTree@@XZ
// FUNCTION: SHH360 0x82a8f3b0 ??$UninitializedCopy@PAUTDialogueTreeUIData@@PAU1@@opt@@YAXPAUTDialogueTreeUIData@@00@Z
// FUNCTION: SHH360 0x82a91f90 ??_GTDialogueTreeResponse@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a91ff8 ??_GTDialogueTreeConversation@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a92048 ??_GTDialogueTreeVariableListener@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a93458 ??_GTDialogueTreeData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a961b8 ??$Serialize@UTDialogueTreeData@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82a96298 ??$Serialize@UTDialogueTreeData@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82a962a0 ??$Deserialize@UTDialogueTreeData@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDialogueTreeData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82a879a8 static ValidateName

// FUNCTION: SHH360 0x831966d8 static ??__E__s_IDialogueTreeScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196748 static ??__E__s_IDialogueTreePointScriptDef@@YAXXZ
// FUNCTION: SHH360 0x831967b8 static ??__E__s_IDialogueTreeManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e04a0 static ??__F__s_IDialogueTreeScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e04b0 static ??__F__s_IDialogueTreePointScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e04c0 static ??__F__s_IDialogueTreeManagerScriptDef@@YAXXZ
