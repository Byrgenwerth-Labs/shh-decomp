#include "RndProcGeometryAgent.h"
#include "../Geometry/RndGeometry.h"
#include "../Geometry/RndMesh.h"
#include "StdHashMulti.h"
#include "../system/RndResourceManager.h"
// include: c:\slayer\PC\Slayer\Standard
// GLOBAL: SHH 0x11e55de8
TRndProcGeometryVtxBank TRndProcGeometryAgent::s_pBanks[MAX_NUM_PROC_GEOMETRY_VTX_BANKS];
// GLOBAL: SHH 0x11e55ee8
unsigned int TRndProcGeometryAgent::s_numInstances;
// GLOBAL: SHH 0x11e55eec
unsigned int TRndProcGeometryAgent::s_currentFrameID;
// GLOBAL: SHH 0x11e55ef0
THashMulti<TRndRenderable*>* TRndProcGeometryAgent::s_pRenderablesProcessed;
// GLOBAL: SHH 0x11e55ef4
unsigned int TRndProcGeometryAgent::s_numBuffers;
// GLOBAL: SHH 0x11e55ef8
unsigned int TRndProcGeometryAgent::s_bufferSize;
// GLOBAL: SHH 0x11e55efc
unsigned int TRndProcGeometryAgent::s_currentBufferID;
unsigned int TRndProcGeometryAgent::s_numBanks; // GLOBAL: SHH 0x11e55f00
#include "../Geometry/RndModel.h"
// path: Slayer\Engine\eGraphics\scene\RndProcGeometryAgent.cpp
static THashMulti<TRndModel*>* s_pCapsulesProcessed = NULL; // GLOBAL: SHH 0x11e55f04

static const unsigned int RND_GEOMETRY_BLEND_SHAPES = 0x400;
#include <d3d9.h>
#include "../system/RndMemory.h"
static const unsigned int RND_GEOMETRY_CLOTH = 0x800;
#include "../Geometry/RndClothMesh.h"
#include "../system/RndDisplayManager.h"

#ifdef _XBOX
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#endif
#ifdef _XBOX
THashMulti<TProcessedSkinnedRenderable>* TRndProcGeometryAgent::s_pSkinnedRenderablesProcessed;
static const unsigned int RND_GEOMETRY_SKINNED = 0x1000;
#endif









static TRndCapsuleContainer* s_pCapsules = NULL;
static TRndCapsuleContainer** s_ppCapsules = NULL;
static TRndClothDeferredJob* s_pClothJobs = NULL;
static TRndClothDeferredJob** s_ppClothJobs = &s_pClothJobs;
#include "../RndTimers.h"
#include "../platform_specific/dx9/RndResource_DX9.h"



















static void* AllocHashNode(int nSize) // static: not in the PC map
{
	return TRndStackPool::Alloc(nSize, RND_MEM_ALIGN_4);
}



static void DeleteHashNode(void* pDeallocate, int nSize) // static: not in the PC map
{

}



TRndProcGeometryAgent::TRndProcGeometryAgent() // FUNCTION: SHH 0x11120790 // FUNCTION: SHH360 0x82941508
{
	if (s_numInstances == 0)
	{
		s_currentFrameID = 0;
		s_pRenderablesProcessed = new THashMulti<TRndRenderable*>(AllocHashNode, DeleteHashNode, true);
		s_pRenderablesProcessed->SetDivisor(1024);

		s_pCapsulesProcessed = new THashMulti<TRndModel*>(AllocHashNode, DeleteHashNode, true);
		s_pCapsulesProcessed->SetDivisor(1024);
#ifdef _XBOX
		s_pSkinnedRenderablesProcessed = new THashMulti<TProcessedSkinnedRenderable>(AllocHashNode, DeleteHashNode, true);
		s_pSkinnedRenderablesProcessed->SetDivisor(1024);
#endif

		s_numBuffers = 2;
		s_bufferSize = 0x12a800;

		for (unsigned int i = 0; i < MAX_NUM_PROC_GEOMETRY_VTX_BANKS; ++i)
		{
			s_pBanks[i].m_bufferUsage = 0;
			s_pBanks[i].m_pScratchBuffer = 0;
		}
		AddBank();

		s_pClothJobs = 0;
		s_ppClothJobs = &s_pClothJobs;
	}

	++s_numInstances;

	InitLists(48, 0, 1);

	m_currentIndex = 0;
	m_maxIndex = 1;
	m_copiedInputLists = new TRndSceneList[16];











}



TRndProcGeometryAgent::~TRndProcGeometryAgent() // FUNCTION: SHH 0x111209f0 // FUNCTION: SHH360 0x82942948
{
	if (--s_numInstances == 0)
	{
		s_pRenderablesProcessed->Purge();
		delete s_pRenderablesProcessed;
		s_pRenderablesProcessed = 0;

		s_pCapsulesProcessed->Purge();
		delete s_pCapsulesProcessed;
		s_pCapsulesProcessed = 0;
#ifdef _XBOX
		s_pSkinnedRenderablesProcessed->Purge();
		delete s_pSkinnedRenderablesProcessed;
		s_pSkinnedRenderablesProcessed = 0;
#endif

		for (unsigned int i = 0; i < s_numBanks; ++i)
		{
			delete[] s_pBanks[i].m_pScratchBuffer;
		}
	}

	delete[] m_copiedInputLists;











}



void TRndProcGeometryAgent::BeginFrame() // FUNCTION: SHH 0x11120c00 // FUNCTION: SHH360 0x829425d8
{
	for (unsigned int i = 0; i < s_numBanks; ++i)
	{
		s_pBanks[i].m_bufferUsage = 0;
	}
	++s_currentFrameID;
	s_currentBufferID = s_currentFrameID % s_numBuffers;
	s_pRenderablesProcessed->Clear();
	s_pCapsulesProcessed->Clear();
#ifdef _XBOX
	s_pSkinnedRenderablesProcessed->Clear();
#endif








}






























void TRndProcGeometryAgent::EndFrame() // FUNCTION: SHH 0x11120c70 // FUNCTION: SHH360 0x8293ff90
{
#ifdef _XBOX
	unsigned int syncFence = TRndDriver::InsertFence();
#else
	unsigned int syncFence = 0;
#endif
	for (unsigned int i = 0; i < s_numBanks; ++i)
	{
		if (s_pBanks[i].m_bufferUsage)
		{
			s_pBanks[i].m_pScratchBuffer[s_currentBufferID].m_syncFence = syncFence;
		}
	}
}


TRndProcGeometryVtxBank::TProcVtxBuffer::~TProcVtxBuffer() // FUNCTION: SHH 0x11120cd0 // FUNCTION: SHH360 0x82940028
{
	if (m_pBuffer)
	{
		TRndResourceManager::Destroy(m_pBuffer);
	}
}
void TRndProcGeometryAgent::OnMapUnload() // FUNCTION: SHH 0x11120d00 // FUNCTION: SHH360 0x82942680
{
	for (int i = s_numBanks - 1; i >= 0; --i)
	{
		if (!Mem_DataIsInGlobalHeap(s_pBanks[i].m_pScratchBuffer))
		{
			delete[] s_pBanks[i].m_pScratchBuffer;
			s_pBanks[i].m_pScratchBuffer = 0;
			--s_numBanks;
		}
	}
	s_pRenderablesProcessed->Clear();
	s_pCapsulesProcessed->Clear();
#ifdef _XBOX
	s_pSkinnedRenderablesProcessed->Clear();
#endif



}


bool TRndProcGeometryAgent::AddBank() // FUNCTION: SHH 0x11120db0 // FUNCTION: SHH360 0x82940ba0
{
	ASSERTMSG(s_numBanks < MAX_NUM_PROC_GEOMETRY_VTX_BANKS, TString("Run out of proc geometry vtx banks"));
	if (s_numBanks >= MAX_NUM_PROC_GEOMETRY_VTX_BANKS)
	{
		return false;
	}
	s_pBanks[s_numBanks].m_pScratchBuffer = new TRndProcGeometryVtxBank::TProcVtxBuffer[s_numBuffers];
	for (unsigned int i = 0; i < s_numBuffers; ++i)
	{
		TRndHeap::PushCategory("Proc Geometry Bank");
#ifdef _XBOX
		s_pBanks[s_numBanks].m_pScratchBuffer[i].m_pBuffer = TRndResourceManager::CreateVertexBuffer(
			s_bufferSize, D3DUSAGE_CPU_CACHED_MEMORY, D3DPOOL_DEFAULT);
#else
		s_pBanks[s_numBanks].m_pScratchBuffer[i].m_pBuffer = TRndResourceManager::CreateVertexBuffer(
			s_bufferSize, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT, true);
#endif
		TRndHeap::PopCategory();
		if (!s_pBanks[s_numBanks].m_pScratchBuffer[i].m_pBuffer)
		{
			delete[] s_pBanks[s_numBanks].m_pScratchBuffer;
			s_pBanks[s_numBanks].m_pScratchBuffer = 0;
			return false;
		}
	}
	++s_numBanks;
	return true;

}
bool TRndProcGeometryAgent::AllocateScratchSpace(unsigned int sizeToAllocate, TRndVertexBufferResource** resultHandle, unsigned int& resultOffset) // FUNCTION: SHH 0x11121000 // FUNCTION: SHH360 0x82940dd0
{
	for (unsigned int bankIdx = 0; bankIdx < s_numBanks; ++bankIdx)
	{
		if (s_pBanks[bankIdx].m_bufferUsage + sizeToAllocate < s_bufferSize)
		{
			unsigned int fence = s_pBanks[bankIdx].m_pScratchBuffer[s_currentBufferID].m_syncFence;
			if (fence != 0)
			{
#ifdef _XBOX
				TRndDriver::BlockOnFence(fence);
#endif
				for (unsigned int i = 0; i < s_numBanks; ++i)
				{
					if (s_pBanks[i].m_pScratchBuffer[s_currentBufferID].m_syncFence == fence)
					{
						s_pBanks[i].m_pScratchBuffer[s_currentBufferID].m_syncFence = 0;
					}
				}
			}

			*resultHandle = s_pBanks[bankIdx].m_pScratchBuffer[s_currentBufferID].m_pBuffer;
			resultOffset = s_pBanks[bankIdx].m_bufferUsage;
			s_pBanks[bankIdx].m_bufferUsage += (sizeToAllocate + 3) & ~3;
			return true;
		}
	}








	bool added = AddBank();
	ASSERTMSG(added, TString("Couldn't add another proc geometry vtx bank!"));
	if (!added)
	{
		return false;
	}

	if (s_pBanks[s_numBanks - 1].m_bufferUsage + sizeToAllocate < s_bufferSize)
	{
		*resultHandle = s_pBanks[s_numBanks - 1].m_pScratchBuffer[s_currentBufferID].m_pBuffer;
		resultOffset = s_pBanks[s_numBanks - 1].m_bufferUsage;
		s_pBanks[s_numBanks - 1].m_bufferUsage += (sizeToAllocate + 3) & ~3;
		return true;
	}




	ASSERTMSG(FALSE, TString("Added a new bank, but that one couldn't hold the data. Try increasing the per-bank size"));
	return false;
}



bool TRndProcGeometryAgent::PrepareGeometryBuffers(TRndGeometry* pGeometry) // FUNCTION: SHH 0x111212f0 // FUNCTION: SHH360 0x82941060
{
	unsigned int sizeToAllocate = pGeometry->m_pVtxStreams[0].m_vtxSize * pGeometry->m_numVtx;
	bool bSuccess = AllocateScratchSpace(sizeToAllocate, &pGeometry->m_pVtxStreams[0].m_pVertexBuffer, pGeometry->m_pVtxStreams[0].m_vertexBufferOffset);
	return bSuccess;
}



bool TRndProcGeometryAgent::ProcessMeshBlendShapes(TRndMesh* pMesh) // FUNCTION: SHH 0x11121340 // FUNCTION: SHH360 0x82941730
{
	bool applied = false;
	for (unsigned int i = 0; i < pMesh->m_numGeometries; ++i)
	{
		TRndGeometry* pGeometry = &pMesh->m_pGeometries[i];
		if ((pGeometry->m_stateFlags & RND_GEOMETRY_BLEND_SHAPES) && pGeometry->BlendShapesActive())
		{
			if (PrepareGeometryBuffers(pGeometry))
			{
				pGeometry->ApplyBlendShapes();
				applied = true;
			}
		}
	}
	return applied;






















}



void TRndProcGeometryAgent::ResetMeshVertexBuffers(TRndMesh* pMesh) // FUNCTION: SHH 0x111213d0 // FUNCTION: SHH360 0x82941800
{
	for (unsigned int i = 0; i < pMesh->m_numGeometries; ++i)
	{
		TRndGeometry* pGeometry = &pMesh->m_pGeometries[i];
		if (pGeometry->m_stateFlags & (RND_GEOMETRY_BLEND_SHAPES | RND_GEOMETRY_CLOTH))
		{
			pGeometry->m_pVtxStreams[0].m_pVertexBuffer = pGeometry->m_pVtxStreams[0].m_pOriginalVertexBuffer;
			pGeometry->m_pVtxStreams[0].m_vertexBufferOffset = pGeometry->m_pVtxStreams[0].m_originalVertexBufferOffset;
		}
	}








}



void TRndProcGeometryAgent::ProcessClothMesh(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11121450 // FUNCTION: SHH360 0x82941898
{
	TRndGeometry* pGeometry = pMesh->m_pGeometries;
#ifdef _XBOX
	if (pGeometry->m_stateFlags.Flags() & RND_GEOMETRY_CLOTH)
#else
	if (pGeometry->m_stateFlags.m_flags[0].m_sumFlags & RND_GEOMETRY_CLOTH)
#endif
	{
		const TRndDynamicRenderable* pParentRenderable = pMesh->m_pTransformParent;
		TRndClothMesh* pClothMesh = pMesh->m_pClothMesh;
		bool bTeleported = false;
		if (pParentRenderable)
		{
#ifdef _XBOX
			const TMatrix4& parentTransform = pParentRenderable->m_worldTransform[RndThreadIndex()];
#else
			const TMatrix4& parentTransform = pParentRenderable->m_worldTransform[0];
#endif
			const TMatrix4& clothTransform = pClothMesh->m_previousWorldTransform;
			const float threshold = 8.0f;
			bool hasTranslatedSuddenly = false;
#ifdef _XBOX
			if ((parentTransform.rl.x + threshold < clothTransform.rl.x) ||
				(parentTransform.rl.x - threshold > clothTransform.rl.x) ||
				(parentTransform.rl.y + threshold < clothTransform.rl.y) ||
				(parentTransform.rl.y - threshold > clothTransform.rl.y) ||
				(parentTransform.rl.z + threshold < clothTransform.rl.z) ||
				(parentTransform.rl.z - threshold > clothTransform.rl.z))
#else
			if ((clothTransform.rl.x > parentTransform.rl.x + threshold) ||
				(clothTransform.rl.x < parentTransform.rl.x - threshold) ||
				(clothTransform.rl.y > parentTransform.rl.y + threshold) ||
				(clothTransform.rl.y < parentTransform.rl.y - threshold) ||
				(clothTransform.rl.z > parentTransform.rl.z + threshold) ||
				(clothTransform.rl.z < parentTransform.rl.z - threshold))
#endif
			{
				hasTranslatedSuddenly = true;
			}
			if (hasTranslatedSuddenly)
			{
				pClothMesh->ResetClothMesh();
				pClothMesh->TeleportClothMesh(parentTransform);
				pClothMesh->UpdateAttachmentPoints(pParentRenderable, pGeometry->GetBoneGroupID());
				pClothMesh->UpdateRenderData(true);
				pClothMesh->UpdateMinMaxPositions();
				bTeleported = true;
			}
			pClothMesh->m_previousWorldTransform = parentTransform;
			if (pClothMesh->GetEnabled())
			{
				pClothMesh->UpdateAttachmentPoints(pParentRenderable, pGeometry->GetBoneGroupID());
				pClothMesh->UpdateInternalCollisionPrimitives(pParentRenderable);
			}
		}
		TRndClothDeferredJob* pBatch = static_cast<TRndClothDeferredJob*>(TRndStackPool::Alloc(sizeof(TRndClothDeferredJob), RND_MEM_ALIGN_16));
		pBatch->m_pMesh = pClothMesh;
		pBatch->m_pParentRenderable = pParentRenderable;
		pBatch->m_pGeometry = pGeometry;
		pBatch->m_bTeleported = bTeleported;
		pBatch->m_pNext = 0;
		*s_ppClothJobs = pBatch;
		s_ppClothJobs = &pBatch->m_pNext;
	}
	else
	{















		ASSERTMSG(FALSE, "A cloth model has been flagged as a cloth, but the geometries are not flagged as cloth!");
	}
}
































void TRndProcGeometryAgent::ProcessDeferredSkinning() // FUNCTION: SHH 0x11121700 // FUNCTION: SHH360 0x82940040
{




















































}



void TRndProcGeometryAgent::ProcessSkinning(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11121710 // STUB: SHH360 0x82941dd0 // The mesh, geometry offset and zero use different registers.
{
	const TRndDynamicRenderable* pTransformParent = pMesh->m_pTransformParent; // NOTE: The PC build reads the parent even though the skinning code is compiled out.

















































#ifdef _XBOX
	const TRndBoneData* pBoneData = pTransformParent->GetBoneData();
	const TMatrix4* matrices = pTransformParent->GetBoneMatrices();



	for (unsigned int i = 0; i < pMesh->m_numGeometries; ++i)
	{



		TRndGeometry* pGeometry = &pMesh->m_pGeometries[i];
		if (pGeometry->m_stateFlags.Flags() & RND_GEOMETRY_SKINNED)
		{
			TProcessedSkinnedRenderable buffer;
			buffer.renderable = pGeometry;

			unsigned int groupID = pGeometry->GetBoneGroupID();
			const unsigned int* indices = pBoneData->m_pBoneGroupIndices[groupID];
			int numBones = pBoneData->m_pBoneGroupIndexCounts[groupID];



			bool success = MakeTemporarySkinningMatrixVertexBuffer(buffer, matrices, indices, numBones, -1);

			ASSERTMSG(success, "Chris, we've run out of memory for the bone buffer, please handle gracefully!");


			if (success)
				s_pSkinnedRenderablesProcessed->Insert(reinterpret_cast<unsigned int>(buffer.renderable) >> 4, buffer);
		}
	}
#endif
}



void TRndProcGeometryAgent::ProcessCapsules(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11121730 // FUNCTION: SHH360 0x82941f98
{
	const TRndDynamicRenderable* pParent = pRenderable->m_pTransformParent;
	if (pParent && pParent->GetRenderableType() == RND_RENDERABLE_MODEL)
	{
		TRndModel* pModel = const_cast<TRndModel*>(static_cast<const TRndModel*>(pParent));
		if (pModel->HasCapsules())
		{
			TRndCapsuleContainer* pEntry;
			unsigned int hash = reinterpret_cast<unsigned int>(pModel) >> 4;
			if (s_pCapsulesProcessed->Contains(hash, pModel))
			{
				return;
			}
			pEntry = static_cast<TRndCapsuleContainer*>(TRndStackPool::Alloc(sizeof(TRndCapsuleContainer), RND_MEM_ALIGN_4));
			if (pEntry)
			{
				pEntry->m_pModel = pModel;
				pEntry->m_pNext = 0;
				*s_ppCapsules = pEntry;
				s_ppCapsules = &pEntry->m_pNext;
				s_pCapsulesProcessed->Insert(hash, pModel);
			}
		}
	}




}


void TRndProcGeometryAgent::UpdateClothRenderableData() // FUNCTION: SHH 0x11121810 // FUNCTION: SHH360 0x82941080
{
	TRndClothDeferredJob* pJob = s_pClothJobs;
	while (pJob)
	{
		TRndGeometry* pGeometry = pJob->m_pGeometry;
		unsigned short streamIndex = 0;
		if (PrepareGeometryBuffers(pGeometry))
		{




			RND_PUSH_TIMER("ClothMeshLockVBuffer");
			void* pVtxData = 0;
#ifndef _XBOX
			HRESULT result = pGeometry->m_pVtxStreams[streamIndex].m_pVertexBuffer->Lock(pGeometry->m_pVtxStreams[streamIndex].m_vertexBufferOffset,
				pGeometry->m_pVtxStreams[streamIndex].m_vtxSize * pGeometry->m_numVtx, &pVtxData, D3DLOCK_NOOVERWRITE);
			ASSERT(result == D3D_OK);
#else
			pGeometry->m_pVtxStreams[streamIndex].m_pVertexBuffer->Lock(0, 0, &pVtxData, 0);
			pVtxData = static_cast<char*>(pVtxData) + pGeometry->m_pVtxStreams[streamIndex].m_vertexBufferOffset;
#endif







			RND_POP_TIMER();


			RND_PUSH_TIMER("ClothMeshSplatOrigVBuffer");
#ifdef _XBOX
			XMemCpy(pVtxData, pGeometry->m_pVtxStreams[0].m_pOriginalVtxData, pGeometry->m_pVtxStreams[0].m_originalVtxDataLength);
#else
			MemCpy(pVtxData, pGeometry->m_pVtxStreams[0].m_pOriginalVtxData, pGeometry->m_pVtxStreams[0].m_originalVtxDataLength);
#endif



			RND_POP_TIMER();


			RND_PUSH_TIMER("ClothMeshUpdateVBuffer");
			TRndClothMesh* pClothMesh = pJob->m_pMesh;
			pClothMesh->RenderToVertexBuffer(streamIndex, pGeometry->GetVtxFormat(), pVtxData);

			RND_POP_TIMER();


			RND_PUSH_TIMER("ClothMeshUnlockVBuffer");
			pGeometry->m_pVtxStreams[streamIndex].m_pVertexBuffer->Unlock();





			RND_POP_TIMER();
		}
		pJob = pJob->m_pNext;
	}
}




#ifdef _XBOX
TProcessedSkinnedRenderable TRndProcGeometryAgent::GetSkinningMatrixVertexBuffer(TRndRenderable* renderable) // FUNCTION: SHH360 0x829411d0
{
	TProcessedSkinnedRenderable buffer;
	buffer.renderable = renderable;

	unsigned int key = reinterpret_cast<unsigned int>(renderable) >> 4;
	THashNodeMulti<TProcessedSkinnedRenderable>* pNode = s_pSkinnedRenderablesProcessed->Find(key, buffer);
	if (pNode)
		return pNode->Get();

	return buffer;
}



bool TRndProcGeometryAgent::MakeTemporarySkinningMatrixVertexBuffer(TProcessedSkinnedRenderable& resultBuffer, const TMatrix4* matrices, const unsigned int* indices, int size, int copyCount) // FUNCTION: SHH360 0x82941258
{
	if (!AllocateScratchSpace(size * 12 * sizeof(float), &resultBuffer.vbHandle, resultBuffer.vbOffset))
		return false;

	resultBuffer.numberOfMatrices = size;

	WriteMatricesIntoSkinningMatrixVertexBuffer(resultBuffer, matrices, indices,
		copyCount == -1 ? size : copyCount, 0);


	return true;

}



void TRndProcGeometryAgent::WriteMatricesIntoSkinningMatrixVertexBuffer(TProcessedSkinnedRenderable& buffer, const TMatrix4* matrices, const unsigned int* indices, int count, int offset) // FUNCTION: SHH360 0x82940048
{
	ASSERT(buffer.numberOfMatrices >= count + offset);

	void* pData;
	buffer.vbHandle->Lock(0, 0, &pData, D3DLOCK_NOOVERWRITE);

	float* pDst = reinterpret_cast<float*>(static_cast<char*>(pData) + buffer.vbOffset);
	pDst += offset * 12;


	for (unsigned int i = 0; i < count; ++i)
	{
		unsigned int index = i;
		if (indices)
			index = *indices++;
		const TMatrix4& matrix = matrices[index];

		*pDst++ = matrix.rx.x;
		*pDst++ = matrix.ry.x;
		*pDst++ = matrix.rz.x;
		*pDst++ = matrix.rl.x;

		*pDst++ = matrix.rx.y;
		*pDst++ = matrix.ry.y;
		*pDst++ = matrix.rz.y;
		*pDst++ = matrix.rl.y;

		*pDst++ = matrix.rx.z;
		*pDst++ = matrix.ry.z;
		*pDst++ = matrix.rz.z;
		*pDst++ = matrix.rl.z;
	}

	buffer.vbHandle->Unlock();
}
#endif



bool TRndProcGeometryAgent::CheckProcessed(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11121a00 // FUNCTION: SHH360 0x82941aa8
{
	return s_pRenderablesProcessed->Contains(reinterpret_cast<unsigned int>(pRenderable) >> 4, pRenderable);
}



void TRndProcGeometryAgent::Execute() // FUNCTION: SHH 0x11121a40 // FUNCTION: SHH360 0x82942048
{
	TRndSceneList* pFirstList = m_pInputLists[0];
	bool bBlendShapesEnabled = !TRndDisplayManager::DebugRenderModeEnabled(static_cast<TRndDebugMode>(0x8000));

	s_pClothJobs = 0;
	s_ppClothJobs = &s_pClothJobs;
	s_pCapsules = 0;
	s_ppCapsules = &s_pCapsules;

	if (pFirstList && pFirstList->m_renderableList.GetHead())
	{
		for (unsigned int i = 0; i < m_maxIndex; ++i)
		{
			TRndSceneLink* pLink = m_pInputLists[i]->m_renderableList.GetHead();
			while (pLink)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
#ifdef _XBOX
				unsigned int flags = pRenderable->m_stateFlags.Flags();
#else
				unsigned int flags = pRenderable->m_stateFlags.m_flags[0].m_sumFlags;
#endif
				if (!(flags & 0x200))
				{
					pLink = pLink->m_pNext;
					continue;
				}
				unsigned int key = reinterpret_cast<unsigned int>(pRenderable) >> 4;
				if (!s_pRenderablesProcessed->Contains(key, pRenderable))
				{
					bool bDoBlendShapes = bBlendShapesEnabled && (flags & RND_GEOMETRY_BLEND_SHAPES);



















					ASSERTMSG(pRenderable->m_type == RND_RENDERABLE_MESH, "Renderable must be a mesh at this point!");

					TRndMeshStatic* pMesh = static_cast<TRndMeshStatic*>(pRenderable);
					ResetMeshVertexBuffers(pMesh);

					if (bDoBlendShapes || (flags & 0x1800))
					{
						if (bDoBlendShapes)
						{
							ProcessMeshBlendShapes(pMesh);
						}
						if (flags & RND_GEOMETRY_CLOTH)
						{
							ProcessClothMesh(pMesh);
						}
#ifdef _XBOX
						if (flags & RND_GEOMETRY_SKINNED)
							ProcessSkinning(pMesh);
#endif
						if (flags & 0x8000000)
						{
							ProcessCapsules(pMesh);
						}
						s_pRenderablesProcessed->Insert(key, pRenderable);
					}
				}
				pLink = pLink->m_pNext;
			}
		}

		TRndClothMesh::UpdateExternalCollisionLists(s_pClothJobs, s_pCapsules);
		TRndClothMesh::UpdateAllSimulations(s_pClothJobs);
		UpdateClothRenderableData();
		TRndClothMesh::UpdateParentGeometryBoundingBoxes(s_pClothJobs);
	}

	m_currentIndex = 0;
	m_maxIndex = 1;
	ClearInputLists();















































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11122280 ??_GTRndProcGeometryAgent@@UAEPAXI@Z // FUNCTION: SHH360 0x82942b38
// FUNCTION: SHH 0x111222c0 ??_ETRndSceneList@@UAEPAXI@Z // FUNCTION: SHH360 0x8293fef0
// FUNCTION: SHH 0x11122350 ??_ETProcVtxBuffer@TRndProcGeometryVtxBank@@QAEPAXI@Z // FUNCTION: SHH360 0x82940af0

// Additional functions owned by this object.
// FUNCTION: SHH 0x11122410 ??0?$THashMulti@PAUTRndRenderable@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z // FUNCTION: SHH360 0x829404f0
// FUNCTION: SHH 0x11122530 ??1?$THashMulti@PAUTRndRenderable@@@@QAE@XZ // FUNCTION: SHH360 0x82942768
// FUNCTION: SHH 0x11122580 ?SetDivisor@?$THashMulti@PAUTRndRenderable@@@@QAEXI@Z // FUNCTION: SHH360 0x82940590
// FUNCTION: SHH 0x111226c0 ?Insert@?$THashMulti@PAUTRndRenderable@@@@QAEXIPAUTRndRenderable@@@Z // FUNCTION: SHH360 0x82941ae8
// FUNCTION: SHH 0x11122780 ?Clear@?$THashMulti@PAUTRndRenderable@@@@QAEXXZ // FUNCTION: SHH360 0x829422f0
// FUNCTION: SHH 0x11122830 ??0?$THashMulti@PAUTRndModel@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z // FUNCTION: SHH360 0x82940648
// FUNCTION: SHH 0x11122950 ??1?$THashMulti@PAUTRndModel@@@@QAE@XZ // FUNCTION: SHH360 0x829427a8
// FUNCTION: SHH 0x111229a0 ?SetDivisor@?$THashMulti@PAUTRndModel@@@@QAEXI@Z // FUNCTION: SHH360 0x829406e8
// FUNCTION: SHH 0x11122ae0 ?Insert@?$THashMulti@PAUTRndModel@@@@QAEXIPAUTRndModel@@@Z // FUNCTION: SHH360 0x82941ba0
// FUNCTION: SHH 0x11122ba0 ?Clear@?$THashMulti@PAUTRndModel@@@@QAEXXZ // FUNCTION: SHH360 0x829423e8
// FUNCTION: SHH 0x11122c50 ?GetNewNode@?$THashMulti@PAUTRndRenderable@@@@AAEPAU?$THashNodeMulti@PAUTRndRenderable@@@@XZ // FUNCTION: SHH360 0x82941340
// FUNCTION: SHH 0x11122d00 ?FreeNode@?$THashMulti@PAUTRndRenderable@@@@AAEXPAU?$THashNodeMulti@PAUTRndRenderable@@@@@Z // FUNCTION: SHH360 0x82941d10
// FUNCTION: SHH 0x11122da0 ?Find@?$THashMulti@PAUTRndRenderable@@@@QBEPAU?$THashNodeMulti@PAUTRndRenderable@@@@IPAUTRndRenderable@@@Z // FUNCTION: SHH360 0x829409a0
// FUNCTION: SHH 0x11122e50 ?GetNewNode@?$THashMulti@PAUTRndModel@@@@AAEPAU?$THashNodeMulti@PAUTRndModel@@@@XZ // FUNCTION: SHH360 0x82941370
// FUNCTION: SHH 0x11122f00 ?FreeNode@?$THashMulti@PAUTRndModel@@@@AAEXPAU?$THashNodeMulti@PAUTRndModel@@@@@Z // FUNCTION: SHH360 0x82941d50
// FUNCTION: SHH 0x11122fa0 ?Find@?$THashMulti@PAUTRndModel@@@@QBEPAU?$THashNodeMulti@PAUTRndModel@@@@IPAUTRndModel@@@Z // FUNCTION: SHH360 0x82940a28

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82940ad0 ??0?$THashNodeMulti@PAUTRndRenderable@@@@AAA@XZ
// FUNCTION: SHH360 0x82940ad8 ??1?$THashNodeMulti@PAUTRndRenderable@@@@AAA@XZ
// FUNCTION: SHH360 0x82940ae0 ??0?$THashNodeMulti@PAUTRndModel@@@@AAA@XZ
// FUNCTION: SHH360 0x82940ae8 ??1?$THashNodeMulti@PAUTRndModel@@@@AAA@XZ
// FUNCTION: SHH360 0x829412e0 ?Contains@?$THashMulti@PAUTRndRenderable@@@@QBA_NIPAUTRndRenderable@@@Z
// FUNCTION: SHH360 0x82941310 ?Contains@?$THashMulti@PAUTRndModel@@@@QBA_NIPAUTRndModel@@@Z
// FUNCTION: SHH360 0x82941448 ??_G?$THashNodeMulti@PAUTRndRenderable@@@@AAAPAXI@Z
// FUNCTION: SHH360 0x82941488 ??_G?$THashNodeMulti@PAUTRndModel@@@@AAAPAXI@Z
// FUNCTION: SHH360 0x829423a8 ?Purge@?$THashMulti@PAUTRndRenderable@@@@QAAXXZ
// FUNCTION: SHH360 0x829424a0 ?Purge@?$THashMulti@PAUTRndModel@@@@QAAXXZ
// FUNCTION: SHH360 0x82942828 ??_G?$THashMulti@PAUTRndRenderable@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82942888 ??_G?$THashMulti@PAUTRndModel@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x8293fdd8 ?InsertFence@D3DDevice@@QAAKXZ
// FUNCTION: SHH360 0x8293fde0 ?BlockOnFence@D3DDevice@@QAAJK@Z
// FUNCTION: SHH360 0x829404c8 ?Get@?$THashNodeMulti@UTProcessedSkinnedRenderable@@@@QAA?AUTProcessedSkinnedRenderable@@XZ
// FUNCTION: SHH360 0x829407a0 ??0?$THashMulti@UTProcessedSkinnedRenderable@@@@QAA@P6APAXH@ZP6AXPAXH@Z_N@Z
// FUNCTION: SHH360 0x82940840 ?SetDivisor@?$THashMulti@UTProcessedSkinnedRenderable@@@@QAAXI@Z
// FUNCTION: SHH360 0x829408f8 ?Find@?$THashMulti@UTProcessedSkinnedRenderable@@@@QBAPAU?$THashNodeMulti@UTProcessedSkinnedRenderable@@@@IUTProcessedSkinnedRenderable@@@Z
// FUNCTION: SHH360 0x82940ab0 ??0?$THashNodeMulti@UTProcessedSkinnedRenderable@@@@AAA@XZ
// FUNCTION: SHH360 0x82940ac8 ??1?$THashNodeMulti@UTProcessedSkinnedRenderable@@@@AAA@XZ
// FUNCTION: SHH360 0x829413a0 ?GetNewNode@?$THashMulti@UTProcessedSkinnedRenderable@@@@AAAPAU?$THashNodeMulti@UTProcessedSkinnedRenderable@@@@XZ
// FUNCTION: SHH360 0x829414c8 ??_G?$THashNodeMulti@UTProcessedSkinnedRenderable@@@@AAAPAXI@Z
// FUNCTION: SHH360 0x82941c58 ?Insert@?$THashMulti@UTProcessedSkinnedRenderable@@@@QAAXIUTProcessedSkinnedRenderable@@@Z
// FUNCTION: SHH360 0x82941d90 ?FreeNode@?$THashMulti@UTProcessedSkinnedRenderable@@@@AAAXPAU?$THashNodeMulti@UTProcessedSkinnedRenderable@@@@@Z
// FUNCTION: SHH360 0x829424e0 ?Clear@?$THashMulti@UTProcessedSkinnedRenderable@@@@QAAXXZ
// FUNCTION: SHH360 0x82942598 ?Purge@?$THashMulti@UTProcessedSkinnedRenderable@@@@QAAXXZ
// FUNCTION: SHH360 0x829427e8 ??1?$THashMulti@UTProcessedSkinnedRenderable@@@@QAA@XZ
// FUNCTION: SHH360 0x829428e8 ??_G?$THashMulti@UTProcessedSkinnedRenderable@@@@QAAPAXI@Z
