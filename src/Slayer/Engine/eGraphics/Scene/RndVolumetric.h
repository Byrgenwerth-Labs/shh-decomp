#ifndef RNDVOLUMETRIC_H
#define RNDVOLUMETRIC_H

#include "RndConvexHull.h"
#include "../Geometry/RndRenderable.h"

enum TRndVolumetricDepthComplexityCalc
{
	RND_VOLUMETRIC_DEPTH_COMPLEXITY_DEFAULT = 0,
	RND_VOLUMETRIC_DEPTH_COMPLEXITY_AUTO_CALCULATE = 1,
	RND_VOLUMETRIC_DEPTH_COMPLEXITY_USER_DEFINED = 2,
};

struct TRndImmGeometry;
struct TArchive;
struct TRndVolumetric : public TRndConvexHull, public TRndDynamicRenderable
{
	virtual void SynchronizeForMultiThreading();
	static void OnMapUnload();
private:
	TRndImmGeometry* m_pIMMGeometry;
	TRndVolumetricDepthComplexityCalc m_depthComplexityCalc;
	unsigned int m_depthComplexity;
	TVector m_shineDirection; // check alignment
	TVector m_color; // check alignment
	TVector m_origin; // check alignment
	float m_attenuationRange;
	float m_attenuationPower;
	float m_densityScale;
	float m_densityPower;
	float m_densityClamp;
	void ConstructIMMGeometry();
	void ConstructBoundingPrimitives();
public:
	TRndVolumetric();
	virtual ~TRndVolumetric();
	virtual void Render();
	virtual void PrepareRender();
	void LoadFromArchive(TArchive& archive);
	void SetColor(const TVector&);
	void SetColor(float, float, float);
	const TVector& GetColor() const { return m_color; } // FUNCTION: SHH360 0x8295d288 ?GetColor@TRndVolumetric@@QBAABUTVector@@XZ
	void SetOrigin(const TVector&);
	void SetOrigin(float, float, float);
	const TVector& GetOrigin() const { return m_origin; } // FUNCTION: SHH360 0x8295d290 ?GetOrigin@TRndVolumetric@@QBAABUTVector@@XZ
	void SetAttenuationRange(float);
	float GetAttenuationRange() const { return m_attenuationRange; } // FUNCTION: SHH360 0x8295d298 ?GetAttenuationRange@TRndVolumetric@@QBAMXZ
	void SetAttenuationPower(float);
	float GetAttenuationPower() const { return m_attenuationPower; } // FUNCTION: SHH360 0x8295d2a0 ?GetAttenuationPower@TRndVolumetric@@QBAMXZ
	void SetDensityScale(float);
	float GetDensityScale() const { return m_densityScale; } // FUNCTION: SHH360 0x8295d2a8 ?GetDensityScale@TRndVolumetric@@QBAMXZ
	void SetDensityPower(float);
	float GetDensityPower() const { return m_densityPower; } // FUNCTION: SHH360 0x8295d2b0 ?GetDensityPower@TRndVolumetric@@QBAMXZ
	void SetDensityClamp(float);
	float GetDensityClamp() const { return m_densityClamp; } // FUNCTION: SHH360 0x8295d2b8 ?GetDensityClamp@TRndVolumetric@@QBAMXZ
	unsigned int GetDepthComplexity() const { return m_depthComplexity; } // FUNCTION: SHH360 0x8295d2c0 ?GetDepthComplexity@TRndVolumetric@@QBAIXZ
	const TVector& GetShineDirection() const { return m_shineDirection; } // FUNCTION: SHH360 0x8295d2c8 ?GetShineDirection@TRndVolumetric@@QBAABUTVector@@XZ
	void Construct();
};

#endif
