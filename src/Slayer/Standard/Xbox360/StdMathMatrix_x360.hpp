#ifndef STDMATHMATRIX_X360_HPP
#define STDMATHMATRIX_X360_HPP

#include "../StdAssert.h"

inline void TMatrix3::Multiply(const TMatrix3& pMat1, const TMatrix3& pMat2)
{
	Matrix3Mul(this, &pMat1, &pMat2);
}

inline void TMatrix4::Set(const TVector& p1, const TVector& p2, const TVector& p3, const TVector& p4)
{
	rx = p1;
	ry = p2;
	rz = p3;
	rl = p4;
}

inline void TMatrix3::Identity() // FUNCTION: SHH360 0x823152a0
{
	rx.Set(1.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f);
}


inline TMatrix3& TMatrix3::operator*=(const TMatrix3& p)
{
	TMatrix3 tmp(*this);

	Multiply(tmp, p);

	return *this;
}


inline void TMatrix4::ExtractScale(TVector* pDst)
{
	// Translation is independent of the basis scale.
	Get_Matrix3()->ExtractScale(pDst);
}


// Extracting scale normalizes the basis vectors in place.
inline void TMatrix3::ExtractScale(TVector* pDst)
{
	pDst->x = rx.Normalize();
	pDst->y = ry.Normalize();
	pDst->z = rz.Normalize();
}


inline void TMatrix3::InsertScale(const TVector& vSrc) // FUNCTION: SHH360 0x826e8b38
{
	rx *= vSrc.x;
	ry *= vSrc.y;
	rz *= vSrc.z;
}

inline void TMatrix4::InsertScale(const TVector& vSrc)
{
	Get_Matrix3()->InsertScale(vSrc);
}

inline void TMatrix4::Identity()
{
	rx.Set(1.0f, 0.0f, 0.0f);
	ry.Set(0.0f, 1.0f, 0.0f);
	rz.Set(0.0f, 0.0f, 1.0f);
	rl.Set(0.0f, 0.0f, 0.0f);
}


inline void TMatrix4::Normalize()
{
	rx.Normalize();
	rz = rx % ry;
	rz.Normalize();
	ry = rz % rx;
}


inline void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pSrc, int pCount, int srcPitch)
{
	Matrix3TransformList(pDst, pMat, pSrc, pCount, srcPitch);
}

inline void Matrix4Transform(TVector* pDst, const TMatrix4* pMat, const TVector* pVector, int pCount, int srcPitch)
{
	Matrix4TransformList(pDst, pMat, pVector, pCount, srcPitch);
}


__forceinline void Matrix3Transform(TVector* pDst, const TMatrix3* pMat, const TVector* pVector) // FUNCTION: SHH360 0x822562c8
{
	ASSERT(pDst != pVector);

	pDst->x = (pMat->rx.x * pVector->x) + (pMat->ry.x * pVector->y) + (pMat->rz.x * pVector->z);
	pDst->y = (pMat->rx.y * pVector->x) + (pMat->ry.y * pVector->y) + (pMat->rz.y * pVector->z);
	pDst->z = (pMat->rx.z * pVector->x) + (pMat->ry.z * pVector->y) + (pMat->rz.z * pVector->z);
}


inline void Matrix4Transform(TVector* pDst, const TMatrix4* pMat, const TVector* pVector) // FUNCTION: SHH360 0x82297960
{
	float x = pVector->x;
	float y = pVector->y;
	float z = pVector->z;
	pDst->x = (pMat->rx.x * x) + (pMat->ry.x * y) + (pMat->rz.x * z) + pMat->rl.x;
	pDst->y = (pMat->rx.y * x) + (pMat->ry.y * y) + (pMat->rz.y * z) + pMat->rl.y;
	pDst->z = (pMat->rx.z * x) + (pMat->ry.z * y) + (pMat->rz.z * z) + pMat->rl.z;
}

#endif
