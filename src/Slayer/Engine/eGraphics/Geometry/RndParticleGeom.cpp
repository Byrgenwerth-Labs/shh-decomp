// include: c:\slayer\pc\slayer\engine\egraphics
#include "Geometry/RndImm.h"
#include "RndParticleGeom.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../material/RndMaterial_Particle.h"
#include "../Scene/RndScene.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMathTrig.h"
#ifdef _XBOX
#include "../system/RndResourceManager.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../../../StdOS/StdThreading.h"
#include "StdCriticalSection.h"
#include "../RndTimers.h"

static D3DVertexBuffer* s_pVertexBuffer = NULL;
static D3DIndexBuffer* s_pIndexBuffer = NULL;
static TRndHeap* s_pHeap = NULL;
static TRndPool* s_pPosPool = NULL;
static bool s_bIndicesInitialized = false; // The prototype reserves this flag even though the callbacks never set it.

static TRndParticleGeom* s_pDummyParticleGeom = NULL;
static TMutex* s_pSyncMutex = NULL;



struct TParticleVtx
{
	TVector4 m_pos;
	TVector2 m_tex;
};

static TParticleVtx gVertices[4] =
{
	{ TVector4(-0.5f,  0.5f,  0.5f,  0.5f), TVector2(0.0f, 0.0f) },
	{ TVector4( 0.5f,  0.5f,  0.5f, -0.5f), TVector2(1.0f, 0.0f) },
	{ TVector4(-0.5f, -0.5f, -0.5f,  0.5f), TVector2(0.0f, 1.0f) },
	{ TVector4( 0.5f, -0.5f, -0.5f, -0.5f), TVector2(1.0f, 1.0f) }
};
#else
static TRndParticleGeom* s_pDummyParticleGeom; // GLOBAL: SHH 0x11dfe028
struct TParticleDummyVert { TVector4 pos; TVector2 uv; TParticleDummyVert(float x, float y, float z, float w, float u, float v) : pos(x, y, z, w), uv(u, v) {} };
static TParticleDummyVert s_dummyVerts[4] =
{
	TParticleDummyVert(-0.5f,  0.5f,  0.5f,  0.5f, 0.0f, 0.0f),
	TParticleDummyVert( 0.5f,  0.5f,  0.5f, -0.5f, 1.0f, 0.0f),
	TParticleDummyVert(-0.5f, -0.5f, -0.5f,  0.5f, 0.0f, 1.0f),
	TParticleDummyVert( 0.5f, -0.5f, -0.5f, -0.5f, 1.0f, 1.0f)
};
#endif

#ifdef _XBOX
static void* AllocateVertexBuffer(unsigned int count, unsigned int stride, unsigned int usageFlags, unsigned int memPool, unsigned int& bufferStart, TRndPool*& pPool, TMutex** ppSyncMutex) // FUNCTION: SHH360 0x82873e60 static AllocateVertexBuffer
{
	bufferStart = reinterpret_cast<unsigned int>(s_pPosPool->GetAddress()) / stride;

	return s_pVertexBuffer;
}


static void* AllocateControlBuffer(unsigned int count, unsigned int stride, unsigned int usageFlags, unsigned int memPool, unsigned int& bufferStart, TRndPool*& pPool, TMutex** ppSyncMutex) // FUNCTION: SHH360 0x82873e90 static AllocateControlBuffer
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));

	TRndHeap::PushCategory("Particles");

	pPool = s_pHeap->Alloc(count * stride, RND_MEM_ALIGN_16, RND_MEM_ALLOC_BESTFIT);
	TRndHeap::PopCategory();

	if (pPool)
	{
		bufferStart = reinterpret_cast<unsigned int>(pPool->GetAddress()) / stride;

		if (ppSyncMutex)
			*ppSyncMutex = s_pSyncMutex;

		return s_pVertexBuffer;
	}

	return 0;
}




static void* AllocateIndexBuffer(unsigned int count, unsigned int stride, unsigned int usageFlags, unsigned int indexType, unsigned int memPool, unsigned int& bufferStart, TRndPool*& pPool) // FUNCTION: SHH360 0x82873f58 static AllocateIndexBuffer
{
	bufferStart = 0;

	return s_pIndexBuffer;
}


static void FreeVertexBuffer(void* pBuffer, TRndPool* pPool) // FUNCTION: SHH360 0x82873f70 static FreeVertexBuffer
{
}


static void FreeControlBuffer(void* pBuffer, TRndPool* pPool) // FUNCTION: SHH360 0x82873f78 static FreeControlBuffer
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	if (pPool)
		pPool->Free();
}


static void FreeIndexBuffer(void* pBuffer, TRndPool* pPool)
{
}
#endif

void TRndParticleGeom::Init(unsigned int particleBudget) // FUNCTION: SHH 0x1105a210 // FUNCTION: SHH360 0x82874758
{
#ifdef _XBOX
	enum { numSharedVertices = 7, verticesPerParticle = 3 };


	const unsigned int numVertices = particleBudget * verticesPerParticle;

	TRndHeap::PushCategory("Shared Particle Geom");

	s_pVertexBuffer = TRndResourceManager::CreateVertexBuffer((numVertices + numSharedVertices) * sizeof(TParticleVtx), D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT);
	s_pIndexBuffer = TRndResourceManager::CreateIndexBuffer(6 * sizeof(unsigned short), D3DUSAGE_WRITEONLY, RND_INDEX_16, D3DPOOL_DEFAULT);

	TRndHeap::PopCategory();

	TRndHeap::PushCategory("Particle pool");

	s_pHeap = new TRndHeap;
	s_pHeap->Init(0, (numVertices + numSharedVertices) * sizeof(TParticleVtx), -1);

	s_pPosPool = s_pHeap->Alloc(numSharedVertices * sizeof(TParticleVtx), RND_MEM_ALIGN_16, RND_MEM_ALLOC_BESTFIT);

	TRndHeap::PopCategory();


	s_pSyncMutex = new TMutex;
#endif


	Mem_PushCategory("ParticleGeom", MEMORYGROUP_PROGRAMMING);

	s_pDummyParticleGeom = new TRndParticleGeom(false, true);

	Mem_PopCategory("ParticleGeom");

	if (s_pDummyParticleGeom)
	{
		s_pDummyParticleGeom->SetMaterial(TRndMaterial_Particle::GetMaterial(
			RND_MATERIAL_PARTICLE_BILLBOARD, RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_NORMAL));

		TRndImmStream& stream = s_pDummyParticleGeom->GetStream(IMMSTREAM_VERTEX);

		if (stream.Lock(0, -1))
		{
#ifndef _XBOX
			stream.SetData(&s_dummyVerts[0]);
			stream.Next();
			stream.SetData(&s_dummyVerts[1]);
			stream.Next();
			stream.SetData(&s_dummyVerts[2]);
			stream.Next();
			stream.SetData(&s_dummyVerts[3]);
			stream.Next();

#else
			stream.SetData(&gVertices[0]);
			stream.Next();
			stream.SetData(&gVertices[1]);
			stream.Next();
			stream.SetData(&gVertices[2]);
			stream.Next();
			stream.SetData(&gVertices[1]);
			stream.Next();
			stream.SetData(&gVertices[2]);
			stream.Next();
			stream.SetData(&gVertices[3]);
			stream.Next();
#endif
			stream.Unlock();
		}
	}
}


void TRndParticleGeom::ShutDown() // FUNCTION: SHH 0x1105a390 // FUNCTION: SHH360 0x82874120
{
	s_pDummyParticleGeom->MarkForDeletion();
#ifdef _XBOX


	TRndResourceManager::Destroy(s_pVertexBuffer);
	TRndResourceManager::Destroy(s_pIndexBuffer);

	s_pPosPool->Free();

	delete s_pHeap;

	s_pHeap = 0;

	delete s_pSyncMutex;

	s_pSyncMutex = 0;
#endif

}


TRndParticleGeom::TRndParticleGeom(bool bIsLit, bool bAllocFromPool) // FUNCTION: SHH 0x1105a3b0 // FUNCTION: SHH360 0x828741c8
{

	unsigned int flags = 0;
	if (bIsLit)
		flags = 0x80;

#ifdef _XBOX
	const unsigned int index = RndThreadIndex();
	m_handlePoolIndex = index;
	m_renderBufferIndex = index;

	if (bAllocFromPool)
	{
		SetCreateVertexBufferCallback(AllocateVertexBuffer);
		SetCreateControlBufferCallback(AllocateControlBuffer);
		SetCreateIndexBufferCallback(AllocateIndexBuffer);

		SetDestroyVertexBufferCallback(FreeVertexBuffer);
		SetDestroyControlBufferCallback(FreeControlBuffer);
		SetDestroyIndexBufferCallback(FreeIndexBuffer);
	}





	InitialiseBatch(flags | 5, 6, 3, 3, static_cast<eRndCoordSystem>(0));
#else
	// Original cross-platform buffer flag local (unused on PC, preserved under /Od).
	unsigned int bufferFlags = 0;
	m_handlePoolIndex = 0;
	m_renderBufferIndex = 0;
	InitialiseBatch(flags | 5, 4, 3, 3, static_cast<eRndCoordSystem>(0));
#endif

	m_pTexture = TResource<TRndTexture>::Null;
	m_FrameCount = 1;
	m_brightness = 1.0f;
	m_refractionScale = 0.0f;


	m_pNormalMap = TResource<TRndTexture>::Null;
	m_pDensityMap = TResource<TRndTexture>::Null;
	m_diffuseMultiplier = TRndColorConvert(1.0f, 1.0f, 1.0f, 1.0f);
	m_specularMultiplier = TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f);
	m_normalMapScale = 1.0f;
	m_parallaxScale = 0.0f;
	m_specularPower = 1.0f;
	m_FrameCountAcross = 1;
	m_FrameCountDown = 1;
	m_fadeMult = 1.0f;
	m_bAffectedByLights = bIsLit;
	m_bLocalLightIsSunlight = false;
	m_sortBias = 0.0f;
	m_sortingGroup = 0x1a;

	ClearCalcRadianceAndLightingFlag();
	SetDisableRadianceGridFlag();
	DisableFrustumCulling();
	DisableSectorable();
	SetAsParticle();
}


TRndParticleGeom* TRndParticleGeom::Create(TResource<TRndMaterial>& pMaterial, bool bIsLit, bool bAllocFromPool) // FUNCTION: SHH 0x1105a6e0 // FUNCTION: SHH360 0x82874540
{


	Mem_PushCategory("ParticleGeom", MEMORYGROUP_PROGRAMMING);

	TRndParticleGeom* geom = new TRndParticleGeom(bIsLit, bAllocFromPool);

	Mem_PopCategory("ParticleGeom");

	if (geom)
	{
		geom->SetMaterial(pMaterial);



		TRndImmStream& vtx = geom->GetStream(IMMSTREAM_VERTEX);
		vtx.Share(s_pDummyParticleGeom->GetStream(IMMSTREAM_VERTEX));
	}

	return geom;
}


void TRndParticleGeom::MarkForDeletion() // FUNCTION: SHH 0x1105a800 // FUNCTION: SHH360 0x82874078
{
	TRndDeviceManager::AddDeadRenderable(this);
}


void TRndParticleGeom::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a820 // FUNCTION: SHH360 0x82874608
{
#ifdef _XBOX



	const unsigned int addFlags = m_stateFlags[0].m_addFlags;

	MergeFlags();


	m_visualHints[1].SynchronizeForMultiThreading(m_visualHints[0]);

	if (m_renderBufferIndex != RndOutBufferIndex)
	{
		for (int i = 0; i < IMMSTREAM_MAX; ++i)
		{

			m_dataStream[1][i].SynchronizeForMultithreading(m_dataStream[0][i]);
		}

		if (addFlags & 0x400000)
		{
			m_boundSphere[1] = m_boundSphere[0];
			m_worldTransform[1] = m_worldTransform[0];
		}
	}

	m_synchronizeListState = 0;
#endif
}




void TRndParticleGroup::Clear() // FUNCTION: SHH 0x1105a830 // FUNCTION: SHH360 0x828753d0
{
	if (m_renderListFlags == 0)
	{

		m_particle[RndThreadIndex()].Clear();
	}
}


void TRndParticleGroup::MarkForDeletion() // FUNCTION: SHH 0x1105a860 // FUNCTION: SHH360 0x82874080
{
	TRndDeviceManager::AddDeadRenderable(this);
}


void TRndParticleGroup::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a880 // FUNCTION: SHH360 0x828755d8
{
#ifdef _XBOX
	RND_PUSH_TIMER("Sync_ParticleGroup");







	MergeFlags();

	m_boundSphere[1] = m_boundSphere[0];
	m_worldTransform[1] = m_worldTransform[0];


	const unsigned int count = m_particle[0].Length();
	TArray<TRndParticleGeom*>& particles = m_particle[0];
	TArray<TRndParticleGeom*>& renderParticles = m_particle[1];

	renderParticles.Clear();

	for (unsigned int i = 0; i < count; ++i)
	{
		TRndParticleGeom* pParticleGeom = particles.At(i);

		renderParticles.Add(pParticleGeom);

		pParticleGeom->SynchronizeForMultiThreading();
	}


	m_synchronizeListState = 0;

	RND_POP_TIMER();
#endif
}




void TRndParticleGroup::AddToRenderList(const int renderList) // FUNCTION: SHH 0x1105a890 // STUB: SHH360 0x82874f48
{
	bool succeeded = TRndScene::GetSceneList(renderList)->AddRenderable(this, 1);















	ASSERTMSG(succeeded, "Why is this already on the list?");
	const unsigned int bufferIndex = RndThreadIndex();
	TArray<TRndParticleGeom*>& particles = m_particle[bufferIndex];
	TRndParticleGeom* pFirst = particles.At(0);
	const TBoundSphere* firstBound = pFirst->GetBoundSphere();
	TVector firstCenter(firstBound->m_center.x, firstBound->m_center.y, firstBound->m_center.z);
	float firstRadius = firstBound->m_radius;
	float firstHalf = MSqrt((firstRadius * firstRadius) / 3.0f);
	TVector minBound(firstCenter.x - firstHalf, firstCenter.y - firstHalf, firstCenter.z - firstHalf);
	TVector maxBound(firstCenter.x + firstHalf, firstCenter.y + firstHalf, firstCenter.z + firstHalf);

	int count = particles.Length();
	for (int i = 1; i < count; ++i)
	{
		TRndParticleGeom* pGeom = particles.At(i);
		const TBoundSphere* bound = pGeom->GetBoundSphere();
		TVector center(bound->m_center.x, bound->m_center.y, bound->m_center.z);
		float radius = bound->m_radius;
		float half = MSqrt((radius * radius) / 3.0f);
		TVector bMin(center.x - half, center.y - half, center.z - half);
		TVector bMax(center.x + half, center.y + half, center.z + half);

		if (bMin.x < minBound.x) minBound.x = bMin.x;
		if (bMin.y < minBound.y) minBound.y = bMin.y;
		if (bMin.z < minBound.z) minBound.z = bMin.z;
		if (bMin.x > maxBound.x) maxBound.x = bMin.x;
		if (bMin.y > maxBound.y) maxBound.y = bMin.y;
		if (bMin.z > maxBound.z) maxBound.z = bMin.z;

		if (bMax.x < minBound.x) minBound.x = bMax.x;
		if (bMax.y < minBound.y) minBound.y = bMax.y;
		if (bMax.z < minBound.z) minBound.z = bMax.z;
		if (bMax.x > maxBound.x) maxBound.x = bMax.x;
		if (bMax.y > maxBound.y) maxBound.y = bMax.y;
		if (bMax.z > maxBound.z) maxBound.z = bMax.z;
	}

	TVector sum(maxBound.x + minBound.x, maxBound.y + minBound.y, maxBound.z + minBound.z);
	TVector avg = sum * 0.5f;
	TVector diff = maxBound - avg;
	float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
	float rad = MSqrt(distSq);
	m_boundSphere[bufferIndex] = TBoundSphere(avg, rad);
}


void TRndParticleGroup::AddToGroup(TRndParticleGeom* pGeom, unsigned short renderList) // FUNCTION: SHH 0x1105b1f0 // FUNCTION: SHH360 0x828757d0
{
	if (pGeom)
	{
		const unsigned int renderListMask = 1 << renderList;
		if (!(m_renderListFlags & renderListMask))
		{
			pGeom->SetGroupedRenderFlag();
			pGeom->AddToRenderList(renderList, -1);
			m_particle[RndThreadIndex()].Add(pGeom);
		}
		const unsigned short groupPass = m_sortFlags & 0x3c0;
		const unsigned short newPass = pGeom->m_sortFlags & 0x3c0;
		if (newPass > groupPass)
		{
			m_sortFlags -= 0x3c0;
			m_sortFlags += newPass;
		}
	}
}
















void TRndParticleGeom::OnMapUnload() // FUNCTION: SHH 0x1105a380
{
}
// Compiler-generated in this object:
// FUNCTION: SHH 0x1105b720 ??_ETRndParticleGeom@@UAEPAXI@Z // FUNCTION: SHH360 0x828744e0
// FUNCTION: SHH 0x1105b770 ?Clear@?$TArray@PAUTRndParticleGeom@@@@QAEXXZ // FUNCTION: SHH360 0x828752f8
// FUNCTION: SHH 0x1105b7f0 ?Add@?$TArray@PAUTRndParticleGeom@@@@QAEHABQAUTRndParticleGeom@@@Z // FUNCTION: SHH360 0x828754f8
// FUNCTION: SHH 0x1105b950 ?At@?$TArray@PAUTRndParticleGeom@@@@QAEAAPAUTRndParticleGeom@@H@Z // FUNCTION: SHH360 0x82874098
// FUNCTION: SHH 0x1105ba40 ?Expand@?$TArray@PAUTRndParticleGeom@@@@AAEXH@Z // FUNCTION: SHH360 0x82875450
// FUNCTION: SHH 0x1105bae0 ?MoveToNewBuffer@?$TArray@PAUTRndParticleGeom@@@@AAEXXZ // FUNCTION: SHH360 0x82875340

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82873d80 ??0TRndColorConvert@@QAA@MMMM@Z
// FUNCTION: SHH360 0x82873e40 ??BTRndImmStreamAPI@@IAAPAUTRndImmStream@@XZ
// FUNCTION: SHH360 0x82874088 ?IsPtrType@?$type_utils@PAUTRndParticleGeom@@@@SA_NXZ
// FUNCTION: SHH360 0x82874090 ?IsInGlobalHeap@?$type_utils@PAUTRndParticleGeom@@@@SA_NPBUTRndParticleGeom@@@Z
// FUNCTION: SHH360 0x828744c8 ??1TRndParticleGeom@@UAA@XZ
// FUNCTION: SHH360 0x82873e48 ??2TRndImmGeometry@@SAPAXI@Z

#ifdef _XBOX
// FUNCTION: SHH360 0x82873fd8 ??_GTRndHeap@@QAAPAXI@Z
// FUNCTION: SHH360 0x82874028 ??_GTMutex@@QAAPAXI@Z
#endif
