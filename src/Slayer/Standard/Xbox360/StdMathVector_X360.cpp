#ifdef _XBOX
// path: Slayer\Standard\xbox360\StdMathVector_X360.cpp

#include "../StdMathVector.h"
#include "../StdAssert.h"

typedef unsigned long Ulong;

const TVector g_vX(1.0f, 0.0f, 0.0f);
const TVector g_vY(0.0f, 1.0f, 0.0f);
const TVector g_vZ(0.0f, 0.0f, 1.0f);
const TVector g_vZero(0.0f, 0.0f, 0.0f);
const TVector TVector::UNITX(1.0f, 0.0f, 0.0f);
const TVector TVector::UNITY(0.0f, 1.0f, 0.0f);
const TVector TVector::UNITZ(0.0f, 0.0f, 1.0f);
const TVector TVector::NEG_UNITX(-1.0f, 0.0f, 0.0f);
const TVector TVector::NEG_UNITY(0.0f, -1.0f, 0.0f);
const TVector TVector::NEG_UNITZ(0.0f, 0.0f, -1.0f);
const TVector TVector::ZERO(0.0f, 0.0f, 0.0f);





TVector2 TVector2::Normal() const { TVector2 v(*this); v.Normalize(); return v; } // FUNCTION: SHH360 0x827c5750
float TVector2::Normalize() { float length = sqrtf(x * x + y * y); if (length == 0.0f) return 0.0f; float inverseLength = 1.0f / length; x *= inverseLength; y *= inverseLength; return length; } // FUNCTION: SHH360 0x827c5478
float TVector2::Length() const { return sqrt(x * x + y * y); } // FUNCTION: SHH360 0x827c54c0
















TVectorP TVectorP::Normal() const // FUNCTION: SHH360 0x827c57a0
{

	TVectorP v(*this);
	v.Normalize(); return v;
}


float TVectorP::Normalize() // FUNCTION: SHH360 0x827c54d8
{

	float length = x * x + y * y + z * z;
	if (length == 0.0f)
	{
		return 0.0f;
	}
	length = sqrtf(length);
	float inverseLength = 1.0f / length;
	x *= inverseLength; y *= inverseLength; z *= inverseLength; return length;
}


float TVectorP::Length() const // FUNCTION: SHH360 0x827c5530
{
	return sqrt(x * x + y * y + z * z);
}


void TVectorP::FastNormalize() // FUNCTION: SHH360 0x827c5550
{
	ASSERTMSG(((Ulong)(this) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned", this));

	Normalize();
}









TVector4P TVector4P::Normal() const // FUNCTION: SHH360 0x827c5800
{

	TVector4P v(*this);
	v.Normalize(); return v;
}


float TVector4P::Normalize() // FUNCTION: SHH360 0x827c5620
{

	float length = sqrtf(x * x + y * y + z * z + w * w);
	if (length == 0.0f)
		return 0.0f;
	float inverseLength = 1.0f / length;
	x *= inverseLength;
	y *= inverseLength;
	z *= inverseLength;
	w *= inverseLength; return length;
}


float TVector4P::Length() const // FUNCTION: SHH360 0x827c5688
{
	return sqrt(x * x + y * y + z * z + w * w);
}




void MVectorLerp(TVector& outvec, const TVector& a, const TVector& b, float t) // FUNCTION: SHH360 0x827c56b0
{
	float s = 1.0f - t;
	outvec.x = a.x * s + b.x * t;
	outvec.y = a.y * s + b.y * t;
	outvec.z = a.z * s + b.z * t;
}











void TVector::RotateAroundVector(const TVector& u, float angleInRadians) // FUNCTION: SHH360 0x827c5878
{








	TVector u_temp; u_temp = u;
	TVector v_temp; v_temp = *this;
	float length = Length();
	u_temp.Normalize();
	v_temp.Normalize();
	TVector uv_cross; uv_cross = u_temp % v_temp;
	float dot = u_temp ^ v_temp;
	float sine = sin(angleInRadians);
	float cosine = cos(angleInRadians);
	u_temp *= (1.0f - cosine) * dot;
	v_temp *= cosine;
	uv_cross *= sine;
	v_temp += u_temp; v_temp += uv_cross;
	v_temp.Normalize(); v_temp *= length; *this = v_temp;
}


TVector2 Normal(const TVector2& source) // FUNCTION: SHH360 0x827c5700
{

	TVector2 v(source);
	v.Normalize(); return v;
}

// FUNCTION: SHH360 0x827c5428 ?cos@@YAMM@Z
// FUNCTION: SHH360 0x827c5450 ??0TVector4P@@QAA@ABU0@@Z
#endif
