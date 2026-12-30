#ifndef RNDRENDERABLE_H
#define RNDRENDERABLE_H
#include "../Scene/RndScene.h"
#include "../system/RndDisplayManager.h"
#include "../VisualHints/RndVisualHint.h"
#include "../Scene/RndCamera.h"
#include "../Scene/RndConvexHull.h"
#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdIDString.hpp"
#include "../system/rndDeviceManager.h"
#include "../material/RndTextureProcedureManager.h"
template <class T> struct TResource;
struct TRndDynamicRenderable;
struct TRndAgent;
struct TRndStaticRenderable;
struct TRndReflectionPlane;
struct TRndMaterial;
struct TRndBlendShapeMapper;
struct TRndLight;
struct TRndProjectorLightShaderConstants;
struct TRndTexture;
struct TRndVisualHintP_AddLight;
struct TVector;
struct TVector2;
struct TRGB;
struct TRGBA;
struct TMatrix3;
enum ERndRenderPass
{
	RND_RENDERPASS_DEFAULT = 0,
	RND_RENDERPASS_PARTICLES = 1,
	RND_RENDERPASS_POSTPARTICLES = 2,
	RND_RENDERPASS_POSTBACKBUFFERBLUR = 3,
	RND_NUM_RENDERPASSES = 4,
};
struct TRndRenderable
{
RND_PROTECTED:
	TRndRenderableType m_type;
	unsigned char m_conditionalRenderID;
	unsigned char m_synchronizeListState;
	TRndThreadSafeMergeableFlags<unsigned short> m_sortFlags;
	TRndVisualHintManager m_visualHints[RND_THREAD_BUFFER_COUNT];
	TRndThreadSafeMergeableFlags<unsigned int> m_stateFlags;
	const TRndDynamicRenderable* m_pTransformParent;
	const TRndStaticRenderable* m_pParent;
#ifdef _XBOX
	struct D3DCommandBuffer* m_pCommandBuffer;
#else
	unsigned int* m_pCommandBuffer;
#endif
	TRndThreadSafeFlags32 m_renderListFlags;
	TRndThreadSafeFlags32 m_persistentListFlags;
	unsigned int m_boneGroupID;
	TRndReflectionPlane* m_pReflectionPlane;
	TIDString m_replacementReflectionPlaneName;
	virtual void Render();
	TRndRenderable();
	void VisualHintSanityCheck();
	virtual ~TRndRenderable();
	virtual void MapUnloadCleanup();
	void SetRenderableType(TRndRenderableType type);
	void SetTransformParent(const TRndDynamicRenderable* pParent) { m_pTransformParent = pParent; }
	const TRndDynamicRenderable* GetTransformParent() const { return m_pTransformParent; } // FUNCTION: SHH360 0x828519f0 ?GetTransformParent@TRndRenderable@@QBAPBUTRndDynamicRenderable@@XZ
	void SetParent(const TRndStaticRenderable* pParent);
	virtual void PrepareRender();
	virtual void AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint);
	virtual void RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType);
	unsigned int GetBoneGroupID() const;
	virtual const TRndBlendShapeMapper* GetBlendShapeMapper() const;
	virtual void SynchronizeForMultiThreading();
	void PatchReflectionPlanePointer();
	virtual void SetReflectionPlane(TRndReflectionPlane* plane);
	void MergeFlags();
	void CopyFlags(const TRndRenderable* pTemplate);
	void CopyAndMergeFlags(const TRndRenderable* pTemplate);
	RND_FORCEINLINE void SetLightmappedSortFlag() { m_sortFlags += 2; } // FUNCTION: SHH360 0x8285f610 ?SetLightmappedSortFlag@TRndRenderable@@QAAXXZ
	unsigned char GetLightmappedSortFlag() const { return static_cast<unsigned char>(m_sortFlags & 2); } // FUNCTION: SHH360 0x8287ae70 ?GetLightmappedSortFlag@TRndRenderable@@QBAEXZ
	void ClearLightmappedSortFlag();
	void SetStaticlyLitSortFlag();
	unsigned char GetStaticlyLitSortFlag() const;
	void ClearStaticlyLitSortFlag();
	virtual void AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex);
	virtual void AddStateFlag(unsigned int flag, const unsigned int threadIndex);
	virtual void RemoveStateFlag(unsigned int flag, const unsigned int threadIndex);
	void SetOpacityStateFlag(const float opacity, const unsigned int threadIndex);
	bool IsInvisible() const;
	void SetCalcRadianceAndLightingFlag();
	void ClearCalcRadianceAndLightingFlag();
	bool IsRequiringRadianceAndLightingCalc() const;
	void SetMovingFlag();
	void ClearMovingFlag();
	bool IsMoving() const;
	void SetDisableRadianceGridFlag();
	void ClearDisableRadianceGridFlag();
	bool IsDisabledRadianceGrid() const;
	void SetDisableBlendShapeFade();
	void ClearDisableBlendShapeFade();
	RND_FORCEINLINE bool IsDisabledBlendShapeFade() const { return (m_stateFlags & 0x40) != 0; } // FUNCTION: SHH360 0x8285f690 ?IsDisabledBlendShapeFade@TRndRenderable@@QBA_NXZ
	bool IsCullable() const { return (m_stateFlags & 0x80) != 0; } // FUNCTION: SHH360 0x8292dbd0 ?IsCullable@TRndRenderable@@QBA_NXZ
	void SetGroupedRenderFlag();
	void DisableZPrePass();
	void ClearGroupedRenderFlag();
	bool IsGroupedRender() const;
	void SetAsProp() { AddAndRemoveStateFlag(0x8000, 0x14000, RndThreadIndex()); }
	bool IsProp() const;
	void SetAsStatic();
	bool IsStatic() const;
	void ClearStaticPropFlag();
	void SetAsStaticProp() { AddAndRemoveStateFlag(0x10000, 0xc000, RndThreadIndex()); }
	bool IsStaticProp() const;
	void SetIsAWeatherBlocker();
	bool IsAWeatherBlocker() const;
	bool IsSectorable() const { return (m_stateFlags & 0x1000000) != 0; } // FUNCTION: SHH360 0x829379b0 ?IsSectorable@TRndRenderable@@QBA_NXZ
	void SetAsParticle();
	bool IsParticle() const;
	bool IsProceduralGeometry() const;
	bool IsRequiringShadowMapUpdate() const;
	void ClearSkinningFlags(); bool IsGeometryInWorldSpace() const { return (m_stateFlags & 0x4000000) != 0; } // name from the X360 local bGeometryInWorldSpace in PrepareRender
	virtual void SetVisibilityForNormalCameras(bool bIsVisible);
	virtual void SetVisibilityForReflectionCameras(bool bIsVisible);
	virtual void Record();
	void ClearFlags(const unsigned int sortFlags, const unsigned int stateFlags);
	virtual void ClearTemporaryFlags();
	virtual void VisualHint_Light(const TRndLight* pLight, TRndProjectorLightShaderConstants* pProjectorConstants);
	TRndVisualHintP_AddLight* VisualHintPersist_Light(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, const unsigned int numRadianceLights);
	void VisualHintPersist_WeatherData(const TVector& gridCenter, const TVector2& offset);
	void SetRenderPassHint_Default();
	void SetRenderPassHint_Particles();
	void SetRenderPassHint_PostParticles();
	void SetRenderPassHint_PostBackBufferBlur();
	ERndRenderPass GetRenderPassIndex();
public: TRndRenderableType GetRenderableType() const { return m_type; }
	void SetGhostingStateFlag();
	void ClearGhostingStateFlag();
	RND_FORCEINLINE bool IsGhosted() const { return (m_stateFlags & 0x4) != 0; }
	void DisableFrustumCulling();
	void EnableFrustumCulling();
	bool IsCharacter() const;
	void DisablePixelLightReceiving();
	void DisableProjectorLightReceiving();
	RND_FORCEINLINE void EnableMotionBlur() { AddStateFlag(0x2000000, RndThreadIndex()); } // FUNCTION: SHH360 0x8252f868
	RND_FORCEINLINE void DisableMotionBlur() { RemoveStateFlag(0x2000000, RndThreadIndex()); }
	bool IsMotionBlurred() const;
	virtual void SetAsCharacter();
	void DisableSectorable();
	void MakeSectorable();
	bool IsOpaque();
	bool IsZPrePassable();
	void VisualHint_Tint(const float opacity, const TRGB& tintCol, const TRGB& addCol, const bool bApplyAsAmbient);
	void VisualHint_Tint(const float opacity, const TRGBA& tintCol, const TRGBA& addCol, const bool bApplyAsAmbient);
	void VisualHint_UVMod(const TMatrix3& mtx, unsigned int channel, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_UVMod(const TVector2& bias, unsigned int channel, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_UVMod(const TMatrix3*, const TResource<TRndMaterial>&);
	void VisualHint_UVMod(const TVector2*, const TResource<TRndMaterial>&);
	void VisualHint_Texture(TResource<TRndTexture>& pTexture, const TResource<TRndMaterial>& pMaterial, unsigned int samplerIndex, bool bSetVertexSampler);
	void VisualHint_Lerp(const float percentile, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_GroundFogHole(float x, float y, float size, float rotation, float heightFieldDepthScale, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_MotionBlurNudge(const TVector& nudge, const TResource<TRndMaterial>& pMaterial);
	void VisualHintPersist_Texture(TResource<TRndTexture>&, const TResource<TRndMaterial>&, unsigned int, bool);
	virtual void VisualHint_SetDebugWireFrame(bool w);
	virtual void VisualHint_SetDebugNoTexture(bool t);
	virtual void VisualHint_SetDebugNoLight(bool l);
	void VisualHint_SetDisableRadianceGrid(bool);
	void VisualHint_SetDisableBlendShapeFade(bool disable);
	void VisualHint_RemoveAll() { RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, RND_VISUALHINT_NUMTYPES); } // rndrenderable.h:516
	void VisualHint_RemoveLights() { RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, (eRndVisualHintType)1); RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, (eRndVisualHintType)13); }
	void VisualHint_RemoveTexture(const TResource<TRndMaterial>&);
	virtual bool IsCurrentlyVisibleToCamera() const;
	void SetReplacementReflectionPlaneName(const TIDString& replacementPlaneName) { m_replacementReflectionPlaneName = replacementPlaneName; if (m_replacementReflectionPlaneName.IsEmpty()) m_pReflectionPlane = 0; } // FUNCTION: SHH 0x10e40c60 // FUNCTION: SHH360 0x82b35848
	virtual bool RemoveFromAllRenderLists();
	virtual void MarkForDeletion();
};

// Helper name inferred from the flag tested by IsZPrePassable.
RND_FORCEINLINE void TRndRenderable::ClearFlags(const unsigned int sortFlags, const unsigned int stateFlags) // FUNCTION: SHH360 0x82828330
{
	m_sortFlags -= static_cast<unsigned short>(sortFlags);
	m_stateFlags -= stateFlags;
}

RND_FORCEINLINE void TRndRenderable::DisableZPrePass()
{
	enum { NO_Z_PREPASS = 0x20000000 };
	m_stateFlags += NO_Z_PREPASS;
}

RND_FORCEINLINE bool TRndRenderable::IsInvisible() const // FUNCTION: SHH360 0x8287aed0 ?IsInvisible@TRndRenderable@@QBA_NXZ
{
	enum { INVISIBLE_FLAGS = 0x6 };
	return (m_stateFlags & INVISIBLE_FLAGS) != 0;
}

RND_FORCEINLINE void TRndRenderable::SetGhostingStateFlag()
{
	enum { GHOSTING = 0x4 };
	m_stateFlags += GHOSTING;
}

RND_FORCEINLINE void TRndRenderable::ClearGhostingStateFlag()
{
	enum { GHOSTING = 0x4 };
	m_stateFlags -= GHOSTING;
}

inline unsigned int TRndRenderable::GetBoneGroupID() const { return m_boneGroupID; } // FUNCTION: SHH360 0x828519f8 ?GetBoneGroupID@TRndRenderable@@QBAIXZ
RND_FORCEINLINE bool TRndRenderable::IsStatic() const // FUNCTION: SHH360 0x8285f6f0 ?IsStatic@TRndRenderable@@QBA_NXZ
{
	enum { STATIC_RENDERABLE = 0x10000 };
	return (m_stateFlags & STATIC_RENDERABLE) != 0;
}
// One-line flag helpers; X360 rndrenderable.h keeps them at lines 374, 461 and 473. The flag names are not recorded.
RND_FORCEINLINE void TRndRenderable::SetAsStatic() { AddAndRemoveStateFlag(0x8000, 0x14000, RndThreadIndex()); }
RND_FORCEINLINE void TRndRenderable::DisableFrustumCulling() { RemoveStateFlag(0x80, RndThreadIndex()); }
RND_FORCEINLINE void TRndRenderable::DisableSectorable() { RemoveStateFlag(0x1000000, RndThreadIndex()); } // FUNCTION: SHH360 0x82826558
// The bodies below sit on their rndrenderable.h lines from the X360 PDB: the destructor's assert records line 258.
// The constructor's sort flag 0x40 selects RND_RENDERPASS_DEFAULT (see GetRenderPassIndex).
inline TRndRenderable::TRndRenderable() // FUNCTION: SHH 0x10fe9610 // FUNCTION: SHH360 0x82828098
{

	m_pTransformParent = 0;
	m_pParent = 0;
	m_pCommandBuffer = 0;
	m_conditionalRenderID = 0xff;
	m_renderListFlags = 0;
	m_persistentListFlags = 0;
	m_boneGroupID = 0xffffffff;
	m_pReflectionPlane = 0;

	m_synchronizeListState = 0;




	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
	{
		m_stateFlags[iThread] = 0x2000;
		m_sortFlags.m_flags[iThread] = 0x40;


		m_visualHints[iThread].m_threadIndex = iThread;
	}
}

inline void TRndRenderable::VisualHintSanityCheck() // FUNCTION: SHH 0x10fe9c50 // FUNCTION: SHH360 0x82826398
{
	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
	{
		TRndVisualHintQueue& tmpDestQueue = m_visualHints[iThread].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY];

		ASSERTMSG(tmpDestQueue.m_pNext == tmpDestQueue.m_pParent, TErrorString("Why were there temporary visual hints left (thread %d)???", iThread));
	}
}

inline TRndRenderable::~TRndRenderable() // FUNCTION: SHH 0x10fe9b20 // STUB: SHH360 0x828270d0
{
	ASSERTMSG(TRndDeviceManager::CanSafelyDeleteRenderable()||!TRndDisplayManager::IsRendering(), "Cannot delete during rendering!");

	VisualHintSanityCheck();


	TRndTextureProcedureManager::RemoveTextureProcedureList(this, 0);
}



inline void TRndRenderable::SetRenderableType(TRndRenderableType type) { m_type = type; } // FUNCTION: SHH360 0x82826418 ?SetRenderableType@TRndRenderable@@QAAXW4TRndRenderableType@@@Z
inline bool TRndRenderable::IsGroupedRender() const { return (m_stateFlags & 0x100) != 0; } // FUNCTION: SHH360 0x82957a48 ?IsGroupedRender@TRndRenderable@@QBA_NXZ

struct TRndStaticRenderable : public TRndRenderable
{
	friend struct TRndModel; friend struct TRndSortingAgent;
	friend float CalcLODScale(TRndStaticRenderable* pRenderable, const TMatrix4& camMtx, float yProj);
protected:
	TRndSMData m_smFlags;
	TRndPlaneCache m_clipCache;
	TBoundSphere m_boundSphere[RND_THREAD_BUFFER_COUNT];
	TBoundBox m_boundBox[RND_THREAD_BUFFER_COUNT];
	unsigned int m_lodBitField;
	float m_lodScale;
	float m_lodBlendAmount; friend struct TRndGeometry; friend struct TRndMeshDynamic; friend struct TRndRadianceAgent;
	friend struct TRndPortalHull; friend struct TRndPortalAgent; friend struct TRndKDTreeAgent; friend struct TRndSector; friend struct TRndWorld; friend struct TParticleSynthSlayerInterface;
public:
	TRndStaticRenderable();
	virtual void CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale);
	virtual void ClearSceneManagementFlags();
	virtual const TRndSMData* GetLightReceiverExclusionFlags();
	virtual const TRndSMData* GetShadowCasterExclusionFlags();
protected:
	void InitBoundSphereAndBoundBox(const TBoundSphere& sphere, const TBoundBox& box);

public:
	// Name inferred from ClearSceneManagementFlags.
	const TRndSMData& GetSceneManagementFlags() const { return m_smFlags; }
	RND_FORCEINLINE void GetBoundSphere(TBoundSphere& bound) const { bound = m_boundSphere[RndThreadIndex()]; }
	const TBoundSphere* GetBoundSphere() const { return &m_boundSphere[RndThreadIndex()]; }
	RND_FORCEINLINE void GetBoundBox(TBoundBox& bound) const { bound = m_boundBox[RndThreadIndex()]; }
	RND_FORCEINLINE void SetBoundSphere(const TBoundSphere& bound) { const unsigned int threadIdx = RndThreadIndex(); m_boundSphere[threadIdx] = bound; m_stateFlags[threadIdx] += 0x400000; AddStateFlag(0x80, RndThreadIndex()); } // FUNCTION: SHH 0x10bf9780 // FUNCTION: SHH360 0x82827668
	RND_FORCEINLINE void SetBoundBox(const TBoundBox& bound) { const unsigned int threadIdx = RndThreadIndex(); m_boundBox[threadIdx] = bound; m_stateFlags[threadIdx] += 0x400000; AddStateFlag(0x80, RndThreadIndex()); } // FUNCTION: SHH360 0x82853858
};

inline void TRndStaticRenderable::ClearSceneManagementFlags() // FUNCTION: SHH 0x10fe9110 // FUNCTION: SHH360 0x82828738
{
	m_smFlags.SetBits(0);
}

// State flag 0x80 is set for every static renderable; its name is not recorded.
inline TRndStaticRenderable::TRndStaticRenderable() // FUNCTION: SHH 0x10fe93b0 // FUNCTION: SHH360 0x828285f0
{
	m_smFlags = 0;
	m_lodBitField = 0xffffffff;
	m_lodScale = 1.0f;
	m_lodBlendAmount = 0.0f;

	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
		m_stateFlags[iThread] += 0x80;
}

struct TRndSectorList
{
	unsigned int m_mask[2];
	TRndSectorList() { m_mask[0] = 0xffffffff; m_mask[1] = 0xffffffff; }
	void operator+=(unsigned int secId);
	void Clear() { m_mask[0] = 0xffffffff; m_mask[1] = 0xffffffff; } // FUNCTION: SHH360 0x8291bb38 ?Clear@TRndSectorList@@QAAXXZ
	unsigned int GetIndex(const unsigned int secIdx);
	bool IsValid() { return m_mask[0] != 0xffffffff; } // FUNCTION: SHH360 0x82934218 ?IsValid@TRndSectorList@@QAA_NXZ
};

inline unsigned int TRndSectorList::GetIndex(const unsigned int secIdx) // FUNCTION: SHH360 0x828aff70 ?GetIndex@TRndSectorList@@QAAII@Z
{
	unsigned int dwordIdx = secIdx >> 2;
	unsigned int byteIdx = secIdx % 4;
	return (m_mask[dwordIdx] >> (byteIdx << 3)) & 0xFF;
}

struct TRndBoneData;
struct TRndBlendShapeData;
struct TRndBlendShapeData
{
	unsigned int m_numBlendShapes;
	char** m_pBlendShapeNames;
private: friend struct TRndModel; friend struct TRndDynamicRenderable;
#ifdef _XBOX
	friend struct TRndMeshRef; friend struct TRndGeometry;
#endif
	float* m_pBlendShapeWeights[RND_THREAD_BUFFER_COUNT]; // The PC renderer has one render thread.
public: float* GetBlendShapeWeights() const { return m_pBlendShapeWeights[RndThreadIndex()]; } };
struct TRndPSDData;
struct TRndDynamicRenderable : public TRndStaticRenderable
{
protected:
	TBoundSphere m_templateBoundSphere;
	void SetTemplateBoundSphere(const TBoundSphere& bound) { m_templateBoundSphere = bound; } // FUNCTION: SHH360 0x82866870 ?SetTemplateBoundSphere@TRndDynamicRenderable@@IAAXABUTBoundSphere@@@Z
public:
	TRndBoneData* m_pBoneData;
	TRndBlendShapeData* m_pBlendShapeData;
	TRndPSDData* m_pPSDData;
	TRndSectorList m_currentSectors;
	TMatrix4 m_worldTransform[RND_THREAD_BUFFER_COUNT];
	TRndBoneData* GetBoneData() const { return m_pBoneData; }
	TRndDynamicRenderable();
	void SetWorldTransform(const TMatrix4& matrix, const TVector& scale);
	void SetUpMatrix() const;
	RND_FORCEINLINE TMatrix4& GetWorldTransform() { return m_worldTransform[RndThreadIndex()]; }
	const TMatrix4& GetWorldTransform() const { return m_worldTransform[RndThreadIndex()]; } TRndVisualHintP_AddLight* GetRadianceHint(); const TBoundSphere& GetTemplateBoundSphere() const { return m_templateBoundSphere; } TMatrix4* GetBoneMatrices() const; float* GetBlendShapeWeights();
};
// State flags 0x8, 0x10 and 0x1000000 are set for every dynamic renderable; their names are not recorded.

inline TRndDynamicRenderable::TRndDynamicRenderable() // FUNCTION: SHH 0x10fe9180 // FUNCTION: SHH360 0x828287b0
{
	m_pBoneData = 0;
	m_pBlendShapeData = 0;
	m_pPSDData = 0;

	m_pTransformParent = this;

	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
	{
		m_worldTransform[iThread].Identity();
		m_stateFlags.m_flags[iThread] += 0x8;
		m_stateFlags.m_flags[iThread] += 0x10;
		m_stateFlags.m_flags[iThread] += 0x1000000;
	}
}

// The pass is stored as one bit in the renderable's sort flags.
RND_FORCEINLINE ERndRenderPass TRndRenderable::GetRenderPassIndex() // FUNCTION: SHH 0x1113f450 // FUNCTION: SHH360 0x829574a8
{
	enum { RENDER_PASS_MASK = 0x3c0, RENDER_PASS_SHIFT = 6 };
#ifdef _XBOX
	unsigned int passFlags = m_sortFlags[RndOutBufferIndex] & RENDER_PASS_MASK;
#else
	unsigned int passFlags = m_sortFlags[RndThreadIndex()] & RENDER_PASS_MASK;
#endif
	passFlags >>= RENDER_PASS_SHIFT;

	unsigned int renderPass = 0;
	if (!(passFlags & 0xf))
	{
		renderPass = 4;
		passFlags >>= 4;
	}
	if (!(passFlags & 3))
	{
		renderPass += 2;
		passFlags >>= 2;
	}
	if (!(passFlags & 1))
	{
		++renderPass;
	}

	return static_cast<ERndRenderPass>(renderPass);
}

// The opaque flag's value is inferred from the overdraw tint, which shows opaque and blended renderables apart.
RND_FORCEINLINE bool TRndRenderable::IsOpaque() // FUNCTION: SHH360 0x82899430 ?IsOpaque@TRndRenderable@@QAA_NXZ
{
	enum { OPAQUE_RENDERABLE = 0x10000000 };
	return (m_stateFlags & OPAQUE_RENDERABLE) != 0;
}

RND_FORCEINLINE bool TRndRenderable::IsZPrePassable() // FUNCTION: SHH360 0x82899490 ?IsZPrePassable@TRndRenderable@@QAA_NXZ
{
	enum { NO_Z_PREPASS = 0x20000000 };
	return (m_stateFlags & NO_Z_PREPASS) == 0;
}

// The base implementations of the renderable virtuals; X360 rndrenderable.h defines them in the class
// (lines 218-586). Retail emits them with the vtables in rndParticleSynthImplement.obj.
inline void TRndRenderable::Render() {} // FUNCTION: SHH 0x10fe9380 // FUNCTION: SHH360 0x828271e8

inline void TRndRenderable::MapUnloadCleanup() // FUNCTION: SHH 0x10fe8d50 // FUNCTION: SHH360 0x828271f0
{
	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
		m_visualHints[iThread].OnMapUnload();
}

inline void TRndRenderable::PrepareRender() {} // FUNCTION: SHH 0x10fe9390 // FUNCTION: SHH360 0x82827240

inline void TRndRenderable::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // FUNCTION: SHH 0x10fe8da0 // FUNCTION: SHH360 0x828281d8
{
	enum { HAS_VISUAL_HINTS = 0x200000 };
	m_visualHints[RndThreadIndex()].Add(pHint);
	m_stateFlags += HAS_VISUAL_HINTS;
}

inline void TRndRenderable::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // FUNCTION: SHH 0x10fe8df0 // FUNCTION: SHH360 0x82827248
{
	m_visualHints[RndThreadIndex()].Remove(hintType);
}

inline const TRndBlendShapeMapper* TRndRenderable::GetBlendShapeMapper() const { return 0; } // FUNCTION: SHH 0x10fe8f10 // FUNCTION: SHH360 0x82827350
#ifdef _XBOX
inline void TRndRenderable::MergeFlags() // FUNCTION: SHH360 0x82827468 ?MergeFlags@TRndRenderable@@QAAXXZ
{
	m_sortFlags.Merge();
	m_stateFlags.Merge();
}
#endif
inline void TRndRenderable::SynchronizeForMultiThreading() // FUNCTION: SHH 0x10fe93a0 // FUNCTION: SHH360 0x82828268
{
#ifdef _XBOX
	m_synchronizeListState = 0;
	MergeFlags();
	PatchReflectionPlanePointer();
	m_visualHints[1].SynchronizeForMultiThreading(m_visualHints[0]);
#endif
}
inline void TRndRenderable::SetReflectionPlane(TRndReflectionPlane* plane) { m_pReflectionPlane = plane; } // FUNCTION: SHH 0x10fe8f20 // FUNCTION: SHH360 0x82827358
inline void TRndRenderable::AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex) // FUNCTION: SHH 0x10fe8f40 // FUNCTION: SHH360 0x828274f8
{
	m_stateFlags[threadIndex] -= removeFlag;
	m_stateFlags[threadIndex] += addFlag;
}
inline void TRndRenderable::AddStateFlag(unsigned int flag, const unsigned int threadIndex) { m_stateFlags[threadIndex] += flag; } // FUNCTION: SHH 0x10fe8fa0 // FUNCTION: SHH360 0x82827560
inline void TRndRenderable::RemoveStateFlag(unsigned int flag, const unsigned int threadIndex) { m_stateFlags[threadIndex] -= flag; } // FUNCTION: SHH 0x10fe8fe0 // FUNCTION: SHH360 0x82827598
// Flag names come from the X360 helper names; the flag values from the PC constructors that call them.
RND_FORCEINLINE void TRndRenderable::ClearCalcRadianceAndLightingFlag() { RemoveStateFlag(0x10, RndThreadIndex()); } // FUNCTION: SHH360 0x82826428
RND_FORCEINLINE void TRndRenderable::SetDisableRadianceGridFlag() { AddStateFlag(0x20, RndThreadIndex()); } // FUNCTION: SHH360 0x82826470
RND_FORCEINLINE void TRndRenderable::SetAsParticle() { AddAndRemoveStateFlag(0x40000000, 0x83c000, RndThreadIndex()); } // FUNCTION: SHH360 0x8282cb30
RND_FORCEINLINE void TRndRenderable::MakeSectorable() { AddStateFlag(0x1000000, RndThreadIndex()); } // FUNCTION: SHH360 0x828265a0
// The render pass is one bit of RENDER_PASS_MASK in the sort flags (see GetRenderPassIndex).
RND_FORCEINLINE void TRndRenderable::SetRenderPassHint_Particles() // FUNCTION: SHH360 0x82828490
{
	m_sortFlags -= 0x3c0;
	m_sortFlags += 0x80;
}
RND_FORCEINLINE void TRndRenderable::SetRenderPassHint_PostBackBufferBlur() // FUNCTION: SHH360 0x82828540
{
	m_sortFlags -= 0x3c0;
	m_sortFlags += 0x200;
}
inline void TRndRenderable::SetVisibilityForNormalCameras(bool bIsVisible) {} // FUNCTION: SHH 0x10fe9020 // FUNCTION: SHH360 0x82827360
inline void TRndRenderable::SetVisibilityForReflectionCameras(bool bIsVisible) {} // FUNCTION: SHH 0x10fe9030 // FUNCTION: SHH360 0x82827368
inline void TRndRenderable::Record() {} // FUNCTION: SHH 0x10fe9040 // FUNCTION: SHH360 0x82827370
// Visibility (0x1) and reflection visibility (0x2) are set again every frame.
inline void TRndRenderable::ClearTemporaryFlags() { ClearFlags(0, 0x3); } // FUNCTION: SHH 0x10fe9050 // FUNCTION: SHH360 0x828283f0
RND_FORCEINLINE void TRndRenderable::SetAsCharacter() { AddAndRemoveStateFlag(0x4000, 0x18000, RndThreadIndex()); } // FUNCTION: SHH 0x10fe90b0 // FUNCTION: SHH360 0x82827378
inline bool TRndRenderable::IsCurrentlyVisibleToCamera() const { return true; } // FUNCTION: SHH 0x10fe90e0 // FUNCTION: SHH360 0x828273c8
inline void TRndRenderable::MarkForDeletion() {} // FUNCTION: SHH 0x10fe90f0 // FUNCTION: SHH360 0x828273d0
inline void TRndStaticRenderable::CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale) {} // FUNCTION: SHH 0x10fe9100 // FUNCTION: SHH360 0x82828730
inline const TRndSMData* TRndStaticRenderable::GetLightReceiverExclusionFlags() { return 0; } // FUNCTION: SHH 0x10fe9160 // FUNCTION: SHH360 0x82828750
inline const TRndSMData* TRndStaticRenderable::GetShadowCasterExclusionFlags() { return 0; } // FUNCTION: SHH 0x10fe9170 // FUNCTION: SHH360 0x82828758
#ifdef _XBOX
RND_FORCEINLINE void TRndRenderable::SetDisableBlendShapeFade() { AddStateFlag(0x40, RndThreadIndex()); } // FUNCTION: SHH360 0x8240b3d8
RND_FORCEINLINE void TRndRenderable::ClearDisableBlendShapeFade() { RemoveStateFlag(0x40, RndThreadIndex()); } // FUNCTION: SHH360 0x8240b420
inline void TRndRenderable::VisualHint_SetDisableBlendShapeFade(bool disable)
{
	if (disable) SetDisableBlendShapeFade();
	else ClearDisableBlendShapeFade();
}
#else
inline void TRndRenderable::VisualHint_SetDisableBlendShapeFade(bool disable) { if (disable) AddStateFlag(0x40, RndThreadIndex()); else RemoveStateFlag(0x40, RndThreadIndex()); }
#endif
RND_FORCEINLINE void TRndRenderable::SetOpacityStateFlag(const float opacity, const unsigned int threadIndex)
{
	unsigned int transparentFlag = (opacity < 1.0) ? 1 : 0;
	unsigned int invisibleFlag = (opacity < 0.01f) ? 2 : 0;
	m_stateFlags[threadIndex] -= 3;
	m_stateFlags[threadIndex] += transparentFlag | invisibleFlag | 0x200000;
}
#include "../VisualHints/RndVisualHint_Tint.h"
inline void TRndRenderable::VisualHint_Tint(const float opacity, const TRGB& tintCol, const TRGB& addCol, const bool bApplyAsAmbient)
{
	const unsigned int threadIndex = RndThreadIndex();
	SetOpacityStateFlag(opacity, threadIndex);
	m_visualHints[threadIndex].Add(new TRndVisualHint_Tint(opacity, tintCol, addCol, bApplyAsAmbient));
}
#include "../VisualHints/RndVisualHint_UVMod.h"
inline void TRndRenderable::VisualHint_Tint(const float opacity, const TRGBA& tintCol, const TRGBA& addCol, const bool bApplyAsAmbient)
{
	const unsigned int threadIndex = RndThreadIndex();
	SetOpacityStateFlag(opacity, threadIndex);
	m_visualHints[threadIndex].Add(new TRndVisualHint_Tint(opacity, tintCol, addCol, bApplyAsAmbient));
}
inline void TRndRenderable::VisualHint_UVMod(const TMatrix3& mtx, unsigned int channel, const TResource<TRndMaterial>& pMaterial)
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHint_UVMod(mtx, channel));
}
inline void TRndRenderable::VisualHint_UVMod(const TVector2& bias, unsigned int channel, const TResource<TRndMaterial>& pMaterial)
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHint_UVMod(bias, channel));
}
RND_FORCEINLINE void TRndRenderable::SetParent(const TRndStaticRenderable* pParent)
{
	m_pParent = pParent;
	for (int i = 0; i < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; ++i)
		m_visualHints[i].SetParent(&pParent->m_visualHints[i]);
}
RND_FORCEINLINE void TRndRenderable::ClearSkinningFlags()
{
	unsigned int flags = 0x1000;
	if (!(m_stateFlags & 0x1800))
		flags |= 0x4000000;
	if (!(m_stateFlags & 0xc00))
		flags |= 0x200;
	RemoveStateFlag(flags, RndThreadIndex());
}
RND_FORCEINLINE void TRndRenderable::CopyFlags(const TRndRenderable* pTemplate) // FUNCTION: SHH360 0x82868b70
{
	m_stateFlags.m_flags[RndThreadIndex()] = pTemplate->m_stateFlags & ~0x3;
	m_sortFlags.m_flags[RndThreadIndex()] = pTemplate->m_sortFlags & 0xffff;
}
RND_FORCEINLINE void TRndRenderable::CopyAndMergeFlags(const TRndRenderable* pTemplate) // FUNCTION: SHH 0x11059530 // FUNCTION: SHH360 0x8286cc60
{
	for (int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_stateFlags.m_flags[i].m_sumFlags |= (pTemplate->m_stateFlags.m_flags[i].m_sumFlags & ~0x3);
		m_sortFlags.m_flags[i].m_sumFlags |= pTemplate->m_sortFlags.m_flags[i].m_sumFlags;
#ifdef _XBOX
		m_stateFlags.m_flags[i].m_addFlags |= (pTemplate->m_stateFlags.m_flags[i].m_addFlags & ~0x3);
		m_stateFlags.m_flags[i].m_deleteFlags |= (pTemplate->m_stateFlags.m_flags[i].m_deleteFlags & ~0x3);
		m_sortFlags.m_flags[i].m_addFlags |= pTemplate->m_sortFlags.m_flags[i].m_addFlags;
		m_sortFlags.m_flags[i].m_deleteFlags |= pTemplate->m_sortFlags.m_flags[i].m_deleteFlags;
#endif
	}
}
RND_FORCEINLINE void TRndRenderable::SetIsAWeatherBlocker() { AddStateFlag(0x800000, RndThreadIndex()); } // FUNCTION: SHH360 0x82866780
RND_FORCEINLINE void TRndRenderable::EnableFrustumCulling() { AddStateFlag(0x80, RndThreadIndex()); }
RND_FORCEINLINE void TRndStaticRenderable::InitBoundSphereAndBoundBox(const TBoundSphere& sphere, const TBoundBox& box) // FUNCTION: SHH360 0x828667c8 ?InitBoundSphereAndBoundBox@TRndStaticRenderable@@IAAXABUTBoundSphere@@ABUTBoundBox@@@Z
{
	for (int i = 0; i < RND_THREAD_BUFFER_COUNT; ++i)
	{
		m_boundSphere[i] = sphere;
		m_boundBox[i] = box;
	}
}
RND_FORCEINLINE void TRndRenderable::SetGroupedRenderFlag() { AddStateFlag(0x100, RndThreadIndex()); } // FUNCTION: SHH360 0x82873df8
#include "../VisualHints/RndVisualHint_AddLight.h"
inline bool TRndRenderable::IsRequiringRadianceAndLightingCalc() const { return (m_stateFlags & 0x10) != 0; } // FUNCTION: SHH360 0x82943170 ?IsRequiringRadianceAndLightingCalc@TRndRenderable@@QBA_NXZ
inline bool TRndRenderable::IsDisabledRadianceGrid() const { return (m_stateFlags & 0x20) != 0; } // FUNCTION: SHH360 0x829431d0 ?IsDisabledRadianceGrid@TRndRenderable@@QBA_NXZ
inline TRndVisualHintP_AddLight* TRndRenderable::VisualHintPersist_Light(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, const unsigned int numRadianceLights) // FUNCTION: SHH360 0x82942e90 ?VisualHintPersist_Light@TRndRenderable@@QAAPAUTRndVisualHintP_AddLight@@PBUTRndLight@@PAUTRndTexture@@MI@Z
{
	TRndVisualHintP_AddLight* pHint = new TRndVisualHintP_AddLight(pLight, pRadianceTexture, beautyStrength, numRadianceLights);
	m_visualHints[RndThreadIndex()].Add(pHint);
	return pHint;
}
RND_FORCEINLINE TRndVisualHintP_AddLight* TRndDynamicRenderable::GetRadianceHint()
{
	TRndVisualHintQueue& queue = m_visualHints[RndThreadIndex()].GetQueue(RND_VISUALHINTLIFE_PERSISTENT);
	TRndVisualHint* pHint = queue.m_pNext;
	const TRndVisualHint* pParent = queue.m_pParent;
	while (pHint && pHint != pParent)
	{
		if (pHint->GetType() == RND_VISUALHINT_ADDLIGHT)
		{
			TRndVisualHintP_AddLight* pAddLight = static_cast<TRndVisualHintP_AddLight*>(pHint);
			if (!pAddLight->GetLight())
				break;
		}
		pHint = pHint->m_pNext;
	}
	return static_cast<TRndVisualHintP_AddLight*>(pHint);
}
#include "../../../Standard/StdAssert.h"
enum TRndEulerRotOrder
{
	RND_EULER_ROT_XYZ = 0,
	RND_EULER_ROT_YZX = 1,
	RND_EULER_ROT_ZXY = 2,
	RND_EULER_ROT_XZY = 3,
	RND_EULER_ROT_YXZ = 4,
	RND_EULER_ROT_ZYX = 5,
	RND_EULER_ROT_NUMCASES = 6
};

struct TRndBoneData
{
	unsigned short m_numBones;
	char** m_pBoneNames;
	TRndEulerRotOrder* m_pBoneEulerRotOrders;
	// The PC archive loader allocates a single matrix buffer.
	TMatrix4* m_pBoneMatrices[RND_THREAD_BUFFER_COUNT];
	unsigned int m_numBoneGroups;
	unsigned char* m_pBoneGroupIndexCounts;
	unsigned int** m_pBoneGroupIndices;

	void SetMatrix(unsigned int, TMatrix4&);
};














































































































































































#ifdef _XBOX
RND_FORCEINLINE void TRndRenderable::SetCalcRadianceAndLightingFlag() { AddStateFlag(0x10, RndThreadIndex()); } // FUNCTION: SHH360 0x82334c98
RND_FORCEINLINE void TRndRenderable::SetMovingFlag() // FUNCTION: SHH360 0x82334ce0
{
	AddStateFlag(0x8, RndThreadIndex());
	SetCalcRadianceAndLightingFlag();
}
#endif

inline void TRndDynamicRenderable::SetWorldTransform(const TMatrix4& worldTransform, const TVector& vRenderBoundOffset) // FUNCTION: SHH 0x1023bda0 // STUB: SHH360 0x82335398 // Bound sphere transform differs in the order of the multiply-adds.
{
	const unsigned int threadIndex = RndThreadIndex();
	TMatrix4& worldMtx = m_worldTransform[threadIndex];

	if ((worldTransform.rl - worldMtx.rl).LengthSquared() > 0.001f)
	{
#ifdef _XBOX
		SetMovingFlag();
#else
		AddStateFlag(0x8, threadIndex);
		AddStateFlag(0x10, threadIndex);
#endif
	}
	TVector modelScale;
	worldTransform.Get_Matrix3()->RetrieveScale(&modelScale);
	m_boundSphere[threadIndex].m_center = worldTransform * (m_templateBoundSphere.GetCenter() + vRenderBoundOffset);
	m_boundSphere[threadIndex].m_radius = MathMax(MathMax(modelScale.x, modelScale.y), modelScale.z) * m_templateBoundSphere.GetRadius();

	AddStateFlag(0x400000, threadIndex);


	worldMtx = worldTransform;
	ASSERT(worldTransform.ValidNumbers());
}









RND_FORCEINLINE TMatrix4* TRndDynamicRenderable::GetBoneMatrices() const { ASSERT(m_pBoneData); return m_pBoneData->m_pBoneMatrices[RndThreadIndex()]; }
#include "../VisualHints/RndVisualHint_RainSplash.h"
inline void TRndRenderable::VisualHintPersist_WeatherData(const TVector& gridCenter, const TVector2& offset) // FUNCTION: SHH 0x11184c00 // FUNCTION: SHH360 0x829a1378
{
	m_visualHints[RndThreadIndex()].Add(new TRndVisualHintP_WeatherData(gridCenter, offset));
}


RND_FORCEINLINE float* TRndDynamicRenderable::GetBlendShapeWeights() { ASSERT(m_pBlendShapeData); return m_pBlendShapeData->m_pBlendShapeWeights[RndThreadIndex()]; }
#endif
