#include "StdContainerManager.h"
#include "StdCriticalSection.h"
#include "StdMemory.h"
#ifdef _XBOX
#include "StdMem_Manager.h"
#endif
// GLOBAL: SHH 0x11a00bf8
TStdContainerManager* TStdContainerManager::s_pInstance;








TStdContainerManaged::TStdContainerManaged() : m_eManagedFlags(MANAGED_None) // FUNCTION: SHH 0x100a5a20 // FUNCTION: SHH360 0x827cefc0
{

}

TStdContainerManaged::~TStdContainerManaged() // FUNCTION: SHH 0x100a5a40 // FUNCTION: SHH360 0x827cefd8
{

}

void TStdContainerManaged::Managed_Register() // FUNCTION: SHH 0x100a5a60 // FUNCTION: SHH360 0x827d0190
{
	if (!TStdContainerManager::GetInstance())
		return;

	if (m_eManagedFlags & MANAGED_Ignore)
		return;

	if (Mem_IsInLevelHeap() && !Mem_DataIsInGlobalHeap(this))
		return;

	if (!(m_eManagedFlags & MANAGED_Registered))
		TStdContainerManager::GetInstance()->Register(this);







}

void TStdContainerManaged::Managed_UnRegister() // FUNCTION: SHH 0x100a5ac0 // FUNCTION: SHH360 0x827d0220
{
	if (!TStdContainerManager::GetInstance())
		return;

	if (m_eManagedFlags & MANAGED_Registered)
		TStdContainerManager::GetInstance()->UnRegister(this);






}

void TStdContainerManaged::Test() // FUNCTION: SHH 0x100a5b00 // FUNCTION: SHH360 0x827cefe8
{
}



TStdContainerManager::TStdContainerManager() // FUNCTION: SHH 0x100a5b10 // FUNCTION: SHH360 0x827cf760
{
	m_pCritSec = new TCriticalSection;
}

TStdContainerManager::~TStdContainerManager() // FUNCTION: SHH 0x100a5be0 // FUNCTION: SHH360 0x827cf7e0
{
	delete m_pCritSec;
}

void TStdContainerManager::OnHeapSwitch() // FUNCTION: SHH 0x100a5ca0 // FUNCTION: SHH360 0x827cf968
{

	m_bListDirty = false;




	int nCount = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			TStdContainerManaged* pContainer = it.pNode->object;
			if (pContainer->m_eManagedFlags & TStdContainerManaged::MANAGED_ResetCallbackIssued)
			{
				++it;
				++nCount;
				continue;
			}

			pContainer->OnHeapSwitch();
			pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_ResetCallbackIssued;

			if (m_bListDirty)
			{
				it = m_dRegisteredItems.begin();
				m_bListDirty = false;
			}
			else
			{
				++it;
				++nCount;
			}
		}
		++nCount;
	}



	it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			it.pNode->object->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
		}
		++it;
	}



}

void TStdContainerManager::OnHeapReset() // FUNCTION: SHH 0x100a5ea0 // FUNCTION: SHH360 0x827cfb18
{

	m_bListDirty = false;



	int nCount = 0;
	int nVisited = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			TStdContainerManaged* pContainer = it.pNode->object;
			if (pContainer->m_eManagedFlags & TStdContainerManaged::MANAGED_ResetCallbackIssued)
			{
				++it;
				++nCount;
				++nVisited;
				continue;
			}

			pContainer->OnHeapReset();
			pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_ResetCallbackIssued;

			if (m_bListDirty)
			{
				it = m_dRegisteredItems.begin();
				nCount = 0;
				m_bListDirty = false;
			}
			else
			{
				++it;
				++nCount;
			}
		}
		++nVisited;
	}



	it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			it.pNode->object->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
		}
		++it;
	}

	m_dRegisteredItems.OnMapUnload();



}

void TStdContainerManager::OnHeapResetComplete() // FUNCTION: SHH 0x100a60e0 // FUNCTION: SHH360 0x827cfcd0
{

	m_bListDirty = false;




	int nCount = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	TStdContainerManaged* pPrev = 0;
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			TStdContainerManaged* pContainer = it.pNode->object;
			if (pContainer->m_eManagedFlags & TStdContainerManaged::MANAGED_ResetCallbackIssued)
			{
				++it;
				++nCount;
				continue;
			}

			pContainer->OnHeapResetComplete();
			pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_ResetCallbackIssued;
			pPrev = it.pNode->object;

			if (m_bListDirty)
			{
				it = m_dRegisteredItems.begin();
				m_bListDirty = false;
			}
			else
			{
				++it;
				++nCount;
			}
		}
	}



	it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			it.pNode->object->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
		}
		++it;
	}



}

void TStdContainerManager::DebugNotify(void* pData, unsigned int nSize) // FUNCTION: SHH 0x100a62e0 // FUNCTION: SHH360 0x827cf040
{


}

void TStdContainerManager::DebugNotify(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a62f0 // FUNCTION: SHH360 0x827cf048
{
}

void TStdContainerManager::Test() // FUNCTION: SHH 0x100a6300 // FUNCTION: SHH360 0x827cf050
{


}

void TStdContainerManager::Register(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6310 // FUNCTION: SHH360 0x827d00f0
{
#ifdef _XBOX
	if (!StdMem::MemGetDefaultHeap())
		return;
#endif
	AddItem(pContainer);






}

void TStdContainerManager::UnRegister(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6330 // FUNCTION: SHH360 0x827d0140
{
#ifdef _XBOX
	if (!StdMem::MemGetDefaultHeap())
		return;
#endif
	RemoveItem(pContainer);



}

void TStdContainerManager::AddItem(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6350 // FUNCTION: SHH360 0x827cff00
{
#ifdef _XBOX
	ASSERT(m_pCritSec);
#else
	ASSERT(m_pCritSec);
#endif
	TCriticalSectionLocker __lock(*m_pCritSec);
	if (!m_dRegisteredItems.GetDivisor())
	{
		Mem_PushCategory("StdContainerManager", MEMORYGROUP_PROGRAMMING);
		m_dRegisteredItems.SetDivisor(2717);
		m_dRegisteredItems.PreAllocate(50000);
		Mem_PopCategory("StdContainerManager");
	}

	unsigned int key = reinterpret_cast<unsigned int>(pContainer);
	while (m_dRegisteredItems.Contains(key))
		m_dRegisteredItems.Remove(key);

	Mem_PushCategory("StdContainerManager", MEMORYGROUP_PROGRAMMING);
	m_dRegisteredItems.Insert(key, pContainer);
	Mem_PopCategory("StdContainerManager");

	pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_Registered;
	m_bListDirty = true;







}


void TStdContainerManager::RemoveItem(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a64c0 // STUB: SHH360 0x827d0048
{
	ASSERT(m_pCritSec);

	TCriticalSectionLocker __lock(*m_pCritSec);
	unsigned int key = reinterpret_cast<unsigned int>(pContainer);
	m_dRegisteredItems.Remove(key);

	pContainer->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_Registered;
	pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_UnRegistered;
	m_bListDirty = true;

	ASSERT(!m_dRegisteredItems.Contains( key ));


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x100a68d0 ??_ETStdContainerManaged@@MAEPAXI@Z

// FUNCTION: SHH 0x100a6910 ??Eiterator@?$THashInternal@PAUTStdContainerManaged@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x827cf060
// FUNCTION: SHH 0x100a69e0 ??0iterator@?$THashInternal@PAUTStdContainerManaged@@@@QAE@PAU1@@Z // FUNCTION: SHH360 0x827cf6d8
// FUNCTION: SHH 0x100a6a30 ??Eiterator@?$THashInternal@PAUTStdContainerManaged@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x827cf508
// FUNCTION: SHH 0x100a6aa0 ??1?$THashInternal@PAUTStdContainerManaged@@@@QAE@XZ // FUNCTION: SHH360 0x827cf720
// FUNCTION: SHH 0x100a6af0 ?SetDivisor@?$THashInternal@PAUTStdContainerManaged@@@@QAEXI@Z // FUNCTION: SHH360 0x827cf160
// FUNCTION: SHH 0x100a6d60 ?Insert@?$THashInternal@PAUTStdContainerManaged@@@@QAE_NIPAUTStdContainerManaged@@@Z // FUNCTION: SHH360 0x827cf558
// FUNCTION: SHH 0x100a6df0 ?Contains@?$THashInternal@PAUTStdContainerManaged@@@@QAE_NI@Z // FUNCTION: SHH360 0x827cfe80
// FUNCTION: SHH 0x100a6e70 ?Remove@?$THashInternal@PAUTStdContainerManaged@@@@QAE_NI@Z // FUNCTION: SHH360 0x827cf5f8
// FUNCTION: SHH 0x100a6f50 ?PreAllocate@?$THashInternal@PAUTStdContainerManaged@@@@QAEXI@Z // FUNCTION: SHH360 0x827cf2b8
// FUNCTION: SHH 0x100a7030 ?OnMapUnload@?$THashInternal@PAUTStdContainerManaged@@@@QAEXXZ // FUNCTION: SHH360 0x827cf378
// FUNCTION: SHH 0x100a7110 ?FindItem@?$THashInternal@PAUTStdContainerManaged@@@@QAE?AUiterator@1@I@Z // FUNCTION: SHH360 0x827cf8e0
// FUNCTION: SHH 0x100a71d0 ?AllocNode@?$THashInternal@PAUTStdContainerManaged@@@@IAEPAXXZ // FUNCTION: SHH360 0x827cf428
// FUNCTION: SHH 0x100a7240 ?Clear@?$THashInternal@PAUTStdContainerManaged@@@@QAEXXZ // FUNCTION: SHH360 0x827cf498
// FUNCTION: SHH360 0x827ceff0 ??_GTCriticalSection@@QAAPAXI@Z
// FUNCTION: SHH360 0x827cf058 ?GetDivisor@?$THashInternal@PAUTStdContainerManaged@@@@QBAIXZ
// FUNCTION: SHH360 0x827cf0f0 ??9iterator@?$THashInternal@PAUTStdContainerManaged@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x827cf120 ??0iterator@?$THashInternal@PAUTStdContainerManaged@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x827cf140 ??0?$THashInternal@PAUTStdContainerManaged@@@@QAA@XZ
// FUNCTION: SHH360 0x827cf468 ?FreeNode@?$THashInternal@PAUTStdContainerManaged@@@@IAAXPAUTHashNode@1@@Z
// FUNCTION: SHH360 0x827cf488 ??0iterator@?$THashInternal@PAUTStdContainerManaged@@@@QAA@PAU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x827cf698 ?Purge@?$THashInternal@PAUTStdContainerManaged@@@@QAAXXZ
// FUNCTION: SHH360 0x827cf850 ?begin@?$THashInternal@PAUTStdContainerManaged@@@@QAA?AUiterator@1@XZ
// FUNCTION: SHH360 0x827cf898 ?end@?$THashInternal@PAUTStdContainerManaged@@@@QAA?AUiterator@1@XZ
