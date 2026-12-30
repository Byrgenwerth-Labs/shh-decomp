#ifndef RNDPROCGEOMETRYAGENT_H
#define RNDPROCGEOMETRYAGENT_H
#include "RndAgent.h"
#include "RndScene.h"
struct TRndSceneList;
template <class T> struct THashMulti;
struct TRndRenderable;
struct TProcessedSkinnedRenderable;
#ifdef _XBOX
#include "../platform_specific/dx9/RndResource_DX9.h"
struct TProcessedSkinnedRenderable
{
	TRndRenderable* renderable;
	D3DVertexBuffer* vbHandle;
	unsigned int vbOffset;
	int numberOfMatrices;

	TProcessedSkinnedRenderable()
		: renderable(NULL), vbHandle(NULL), vbOffset(0), numberOfMatrices(0) {}

	bool operator==(const TProcessedSkinnedRenderable& other) const // FUNCTION: SHH360 0x8293fe50
	{
		return renderable == other.renderable;
	}
};
#else
struct TRndVertexBufferResource;
#endif
enum { MAX_NUM_PROC_GEOMETRY_VTX_BANKS = 32 };
struct TRndProcGeometryVtxBank
{
	struct TProcVtxBuffer
	{
		TRndVertexBufferResource* m_pBuffer;
		unsigned int m_syncFence;
		TProcVtxBuffer() // FUNCTION: SHH 0x111223e0 // FUNCTION: SHH360 0x8293fe40
		{
			m_pBuffer = 0;
			m_syncFence = 0;
		}
		~TProcVtxBuffer();
	};
	TProcVtxBuffer* m_pScratchBuffer;
	unsigned int m_bufferUsage;
};
struct TRndGeometry;
struct TRndMesh;
struct TRndMeshStatic;
struct TMatrix4;
struct TRndProcGeometryAgent : public TRndAgent
{
private:
	unsigned int m_currentIndex;
	unsigned int m_maxIndex;
	TRndSceneList* m_copiedInputLists;
	static unsigned int s_numInstances;
	static unsigned int s_currentFrameID;
	static THashMulti<TRndRenderable *>* s_pRenderablesProcessed;
	static THashMulti<TProcessedSkinnedRenderable>* s_pSkinnedRenderablesProcessed;
	static unsigned int s_numBuffers;
	static unsigned int s_bufferSize;
	static unsigned int s_currentBufferID;
	static unsigned int s_numBanks;
	static TRndProcGeometryVtxBank s_pBanks[MAX_NUM_PROC_GEOMETRY_VTX_BANKS];
	static bool AddBank();
	static bool AllocateScratchSpace(unsigned int sizeToAllocate, TRndVertexBufferResource** resultHandle, unsigned int& resultOffset);
	bool PrepareGeometryBuffers(TRndGeometry* pGeometry);
	bool ProcessMeshBlendShapes(TRndMesh* pMesh);
	void ProcessSkinning(TRndMeshStatic* pMesh);
	void ProcessDeferredSkinning();
	void ResetMeshVertexBuffers(TRndMesh* pMesh);
	void ProcessClothMesh(TRndMeshStatic* pMesh);
	void UpdateClothRenderableData();
	void ProcessSkinnedRenderable(TRndRenderable*);
	void ProcessCapsules(TRndRenderable* pRenderable);
public:
	TRndProcGeometryAgent();
	virtual ~TRndProcGeometryAgent();
	void ResetLists();
	void AddList(TRndSceneList* pList);
	virtual void Execute();
	static TProcessedSkinnedRenderable GetSkinningMatrixVertexBuffer(TRndRenderable* renderable);
	static bool MakeTemporarySkinningMatrixVertexBuffer(TProcessedSkinnedRenderable& resultBuffer, const TMatrix4* matrices, const unsigned int* indices, int size, int copyCount);
	static void WriteMatricesIntoSkinningMatrixVertexBuffer(TProcessedSkinnedRenderable& buffer, const TMatrix4* matrices, const unsigned int* indices, int count, int offset);
	static bool CheckProcessed(TRndRenderable* pRenderable);
	static void OnMapUnload();
	static void BeginFrame();
	static void EndFrame();
};


























































































inline void TRndProcGeometryAgent::AddList(TRndSceneList* pList) // FUNCTION: SHH 0x111382f0 // FUNCTION: SHH360 0x829486e8
{
	if (pList->m_renderableList.GetHead())
	{
		TRndSceneList& list = m_copiedInputLists[m_currentIndex];
		list = *pList;



		SetInputList(m_currentIndex++, &list);
		m_maxIndex = m_currentIndex;
	}
}
#endif
