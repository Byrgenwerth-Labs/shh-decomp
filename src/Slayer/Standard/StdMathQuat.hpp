#ifndef STDMATHQUAT_HPP
#define STDMATHQUAT_HPP

inline bool TQuat::IsIdentity() const // FUNCTION: SHH 0x102e8a00 // FUNCTION: SHH360 0x8239b518
{
	return MAbs(x) < 0.0001f && MAbs(y) < 0.0001f && MAbs(z) < 0.0001f;
}

inline TQuat TQuat::operator*(float s) const
{
	return TQuat(x * s, y * s, z * s, w * s);
}

inline TQuat TQuat::operator~() const // FUNCTION: SHH 0x102e2050 // FUNCTION: SHH360 0x8239b4e8
{
	return TQuat(-x, -y, -z, w);
}

inline TQuat TQuat::operator*(const TVector& v) const // FUNCTION: SHH360 0x823a41b8
{
#ifdef _XBOX
	return MQuatMultiply(*this, v);
#else
	return *this * TQuat(v.x, v.y, v.z, 0.0f);
#endif
}

inline TQuat TQuat::operator+(const TQuat& q) const
{
	return TQuat(x + q.x, y + q.y, z + q.z, w + q.w);
}

inline TQuat& TQuat::MakeClosest(const TQuat& qto)
{
	float dot = qto.x * x + qto.y * y + qto.z * z + qto.w * w;
	if (dot < 0.0f)
	{
		x = -x;
		y = -y;
		z = -z;
		w = -w;
	}
	return *this;
}

inline TQuat MQuatMultiply(const TQuat& q, const TVector& v) // FUNCTION: SHH 0x102e2110 // FUNCTION: SHH360 0x8239f0c0
{
	TQuat ret;
	ret.w = -(q.x * v.x + q.y * v.y + q.z * v.z);
	ret.x = q.w * v.x + q.y * v.z - q.z * v.y;
	ret.y = q.w * v.y + q.z * v.x - q.x * v.z;
	ret.z = q.w * v.z + q.x * v.y - q.y * v.x;
	return ret;
}

inline TVector MQuatRotate(const TQuat& q, const TVector& v) // FUNCTION: SHH 0x102e1f90 // FUNCTION: SHH360 0x823a4218
{
#ifdef _XBOX
	TQuat t = q * v * ~q;
	return TVector(t.x, t.y, t.z);
#else
	TQuat qv = MQuatMultiply(q, v);
	TQuat res = qv * ~q;
	return TVector(res.x, res.y, res.z);
#endif
}

#endif
