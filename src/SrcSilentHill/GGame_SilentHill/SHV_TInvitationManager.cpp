#include "SHV_TInvitationManager.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
TInvitationManager::TInvitationManager() // FUNCTION: SHH 0x10ea6c00 // FUNCTION: SHH360 0x82b7fce0
{
}

TInvitationManager::~TInvitationManager() // FUNCTION: SHH 0x10ea6c30 // FUNCTION: SHH360 0x82b7fa90
{
	RemoveAll();
}

void TInvitationManager::Push(TIDString tidMessage, float disptime) // FUNCTION: SHH 0x10ea6c90 // STUB: SHH360 0x82b7fd28
{
	if (tidMessage.IsEmpty() || PushingTheSameTIDTwice(tidMessage))
		return;

	RemoveTopItemFromDisplay();

	RemoveExpiredItems();

	TInvitation newmsg;
	newmsg.msg = tidMessage;
	newmsg.disptime = disptime;

	m_msgStack.Push(newmsg);

	DisplayTopItem();
}

void TInvitationManager::Pop() // FUNCTION: SHH 0x10ea6db0 // FUNCTION: SHH360 0x82b7fe48
{
	if (!m_msgStack.Length())
		return;


	RemoveTopItemFromDisplay();
	m_msgStack.Pop();
	RemoveExpiredItems();
	DisplayTopItem();



}








void TInvitationManager::RemoveTopItemFromDisplay() // FUNCTION: SHH 0x10ea6e30 // STUB: SHH360 0x82b7f340
{



	_UI::IUIManager* pUIManager = _UI::IUIManager::Instance();

	if (m_msgStack.Length() && pUIManager)
	{
		if (m_msgStack.Top().disptime == 0.0 || (m_msgStack.Top().starttime + m_msgStack.Top().disptime) < TGO::GetTotalElapsedGameTimeWithPause())
		{
			int nRemaining = 10;
			while (pUIManager->UntriggerTip(m_msgStack.Top().msg) && nRemaining > 0) --nRemaining;
		}
	}
}

void TInvitationManager::DisplayTopItem() // FUNCTION: SHH 0x10ea6f00 // FUNCTION: SHH360 0x82b7fba0
{
	_UI::IUIManager* pUImgr = _UI::IUIManager::Instance();


	if (m_msgStack.Length())
	{
		if (pUImgr)
		{
			if (m_msgStack.Top().starttime > 0.0 && m_msgStack.Top().disptime > 0.0)
				return;
#ifdef _XBOX
			pUImgr->TriggerTip(m_msgStack.Top().msg, m_msgStack.Top().disptime, false, COMMAND_INVALID);
#else
			pUImgr->TriggerTip(m_msgStack.Top().msg, m_msgStack.Top().disptime, false, 93);
#endif
			TInvitation newtop = m_msgStack.Top();
			newtop.starttime = TGO::GetTotalElapsedGameTimeWithPause();
			m_msgStack.Pop();
			m_msgStack.Push(newtop);
		}
	}
}
bool TInvitationManager::PushingTheSameTIDTwice(TIDString newmsg) // FUNCTION: SHH 0x10ea7050 // FUNCTION: SHH360 0x82b7f440
{
	if (m_msgStack.Length())
	{
		if (newmsg == m_msgStack.Top().msg)
			return true;
	}
	return false;
}

void TInvitationManager::RemoveExpiredItems() // FUNCTION: SHH 0x10ea7150 // FUNCTION: SHH360 0x82b7f668
{



	_UI::IUIManager* pUIManager = _UI::IUIManager::Instance();


	if (m_msgStack.Length())
	{
		while (m_msgStack.Length() && m_msgStack.Top().disptime > 0.0 && (m_msgStack.Top().starttime + m_msgStack.Top().disptime) < TGO::GetTotalElapsedGameTimeWithPause())
		{
			m_msgStack.Pop();
		}
	}
}

void TInvitationManager::RemoveAll() // FUNCTION: SHH 0x10ea6df0
{
	int nRemaining = 10;
	while (m_msgStack.Length() && nRemaining > 0) { m_msgStack.Pop(); --nRemaining; }
}
// FUNCTION: SHH 0x10ea7350 ??1TInvitation@@QAE@XZ // FUNCTION: SHH360 0x82b7e9d0

// FUNCTION: SHH 0x10ea7780 ??0?$TArray@UTInvitation@@@@QAE@H@Z // FUNCTION: SHH360 0x82b7fb08
template TArray<TInvitation>::TArray(int);
// FUNCTION: SHH 0x10ea8230 // FUNCTION: SHH360 0x82b7eeb8
// FUNCTION: SHH 0x10ea82c0 // FUNCTION: SHH360 0x82b7eb60

// FUNCTION: SHH 0x10ea7370 ??1?$TArray@UTInvitation@@@@UAE@XZ // FUNCTION: SHH360 0x82b7eee8
template TArray<TInvitation>::~TArray();
// FUNCTION: SHH 0x10ea7470 ?OnHeapSwitch@?$TArray@UTInvitation@@@@UAEXXZ // FUNCTION: SHH360 0x82b7ef90
template void TArray<TInvitation>::OnHeapSwitch();
// FUNCTION: SHH 0x10ea74b0 ?OnHeapReset@?$TArray@UTInvitation@@@@UAEXXZ // FUNCTION: SHH360 0x82b7efb0
template void TArray<TInvitation>::OnHeapReset();
// FUNCTION: SHH 0x10ea7580 ??1?$TStack@UTInvitation@@@@UAE@XZ // FUNCTION: SHH360 0x82b7f048
template TStack<TInvitation>::~TStack();
// FUNCTION: SHH 0x10ea75b0 ?Pop@?$TStack@UTInvitation@@@@QAEXXZ // FUNCTION: SHH360 0x82b7f4d8
template void TStack<TInvitation>::Pop();
// FUNCTION: SHH 0x10ea7670 ?Top@?$TStack@UTInvitation@@@@QBEABUTInvitation@@XZ // FUNCTION: SHH360 0x82b7f058
template TInvitation const& TStack<TInvitation>::Top() const;
// FUNCTION: SHH 0x10ea78a0 ?Add@?$TArray@UTInvitation@@@@QAEHABUTInvitation@@@Z // FUNCTION: SHH360 0x82b7f8b8
template int TArray<TInvitation>::Add(TInvitation const&);
// FUNCTION: SHH 0x10ea7b10 ??$Destroy@PAUTInvitation@@@opt@@YAXPAUTInvitation@@0@Z // FUNCTION: SHH360 0x82b7ed40
template void opt::Destroy<TInvitation*>(TInvitation*, TInvitation*);
// FUNCTION: SHH 0x10ea7b70 ?SetLength@?$TArray@UTInvitation@@@@QAEXHABUTInvitation@@@Z // FUNCTION: SHH360 0x82b7f9b0
template void TArray<TInvitation>::SetLength(int, TInvitation const&);
// FUNCTION: SHH 0x10ea7cf0 ?At@?$TArray@UTInvitation@@@@QBEABUTInvitation@@H@Z // FUNCTION: SHH360 0x82b7ea00
template TInvitation const& TArray<TInvitation>::At(int) const;
// FUNCTION: SHH 0x10ea7de0 ?Erase@?$TArray@UTInvitation@@@@QAEXPAUTInvitation@@0@Z // FUNCTION: SHH360 0x82b7ed90
template void TArray<TInvitation>::Erase(TInvitation*, TInvitation*);
// FUNCTION: SHH 0x10ea7ee0 ?Expand@?$TArray@UTInvitation@@@@AAEXH@Z // FUNCTION: SHH360 0x82b7f578
template void TArray<TInvitation>::Expand(int);
// FUNCTION: SHH 0x10ea7f80 ?MoveToNewBuffer@?$TArray@UTInvitation@@@@AAEXXZ // FUNCTION: SHH360 0x82b7f180
template void TArray<TInvitation>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ea8040 ?SetAllocLength@?$TArray@UTInvitation@@@@QAEXH@Z // FUNCTION: SHH360 0x82b7f220
template void TArray<TInvitation>::SetAllocLength(int);
// FUNCTION: SHH 0x10ea81e0 ?Allocate@?$TArray@UTInvitation@@@@CAPAUTInvitation@@H@Z // FUNCTION: SHH360 0x82b7eb30
template TInvitation* TArray<TInvitation>::Allocate(int);
// FUNCTION: SHH 0x10ea76f0 ??_E?$TArray@UTInvitation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b7f0c8
// FUNCTION: SHH 0x10ea7730 ??_G?$TStack@UTInvitation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b7f118

// FUNCTION: SHH360 0x82b7e938 ??0TInvitation@@QAA@XZ
// FUNCTION: SHH360 0x82b7e978 ??0TInvitation@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b7e9d8 ?Length@?$TStack@UTInvitation@@@@QBAIXZ
// FUNCTION: SHH360 0x82b7e9e0 ?Begin@?$TArray@UTInvitation@@@@QAAPAUTInvitation@@XZ
// FUNCTION: SHH360 0x82b7e9e8 ?IsPtrType@?$type_utils@UTInvitation@@@@SA_NXZ
// FUNCTION: SHH360 0x82b7e9f0 ?IsInGlobalHeap@?$type_utils@UTInvitation@@@@SA_NABUTInvitation@@@Z
// FUNCTION: SHH360 0x82b7e9f8 ?Length@?$TArray@UTInvitation@@@@QBAHXZ
// FUNCTION: SHH360 0x82b7ea90 ??4TInvitation@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b7eae0 ??_GTInvitation@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b7ebc8 ?End@?$TArray@UTInvitation@@@@QAAPAUTInvitation@@XZ
// FUNCTION: SHH360 0x82b7ebe8 ?Back@?$TArray@UTInvitation@@@@QBAABUTInvitation@@XZ
// FUNCTION: SHH360 0x82b7ebf8 ?IsEmpty@?$TArray@UTInvitation@@@@QBA_NXZ
// FUNCTION: SHH360 0x82b7ec18 ??$DestroyOpt@PAUTInvitation@@@detail@opt@@YAXPAUTInvitation@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b7ec68 ??$UninitializedCopyOpt@PAUTInvitation@@PAU1@@detail@opt@@YAXPAUTInvitation@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b7ecd0 ??$MoveOpt@PAUTInvitation@@PAU1@@detail@opt@@YAXPAUTInvitation@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b7ed70 ?IsEmpty@?$TStack@UTInvitation@@@@QBA_NXZ
// FUNCTION: SHH360 0x82b7ee88 ??$UninitializedCopy@PAUTInvitation@@PAU1@@opt@@YAXPAUTInvitation@@00@Z
// FUNCTION: SHH360 0x82b7f178 ?Erase@?$TArray@UTInvitation@@@@QAAXPAUTInvitation@@@Z
// FUNCTION: SHH360 0x82b7fad0 ?Push@?$TStack@UTInvitation@@@@QAAXABUTInvitation@@@Z
// FUNCTION: SHH360 0x82b7fc98 ??0?$TStack@UTInvitation@@@@QAA@XZ
