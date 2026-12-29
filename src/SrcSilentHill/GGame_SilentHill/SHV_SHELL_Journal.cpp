#include "StdDynArray.hpp"
#include "SHV_SHELL_Journal.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "GO.h"
#include "CommandManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"

























_UI::TUIObjectiveScript::TUIObjectiveScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d91210 // FUNCTION: SHH360 0x82ac7598
	: TUISilentHillScript(pMasterScript), m_bActive(false)
{
}

_UI::TUIObjectiveScript::~TUIObjectiveScript() // FUNCTION: SHH 0x10d91280 // FUNCTION: SHH360 0x82ac77a8
{
}


int _UI::TUIObjectiveScript::GetEntriesPerPage() const // FUNCTION: SHH 0x10d912f0 // FUNCTION: SHH360 0x82ac81b0
{
	TArray<TUITextScreenItem*> dObjectiveScreenItemList;
	GetObjectiveScreenItemList(dObjectiveScreenItemList);
	return dObjectiveScreenItemList.Length();
}


void _UI::TUIObjectiveScript::SetupLocalObjectiveList() // FUNCTION: SHH 0x10d91350 // FUNCTION: SHH360 0x82ac8228
{
	m_dLocalObjectiveList.Clear();

	TArray<TSilentHillObjective> dObjectiveList;
	static_cast<ISilentHillObjectiveManager*>(ISilentHillObjectiveManager::GetSingleton())->GetDatabase()->GetObjectiveList(dObjectiveList);

	for (int i = 0; i < dObjectiveList.Length(); ++i)
	{
		if (dObjectiveList[i].GetObjectiveState() != ObjectiveState_On)
			continue;

		m_dLocalObjectiveList.Add(dObjectiveList[i]);
	}

	if (m_dLocalObjectiveList.Length() < 1)
	{
		TSilentHillObjective dummyObjective(TIDStringLiteral("IDS_SHELL_NO_OBJECTIVES_AVAILABLE"), TIDStringLiteral("IDS_SHELL_NO_OBJECTIVES_AVAILABLE"));
		dummyObjective.SetObjectiveState(ObjectiveState_On);
		m_dLocalObjectiveList.Add(dummyObjective);
	}
}

void _UI::TUIObjectiveScript::UpdateCurrentPage() // FUNCTION: SHH 0x10d91500 // FUNCTION: SHH360 0x82ac83f8
{
	TArray<TUITextScreenItem *> dObjectiveScreenItemList;
	GetObjectiveScreenItemList(dObjectiveScreenItemList);

	for (int i = 0; i < dObjectiveScreenItemList.Length(); ++i)
		dObjectiveScreenItemList[i]->SetVisible(false);

	int screenItemListIndex = 0;
	for (int i = 0; i < m_dLocalObjectiveList.Length(); ++i)
	{
		if (screenItemListIndex >= dObjectiveScreenItemList.Length())
			break;

		dObjectiveScreenItemList[screenItemListIndex]->SetVisible(true);
		dObjectiveScreenItemList[screenItemListIndex]->SetText(m_dLocalObjectiveList[i].GetTextTag());

		switch (m_dLocalObjectiveList[i].GetObjectiveState())
		{
		case ObjectiveState_Complete:
			dObjectiveScreenItemList[screenItemListIndex]->SetTextColorName(TIDStringLiteral("Green"));
			break;
		case ObjectiveState_Failed:
			dObjectiveScreenItemList[screenItemListIndex]->SetTextColorName(TIDStringLiteral("Red"));
			break;
		case ObjectiveState_On:
			dObjectiveScreenItemList[screenItemListIndex]->SetTextColorName(TIDStringLiteral("White"));
			break;
		}
		++screenItemListIndex;
	}
}

void _UI::TUIObjectiveScript::Activate() // FUNCTION: SHH 0x10d91900 // FUNCTION: SHH360 0x82ac88a0
{
	if (IsActive())
		return;

	m_bActive = true;

	SetupLocalObjectiveList();
	UpdateCurrentPage();

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ObjectiveList_Activate"));

	if (pController)
		pController->Trigger(0);
}

void _UI::TUIObjectiveScript::Deactivate() // FUNCTION: SHH 0x10d919e0 // FUNCTION: SHH360 0x82ac6028
{
	if (!IsActive())
		return;

	m_bActive = false;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ObjectiveList_Deactivate"));

	if (pController)
		pController->Trigger(0);
}

void _UI::TUIObjectiveScript::GetObjectiveScreenItemList(TArray<_UI::TUITextScreenItem *>& dObjectiveScreenItemList) const // FUNCTION: SHH 0x10d91ab0 // FUNCTION: SHH360 0x82ac7d50
{
	TUIScreenItem* pObjectiveList = GetObjectiveListScreenItem();

	if (!pObjectiveList)
		return;

	TArray<TUIScreenItem *> dChildren;
	pObjectiveList->GetChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); i++)
	{
		TUITextScreenItem* pTextScreenItem = rtti_cast<TUITextScreenItem>(dChildren[i]);

		if (pTextScreenItem)
			dObjectiveScreenItemList.Add(pTextScreenItem);
	}
}

_UI::TUIScreenItem* _UI::TUIObjectiveScript::GetObjectiveListScreenItem() const // FUNCTION: SHH 0x10d91b80 // FUNCTION: SHH360 0x82ac60d8
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("ObjectiveList"));
}







_UI::TUIJournalScript::TUIJournalScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d91c30 // FUNCTION: SHH360 0x82ac77f0
	: TUISilentHillScript(pMasterScript), m_pCurrentPhoto(0), m_countdownUntilNextInput(0.0f), m_bActive(false)
{
}

_UI::TUIJournalScript::~TUIJournalScript() // FUNCTION: SHH 0x10d91cc0 // FUNCTION: SHH360 0x82ac7a28
{
}


bool _UI::TUIJournalScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10d91d40 // FUNCTION: SHH360 0x82ac9140
{
	if (scriptMessage == TIDStringLiteral("Clues"))
	{
		Activate(JournalEntryType_Clue);
	}
	else if (scriptMessage == TIDStringLiteral("Notes"))
	{
		Activate(JournalEntryType_Note);
	}
	else if (scriptMessage == TIDStringLiteral("Combat"))
	{
		Activate(JournalEntryType_Combat);
	}
	else if (scriptMessage == TIDStringLiteral("Photos"))
	{
		Activate(JournalEntryType_Photo);
	}
	else if (scriptMessage == TIDStringLiteral("Drawings"))
	{
		Activate(JournalEntryType_Drawing);
	}
	else if (scriptMessage == TIDStringLiteral("Deactivate"))
	{
		Deactivate();
	}
	return true;
}

void _UI::TUIJournalScript::OnMapUnload() // FUNCTION: SHH 0x10d92260 // FUNCTION: SHH360 0x82ac5ce0
{
	if (IsActive())
		Deactivate();
}



void _UI::TUIJournalScript::Activate(EJournalEntryType eJournalEntryType) // FUNCTION: SHH 0x10d92290 // FUNCTION: SHH360 0x82ac90d0
{
	m_bActive = true;
	m_currentPage = 0;
	m_dPageList.Clear();

	PopulateLocalJournalEntryList(eJournalEntryType);
	UpdateJournalEntryScreenItems();
	UpdateArrows();
	UpdateEmptyText(eJournalEntryType);
}

void _UI::TUIJournalScript::Deactivate() // FUNCTION: SHH 0x10d922f0 // FUNCTION: SHH360 0x82ac5770
{
	if (!IsActive())
		return;

	m_bActive = false;
}

void _UI::TUIJournalScript::PopulateLocalJournalEntryList(EJournalEntryType eJournalEntryType) // FUNCTION: SHH 0x10d92320 // FUNCTION: SHH360 0x82ac8958
{
	m_dLocalJournalEntryList.Clear();

	TArray<TSilentHillJournalEntry> dEntireJournalEntryList;
	static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->GetDatabase()->GetJournalEntryList(dEntireJournalEntryList);

	for (int i = dEntireJournalEntryList.Length() - 1; i >= 0; --i)
	{
		if (dEntireJournalEntryList[i].GetJournalEntryType() != eJournalEntryType)
			continue;

		if (dEntireJournalEntryList[i].GetJournalEntryState() == JournalEntryState_Locked)
			continue;

		if (!IStandard->base.pIF->pStringTable->GetLocalText(dEntireJournalEntryList[i].GetTextTag(), 0).UnicodeString()[0])
			Warning(WARNING_LevelDesign, TString("Journal Entry with blank or invalid Text Tag"));

		m_dLocalJournalEntryList.Add(dEntireJournalEntryList[i]);
	}
}

void _UI::TUIJournalScript::UpdateJournalEntryScreenItems() // FUNCTION: SHH 0x10d925b0 // FUNCTION: SHH360 0x82ac8c38
{
	TArray<TUIWordWrappedTextScreenItem *> dJournalTextList;
	GetJournalTextList(dJournalTextList);

	int yPosition = 130;

	if (m_dPageList.Length() <= m_currentPage)
		CreatePage();

	ClearPhoto();

	int currentEntry = m_dPageList[m_currentPage].firstEntry;

	for (int i = 0; i < dJournalTextList.Length(); ++i)
	{
		dJournalTextList[i]->SetVisible(false);

		if (yPosition > 578)
			continue;

		if (currentEntry > m_dLocalJournalEntryList.Length() - 1)
			continue;

		dJournalTextList[i]->SetBaseYCoordinate(static_cast<float>(yPosition));
		dJournalTextList[i]->SetText(m_dLocalJournalEntryList[currentEntry].GetTextTag());

		yPosition += dJournalTextList[i]->GetNumberLines() * dJournalTextList[i]->GetLineSpacing();

		if (UpdatePhoto(m_dLocalJournalEntryList[currentEntry].GetEntryName()))
		{
			dJournalTextList[i]->SetVisible(true);
			yPosition += 578;
			++currentEntry;
			continue;
		}

		if (yPosition < 578)
		{
			dJournalTextList[i]->SetVisible(true);
			++currentEntry;
		}
		yPosition += 20;
	}

	m_dPageList[m_currentPage].lastEntry = currentEntry - 1;
}

void _UI::TUIJournalScript::CreatePage() // FUNCTION: SHH 0x10d92910 // FUNCTION: SHH360 0x82ac8bb8
{
	if (m_dPageList.Length() < 1)
		m_dPageList.Add(TJournalPage(0, 0));
	else
		m_dPageList.Add(TJournalPage(m_dPageList[m_currentPage - 1].lastEntry + 1, 0));
}


bool _UI::TUIJournalScript::IncrementPage() // FUNCTION: SHH 0x10d929a0 // FUNCTION: SHH360 0x82ac7020
{
	if (m_dPageList[m_currentPage].lastEntry >= m_dLocalJournalEntryList.Length() - 1)
		return false;

	++m_currentPage;

	TUIController* pController = GetJournalIncrementController();
	if (pController)
		pController->Trigger(0);

	return true;
}


bool _UI::TUIJournalScript::DecrementPage() // FUNCTION: SHH 0x10d92a20 // FUNCTION: SHH360 0x82ac70b8
{
	if (m_dPageList[m_currentPage].firstEntry <= 0)
		return false;

	--m_currentPage;

	TUIController* pController = GetJournalDecrementController();
	if (pController)
		pController->Trigger(0);

	return true;
}

bool _UI::TUIJournalScript::UpdatePhoto(const TIDString& photoName) // FUNCTION: SHH 0x10d92a90 // FUNCTION: SHH360 0x82ac6190
{
	m_pCurrentPhoto = rtti_cast<TUIMeshScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem(photoName));

	if (!m_pCurrentPhoto)
		return false;

	m_pCurrentPhoto->SetVisible(true);

	TUIControllerStreamGroup* pStreamGroup = m_pCurrentPhoto->GetStreamGroup();

	if (!pStreamGroup)
		return false;

	pStreamGroup->Trigger(0);

	return true;
}

void _UI::TUIJournalScript::ClearPhoto() // FUNCTION: SHH 0x10d92b80 // FUNCTION: SHH360 0x82ac5788
{
	if (!m_pCurrentPhoto)
		return;

	TUIControllerStreamGroup* pStreamGroup = m_pCurrentPhoto->GetStreamGroup();
	if (!pStreamGroup)
		return;
	pStreamGroup->Untrigger();
	m_pCurrentPhoto->SetVisible(false);
	m_pCurrentPhoto = 0;
}




void _UI::TUIJournalScript::UpdateArrows() // FUNCTION: SHH 0x10d92be0 // FUNCTION: SHH360 0x82ac6278
{
	TUIScreenItem* pLeftArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_LeftArrow"));
	TUIScreenItem* pRightArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_RightArrow"));

	if (pLeftArrow)
	{
		if (m_dPageList[m_currentPage].firstEntry <= 0)
			pLeftArrow->SetVisible(false);
		else
			pLeftArrow->SetVisible(true);
	}

	if (pRightArrow)
	{
		if (m_dPageList[m_currentPage].lastEntry >= m_dLocalJournalEntryList.Length() - 1)
			pRightArrow->SetVisible(false);
		else
			pRightArrow->SetVisible(true);
	}
}

void _UI::TUIJournalScript::UpdateEmptyText(EJournalEntryType eJournalEntryType) // FUNCTION: SHH 0x10d92d90 // FUNCTION: SHH360 0x82ac6400
{
	TUITextScreenItem* pScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_Empty_Text"));

	if (!pScreenItem)
		return;

	if (m_dLocalJournalEntryList.Length() != 0)
	{
		pScreenItem->SetVisible(false);
		return;
	}

	pScreenItem->SetVisible(true);

	switch (eJournalEntryType)
	{
	case JournalEntryType_Clue:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_CLUES"));
		break;
	case JournalEntryType_Note:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_NOTES"));
		break;
	case JournalEntryType_Combat:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_COMBAT_MANUAL"));
		break;
	case JournalEntryType_Photo:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_PHOTOS"));
		break;
	case JournalEntryType_Drawing:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_DRAWINGS"));
		break;
	}
}

void _UI::TUIJournalScript::Tick(float elapsed) // FUNCTION: SHH 0x10d93090 // FUNCTION: SHH360 0x82ac8fb8
{
	if (!IsActive())
		return;

	m_countdownUntilNextInput -= elapsed;

	if (m_countdownUntilNextInput > 0.0f)
		return;

	TInputStreamId inputStream = static_cast<TInputStreamId>(GetSilentHillScriptInterface()->GetPlayerInputStream());

	if (TGO::GetButton(TCommandId(0x26), inputStream, true) || TGO::GetControl(TCommandId(0x2a), inputStream) < -0.25f)
	{
		if (DecrementPage())
		{
			m_countdownUntilNextInput = 0.5f;
			UpdateJournalEntryScreenItems();
			UpdateArrows();
			return;
		}
	}

	if (TGO::GetButton(TCommandId(0x27), inputStream, true) || TGO::GetControl(TCommandId(0x2b), inputStream) > 0.25f)
	{
		if (IncrementPage())
		{
			m_countdownUntilNextInput = 0.5f;
			UpdateJournalEntryScreenItems();
			UpdateArrows();
			return;
		}
	}

#ifndef _XBOX
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		if (TGO::GetButton(0x4f, inputStream, true))
		{
			static TIDString hoverNames[2] = { TIDString("LeftArrowHover"), TIDString("RightArrowHover") };
			const int nCount = 2;
			int nFound = -1;
			for (int i = 0; i < nCount; ++i)
			{
				TUICursorHoverController* pHover = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(hoverNames[i]));
				if (pHover && pHover->IsHovering())
				{
					nFound = i;
					break;
				}
			}
			switch (nFound)
			{
			case 0:
				if (DecrementPage())
				{
					m_countdownUntilNextInput = 0.5f;
					UpdateJournalEntryScreenItems();
					UpdateArrows();
					return;
				}
				break;
			case 1:
				if (IncrementPage())
				{
					m_countdownUntilNextInput = 0.5f;
					UpdateJournalEntryScreenItems();
					UpdateArrows();
				}
				break;
			}
		}
	}
#endif
}

void _UI::TUIJournalScript::GetJournalTextList(TArray<_UI::TUIWordWrappedTextScreenItem *>& dJournalTextList) const // FUNCTION: SHH 0x10d93390 // FUNCTION: SHH360 0x82ac7f58
{
	TUIScreenItem* pContainer = GetJournalTextContainer();

	if (!pContainer)
		return;

	TArray<TUIScreenItem *> dChildren;
	pContainer->GetChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); i++)
	{
		dJournalTextList.Add(rtti_cast<TUIWordWrappedTextScreenItem>(dChildren[i]));
	}
}

_UI::TUIScreenItem* _UI::TUIJournalScript::GetJournalTextContainer() const // FUNCTION: SHH 0x10d93450 // FUNCTION: SHH360 0x82ac6650
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_Text_Container"));
}

_UI::TUIController* _UI::TUIJournalScript::GetJournalIncrementController() const // FUNCTION: SHH 0x10d93500 // FUNCTION: SHH360 0x82ac6708
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetController("IncrementJournal"));
}

_UI::TUIController* _UI::TUIJournalScript::GetJournalDecrementController() const // FUNCTION: SHH 0x10d935b0 // FUNCTION: SHH360 0x82ac67c0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetController("DecrementJournal"));
}




// FUNCTION: SHH 0x10d948e0 ??0?$TArray@PAUTUITextScreenItem@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x82ac5870
// FUNCTION: SHH 0x10d94960 ??1?$TArray@PAUTUITextScreenItem@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82ac69a0
// FUNCTION: SHH 0x10d94a50 ?OnHeapSwitch@?$TArray@PAUTUITextScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ac58c8
// FUNCTION: SHH 0x10d94a90 ?OnHeapReset@?$TArray@PAUTUITextScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ac6a18
// FUNCTION: SHH 0x10d94b50 ?Add@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEHABQAUTUITextScreenItem@_UI@@@Z // FUNCTION: SHH360 0x82ac7a78
// FUNCTION: SHH 0x10d94cb0 ??1?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82ac6a80
// FUNCTION: SHH 0x10d94da0 ?OnHeapSwitch@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ac5948
// FUNCTION: SHH 0x10d94de0 ?OnHeapReset@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ac6af8
// FUNCTION: SHH 0x10d94ea0 ?Add@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEHABQAUTUIWordWrappedTextScreenItem@_UI@@@Z // FUNCTION: SHH360 0x82ac7b58
// FUNCTION: SHH 0x10d95330 ?At@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEAAPAUTUITextScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x82ac5a68
// FUNCTION: SHH 0x10d95420 ?Expand@?$TArray@PAUTUITextScreenItem@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82ac7300
// FUNCTION: SHH 0x10d954c0 ?MoveToNewBuffer@?$TArray@PAUTUITextScreenItem@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82ac6c50
// FUNCTION: SHH 0x10d95570 ?At@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEAAPAUTUIWordWrappedTextScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x82ac5b10
// FUNCTION: SHH 0x10d95660 ?Expand@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82ac73a8
// FUNCTION: SHH 0x10d95700 ?MoveToNewBuffer@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82ac6ce0
// FUNCTION: SHH 0x10d95a30 ?SetAllocLength@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82ac6db0
// FUNCTION: SHH 0x10d95be0 ?Allocate@?$TArray@PAUTUITextScreenItem@_UI@@@@CAPAPAUTUITextScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x82ac5bc8
// FUNCTION: SHH 0x10d95c30 ?SetAllocLength@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82ac6ec8
// FUNCTION: SHH 0x10d95de0 ?Allocate@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@CAPAPAUTUIWordWrappedTextScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x82ac5bf8
// FUNCTION: SHH 0x10d95f30 ?Erase@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEXPAPAUTUITextScreenItem@_UI@@0@Z // FUNCTION: SHH360 0x82ac5e60
// FUNCTION: SHH 0x10d96010 ?Erase@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEXPAPAUTUIWordWrappedTextScreenItem@_UI@@0@Z // FUNCTION: SHH360 0x82ac5f28

template TArray<_UI::TUITextScreenItem*>::TArray();
template TArray<_UI::TUITextScreenItem*>::~TArray();
template void TArray<_UI::TUITextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUITextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUITextScreenItem*>::Add(_UI::TUITextScreenItem* const&);
template TArray<_UI::TUIWordWrappedTextScreenItem*>::~TArray();
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUIWordWrappedTextScreenItem*>::Add(_UI::TUIWordWrappedTextScreenItem* const&);
template _UI::TUITextScreenItem*& TArray<_UI::TUITextScreenItem*>::At(int);
template void TArray<_UI::TUITextScreenItem*>::Expand(int);
template void TArray<_UI::TUITextScreenItem*>::MoveToNewBuffer();
template _UI::TUIWordWrappedTextScreenItem*& TArray<_UI::TUIWordWrappedTextScreenItem*>::At(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::Expand(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUITextScreenItem*>::SetAllocLength(int);
template _UI::TUITextScreenItem** TArray<_UI::TUITextScreenItem*>::Allocate(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::SetAllocLength(int);
template _UI::TUIWordWrappedTextScreenItem** TArray<_UI::TUIWordWrappedTextScreenItem*>::Allocate(int);
template void TArray<_UI::TUITextScreenItem*>::Erase(_UI::TUITextScreenItem**, _UI::TUITextScreenItem**);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::Erase(_UI::TUIWordWrappedTextScreenItem**, _UI::TUIWordWrappedTextScreenItem**);
// FUNCTION: SHH 0x10d95040 ??_E?$TArray@PAUTUITextScreenItem@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac6bb0
// FUNCTION: SHH 0x10d95080 ??_G?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac6c00

// FUNCTION: SHH 0x10d94310 ?Clear@?$TArray@UTSilentHillObjective@@@@QAEXXZ // FUNCTION: SHH360 0x82ac7148
template void TArray<TSilentHillObjective>::Clear();
// FUNCTION: SHH 0x10d943a0 ?Clear@?$TArray@UTSilentHillJournalEntry@@@@QAEXXZ // FUNCTION: SHH360 0x82ac71d0
template void TArray<TSilentHillJournalEntry>::Clear();

// FUNCTION: SHH 0x10d940b0 ??_GTUIObjectiveScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac7ce0
// FUNCTION: SHH 0x10d94280 ??_ETUIJournalScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac7ee0
// FUNCTION: SHH 0x10d94430 ??0?$TArray@UTJournalPage@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x82ac57f0
template TArray<_UI::TJournalPage>::TArray();
// FUNCTION: SHH 0x10d944b0 ??1?$TArray@UTJournalPage@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82ac6878
template TArray<_UI::TJournalPage>::~TArray();
// FUNCTION: SHH 0x10d945c0 ?Clear@?$TArray@UTJournalPage@_UI@@@@QAEXXZ // FUNCTION: SHH360 0x82ac68f0
template void TArray<_UI::TJournalPage>::Clear();
// FUNCTION: SHH 0x10d94660 ?OnHeapSwitch@?$TArray@UTJournalPage@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ac5848
template void TArray<_UI::TJournalPage>::OnHeapSwitch();
// FUNCTION: SHH 0x10d946a0 ?OnHeapReset@?$TArray@UTJournalPage@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82ac6938
template void TArray<_UI::TJournalPage>::OnHeapReset();
// FUNCTION: SHH 0x10d94780 ?Add@?$TArray@UTJournalPage@_UI@@@@QAEHABUTJournalPage@_UI@@@Z // FUNCTION: SHH360 0x82ac80f0
template int TArray<_UI::TJournalPage>::Add(_UI::TJournalPage const&);
// FUNCTION: SHH 0x10d950c0 ?At@?$TArray@UTJournalPage@_UI@@@@QAEAAUTJournalPage@_UI@@H@Z // FUNCTION: SHH360 0x82ac59c0
template _UI::TJournalPage& TArray<_UI::TJournalPage>::At(int);
// FUNCTION: SHH 0x10d951b0 ?Expand@?$TArray@UTJournalPage@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82ac7c38
template void TArray<_UI::TJournalPage>::Expand(int);
// FUNCTION: SHH 0x10d95250 ?MoveToNewBuffer@?$TArray@UTJournalPage@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82ac7260
template void TArray<_UI::TJournalPage>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d957b0 ?SetAllocLength@?$TArray@UTJournalPage@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82ac7450
template void TArray<_UI::TJournalPage>::SetAllocLength(int);
// FUNCTION: SHH 0x10d959e0 ?Allocate@?$TArray@UTJournalPage@_UI@@@@CAPAUTJournalPage@_UI@@H@Z // FUNCTION: SHH360 0x82ac5b98
template _UI::TJournalPage* TArray<_UI::TJournalPage>::Allocate(int);
// FUNCTION: SHH 0x10d95e30 ?Erase@?$TArray@UTJournalPage@_UI@@@@QAEXPAUTJournalPage@_UI@@0@Z // FUNCTION: SHH360 0x82ac5d78
template void TArray<_UI::TJournalPage>::Erase(_UI::TJournalPage*, _UI::TJournalPage*);
// FUNCTION: SHH 0x10d95000 ??_G?$TArray@UTJournalPage@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ac6b60
// FUNCTION: SHH 0x10d940f0 ?GetTextTag@TSilentHillObjective@@QBE?AUTIDString@@XZ // FUNCTION: SHH360 0x82ac5710
// FUNCTION: SHH 0x10d942c0 ?GetTextTag@TSilentHillJournalEntry@@QBE?AUTIDString@@XZ // FUNCTION: SHH360 0x82ac5730

// FUNCTION: SHH360 0x82ac5750 ??0TJournalPage@_UI@@QAA@HH@Z
// FUNCTION: SHH360 0x82ac5760 ?IsActive@TUIObjectiveScript@_UI@@QBA_NXZ
// FUNCTION: SHH360 0x82ac5768 ?IsActive@TUIJournalScript@_UI@@IBA_NXZ
// FUNCTION: SHH360 0x82ac5868 ?Length@?$TArray@UTJournalPage@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x82ac58e8 ?Length@?$TArray@PAUTUITextScreenItem@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x82ac58f0 ??0?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAA@XZ
// FUNCTION: SHH360 0x82ac5968 ?Length@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x82ac5970 ?IsPtrType@?$type_utils@UTJournalPage@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x82ac5978 ?IsInGlobalHeap@?$type_utils@UTJournalPage@_UI@@@@SA_NABUTJournalPage@_UI@@@Z
// FUNCTION: SHH360 0x82ac5980 ?IsPtrType@?$type_utils@PAUTUITextScreenItem@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x82ac5988 ?IsInGlobalHeap@?$type_utils@PAUTUITextScreenItem@_UI@@@@SA_NPBUTUITextScreenItem@_UI@@@Z
// FUNCTION: SHH360 0x82ac5990 ?IsPtrType@?$type_utils@PAUTUIWordWrappedTextScreenItem@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x82ac5998 ?IsInGlobalHeap@?$type_utils@PAUTUIWordWrappedTextScreenItem@_UI@@@@SA_NPBUTUIWordWrappedTextScreenItem@_UI@@@Z
// FUNCTION: SHH360 0x82ac59a0 ?Begin@?$TArray@UTJournalPage@_UI@@@@QAAPAUTJournalPage@_UI@@XZ
// FUNCTION: SHH360 0x82ac59a8 ?End@?$TArray@UTJournalPage@_UI@@@@QAAPAUTJournalPage@_UI@@XZ
// FUNCTION: SHH360 0x82ac5a48 ?Begin@?$TArray@PAUTUITextScreenItem@_UI@@@@QAAPAPAUTUITextScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x82ac5a50 ?End@?$TArray@PAUTUITextScreenItem@_UI@@@@QAAPAPAUTUITextScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x82ac5af0 ?Begin@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAAPAPAUTUIWordWrappedTextScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x82ac5af8 ?End@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAAPAPAUTUIWordWrappedTextScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x82ac5bc0 ??$DestroyOpt@PAUTJournalPage@_UI@@@detail@opt@@YAXPAUTJournalPage@_UI@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ac5bf0 ??$DestroyOpt@PAPAUTUITextScreenItem@_UI@@@detail@opt@@YAXPAPAUTUITextScreenItem@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ac5c20 ??$DestroyOpt@PAPAUTUIWordWrappedTextScreenItem@_UI@@@detail@opt@@YAXPAPAUTUIWordWrappedTextScreenItem@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ac5c28 ??$UninitializedCopyOpt@PAPAUTUITextScreenItem@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUITextScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ac5c50 ??$UninitializedCopyOpt@PAPAUTUIWordWrappedTextScreenItem@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUIWordWrappedTextScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ac5c78 ??$placement_new@UTJournalPage@_UI@@U12@@@YAPAUTJournalPage@_UI@@PAXABU01@@Z
// FUNCTION: SHH360 0x82ac5ca0 ??$MoveOpt@PAUTUITextScreenItem@_UI@@@detail@opt@@YAXPAPAUTUITextScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ac5cc0 ??$MoveOpt@PAUTUIWordWrappedTextScreenItem@_UI@@@detail@opt@@YAXPAPAUTUIWordWrappedTextScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82ac5cf8 ??A?$TArray@UTJournalPage@_UI@@@@QAAAAUTJournalPage@_UI@@H@Z
// FUNCTION: SHH360 0x82ac5d00 ??A?$TArray@PAUTUITextScreenItem@_UI@@@@QAAAAPAUTUITextScreenItem@_UI@@H@Z
// FUNCTION: SHH360 0x82ac5d08 ??A?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAAAAPAUTUIWordWrappedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH360 0x82ac5d10 ??$Destroy@PAUTJournalPage@_UI@@@opt@@YAXPAUTJournalPage@_UI@@0@Z
// FUNCTION: SHH360 0x82ac5d18 ??$Destroy@PAPAUTUITextScreenItem@_UI@@@opt@@YAXPAPAUTUITextScreenItem@_UI@@0@Z
// FUNCTION: SHH360 0x82ac5d20 ??$Destroy@PAPAUTUIWordWrappedTextScreenItem@_UI@@@opt@@YAXPAPAUTUIWordWrappedTextScreenItem@_UI@@0@Z
// FUNCTION: SHH360 0x82ac5d28 ??$UninitializedCopy@PAPAUTUITextScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUITextScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x82ac5d50 ??$UninitializedCopy@PAPAUTUIWordWrappedTextScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUIWordWrappedTextScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x82ac5e28 ??$UninitializedCopyOpt@PAUTJournalPage@_UI@@PAU12@@detail@opt@@YAXPAUTJournalPage@_UI@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ac5f08 ??$Move@PAPAUTUITextScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUITextScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x82ac5fd0 ??$Move@PAPAUTUIWordWrappedTextScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUIWordWrappedTextScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x82ac5ff0 ??$MoveOpt@PAUTJournalPage@_UI@@PAU12@@detail@opt@@YAXPAUTJournalPage@_UI@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ac6d70 ??$UninitializedCopy@PAUTJournalPage@_UI@@PAU12@@opt@@YAXPAUTJournalPage@_UI@@00@Z
// FUNCTION: SHH360 0x82ac6fe0 ??$Move@PAUTJournalPage@_UI@@PAU12@@opt@@YAXPAUTJournalPage@_UI@@00@Z
// FUNCTION: SHH360 0x82ac7650 ?GetRTTIName@TUIObjectiveScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82ac7670 ?GetRTTI@TUIObjectiveScript@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ac78d0 ?GetRTTIName@TUIJournalScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82ac78f0 ?GetRTTI@TUIJournalScript@_UI@@SA?AUTTypeInfoPrim@@XZ
