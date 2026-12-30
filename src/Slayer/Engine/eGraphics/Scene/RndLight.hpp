#ifndef RNDLIGHT_HPP
#define RNDLIGHT_HPP

#include "RndLight.h"
#include "../../../Standard/StdMathTrig.h"









RND_FORCEINLINE void TRndProjectorLight::SetLightType(TRndLightType lightType) // FUNCTION: SHH 0x10e50780 // FUNCTION: SHH360 0x829125a0
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_type = lightType;
	if (lightType == RND_LIGHT_PARALLEL)
		m_usageFlags |= RND_CAMERA_2D;
	else
		m_usageFlags &= ~RND_CAMERA_2D;
}




RND_FORCEINLINE void TRndProjectorLight::SetShadowmapContainsStatic(bool enable) // FUNCTION: SHH 0x10e508a0 // FUNCTION: SHH360 0x82912648
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
}



RND_FORCEINLINE void TRndProjectorLight::SetShadowmapContainsDynamic(bool enable) // FUNCTION: SHH 0x10e509a0 // FUNCTION: SHH360 0x829126e8
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
}



RND_FORCEINLINE void TRndProjectorLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // FUNCTION: SHH 0x10e50aa0 // FUNCTION: SHH360 0x82912788
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_attenuationType = attenuationType;
	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;
	else
		m_attenuationPower = power;
}














RND_FORCEINLINE void TRndProjectorLight::SetTexture(TResource<TRndTexture> pTexture)
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");

	_SetTexture(pTexture);
}


RND_FORCEINLINE bool TRndLight::AddToRenderList(unsigned int groupBitVector) // FUNCTION: SHH 0x102977c0 // FUNCTION: SHH360 0x8237b3e0
{
	ASSERTMSG((m_flags & RND_LIGHT_FLAG_LIMITED_ACCESS)==0, "Can not add a static sector light to the render list!");
	return _AddToRenderList(groupBitVector, false);
}
























RND_FORCEINLINE void TRndPixelLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // FUNCTION: SHH 0x10466680 // FUNCTION: SHH360 0x824bc478
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_attenuationType = attenuationType;
	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;
	else
		m_attenuationPower = power;
}

// rndlight.h:218
inline void TRndLight::SetName(const char* pName) // FUNCTION: SHH 0x10e50670 // FUNCTION: SHH360 0x82948308
{
	m_name = TIDString(pName);
	StrCpy(m_pName, pName);
}

RND_FORCEINLINE void TRndVertexLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x110ed390 // FUNCTION: SHH360 0x82914e20
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}

RND_FORCEINLINE void TRndVertexLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x110ed420 // FUNCTION: SHH360 0x82914ed8
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}

RND_FORCEINLINE void TRndVertexLight::SetRange(float r)
{
	SetFarClip(r);
}

RND_FORCEINLINE void TRndVertexLight::SetOuter(float r) // FUNCTION: SHH 0x110ed0e0 // FUNCTION: SHH360 0x82912908
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * TRndScalar(0.5) - TRndScalar(0.001745329238474369));
	}
	m_cosOuterAngle = MCos(r * TRndScalar(0.5));
}

RND_FORCEINLINE void TRndVertexLight::SetInner(float r) // FUNCTION: SHH 0x110ed1b0 // FUNCTION: SHH360 0x829129e0
{
	m_innerAngle = r;
	if (r == GetFOV())
	{
		m_cosInnerAngle = MCos(r * TRndScalar(0.5) - TRndScalar(0.001745329238474369));
	}
	else
	{
		m_cosInnerAngle = MCos(r * TRndScalar(0.5));
	}
}

RND_FORCEINLINE void TRndProjectorLight::SetRenderTarget(TRndTexture* pSurface)
{
	TRndCamera::SetRenderTarget(pSurface);
}

RND_FORCEINLINE void TRndProjectorLight::SetClearFunction(const unsigned char flags, const TColor colour, const float depth, const unsigned int stencil)
{
	TRndCamera::SetClearFunction(flags, colour, depth, stencil);
}

RND_FORCEINLINE void TRndProjectorLight::SetTextureViewport(const TRectangle& dimensions)
{
	TRndCamera::SetTextureViewport(dimensions);
}






RND_FORCEINLINE void TRndPixelLight::SetOuter(float r) // FUNCTION: SHH 0x10466790 // FUNCTION: SHH360 0x824bc528
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * TRndScalar(0.5) - TRndScalar(0.001745329238474369));
	}
	m_cosOuterAngle = MCos(r * TRndScalar(0.5));
}

RND_FORCEINLINE void TRndPixelLight::SetInner(float r) // FUNCTION: SHH 0x10466860 // FUNCTION: SHH360 0x824bc600
{
	m_innerAngle = r;
	if (r == GetFOV())
	{
		m_cosInnerAngle = MCos(r * TRndScalar(0.5) - TRndScalar(0.001745329238474369));
	}
	else
	{
		m_cosInnerAngle = MCos(r * TRndScalar(0.5));
	}
}










RND_FORCEINLINE void TRndPixelLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x10805750 // FUNCTION: SHH360 0x8272f108
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}

RND_FORCEINLINE void TRndPixelLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x10e50bb0 // FUNCTION: SHH360 0x82914d48
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}

#endif
