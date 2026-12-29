#ifdef _XBOX
#include "Slayer/Standard/StdStringTable.h"
#endif
#include "PackageManager.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdDynArray.hpp"
#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "TXMLPropertyFormatter.hpp"
#include "PackageUtilities.h"
#include "StdAlg.h"
#include <limits.h>
// include: c:\slayer\PC
using namespace PackageSystem;
// GLOBAL: SHH 0x11b7a35b
bool TPackage::m_InToolMode;
// flags-x360: /GS-







void PackageSystem::TPackage::SetToolMode() // FUNCTION: SHH 0x10be4310 // FUNCTION: SHH360 0x82eafcc0
{
	m_InToolMode = true;
}

void PackageSystem::TPackage::SetEngineMode() // FUNCTION: SHH 0x10be4320 // FUNCTION: SHH360 0x82eafcd0
{
	ASSERTMSG(!m_InToolMode, "No setting engine mode once we've entered tool mode!");
	m_InToolMode = false;
}






bool TPackage::XML_Serialize(const char* filename, TPackage& package, const TAssetTree* tree, bool serializeChildren) // FUNCTION: SHH 0x10be43c0 // FUNCTION: SHH360 0x82eb70c0
{
	ASSERTMSG(serializeChildren ? tree!=NULL : TRUE, "Can't serialize children without a valid AssetTree!");
	if (serializeChildren)
	{
		for (int i = 0; i < package.m_dChildren.Length(); ++i)
		{
			TString name(package.m_dChildren[i]->Name());
			TFileName path;
			if (tree->QueryAssetPath(*name, RESOURCETYPE_PACKAGE, path))
			{
				name += ".apk";
				TString fullPathName(path.GetAllComponents());
				fullPathName += name;
				// Retail passes the asset name even after constructing the full path.
				if (!XML_Serialize(*name, *package.m_dChildren[i], tree, serializeChildren))
					return false;
			}
		}
	}
	return Serialize(filename, "AssetPackage", package, false);
}

bool TPackage::XML_Deserialize(const char* filename, TPackage*& pPackage, const TAssetTree* tree, bool serializeChildren) // FUNCTION: SHH 0x10be4610 // FUNCTION: SHH360 0x82eb6b38
{
	ASSERTMSG(serializeChildren ? tree!=NULL : TRUE, "Can't serialize children without a valid AssetTree!");

	pPackage = new TPackage;
	if (Deserialize(filename, "AssetPackage", *pPackage, true))
	{
		if (serializeChildren)
		{
			for (int i = 0; i < pPackage->m_dChildrenNames.Length(); ++i)
			{
				TString name(pPackage->m_dChildrenNames[i]);
				TFileName path;
				if (tree->QueryAssetPath(*name, RESOURCETYPE_PACKAGE, path))
				{
					name += ".apk";
					TString fullPathName(path.GetAllComponents());
					fullPathName += name;
					TPackage* newPackage = 0;
					// Retail passes the asset name even after constructing the full path.
					if (!XML_Deserialize(*name, newPackage, tree, serializeChildren))
					{
						delete pPackage;
						pPackage = 0;
						return false;
					}
					newPackage->m_pParent = pPackage;
					pPackage->m_dChildren.Add(newPackage);
				}
			}
			pPackage->m_dChildrenNames.Reset();
		}
		return true;
	}
	delete pPackage;
	pPackage = 0;
	return false;
}


void TPackage::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10be49b0 // FUNCTION: SHH360 0x82eb56d8
{
	if (formatter.XML_IsReading())
		OptimizeStrings(); // Retail optimizes the existing string table when reading.

	formatter.XML_Attr("NameIndex", m_packageName);
	TArray<TString> strings;
	if (!formatter.XML_IsReading())
	{
		for (int i = 0; i < m_stringTable.StringCount(); ++i)
			strings.Add(m_stringTable[i]);
	}

	formatter.XML_ChildValueList("Strings", strings);
	if (formatter.XML_IsReading())
	{
		m_stringTable.Reset();
		for (int i = 0; i < strings.Length(); ++i)
			m_stringTable.Insert(*strings[i], false);
	}

	if (formatter.XML_IsReading())
	{
		TAssetRefSerializerList data;
		formatter.XML_ElementList("AssetRefs", data, INT_MAX);
		for (int i = 0; i < data.Length(); ++i)
		{
			if (data[i].m_List.Length() > 0)
				m_dAsset[i] = new TAssetRefInternalList(data[i].m_List);
			else
				m_dAsset[i] = 0;
		}
	}
	else
	{
		TAssetRefSerializerList data;
		for (int i = 0; i < ASSET_LIST_COUNT; ++i)
			data.Add(TAssetRefSerializer(i, m_dAsset[i]));
		formatter.XML_ElementList("AssetRefs", data, INT_MAX);
	}

	if (formatter.XML_IsReading())
		formatter.XML_ChildValueList("Children", m_dChildrenNames);
	else
	{
		for (int i = 0; i < m_dChildren.Length(); ++i)
			m_dChildrenNames.Add(m_dChildren[i]->Name());
		formatter.XML_ChildValueList("Children", m_dChildrenNames);
		m_dChildrenNames.Reset();
	}
}










TPackage::TPackage() : m_pParent(0), m_packageName(static_cast<unsigned short>(-1)), m_pAssetTree(0) // FUNCTION: SHH 0x10be4f90 // FUNCTION: SHH360 0x82eb2728
{
	MemSet(m_dAsset, 0, sizeof(m_dAsset));
}


PackageSystem::TPackage::~TPackage() // FUNCTION: SHH 0x10be5040 // FUNCTION: SHH360 0x82eb27d8
{


	for (int i = 0; i < ASSET_LIST_COUNT; ++i)
		delete m_dAsset[i];
}


const char* TPackage::Name() const // FUNCTION: SHH 0x10be5100 // FUNCTION: SHH360 0x82eb0aa8
{

	ASSERTMSG(m_packageName>=0, "How bout initializing this before asking for the name, hmm?");
	ASSERTMSG(m_stringTable.StringCount()>0, "How bout initializing this before asking for the name, hmm?");
	ASSERTMSG(m_packageName<m_stringTable.StringCount(), "How bout initializing this before asking for the name, hmm?");
	return m_stringTable[m_packageName];
}


int PackageSystem::TPackage::QueryAssetCountB(bool includeChildren) const // FUNCTION: SHH 0x10be52e0 // FUNCTION: SHH360 0x82eb0ba0
{

	int count = 0;
	if (includeChildren)
	{
		for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
			count += (*child)->QueryAssetCountB(includeChildren);
	}

	for (int type = 0; type < ASSET_LIST_COUNT; ++type)
		count += QueryAssetCount(type, includeChildren);
	return count;
}

int PackageSystem::TPackage::QueryAssetCount(unsigned int type, bool includeChildren) const // FUNCTION: SHH 0x10be5390 // FUNCTION: SHH360 0x82eb05b8
{
	if (m_dAsset[type])
		return m_dAsset[type]->Length();
	return 0;
}

void PackageSystem::TPackage::QueryAssetList(TArray<PackageSystem::TPackage::TAssetReference>& dList, unsigned int type, bool includeChildren, bool removeDuplicates) const // FUNCTION: SHH 0x10be53d0 // FUNCTION: SHH360 0x82eb4858
{
	if (includeChildren)
	{
		for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
			(*child)->QueryAssetList(dList, type, includeChildren, true);
	}

	if (m_dAsset[type])
	{
		const TAssetRefInternalList* list = m_dAsset[type];
		for (TAssetRefInternalList::const_iterator asset = list->Begin(); asset != list->End(); ++asset)
		{
			TAssetReference ref;
			ref.m_pName = m_stringTable[asset->m_nameIndex];
			ref.m_type = type;
			ref.m_streamSegment = asset->m_streamSegment;
			dList.Add(ref);
		}
	}
	if (removeDuplicates)
	{
#ifdef _XBOX
		Std::Sort(dList.Begin(), dList.End());
#else
		std::sort(dList.Begin(), dList.End());
#endif
		for (TAssetRefList::iterator ref = dList.Begin(); ref != dList.End(); ++ref)
		{
			TAssetRefList::iterator next = ref;
			++next;
			if (next != dList.End())
			{
				while (*ref == *next)
#ifdef _XBOX
					dList.Erase(next);
#else
					dList.Erase(next, next + 1);
#endif
			}
		}
	}
}
int PackageSystem::TPackage::QueryChildPackageCount() const // FUNCTION: SHH 0x10be5620 // FUNCTION: SHH360 0x82eb05e0
{
	return m_dChildren.Length();
}
const char* PackageSystem::TPackage::QueryChildPackageName(const int idx) const // FUNCTION: SHH 0x10be5640 // FUNCTION: SHH360 0x82eb0c50
{
	ASSERTMSG(idx>0 && idx<m_dChildren.Length(), "Package index out of range!");
	ASSERTMSG(m_dChildren[idx], "Internal error! NULL package, huh?");
	return m_dChildren[idx]->Name();
}







bool PackageSystem::TPackage::Create(const PackageSystem::TAssetTree* tree, const char* name) // FUNCTION: SHH 0x10be5790 // FUNCTION: SHH360 0x82eb2f40
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");

	m_pAssetTree = tree;
	m_packageName = m_stringTable.Insert(name, false);
	return m_pAssetTree != 0;
}


bool TPackage::AddPackage(const char* name, TPackage* parent) // FUNCTION: SHH 0x10be5870 // FUNCTION: SHH360 0x82eb6db8
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	if (IsChild(name))
		return false;

	if (IsInParentTree(name))
		return false;

	if (m_pAssetTree->QueryAssetExists(name, RESOURCETYPE_PACKAGE))
	{
		TPackage* pPackage = 0;
		TFileName path;
		m_pAssetTree->QueryAssetPath(name, RESOURCETYPE_PACKAGE, path);
		TString filePath(path.GetFullFilePath());
		filePath += name;
		filePath += ".apk";

		XML_Deserialize(*filePath, pPackage, m_pAssetTree, true);
		if (pPackage)
		{
			pPackage->m_pParent = parent;
			m_dChildren.Add(pPackage);
			return true;
		}
	}

	return false;
}





bool TPackage::RemovePackage(const char* name) // FUNCTION: SHH 0x10be5af0 // FUNCTION: SHH360 0x82eb2fe8
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	for (TPackagePtrList::iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
	{
		if (StrCmp((*child)->Name(), name) == 0)
		{
			delete *child;
#ifdef _XBOX
			m_dChildren.Erase(child);
#else
			m_dChildren.Erase(child, child + 1);
#endif
			return true;
		}
	}
	return false;
}
bool PackageSystem::TPackage::IsAssetInTree(const char* name, unsigned int type) const // FUNCTION: SHH 0x10be5cc0 // FUNCTION: SHH360 0x82eb0d48
{
	if (m_dAsset[type])
	{
		for (TAssetRefInternalList::const_iterator asset = m_dAsset[type]->Begin(); asset != m_dAsset[type]->End(); ++asset)
		{
			if (StrCmp(m_stringTable[asset->m_nameIndex], name) == 0)
				return true;
		}
	}

	for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
	{
		if ((*child)->IsAssetInTree(name, type))
			return true;
	}

	return false;
}

bool PackageSystem::TPackage::IsChild(const char* name) const // FUNCTION: SHH 0x10be5df0 // FUNCTION: SHH360 0x82eb0e68
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");

	for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
	{
		if (StrCmp((*child)->Name(), name) == 0)
			return true;
	}
	return false;
}


bool PackageSystem::TPackage::IsInParentTree(const char* name) const // FUNCTION: SHH 0x10be5ef0 // FUNCTION: SHH360 0x82eb0f48
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");

	const TPackage* package = m_pParent;
	while (package)
	{
		if (package->IsChild(name))
			return true;
		package = package->m_pParent;
	}

	return false;
}

bool TPackage::AddAsset(const char* name, const RESOURCETYPE type, const short streamSegment) // FUNCTION: SHH 0x10be5fc0 // FUNCTION: SHH360 0x82eb3450
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	if (m_pAssetTree->QueryAssetExists(name, type))
	{
		TAssetReference_Internal asset;
		asset.m_nameIndex = m_stringTable.Insert(name, false);
		asset.m_streamSegment = streamSegment;

		if (!m_dAsset[type])
			m_dAsset[type] = new TAssetRefInternalList;

		m_dAsset[type]->Add(asset);
		return true;
	}
	return false;
}



bool TPackage::RemoveAsset(const char* name, const RESOURCETYPE type, const short streamSegment) // FUNCTION: SHH 0x10be6190 // FUNCTION: SHH360 0x82eb2928
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	if (m_dAsset[type])
	{
		TAssetRefInternalList* list = m_dAsset[type];
		for (TAssetRefInternalList::iterator asset = list->Begin(); asset != list->End(); ++asset)
		{
			if (StrCmp(m_stringTable[asset->m_nameIndex], name) == 0 && asset->m_streamSegment == streamSegment)
			{
#ifdef _XBOX
				list->Erase(asset);
#else
				list->Erase(asset, asset + 1);
#endif
				return true;
			}
		}
	}

	return false;
}



void TPackage::OptimizeStrings() // FUNCTION: SHH 0x10be6380 // FUNCTION: SHH360 0x82eb35c8
{
	ASSERTMSG(m_stringTable.StringCount()>0, "Don't know what we're doing here!  Internal logic error!");

	TStrTable newTable;
	m_packageName = newTable.Insert(m_stringTable[m_packageName], false);
	for (int type = 0; type < ASSET_LIST_COUNT; ++type)
	{
		if (m_dAsset[type])
		{
			TAssetRefInternalList* newList = new TAssetRefInternalList;
			TAssetRefInternalList* oldList = m_dAsset[type];
			for (TAssetRefInternalList::iterator item = oldList->Begin(); item != oldList->End(); ++item)
			{
				TAssetReference_Internal asset;
				asset.m_nameIndex = newTable.Insert(m_stringTable[item->m_nameIndex], false);
				asset.m_streamSegment = item->m_streamSegment;
				newList->Add(asset);
			}
			delete m_dAsset[type];
			m_dAsset[type] = newList;
		}
	}
	m_stringTable = newTable;
}







// FUNCTION: SHH 0x10bed340 // void std::_Push_heap<PackageSystem::TPackage::TAssetReference *,int,PackageSystem::TPackage::TAssetReference>(PackageSystem::TPackage::TAssetReference* _First, int _Hole, int _Top, PackageSystem::TPackage::TAssetReference). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb04a0
// FUNCTION: SHH 0x10bed090 // void std::_Adjust_heap<PackageSystem::TPackage::TAssetReference *,int,PackageSystem::TPackage::TAssetReference>(PackageSystem::TPackage::TAssetReference* _First, int _Hole, int _Bottom, PackageSystem::TPackage::TAssetReference). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb08d0
// FUNCTION: SHH 0x10bed1b0 // void std::pop_heap<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb2708
// FUNCTION: SHH 0x10bec5f0 // void std::make_heap<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb2588
// FUNCTION: SHH 0x10becf60 // void std::_Insertion_sort1<PackageSystem::TPackage::TAssetReference *,PackageSystem::TPackage::TAssetReference>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last, PackageSystem::TPackage::TAssetReference* __formal). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb25b0
// FUNCTION: SHH 0x10bec7a0 // void std::_Median<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Mid, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb17c0
// FUNCTION: SHH 0x10bec000 // std::pair<PackageSystem::TPackage::TAssetReference *,PackageSystem::TPackage::TAssetReference *> std::_Unguarded_partition<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb1f88
// FUNCTION: SHH 0x10beba40 // void std::_Sort<PackageSystem::TPackage::TAssetReference *,int>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last, int _Ideal). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb3b70
// FUNCTION: SHH 0x10bed270 // PackageSystem::TPackage::TAssetReference* stdext::unchecked_copy_backward<PackageSystem::TPackage::TAssetReference *,PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last, PackageSystem::TPackage::TAssetReference* _Dest). Implementation still requires reconstruction from the PC assembly. // FUNCTION: SHH360 0x82eb18e8
// FUNCTION: SHH 0x10be9360 (no PDB evidence: ??0TXMLPropertyFormatter@@QAE@AAUTArchive@@@Z)
// Compiler-generated in this object:
// FUNCTION: SHH 0x10be7150 ??1TAssetRefSerializer@TPackage@PackageSystem@@QAE@XZ // FUNCTION: SHH360 0x82eb1a28
// FUNCTION: SHH 0x10be89d0 ??_G?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82eb11c0
// FUNCTION: SHH 0x10be8a10 ??_G?$TArray@PAUTPackage@PackageSystem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82eb1210
// FUNCTION: SHH 0x10be8a50 ??_E?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82eb3ab8

// Header-owned functions emitted by this object.
// FUNCTION: SHH 0x10be7190 ??4TStrTable@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82eb33b8
// FUNCTION: SHH 0x10be7260 ??0?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82eb3ce0
// FUNCTION: SHH 0x10be7330 ??0?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAE@XZ // FUNCTION: SHH360 0x82eafd80
// FUNCTION: SHH 0x10be73b0 ??1?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAE@XZ // FUNCTION: SHH360 0x82eb1000
// FUNCTION: SHH 0x10be74c0 ??4?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEAAU0@ABU0@@Z // The shared array assignment emits different element copy or cleanup code. // FUNCTION: SHH360 0x82eb3d50
// FUNCTION: SHH 0x10be75a0 ?OnHeapSwitch@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAEXXZ // FUNCTION: SHH360 0x82eafdd8
// FUNCTION: SHH 0x10be75e0 ?OnHeapReset@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAEXXZ // FUNCTION: SHH360 0x82eb1078
// FUNCTION: SHH 0x10be76c0 ?Add@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEHABUTAssetReference_Internal@TPackage@PackageSystem@@@Z // FUNCTION: SHH360 0x82eb3148
// FUNCTION: SHH 0x10be7860 ??0?$TArray@PAUTPackage@PackageSystem@@@@QAE@XZ // FUNCTION: SHH360 0x82eafe40
// FUNCTION: SHH 0x10be78e0 ??1?$TArray@PAUTPackage@PackageSystem@@@@UAE@XZ // FUNCTION: SHH360 0x82eb10e0
// FUNCTION: SHH 0x10be79d0 ?OnHeapSwitch@?$TArray@PAUTPackage@PackageSystem@@@@UAEXXZ // FUNCTION: SHH360 0x82eafe98
// FUNCTION: SHH 0x10be7a10 ?OnHeapReset@?$TArray@PAUTPackage@PackageSystem@@@@UAEXXZ // FUNCTION: SHH360 0x82eb1158
// FUNCTION: SHH 0x10be7ad0 ?Add@?$TArray@PAUTPackage@PackageSystem@@@@QAEHABQAUTPackage@PackageSystem@@@Z // FUNCTION: SHH360 0x82eb2ac0
// FUNCTION: SHH 0x10be7c30 ??$Serialize@UTPackage@PackageSystem@@@PackageSystem@@YA_NPBD0AAUTPackage@0@_N@Z // FUNCTION: SHH360 0x82eb6fb8
// FUNCTION: SHH 0x10be7e10 ??$Deserialize@UTPackage@PackageSystem@@@PackageSystem@@YA_NPBD0AAUTPackage@0@_N@Z // FUNCTION: SHH360 0x82eb6830
// FUNCTION: SHH 0x10be82c0 ??1?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAE@XZ // FUNCTION: SHH360 0x82eb3978
// FUNCTION: SHH 0x10be83c0 ?OnHeapSwitch@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAEXXZ // FUNCTION: SHH360 0x82eaff58
// FUNCTION: SHH 0x10be8400 ?OnHeapReset@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAEXXZ // FUNCTION: SHH360 0x82eb3a20
// FUNCTION: SHH 0x10be84d0 ?Add@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEHABUTAssetRefSerializer@TPackage@PackageSystem@@@Z // FUNCTION: SHH360 0x82eb51c8
// FUNCTION: SHH 0x10be86f0 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // FUNCTION: SHH360 0x82eb5638
// FUNCTION: SHH 0x10be8860 ?Add@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAEHABUTAssetReference@TPackage@PackageSystem@@@Z // FUNCTION: SHH360 0x82eb3220
// FUNCTION: SHH 0x10be8a90 ?Reset@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXXZ // FUNCTION: SHH360 0x82eb1260
// FUNCTION: SHH 0x10be8b60 ?Add@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXABU1@@Z // The shared array emits different element construction and insertion code. // FUNCTION: SHH360 0x82eb3b08
// FUNCTION: SHH 0x10be8bf0 ?Erase@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXPAUTAssetReference_Internal@TPackage@PackageSystem@@0@Z // FUNCTION: SHH360 0x82eb12c8
// FUNCTION: SHH 0x10be8d00 ?Expand@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@AAEXH@Z // FUNCTION: SHH360 0x82eb2ba0
// FUNCTION: SHH 0x10be8da0 ?MoveToNewBuffer@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@AAEXXZ // FUNCTION: SHH360 0x82eb1a48
// FUNCTION: SHH 0x10be8e20 ?At@?$TArray@PAUTPackage@PackageSystem@@@@QAEAAPAUTPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eaffe8
// FUNCTION: SHH 0x10be8f10 ?At@?$TArray@PAUTPackage@PackageSystem@@@@QBEABQAUTPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eb0070
// FUNCTION: SHH 0x10be9000 ?Erase@?$TArray@PAUTPackage@PackageSystem@@@@QAEXPAPAUTPackage@PackageSystem@@0@Z // FUNCTION: SHH360 0x82eb1378
// FUNCTION: SHH 0x10be90e0 ?Expand@?$TArray@PAUTPackage@PackageSystem@@@@AAEXH@Z // FUNCTION: SHH360 0x82eb1af0
// FUNCTION: SHH 0x10be9180 ?MoveToNewBuffer@?$TArray@PAUTPackage@PackageSystem@@@@AAEXXZ // FUNCTION: SHH360 0x82eb1420
// FUNCTION: SHH 0x10be9230 ??$XML_SerializeBinary@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPackage@PackageSystem@@ABUTFileName@@@Z // STUB: SHH360 0x82eb63c0
// FUNCTION: SHH 0x10be93d0 ??$XML_DeserializeBinary@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPackage@PackageSystem@@ABUTFileName@@@Z // STUB: SHH360 0x82eb64c0
// FUNCTION: SHH 0x10be9680 ??$XML_DeserializeText@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPackage@PackageSystem@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82eb6648
// FUNCTION: SHH 0x10be9770 ?At@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEAAUTAssetRefSerializer@TPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eb0120
// FUNCTION: SHH 0x10be9860 ?Expand@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@AAEXH@Z // FUNCTION: SHH360 0x82eb4dc0
// FUNCTION: SHH 0x10be9900 ?MoveToNewBuffer@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@AAEXXZ // FUNCTION: SHH360 0x82eb4be0
// FUNCTION: SHH 0x10be9980 ??$Destroy@PAUTAssetRefSerializer@TPackage@PackageSystem@@@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@0@Z // FUNCTION: SHH360 0x82eb3300
// FUNCTION: SHH 0x10be99f0 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // FUNCTION: SHH360 0x82eb5458
// FUNCTION: SHH 0x10be9bc0 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // FUNCTION: SHH360 0x82eb4ac0
// FUNCTION: SHH 0x10be9d20 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The text list reader differs in iteration and element setup. // FUNCTION: SHH360 0x82eb3fa8
// FUNCTION: SHH 0x10be9e90 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The binary list reader differs in element construction and read setup. // FUNCTION: SHH360 0x82eb4110
// FUNCTION: SHH 0x10be9f80 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // FUNCTION: SHH360 0x82eb4248
// FUNCTION: SHH 0x10bea170 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The binary list writer differs in iteration and argument setup. // FUNCTION: SHH360 0x82eb4458
// FUNCTION: SHH 0x10bea220 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // FUNCTION: SHH360 0x82eb52a8
// FUNCTION: SHH 0x10bea390 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // FUNCTION: SHH360 0x82eb4e68
// FUNCTION: SHH 0x10bea590 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // FUNCTION: SHH360 0x82eb5000
// FUNCTION: SHH 0x10bea650 ?Erase@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAEXPAUTAssetReference@TPackage@PackageSystem@@0@Z // FUNCTION: SHH360 0x82eb14b0
// FUNCTION: SHH 0x10bea760 ?Expand@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@AAEXH@Z // FUNCTION: SHH360 0x82eb2c48
// FUNCTION: SHH 0x10bea800 ?MoveToNewBuffer@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@AAEXXZ // FUNCTION: SHH360 0x82eb1b98
// FUNCTION: SHH 0x10bea8e0 ?SetLength@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXHABUTAssetReference_Internal@TPackage@PackageSystem@@@Z // FUNCTION: SHH360 0x82eb2cf0
// FUNCTION: SHH 0x10beaa10 ?SetAllocLength@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXH@Z // FUNCTION: SHH360 0x82eb1c50
// FUNCTION: SHH 0x10beab70 ?Allocate@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@CAPAUTAssetReference_Internal@TPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eb01d0
// FUNCTION: SHH 0x10beabc0 ??$Add@PBUTAssetReference_Internal@TPackage@PackageSystem@@@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXPBUTAssetReference_Internal@TPackage@PackageSystem@@0@Z // FUNCTION: SHH360 0x82eb3370
// FUNCTION: SHH 0x10beac00 ??$UninitializedCopy@PAUTAssetReference_Internal@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@00@Z // FUNCTION: SHH360 0x82eb1578
// FUNCTION: SHH 0x10beaca0 ?SetAllocLength@?$TArray@PAUTPackage@PackageSystem@@@@QAEXH@Z // FUNCTION: SHH360 0x82eb15c8
// FUNCTION: SHH 0x10beae50 ?Allocate@?$TArray@PAUTPackage@PackageSystem@@@@CAPAPAUTPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eb0200
// FUNCTION: SHH 0x10beaea0 ??$SerializeMain@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTPackage@PackageSystem@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82eb6708
// FUNCTION: SHH 0x10beb0a0 ??$Serialize@UTPackage@PackageSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTPackage@PackageSystem@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82eb61f8
// FUNCTION: SHH 0x10beb1b0 ??$Deserialize@UTPackage@PackageSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTPackage@PackageSystem@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82eb6290
// FUNCTION: SHH 0x10beb390 ?SetLength@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEXHABUTAssetRefSerializer@TPackage@PackageSystem@@@Z // FUNCTION: SHH360 0x82eb50f0
// FUNCTION: SHH 0x10beb500 ?SetAllocLength@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEXH@Z // FUNCTION: SHH360 0x82eb4c80
// FUNCTION: SHH 0x10beb670 ?Allocate@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@CAPAUTAssetRefSerializer@TPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eb0230
// FUNCTION: SHH 0x10beb6c0 ??$UninitializedCopy@PAUTAssetRefSerializer@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@00@Z // FUNCTION: SHH360 0x82eb4b60
// FUNCTION: SHH 0x10beb7b0 ?SetAllocLength@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAEXH@Z // FUNCTION: SHH360 0x82eb1db0
// FUNCTION: SHH 0x10beb9f0 ?Allocate@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@CAPAUTAssetReference@TPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eb0260
// FUNCTION: SHH 0x10bebc10 ?At@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEAAUTAssetReference_Internal@TPackage@PackageSystem@@H@Z // FUNCTION: SHH360 0x82eb0298
// FUNCTION: SHH 0x10bebd00 ??$Move@PAUTAssetReference_Internal@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@00@Z // FUNCTION: SHH360 0x82eb1728
// FUNCTION: SHH 0x10bebda0 ??$Serialize@UTPackage@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82eb60b0
// FUNCTION: SHH 0x10bebf00 ?Erase@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEXPAUTAssetRefSerializer@TPackage@PackageSystem@@0@Z // FUNCTION: SHH360 0x82eb4558
// FUNCTION: SHH 0x10bec6b0 ??$MoveOpt@PAUTAssetRefSerializer@TPackage@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82eb4728

template TArray<PackageSystem::TPackage::TAssetReference_Internal>::TArray(const TArray<PackageSystem::TPackage::TAssetReference_Internal>& srcArray);
template TArray<PackageSystem::TPackage::TAssetReference_Internal>& TArray<PackageSystem::TPackage::TAssetReference_Internal>::operator=(const TArray<PackageSystem::TPackage::TAssetReference_Internal>& srcArray);
template int TArray<PackageSystem::TPackage *>::Add(PackageSystem::TPackage* const& value);
template TArray<PackageSystem::TPackage::TAssetRefSerializer>::~TArray();
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::OnHeapSwitch();
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::OnHeapReset();
template int TArray<PackageSystem::TPackage::TAssetRefSerializer>::Add(const PackageSystem::TPackage::TAssetRefSerializer& value);
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::Reset();
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::Add(const TArray<PackageSystem::TPackage::TAssetReference_Internal>& other);
template PackageSystem::TPackage*& TArray<PackageSystem::TPackage *>::At(int _idx);
template void TArray<PackageSystem::TPackage *>::Erase(PackageSystem::TPackage** first, PackageSystem::TPackage** last);
template void TArray<PackageSystem::TPackage *>::Expand(int newCount);
template void TArray<PackageSystem::TPackage *>::MoveToNewBuffer();
template PackageSystem::TPackage::TAssetRefSerializer& TArray<PackageSystem::TPackage::TAssetRefSerializer>::At(int _idx);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::Expand(int newCount);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::MoveToNewBuffer();
template void opt::Destroy<PackageSystem::TPackage::TAssetRefSerializer *>(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last);
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::SetLength(int nElement, const PackageSystem::TPackage::TAssetReference_Internal& value);
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::Add<PackageSystem::TPackage::TAssetReference_Internal const *>(const PackageSystem::TPackage::TAssetReference_Internal* first, const PackageSystem::TPackage::TAssetReference_Internal* last);
template void TArray<PackageSystem::TPackage *>::SetAllocLength(int nElement);
template PackageSystem::TPackage** TArray<PackageSystem::TPackage *>::Allocate(int numElements);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::SetLength(int nElement, const PackageSystem::TPackage::TAssetRefSerializer& value);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::SetAllocLength(int nElement);
template PackageSystem::TPackage::TAssetRefSerializer* TArray<PackageSystem::TPackage::TAssetRefSerializer>::Allocate(int numElements);
template void opt::UninitializedCopy<PackageSystem::TPackage::TAssetRefSerializer *,PackageSystem::TPackage::TAssetRefSerializer *>(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last, PackageSystem::TPackage::TAssetRefSerializer* where);
template PackageSystem::TPackage::TAssetReference_Internal& TArray<PackageSystem::TPackage::TAssetReference_Internal>::At(int _idx);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::Erase(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last);
template void opt::detail::MoveOpt<PackageSystem::TPackage::TAssetRefSerializer *,PackageSystem::TPackage::TAssetRefSerializer *>(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last, PackageSystem::TPackage::TAssetRefSerializer* where, opt::detail::IsPODTag<0>);

inline void TPackage::TAssetReference_Internal::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	formatter.XML_Attr("NameIndex", m_nameIndex);
	formatter.XML_Attr("Stream", m_streamSegment);
}

inline void TPackage::TAssetRefSerializer::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	formatter.XML_ElementList("AssetRefList", m_List, INT_MAX);
}

// FUNCTION: SHH 0x10be66d0 static ValidateName

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82eafc48 ??8TAssetReference@TPackage@PackageSystem@@QBA_NABU012@@Z
// FUNCTION: SHH360 0x82eafd60 ??0TAssetReference_Internal@TPackage@PackageSystem@@QAA@XZ
// FUNCTION: SHH360 0x82eafdf8 ?Length@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QBAHXZ
// FUNCTION: SHH360 0x82eafe00 ?Begin@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAAPAUTAssetReference_Internal@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eafe08 ?Begin@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QBAPBUTAssetReference_Internal@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eafe10 ?End@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAAPAUTAssetReference_Internal@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eafe28 ?End@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QBAPBUTAssetReference_Internal@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eafeb8 ?Length@?$TArray@PAUTPackage@PackageSystem@@@@QBAHXZ
// FUNCTION: SHH360 0x82eafec0 ?Begin@?$TArray@PAUTPackage@PackageSystem@@@@QAAPAPAUTPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eafec8 ?Begin@?$TArray@PAUTPackage@PackageSystem@@@@QBAPBQAUTPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eafed0 ?End@?$TArray@PAUTPackage@PackageSystem@@@@QAAPAPAUTPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eafee8 ?End@?$TArray@PAUTPackage@PackageSystem@@@@QBAPBQAUTPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eaff00 ??0?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAA@XZ
// FUNCTION: SHH360 0x82eaff78 ?Length@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QBAHXZ
// FUNCTION: SHH360 0x82eaff80 ?Begin@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAAPAUTAssetReference@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eaff88 ??0TAssetReference_Internal@TPackage@PackageSystem@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x82eaffa8 ?IsPtrType@?$type_utils@UTAssetReference_Internal@TPackage@PackageSystem@@@@SA_NXZ
// FUNCTION: SHH360 0x82eaffb0 ?IsInGlobalHeap@?$type_utils@UTAssetReference_Internal@TPackage@PackageSystem@@@@SA_NABUTAssetReference_Internal@TPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eaffb8 ?IsPtrType@?$type_utils@PAUTPackage@PackageSystem@@@@SA_NXZ
// FUNCTION: SHH360 0x82eaffc0 ?IsInGlobalHeap@?$type_utils@PAUTPackage@PackageSystem@@@@SA_NPBUTPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eaffc8 ?IsPtrType@?$type_utils@UTAssetRefSerializer@TPackage@PackageSystem@@@@SA_NXZ
// FUNCTION: SHH360 0x82eaffd0 ?IsInGlobalHeap@?$type_utils@UTAssetRefSerializer@TPackage@PackageSystem@@@@SA_NABUTAssetRefSerializer@TPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eaffd8 ?IsPtrType@?$type_utils@UTAssetReference@TPackage@PackageSystem@@@@SA_NXZ
// FUNCTION: SHH360 0x82eaffe0 ?IsInGlobalHeap@?$type_utils@UTAssetReference@TPackage@PackageSystem@@@@SA_NABUTAssetReference@TPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eb00f8 ?Begin@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAAPAUTAssetRefSerializer@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eb0100 ?End@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAAPAUTAssetRefSerializer@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eb01b0 ?Length@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QBAHXZ
// FUNCTION: SHH360 0x82eb01b8 ??4TAssetReference_Internal@TPackage@PackageSystem@@QAAAAU012@ABU012@@Z
// FUNCTION: SHH360 0x82eb01f8 ??$DestroyOpt@PAUTAssetReference_Internal@TPackage@PackageSystem@@@detail@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb0228 ??$DestroyOpt@PAPAUTPackage@PackageSystem@@@detail@opt@@YAXPAPAUTPackage@PackageSystem@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82eb0290 ??$DestroyOpt@PAUTAssetReference@TPackage@PackageSystem@@@detail@opt@@YAXPAUTAssetReference@TPackage@PackageSystem@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb0320 ??$UninitializedCopyOpt@PAPAUTPackage@PackageSystem@@PAPAU12@@detail@opt@@YAXPAPAUTPackage@PackageSystem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82eb0348 ??$Serialize@UTPackage@PackageSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82eb0360 ??$Deserialize@UTPackage@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82eb0378 ??$Deserialize@UTPackage@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82eb0390 ??$Deserialize@UTPackage@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82eb03a8 ?Back@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAAAAUTAssetRefSerializer@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eb03b8 ??$_Checked_base@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAPAUTAssetReference@TPackage@PackageSystem@@AAPAU123@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x82eb03c0 ??0?$pair@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@std@@QAA@ABQAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb03d8 ??$placement_new@UTAssetReference_Internal@TPackage@PackageSystem@@U123@@@YAPAUTAssetReference_Internal@TPackage@PackageSystem@@PAXABU012@@Z
// FUNCTION: SHH360 0x82eb0408 ??$MoveOpt@PAUTPackage@PackageSystem@@@detail@opt@@YAXPAPAUTPackage@PackageSystem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82eb0428 ??$placement_new@UTAssetReference@TPackage@PackageSystem@@U123@@@YAPAUTAssetReference@TPackage@PackageSystem@@PAXABU012@@Z
// FUNCTION: SHH360 0x82eb0458 ??$_Dist_type@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAPAHPAUTAssetReference@TPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eb0460 ??$_Val_type@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAPAUTAssetReference@TPackage@PackageSystem@@PAU123@@Z
// FUNCTION: SHH360 0x82eb0468 ??$swap@UTAssetReference@TPackage@PackageSystem@@@std@@YAXAAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb0570 ??$_Iter_random@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@std@@YA?AUrandom_access_iterator_tag@0@ABQAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb0578 ??$_Ptr_cat@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@std@@YA?AU_Nonscalar_ptr_iterator_tag@0@AAPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb0580 ??$_Copy_backward_opt@PAUTAssetReference@TPackage@PackageSystem@@PAU123@Uforward_iterator_tag@std@@@std@@YAPAUTAssetReference@TPackage@PackageSystem@@PAU123@00Uforward_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x82eb05e8 ??A?$TArray@PAUTPackage@PackageSystem@@@@QAAAAPAUTPackage@PackageSystem@@H@Z
// FUNCTION: SHH360 0x82eb05f0 ??A?$TArray@PAUTPackage@PackageSystem@@@@QBAABQAUTPackage@PackageSystem@@H@Z
// FUNCTION: SHH360 0x82eb05f8 ??A?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAAAAUTAssetRefSerializer@TPackage@PackageSystem@@H@Z
// FUNCTION: SHH360 0x82eb0600 ?End@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAAPAUTAssetReference@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eb0620 ??$Destroy@PAUTAssetReference_Internal@TPackage@PackageSystem@@@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb0628 ??$Destroy@PAPAUTPackage@PackageSystem@@@opt@@YAXPAPAUTPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb0630 ??$Destroy@PAUTAssetReference@TPackage@PackageSystem@@@opt@@YAXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb0638 ??A?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAAAAUTAssetReference_Internal@TPackage@PackageSystem@@H@Z
// FUNCTION: SHH360 0x82eb0640 ??$UninitializedCopy@PAPAUTPackage@PackageSystem@@PAPAU12@@opt@@YAXPAPAUTPackage@PackageSystem@@00@Z
// FUNCTION: SHH360 0x82eb0668 ??$_Checked_base@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAPAUTAssetReference@TPackage@PackageSystem@@AAPAU123@@Z
// FUNCTION: SHH360 0x82eb0670 ?Back@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAAAAUTAssetReference_Internal@TPackage@PackageSystem@@XZ
// FUNCTION: SHH360 0x82eb0680 ??$UninitializedCopyOpt@PAUTAssetReference_Internal@TPackage@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb06c0 ??$Move@PAPAUTPackage@PackageSystem@@PAPAU12@@opt@@YAXPAPAUTPackage@PackageSystem@@00@Z
// FUNCTION: SHH360 0x82eb06e0 ??$UninitializedCopyOpt@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetReference@TPackage@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb0720 ??$MoveOpt@PAUTAssetReference_Internal@TPackage@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb0760 ??$MoveOpt@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetReference@TPackage@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb07a0 ??$iter_swap@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb07d8 ??$_Med3@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@00@Z
// FUNCTION: SHH360 0x82eb09f0 ??$_Copy_backward_opt@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@std@@YAPAUTAssetReference@TPackage@PackageSystem@@PAU123@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x82eb0a50 ??$_Pop_heap@PAUTAssetReference@TPackage@PackageSystem@@HU123@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@00U123@PAH@Z
// FUNCTION: SHH360 0x82eb16e0 ??$UninitializedCopy@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetReference@TPackage@PackageSystem@@00@Z
// FUNCTION: SHH360 0x82eb1778 ??$Move@PAUTAssetReference@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetReference@TPackage@PackageSystem@@00@Z
// FUNCTION: SHH360 0x82eb1870 ??$_Make_heap@PAUTAssetReference@TPackage@PackageSystem@@HU123@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@0PAH0@Z
// FUNCTION: SHH360 0x82eb1948 ??$_Pop_heap_0@PAUTAssetReference@TPackage@PackageSystem@@U123@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@00@Z
// FUNCTION: SHH360 0x82eb19b8 ??0TAssetRefSerializer@TPackage@PackageSystem@@QAA@XZ
// FUNCTION: SHH360 0x82eb1a30 ?Erase@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAAXPAUTAssetReference_Internal@TPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eb1a38 ?Erase@?$TArray@PAUTPackage@PackageSystem@@@@QAAXPAPAUTPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eb1a40 ?Erase@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAAXPAUTAssetReference@TPackage@PackageSystem@@@Z
// FUNCTION: SHH360 0x82eb1f30 ??_GTAssetRefSerializer@TPackage@PackageSystem@@QAAPAXI@Z
// FUNCTION: SHH360 0x82eb2db0 ?Reserve@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAAXH@Z
// FUNCTION: SHH360 0x82eb2dc8 ??$DestroyOpt@PAUTAssetRefSerializer@TPackage@PackageSystem@@@detail@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb2e58 ??$_Insertion_sort@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb2e60 ??$_Sort_heap@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb2ef0 ??_GTPackage@PackageSystem@@QAAPAXI@Z
// FUNCTION: SHH360 0x82eb3330 ?AddAndGet@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAAAAUTAssetReference_Internal@TPackage@PackageSystem@@ABU234@@Z
// FUNCTION: SHH360 0x82eb33b0 ??$sort_heap@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb3c80 ?XML_Serialize@TAssetReference_Internal@TPackage@PackageSystem@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82eb3de0 ??0TAssetRefSerializer@TPackage@PackageSystem@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x82eb3e58 ??$sort@PAUTAssetReference@TPackage@PackageSystem@@@std@@YAXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb3e68 ??$XML_SerializationDelegate@UTAssetReference_Internal@TPackage@PackageSystem@@@@YAXAAUTAssetReference_Internal@TPackage@PackageSystem@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82eb3ec8 ??4TAssetRefSerializer@TPackage@PackageSystem@@QAAAAU012@ABU012@@Z
// FUNCTION: SHH360 0x82eb3f08 ??$placement_new@UTAssetRefSerializer@TPackage@PackageSystem@@U123@@@YAPAUTAssetRefSerializer@TPackage@PackageSystem@@PAXABU012@@Z
// FUNCTION: SHH360 0x82eb3f20 ??0TAssetRefSerializer@TPackage@PackageSystem@@QAA@IPAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@@Z
// FUNCTION: SHH360 0x82eb3f98 ??$Sort@PAUTAssetReference@TPackage@PackageSystem@@@Std@@YAXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH360 0x82eb4648 ??$UninitializedCopyOpt@PAUTAssetRefSerializer@TPackage@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82eb4b90 ??$Move@PAUTAssetRefSerializer@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@00@Z
// FUNCTION: SHH360 0x82eb4bc0 ?XML_Serialize@TAssetRefSerializer@TPackage@PackageSystem@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82eb4da0 ??$XML_SerializationDelegate@UTAssetRefSerializer@TPackage@PackageSystem@@@@YAXAAUTAssetRefSerializer@TPackage@PackageSystem@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82eb51b0 ?Reserve@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAAXH@Z
// FUNCTION: SHH360 0x82eb5418 ?AddAndGet@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAAAAUTAssetRefSerializer@TPackage@PackageSystem@@ABU234@@Z
// FUNCTION: SHH360 0x82eb60a8 ??$Serialize@UTPackage@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82eb6188 ??$Serialize@UTPackage@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82eb6190 ??$Deserialize@UTPackage@PackageSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82eb6ad0 ??$XML_SerializeText@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@QAA_NPBDAAUTPackage@PackageSystem@@ABUTFileName@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH360 0x82eafae0 static ValidateName
