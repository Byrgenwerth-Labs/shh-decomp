#ifndef HAVOKVECTORVMX_H
#define HAVOKVECTORVMX_H

#include <vectorintrinsics.h>

typedef __vector4 hkQuadReal;
extern const hkQuadReal hkQuadReal0000;
extern const hkQuadReal hkQuadReal0001;
extern const hkQuadReal hkQuadReal1111;
extern const hkQuadReal hkQuadRealMinusHalf;

class hkSimdReal
{
public:
	hkSimdReal() {}
	hkSimdReal(const float& r) { set(r); }
	hkSimdReal(const hkQuadReal& r) : m_real(r) {}

	void set(const float& r) { m_real = __vspltw(__lvlx(&r, 0), 0); }
	operator float() const
	{
		float value;
		__stvewx(m_real, &value, 0);
		return value;
	}
	hkQuadReal& getQuad() { return m_real; }
	const hkQuadReal& getQuad() const { return m_real; }
	static hkSimdReal create(float r)
	{
		hkSimdReal value;
		value.set(r);
		return value;
	}

private:
	hkQuadReal m_real;
};

namespace hkMath
{
	inline float sqrtInverse(float r);
	inline hkQuadReal quadReciprocal(hkQuadReal v)
	{
		hkQuadReal estimate = __vrefp(v);
		hkQuadReal error = __vnmsubfp(estimate, v, hkQuadReal1111);
		return __vmaddfp(error, estimate, estimate);
	}
}

inline const hkSimdReal operator/(hkSimdReal a, hkSimdReal b)
{
	return __vmulfp(a.getQuad(), hkMath::quadReciprocal(b.getQuad()));
}

inline const hkSimdReal operator-(hkSimdReal a)
{
	return __vsubfp(hkQuadReal0000, a.getQuad());
}

class hkVector4Comparison
{
	friend class hkVector4;
	hkQuadReal m_mask;
};

class hkVector4
{
public:
	hkVector4() {}
	hkVector4(const hkVector4& v) : m_quad(v.m_quad) {}
	hkVector4(const hkQuadReal& v) : m_quad(v) {}
	hkVector4(float x, float y, float z, float w) { set(x, y, z, w); }
	void operator=(const hkVector4& v) { m_quad = v.m_quad; }

	hkQuadReal& getQuad() { return m_quad; }
	const hkQuadReal& getQuad() const { return m_quad; }
	float& operator()(int i) { return m_quad.v[i]; }
	const float& operator()(int i) const { return m_quad.v[i]; }
	static const hkVector4& getZero() { return reinterpret_cast<const hkVector4&>(hkQuadReal0000); }

	void set(float x, float y, float z, float w = 0.0f)
	{
		hkQuadReal v = { x, y, z, w };
		m_quad = v;
	}
	void setAll(float r)
	{
		m_quad.x = r;
		m_quad = __vspltw(m_quad, 0);
	}
	void setZero4() { m_quad = __vxor(m_quad, m_quad); }
	void setAdd4(const hkVector4& a, const hkVector4& b) { m_quad = __vaddfp(a.m_quad, b.m_quad); }
	void setSub4(const hkVector4& a, const hkVector4& b) { m_quad = __vsubfp(a.m_quad, b.m_quad); }
	void sub4(const hkVector4& v) { m_quad = __vsubfp(m_quad, v.m_quad); }
	void setMul4(const hkVector4& a, const hkVector4& b) { m_quad = __vmulfp(a.m_quad, b.m_quad); }
	void mul4(const hkSimdReal& r) { m_quad = __vmulfp(m_quad, r.getQuad()); }
	void setMul4(const hkSimdReal& r, const hkVector4& a) { m_quad = __vmulfp(a.m_quad, r.getQuad()); }
	void addMul4(const hkSimdReal& r, const hkVector4& a) { m_quad = __vmaddfp(a.m_quad, r.getQuad(), m_quad); }
	void subMul4(const hkSimdReal& r, const hkVector4& a) { m_quad = __vnmsubfp(a.m_quad, r.getQuad(), m_quad); }
	void addMul4(const hkVector4& a, const hkVector4& b) { m_quad = __vmaddfp(a.m_quad, b.m_quad, m_quad); }
	void setAddMul4(const hkVector4& a, const hkVector4& b, const hkVector4& c)
	{
		m_quad = __vmaddfp(b.m_quad, c.m_quad, a.m_quad);
	}
	void setCross(const hkVector4& a, const hkVector4& b)
	{
		hkQuadReal ayzx = __vpermwi(a.m_quad, VPERMWI_CONST(1,2,0,3));
		hkQuadReal azxy = __vpermwi(a.m_quad, VPERMWI_CONST(2,0,1,3));
		hkQuadReal byzx = __vpermwi(b.m_quad, VPERMWI_CONST(1,2,0,3));
		hkQuadReal bzxy = __vpermwi(b.m_quad, VPERMWI_CONST(2,0,1,3));
		m_quad = __vsubfp(__vmulfp(ayzx, bzxy), __vmulfp(azxy, byzx));
	}
	void setInterpolate4(const hkVector4& a, const hkVector4& b, const hkSimdReal& t)
	{
		hkQuadReal weight = __vspltw(t.getQuad(), 0);
		m_quad = __vmaddfp(weight, b.m_quad, __vmulfp(__vsubfp(hkQuadReal1111, weight), a.m_quad));
	}
	void setNeg4(const hkVector4& v)
	{
		__declspec(align(16)) static const unsigned int negateMask[4] = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
		m_quad = __vxor(v.m_quad, __lvx(negateMask, 0));
	}
	hkVector4Comparison compareLessThanZero4() const
	{
		hkVector4Comparison result;
		result.m_mask = __vcmpgtfp(__vzero(), m_quad);
		return result;
	}
	void select32(const hkVector4& a, const hkVector4& b, const hkVector4Comparison& mask)
	{
		m_quad = __vsel(a.m_quad, b.m_quad, mask.m_mask);
	}
	hkSimdReal dot3(const hkVector4& a) const { return __vmsum3fp(m_quad, a.m_quad); }
	hkSimdReal dot4(const hkVector4& a) const { return __vmsum4fp(m_quad, a.m_quad); }
	hkSimdReal length3() const { return sqrtf(dot3(*this).getQuad().x); }
	hkSimdReal lengthInverse3() const { return hkMath::sqrtInverse(dot3(*this).getQuad().x); }
	void normalize3()
	{
		hkQuadReal lengthSquared = __vmsum3fp(m_quad, m_quad);
		lengthSquared.x = hkMath::sqrtInverse(lengthSquared.x);
		m_quad = __vmulfp(m_quad, __vspltw(lengthSquared, 0));
	}
	hkSimdReal lengthInverse4() const
	{
		hkQuadReal lengthSquared = __vmsum4fp(m_quad, m_quad);
		hkVector4 invLength;
		invLength.setAll(hkMath::sqrtInverse(lengthSquared.x));
		return invLength.getQuad();
	}
	void normalize4()
	{
		mul4(lengthInverse4());
	}
	hkSimdReal getSimdAt(int i) const
	{
		switch (i)
		{
		case 0: return __vspltw(m_quad, 0);
		case 1: return __vspltw(m_quad, 1);
		case 2: return __vspltw(m_quad, 2);
		default: return __vspltw(m_quad, 3);
		}
	}
	void setBroadcast(const hkVector4& a, int i)
	{
		if (i == 0)
			m_quad = __vspltw(a.m_quad, 0);
		else if (i == 1)
			m_quad = __vspltw(a.m_quad, 1);
		else if (i == 2)
			m_quad = __vspltw(a.m_quad, 2);
		else
			m_quad = __vspltw(a.m_quad, 3);
	}
	void broadcast(int i) { setBroadcast(*this, i); }
	void setRotatedDir(const class hkQuaternion& quat, const hkVector4& direction);
	void setTransformedInversePos(const class hkTransform& a, const hkVector4& b);
	void setRotatedInverseDir(const class hkRotation& r, const hkVector4& b);

private:
	hkQuadReal m_quad;
};

#endif
