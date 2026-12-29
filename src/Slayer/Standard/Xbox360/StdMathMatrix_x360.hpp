#ifndef STDMATHMATRIX_X360_HPP
#define STDMATHMATRIX_X360_HPP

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
