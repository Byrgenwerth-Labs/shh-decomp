#include "RndTextureProcedureManager.h"
#include "RndTextureProcedureList.h"
#include "../Geometry/RndRenderable.h"
#include "../Geometry/RndModel.hpp"
#include "../Geometry/RndMesh.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#ifdef _XBOX
#include <xtl.h>
#include "../../../Standard/StdCriticalSection.h"
static const STD_CRITSEC_CATEGORY RND_CRITSEC_PROCEDURALTEXTURESYSTEM = static_cast<STD_CRITSEC_CATEGORY>(27);
#else
#include <windows.h>
#endif

TRndTextureProcedureManager TRndTextureProcedureManager::s_Instance;
enum { INITIAL_PROCEDURE_CAPACITY = 128 };











TRndTextureProcedureManager::TRndTextureProcedureManager() : m_bInitialized(false) // FUNCTION: SHH 0x11070a10 // FUNCTION: SHH360 0x828881e0
{

}

TRndTextureProcedureManager::~TRndTextureProcedureManager() // FUNCTION: SHH 0x11070a90 // FUNCTION: SHH360 0x82888340
{

}


void TRndTextureProcedureManager::Initialize() // FUNCTION: SHH 0x11070b00 // FUNCTION: SHH360 0x82888868
{
	ASSERT(s_Instance.m_bInitialized == FALSE);
	if (s_Instance.m_bInitialized)
		return;


	s_Instance.m_Associations.Reserve(INITIAL_PROCEDURE_CAPACITY);
	s_Instance.m_Procedures.Reserve(INITIAL_PROCEDURE_CAPACITY);
	s_Instance.m_Lists.Reserve(INITIAL_PROCEDURE_CAPACITY);
#ifdef _XBOX
	s_Instance.m_NewProcedures.Reserve(INITIAL_PROCEDURE_CAPACITY);
	s_Instance.m_NewLists.Reserve(INITIAL_PROCEDURE_CAPACITY);
	s_Instance.m_NewAssociations.Reserve(INITIAL_PROCEDURE_CAPACITY);
#endif
	s_Instance.m_TemplateLists.Reserve(INITIAL_PROCEDURE_CAPACITY);



	s_Instance.m_bInitialized = true;
}

void TRndTextureProcedureManager::Deinitialize() // FUNCTION: SHH 0x11070bc0 // FUNCTION: SHH360 0x82885d60
{
	ASSERT(s_Instance.m_bInitialized == TRUE);
	if (!s_Instance.m_bInitialized)
		return;

	s_Instance.m_bInitialized = false;
}




TRndTextureProcedureList* TRndTextureProcedureManager::AddNewTextureProcedureList(TRndRenderable* renderable) // FUNCTION: SHH 0x11070c10 // FUNCTION: SHH360 0x82888978
{
	TRndTextureProcedureList* newList = new TRndTextureProcedureList;


	Association newAssociation;

	newAssociation.list = newList;
	newAssociation.renderable = renderable;
#ifdef _XBOX
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(RND_CRITSEC_PROCEDURALTEXTURESYSTEM));
	GetInstance().m_NewAssociations.Push(newAssociation);
	GetInstance().m_NewLists.Push(newList);
#else
	GetInstance().m_Associations.Push(newAssociation);
	GetInstance().m_Lists.Push(newList);
	++newList->m_ReferenceCount;
#endif


	return newList;
}
void TRndTextureProcedureManager::AttachSharedTextureProcedureList(TRndTextureProcedureList* list, TRndRenderable* renderable) // FUNCTION: SHH 0x11070cf0 // FUNCTION: SHH360 0x82888a28
{


	Association newAssociation;
	newAssociation.list = list;
	newAssociation.renderable = renderable;
#ifdef _XBOX
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(RND_CRITSEC_PROCEDURALTEXTURESYSTEM));
	GetInstance().m_NewAssociations.Push(newAssociation);
#else
	GetInstance().m_Associations.Push(newAssociation);
	++list->m_ReferenceCount;
#endif

}

void TRndTextureProcedureManager::RemoveTextureProcedureList(TRndRenderable* renderable, TRndTextureProcedureList* list) // FUNCTION: SHH 0x11070d40 // FUNCTION: SHH360 0x828883a0
{
	if (!s_Instance.m_bInitialized)
		return;

	TArray<Association>& associations = GetInstance().m_Associations;
	for (int i = associations.Length() - 1; i >= 0; --i)
	{
		if (associations[i].renderable == renderable &&
		    (associations[i].list == list || list == NULL))
		{
#ifdef _XBOX
			associations[i].deleteMe = true;
#else
			--associations[i].list->m_ReferenceCount;
			associations.Remove(i);
#endif
		}
	}

#ifdef _XBOX
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(RND_CRITSEC_PROCEDURALTEXTURESYSTEM));
	TArray<Association>& newAssociations = GetInstance().m_NewAssociations;
	for (int i = newAssociations.Length() - 1; i >= 0; --i)
	{
		if (newAssociations[i].renderable == renderable &&
		    (newAssociations[i].list == list || list == NULL))
			newAssociations.Remove(i);
	}
#endif
}


void TRndTextureProcedureManager::RegisterTextureProcedure(TRndTextureProcedure* procedure) // FUNCTION: SHH 0x11070e00 // FUNCTION: SHH360 0x82888580
{
#ifdef _XBOX
	GetInstance().m_NewProcedures.Add(procedure);
#else
	GetInstance().m_Procedures.Add(procedure);
#endif
}

TRndTextureProcedureList* TRndTextureProcedureManager::GetTextureProcedureList(const TRndRenderable* renderable, TRndTextureProcedureList* searchStart) // FUNCTION: SHH 0x11070e20 // FUNCTION: SHH360 0x82886470
{
	if (!renderable)
		return NULL;

	bool foundSearchStart = false;
	if (!searchStart)
		foundSearchStart = true;

	for (Association* association = GetInstance().m_Associations.Begin();
	     association != GetInstance().m_Associations.End(); ++association)
	{
		if (association->list == searchStart)
			foundSearchStart = true;

		if (!foundSearchStart)
			continue;

		if (association->renderable == renderable)
			return association->list;
	}




	return NULL;
}

void TRndTextureProcedureManager::UpdateInternal() // FUNCTION: SHH 0x11070ec0 // FUNCTION: SHH360 0x828868d0
{
	ASSERT(s_Instance.m_bInitialized);
	if (!s_Instance.m_bInitialized)
		return;



































#ifndef _XBOX
	for (int i = s_Instance.m_Lists.Length() - 1; i >= 0; --i)
	{
		if (s_Instance.m_Lists[i]->m_ReferenceCount <= 0)
		{
			delete s_Instance.m_Lists[i];
			s_Instance.m_Lists.Remove(i);
		}
	}
	for (int i = s_Instance.m_Procedures.Length() - 1; i >= 0; --i)
	{
		if (s_Instance.m_Procedures[i]->GetReferenceCount() <= 0)
		{
			delete s_Instance.m_Procedures[i];
			s_Instance.m_Procedures.Remove(i);
		}
	}
#endif
	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::VISIBLE_THIS_FRAME, false);

	for (Association* it = s_Instance.m_Associations.Begin(); it != s_Instance.m_Associations.End(); ++it)
	{
		if (it->renderable->IsCurrentlyVisibleToCamera())
		{
			for (int i = 0; i < it->list->m_ProcedureList.Length(); ++i)
				it->list->m_ProcedureList[i]->SetFlag(TRndTextureProcedure::VISIBLE_THIS_FRAME, true);
		}
	}

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
	{
		if (!(*it)->GetFlag(TRndTextureProcedure::EXECUTE_PER_CAMERA) && (*it)->GetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME))
			continue;
		(*it)->ExecuteUpdate();
	}

	for (Association* it = s_Instance.m_Associations.Begin(); it != s_Instance.m_Associations.End(); ++it)
	{
		if (it->renderable->IsCurrentlyVisibleToCamera())
		{
			for (int i = 0; i < it->list->m_ProcedureList.Length(); ++i)
			{
				TRndTextureProcedure* procedure = it->list->m_ProcedureList[i];
				if (!procedure->GetFlag(TRndTextureProcedure::EXECUTE_PER_CAMERA) && procedure->GetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME))
					continue;
				procedure->ExecuteVisible(it->renderable);
			}
		}
	}

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME, true);
}

void TRndTextureProcedureManager::ReleaseTextureProcedureXMLTemplate(TRndMaterial* ownerMaterial) // FUNCTION: SHH 0x110712a0 // FUNCTION: SHH360 0x82888a88
{
	ASSERT(ownerMaterial != NULL);

	for (int i = GetInstance().m_TemplateLists.Length() - 1; i >= 0; --i)
	{
		if (GetInstance().m_TemplateLists[i].m_OwnerMaterial == ownerMaterial)
			GetInstance().m_TemplateLists.Remove(i);
	}
}

void TRndTextureProcedureManager::LoadTextureProcedureXMLTemplate(const char* filename, TRndMaterial* ownerMaterial) // FUNCTION: SHH 0x11071340 // FUNCTION: SHH360 0x82888b98
{
	TIDString fileID(filename);


	for (int i = 0; i < GetInstance().m_TemplateLists.Length(); ++i)
		if (GetInstance().m_TemplateLists[i].m_SourceFilenameID == fileID)
			return;

	ProcedureListTemplate newTemplate;
	newTemplate.m_SourceFilenameID = TIDString(filename);
	newTemplate.m_List = new TRndTextureProcedureList;
	newTemplate.m_List->PopulateFromXML(filename);
	newTemplate.m_OwnerMaterial = ownerMaterial;
	GetInstance().m_TemplateLists.Add(newTemplate);
}


void TRndTextureProcedureManager::InstantiateTemplatesForModel(TRndModel* renderable) // FUNCTION: SHH 0x11071560 // FUNCTION: SHH360 0x82886c70
{
	for (int meshIndex = 0; meshIndex < renderable->GetNumMeshes(); ++meshIndex)
	{
		TRndMeshStatic* mesh = renderable->GetMesh(meshIndex);
		for (int matIndex = 0; matIndex < mesh->GetNumGeometries(); ++matIndex)
		{
			for (int templateIndex = 0; templateIndex < GetInstance().m_TemplateLists.Length(); ++templateIndex)
			{
				if (mesh->GetMaterial(matIndex).GetPtr() == GetInstance().m_TemplateLists[templateIndex].m_OwnerMaterial)
				{
				}
			}
		}
	}
}



void TRndTextureProcedureManager::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11071670 // FUNCTION: SHH360 0x82888d28
{
#ifdef _XBOX
	if (!s_Instance.m_bInitialized)
		return;


	for (int i = 0; i < m_NewProcedures.Length(); ++i)
		m_Procedures.Add(m_NewProcedures[i]);
	m_NewProcedures.Clear();


	for (int i = 0; i < m_NewLists.Length(); ++i)
		m_Lists.Add(m_NewLists[i]);
	m_NewLists.Clear();




	for (int i = m_Associations.Length() - 1; i >= 0; --i)
	{
		if (m_Associations[i].deleteMe)
		{
			--m_Associations[i].list->m_ReferenceCount;
			m_Associations.Remove(i);
		}
	}


	for (int i = 0; i < m_NewAssociations.Length(); ++i)
	{
		++m_NewAssociations[i].list->m_ReferenceCount;
		m_Associations.Add(m_NewAssociations[i]);
	}
	m_NewAssociations.Clear();






	for (int i = 0; i < m_Lists.Length(); ++i)
		m_Lists[i]->SynchronizeForMultithreading();



	for (int i = s_Instance.m_Lists.Length() - 1; i >= 0; --i)
	{
		if (s_Instance.m_Lists[i]->m_ReferenceCount <= 0)
		{
			delete s_Instance.m_Lists[i];
			s_Instance.m_Lists.Remove(i);
		}
	}


	for (int i = s_Instance.m_Procedures.Length() - 1; i >= 0; --i)
	{
		if (s_Instance.m_Procedures[i]->GetReferenceCount() <= 0)
		{
			delete s_Instance.m_Procedures[i];
			s_Instance.m_Procedures.Remove(i);
		}
	}



	for (int i = m_Procedures.Length() - 1; i >= 0; --i)
		m_Procedures[i]->SynchronizeForMultithreading();
#endif
}














void TRndTextureProcedureManager::BeginFrameInternal() // FUNCTION: SHH 0x11071680 // FUNCTION: SHH360 0x82886530
{

	for (TRndTextureProcedure** it = s_Instance.m_Procedures.Begin(); it != s_Instance.m_Procedures.End(); ++it)
		(*it)->SetFlag(TRndTextureProcedure::EXECUTED_THIS_FRAME, false);
}

void TRndTextureProcedureManager::OnMapUnload() // FUNCTION: SHH 0x110716d0
{
	s_Instance.m_Associations.Clear();
	for (int i = 0; i < s_Instance.m_Lists.Length(); ++i)
		delete s_Instance.m_Lists[i];
	s_Instance.m_Lists.Clear();
	for (int i = 0; i < s_Instance.m_Procedures.Length(); ++i)
		delete s_Instance.m_Procedures[i];
	s_Instance.m_Procedures.Clear();
}

inline TRndTextureProcedureList::TRndTextureProcedureList() : m_ReferenceCount(0) // FUNCTION: SHH 0x11071b40 // FUNCTION: SHH360 0x82887700
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11071c70 ??1ProcedureListTemplate@TRndTextureProcedureManager@@QAE@XZ // FUNCTION: SHH360 0x82885e00
// FUNCTION: SHH 0x11072910 ??_G?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82887160
// FUNCTION: SHH 0x11072950 ??_E?$TArray@PAUTRndTextureProcedureList@@@@UAEPAXI@Z // FUNCTION: SHH360 0x828871b0
// FUNCTION: SHH 0x11072990 ??_G?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82887ae8

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11071c90 ??0?$TArray@PAVTRndTextureProcedure@@@@QAE@XZ // FUNCTION: SHH360 0x82885e58
// FUNCTION: SHH 0x11071d10 ??0?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAE@XZ // FUNCTION: SHH360 0x82885eb0
// FUNCTION: SHH 0x11071d90 ??1?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAE@XZ // FUNCTION: SHH360 0x82886f10
// FUNCTION: SHH 0x11071ea0 ?Clear@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXXZ // FUNCTION: SHH360 0x82886f88
// FUNCTION: SHH 0x11071f40 ?OnHeapSwitch@?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEXXZ // FUNCTION: SHH360 0x82885f08
// FUNCTION: SHH 0x11071f80 ?OnHeapReset@?$TArray@UAssociation@TRndTextureProcedureManager@@@@UAEXXZ // FUNCTION: SHH360 0x82886fd0
// FUNCTION: SHH 0x11072060 ?Remove@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAE_NH@Z // FUNCTION: SHH360 0x828877e0
// FUNCTION: SHH 0x110720d0 ??0?$TArray@PAUTRndTextureProcedureList@@@@QAE@XZ // FUNCTION: SHH360 0x82885f58
// FUNCTION: SHH 0x11072150 ??1?$TArray@PAUTRndTextureProcedureList@@@@UAE@XZ // FUNCTION: SHH360 0x82887038
// FUNCTION: SHH 0x11072240 ?Clear@?$TArray@PAUTRndTextureProcedureList@@@@QAEXXZ // FUNCTION: SHH360 0x828870b0
// FUNCTION: SHH 0x110722c0 ?OnHeapSwitch@?$TArray@PAUTRndTextureProcedureList@@@@UAEXXZ // FUNCTION: SHH360 0x82885fb0
// FUNCTION: SHH 0x11072300 ?OnHeapReset@?$TArray@PAUTRndTextureProcedureList@@@@UAEXXZ // FUNCTION: SHH360 0x828870f8
// FUNCTION: SHH 0x110723c0 ?Remove@?$TArray@PAUTRndTextureProcedureList@@@@QAE_NH@Z // FUNCTION: SHH360 0x82887940
// FUNCTION: SHH 0x11072430 ??0?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAE@XZ // FUNCTION: SHH360 0x82885fd8
// FUNCTION: SHH 0x110724b0 ??1?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAE@XZ // FUNCTION: SHH360 0x828879a8
// FUNCTION: SHH 0x110725b0 ?OnHeapSwitch@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEXXZ // FUNCTION: SHH360 0x82886030
// FUNCTION: SHH 0x110725f0 ?OnHeapReset@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@UAEXXZ // FUNCTION: SHH360 0x82887a50
// FUNCTION: SHH 0x110726c0 ?Add@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEHABUProcedureListTemplate@TRndTextureProcedureManager@@@Z // FUNCTION: SHH360 0x828886d8
// FUNCTION: SHH 0x110728a0 ?Remove@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAE_NH@Z // FUNCTION: SHH360 0x82888800
// FUNCTION: SHH 0x110729d0 ?At@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEAAUAssociation@TRndTextureProcedureManager@@H@Z // FUNCTION: SHH360 0x82886088
// FUNCTION: SHH 0x11072ac0 ?Add@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEHABUAssociation@TRndTextureProcedureManager@@@Z // FUNCTION: SHH360 0x828885d8
// FUNCTION: SHH 0x11072c30 ?Erase@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXPAUAssociation@TRndTextureProcedureManager@@0@Z // FUNCTION: SHH360 0x82887200
// FUNCTION: SHH 0x11072d40 ?SetAllocLength@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82887b38
// FUNCTION: SHH 0x11072f80 ?At@?$TArray@PAUTRndTextureProcedureList@@@@QAEAAPAUTRndTextureProcedureList@@H@Z // FUNCTION: SHH360 0x82886138
// FUNCTION: SHH 0x11073070 ?Add@?$TArray@PAUTRndTextureProcedureList@@@@QAEHABQAUTRndTextureProcedureList@@@Z // FUNCTION: SHH360 0x82887860
// FUNCTION: SHH 0x110731d0 ?Erase@?$TArray@PAUTRndTextureProcedureList@@@@QAEXPAPAUTRndTextureProcedureList@@0@Z // FUNCTION: SHH360 0x828872c8
// FUNCTION: SHH 0x110732b0 ?SetAllocLength@?$TArray@PAUTRndTextureProcedureList@@@@QAEXH@Z // FUNCTION: SHH360 0x82887370
// FUNCTION: SHH 0x11073460 ?At@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEAAUProcedureListTemplate@TRndTextureProcedureManager@@H@Z // FUNCTION: SHH360 0x828861e8
// FUNCTION: SHH 0x11073550 ?Erase@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEXPAUProcedureListTemplate@TRndTextureProcedureManager@@0@Z // FUNCTION: SHH360 0x82887e18
// FUNCTION: SHH 0x11073660 ?SetAllocLength@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82887f10
// FUNCTION: SHH 0x11073840 ?Expand@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82888078
// FUNCTION: SHH 0x110738e0 ?MoveToNewBuffer@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@AAEXXZ // FUNCTION: SHH360 0x82888120
// FUNCTION: SHH 0x110739d0 ??$Destroy@PAUProcedureListTemplate@TRndTextureProcedureManager@@@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@0@Z // FUNCTION: SHH360 0x828875c0
// FUNCTION: SHH 0x11073a40 ?Expand@?$TArray@UAssociation@TRndTextureProcedureManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82887cb8
// FUNCTION: SHH 0x11073ae0 ?Allocate@?$TArray@UAssociation@TRndTextureProcedureManager@@@@CAPAUAssociation@TRndTextureProcedureManager@@H@Z // FUNCTION: SHH360 0x828862d0
// FUNCTION: SHH 0x11073b30 ?MoveToNewBuffer@?$TArray@UAssociation@TRndTextureProcedureManager@@@@AAEXXZ // FUNCTION: SHH360 0x82887d60
// FUNCTION: SHH 0x11073c10 ?Expand@?$TArray@PAUTRndTextureProcedureList@@@@AAEXH@Z // FUNCTION: SHH360 0x82887488
// FUNCTION: SHH 0x11073cb0 ?Allocate@?$TArray@PAUTRndTextureProcedureList@@@@CAPAPAUTRndTextureProcedureList@@H@Z // FUNCTION: SHH360 0x82886308
// FUNCTION: SHH 0x11073d00 ?MoveToNewBuffer@?$TArray@PAUTRndTextureProcedureList@@@@AAEXXZ // FUNCTION: SHH360 0x82887530
// FUNCTION: SHH 0x11073db0 ?Allocate@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@CAPAUProcedureListTemplate@TRndTextureProcedureManager@@H@Z // FUNCTION: SHH360 0x82886338
// FUNCTION: SHH 0x11073e00 ??$Move@PAUProcedureListTemplate@TRndTextureProcedureManager@@PAU12@@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@00@Z // FUNCTION: SHH360 0x828876d0

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82885d48 ??0Association@TRndTextureProcedureManager@@QAA@XZ
// FUNCTION: SHH360 0x82885dc8 ??0ProcedureListTemplate@TRndTextureProcedureManager@@QAA@XZ
// FUNCTION: SHH360 0x82885e08 ??_GTRndTextureProcedureList@@AAAPAXI@Z
// FUNCTION: SHH360 0x82885f28 ?Length@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82885f30 ?Begin@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAAPAUAssociation@TRndTextureProcedureManager@@XZ
// FUNCTION: SHH360 0x82885f38 ?End@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAAPAUAssociation@TRndTextureProcedureManager@@XZ
// FUNCTION: SHH360 0x82885fd0 ?Length@?$TArray@PAUTRndTextureProcedureList@@@@QBAHXZ
// FUNCTION: SHH360 0x82886050 ?Length@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82886058 ?IsPtrType@?$type_utils@UAssociation@TRndTextureProcedureManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82886060 ?IsInGlobalHeap@?$type_utils@UAssociation@TRndTextureProcedureManager@@@@SA_NABUAssociation@TRndTextureProcedureManager@@@Z
// FUNCTION: SHH360 0x82886068 ?IsPtrType@?$type_utils@PAUTRndTextureProcedureList@@@@SA_NXZ
// FUNCTION: SHH360 0x82886070 ?IsInGlobalHeap@?$type_utils@PAUTRndTextureProcedureList@@@@SA_NPBUTRndTextureProcedureList@@@Z
// FUNCTION: SHH360 0x82886078 ?IsPtrType@?$type_utils@UProcedureListTemplate@TRndTextureProcedureManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82886080 ?IsInGlobalHeap@?$type_utils@UProcedureListTemplate@TRndTextureProcedureManager@@@@SA_NABUProcedureListTemplate@TRndTextureProcedureManager@@@Z
// FUNCTION: SHH360 0x82886118 ?Begin@?$TArray@PAUTRndTextureProcedureList@@@@QAAPAPAUTRndTextureProcedureList@@XZ
// FUNCTION: SHH360 0x82886120 ?End@?$TArray@PAUTRndTextureProcedureList@@@@QAAPAPAUTRndTextureProcedureList@@XZ
// FUNCTION: SHH360 0x828861c0 ?Begin@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAAPAUProcedureListTemplate@TRndTextureProcedureManager@@XZ
// FUNCTION: SHH360 0x828861c8 ?End@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAAPAUProcedureListTemplate@TRndTextureProcedureManager@@XZ
// FUNCTION: SHH360 0x82886278 ??4ProcedureListTemplate@TRndTextureProcedureManager@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82886300 ??$DestroyOpt@PAUAssociation@TRndTextureProcedureManager@@@detail@opt@@YAXPAUAssociation@TRndTextureProcedureManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82886330 ??$DestroyOpt@PAPAUTRndTextureProcedureList@@@detail@opt@@YAXPAPAUTRndTextureProcedureList@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82886368 ??_GProcedureListTemplate@TRndTextureProcedureManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x828863c0 ??$UninitializedCopyOpt@PAPAUTRndTextureProcedureList@@PAPAU1@@detail@opt@@YAXPAPAUTRndTextureProcedureList@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x828863e8 ??$MoveOpt@PAUTRndTextureProcedureList@@@detail@opt@@YAXPAPAUTRndTextureProcedureList@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82886408 ??$placement_new@UAssociation@TRndTextureProcedureManager@@U12@@@YAPAUAssociation@TRndTextureProcedureManager@@PAXABU01@@Z
// FUNCTION: SHH360 0x82886438 ??$placement_new@UProcedureListTemplate@TRndTextureProcedureManager@@U12@@@YAPAUProcedureListTemplate@TRndTextureProcedureManager@@PAXABU01@@Z
// FUNCTION: SHH360 0x828865a8 ??A?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAAAAUAssociation@TRndTextureProcedureManager@@H@Z
// FUNCTION: SHH360 0x828865b0 ??A?$TArray@PAUTRndTextureProcedureList@@@@QAAAAPAUTRndTextureProcedureList@@H@Z
// FUNCTION: SHH360 0x828865b8 ??A?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAAAAUProcedureListTemplate@TRndTextureProcedureManager@@H@Z
// FUNCTION: SHH360 0x828865c0 ??$Destroy@PAUAssociation@TRndTextureProcedureManager@@@opt@@YAXPAUAssociation@TRndTextureProcedureManager@@0@Z
// FUNCTION: SHH360 0x828865c8 ??$Destroy@PAPAUTRndTextureProcedureList@@@opt@@YAXPAPAUTRndTextureProcedureList@@0@Z
// FUNCTION: SHH360 0x828865d0 ??$UninitializedCopy@PAPAUTRndTextureProcedureList@@PAPAU1@@opt@@YAXPAPAUTRndTextureProcedureList@@00@Z
// FUNCTION: SHH360 0x828865f8 ??$Move@PAPAUTRndTextureProcedureList@@PAPAU1@@opt@@YAXPAPAUTRndTextureProcedureList@@00@Z
// FUNCTION: SHH360 0x82886618 ??$DestroyOpt@PAUProcedureListTemplate@TRndTextureProcedureManager@@@detail@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82886668 ??$UninitializedCopyOpt@PAUAssociation@TRndTextureProcedureManager@@PAU12@@detail@opt@@YAXPAUAssociation@TRndTextureProcedureManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x828866a8 ??$MoveOpt@PAUAssociation@TRndTextureProcedureManager@@PAU12@@detail@opt@@YAXPAUAssociation@TRndTextureProcedureManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x828866e8 ??$UninitializedCopyOpt@PAUProcedureListTemplate@TRndTextureProcedureManager@@PAU12@@detail@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82886730 ??$MoveOpt@PAUProcedureListTemplate@TRndTextureProcedureManager@@PAU12@@detail@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x828875f0 ??$UninitializedCopy@PAUAssociation@TRndTextureProcedureManager@@PAU12@@opt@@YAXPAUAssociation@TRndTextureProcedureManager@@00@Z
// FUNCTION: SHH360 0x82887638 ??$Move@PAUAssociation@TRndTextureProcedureManager@@PAU12@@opt@@YAXPAUAssociation@TRndTextureProcedureManager@@00@Z
// FUNCTION: SHH360 0x82887680 ??$UninitializedCopy@PAUProcedureListTemplate@TRndTextureProcedureManager@@PAU12@@opt@@YAXPAUProcedureListTemplate@TRndTextureProcedureManager@@00@Z
// FUNCTION: SHH360 0x828877c8 ?Reserve@?$TArray@PAVTRndTextureProcedure@@@@QAAXH@Z
// FUNCTION: SHH360 0x82887848 ?Reserve@?$TArray@PAUTRndTextureProcedureList@@@@QAAXH@Z
// FUNCTION: SHH360 0x828879a0 ?Push@?$TArray@PAUTRndTextureProcedureList@@@@QAAXABQAUTRndTextureProcedureList@@@Z
// FUNCTION: SHH360 0x828885c0 ?Reserve@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x828886b8 ?Push@?$TArray@UAssociation@TRndTextureProcedureManager@@@@QAAXABUAssociation@TRndTextureProcedureManager@@@Z
// FUNCTION: SHH360 0x828886c0 ?Reserve@?$TArray@UProcedureListTemplate@TRndTextureProcedureManager@@@@QAAXH@Z

// FUNCTION: SHH360 0x831944f0 static ??__E?s_Instance@TRndTextureProcedureManager@@0V1@A@@YAXXZ
// FUNCTION: SHH360 0x832dfb18 static ??__F?s_Instance@TRndTextureProcedureManager@@0V1@A@@YAXXZ
