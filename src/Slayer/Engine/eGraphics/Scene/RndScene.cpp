#include "RndScene.h"
#ifdef _XBOX
#include "RndLight.hpp"
#include "../Geometry/RndIMM.h"
#endif
#include "RndCamera.hpp"
#include "RndAgent.h"
#include "../Geometry/RndRenderable.h"
#include "RndPortalAgent.h"
#include "RndWorldAgent.h"
#include "RndSimpleWorldAgent.h"
#include "RndUIAgent.h"
#include "RndSector.h"
#include "../Geometry/rndModel.h"
#include "../Geometry/RndMesh.h"
#include "../system/RndDisplayManager.h"
#include "../system/RndDeviceManager.h"
#include "../system/RndMemory.h"
#include "../../../Standard/StdMem_Track.h"
#ifdef _XBOX
TRndSceneLink* TRndSceneLinkManager::s_pLink = 0;
TRndSceneLink** TRndSceneLinkManager::s_ppLink = 0;
TRndSceneLink** TRndSceneLinkManager::s_ppNextLink = 0;
TRndLink* TRndLinkManager::s_pLink = 0;
TRndLink** TRndLinkManager::s_ppLink = 0;
TRndLink** TRndLinkManager::s_ppNextLink = 0;
#else
TRndSceneLink* TRndSceneLinkManager::s_pLink; // GLOBAL: SHH 0x11e0ced0
TRndSceneLink** TRndSceneLinkManager::s_ppLink; // GLOBAL: SHH 0x11e0ced4
TRndSceneLink** TRndSceneLinkManager::s_ppNextLink; // GLOBAL: SHH 0x11e0ced8
TRndLink* TRndLinkManager::s_pLink; TRndLink** TRndLinkManager::s_ppLink; TRndLink** TRndLinkManager::s_ppNextLink;
#endif
unsigned short TRndScene::m_numActiveLists; // GLOBAL: SHH 0x11e0ceec
TRndScene::TRndAgentInput TRndScene::m_agentInput[RND_SCENE_MAX_LISTS]; // GLOBAL: SHH 0x11e0cef0
short TRndScene::m_debug3DList = -1; // GLOBAL: SHH 0x11900f6c
short TRndScene::m_debug2DList = -1; // GLOBAL: SHH 0x11900f70
TRndCameraCache::TRndCameraCache() // FUNCTION: SHH 0x110f3120 // FUNCTION: SHH360 0x8291dd18
{
	m_pCamera = 0;
	m_pNext = 0;
	m_complete = false;
}
TRndCameraCache::~TRndCameraCache() // FUNCTION: SHH 0x110f31d0 // FUNCTION: SHH360 0x8291d0c8
{
	m_pCamera = 0;
	m_pNext = 0;
	m_complete = false;
}
unsigned short TRndScene::m_defaultWorldId = 0xFFFF; unsigned short TRndScene::m_defaultUI2DId = 0xFFFF; unsigned short TRndScene::m_defaultUI3DId = 0xFFFF;
unsigned short TRndScene::m_defaultUI2DPost3DId = 0xFFFF; unsigned short TRndScene::m_defaultScreenFXID = 0xFFFF; unsigned short TRndScene::m_loadingScreenId = 0xFFFF;

TRndScene::TRndAgentInput::TRndAgentInput() // FUNCTION: SHH 0x110f3280 // FUNCTION: SHH360 0x8291e058
{
	m_pAgent = 0;
	for (int i = 0; i < NUM_INPUT_LISTS; ++i)
	{
		m_bClearZ[i] = false;
		m_bEnabled[i] = true;
	}
	m_bPreviousEnabled = true;
	m_ownerID = RND_INVALID_OWNERID;
}

TRndScene::TRndAgentInput::~TRndAgentInput() // FUNCTION: SHH 0x110f3300 // FUNCTION: SHH360 0x8291d100
{ }

TRndSceneList::TRndSceneList() // FUNCTION: SHH 0x110f3320 // FUNCTION: SHH360 0x8291d128
{
	m_listVectorBit = 0;
	m_cameraList.Clear();
	m_renderableList.Clear();
	m_persistentRenderableList.Clear();
	m_lightList.Clear();
	m_reflectionPlaneList.Clear();
	m_persistentLightList.Clear();
}

TRndSceneList::~TRndSceneList() // FUNCTION: SHH 0x110f3430 // FUNCTION: SHH360 0x8291bcf0
{

}

void TRndSceneList::Clear() // FUNCTION: SHH 0x110f3450 // FUNCTION: SHH360 0x8291d200
{
	m_renderableList.Clear();
	m_cameraList.Clear();
	m_lightList.Clear();
	m_reflectionPlaneList.Clear();
}

void TRndSceneLinkManager::Clear() // FUNCTION: SHH 0x110f3490 // FUNCTION: SHH360 0x8291bd00
{

	m_pHead = 0;
	m_ppTail = &m_pHead;
}

void TRndSceneList::AddCamera(const TRndCamera* pCamera) // FUNCTION: SHH 0x110f34b0 // FUNCTION: SHH360 0x8291bd10
{

	TRndSceneLink* head = m_cameraList.GetHead();


	ASSERTMSG(pCamera, TString("Tried to add NULL camera to scene list"));
	while (head)
	{
		if (head->m_pData == pCamera)
		{
			return;
		}
		head = head->m_pNext;
	}
	TRndSceneLink* pNewSceneLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
	pNewSceneLink->m_pData = const_cast<TRndCamera*>(pCamera);
	pNewSceneLink->m_type = RND_SCENELINK_CAMERA;
	m_cameraList.AddLink(pNewSceneLink);


}



void TRndSceneList::RemoveCamera(TRndCamera* pCamera) // FUNCTION: SHH 0x110f3600 // FUNCTION: SHH360 0x8291bdf0
{
	TRndSceneLink* pLink = m_cameraList.BeginIterator();
	while (pLink)
	{
		if (pLink->m_pData == pCamera)
		{
			m_cameraList.DeleteElement();
		}
		pLink = m_cameraList.NextElement();
	}
	m_cameraList.EndIterator();




}



bool TRndSceneList::AddPersistentLight(const void* pLight) // FUNCTION: SHH 0x110f3710 // FUNCTION: SHH360 0x8291be80
{
	TRndSceneLink* pCurrent = m_persistentLightList.GetHead();
	while (pCurrent)
	{
		if (pCurrent->m_pData == pLight)
		{
			return false;
		}
		pCurrent = pCurrent->m_pNext;
	}
	TRndSceneLink* pLink = new TRndSceneLink;
	if (pLink)
	{
		pLink->m_pData = const_cast<void*>(pLight);
		pLink->m_type = RND_SCENELINK_LIGHT;
		m_persistentLightList.AddLink(pLink);
		return true;
	}
	return false;





}



bool TRndSceneList::AddRenderable(TRndRenderable* pRenderable, unsigned int addPerFrame) // FUNCTION: SHH 0x110f37e0 // FUNCTION: SHH360 0x8291bf38
{
	if (!(pRenderable->m_renderListFlags & m_listVectorBit))
	{




		ASSERTMSG(pRenderable, TString("Tried to add NULL renderable to scene list"));

		TRndSceneLink* pNewSceneLink;
		TRndSceneLinkManager* pLinker;
		if (addPerFrame)
		{
			pNewSceneLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
			pLinker = &m_renderableList;
		}
		else
		{
			pNewSceneLink = new TRndSceneLink;
			pLinker = &m_persistentRenderableList;
			pRenderable->m_persistentListFlags |= m_listVectorBit;
		}

		pNewSceneLink->m_pData = pRenderable;
		pNewSceneLink->m_type = RND_SCENELINK_RENDERABLE;
		pLinker->AddLink(pNewSceneLink);

		pRenderable->m_renderListFlags |= m_listVectorBit;
		if (m_listVectorBit != 0)
		{
			TRndDynamicRenderable* pTransformParent = const_cast<TRndDynamicRenderable*>(pRenderable->m_pTransformParent);
			if (pTransformParent)
				pTransformParent->m_currentSectors.Clear();
		}

		return true;
	}

	return false;







}



void TRndSceneList::AddConditionalNode(unsigned int nodeID, bool bSurvey, bool bBegin, TRndSceneLink* pOccludedLink) // FUNCTION: SHH 0x110f39e0 // FUNCTION: SHH360 0x8291c0e8
{
	TRndSceneLink* pLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
	if (pLink)
	{
		TRndConditionalNode* pNode = static_cast<TRndConditionalNode*>(TRndStackPool::Alloc(sizeof(TRndConditionalNode), RND_MEM_ALIGN_16));
		if (pNode)
		{
			pNode->m_id = nodeID;
			pNode->m_bSurvey = bSurvey;
			pNode->m_bBegin = bBegin;
			pLink->m_pData = pNode;
			pLink->m_type = RND_SCENELINK_CONDITIONAL_NODE;
			m_renderableList.AddLink(pLink);
		}
	}






}



void TRndSceneList::RemoveRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110f3a80 // FUNCTION: SHH360 0x8291d238
{
	unsigned int persistentRenderList = pRenderable->m_persistentListFlags.Flags();
	unsigned int tempRenderList = pRenderable->m_renderListFlags.Flags() & ~persistentRenderList;

	tempRenderList &= m_listVectorBit;
	persistentRenderList &= m_listVectorBit;

	if (persistentRenderList)
	{
		TRndSceneLink* pLink = m_persistentRenderableList.RemoveLink(pRenderable);
		delete pLink;
	}
	else
	{
		TRndSceneLink* pLink = m_renderableList.BeginIterator();
		while (pLink)
		{
			if (pLink->m_pData == pRenderable)
			{
				m_renderableList.DeleteElement();
			}
			pLink = m_renderableList.NextElement();
		}
		m_renderableList.EndIterator();
	}

	pRenderable->m_renderListFlags &= ~m_listVectorBit;
	pRenderable->m_persistentListFlags &= ~m_listVectorBit;






}



void TRndSceneList::RemoveAllRenderables(TRndRenderableType renderableType) // FUNCTION: SHH 0x110f3c30 // FUNCTION: SHH360 0x8291d390
{
	TRndSceneLink* pRemoved;
	do
	{
		TRndSceneLink* pLink = m_persistentRenderableList.GetHead();
		pRemoved = 0;
		while (pLink)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
			if (pRenderable->GetRenderableType() == renderableType)
			{
				pRemoved = m_persistentRenderableList.RemoveLink(static_cast<void*>(pRenderable));
				delete pRemoved;
				pRenderable->m_renderListFlags &= ~m_listVectorBit;
				pRenderable->m_persistentListFlags &= ~m_listVectorBit;
				break;
			}
			pLink = pLink->m_pNext;
		}
	} while (pRemoved);







}



void TRndSceneLinkManager::CreateAndAddLink(const void* pData, const TRndSceneLinkType type) // FUNCTION: SHH 0x110f3d00 // FUNCTION: SHH360 0x8291c170
{
	TRndSceneLink* pLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
	if (pLink)
	{
		pLink->m_pData = const_cast<void*>(pData);
		pLink->m_pNext = 0;
		pLink->m_type = type;
		AddLink(pLink);
	}


}



void TRndSceneLinkPairManager::CreateAndAddLink(const void* pData1, const void* pData2, const TRndSceneLinkType type) // FUNCTION: SHH 0x110f3d70 // FUNCTION: SHH360 0x8291c1d0
{
	TRndSceneLinkPair* pLink = static_cast<TRndSceneLinkPair*>(TRndStackPool::Alloc(sizeof(TRndSceneLinkPair), RND_MEM_ALIGN_16));
	if (pLink)
	{
		pLink->m_pData1 = const_cast<void*>(pData1);
		pLink->m_pData2 = const_cast<void*>(pData2);
		pLink->m_pNext = 0;
		pLink->m_type = type;
		AddLink(pLink);
	}


}


TRndSceneList& TRndSceneList::operator=(TRndSceneList& other) // FUNCTION: SHH 0x110f3de0 // FUNCTION: SHH360 0x8291c238
{
	m_persistentRenderableList = other.m_persistentRenderableList;
	m_renderableList = other.m_renderableList;
	m_cameraList = other.m_cameraList;
	m_lightList = other.m_lightList;
	m_reflectionPlaneList = other.m_reflectionPlaneList;
	m_persistentLightList = other.m_persistentLightList;
	m_listVectorBit = other.m_listVectorBit;
	return *this;

}


TRndSceneList& TRndSceneList::operator+=(TRndSceneList& other) // FUNCTION: SHH 0x110f3fa0 // FUNCTION: SHH360 0x8291c340
{
	m_persistentRenderableList += other.m_persistentRenderableList;
	m_renderableList += other.m_renderableList;
	m_cameraList += other.m_cameraList;
	m_lightList += other.m_lightList;
	m_reflectionPlaneList += other.m_reflectionPlaneList;
	m_persistentLightList += other.m_persistentLightList;
	m_listVectorBit |= other.m_listVectorBit;
	return *this;

}


TRndSceneLink* TRndSceneLinkManager::RemoveLink(TRndSceneLink* pDeleteLink) // FUNCTION: SHH 0x110f4100 // FUNCTION: SHH360 0x8291c400
{
	TRndSceneLink* pLink = m_pHead;
	TRndSceneLink** ppLink = &m_pHead;
	while (pLink)
	{
		TRndSceneLink* pNext = pLink->m_pNext;
		if (pLink == pDeleteLink)
		{
			if (pLink->m_type == RND_SCENELINK_RENDERABLE)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
				if (pRenderable->m_type == RND_RENDERABLE_SECTOR)
				{
					TRndPortalAgent::InvalidateSectorCache();
				}
			}
			*ppLink = pNext;
			if (!pNext)
			{
				m_ppTail = ppLink;
			}
			break;
		}
		ppLink = &pLink->m_pNext;
		pLink = pNext;
	}
	return pLink;

}


TRndSceneLink* TRndSceneLinkManager::RemoveLink(void* pData) // FUNCTION: SHH 0x110f4190 // FUNCTION: SHH360 0x8291c478
{
	TRndSceneLink* pLink = m_pHead;
	TRndSceneLink** ppLink = &m_pHead;
	while (pLink)
	{
		TRndSceneLink* pNext = pLink->m_pNext;
		if (pLink->m_pData == pData)
		{
			if (pLink->m_type == RND_SCENELINK_RENDERABLE)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pData);
				if (pRenderable->m_type == RND_RENDERABLE_SECTOR)
				{
					TRndPortalAgent::InvalidateSectorCache();
				}
			}
			*ppLink = pNext;
			if (!pNext)
			{
				m_ppTail = ppLink;
			}
			break;
		}
		ppLink = &pLink->m_pNext;
		pLink = pNext;
	}
	return pLink;

}





















void TRndScene::Init() // FUNCTION: SHH 0x110f4220 // FUNCTION: SHH360 0x8291c4f0
{
	m_numActiveLists = 0;
	for (unsigned short i = 0; i < RND_SCENE_MAX_LISTS; ++i)
	{
		m_agentInput[i].m_pAgent = 0;
		for (int j = 0; j < TRndAgentInput::NUM_INPUT_LISTS; ++j)
		{
			m_agentInput[i].m_inputList[j].m_listVectorBit = 1U << i;
			m_agentInput[i].m_bClearZ[j] = false;
			m_agentInput[i].m_bEnabled[j] = true;
		}
	}
}






void TRndScene::OnMapUnload() // FUNCTION: SHH 0x110f42d0 // FUNCTION: SHH360 0x8291c570
{
	for (unsigned short i = 0; i < RND_SCENE_MAX_LISTS; ++i)
	{
		TRndAgentInput& agentInput = m_agentInput[i];
		TRndSceneList* pSceneList = &agentInput.m_inputList[0];

		TRndSceneLink* runner = pSceneList->m_persistentRenderableList.GetHead();
		while (runner)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
			TRndSceneLink* pNext = runner->m_pNext;

			pRenderable->MapUnloadCleanup();
			if (!Mem_DataIsInGlobalHeap(runner) || !Mem_DataIsInGlobalHeap(pRenderable))
			{
				unsigned int listFlag = 1 << i;
				pSceneList->m_persistentRenderableList.RemoveLink(runner);
				pRenderable->m_persistentListFlags &= ~listFlag;
				pRenderable->m_renderListFlags &= ~listFlag;
				delete runner;

				if (!Mem_DataIsInGlobalHeap(pRenderable))
				{
					switch (pRenderable->GetRenderableType())
					{
					case RND_RENDERABLE_SECTOR:
						Warning(WARNING_Programming, TErrorString("SECTOR '%s' still in level heap!", static_cast<TRndSector*>(pRenderable)->m_name.ToCharPtr()));
						break;
					case RND_RENDERABLE_MODEL:
						Warning(WARNING_Programming, TErrorString("MODEL '%s' still in level heap! Deleting.", static_cast<TRndModel*>(pRenderable)->GetNameID().ToCharPtr()));
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_MESH_REF:
						Warning(WARNING_Programming, TErrorString("MESH_REF '%s' still in level heap! Deleting.", static_cast<TRndMeshRef*>(pRenderable)->GetNameID().ToCharPtr()));
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_IMMBATCH:
						Warning(WARNING_Programming, "IMM mesh still in level heap! Deleting.");
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_PARTICLEGROUP:
						Warning(WARNING_Programming, "Particle group still in level heap! Deleting.");
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_WORLD:
						Warning(WARNING_Programming, "World still in level heap! Deleting.");
						break;
					}
				}
			}
			runner = pNext;
		}

		runner = pSceneList->m_persistentLightList.GetHead();
		while (runner)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
			TRndSceneLink* pNext = runner->m_pNext;
			if (!Mem_DataIsInGlobalHeap(runner) || !Mem_DataIsInGlobalHeap(pRenderable))
			{
				pSceneList->m_persistentLightList.RemoveLink(runner);
				delete runner;
			}
			runner = pNext;
		}
	}


















}



void TRndScene::Shutdown() // FUNCTION: SHH 0x110f4790 // FUNCTION: SHH360 0x8291ca60
{
	for (unsigned short i = 0; i < RND_SCENE_MAX_LISTS; ++i)
	{
		if (m_agentInput[i].m_pAgent)
		{
			delete m_agentInput[i].m_pAgent;
			m_agentInput[i].m_pAgent = 0;
		}
	}
}



void TRndScene::CleanAll() // FUNCTION: SHH 0x110f4810 // FUNCTION: SHH360 0x8291d460
{
	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		m_agentInput[i].m_inputList[RndThreadIndex()].Clear();
	}

}



void TRndScene::ExecuteAll() // FUNCTION: SHH 0x110f4850 // FUNCTION: SHH360 0x8291d508
{
	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		Execute(i, true);
	}





}


void TRndScene::Execute(unsigned short idx, bool clearWhenDone) // FUNCTION: SHH 0x110f4890 // FUNCTION: SHH360 0x8291cac0
{
#ifndef _XBOX
	Mem_PushCategory("UNKNOWN", MEMORYGROUP_RENDERER_SYSTEM);
#endif
	ASSERTMSG(TRndDisplayManager::IsRendering() == TRUE, "Cannot execute a list outside of BeginRendering!");

	TRndAgentInput& agentInput = m_agentInput[idx];
	TRndSceneList* pSceneList = &agentInput.m_inputList[RndOutBufferIndex];

	if (agentInput.m_ownerID == TRndDeviceManager::GetOwnerThread() && agentInput.m_bEnabled[RndOutBufferIndex])
	{
#ifndef _XBOX
		*pSceneList->m_renderableList.m_ppTail = pSceneList->m_persistentRenderableList.m_pHead;
		*pSceneList->m_lightList.m_ppTail = pSceneList->m_persistentLightList.m_pHead;
#endif




		ASSERTMSG(agentInput.m_pAgent, TString("No agent assigned for this list"));

		agentInput.m_pAgent->SetClearHint(agentInput.m_bClearZ[RndOutBufferIndex] ? 0x10 : 0);
		agentInput.m_pAgent->SetInputList(0, pSceneList);
		agentInput.m_pAgent->Execute();
	}

#ifndef _XBOX
	if (clearWhenDone)
		pSceneList->Clear();

	Mem_PopCategory("UNKNOWN");
#endif



}


bool TRndScene::AssignAgent(unsigned short listIdx, unsigned int agentId, bool bSetDefaultOwnerThread) // FUNCTION: SHH 0x110f4aa0 // FUNCTION: SHH360 0x8291cbf8
{
	if (listIdx >= RND_SCENE_MAX_LISTS)
		return false;

	TRndAgentInput& renderList = m_agentInput[listIdx];
	ASSERTMSG(renderList.m_pAgent==NULL, TString("Agent already assigned for this list"));

	switch (agentId)
	{
	case 0:
		renderList.m_pAgent = new TRndWorldAgent;
		break;
	case 1:
		renderList.m_pAgent = new TRndSimpleWorldAgent;
		break;
	case 2:
		renderList.m_pAgent = new TRndUIAgent;
		break;
	default:
		ASSERT("Unknown Agent!!!\n");
		break;
	}

	if (bSetDefaultOwnerThread)
		renderList.m_ownerID = Threading_GetCurrentThreadId();

	return true;


}



void TRndScene::SetThreadOwnership(unsigned short group) // FUNCTION: SHH 0x110f4d00 // FUNCTION: SHH360 0x8291cd40
{
	ASSERT(group<RND_SCENE_MAX_LISTS);
	ASSERTMSG(((m_agentInput[group].m_ownerID == RND_INVALID_OWNERID) || (m_agentInput[group].m_ownerID == Threading_GetCurrentThreadId())), "This list is already owned by another thread!");
	m_agentInput[group].m_ownerID = Threading_GetCurrentThreadId();


}


void TRndScene::SetNumActiveLists(unsigned short numActiveLists) // FUNCTION: SHH 0x110f4e00 // FUNCTION: SHH360 0x8291cde0
{
	m_numActiveLists = numActiveLists + 2;
	AssignAgent(numActiveLists, 1, true);
	AssignAgent(numActiveLists + 1, 2, true);
	m_debug3DList = numActiveLists;
	m_debug2DList = numActiveLists + 1;


}

bool TRndRenderable::RemoveFromAllRenderLists() // FUNCTION: SHH 0x110f4e50 // FUNCTION: SHH360 0x8291d570
{
	unsigned int persistentMask = m_persistentListFlags.Flags();
	unsigned int currentListFlags = m_renderListFlags.Flags();
	unsigned int tempListFlags = ~persistentMask & currentListFlags;
	unsigned int group = 0;
	bool bRemovedFromAll = true;

	while (tempListFlags)
	{
		if (tempListFlags & 1)
		{
			if (TRndScene::IsListOwnedByThisThread(group))
				TRndScene::GetSceneList(group)->RemoveRenderable(this);
			else
				bRemovedFromAll = false;
		}
		++group;
		tempListFlags >>= 1;
	}

	group = 0;
	while (persistentMask)
	{
		if (persistentMask & 1)
		{
			if (TRndScene::IsListOwnedByThisThread(group))
				TRndScene::GetSceneList(group)->RemoveRenderable(this);
			else
				bRemovedFromAll = false;
		}
		++group;
		persistentMask >>= 1;
	}

	return bRemovedFromAll;
}

#ifdef _XBOX
enum { RND_MAX_SYNCHRONIZE_ELEMENT = 2048 };
static unsigned int s_numSynchronizeElements = 0;
static TRndStaticRenderable* s_synchronizeList[RND_MAX_SYNCHRONIZE_ELEMENT];
#endif

void TRndSceneList::SyncFromRenderer() // FUNCTION: SHH 0x110f4f40 // FUNCTION: SHH360 0x8291cf68
{
#ifdef _XBOX
	TRndSceneLink* pLink = m_cameraList.GetHead();
	while (pLink)
	{
		TRndCamera* pCamera = static_cast<TRndCamera*>(pLink->m_pData);
		TRndCamera* pOriginal = static_cast<TRndCamera*>(pCamera->GetCloneRef());


		if (pOriginal->GetCloneRef())
		{
			pCamera->SyncFromRenderer();
		}

		pLink = pLink->m_pNext;
	}

	pLink = m_lightList.GetHead();

	while (pLink)
	{
		TRndLight* pLight = static_cast<TRndLight*>(pLink->m_pData);

		if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PERPIXEL)
		{
			TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(pLight);
			TRndCameraBase* pOriginal = pPixelLight->GetCloneRef();


			if (static_cast<TRndPixelLight*>(pOriginal->GetCloneRef()))
			{

				pPixelLight->SyncFromRenderer();
			}
		}

		else if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
		{

			TRndProjectorLight* pProjector = static_cast<TRndProjectorLight*>(pLight);

			TRndCameraBase* pOriginal = pProjector->GetCloneRef();


			if (static_cast<TRndProjectorLight*>(pOriginal->GetCloneRef()))
			{

				pProjector->SyncFromRenderer();
			}
		}


		pLink = pLink->m_pNext;
	}
#endif
}


void TRndSceneList::SyncToRenderer(TRndSceneList& inputList) // FUNCTION: SHH 0x110f4f50 // FUNCTION: SHH360 0x8291d848
{
#ifdef _XBOX
	m_renderableList = inputList.m_renderableList;
	m_cameraList.Clear();
	m_lightList.Clear();
	m_reflectionPlaneList.Clear();
	m_persistentLightList.Clear();

	*m_renderableList.GetTailRef() = inputList.m_persistentRenderableList.GetHead();

	TRndSceneLink* pLink = inputList.m_cameraList.GetHead();

	while (pLink)
	{
		TRndCamera* pCamera = static_cast<TRndCamera*>(pLink->m_pData);

		AddCamera(pCamera->CloneAndSynchronize());

		pLink = pLink->m_pNext;
	}



	pLink = inputList.m_lightList.GetHead();

	while (pLink)
	{
		TRndLight* pLight = static_cast<TRndLight*>(pLink->m_pData);


		AddLight(pLight->CloneAndSynchronize(), RND_SCENELINK_LIGHT);

		pLink = pLink->m_pNext;
	}

	pLink = inputList.m_persistentLightList.GetHead();

	while (pLink)
	{
		TRndLight* pLight = static_cast<TRndLight*>(pLink->m_pData);


		AddLight(pLight->CloneAndSynchronize(), RND_SCENELINK_LIGHT);

		pLink = pLink->m_pNext;
	}





	pLink = m_renderableList.GetHead();

	while (pLink)
	{
		TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(pLink->m_pData);

		if (!pRenderable->m_synchronizeListState)
		{
			pRenderable->m_synchronizeListState = 1;
			pRenderable->m_renderListFlags &= pRenderable->m_persistentListFlags;







			ASSERTMSG(s_numSynchronizeElements < RND_MAX_SYNCHRONIZE_ELEMENT, "Out of synchronize elements! Please increase");

			s_synchronizeList[s_numSynchronizeElements++] = pRenderable;


			if (pRenderable->GetRenderableType() == RND_RENDERABLE_INSTANCEDIMMBATCH)
			{

				TRndImmGeometry* pTemplate = static_cast<TRndInstancedImmGeometry*>(pRenderable)->m_pTemplateGeometry;


				if (!pTemplate->m_synchronizeListState)
				{
					pTemplate->m_synchronizeListState = 1;
					pTemplate->m_renderListFlags &= pTemplate->m_persistentListFlags;




					ASSERTMSG(s_numSynchronizeElements < RND_MAX_SYNCHRONIZE_ELEMENT, "Out of synchronize elements! Please increase");

					s_synchronizeList[s_numSynchronizeElements++] = pTemplate;
				}
			}
		}

		pLink = pLink->m_pNext;
	}
#endif


}


void TRndScene::PreProcessRenderListsForMultiThreading() // FUNCTION: SHH 0x110f4f60 // FUNCTION: SHH360 0x8291db68
{
#ifdef _XBOX
	s_numSynchronizeElements = 0;

	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		TRndAgentInput& renderList = m_agentInput[i];


		if (renderList.m_ownerID == Threading_GetCurrentThreadId())
		{
			renderList.m_bClearZ[RndOutBufferIndex] = renderList.m_bClearZ[0];
			renderList.m_bEnabled[RndOutBufferIndex] = renderList.m_bEnabled[0];


			renderList.m_inputList[RndOutBufferIndex].SyncToRenderer(renderList.m_inputList[0]);


			renderList.m_inputList[0].Clear();
		}
	}


	for (unsigned int j = 0; j < s_numSynchronizeElements; ++j)
	{
		s_synchronizeList[j]->SynchronizeForMultiThreading();
	}
#endif

}

void TRndScene::PatchReflectionPlanePointers() // FUNCTION: SHH 0x110f4f70 // FUNCTION: SHH360 0x8291d038
{
	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		TRndAgentInput& renderList = m_agentInput[i];
		TRndSceneLink* pLink = renderList.m_inputList[RndOutBufferIndex].m_renderableList.GetHead();
		if (pLink)
		{
			while (pLink)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
				pRenderable->PatchReflectionPlanePointer();
				pLink = pLink->m_pNext;
			}
		}
		pLink = renderList.m_inputList[RndOutBufferIndex].m_persistentRenderableList.GetHead();
		if (pLink)
		{
			while (pLink)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
				pRenderable->PatchReflectionPlanePointer();
				pLink = pLink->m_pNext;
			}
		}
	}


}


void TRndScene::PostProcessRenderListsForMultiThreading(unsigned int optionalThreadID) // FUNCTION: SHH 0x110f5020 // FUNCTION: SHH360 0x8291dc60
{
#ifdef _XBOX
	unsigned int threadID = optionalThreadID ? optionalThreadID : Threading_GetCurrentThreadId();


	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		TRndAgentInput& renderList = m_agentInput[i];

		if (renderList.m_ownerID == threadID && renderList.m_bEnabled[RndOutBufferIndex])
		{
			renderList.m_inputList[RndOutBufferIndex].SyncFromRenderer();
		}

		renderList.m_inputList[RndOutBufferIndex].Clear();
	}
#endif




}


// Compiler-generated in this object:
// FUNCTION: SHH 0x110f57f0 ??_GTRndSceneList@@UAEPAXI@Z // FUNCTION: SHH360 0x8291d1b8

// Additional functions owned by this object.

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8291bb50 ??0TRndSceneLink@@QAA@XZ
// FUNCTION: SHH360 0x8291bb60 ??0TRndSceneLinkManager@@QAA@XZ
// FUNCTION: SHH360 0x8291bc60 ??4TRndSceneLinkManager@@QAAAAU0@AAU0@@Z
// FUNCTION: SHH360 0x8291bc90 ??YTRndSceneLinkManager@@QAAAAU0@AAU0@@Z

// FUNCTION: SHH360 0x83194ee0 static ??__E?m_agentInput@TRndScene@@0PAUTRndAgentInput@1@A@@YAXXZ
// FUNCTION: SHH360 0x832dfce8 static ??__F?m_agentInput@TRndScene@@0PAUTRndAgentInput@1@A@@YAXXZ
// FUNCTION: SHH360 0x8291bae8 ??_4TRndThreadSafeFlags32@@QAAAAU0@ABU0@@Z
