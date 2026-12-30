#ifndef RNDLIGHT_H
#define RNDLIGHT_H

#include "../RndColor.h"
#include "../RndAccess.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMathVector.h"
#include "RndCamera.hpp"
#include "../system/RndShadowMapResource.h"
#include "../../../StdGlobal/StdGlobalResource.h"

enum TRndLightType
{
	RND_LIGHT_OMNI = 0,
	RND_LIGHT_SPOT = 1,
	RND_LIGHT_PARALLEL = 2,
	RND_LIGHT_NUMTYPES = 3
};

enum TRndLightTechnique
{
	RND_LIGHT_TECHNIQUE_PERVERTEX = 0,
	RND_LIGHT_TECHNIQUE_PERPIXEL = 1,
	RND_LIGHT_TECHNIQUE_PROJECTOR = 2
};

enum TRndLightTransformabilityType
{
	RND_LIGHT_TRANFORMABILITY_STATIC = 0,
	RND_LIGHT_TRANFORMABILITY_ROTATABLE = 1,
	RND_LIGHT_TRANFORMABILITY_TRANSLATABLE = 2
};

enum TRndLightAffectsSectorType
{
	RND_LIGHT_AFFECTSSECTOR_AUTOMATIC = 0,
	RND_LIGHT_AFFECTSSECTOR_ONLY_PARENT = 1,
	RND_LIGHT_AFFECTSSECTOR_ALL = 2
};

enum TRndLightAttenuationType
{
	RND_LIGHT_ATTENUATION_NONE = 0,
	RND_LIGHT_ATTENUATION_LINEAR = 1,
	RND_LIGHT_ATTENUATION_EXPONENTIAL = 2,
	RND_LIGHT_ATTENUATION_NUMTYPES = 3
};

enum TRndLightColorSourceType
{
	RND_LIGHT_COLORSOURCE_NONE = 0,
	RND_LIGHT_COLORSOURCE_MATERIAL = 1,
	RND_LIGHT_COLORSOURCE_TEXTURE = 2
};

enum
{
	RND_LIGHT_FLAG_AFFECTSSTATIC = 0x2,
	RND_LIGHT_FLAG_AFFECTSCHARACTERS = 0x4,
	RND_LIGHT_FLAG_AFFECTSPROPS = 0x8,
	RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC = 0x10,
	RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC = 0x20,
	RND_LIGHT_FLAG_SUNLIGHT = 0x80,
	RND_LIGHT_FLAG_LIGHTMAPPED = 0x100,
	RND_LIGHT_FLAG_AFFECTS_SUBSURFACE_AND_RIM = 0x200,
	RND_LIGHT_FLAG_AFFECTS_PARTICLES = 0x400,
	RND_LIGHT_FLAG_EXCLUSIVE = 0x4000,
	RND_LIGHT_FLAG_PERSONALIZED = 0x8000,
	RND_LIGHT_FLAG_CLONE = 0x10000, RND_LIGHT_FLAG_FAKE_SUNLIGHT = 0x20000,
	RND_LIGHT_FLAG_FADE_TO_FAKE_SUNLIGHT = 0x40000,
	RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC = 0x00080000,
	RND_LIGHT_FLAG_ACTIVELYSHADOWCASTING = 0x00100000, RND_LIGHT_FLAG_ONDELETELIST = 0x00200000,
	RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH = 0x01000000,
	RND_LIGHT_FLAG_LIMITED_ACCESS = 0x04000000,
	RND_LIGHT_FLAG_SM_UPDATESTATIC = 0x20000000,
	RND_LIGHT_FLAG_SM_UPDATEDYNAMIC = 0x40000000,
	RND_LIGHT_FLAG_SM_VISIBLE = 0x80000000U
};

struct TRndLightFlags
{
	unsigned int GLOBAL : 1;
	unsigned int AFFECTSSTATIC : 1;
	unsigned int AFFECTSCHARACTERS : 1;
	unsigned int AFFECTSPROPS : 1;
	unsigned int SHADOWMAP_CONTAINS_STATIC : 1;
	unsigned int SHADOWMAP_CONTAINS_DYNAMIC : 1;
	unsigned int DISABLETAGGING : 1;
	unsigned int SUNLIGHT : 1;
	unsigned int LIGHTMAPPED : 1;
	unsigned int AFFECTS_SUBSURFACE_AND_RIM : 1;
	unsigned int AFFECTS_PARTICLES : 1;
	unsigned int _UNKNOWN : 3;
	unsigned int EXCLUSIVE : 1;
	unsigned int PERSONALIZED : 1;
	unsigned int CLONE : 1;
	unsigned int FAKE_SUNLIGHT : 1;
	unsigned int FADE_TO_FAKE_SUNLIGHT : 1;
	unsigned int STENCIL_CONTAINS_DYNAMIC : 1;
	unsigned int ACTIVELYSHADOWCASTING : 1;
	unsigned int ONDELETELIST : 1;
	unsigned int DISREGARDLOD : 1;
	unsigned int SUNLIGHT_LOCAL : 1;
	unsigned int SUNLIGHT_ATLASTECH : 1;
	unsigned int LIMIT_ACCESS : 1;
	unsigned int LIMITED_ACCESS : 1;
	unsigned int SUBTRACTIVE : 1;
	unsigned int HIGHESTLOD : 1;
	unsigned int SM_UPDATESTATIC : 1;
	unsigned int SM_UPDATEDYNAMIC : 1;
	unsigned int SM_VISIBLE : 1;
};

struct TRndLightObjectCacheElement
{
	TIDString m_sectorName;
	unsigned short m_modelIndex;
	unsigned short m_meshIndex;
};

struct TRndLightObjectCacheElement;
struct TRndLightObjectCache
{
	unsigned __int64 m_mysProcessStamp;
	TRndLightObjectCacheElement* m_pStaticObjects;
	unsigned int m_numStaticObjects;
	TRndLightObjectCache()
	{
		m_mysProcessStamp = 0;
		m_pStaticObjects = 0;
		m_numStaticObjects = 0;
	}
};

struct TRndRenderable;
struct TRndLight;
struct TRndLightAssociation
{
	TRndRenderable* m_pRenderable;
	TRndLight* m_pLight;
	TRndLightAssociation();
	TRndLightAssociation(TRndRenderable* pRenderable, TRndLight* pLight)
	{
		m_pRenderable = pRenderable;
		m_pLight = pLight;
	}
};

struct TRndTexture;
struct TRndAtlas
{
	TRndTexture* m_pColorTexture;
	TRectangle m_shadowViewport;
	TRectangle m_shadowViewportTexelCorrected;
	TVector4 m_shadowMapToColorMapFactors;
	TVector4 m_shadowMapToWhiteColorMapFactors;
	TRectangle m_colViewport;
	TRectangle m_whiteViewport;
	int m_weight;
	unsigned char m_resolution;
private:
	unsigned char m_previousResolution;
public:
	TRndAtlas()
	{
		m_shadowMapToColorMapFactors = TVector4(0.0f, 0.0f, 1.0f, 1.0f);
		m_shadowMapToWhiteColorMapFactors = TVector4(0.0f, 0.0f, 1.0f, 1.0f);
		m_pColorTexture = 0;
		m_weight = 0;
		m_resolution = 0xff;
		m_previousResolution = 0xff;
	}
	void ScaleAtlasToViewport(const TRectangle& viewport, const TRndAtlas& srcAtlas) { m_whiteViewport.x = srcAtlas.m_whiteViewport.x + viewport.x * srcAtlas.m_whiteViewport.width; m_whiteViewport.y = srcAtlas.m_whiteViewport.y + viewport.y * srcAtlas.m_whiteViewport.height; m_whiteViewport.width = viewport.width * srcAtlas.m_whiteViewport.width; m_whiteViewport.height = viewport.height * srcAtlas.m_whiteViewport.height; m_colViewport.x = srcAtlas.m_colViewport.x + viewport.x * srcAtlas.m_colViewport.width; m_colViewport.y = srcAtlas.m_colViewport.y + viewport.y * srcAtlas.m_colViewport.height; m_colViewport.width = viewport.width * srcAtlas.m_colViewport.width; m_colViewport.height = viewport.height * srcAtlas.m_colViewport.height; }
	bool SetResolution(int res);
	void InvalidateStaticCache() { m_previousResolution = 0xff; } // FUNCTION: SHH360 0x82948440 ?InvalidateStaticCache@TRndAtlas@@QAAXXZ
	void NewFrame() { if (m_weight > -1) m_weight--; m_previousResolution = m_resolution; m_resolution = 0xff; } // FUNCTION: SHH360 0x82934238 ?NewFrame@TRndAtlas@@QAAXXZ
};
struct TRndProjectorLight;
struct TRndProjectorRegisteryLink
{
	unsigned int m_synchronizeFlags;
	TRndProjectorLight** m_ppThis;
	TRndProjectorLight* m_pNext;
	TRndProjectorRegisteryLink()
	{
		m_synchronizeFlags = 0;
		m_ppThis = 0;
		m_pNext = 0;
	}
};
struct TRndProjectorLight;
struct TRndProjectorLightShaderConstants
{
	TVector4 m_shaderAttenuationConstants;
	TVector4 m_shaderShadowAtlasConstants;
	TVector4 m_shaderLightInfo1Constants;
	TVector4 m_shaderLightInfo2Constants;
	TVector4 m_shaderFilterConstants;
	TVector4 m_shaderColPlusBorderScaleConstants;
	TVector4 m_shaderPosPlusDPMinConstants;
	TVector4 m_shaderDirPlusIsSunlightConstants;
	float* m_pShaderAtlasMappingConstants;
	TRndProjectorLight* m_pLight;
	unsigned int m_key;
	TVector4 m_shaderLightShadowAttenuationFactors;
	TRndProjectorLightShaderConstants* m_pNext;
};
struct TRndSceneLinkPairManager;
struct TRndSceneLinkManager; enum TRndSceneLinkType;
struct TRndSector;
struct TRndSceneList;
struct TArchive;
struct TRndRenderable;
struct TRGB;
struct TRndLight
{
private:
	bool _AddToRenderList(unsigned int groupBitVector, bool bPersistent);
protected: friend struct TRndMaterial;
#ifdef _XBOX
	friend struct TRndSceneList;
#endif
	friend struct TRndRenderable; friend struct TRndShadowMapAgent; friend struct TRndPortalAgent; friend struct TRndKDTreeAgent; friend struct TRndDebug; friend struct TRndSector; friend struct TRndRainSplashAgent; friend struct TRndSortingAgent; friend struct TRndWeatherParticleFog; friend void OutputLightStatistics(TRndLight*, TRndSceneLinkType, TRndSceneLinkManager&);
	__declspec(align(16)) TIDString m_name;
	char m_pName[32];
	TRndLightType m_type;
	TRndLightTechnique m_technique;
	bool m_bEnabled[RND_THREAD_BUFFER_COUNT];
	unsigned char m_clipTest;
	union
	{
		TRndLightFlags m_flagsDebug;
		unsigned int m_flags;
	};
	TRndLightTransformabilityType m_transformability;
	TRndLightAffectsSectorType m_affectsSector;
	TRndColor m_color[RND_THREAD_BUFFER_COUNT];
	TRndLightAttenuationType m_attenuationType;
	float m_attenuationPower;
	TRndSceneLinkPairManager* m_pSectorCache;
	TRndSceneLinkManager* m_pStaticCache;
	TRndSceneLinkManager* m_pDynamicNonMoverCache;
	TRndLightObjectCache m_objectCache;
	TRndSector* m_pParentSector;
	TRndSceneList* m_pDynamicObjectsVisible;
	TRndSceneList* m_pStaticObjectsVisible;
public:
	TRndLight();
	virtual ~TRndLight() {}
	virtual unsigned int GetLightID() { return 0; }
	virtual TRndLight* CloneAndSynchronize() { return this; }
	void LoadFromArchive(TArchive& archive);
	static void Init();
	static void DeleteDeferredLights();
	static void SychronizeRenderableAssociation();
	static void Shutdown();
	void SetParentSector(TRndSector* pSector) { m_pParentSector = pSector; } // FUNCTION: SHH360 0x8291e300 ?SetParentSector@TRndLight@@QAAXPAUTRndSector@@@Z
public:
	void SetAffectsFlags(unsigned int affectsFlags) { m_flags &= ~0x60e; m_flags |= (affectsFlags & 0x60e); }
	bool AddToRenderList(unsigned int groupBitVector);
	void AddToRenderable(TRndRenderable* pRenderable);
	void RemoveFromRenderable(TRndRenderable* pRenderable);
	void SetActive(bool active) { m_bEnabled[RndThreadIndex()] = active; }
	bool IsActive() const { return m_bEnabled[RndThreadIndex()]; } bool IsRealTime() const { unsigned int flags = m_flags; if (m_flags & RND_LIGHT_FLAG_LIGHTMAPPED) flags &= ~RND_LIGHT_FLAG_AFFECTSSTATIC; if (flags & (RND_LIGHT_FLAG_AFFECTSSTATIC | RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_AFFECTS_PARTICLES)) return true; return false; }
	RND_FORCEINLINE void SetColor(const TRGB& col) { m_color[RndThreadIndex()] = TRndColorConvert(col); } // rndlight.h:213
	RND_FORCEINLINE const TRndColor& GetColor() const { return m_color[RndThreadIndex()]; }
	TRndLightAttenuationType GetAttenuationType() const { return m_attenuationType; }
	float GetAttenuationPower() const { return m_attenuationPower; }
	void SetName(const char* pName);
	const TIDString& Name() { return m_name; }
	const char* NameAscii();
	virtual void MarkForDeletion() {}
	virtual TRndLightTechnique GetTechnique() = 0;
};
struct TRndVertexLight : public TRndLight, public TRndCameraBase
{
protected:
	TPlane m_farPlane;
	virtual void Update();
	void Constructor(TRndLightType ltype);
public:
	float m_innerAngle;
	float m_cosInnerAngle;
	float m_cosOuterAngle;
	void LoadFromArchive(TArchive& archive);
	virtual void SyncFromRenderer() {} // FUNCTION: SHH 0x110ed270 // FUNCTION: SHH360 0x82913350
	virtual void SyncToRenderer(TRndCameraBase*) {} // FUNCTION: SHH 0x110ed280 // FUNCTION: SHH360 0x82913358
	virtual ~TRndVertexLight() {} // FUNCTION: SHH 0x110ed2e0 // FUNCTION: SHH360 0x82913360
public:
	TRndVertexLight();
	TRndVertexLight(TRndLightType ltype);
	void SetLightType(TRndLightType);
	void SetPosition(const TVector& p);
	void SetDirection(const TVector& p);
	void SetRange(float r); void SetOuter(float r); void SetInner(float r);
	const TVector& GetPosition() { return m_matrix.rl; } const TVector& GetDirection() { return m_matrix.rz; }
	float GetRange() { return GetFarClip(); } float GetOuter() { return GetFOV(); } float GetInner() { return m_innerAngle; }
	virtual TRndLightTechnique GetTechnique() { return RND_LIGHT_TECHNIQUE_PERVERTEX; } // FUNCTION: SHH 0x110ed290 // FUNCTION: SHH360 0x829133c0
};

struct TRndPixelLight : public TRndLight, public TRndCameraBase
{
#ifdef _XBOX // The shader key assertion is at 306 on Xbox and 308 on PC.
	unsigned int GetShaderLightKey() { ASSERT(m_shaderLightKey != 0xFFFFFFFF); return m_shaderLightKey; } // FUNCTION: SHH360 0x82956480 ?GetShaderLightKey@TRndPixelLight@@QAAIXZ
#else
	unsigned int GetShaderLightKey() { ASSERT(m_shaderLightKey != 0xFFFFFFFF); return m_shaderLightKey; }
#endif
protected:
	TPlane m_clipPlanes[6];
	virtual void Update();
	void Constructor(TRndLightType ltype);
public:
	float m_innerAngle;
	float m_cosInnerAngle;
	float m_cosOuterAngle;
	void LoadFromArchive(TArchive& archive);
	virtual void SyncFromRenderer();
	virtual void SyncToRenderer(TRndCameraBase* pOriginalBase);
	void SynchronizeForMultiThreading();
	virtual TRndLight* CloneAndSynchronize();
	virtual ~TRndPixelLight();
	unsigned int m_shaderLightKey;
	TVector4 m_shaderLightInfo1Constants;
	TVector4 m_shaderLightInfo2Constants;
public:
	void InitializeShaderConstants();
public:
	TRndPixelLight();
	TRndPixelLight(TRndLightType ltype);
	void SetLightType(TRndLightType);
	virtual unsigned int GetLightID() { return GetID(); } // FUNCTION: SHH 0x110ed4b0 // FUNCTION: SHH360 0x82915918
	void SetPosition(const TVector& p);
	void SetDirection(const TVector& p);
	RND_FORCEINLINE void SetRange(float r) { SetFarClip(r); }
	void SetOuter(float r);
	void SetInner(float r);
	void SetAttenuationType(TRndLightAttenuationType attenuationType, float power);
	const TVector& GetPosition() { return m_matrix.rl; } // FUNCTION: SHH360 0x8284e550 ?GetPosition@TRndPixelLight@@QAAABUTVector@@XZ
	const TVector& GetDirection() { return m_matrix.rz; } // FUNCTION: SHH360 0x828771f8 ?GetDirection@TRndPixelLight@@QAAABUTVector@@XZ
	float GetRange() { return GetFarClip(); } // FUNCTION: SHH360 0x829124e0 ?GetRange@TRndPixelLight@@QAAMXZ
	float GetOuter() { return GetFOV(); } // FUNCTION: SHH360 0x8299ba60 ?GetOuter@TRndPixelLight@@QAAMXZ
	float GetInner() { return m_innerAngle; } // FUNCTION: SHH360 0x8299ba68 ?GetInner@TRndPixelLight@@QAAMXZ
	virtual void MarkForDeletion();
	virtual TRndLightTechnique GetTechnique() { return RND_LIGHT_TECHNIQUE_PERPIXEL; } // FUNCTION: SHH 0x110ed500 // FUNCTION: SHH360 0x82915960
};


















































































































































struct TRndTexture;
struct TRndProjectorLightShaderConstants;
struct TRndImmGeometry;
struct TRndMaterial;
struct TArchive;
struct TRectangle;
struct TColor;
struct TRndVFX;
struct TVector;
struct TRndConvexHull;
struct TRndImmStreamAPI;
struct TRndCameraBase;
struct TRndProjectorLight : public TRndLight, public TRndCamera
{
private: friend void CalcProjectorLOD(TRndProjectorLight* pProjectorLight);
	friend struct TRndLight; friend struct TRndMaterial; friend struct TRndSortingAgent;
	friend struct TRndShadowMapAgent;
	friend struct TRndPortalAgent;
	friend struct TRndGridProj;
	friend struct TRndSunlightGrid; friend struct TRndRainSplashAgent;
	TResource<TRndTexture> m_pTexture;
	void DefaultConstructor();
	void DefaultDestructor();
	void _SetTexture(TResource<TRndTexture>& pTexture);
#ifdef _XBOX
	void SetShaderConstants(TRndProjectorLightShaderConstants* pShaderConstants, unsigned int bIsStatic);
#else
	void SetShaderConstants(TRndProjectorLightShaderConstants* pShaderConstants, unsigned int bIsStatic, bool bRefresh);
#endif
	TRndLightColorSourceType m_colorSourceType;
	ePlaneClipTest m_visibilityThreshold;
	unsigned char m_updateStaticTick;
	unsigned char m_updateDynamicTick;
	unsigned short m_occlusionQueryId;
	TRndImmGeometry* m_pFrustumGeometry;
	TResource<TRndMaterial> m_pMaterial;
	TRndProjectorLight* m_pSubLight[6];
	TRndShadowMapCache m_shadowMap;
	float m_biasScale;
	TRndAtlas m_atlas;
	unsigned int m_registryThread;
	TRndProjectorRegisteryLink m_registryLink[RND_THREAD_BUFFER_COUNT + 1];
public:
	static unsigned int s_shaderConstantKey;
	static void ClearShaderConstantsList();
private:
	TRndProjectorLightShaderConstants* m_pShaderConstants[2];
public:
	void InitializeShaderConstants();
	void RefreshShaderConstants();
	TRndProjectorLightShaderConstants* GetShaderConstants(bool bIsStatic, float sunStrength);
	void LoadFromArchive(TArchive& archive, bool bSkipTextureLoading);
	TRndProjectorLight(bool bRequiresColorAtlas = true);
public:
	TRndProjectorLight(TRndLightType lightType, TRndLightAttenuationType attnType, bool bShadowmapContainsStatic, bool bShadowmapContainsDynamic, bool bAllowPersonalizeProjector);
private:
	void SetDepthBias(const float bias) { TRndCamera::SetDepthBias(bias); }
	void SetSlopeBias(const float bias) { TRndCamera::SetSlopeBias(bias); }
	void SetCamUsage(unsigned short);
#ifdef _XBOX
RND_PRIVATE:
	void SetViewport(const TRectangle& dimensions) { TRndCamera::SetViewport(dimensions); } // FUNCTION: SHH360 0x82948458 ?SetViewport@TRndProjectorLight@@QAAXABUTRectangle@@@Z
	__forceinline void SetViewport(const int vx, const int vy, const int vwidth, const int vheight) // FUNCTION: SHH360 0x82948460 ?SetViewport@TRndProjectorLight@@QAAXHHHH@Z
	{
		SetViewport(TRectangle((float)vx, (float)vy, (float)vwidth, (float)vheight));
	}
private:
#else
	void SetViewport(const TRectangle& dimensions) { TRndCamera::SetViewport(dimensions); }
	void SetViewport(const int vx, const int vy, const int vwidth, const int vheight);
#endif
	void SetTextureViewport(const TRectangle& dimensions);
	void SetClearFunction(const unsigned char flags, const TColor, const float, const unsigned int);
	void AddVisualFX(TRndVFX*, const eFXPassType);
	void RemoveVisualFX(const TRndVFX*);
	void SetRenderTarget(TRndTexture* pSurface);
	void BuildFrustumBox(const float nearPlane, const float farPlane, TVector* box) { TRndCamera::BuildFrustumBox(nearPlane, farPlane, box); }
	void BuildFrustumBox(TVector*);
public:
	virtual unsigned int GetLightID() { return GetID(); }
	void LockForEdit() { if (m_flags & 0x2000000) { m_usageFlags |= RND_CAMUSAGE_LIMITED_ACCESS; m_flags |= RND_LIGHT_FLAG_LIMITED_ACCESS; } }
	void UnlockForEdit() { if (m_flags & 0x2000000) { m_usageFlags &= ~RND_CAMUSAGE_LIMITED_ACCESS; m_flags &= ~RND_LIGHT_FLAG_LIMITED_ACCESS; } }
	bool GenerateVisibleFrustumGeometry(TRndConvexHull& cameraHull, TRndCamera* pEyeCamera, TRndImmStreamAPI* pVtxStream);
	virtual void SyncFromRenderer();
	virtual void SyncToRenderer(TRndCameraBase* pOriginalBase);
	void SynchronizeForMultiThreading();
	virtual TRndLight* CloneAndSynchronize();
	virtual ~TRndProjectorLight() { ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!"); DefaultDestructor(); } // retail rndlight.h:578-582, the assert on line 581
public:
	virtual void MarkForDeletion();
	void SetLightType(TRndLightType lightType);
	TRndLightType GetLightType();
	void SetShadowmapContainsStatic(bool enable);
	void SetShadowmapContainsDynamic(bool enable);
	void SetAttenuationType(TRndLightAttenuationType attenuationType, float power);
	void SetBiasScale(const float);
	void SetTexture(TResource<TRndTexture>);
	TResource<TRndTexture>& GetTexture() { return m_pTexture; } // FUNCTION: SHH360 0x829484e8 ?GetTexture@TRndProjectorLight@@QAAAAU?$TResource@UTRndTexture@@@@XZ
	static void ResetProjectors();
	virtual TRndLightTechnique GetTechnique() { return RND_LIGHT_TECHNIQUE_PROJECTOR; }
};

#endif
