// NM_FaceBlocker.cpp -- object IDs and per-face blocker lists.
#include "nm_faceblocker.h"
#include "StdDynArray.hpp"

namespace { const unsigned int InvalidBlocker = -1; const unsigned short InvalidIndex = 0xffff; }
unsigned int TNMBlockerObjectMgr::RegisterBlocker(IObject* pObj) // FUNCTION: SHH 0x10072820 // FUNCTION: SHH360 0x829d3740
{
	unsigned int id = GetBlockerID(pObj);
	if (id != InvalidBlocker)
		return id;

	if (m_nFreeCount > 0)
	{
		id = GetBlockerID(0);
		if (id != InvalidBlocker)
		{
			m_pObjectList[id] = pObj;
			--m_nFreeCount;
			return id;
		}
	}

	return m_pObjectList.Add(pObj);
}


void TNMBlockerObjectMgr::UnregisterBlocker(unsigned int id) // FUNCTION: SHH 0x100728a0 // FUNCTION: SHH360 0x829d3138
{
	if (id == InvalidBlocker)
		return;

	if (id >= 0 && id < m_pObjectList.Length())
	{
		m_pObjectList[id] = 0;
		++m_nFreeCount;
	}
}


unsigned int TNMBlockerObjectMgr::GetBlockerID(IObject* pObj) // FUNCTION: SHH 0x100728f0 // FUNCTION: SHH360 0x829d3190
{
	for (int i = 0; i < m_pObjectList.Length(); ++i)
	{
		if (m_pObjectList[i] == pObj)
			return i;
	}
	return InvalidBlocker;
}


IObject* TNMBlockerObjectMgr::GetIObject(unsigned int id) // FUNCTION: SHH 0x10072950 // FUNCTION: SHH360 0x829d3250
{
	if (id >= 0 && id < m_pObjectList.Length())
		return m_pObjectList.At(id);
	return 0;
}



TNMFaceBlockerIDSet::TNMFaceBlockerIDSet() // FUNCTION: SHH 0x10072990 // FUNCTION: SHH360 0x829d3510
{
	m_blockers.Reserve(8);
}


unsigned short TNMFaceBlockerIDSet::AddBlocker(unsigned int nObjID) // FUNCTION: SHH 0x100729f0 // FUNCTION: SHH360 0x829d3578
{
	unsigned short i = GetIndex(nObjID);
	if (i != InvalidIndex)
		return i;

	return m_blockers.Add(nObjID);
}


unsigned int TNMFaceBlockerIDSet::GetBlocker(unsigned char n) // FUNCTION: SHH 0x10072a30 // FUNCTION: SHH360 0x829d3298
{
	if (n < m_blockers.Length())
		return m_blockers.At(n);
	return InvalidBlocker;
}


unsigned short TNMFaceBlockerIDSet::GetIndex(unsigned int nObjID) // FUNCTION: SHH 0x10072a70 // FUNCTION: SHH360 0x829d32e0
{
	for (int i = 0; i < m_blockers.Length(); ++i)
	{
		if (m_blockers[i] == nObjID)
			return i;
	}
	return InvalidIndex;
}

bool TNMFaceBlockerIDSet::IsBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ad0 // FUNCTION: SHH360 0x829d33a0
{
	unsigned short i = GetIndex(nObjID);
	if (i == InvalidIndex)
		return false;

	return true;
}


void TNMFaceBlockerIDSet::ClearBlocker(unsigned char n) // FUNCTION: SHH 0x10072b10 // FUNCTION: SHH360 0x829d35c8
{
	// The original compares the byte index against the 16-bit sentinel.
	if (n == InvalidIndex)
		return;
	if (n < m_blockers.Length())
		m_blockers.Remove(n);
}



TNMFaceBlockerList::TNMFaceBlockerList() : m_pBlockerSet(0) // FUNCTION: SHH 0x10072b50 // FUNCTION: SHH360 0x829d3128
{
}

TNMFaceBlockerList::~TNMFaceBlockerList() // FUNCTION: SHH 0x10072b70 // FUNCTION: SHH360 0x829d37c8
{
	delete m_pBlockerSet;
	m_pBlockerSet = 0;
}


void TNMFaceBlockerList::AddBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072bd0 // FUNCTION: SHH360 0x829d3638
{
	if (!m_pBlockerSet)
	{
		m_pBlockerSet = new TNMFaceBlockerIDSet;
	}
	// NOTE: The original saves the returned index without using it.
	unsigned short index = m_pBlockerSet->AddBlocker(nObjID);
}



unsigned int TNMFaceBlockerList::GetBlocker(unsigned char n) // FUNCTION: SHH 0x10072c70 // FUNCTION: SHH360 0x829d33e0
{
	if (!m_pBlockerSet)
		return InvalidBlocker;

	return m_pBlockerSet->GetBlocker(n);
}


bool TNMFaceBlockerList::IsBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ca0 // FUNCTION: SHH360 0x829d3438
{
	if (!m_pBlockerSet)
		return false;

	unsigned short i = m_pBlockerSet->GetIndex(nObjID);
	if (i != InvalidIndex)
		return true;
	else
		return false;
}


void TNMFaceBlockerList::ClearBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ce0 // FUNCTION: SHH360 0x829d36d8
{
	if (!m_pBlockerSet)
		return;

	unsigned short i = m_pBlockerSet->GetIndex(nObjID);
	if (i != InvalidIndex)
		m_pBlockerSet->ClearBlocker(i);
}




bool TNMFaceBlockerList::IsBlocked() // FUNCTION: SHH 0x10072d30 // FUNCTION: SHH360 0x829d3490
{
	if (!m_pBlockerSet)
		return false;

	return m_pBlockerSet->GetBlocker(0) != InvalidBlocker;
}

// FUNCTION: SHH 0x10072f30 ?SetManagedFlags@TStdContainerManaged@@UAEXG@Z
// FUNCTION: SHH 0x10072f70 (no PDB evidence: ?OnHeapResetComplete@TStdContainerManaged@@MAEXXZ)
// FUNCTION: SHH 0x100730c0 (no PDB evidence: ??1TArrayManaged@@UAE@XZ)
// FUNCTION: SHH 0x10072f80 ??_GTArrayManaged@@UAEPAXI@Z
// FUNCTION: SHH 0x10073510 ??_E?$TArray@I@@UAEPAXI@Z

// FUNCTION: SHH 0x10072eb0 ??0?$TArray@I@@QAE@XZ
// FUNCTION: SHH 0x10072fd0 ??1?$TArray@I@@UAE@XZ
// FUNCTION: SHH 0x100730f0 ?OnHeapSwitch@?$TArray@I@@UAEXXZ
// FUNCTION: SHH 0x10073130 ?OnHeapReset@?$TArray@I@@UAEXXZ
// FUNCTION: SHH 0x100731f0 ?Add@?$TArray@I@@QAEHABI@Z
template bool TArray<unsigned int>::Remove(int);
// FUNCTION: SHH 0x10073340 ?Remove@?$TArray@I@@QAE_NH@Z
// FUNCTION: SHH 0x100733b0 ?Add@?$TArray@PAUIObject@@@@QAEHABQAUIObject@@@Z
// FUNCTION: SHH 0x10073550 ?At@?$TArray@I@@QAEAAIH@Z
// FUNCTION: SHH 0x10073640 ?Erase@?$TArray@I@@QAEXPAI0@Z
// FUNCTION: SHH 0x10073720 ?SetAllocLength@?$TArray@I@@QAEXH@Z
// FUNCTION: SHH 0x100738d0 ?Expand@?$TArray@I@@AAEXH@Z
// FUNCTION: SHH 0x10073970 ?MoveToNewBuffer@?$TArray@I@@AAEXXZ
// FUNCTION: SHH 0x10073a20 ?At@?$TArray@PAUIObject@@@@QAEAAPAUIObject@@H@Z
// FUNCTION: SHH 0x10073b10 ?Expand@?$TArray@PAUIObject@@@@AAEXH@Z
// FUNCTION: SHH 0x10073bb0 ?MoveToNewBuffer@?$TArray@PAUIObject@@@@AAEXXZ
// FUNCTION: SHH 0x10073c60 ?Allocate@?$TArray@I@@CAPAIH@Z
// FUNCTION: SHH 0x10073cb0 ?SetAllocLength@?$TArray@PAUIObject@@@@QAEXH@Z
// FUNCTION: SHH 0x10073e60 ?Allocate@?$TArray@PAUIObject@@@@CAPAPAUIObject@@H@Z
// FUNCTION: SHH 0x10073eb0 ?Erase@?$TArray@PAUIObject@@@@QAEXPAPAUIObject@@0@Z

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829d3508 ??1TNMFaceBlockerIDSet@@QAA@XZ
// FUNCTION: SHH360 0x829d35e8 ??_GTNMFaceBlockerIDSet@@QAAPAXI@Z
