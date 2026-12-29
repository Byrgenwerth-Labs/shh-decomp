#include "rndWeatherParticles.h"
#include "../../../Standard/StdMathMatrix.h"



















TWthrVolume::TWthrVolume() // FUNCTION: SHH 0x111827f0 // FUNCTION: SHH360 0x829a1280
{
	m_radius = 240.0f;
	m_ceiling = 300.0f;
	m_floor = 150.0f;
	m_height = 400.0f;
	m_vPosLo.Zero();
	m_vPosHi.Zero();
}



TRndWeatherParticleSys::TRndWeatherParticleSys() : m_numParticles(128) // FUNCTION: SHH 0x111828b0 // FUNCTION: SHH360 0x829a12d8
{
	m_pOcclusionHint = 0;
	m_bBlockableByGeometry = true;
}


TRndWeatherParticleSys::~TRndWeatherParticleSys() // FUNCTION: SHH 0x111828f0 // FUNCTION: SHH360 0x829a11e0
{
}


void TRndWeatherParticleSys::InitVolume() // FUNCTION: SHH 0x11182910 // FUNCTION: SHH360 0x829a11f8
{
	m_weatherVolume.m_height = m_weatherVolume.m_ceiling + m_weatherVolume.m_floor;
}


bool TRndWeatherParticleSys::UpdateVolume(const TMatrix4& cameraMatrix, float elapsedTime) // FUNCTION: SHH 0x11182940 // FUNCTION: SHH360 0x829a1210
{
	if (elapsedTime <= 0.0)
		return false;

	m_weatherVolume.m_vPosLo.x = cameraMatrix.GetTranslation().x;
	m_weatherVolume.m_vPosLo.y = cameraMatrix.GetTranslation().y;
	m_weatherVolume.m_vPosLo.z = cameraMatrix.GetTranslation().z;
	m_weatherVolume.m_vPosHi = m_weatherVolume.m_vPosLo;
	m_weatherVolume.m_vPosLo.y -= m_weatherVolume.m_floor;
	m_weatherVolume.m_vPosHi.y += m_weatherVolume.m_ceiling;
	return true;











}
