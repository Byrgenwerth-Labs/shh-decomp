#ifndef RNDPARTICLEGEOM_H
#define RNDPARTICLEGEOM_H
#include "../RndAccess.h"
#include "RndIMM.h"
#include "RndParticleInstAttr.h"
#include "../RndColor.h"
#include "../../../Standard/StdDynArray.h"

struct TRndParticleGeom : public TRndImmGeometry
{
private:
	unsigned short m_FrameCount;
	unsigned char m_FrameCountAcross;
	unsigned char m_FrameCountDown;
	float m_fadeMult;
	float m_brightness;
	float m_refractionScale;
	TVector m_spinOffset;
	TResource<TRndTexture> m_pTexture;
	TResource<TRndTexture> m_pNormalMap;
	TResource<TRndTexture> m_pDensityMap;
public:
	TRndColor m_diffuseMultiplier;
	TRndColor m_specularMultiplier;
	float m_specularPower;
	bool m_bAffectedByLights;
	bool m_bLocalLightIsSunlight;
	float m_normalMapScale;
	float m_parallaxScale;
	float m_sortBias;
	unsigned char m_sortingGroup;
	TRndParticleInstanceAttributes m_instanceAttributes;
	TRndParticleGeom(bool bIsLit, bool bAllocFromPool);
	virtual ~TRndParticleGeom() {}
	static void operator delete(void* p);
	static void operator delete(void*, const char*, int);
	static void operator delete[](void*);
	static void operator delete[](void*, const char*, int);
	virtual void SynchronizeForMultiThreading();
	static void Init(unsigned int particleBudget);
	static void ShutDown();
	static void OnMapUnload();
	static TRndParticleGeom* Create(TResource<TRndMaterial>& pMaterial, bool bIsLit, bool bAllocFromPool);
	virtual void MarkForDeletion();
	void SetFrameCount(unsigned int FrameCount);
	unsigned int GetFrameCount();
	void SetFrameCountAcross(unsigned int FrameCountAcross);
	unsigned int GetFrameCountAcross();
	void SetFrameCountDown(unsigned int FrameCountDown);
	unsigned int GetFrameCountDown();
	void SetFadeMult(float fadeMult);
	float GetFadeMult() const;
	void SetTexture(TResource<TRndTexture>& pTex);
	TResource<TRndTexture>& GetTexture();
	void SetNormalMap(TResource<TRndTexture>& pTex);
	TResource<TRndTexture>& GetNormalMap();
	void SetDensityMap(TResource<TRndTexture>& pTex);
	TResource<TRndTexture>& GetDensityMap();
	void SetBrightness(const float brightness) { m_brightness = brightness; } // FUNCTION: SHH360 0x829a1450 ?SetBrightness@TRndParticleGeom@@QAAXM@Z
	float GetBrightness();
	void SetRefractionScale(const float scale);
	float GetRefractionScale();
	void SetParticleCount(const unsigned int num) { GetStream(IMMSTREAM_CONTROL).SetElementCount(num); } // rndparticlegeom.h:98 // FUNCTION: SHH360 0x826a5538
#ifdef _XBOX
	__forceinline unsigned int GetParticleCount() { return GetStream(IMMSTREAM_CONTROL).GetElementCount(); } // FUNCTION: SHH360 0x82836e28
#else
	unsigned int GetParticleCount();
#endif
	void SetSpinOffset(const TVector& offset);
	TVector& GetSpinOffset();
	void* LockRawData(const unsigned int);
	void UnlockRawData();
	void SetDiffuseMultiplier(const TRndColor& col);
	void SetSpecularMultiplier(const TRndColor& col);
	void SetNormalMapScale(const float);
	void SetParallaxScale(const float);
	void SetSpecularPower(const float pwr);
};

// The particle synth copies its render attributes into the geometry through these (X360 rndparticlegeom.h:71-111).
inline void TRndParticleGeom::SetFrameCount(unsigned int FrameCount) { m_FrameCount = static_cast<unsigned short>(FrameCount); } // FUNCTION: SHH360 0x828266c0 ?SetFrameCount@TRndParticleGeom@@QAAXI@Z
inline void TRndParticleGeom::SetFrameCountAcross(unsigned int FrameCountAcross) { m_FrameCountAcross = static_cast<unsigned char>(FrameCountAcross); } // FUNCTION: SHH360 0x828266c8 ?SetFrameCountAcross@TRndParticleGeom@@QAAXI@Z
inline void TRndParticleGeom::SetFrameCountDown(unsigned int FrameCountDown) { m_FrameCountDown = static_cast<unsigned char>(FrameCountDown); } // FUNCTION: SHH360 0x828266d0 ?SetFrameCountDown@TRndParticleGeom@@QAAXI@Z
inline void TRndParticleGeom::SetFadeMult(float fadeMult) { m_fadeMult = fadeMult; } // FUNCTION: SHH360 0x828266d8 ?SetFadeMult@TRndParticleGeom@@QAAXM@Z
inline void TRndParticleGeom::SetTexture(TResource<TRndTexture>& pTex) { m_pTexture = pTex; } // FUNCTION: SHH360 0x828266e0 ?SetTexture@TRndParticleGeom@@QAAXAAU?$TResource@UTRndTexture@@@@@Z
inline void TRndParticleGeom::SetNormalMap(TResource<TRndTexture>& pTex) { m_pNormalMap = pTex; } // FUNCTION: SHH360 0x828266f0 ?SetNormalMap@TRndParticleGeom@@QAAXAAU?$TResource@UTRndTexture@@@@@Z
inline void TRndParticleGeom::SetDensityMap(TResource<TRndTexture>& pTex) { m_pDensityMap = pTex; } // FUNCTION: SHH360 0x82826700 ?SetDensityMap@TRndParticleGeom@@QAAXAAU?$TResource@UTRndTexture@@@@@Z
inline void TRndParticleGeom::SetRefractionScale(const float scale) { m_refractionScale = scale; } // FUNCTION: SHH360 0x82826710 ?SetRefractionScale@TRndParticleGeom@@QAAXM@Z
inline void TRndParticleGeom::SetSpinOffset(const TVector& offset) { m_spinOffset = offset; } // FUNCTION: SHH360 0x82826718 ?SetSpinOffset@TRndParticleGeom@@QAAXABUTVector@@@Z
inline void TRndParticleGeom::SetDiffuseMultiplier(const TRndColor& col) { m_diffuseMultiplier = col; } // FUNCTION: SHH360 0x82826730 ?SetDiffuseMultiplier@TRndParticleGeom@@QAAXABUTRndColor@@@Z
inline void TRndParticleGeom::SetSpecularMultiplier(const TRndColor& col) { m_specularMultiplier = col; } // FUNCTION: SHH360 0x82826748 ?SetSpecularMultiplier@TRndParticleGeom@@QAAXABUTRndColor@@@Z
inline void TRndParticleGeom::SetSpecularPower(const float pwr) { m_specularPower = pwr; } // FUNCTION: SHH360 0x82826760 ?SetSpecularPower@TRndParticleGeom@@QAAXM@Z
inline unsigned int TRndParticleGeom::GetFrameCountAcross() { return m_FrameCountAcross; } // FUNCTION: SHH360 0x828ec9c8 ?GetFrameCountAcross@TRndParticleGeom@@QAAIXZ
inline unsigned int TRndParticleGeom::GetFrameCountDown() { return m_FrameCountDown; } // FUNCTION: SHH360 0x828ec9d0 ?GetFrameCountDown@TRndParticleGeom@@QAAIXZ
inline float TRndParticleGeom::GetFadeMult() const { return (m_fadeMult); } // FUNCTION: SHH360 0x828ec9d8 ?GetFadeMult@TRndParticleGeom@@QBAMXZ
inline float TRndParticleGeom::GetBrightness() { return m_brightness; } // FUNCTION: SHH360 0x828ec9f8 ?GetBrightness@TRndParticleGeom@@QAAMXZ
inline float TRndParticleGeom::GetRefractionScale() { return m_refractionScale; } // FUNCTION: SHH360 0x828eca00 ?GetRefractionScale@TRndParticleGeom@@QAAMXZ
inline TResource<TRndTexture>& TRndParticleGeom::GetTexture() { return m_pTexture; } // FUNCTION: SHH360 0x828ec9e0 ?GetTexture@TRndParticleGeom@@QAAAAU?$TResource@UTRndTexture@@@@XZ
inline TResource<TRndTexture>& TRndParticleGeom::GetNormalMap() { return m_pNormalMap; } // FUNCTION: SHH360 0x828ec9e8 ?GetNormalMap@TRndParticleGeom@@QAAAAU?$TResource@UTRndTexture@@@@XZ
inline TResource<TRndTexture>& TRndParticleGeom::GetDensityMap() { return m_pDensityMap; } // FUNCTION: SHH360 0x828ec9f0 ?GetDensityMap@TRndParticleGeom@@QAAAAU?$TResource@UTRndTexture@@@@XZ
inline TVector& TRndParticleGeom::GetSpinOffset() { return m_spinOffset; } // FUNCTION: SHH360 0x828eca08 ?GetSpinOffset@TRndParticleGeom@@QAAAAUTVector@@XZ

struct TRndParticleGroup : public TRndDynamicRenderable
{
	virtual void Render();
	virtual void PrepareRender();
	virtual ~TRndParticleGroup();
	TArray<TRndParticleGeom *> m_particle[RND_THREAD_BUFFER_COUNT];
	virtual void SynchronizeForMultiThreading();
	TRndParticleGroup();
	void SetLength(unsigned int length);
#ifdef _XBOX
	unsigned int GetNumParticles() { return m_particle[RndThreadIndex()].Length(); }
#else
	unsigned int GetNumParticles() { return m_particle[0].Length(); }
#endif
	void Clear();
	virtual void MarkForDeletion();
	void AddToRenderList(const int renderList);
	void AddToGroup(TRndParticleGeom* pGeom, unsigned short renderList);
};

inline TRndParticleGroup::TRndParticleGroup() // FUNCTION: SHH 0x10ff6e20 // FUNCTION: SHH360 0x82831890
{
	m_type = RND_RENDERABLE_PARTICLEGROUP;
	ClearCalcRadianceAndLightingFlag();
	SetDisableRadianceGridFlag();
	DisableFrustumCulling();
	DisableSectorable();
	SetAsParticle();
}

inline void TRndParticleGroup::Render() {} // FUNCTION: SHH 0x10ff6f40 // FUNCTION: SHH360 0x828319f8
inline void TRndParticleGroup::PrepareRender() {} // FUNCTION: SHH 0x10ff6f50 // FUNCTION: SHH360 0x82831a00
inline TRndParticleGroup::~TRndParticleGroup() {} // FUNCTION: SHH360 0x82831a08

inline void TRndParticleGroup::SetLength(unsigned int length) // FUNCTION: SHH 0x10ff7000 // FUNCTION: SHH360 0x82832840
{
	for (int i = 0; i < static_cast<int>(sizeof(m_particle) / sizeof(m_particle[0])); ++i)
		m_particle[i].SetAllocLength(length);
}

inline void TRndParticleGeom::operator delete(void* p) // FUNCTION: SHH 0x1105b700 // FUNCTION: SHH360 0x828744d8
{
	Mem_Free(p);
}

#endif
