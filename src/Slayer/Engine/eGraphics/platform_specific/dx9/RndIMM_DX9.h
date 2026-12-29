#ifndef RNDIMM_DX9_H
#define RNDIMM_DX9_H

struct TRndPool;
struct TMutex;
#ifdef _XBOX
#include "RndResource_DX9.h"

struct TRndImmBuffer
{
	volatile unsigned int m_fenceId; // volatile: Slayer_r.pdb TRndImmBuffer +0x00
	TRndPool* m_pVBPool;
	TRndPool* m_pIBPool;
	D3DVertexBuffer* m_pD3DVB;
	D3DIndexBuffer* m_pD3DIB;
	unsigned short m_bufferStart;
	unsigned short m_indexStart;
	void Clean();
};
#else
struct TRndVertexBufferResource;
struct TRndIndexBufferResource;
#endif

struct TRndImmPlatformStream
{
#ifdef _XBOX
	void SwapBuffer() // FUNCTION: SHH360 0x8298b288
	{
		if (m_activeBufferIndex == m_numCreatedBuffer - 1)
			m_activeBufferIndex = 0;
		else
			++m_activeBufferIndex;
	}
	bool CreateBuffers(unsigned int bufferIdx, unsigned int numVertsAllocated, bool bIsIndexed, unsigned int stride, unsigned int bufferType);
#else
protected:
#endif
	unsigned char* m_pBuffer;
	unsigned char m_breakStrip;
	unsigned char m_idxUnedited;
	unsigned char m_idxEdited;
	unsigned short* m_pIndex;
	unsigned short m_index;
	unsigned short m_indexIncrement;
	unsigned short* m_pIndexBase;
	unsigned int m_maxVertexEditable;
	unsigned int m_minVertexEditable;
	unsigned int m_maxVertexEdited;
	unsigned short m_maxIndexEdited;
	unsigned short m_maxIndexEditable;
	unsigned short m_minIndexEditable;
	unsigned char* m_pEditableBase;
	unsigned char m_updateBuffer;
	unsigned char* m_pBufferBase;
#ifdef _XBOX
	enum { BUFFER_COUNT = 3 };
	TRndImmBuffer m_buffers[BUFFER_COUNT];
	unsigned short m_activeBufferIndex;
	unsigned short m_numCreatedBuffer;
	TMutex* m_pMutex;
	bool m_bMutexShared;
	bool m_bMutexJustCreated;
#else
	TRndVertexBufferResource* m_pD3DVB;
	TRndIndexBufferResource* m_pD3DIB;
	TRndPool* m_pVBPool;
	TRndPool* m_pIBPool;
	unsigned short m_bufferStart;
	unsigned short m_indexStart;
#endif
	unsigned short m_numIndicesAllocated;
	void* (*CreateVertexBuffer)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&, TMutex**);
	void* (*CreateIndexBuffer)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int&, TRndPool*&);
	void (*DestroyVertexBuffer)(void*, TRndPool*);
	void (*DestroyIndexBuffer)(void*, TRndPool*);
};

#endif
