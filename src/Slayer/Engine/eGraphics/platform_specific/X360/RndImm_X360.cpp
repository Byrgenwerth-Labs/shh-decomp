#ifdef _XBOX
#include "../../Geometry/RndIMM.h"
#include "../../system/RndResourceManager.h"
#include "../../../../StdOS/StdThreading.h"
#include "StdMemory.h"
#include <xtl.h>

#include "../dx9/RndDriver_DX9.h"
#include "../../system/RndCameraState.hpp"
#include "../../Geometry/RndVtxFormat.h"
#include "StdStatistics.h"



























static void* DefaultCreateVertexBuffer(unsigned int count, unsigned int stride, unsigned int usageFlags, unsigned int memPool, unsigned int& bufferStart, TRndPool*& pPool, TMutex** ppSyncMutex) // FUNCTION: SHH360 0x8298b3d0 static DefaultCreateVertexBuffer
{
	bufferStart = 0;
	return TRndResourceManager::CreateVertexBuffer(count * stride, usageFlags, memPool);
}



static void* DefaultCreateIndexBuffer(unsigned int count, unsigned int stride, unsigned int usageFlags, unsigned int indexType, unsigned int memPool, unsigned int& bufferStart, TRndPool*& pPool) // FUNCTION: SHH360 0x8298b3f0 static DefaultCreateIndexBuffer
{
	bufferStart = 0;
	return TRndResourceManager::CreateIndexBuffer(count * stride, usageFlags, indexType, memPool);
}



static void DefaultDestroyVertexBuffer(void* pBuffer, TRndPool* pPool)
{
	if (pBuffer)
		TRndResourceManager::Destroy(static_cast<D3DVertexBuffer*>(pBuffer));
}

static void DefaultDestroyIndexBuffer(void* pBuffer, TRndPool* pPool)
{
	if (pBuffer)
		TRndResourceManager::Destroy(static_cast<D3DIndexBuffer*>(pBuffer));
}

void TRndImmGeometry::SetCreateVertexBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**)) // FUNCTION: SHH360 0x8298b430
{
	for (unsigned int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_dataStream[i][IMMSTREAM_VERTEX].CreateVertexBuffer = callBack;
	}
}


void TRndImmGeometry::SetCreateControlBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**)) // FUNCTION: SHH360 0x8298b450
{
	for (unsigned int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_dataStream[i][IMMSTREAM_CONTROL].CreateVertexBuffer = callBack;
	}
}


void TRndImmGeometry::SetCreateIndexBufferCallback(void*(*callBack)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&)) // FUNCTION: SHH360 0x8298b470
{
	for (unsigned int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_dataStream[i][IMMSTREAM_VERTEX].CreateIndexBuffer = callBack;
	}
}


void TRndImmGeometry::SetDestroyVertexBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH360 0x8298b490
{
	for (unsigned int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_dataStream[i][IMMSTREAM_VERTEX].DestroyVertexBuffer = callBack;
	}
}


void TRndImmGeometry::SetDestroyControlBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH360 0x8298b4b0
{
	for (unsigned int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_dataStream[i][IMMSTREAM_CONTROL].DestroyVertexBuffer = callBack;
	}
}


void TRndImmGeometry::SetDestroyIndexBufferCallback(void (*callBack)(void*, TRndPool*)) // FUNCTION: SHH360 0x8298b4d0
{
	for (unsigned int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_dataStream[i][IMMSTREAM_VERTEX].DestroyIndexBuffer = callBack;
	}
}


void TRndImmBuffer::Clean() // FUNCTION: SHH360 0x8298b4f0
{
	m_fenceId = -1;
	m_pVBPool = 0;
	m_pIBPool = 0;
	m_pD3DVB = 0;
	m_pD3DIB = 0;
	m_bufferStart = 0;
	m_indexStart = 0;
}


void TRndImmStream::Clean() // FUNCTION: SHH360 0x8298b518
{
	m_pBuffer = 0;
	m_pIndex = 0;
	m_index = 0;
	m_indexIncrement = 0;

	m_format.Clean();
	m_updateBuffer = 0;
	m_pEditableBase = 0;
	m_pBufferBase = 0;
	m_bufferType = 0;
	m_minVertexEditable = 0;
	m_maxVertexEditable = 0;
	m_bIsIndexed = false;
	m_numVertsAllocated = 0;
	m_activeBufferIndex = 0;
	m_pMutex = 0;
	m_bMutexShared = false;
	m_bMutexJustCreated = true;

	for (unsigned int i = 0; i < BUFFER_COUNT; ++i)
	{
		m_buffers[i].Clean();
	}

	CreateVertexBuffer = DefaultCreateVertexBuffer;
	CreateIndexBuffer = DefaultCreateIndexBuffer;
	DestroyVertexBuffer = DefaultDestroyVertexBuffer;
	DestroyIndexBuffer = DefaultDestroyIndexBuffer;


}


void TRndImmStream::Destroy() // FUNCTION: SHH360 0x8298b600
{
	if (!(m_bufferType & IMMBUFFER_SHARED))
	{
		if (m_bufferType & IMMBUFFER_STATIC)
		{
			for (unsigned int i = 0; i < BUFFER_COUNT; ++i)
			{
				TRndImmBuffer& buffer = m_buffers[i];
				DestroyVertexBuffer(buffer.m_pD3DVB, buffer.m_pVBPool);
				DestroyIndexBuffer(buffer.m_pD3DIB, buffer.m_pIBPool);
			}

			if (m_pEditableBase)
			{
				delete[] m_pEditableBase;
			}
		}

		if (m_pMutex && !m_bMutexShared)
		{
			Threading_KillMutex(m_pMutex);
		}
		m_pMutex = 0;
	}

	for (unsigned int i = 0; i < BUFFER_COUNT; ++i)
	{
		m_buffers[i].Clean();
	}

}


void TRndImmStream::Prepare(const unsigned int buffType, const bool bMultiStripped, const unsigned int numVerts, const TRndImmStreamFormat* pFormat) // FUNCTION: SHH360 0x8298b6e0
{

	if (pFormat)
		m_format = *pFormat;
	else
		m_format.Clean();

	if (bMultiStripped)
		m_numIndicesAllocated = static_cast<unsigned short>(numVerts * 6 / 4 + 2);
	else
		m_numIndicesAllocated = static_cast<unsigned short>(numVerts);

	m_bIsMultiStrip = bMultiStripped;
	m_bufferType = buffType;
	m_numVertsAllocated = numVerts;
	m_idxUnedited = m_bIsMultiStrip;
	m_idxEdited = 0;
	m_bIsIndexed = m_bIsMultiStrip;
	m_maxVertexEdited = 0;
	m_maxIndexEdited = 0;
	m_pEditableBase = 0;
	m_pBuffer = 0;
	m_activeBufferIndex = 0;
	m_bMutexShared = false;
	m_bMutexJustCreated = true;
	m_pMutex = 0;

	for (unsigned int i = 0; i < BUFFER_COUNT; ++i)
	{
		m_buffers[i].Clean();
	}
}

TRndImmVtxFormat* TRndImmGeometry::GetVertexFormat(const unsigned int vtxComponents) // FUNCTION: SHH360 0x8298b7c8
{

	const unsigned char lookup = s_vtxFmtLookup[vtxComponents];

	ASSERTMSG(lookup!=255, TString("Unsupported vertex format"));

	TRndImmVtxFormat* pFormat = &s_vtxFormats[lookup];
	return pFormat;
}



bool TRndImmPlatformStream::CreateBuffers(const unsigned int bufferIdx, const unsigned int numVertsAllocated, const bool bIsIndexed, const unsigned int stride, const unsigned int bufferType) // FUNCTION: SHH360 0x8298b880
{

	ASSERTMSG(bufferIdx < m_numCreatedBuffer, "Too many vertex buffers for this batch!");

	bool bSuccess = false;
	TRndImmBuffer& buffer = m_buffers[bufferIdx];
	unsigned int vtxStart;
	TMutex* pSyncMutex = 0;

	buffer.m_pD3DVB = static_cast<D3DVertexBuffer*>(CreateVertexBuffer(numVertsAllocated, stride, D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT, vtxStart, buffer.m_pVBPool, &pSyncMutex));
	if (buffer.m_pD3DVB)
	{
		buffer.m_bufferStart = static_cast<unsigned short>(vtxStart);
		bSuccess = true;


		if (bIsIndexed)
		{
			unsigned int idxStart;
			buffer.m_pD3DIB = static_cast<D3DIndexBuffer*>(CreateIndexBuffer(m_numIndicesAllocated, sizeof(unsigned short), D3DUSAGE_WRITEONLY, RND_INDEX_16, D3DPOOL_DEFAULT, idxStart, buffer.m_pIBPool));
			if (!buffer.m_pD3DIB)
				bSuccess = false;
			buffer.m_indexStart = static_cast<unsigned short>(idxStart);
		}

		if (pSyncMutex)
		{
			ASSERTMSG(((m_pMutex==NULL) || (m_pMutex==pSyncMutex)), "A mutex already exists!!");

			if (!m_pMutex)
				m_bMutexJustCreated = true;

			m_bMutexShared = true;
			m_pMutex = pSyncMutex;
		}
		else if (bufferType & IMMBUFFER_REUSABLE)
		{
			if (!m_pMutex)
			{
				m_bMutexJustCreated = true;
				m_pMutex = Threading_CreateMutex();
			}
		}
	}

	return bSuccess;




}


bool TRndImmStream::Create() // FUNCTION: SHH360 0x8298ba70
{
	bool bSuccess = true;


	ASSERTMSG(m_format.m_stride, "Stream has no vertex format!!!");

	unsigned int stride = m_format.m_stride;
	m_minVertexEditable = 0;
	m_minIndexEditable = 0;
	m_index = 0;
	m_indexIncrement = 0;
	m_activeBufferIndex = 0;
	m_numCreatedBuffer = 1;
	m_pIndex = &m_index;
	m_pIndexBase = &m_index;
	m_maxVertexEditable = m_numVertsAllocated;
	m_maxIndexEditable = m_numIndicesAllocated;

	if (m_bufferType == IMMBUFFER_ONESHOT)
	{
		const unsigned int poolIndex = RndThreadIndex();
		TRndImmBuffer& buffer = m_buffers[0];
		buffer.m_bufferStart = static_cast<unsigned short>(s_bankPool[IMMBANKTYPE_VERTEX][poolIndex].GetBuffer(m_numVertsAllocated, stride, reinterpret_cast<void**>(&buffer.m_pD3DVB)));
		if (!buffer.m_pD3DVB)
			return false;

		if (m_bIsIndexed)
		{
			buffer.m_indexStart = static_cast<unsigned short>(s_bankPool[IMMBANKTYPE_INDEX][poolIndex].GetBuffer(m_numIndicesAllocated, sizeof(unsigned short), reinterpret_cast<void**>(&buffer.m_pD3DIB)));
			m_indexIncrement = 1;
			if (!buffer.m_pD3DIB)
				return false;
		}
	}
	else
	{
		if (m_bufferType & (IMMBUFFER_EDITABLE | IMMBUFFER_REUSABLE))
		{
			if (m_bufferType & IMMBUFFER_EDITABLE)
			{
				unsigned int size = m_numVertsAllocated * stride;
				if (m_bIsMultiStrip)
					size += m_numIndicesAllocated * sizeof(unsigned short);
				m_pEditableBase = new unsigned char[size];
			}
			if (m_bufferType & IMMBUFFER_REUSABLE)
				m_numCreatedBuffer = BUFFER_COUNT;
		}
		if (m_bIsIndexed)
			m_indexIncrement = 1;

		bSuccess = CreateBuffers(0, m_numVertsAllocated, m_bIsIndexed, m_format.m_stride, m_bufferType);
	}
	return bSuccess;











}


bool TRndImmStream::Lock(const int rangeStart, const int rangeLength) // FUNCTION: SHH360 0x8298bc48
{
	if (!(m_bufferType & IMMBUFFER_SHARED))
	{
		bool bSuccess = true;
		bool bRet = true;


		ASSERTMSG(!m_pBuffer, "Buffer already locked!");
		bool bLocked = false;
		if (m_pMutex)
		{
			bLocked = true;



			m_pMutex->Lock(__FILE__, __LINE__);
		}

		if (!m_buffers[0].m_pD3DVB)
		{
			bSuccess = Create();
			if (!bSuccess)
			{
				if (bLocked)
				{



					m_pMutex->Unlock(__FILE__, __LINE__);
				}
				return false;
			}
		}

		if (m_pEditableBase)
		{
			unsigned int rangeEnd = m_numVertsAllocated;
			if (rangeLength != -1)
			{
				rangeEnd = rangeStart + rangeLength;




				ASSERT(rangeEnd <= m_numVertsAllocated);
			}

			ASSERT(rangeStart >= 0);
			ASSERTMSG(rangeStart <= m_maxVertexEdited, "There will be a gap in the vertex buffer!!!");
			ASSERTMSG(!m_maxVertexEdited || !m_bIsMultiStrip || (m_bIsMultiStrip && (rangeEnd <= m_maxVertexEdited)), "Cannot append vertices to breakable strips!!!");
			m_minVertexEditable = rangeStart;
			m_maxVertexEditable = rangeEnd;
			m_index = static_cast<unsigned short>(rangeStart);
			m_updateBuffer = 1;
			m_pBufferBase = m_pEditableBase;
			m_pBuffer = m_pEditableBase + m_format.m_stride * rangeStart;
			if (m_indexIncrement)
			{
				m_pIndexBase = reinterpret_cast<unsigned short*>(m_pEditableBase + m_format.m_stride * m_numVertsAllocated);
				m_pIndex = m_pIndexBase + rangeStart;
			}
		}
		else
		{
			TRndImmBuffer* pBuffer = &m_buffers[m_activeBufferIndex];
			unsigned int stride = m_format.m_stride;





			ASSERTMSG((m_bufferType == IMMBUFFER_ONESHOT) || (m_bufferType & (IMMBUFFER_EDITABLE|IMMBUFFER_REUSABLE)) || ((m_bufferType == IMMBUFFER_STATIC) && (m_maxVertexEdited==0)), "Cannot change this buffer!");

			if (m_bufferType & (IMMBUFFER_REUSABLE | IMMBUFFER_EDITABLE))
			{
				if (m_bufferType & IMMBUFFER_REUSABLE)
				{
					m_maxVertexEdited = 0;
					m_maxIndexEdited = 0;
					m_index = 0;
					m_idxUnedited = m_bIsMultiStrip;
					m_bIsIndexed = m_bIsMultiStrip;

					int fenceId = pBuffer->m_fenceId;
					bool bSwap = false;
					if (m_pMutex && fenceId == -1 && m_pBufferBase)
						bSwap = true;
					while (bSwap || (fenceId != -1 && TRndDriver::IsFencePending(fenceId)))
					{
						unsigned short oldBufferIndex = m_activeBufferIndex;
						SwapBuffer();
						pBuffer = &m_buffers[m_activeBufferIndex];
						fenceId = pBuffer->m_fenceId;
						if (!pBuffer->m_pD3DVB)
						{
							bSuccess = CreateBuffers(m_activeBufferIndex, m_numVertsAllocated, m_bIsIndexed, m_format.m_stride, m_bufferType);
							if (!bSuccess)
							{
								m_activeBufferIndex = oldBufferIndex;
								pBuffer = &m_buffers[oldBufferIndex];
							}
						}
						bSwap = false;
					}
					pBuffer->m_fenceId = -1;
				}
			}

			m_updateBuffer = 0;
			if (bSuccess)
			{
				pBuffer->m_pD3DVB->Lock(0, 0, reinterpret_cast<void**>(&m_pBuffer), D3DLOCK_NOOVERWRITE);
				m_pBuffer += pBuffer->m_bufferStart * stride;
				m_pBufferBase = m_pBuffer;
				if (pBuffer->m_pD3DIB)
				{
					pBuffer->m_pD3DIB->Lock(0, 0, reinterpret_cast<void**>(&m_pIndex), D3DLOCK_NOOVERWRITE);
					m_pIndex += pBuffer->m_indexStart;
					m_pIndexBase = m_pIndex;
				}
			}
			else
				bRet = false;
		}




























		m_breakStrip = 0;

		if (!bRet || !bSuccess)
		{
			m_pBuffer = 0;
			if (bLocked)
			{
				m_pMutex->Unlock(__FILE__, __LINE__);
			}
		}
		return bRet && bSuccess;
	}
	return false;
}



void TRndImmStream::Unlock() // FUNCTION: SHH360 0x8298c0e8
{
	if (m_pBuffer)
	{
		TRndImmBuffer& buffer = m_buffers[m_activeBufferIndex];
		if (!m_pEditableBase)
		{
			buffer.m_pD3DVB->Unlock();
			if (buffer.m_pD3DIB)
				buffer.m_pD3DIB->Unlock();
		}

		unsigned int numVerts = (m_pBuffer - m_pBufferBase) / m_format.m_stride;
		int numIndices = m_pIndex - m_pIndexBase;
		if (numVerts > m_maxVertexEdited)
			m_maxVertexEdited = numVerts;
		if (numIndices > m_maxIndexEdited)
		{
			m_maxIndexEdited = static_cast<unsigned short>(numIndices);
			if (m_pEditableBase)
				m_updateBuffer |= 2;
		}
		m_pBuffer = 0;
		if (m_idxUnedited)
		{
			m_idxUnedited = 0;
			m_pIndex = &m_index;
			m_pIndexBase = &m_index;
			m_indexIncrement = 0;
		}






		if (!(m_bufferType & IMMBUFFER_SHARED))
		{
			if (!m_bMutexJustCreated && m_pMutex)
			{
				m_pMutex->Unlock(__FILE__, __LINE__);
			}
			m_bMutexJustCreated = false;
		}
	}

}



void TRndImmStream::Share(TRndImmStream* pStream) // FUNCTION: SHH360 0x8298c238
{
	if (m_bufferType & IMMBUFFER_STATIC)
	{
		if (m_pMutex)
			Threading_KillMutex(m_pMutex);

		XMemCpy(this, pStream, sizeof(*this));
		m_pMutex = 0;
		m_bufferType |= IMMBUFFER_SHARED;
		m_pBuffer = 0;
	}
}







void* TRndImmStream::RawLock(const unsigned int vertexCount) // FUNCTION: SHH360 0x8298c2b8
{
	ASSERTMSG((vertexCount <= m_numVertsAllocated), "Not enough vertices allocated for raw lock!!");
	if (Lock(0, -1))
	{
		m_pBuffer = m_pBufferBase + m_format.m_stride * vertexCount;
		return m_pBufferBase;
	}
	return 0;
}






void TRndImmStream::RawUnlock() // FUNCTION: SHH360 0x8298c368
{
	Unlock();
}


void TRndImmStream::UpdateEditable() // FUNCTION: SHH360 0x8298c370
{
	TRndImmBuffer& buffer = m_buffers[m_activeBufferIndex];
	if (buffer.m_pD3DVB)
	{
		unsigned int bytesToCopy = m_format.m_stride * m_maxVertexEdited;
		void* pLocked;
		buffer.m_pD3DVB->Lock(0, 0, &pLocked, 0);
		MemCpy(pLocked, m_pEditableBase, bytesToCopy);
		buffer.m_pD3DVB->Unlock();
	}

	if (buffer.m_pD3DIB && (m_updateBuffer & 2))
	{
		unsigned int idxSize = m_maxIndexEdited * sizeof(unsigned short);
		unsigned char* pSrcIdx = m_pEditableBase + m_format.m_stride * m_numVertsAllocated;
		void* pDestIdx;
		buffer.m_pD3DIB->Lock(0, 0, &pDestIdx, 0);
		MemCpy(pDestIdx, pSrcIdx, idxSize);
		buffer.m_pD3DIB->Unlock();
	}
	m_updateBuffer = 0;
}














void TRndImmStream::SynchronizeForMultithreading(TRndImmStream& other) // STUB: SHH360 0x8298c440 // The mutex assertion expands differently.
{
	if (other.m_numVertsAllocated)
	{

		m_format.m_stride = other.m_format.m_stride;
		m_pBuffer = other.m_pBuffer;
		m_maxVertexEdited = other.m_maxVertexEdited;
		m_maxIndexEdited = other.m_maxIndexEdited;
		m_pEditableBase = other.m_pEditableBase;
		m_updateBuffer = other.m_updateBuffer;







		m_buffers[0] = other.m_buffers[0];
		m_buffers[1] = other.m_buffers[1];
		m_buffers[2] = other.m_buffers[2];

		m_activeBufferIndex = other.m_activeBufferIndex;
	}
	else
	{
		m_maxVertexEdited = 0;
		m_maxIndexEdited = 0;
	}

	if (m_pMutex)
	{
		ASSERTMSG(m_pMutex == other.m_pMutex, "This buffer already has a mutex assigned to it!");
	}

	m_pMutex = other.m_pMutex;
	m_bMutexShared = other.m_bMutexShared;

}

void TRndImmGeometry::Render() // FUNCTION: SHH360 0x8298c590
{




	TRndImmStream* dataStream = m_dataStream[m_renderBufferIndex];



	if (dataStream[IMMSTREAM_VERTEX].m_pMutex) dataStream[IMMSTREAM_VERTEX].m_pMutex->Lock(__FILE__, __LINE__);
	if (dataStream[IMMSTREAM_CONTROL].m_pMutex) dataStream[IMMSTREAM_CONTROL].m_pMutex->Lock(__FILE__, __LINE__);


	dataStream = m_dataStream[RndOutBufferIndex];
	{
		static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
		static TIDString __s_statName("Immediate mode batches");
		__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_IMM, 1);
	}

	if (m_coordSystem)
	{
		TRndDriver::SetVertexShaderConstant(0, reinterpret_cast<const float*>(&TRndCameraState::GetShaderScreenViewportMatrix()), 0, 1, 4);
	}

	if (m_setConstants)
		m_setConstants();

	TRndDriver::SetVertexDeclaration(m_pVtxFmt->GetPlatformSpecificHandle());



	for (unsigned int streamNum = 0; streamNum < IMMSTREAM_MAX; ++streamNum)
	{
		TRndImmStream* pStream = &dataStream[streamNum];
		ASSERTMSG(pStream->m_pBuffer==NULL, "Buffer was locked but not unlocked!");

		if (pStream->m_maxVertexEdited)
		{
			TRndImmBuffer& buffer = pStream->m_buffers[pStream->m_activeBufferIndex];

			if (pStream->m_updateBuffer)
				pStream->UpdateEditable();

			TRndDriver::SetStreamSource(static_cast<unsigned char>(streamNum), buffer.m_pD3DVB, buffer.m_bufferStart * pStream->m_format.m_stride, pStream->m_format.m_stride);
		}

	}




	unsigned short vertexBufferIndex = dataStream[IMMSTREAM_VERTEX].m_activeBufferIndex;
	unsigned short controlBufferIndex = dataStream[IMMSTREAM_CONTROL].m_activeBufferIndex;

	const TRndImmPrim& primData = s_primTranslate[m_primType];


	if (dataStream[IMMSTREAM_CONTROL].m_maxVertexEdited)
	{
		if (m_renderRangeStart == -1) m_renderRangeStart = 0;
		if (m_renderRangeCount == -1) m_renderRangeCount = static_cast<unsigned int>(dataStream[IMMSTREAM_CONTROL].m_maxVertexEdited / primData.m_scale + primData.m_add);
		TRndDriver::DrawPrimitive(static_cast<TRndPrimitiveType>(primData.m_primitiveType), m_renderRangeStart, m_renderRangeCount);

	}
	else
	{
		if (dataStream[IMMSTREAM_VERTEX].m_maxVertexEdited)
		{
			TRndImmBuffer& buffer = dataStream[IMMSTREAM_VERTEX].m_buffers[vertexBufferIndex];

			if (!buffer.m_pD3DIB)
			{
				if (m_renderRangeStart == -1) m_renderRangeStart = 0;
				if (m_renderRangeCount == -1) m_renderRangeCount = static_cast<unsigned int>(dataStream[IMMSTREAM_VERTEX].m_maxVertexEdited / primData.m_scale + primData.m_add);
				TRndDriver::DrawPrimitive(static_cast<TRndPrimitiveType>(primData.m_primitiveType), m_renderRangeStart, m_renderRangeCount);
			}
			else
			{
				TRndDriver::SetIndices(buffer.m_pD3DIB, RND_INDEX_16);
				if (m_renderRangeStart == -1) m_renderRangeStart = buffer.m_indexStart;
				if (m_renderRangeCount == -1) m_renderRangeCount = static_cast<unsigned int>(dataStream[IMMSTREAM_VERTEX].m_maxIndexEdited / primData.m_scale + primData.m_add);
				TRndDriver::DrawIndexedPrimitive(static_cast<TRndPrimitiveType>(primData.m_primitiveType), 0, 0, dataStream[IMMSTREAM_VERTEX].m_maxVertexEdited, m_renderRangeStart, m_renderRangeCount);
			}
		}
	}


	m_renderRangeStart = m_renderRangeCount = -1;




	TRndDriver::SetStreamSource(0, 0, 0, 0);
	TRndDriver::SetStreamSource(1, 0, 0, 0);


	TRndImmStream& control = m_dataStream[m_renderBufferIndex][IMMSTREAM_CONTROL];
	TRndImmStream& vertex = m_dataStream[m_renderBufferIndex][IMMSTREAM_VERTEX];


	if ((vertex.m_bufferType | control.m_bufferType) & IMMBUFFER_REUSABLE)
	{

		unsigned int fenceId = TRndDriver::InsertFence();


		if (fenceId)
		{

			control.m_buffers[controlBufferIndex].m_fenceId = fenceId;
			vertex.m_buffers[vertexBufferIndex].m_fenceId = fenceId;
		}
		else
		{


			TRndDriver::AddDeferredFence(&control.m_buffers[controlBufferIndex].m_fenceId);
			TRndDriver::AddDeferredFence(&vertex.m_buffers[vertexBufferIndex].m_fenceId);
		}
	}



	if (control.m_pMutex) control.m_pMutex->Unlock(__FILE__, __LINE__);
	if (vertex.m_pMutex) vertex.m_pMutex->Unlock(__FILE__, __LINE__);



}

// FUNCTION: SHH360 0x8298b280 ?IsFencePending@D3DDevice@@QAAHK@Z

#endif

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8298b1b0 static D3DTagCollection_Set
// FUNCTION: SHH360 0x8298b1c8 static D3DDevice_SetStreamSource_Inline
// FUNCTION: SHH360 0x8298b1f0 static D3DDevice_SetVertexShaderConstantF1
// FUNCTION: SHH360 0x8298b250 static D3DDevice_SetVertexShaderConstantF
