#ifdef _XBOX
#include "StdMathMatrix.h"
#include "StdMathPlane.h"
#include "StdAssert.h"
#include "StdTypes.h"
// path: Slayer\Standard\xbox360\StdMathMatrix_X360.cpp










void TMatrix4::GenerateReflectionMatrix(const TPlane& plane) // FUNCTION: SHH360 0x82bf8540
{





	typedef float* TVecArray[4];
	TVecArray vd = { &rx.x, &ry.x, &rz.x, &rl.x };
	const float* pPlane = &plane.n.x;
	int i;
	for (i = 0; i < 3; ++i)
	{
		int j = i + 1;
		int k = i + 2;
		if (j >= 3) j -= 3;
		if (k >= 3) k -= 3;
		vd[i][i] = 1.0f - 2.0f * pPlane[i] * pPlane[i];
		vd[j][i] = -2.0f * pPlane[i] * pPlane[j];
		vd[k][i] = -2.0f * pPlane[i] * pPlane[k];
		vd[3][i] = 2.0f * pPlane[i] * plane.d;
	}
}


void Matrix3Mul(TMatrix3* pDst, const TMatrix3* p1, const TMatrix3* p2) // FUNCTION: SHH360 0x82bf8640
{

	float* vd[3] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x };
	const float* v1[3] = { &p1->rx.x, &p1->ry.x, &p1->rz.x };
	const float* v2[3] = { &p2->rx.x, &p2->ry.x, &p2->rz.x };
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			vd[i][j] = v1[i][0] * v2[0][j] + v1[i][1] * v2[1][j] + v1[i][2] * v2[2][j];
}


void Matrix4Mul(TMatrix4* pDst, const TMatrix4* p1, const TMatrix4* p2) // STUB: SHH360 0x82bf8710 // Vector multiply-add operands are scheduled differently.
{

	float* vd[4] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x, &pDst->rl.x };
	const float* v1[4] = { &p1->rx.x, &p1->ry.x, &p1->rz.x, &p1->rl.x };
	const float* v2[4] = { &p2->rx.x, &p2->ry.x, &p2->rz.x, &p2->rl.x };
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			vd[i][j] = v1[i][0] * v2[0][j] + v1[i][1] * v2[1][j] + v1[i][2] * v2[2][j];

	vd[3][0] = v1[3][0] * v2[0][0] + v1[3][1] * v2[1][0] + v1[3][2] * v2[2][0] + v2[3][0];
	vd[3][1] = v1[3][0] * v2[0][1] + v1[3][1] * v2[1][1] + v1[3][2] * v2[2][1] + v2[3][1];
	vd[3][2] = v1[3][0] * v2[0][2] + v1[3][1] * v2[1][2] + v1[3][2] * v2[2][2] + v2[3][2];
}




void Matrix4Mul(TMatrix4* pDst, const TMatrix4* p1, const TMatrix3* p2) // FUNCTION: SHH360 0x82bf8880
{
	ASSERTMSG(((Ulong)(pDst) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned", pDst));
	ASSERTMSG(((Ulong)(p1) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned", p1));
	ASSERTMSG(((Ulong)(p2) & 0xF) == 0, TErrorString("Address 0x%08X not 16-byte aligned", p2));




	float* vd[4] = { &pDst->rx.x, &pDst->ry.x, &pDst->rz.x, 0 };
	const float* v1[4] = { &p1->rx.x, &p1->ry.x, &p1->rz.x, 0 };
	const float* v2[3] = { &p2->rx.x, &p2->ry.x, &p2->rz.x };
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			vd[i][j] = v1[i][0] * v2[0][j] + v1[i][1] * v2[1][j] + v1[i][2] * v2[2][j];


	pDst->rl = p1->rl;
}


void Matrix3Inverse(TMatrix3* pDst, const TMatrix3* pSrc) // FUNCTION: SHH360 0x82bf8a58
{
	pDst->rx.x = pSrc->rx.x;
	pDst->rx.y = pSrc->ry.x;
	pDst->rx.z = pSrc->rz.x;

	pDst->ry.x = pSrc->rx.y;
	pDst->ry.y = pSrc->ry.y;
	pDst->ry.z = pSrc->rz.y;

	pDst->rz.x = pSrc->rx.z;
	pDst->rz.y = pSrc->ry.z;
	pDst->rz.z = pSrc->rz.z;
}


void Matrix4Inverse(TMatrix4* pDst, const TMatrix4* pSrc) // STUB: SHH360 0x82bf8aa8 // The cofactor products use different floating-point operands.
{
	pDst->rx.x = pSrc->rx.x;
	pDst->rx.y = pSrc->ry.x;
	pDst->rx.z = pSrc->rz.x;

	pDst->ry.x = pSrc->rx.y;
	pDst->ry.y = pSrc->ry.y;
	pDst->ry.z = pSrc->rz.y;

	pDst->rz.x = pSrc->rx.z;
	pDst->rz.y = pSrc->ry.z;
	pDst->rz.z = pSrc->rz.z;

	pDst->rl.x = -(pDst->rx.x * pSrc->rl.x + pDst->ry.x * pSrc->rl.y + pDst->rz.x * pSrc->rl.z);
	pDst->rl.y = -(pDst->rx.y * pSrc->rl.x + pDst->ry.y * pSrc->rl.y + pDst->rz.y * pSrc->rl.z);
	pDst->rl.z = -(pDst->rx.z * pSrc->rl.x + pDst->ry.z * pSrc->rl.y + pDst->rz.z * pSrc->rl.z);
}
#endif
