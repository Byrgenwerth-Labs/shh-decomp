#ifndef RNDVISUALHINT_RAINSPLASH_H
#define RNDVISUALHINT_RAINSPLASH_H

#include "RndVisualHint.h"
#include "../system/RndMemory.h"
#include "../../../Standard/StdMathVector.h"

struct TRndProjectorLight;
struct TRndTexture;

struct TRndVisualHintP_WeatherData : public TRndVisualHint
{
	unsigned int m_blockerFlags;
	TVector m_gridCenter;
	TVector2 m_offset;
	float m_depthToWorldCoefficients[4];
	float m_projToDepthCoefficients[4];
	float m_cameraHeight;
	TRndProjectorLight* m_pProjectorLight;
	TRndTexture* m_pDepthTexture;

	TRndVisualHintP_WeatherData(const TVector& gridCenter, const TVector2& offset)
		: m_cameraHeight(0.0f), m_pProjectorLight(0), m_pDepthTexture(0)
	{
		m_type = RND_VISUALHINT_WEATHER_DATA;
		m_lifespan = RND_VISUALHINTLIFE_PERSISTENT;
		m_gridCenter = gridCenter;
		m_offset = offset;
		m_blockerFlags = 0;
	}

	virtual ~TRndVisualHintP_WeatherData() {}
	bool IsBlockable() const { return m_blockerFlags != 0; }
	unsigned int GetBlockableFlags() const { return m_blockerFlags; } // FUNCTION: SHH360 0x82943650 ?GetBlockableFlags@TRndVisualHintP_WeatherData@@QBAIXZ
	void SetBlockableFlags(unsigned int flags) { m_blockerFlags = flags; } // FUNCTION: SHH360 0x829a1358 ?SetBlockableFlags@TRndVisualHintP_WeatherData@@QAAXI@Z
	const TVector& GetGridCenter() const { return m_gridCenter; } // FUNCTION: SHH360 0x82943658 ?GetGridCenter@TRndVisualHintP_WeatherData@@QBAABUTVector@@XZ
	void SetGridCenter(const TVector& center) { m_gridCenter = center; } // FUNCTION: SHH360 0x829a1360 ?SetGridCenter@TRndVisualHintP_WeatherData@@QAAXABUTVector@@@Z
	const TVector2& GetOffset() const { return m_offset; }
	void SetCameraHeight(float height) { m_cameraHeight = height; } // FUNCTION: SHH360 0x82943668 ?SetCameraHeight@TRndVisualHintP_WeatherData@@QAAXM@Z
	void SetProjectorLight(TRndProjectorLight* pLight) { m_pProjectorLight = pLight; } // FUNCTION: SHH360 0x82943660 ?SetProjectorLight@TRndVisualHintP_WeatherData@@QAAXPAUTRndProjectorLight@@@Z
	void SetDepthTexture(TRndTexture* pTexture) { m_pDepthTexture = pTexture; } // FUNCTION: SHH360 0x82943670 ?SetDepthTexture@TRndVisualHintP_WeatherData@@QAAXPAUTRndTexture@@@Z
	void SetDepthToWorldCoefficients(const float* pCoeffs) { for (unsigned int i = 0; i < 4; ++i) m_depthToWorldCoefficients[i] = pCoeffs[i]; } // FUNCTION: SHH360 0x82943678 ?SetDepthToWorldCoefficients@TRndVisualHintP_WeatherData@@QAAXPBM@Z
	void SetProjToDepthCoefficients(const float* pCoeffs) { for (unsigned int i = 0; i < 4; ++i) m_projToDepthCoefficients[i] = pCoeffs[i]; } // FUNCTION: SHH360 0x829436a0 ?SetProjToDepthCoefficients@TRndVisualHintP_WeatherData@@QAAXPBM@Z
	const float* GetDepthToWorldCoefficients() const { return m_depthToWorldCoefficients; } // FUNCTION: SHH360 0x828ec930 ?GetDepthToWorldCoefficients@TRndVisualHintP_WeatherData@@QBAPBMXZ
	const float* GetProjToDepthCoefficients() const { return m_projToDepthCoefficients; } // FUNCTION: SHH360 0x828ec938 ?GetProjToDepthCoefficients@TRndVisualHintP_WeatherData@@QBAPBMXZ
	float GetCameraHeight() const { return m_cameraHeight; } // FUNCTION: SHH360 0x828ec920 ?GetCameraHeight@TRndVisualHintP_WeatherData@@QBAMXZ
	TRndProjectorLight* GetProjectorLight() { return m_pProjectorLight; } // FUNCTION: SHH360 0x828ec918 ?GetProjectorLight@TRndVisualHintP_WeatherData@@QAAPAUTRndProjectorLight@@XZ
	TRndTexture* GetDepthTexture() { return m_pDepthTexture; } // FUNCTION: SHH360 0x828ec928 ?GetDepthTexture@TRndVisualHintP_WeatherData@@QAAPAUTRndTexture@@XZ
};

struct TRndVisualHintT_WeatherData : public TRndVisualHintP_WeatherData
{
	TRndVisualHintT_WeatherData(const TVector& gridCenter, const TVector2& offset);
	virtual ~TRndVisualHintT_WeatherData() {}
	static void* operator new(size_t size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void*) {} // FUNCTION: SHH 0x1115b4f0 // FUNCTION: SHH360 0x82973c48
	virtual TRndVisualHint* Duplicate();
};

#endif
