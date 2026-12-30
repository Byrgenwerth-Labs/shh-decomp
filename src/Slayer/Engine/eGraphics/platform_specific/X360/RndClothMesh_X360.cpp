#ifdef _XBOX
#include "../../Geometry/RndClothMesh.h"
#include <ppcintrinsics.h>
#include "../../../../Standard/StdAssert.h"
#include "../../Geometry/RndVtxFormat.h"
#include <xtl.h>
#include <xboxmath.h>

// FUNCTION: SHH360 0x829866b0 ?XMVectorLerp@@YA?AU__vector4@@U1@0M@Z
// FUNCTION: SHH360 0x829866d0 ?XMVector3Cross@@YA?AU__vector4@@U1@0@Z









static __forceinline void VerletIntegratePrivate(__vector4& _vOldPos, const __vector4& _vNewPos,
	const __vector4& _vNormal, const __vector4& vDamping, const __vector4& vGravity, const __vector4& vWindDirection,
	const __vector4& vWindFactor, const __vector4& vSignMask) // FUNCTION: SHH360 0x829866f0 static VerletIntegratePrivate
{
	__vector4 vDot = __vandc(__vmsum3fp(_vNormal, vWindDirection), vSignMask);
	__vector4 vWind = __vmulfp(vWindFactor, vDot);
	_vOldPos = __vaddfp(__vaddfp(__vmaddfp(__vsubfp(__vsubfp(_vNewPos, _vOldPos), vWind), vDamping, vWind),
		__vmulfp(vGravity, __vspltw(_vNewPos, 3))), _vNewPos);
}

void TRndClothMesh::Integrate() // FUNCTION: SHH360 0x82986740
{

	TRndClothMeshVector* __restrict pOld = m_pOldPositions;
	TRndClothMeshVector* __restrict pNew = m_pNewPositions;
	TRndClothMeshVector* __restrict pNormals = m_pNormals;


	__dcbt(0, pOld);
	__dcbt(0, pNew);
	__dcbt(0, pNormals);
	__dcbt(128, pOld);
	__dcbt(128, pNew);
	__dcbt(128, pNormals);


	const unsigned int sizeOfVector = sizeof(TRndClothMeshVector);
	const unsigned int batchSize = 16;



	__vector4 vSignMask = __vspltisw(-1);
	vSignMask = __vslw(vSignMask, vSignMask);


	__vector4 vConstants = __lvx(&m_vConstants, 0);
	__vector4 vDamping = __vspltw(vConstants, 1);

	__vector4 vWindDirection = __lvx(&m_vWindDirection, 0);
	__vector4 vWindFactor = __lvx(&m_vWindFactor, 0);

	__vector4 vGravity = __vspltisw(0);
	vGravity.y = vConstants.x;










	const unsigned int numOfVerticesToBatch = (m_numOfVertices / batchSize) * batchSize;


	const unsigned int i00 = 0 * sizeOfVector;
	const unsigned int i01 = 1 * sizeOfVector;
	const unsigned int i02 = 2 * sizeOfVector;
	const unsigned int i03 = 3 * sizeOfVector;
	const unsigned int i04 = 4 * sizeOfVector;
	const unsigned int i05 = 5 * sizeOfVector;
	const unsigned int i06 = 6 * sizeOfVector;
	const unsigned int i07 = 7 * sizeOfVector;
	const unsigned int i08 = 8 * sizeOfVector;
	const unsigned int i09 = 9 * sizeOfVector;
	const unsigned int i10 = 10 * sizeOfVector;
	const unsigned int i11 = 11 * sizeOfVector;
	const unsigned int i12 = 12 * sizeOfVector;
	const unsigned int i13 = 13 * sizeOfVector;
	const unsigned int i14 = 14 * sizeOfVector;
	const unsigned int i15 = 15 * sizeOfVector;


	const unsigned int byteOffsetToNormal00 = i00;
	const unsigned int byteOffsetToNormal01 = i01;
	const unsigned int byteOffsetToNormal02 = i02;
	const unsigned int byteOffsetToNormal03 = i03;
	const unsigned int byteOffsetToNormal04 = i04;
	const unsigned int byteOffsetToNormal05 = i05;
	const unsigned int byteOffsetToNormal06 = i06;
	const unsigned int byteOffsetToNormal07 = i07;
	const unsigned int byteOffsetToNormal08 = i08;
	const unsigned int byteOffsetToNormal09 = i09;
	const unsigned int byteOffsetToNormal10 = i10;
	const unsigned int byteOffsetToNormal11 = i11;
	const unsigned int byteOffsetToNormal12 = i12;
	const unsigned int byteOffsetToNormal13 = i13;
	const unsigned int byteOffsetToNormal14 = i14;
	const unsigned int byteOffsetToNormal15 = i15;




	for (unsigned int i = 0; i < numOfVerticesToBatch; i += batchSize)
	{

		__dcbt(128, pOld);
		__dcbt(128, pNew);
		__dcbt(128, pNormals);
		__dcbt(256, pOld);
		__dcbt(256, pNew);
		__dcbt(256, pNormals);


















		__vector4 vOldPos00 = __lvx(pOld, i00);
		__vector4 vOldPos01 = __lvx(pOld, i01);
		__vector4 vOldPos02 = __lvx(pOld, i02);
		__vector4 vOldPos03 = __lvx(pOld, i03);
		__vector4 vOldPos04 = __lvx(pOld, i04);
		__vector4 vOldPos05 = __lvx(pOld, i05);
		__vector4 vOldPos06 = __lvx(pOld, i06);
		__vector4 vOldPos07 = __lvx(pOld, i07);
		__vector4 vOldPos08 = __lvx(pOld, i08);
		__vector4 vOldPos09 = __lvx(pOld, i09);
		__vector4 vOldPos10 = __lvx(pOld, i10);
		__vector4 vOldPos11 = __lvx(pOld, i11);
		__vector4 vOldPos12 = __lvx(pOld, i12);
		__vector4 vOldPos13 = __lvx(pOld, i13);
		__vector4 vOldPos14 = __lvx(pOld, i14);
		__vector4 vOldPos15 = __lvx(pOld, i15);

		__vector4 vNewPos00 = __lvx(pNew, i00);
		__vector4 vNewPos01 = __lvx(pNew, i01);
		__vector4 vNewPos02 = __lvx(pNew, i02);
		__vector4 vNewPos03 = __lvx(pNew, i03);
		__vector4 vNewPos04 = __lvx(pNew, i04);
		__vector4 vNewPos05 = __lvx(pNew, i05);
		__vector4 vNewPos06 = __lvx(pNew, i06);
		__vector4 vNewPos07 = __lvx(pNew, i07);
		__vector4 vNewPos08 = __lvx(pNew, i08);
		__vector4 vNewPos09 = __lvx(pNew, i09);
		__vector4 vNewPos10 = __lvx(pNew, i10);
		__vector4 vNewPos11 = __lvx(pNew, i11);
		__vector4 vNewPos12 = __lvx(pNew, i12);
		__vector4 vNewPos13 = __lvx(pNew, i13);
		__vector4 vNewPos14 = __lvx(pNew, i14);
		__vector4 vNewPos15 = __lvx(pNew, i15);


		__vector4 normal00 = __lvx(pNormals, byteOffsetToNormal00);
		__vector4 normal01 = __lvx(pNormals, byteOffsetToNormal01);
		__vector4 normal02 = __lvx(pNormals, byteOffsetToNormal02);
		__vector4 normal03 = __lvx(pNormals, byteOffsetToNormal03);
		__vector4 normal04 = __lvx(pNormals, byteOffsetToNormal04);
		__vector4 normal05 = __lvx(pNormals, byteOffsetToNormal05);
		__vector4 normal06 = __lvx(pNormals, byteOffsetToNormal06);
		__vector4 normal07 = __lvx(pNormals, byteOffsetToNormal07);
		__vector4 normal08 = __lvx(pNormals, byteOffsetToNormal08);
		__vector4 normal09 = __lvx(pNormals, byteOffsetToNormal09);
		__vector4 normal10 = __lvx(pNormals, byteOffsetToNormal10);
		__vector4 normal11 = __lvx(pNormals, byteOffsetToNormal11);
		__vector4 normal12 = __lvx(pNormals, byteOffsetToNormal12);
		__vector4 normal13 = __lvx(pNormals, byteOffsetToNormal13);
		__vector4 normal14 = __lvx(pNormals, byteOffsetToNormal14);
		__vector4 normal15 = __lvx(pNormals, byteOffsetToNormal15);



		VerletIntegratePrivate(vOldPos00, vNewPos00, normal00, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos01, vNewPos01, normal01, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos02, vNewPos02, normal02, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos03, vNewPos03, normal03, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos04, vNewPos04, normal04, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos05, vNewPos05, normal05, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos06, vNewPos06, normal06, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos07, vNewPos07, normal07, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos08, vNewPos08, normal08, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos09, vNewPos09, normal09, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos10, vNewPos10, normal10, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos11, vNewPos11, normal11, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos12, vNewPos12, normal12, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos13, vNewPos13, normal13, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos14, vNewPos14, normal14, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos15, vNewPos15, normal15, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);



		__stvx(vOldPos00, pOld, i00);
		__stvx(vOldPos01, pOld, i01);
		__stvx(vOldPos02, pOld, i02);
		__stvx(vOldPos03, pOld, i03);
		__stvx(vOldPos04, pOld, i04);
		__stvx(vOldPos05, pOld, i05);
		__stvx(vOldPos06, pOld, i06);
		__stvx(vOldPos07, pOld, i07);
		__stvx(vOldPos08, pOld, i08);
		__stvx(vOldPos09, pOld, i09);
		__stvx(vOldPos10, pOld, i10);
		__stvx(vOldPos11, pOld, i11);
		__stvx(vOldPos12, pOld, i12);
		__stvx(vOldPos13, pOld, i13);
		__stvx(vOldPos14, pOld, i14);
		__stvx(vOldPos15, pOld, i15);


		pOld += batchSize;
		pNew += batchSize;
		pNormals += batchSize;
	}


	for (unsigned int i = numOfVerticesToBatch; i < m_numOfVertices; ++i)
	{


		__vector4 vOldPos0 = __lvx(pOld, 0);
		__vector4 vNewPos0 = __lvx(pNew, 0);


		__vector4 normal0 = __lvx(pNormals, 0);


		VerletIntegratePrivate(vOldPos0, vNewPos0, normal0, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);


		__stvx(vOldPos0, pOld, 0);


		++pOld;
		++pNew;
		++pNormals;
	}


	TRndClothMeshVector* pTemp = m_pOldPositions;
	m_pOldPositions = m_pNewPositions;
	m_pNewPositions = pTemp;
}






static __forceinline void VMXVector4LengthEstimate(const __vector4& _vSrc, __vector4& _vDstLength,
	__vector4& _DstRecpLength)
{
	_DstRecpLength = __vrsqrtefp(__vmsum3fp(_vSrc, _vSrc));
	_vDstLength = __vrefp(_DstRecpLength);
}


static __forceinline __vector4 VMXVector4LengthEstimateInlined(const __vector4& vZero, const __vector4& _vSrc,
	__vector4& _vDstLength, __vector4& _DstRecpLength) // FUNCTION: SHH360 0x82986cc0 static VMXVector4LengthEstimateInlined
{
	__vector4 vLengthSquared = __vmsum3fp(_vSrc, _vSrc);

	__vector4 vMask = __vcmpgtfp(vLengthSquared, vZero);
	_DstRecpLength = __vsel(vZero, __vrsqrtefp(vLengthSquared), vMask);
	_vDstLength = __vmulfp(_DstRecpLength, vLengthSquared);
	return _vDstLength;
}










static __forceinline void SphereConstraintVectorizedInlined(const __vector4& vNewVert_, __vector4& vNewVertOut_,
	const __vector4& vCenter_, const __vector4& vRadius_, const __vector4& vZero_, const __vector4& vNormal_,
	const __vector4& vGravity_) // FUNCTION: SHH360 0x82986cf0 static SphereConstraintVectorizedInlined
{


	__vector4 vDelta = __vsubfp(vNewVert_, vCenter_);
	__vector4 vLength, vInverseLength;
	VMXVector4LengthEstimateInlined(vZero_, vDelta, vLength, vInverseLength);

	// On the back side of the sphere, push along the cloth normal.
	__vector4 vDot = __vmsum3fp(vDelta, vNormal_);
	__vector4 vScale = vRadius_;
	vScale = __vsel(__vmulfp(vRadius_, vInverseLength), vScale, __vcmpgtfp(vZero_, vDot));
	vDelta = __vsel(vDelta, vNormal_, __vcmpgtfp(vZero_, vDot));
	__vector4 vPosition = __vmaddfp(vScale, vDelta, vCenter_);

	vNewVertOut_ = __vsel(vNewVert_, vPosition, __vcmpgtfp(vLength, vZero_));
	vNewVertOut_ = __vsel(vNewVert_, vNewVertOut_, __vcmpgtfp(vRadius_, vLength));
	vNewVertOut_ = __vrlimi(vNewVertOut_, vNewVert_, 1, 0);

	// Suppress gravity if the next step would penetrate the sphere.
	__vector4 vNoGravity = __vrlimi(vNewVertOut_, __vspltisb(0), 1, 0);
	__vector4 vNextDelta = __vsubfp(__vaddfp(vNewVertOut_, vGravity_), vCenter_);
	VMXVector4LengthEstimateInlined(vZero_, vNextDelta, vLength, vInverseLength);
	vNewVertOut_ = __vsel(vNewVertOut_, vNoGravity, __vcmpgtfp(vRadius_, vLength));
}











void TRndClothMesh::ApplySphereConstraintsPrivate(const TRndClothMeshSphere* pConstraint) // FUNCTION: SHH360 0x82986dc0
{
}



































































































































































































































































void TRndClothMesh::ApplySphereConstraints() // FUNCTION: SHH360 0x82986dc8
{
}















































void TRndClothMesh::ApplyCapsuleConstraintPrivate(const TRndClothMeshCapsule* pConstraint) // FUNCTION: SHH360 0x82986dd0
{
}
















































































































































































































































































void TRndClothMesh::ApplyCapsuleConstraints() // FUNCTION: SHH360 0x82986dd8
{
}


















static __forceinline void ApplyTaperedCapsuleConstraintPrivateInlined(const __vector4& vZero,
	const __vector4& vRadius0, const __vector4& vRadius1, const __vector4& vEndPoint, const __vector4& vAxisNormalized,
	const __vector4& vInverseLength, const __vector4& vCapLength, const __vector4& vNewVert, __vector4& vNewVertOut,
	const __vector4& vNormal, const __vector4& vGravity) // FUNCTION: SHH360 0x82986de0 static ApplyTaperedCapsuleConstraintPrivateInlined
{

	__vector4 vDelta = __vsubfp(vNewVert, vEndPoint);
	__vector4 vScale = __vmsum3fp(vDelta, vAxisNormalized);
	vScale = __vmaxfp(vZero, __vminfp(vScale, vCapLength));

	__vector4 vCenter = __vmaddfp(vAxisNormalized, vScale, vEndPoint);
	__vector4 vAmount = __vmulfp(vScale, vInverseLength);
	__vector4 vRadius = __vmaddfp(__vsubfp(vRadius1, vRadius0), vAmount, vRadius0);





	SphereConstraintVectorizedInlined(vNewVert, vNewVertOut, vCenter, vRadius, vZero, vNormal, vGravity);
}


void TRndClothMesh::ApplyTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint,
	bool bCapsuleExitingCorrection) // FUNCTION: SHH360 0x82986ee0
{

	TRndClothMeshVector* __restrict pNewPositions = m_pNewPositions;
	TRndClothMeshVector* __restrict pNormals = m_pNormals;


	__dcbt(0, m_pNewPositions);
	__dcbt(0, m_pNormals);
	__dcbt(128, m_pNewPositions);
	__dcbt(128, m_pNormals);


	__vector4 vZero = __vspltisw(0);










	const unsigned int sizeOfVector = sizeof(TRndClothMeshVector);
	const unsigned int batchSize = 16;


	const unsigned int numOfVerticesToBatch = (m_numOfVertices / batchSize) * batchSize;


	const unsigned int i00 = 0 * sizeOfVector;
	const unsigned int i01 = 1 * sizeOfVector;
	const unsigned int i02 = 2 * sizeOfVector;
	const unsigned int i03 = 3 * sizeOfVector;
	const unsigned int i04 = 4 * sizeOfVector;
	const unsigned int i05 = 5 * sizeOfVector;
	const unsigned int i06 = 6 * sizeOfVector;
	const unsigned int i07 = 7 * sizeOfVector;
	const unsigned int i08 = 8 * sizeOfVector;
	const unsigned int i09 = 9 * sizeOfVector;
	const unsigned int i10 = 10 * sizeOfVector;
	const unsigned int i11 = 11 * sizeOfVector;
	const unsigned int i12 = 12 * sizeOfVector;
	const unsigned int i13 = 13 * sizeOfVector;
	const unsigned int i14 = 14 * sizeOfVector;
	const unsigned int i15 = 15 * sizeOfVector;


	const unsigned int byteOffsetToNormal00 = i00;
	const unsigned int byteOffsetToNormal01 = i01;
	const unsigned int byteOffsetToNormal02 = i02;
	const unsigned int byteOffsetToNormal03 = i03;
	const unsigned int byteOffsetToNormal04 = i04;
	const unsigned int byteOffsetToNormal05 = i05;
	const unsigned int byteOffsetToNormal06 = i06;
	const unsigned int byteOffsetToNormal07 = i07;
	const unsigned int byteOffsetToNormal08 = i08;
	const unsigned int byteOffsetToNormal09 = i09;
	const unsigned int byteOffsetToNormal10 = i10;
	const unsigned int byteOffsetToNormal11 = i11;
	const unsigned int byteOffsetToNormal12 = i12;
	const unsigned int byteOffsetToNormal13 = i13;
	const unsigned int byteOffsetToNormal14 = i14;
	const unsigned int byteOffsetToNormal15 = i15;


	__vector4 vCenter0 = __lvx(pConstraint, 0);
	__vector4 vRadius0 = __vspltw(vCenter0, 3);
	__vector4 vCenter1 = __lvx(pConstraint, sizeOfVector);
	__vector4 vRadius1 = __vspltw(vCenter1, 3);


	__vector4 vEndPoint = vCenter0;
	__vector4 vAxis = __vsubfp(vCenter1, vCenter0);
	__vector4 vCapLength = __vmsum3fp(vAxis, vAxis);
	__vector4 vInverseLength = __vrsqrtefp(vCapLength);



	__vector4 vConstants = __lvx(&m_vConstants, 0);
	__vector4 vGravity = __vspltisw(0);
	vGravity.y = vConstants.x;


	vCapLength = __vmulfp(vCapLength, vInverseLength);
	vAxis = __vmulfp(vAxis, vInverseLength);


	for (unsigned int j = 0; j < numOfVerticesToBatch; j += batchSize)
	{

		__dcbt(128, m_pNewPositions);
		__dcbt(128, m_pNormals);
		__dcbt(256, m_pNewPositions);
		__dcbt(256, m_pNormals);


















		__vector4 vNewPos00 = __lvx(pNewPositions, i00);
		__vector4 vNewPos01 = __lvx(pNewPositions, i01);
		__vector4 vNewPos02 = __lvx(pNewPositions, i02);
		__vector4 vNewPos03 = __lvx(pNewPositions, i03);
		__vector4 vNewPos04 = __lvx(pNewPositions, i04);
		__vector4 vNewPos05 = __lvx(pNewPositions, i05);
		__vector4 vNewPos06 = __lvx(pNewPositions, i06);
		__vector4 vNewPos07 = __lvx(pNewPositions, i07);
		__vector4 vNewPos08 = __lvx(pNewPositions, i08);
		__vector4 vNewPos09 = __lvx(pNewPositions, i09);
		__vector4 vNewPos10 = __lvx(pNewPositions, i10);
		__vector4 vNewPos11 = __lvx(pNewPositions, i11);
		__vector4 vNewPos12 = __lvx(pNewPositions, i12);
		__vector4 vNewPos13 = __lvx(pNewPositions, i13);
		__vector4 vNewPos14 = __lvx(pNewPositions, i14);
		__vector4 vNewPos15 = __lvx(pNewPositions, i15);


		__vector4 vNormal00 = __lvx(pNormals, byteOffsetToNormal00);
		__vector4 vNormal01 = __lvx(pNormals, byteOffsetToNormal01);
		__vector4 vNormal02 = __lvx(pNormals, byteOffsetToNormal02);
		__vector4 vNormal03 = __lvx(pNormals, byteOffsetToNormal03);
		__vector4 vNormal04 = __lvx(pNormals, byteOffsetToNormal04);
		__vector4 vNormal05 = __lvx(pNormals, byteOffsetToNormal05);
		__vector4 vNormal06 = __lvx(pNormals, byteOffsetToNormal06);
		__vector4 vNormal07 = __lvx(pNormals, byteOffsetToNormal07);
		__vector4 vNormal08 = __lvx(pNormals, byteOffsetToNormal08);
		__vector4 vNormal09 = __lvx(pNormals, byteOffsetToNormal09);
		__vector4 vNormal10 = __lvx(pNormals, byteOffsetToNormal10);
		__vector4 vNormal11 = __lvx(pNormals, byteOffsetToNormal11);
		__vector4 vNormal12 = __lvx(pNormals, byteOffsetToNormal12);
		__vector4 vNormal13 = __lvx(pNormals, byteOffsetToNormal13);
		__vector4 vNormal14 = __lvx(pNormals, byteOffsetToNormal14);
		__vector4 vNormal15 = __lvx(pNormals, byteOffsetToNormal15);


		__vector4 vNewVertOut00;
		__vector4 vNewVertOut01;
		__vector4 vNewVertOut02;
		__vector4 vNewVertOut03;
		__vector4 vNewVertOut04;
		__vector4 vNewVertOut05;
		__vector4 vNewVertOut06;
		__vector4 vNewVertOut07;
		__vector4 vNewVertOut08;
		__vector4 vNewVertOut09;
		__vector4 vNewVertOut10;
		__vector4 vNewVertOut11;
		__vector4 vNewVertOut12;
		__vector4 vNewVertOut13;
		__vector4 vNewVertOut14;
		__vector4 vNewVertOut15;


		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos00, vNewVertOut00, vNormal00, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos01, vNewVertOut01, vNormal01, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos02, vNewVertOut02, vNormal02, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos03, vNewVertOut03, vNormal03, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos04, vNewVertOut04, vNormal04, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos05, vNewVertOut05, vNormal05, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos06, vNewVertOut06, vNormal06, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos07, vNewVertOut07, vNormal07, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos08, vNewVertOut08, vNormal08, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos09, vNewVertOut09, vNormal09, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos10, vNewVertOut10, vNormal10, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos11, vNewVertOut11, vNormal11, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos12, vNewVertOut12, vNormal12, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos13, vNewVertOut13, vNormal13, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos14, vNewVertOut14, vNormal14, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewPos15, vNewVertOut15, vNormal15, vGravity);


		__stvx(vNewVertOut00, pNewPositions, i00);
		__stvx(vNewVertOut01, pNewPositions, i01);
		__stvx(vNewVertOut02, pNewPositions, i02);
		__stvx(vNewVertOut03, pNewPositions, i03);
		__stvx(vNewVertOut04, pNewPositions, i04);
		__stvx(vNewVertOut05, pNewPositions, i05);
		__stvx(vNewVertOut06, pNewPositions, i06);
		__stvx(vNewVertOut07, pNewPositions, i07);
		__stvx(vNewVertOut08, pNewPositions, i08);
		__stvx(vNewVertOut09, pNewPositions, i09);
		__stvx(vNewVertOut10, pNewPositions, i10);
		__stvx(vNewVertOut11, pNewPositions, i11);
		__stvx(vNewVertOut12, pNewPositions, i12);
		__stvx(vNewVertOut13, pNewPositions, i13);
		__stvx(vNewVertOut14, pNewPositions, i14);
		__stvx(vNewVertOut15, pNewPositions, i15);


		pNewPositions += batchSize;
		pNormals += batchSize;
	}


	for (unsigned int j = numOfVerticesToBatch; j < m_numOfVertices; ++j)
	{


		__vector4 vNewVert0 = __lvx(pNewPositions, 0);


		__vector4 vNormal0 = __lvx(pNormals, 0);
		__vector4 vNewVertOut0;


		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vEndPoint, vAxis, vInverseLength, vCapLength, vNewVert0, vNewVertOut0, vNormal0, vGravity);


		__stvx(vNewVertOut0, pNewPositions, 0);


		++pNewPositions;
		++pNormals;
	}
}



void TRndClothMesh::ApplyTaperedCapsuleConstraints() // FUNCTION: SHH360 0x82987d68
{
	TRndClothMeshTaperedCapsule* pConstraint = m_pTaperedCapsuleConstraints;



	__dcbt(0, pConstraint);
	__dcbt(128, pConstraint);

	for (unsigned int i = 0; i < m_numOfTaperedCapsuleConstraints; ++i)
	{

		ApplyTaperedCapsuleConstraintPrivate(pConstraint, true);


		++pConstraint;
	}
}


static inline void ApplyPlaneConstraintPrivateInlined(const __vector4& vInPosition, __vector4& vOutPosition, // FUNCTION: SHH360 0x82987dc8 static ApplyPlaneConstraintPrivateInlined
	const __vector4& vNormal, const __vector4& vDist, const __vector4& vZero)
{

	__vector4 vDistance = __vsubfp(__vmsum3fp(vInPosition, vNormal), vDist);


	vOutPosition = __vnmsubfp(vNormal, vDistance, vInPosition);


	vOutPosition = __vsel(vInPosition, vOutPosition, __vcmpgtfp(vZero, vDistance));
}

static inline void ApplyTriangleTaperedCapsuleConstraintPrivateInlined( // FUNCTION: SHH360 0x82987e08 static ApplyTriangleTaperedCapsuleConstraintPrivateInlined
	const __vector4& vZero, const __vector4& vRadius0, const __vector4& vRadius1, const __vector4& vEndPoint,
	const __vector4& vAxisNormalized, const __vector4& vInverseLength, const __vector4& vCapLength,
	const __vector4& vNewPos00, const __vector4& vNewPos01, const __vector4& vNewPos02, __vector4& vOutPos01, __vector4& vOutPos02)
{
	// Project the first vertex onto the capsule axis.

	__vector4 vOffset = __vsubfp(vNewPos00, vEndPoint);
	__vector4 vProjection = __vmsum3fp(vOffset, vAxisNormalized);
	vProjection = __vmaxfp(vZero, __vminfp(vProjection, vCapLength));

	__vector4 vCenter = __vmaddfp(vAxisNormalized, vProjection, vEndPoint);
	__vector4 vAmount = __vmulfp(vProjection, vInverseLength);
	__vector4 vRadius = __vmaddfp(__vsubfp(vRadius1, vRadius0), vAmount, vRadius0);


	__vector4 vNormal = __vsubfp(vNewPos00, vCenter);
	__vector4 vLengthSquared = __vmsum3fp(vNormal, vNormal);
	__vector4 vInvLength = __vsel(vZero, __vrsqrtefp(vLengthSquared), __vcmpgtfp(vLengthSquared, vZero));

	vNormal = __vmulfp(vNormal, vInvLength);



	// Constrain the other two vertices to the tangent plane.
	__vector4 vPoint = __vmaddfp(vNormal, vRadius, vCenter);
	__vector4 vDist = __vmsum3fp(vNormal, vPoint);








	ApplyPlaneConstraintPrivateInlined(vNewPos01, vOutPos01, vNormal, vDist, vZero);
	ApplyPlaneConstraintPrivateInlined(vNewPos02, vOutPos02, vNormal, vDist, vZero);


	vOutPos01 = __vrlimi(vOutPos01, vNewPos01, 1, 0);
	vOutPos02 = __vrlimi(vOutPos02, vNewPos02, 1, 0);


	__vector4 vValid = __vcmpgtfp(vLengthSquared, vZero);
	vOutPos01 = __vsel(vNewPos01, vOutPos01, vValid);
	vOutPos02 = __vsel(vNewPos02, vOutPos02, vValid);
}



void TRndClothMesh::ApplyTriangleTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint) // FUNCTION: SHH360 0x82987f28
{

	TRndClothMeshVector* __restrict pNewPositions = m_pNewPositions;
	TRndClothMeshCollisionTriangle* __restrict pCollisionTriangles = m_pCollisionTriangles;


	__dcbt(0, m_pNewPositions);
	__dcbt(0, m_pCollisionTriangles);
	__dcbt(128, m_pNewPositions);
	__dcbt(128, m_pCollisionTriangles);
	__dcbt(256, m_pNewPositions);
	__dcbt(256, m_pCollisionTriangles);


	const unsigned int sizeOfVector = sizeof(TRndClothMeshVector);




















	__vector4 vCenter0 = __lvx(pConstraint, 0);
	__vector4 vCenter1 = __lvx(pConstraint, 16);

	__vector4 vZero = __vspltisw(0);
	__vector4 vRadius0 = __vspltw(vCenter0, 3);
	__vector4 vRadius1 = __vspltw(vCenter1, 3);

	__vector4 vAxis = __vsubfp(vCenter1, vCenter0);
	__vector4 vLengthSquared = __vmsum3fp(vAxis, vAxis);
	__vector4 vInverseLength = __vrsqrtefp(vLengthSquared);
	__vector4 vCapLength = __vmulfp(vLengthSquared, vInverseLength);
	__vector4 vAxisNormalized = __vmulfp(vAxis, vInverseLength);








	for (unsigned int i = 0; i < m_numOfCollisionTriangles; ++i)
	{

		const unsigned int i00 = pCollisionTriangles->m_indices[0] * sizeOfVector;
		const unsigned int i01 = pCollisionTriangles->m_indices[1] * sizeOfVector;
		const unsigned int i02 = pCollisionTriangles->m_indices[2] * sizeOfVector;





		__vector4 vNewPos00 = __lvx(pNewPositions, i00);
		__vector4 vNewPos01 = __lvx(pNewPositions, i01);
		__vector4 vNewPos02 = __lvx(pNewPositions, i02);

		__vector4 vOutPos01;
		__vector4 vOutPos02;

		ApplyTriangleTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0,
			vAxisNormalized, vInverseLength, vCapLength, vNewPos00, vNewPos01, vNewPos02, vOutPos01, vOutPos02);


		__stvx(vOutPos01, pNewPositions, i01);
		__stvx(vOutPos02, pNewPositions, i02);


		++pCollisionTriangles;
	}
}




void TRndClothMesh::ApplyTriangleTaperedCapsuleConstraints() // FUNCTION: SHH360 0x82988058
{
	TRndClothMeshTaperedCapsule* pConstraint = m_pTriangleTaperedCapsuleConstraints;



	__dcbt(0, pConstraint);
	__dcbt(128, pConstraint);

	for (unsigned int i = 0; i < m_numOfTriangleTaperedCapsuleConstraints; ++i)
	{

		ApplyTriangleTaperedCapsuleConstraintPrivate(pConstraint);


		++pConstraint;
	}
}





// Macro name inferred. Project onto the capsule axis before interpolating the radius.
// All sixteen vertices share the same projection and sphere temporaries.
#define APPLY_EXTERNAL_CAPSULE(vert, outVert) \
	vDelta = __vsubfp(vert, vEndPoint); \
	vScale = __vmulfp(__vmsum3fp(vDelta, vAxis), __vrefp(__vmsum3fp(vAxis, vAxis))); \
	vScale = __vmaxfp(vZero, __vminfp(vScale, vCapLength)); \
	vCenter = __vmaddfp(vAxis, vScale, vEndPoint); \
	vAmount = __vmulfp(vScale, vInverseLength); \
	vRadius = XMVectorLerp(vRadius0, vRadius1, vAmount.x); \
	vSphereDelta_ = __vsubfp(vert, vCenter); \
	VMXVector4LengthEstimate(vSphereDelta_, vSphereLength_, vSphereRecpLength_); \
	vSphereVertNew_ = __vmaddfp(__vmulfp(vRadius, vSphereRecpLength_), vSphereDelta_, vCenter); \
	outVert = __vsel(vert, vSphereVertNew_, __vcmpgtfp(vSphereLength_, vZero)); \
	outVert = __vsel(vert, outVert, __vcmpgtfp(vRadius, vSphereLength_))





























void TRndClothMesh::ApplyExternalTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint) // FUNCTION: SHH360 0x829880b0
{

	TRndClothMeshVector* __restrict pVertices = m_pNewPositions;


	__dcbt(0, pVertices);
	__dcbt(128, pVertices);


	__vector4 vZero = __vspltisw(0);
	__vector4 vDelta, vScale;
	__vector4 vCenter, vAmount, vRadius;

	__vector4 vSphereDelta_;
	__vector4 vSphereLength_, vSphereRecpLength_;
	__vector4 vSphereVertNew_;




	const unsigned int sizeOfSimVert = sizeof(TRndClothMeshVector);
	const unsigned int batchSize = 16;


	const unsigned int numOfVerticesToBatch = (m_numOfVertices / batchSize) * batchSize;


	const unsigned int i00 = 0 * sizeOfSimVert;
	const unsigned int i01 = 1 * sizeOfSimVert;
	const unsigned int i02 = 2 * sizeOfSimVert;
	const unsigned int i03 = 3 * sizeOfSimVert;
	const unsigned int i04 = 4 * sizeOfSimVert;
	const unsigned int i05 = 5 * sizeOfSimVert;
	const unsigned int i06 = 6 * sizeOfSimVert;
	const unsigned int i07 = 7 * sizeOfSimVert;
	const unsigned int i08 = 8 * sizeOfSimVert;
	const unsigned int i09 = 9 * sizeOfSimVert;
	const unsigned int i10 = 10 * sizeOfSimVert;
	const unsigned int i11 = 11 * sizeOfSimVert;
	const unsigned int i12 = 12 * sizeOfSimVert;
	const unsigned int i13 = 13 * sizeOfSimVert;
	const unsigned int i14 = 14 * sizeOfSimVert;
	const unsigned int i15 = 15 * sizeOfSimVert;


	__vector4 vCenter0 = __lvx(pConstraint, 0);
	__vector4 vRadius0 = __vspltw(vCenter0, 3);
	__vector4 vCenter1 = __lvx(pConstraint, sizeOfSimVert);
	__vector4 vRadius1 = __vspltw(vCenter1, 3);


	__vector4 vEndPoint = vCenter0;
	__vector4 vAxis = __vsubfp(vCenter1, vCenter0);
	__vector4 vCapLength = __vmsum3fp(vAxis, vAxis);
	__vector4 vInverseLength = __vrsqrtefp(vCapLength);



	vCapLength = __vmulfp(vCapLength, vInverseLength);
	vAxis = __vmulfp(vAxis, vInverseLength);


	vInverseLength = __vrefp(vCapLength);





	for (unsigned int j = 0; j < numOfVerticesToBatch; j += batchSize)
	{

		__dcbt(128, pVertices);
		__dcbt(256, pVertices);



















		__vector4 vVert00 = __lvx(pVertices, i00);
		__vector4 vVert01 = __lvx(pVertices, i01);
		__vector4 vVert02 = __lvx(pVertices, i02);
		__vector4 vVert03 = __lvx(pVertices, i03);
		__vector4 vVert04 = __lvx(pVertices, i04);
		__vector4 vVert05 = __lvx(pVertices, i05);
		__vector4 vVert06 = __lvx(pVertices, i06);
		__vector4 vVert07 = __lvx(pVertices, i07);
		__vector4 vVert08 = __lvx(pVertices, i08);
		__vector4 vVert09 = __lvx(pVertices, i09);
		__vector4 vVert10 = __lvx(pVertices, i10);
		__vector4 vVert11 = __lvx(pVertices, i11);
		__vector4 vVert12 = __lvx(pVertices, i12);
		__vector4 vVert13 = __lvx(pVertices, i13);
		__vector4 vVert14 = __lvx(pVertices, i14);
		__vector4 vVert15 = __lvx(pVertices, i15);


		__vector4 vVertOut00;
		__vector4 vVertOut01;
		__vector4 vVertOut02;
		__vector4 vVertOut03;
		__vector4 vVertOut04;
		__vector4 vVertOut05;
		__vector4 vVertOut06;
		__vector4 vVertOut07;
		__vector4 vVertOut08;
		__vector4 vVertOut09;
		__vector4 vVertOut10;
		__vector4 vVertOut11;
		__vector4 vVertOut12;
		__vector4 vVertOut13;
		__vector4 vVertOut14;
		__vector4 vVertOut15;


		APPLY_EXTERNAL_CAPSULE(vVert00, vVertOut00);
		APPLY_EXTERNAL_CAPSULE(vVert01, vVertOut01);
		APPLY_EXTERNAL_CAPSULE(vVert02, vVertOut02);
		APPLY_EXTERNAL_CAPSULE(vVert03, vVertOut03);
		APPLY_EXTERNAL_CAPSULE(vVert04, vVertOut04);
		APPLY_EXTERNAL_CAPSULE(vVert05, vVertOut05);
		APPLY_EXTERNAL_CAPSULE(vVert06, vVertOut06);
		APPLY_EXTERNAL_CAPSULE(vVert07, vVertOut07);
		APPLY_EXTERNAL_CAPSULE(vVert08, vVertOut08);
		APPLY_EXTERNAL_CAPSULE(vVert09, vVertOut09);
		APPLY_EXTERNAL_CAPSULE(vVert10, vVertOut10);
		APPLY_EXTERNAL_CAPSULE(vVert11, vVertOut11);
		APPLY_EXTERNAL_CAPSULE(vVert12, vVertOut12);
		APPLY_EXTERNAL_CAPSULE(vVert13, vVertOut13);
		APPLY_EXTERNAL_CAPSULE(vVert14, vVertOut14);
		APPLY_EXTERNAL_CAPSULE(vVert15, vVertOut15);


		__stvx(vVertOut00, pVertices, i00);
		__stvx(vVertOut01, pVertices, i01);
		__stvx(vVertOut02, pVertices, i02);
		__stvx(vVertOut03, pVertices, i03);
		__stvx(vVertOut04, pVertices, i04);
		__stvx(vVertOut05, pVertices, i05);
		__stvx(vVertOut06, pVertices, i06);
		__stvx(vVertOut07, pVertices, i07);
		__stvx(vVertOut08, pVertices, i08);
		__stvx(vVertOut09, pVertices, i09);
		__stvx(vVertOut10, pVertices, i10);
		__stvx(vVertOut11, pVertices, i11);
		__stvx(vVertOut12, pVertices, i12);
		__stvx(vVertOut13, pVertices, i13);
		__stvx(vVertOut14, pVertices, i14);
		__stvx(vVertOut15, pVertices, i15);


		pVertices += batchSize;
	}


	for (unsigned int j = numOfVerticesToBatch; j < m_numOfVertices; ++j)
	{


		__vector4 vVert0 = __lvx(pVertices, 0);
		__vector4 vVertOut0;




		APPLY_EXTERNAL_CAPSULE(vVert0, vVertOut0);


		__stvx(vVertOut0, pVertices, 0);


		++pVertices;
	}
}
#undef APPLY_EXTERNAL_CAPSULE



void TRndClothMesh::ApplyExternalTaperedCapsuleConstraints() // FUNCTION: SHH360 0x82988b68
{

	for (unsigned int i = 0; i < m_numOfExternalTaperedCapsules; ++i)
	{
		const TRndClothMeshExternalTaperedCapsule& capsule = m_externalTaperedCapsules[i];
		TRndClothMeshTaperedCapsule taperedCapsule;
		taperedCapsule.m_center0X = capsule.m_currentPosition0.x;
		taperedCapsule.m_center0Y = capsule.m_currentPosition0.y;
		taperedCapsule.m_center0Z = capsule.m_currentPosition0.z;
		taperedCapsule.m_center1X = capsule.m_currentPosition1.x;
		taperedCapsule.m_center1Y = capsule.m_currentPosition1.y;
		taperedCapsule.m_center1Z = capsule.m_currentPosition1.z;
		taperedCapsule.m_radius0 = capsule.m_radius0;
		taperedCapsule.m_radius1 = capsule.m_radius1;

		ApplyTriangleTaperedCapsuleConstraintPrivate(&taperedCapsule);
	}
}






static __forceinline void ApplyEdgeConstraintPrivateInlined(const __vector4& vConstraint, const __vector4& vInVert0,
	const __vector4& vInVert1, __vector4& vNewVert0, __vector4& vNewVert1, const __vector4& vZero,
	const __vector4& v0_5_scale) // FUNCTION: SHH360 0x82988c00 static ApplyEdgeConstraintPrivateInlined
{

	__vector4 vDelta = __vsubfp(vInVert1, vInVert0);
	__vector4 vLength, vInverseLength;
	VMXVector4LengthEstimate(vDelta, vLength, vInverseLength);

	__vector4 vRestLength = __vspltw(vConstraint, 0);
	__vector4 vBias0 = __vspltw(vConstraint, 1);
	__vector4 vBias1 = __vspltw(vConstraint, 2);

	__vector4 vDiff = __vmulfp(__vsubfp(vLength, vRestLength), vInverseLength);
	__vector4 vCorrection = __vmulfp(__vmulfp(vDiff, v0_5_scale), vDelta);
	vCorrection = __vsel(vZero, vCorrection, __vcmpgtfp(vLength, vZero));





	vNewVert0 = __vmaddfp(vCorrection, vBias0, vInVert0);
	vNewVert1 = __vnmsubfp(vCorrection, vBias1, vInVert1);
}



void TRndClothMesh::ApplyEdgeConstraints() // FUNCTION: SHH360 0x82988c68
{
	TRndClothMeshConstraint* __restrict pConstraints = m_pEdgeConstraints;
	TRndClothMeshVector* __restrict pPositions = m_pNewPositions;


	__dcbt(0, pConstraints);
	__dcbt(128, pConstraints);





	const unsigned int batchSize = 8;

	ASSERTMSG(( m_numOfEdgeConstraints % batchSize ) == 0, "The number of edge constraints does not match up exactly with the batch size! Please re-export the cloth mesh and/or tell Khoi");




	__vector4 vConstants = __lvx(&m_vConstants, 0);
	__vector4 v0_5_scale = __vspltw(vConstants, 2);
	__vector4 vZero = __vspltisw(0);








	for (unsigned int i = 0; i < m_numOfEdgeConstraints; i += batchSize)
	{

		__dcbt(128, pConstraints);


		TRndClothMeshVector* pVert00 = &pPositions[pConstraints[0].m_index0];
		TRndClothMeshVector* pVert01 = &pPositions[pConstraints[0].m_index1];
		TRndClothMeshVector* pVert10 = &pPositions[pConstraints[1].m_index0];
		TRndClothMeshVector* pVert11 = &pPositions[pConstraints[1].m_index1];
		TRndClothMeshVector* pVert20 = &pPositions[pConstraints[2].m_index0];
		TRndClothMeshVector* pVert21 = &pPositions[pConstraints[2].m_index1];
		TRndClothMeshVector* pVert30 = &pPositions[pConstraints[3].m_index0];
		TRndClothMeshVector* pVert31 = &pPositions[pConstraints[3].m_index1];
		TRndClothMeshVector* pVert40 = &pPositions[pConstraints[4].m_index0];
		TRndClothMeshVector* pVert41 = &pPositions[pConstraints[4].m_index1];
		TRndClothMeshVector* pVert50 = &pPositions[pConstraints[5].m_index0];
		TRndClothMeshVector* pVert51 = &pPositions[pConstraints[5].m_index1];
		TRndClothMeshVector* pVert60 = &pPositions[pConstraints[6].m_index0];
		TRndClothMeshVector* pVert61 = &pPositions[pConstraints[6].m_index1];
		TRndClothMeshVector* pVert70 = &pPositions[pConstraints[7].m_index0];
		TRndClothMeshVector* pVert71 = &pPositions[pConstraints[7].m_index1];

		__vector4 vVert00 = __lvx(pVert00, 0);
		__vector4 vVert01 = __lvx(pVert01, 0);
		__vector4 vVert10 = __lvx(pVert10, 0);
		__vector4 vVert11 = __lvx(pVert11, 0);
		__vector4 vVert20 = __lvx(pVert20, 0);
		__vector4 vVert21 = __lvx(pVert21, 0);
		__vector4 vVert30 = __lvx(pVert30, 0);
		__vector4 vVert31 = __lvx(pVert31, 0);
		__vector4 vVert40 = __lvx(pVert40, 0);
		__vector4 vVert41 = __lvx(pVert41, 0);
		__vector4 vVert50 = __lvx(pVert50, 0);
		__vector4 vVert51 = __lvx(pVert51, 0);
		__vector4 vVert60 = __lvx(pVert60, 0);
		__vector4 vVert61 = __lvx(pVert61, 0);
		__vector4 vVert70 = __lvx(pVert70, 0);
		__vector4 vVert71 = __lvx(pVert71, 0);
		__vector4 vConstraint00 = __lvx(pConstraints, 0);
		__vector4 vConstraint01 = __lvx(pConstraints, 16);
		__vector4 vConstraint02 = __lvx(pConstraints, 32);
		__vector4 vConstraint03 = __lvx(pConstraints, 48);
		__vector4 vConstraint04 = __lvx(pConstraints, 64);
		__vector4 vConstraint05 = __lvx(pConstraints, 80);
		__vector4 vConstraint06 = __lvx(pConstraints, 96);
		__vector4 vConstraint07 = __lvx(pConstraints, 112);


		__vector4 vNewVert00, vNewVert01;
		__vector4 vNewVert10, vNewVert11;
		__vector4 vNewVert20, vNewVert21;
		__vector4 vNewVert30, vNewVert31;
		__vector4 vNewVert40, vNewVert41;
		__vector4 vNewVert50, vNewVert51;
		__vector4 vNewVert60, vNewVert61;
		__vector4 vNewVert70, vNewVert71;





		ApplyEdgeConstraintPrivateInlined(vConstraint00, vVert00, vVert01, vNewVert00, vNewVert01, vZero, v0_5_scale);
		ApplyEdgeConstraintPrivateInlined(vConstraint01, vVert10, vVert11, vNewVert10, vNewVert11, vZero, v0_5_scale);
		ApplyEdgeConstraintPrivateInlined(vConstraint02, vVert20, vVert21, vNewVert20, vNewVert21, vZero, v0_5_scale);
		ApplyEdgeConstraintPrivateInlined(vConstraint03, vVert30, vVert31, vNewVert30, vNewVert31, vZero, v0_5_scale);
		ApplyEdgeConstraintPrivateInlined(vConstraint04, vVert40, vVert41, vNewVert40, vNewVert41, vZero, v0_5_scale);
		ApplyEdgeConstraintPrivateInlined(vConstraint05, vVert50, vVert51, vNewVert50, vNewVert51, vZero, v0_5_scale);
		ApplyEdgeConstraintPrivateInlined(vConstraint06, vVert60, vVert61, vNewVert60, vNewVert61, vZero, v0_5_scale);
		ApplyEdgeConstraintPrivateInlined(vConstraint07, vVert70, vVert71, vNewVert70, vNewVert71, vZero, v0_5_scale);




		__stvx(vNewVert00, pVert00, 0);
		__stvx(vNewVert01, pVert01, 0);
		__stvx(vNewVert10, pVert10, 0);
		__stvx(vNewVert11, pVert11, 0);
		__stvx(vNewVert20, pVert20, 0);
		__stvx(vNewVert21, pVert21, 0);
		__stvx(vNewVert30, pVert30, 0);
		__stvx(vNewVert31, pVert31, 0);
		__stvx(vNewVert40, pVert40, 0);
		__stvx(vNewVert41, pVert41, 0);
		__stvx(vNewVert50, pVert50, 0);
		__stvx(vNewVert51, pVert51, 0);
		__stvx(vNewVert60, pVert60, 0);
		__stvx(vNewVert61, pVert61, 0);
		__stvx(vNewVert70, pVert70, 0);
		__stvx(vNewVert71, pVert71, 0);






		pConstraints += batchSize;
	}
}




void TRndClothMesh::ApplyBoundConstraints() // FUNCTION: SHH360 0x82989120
{
	TRndClothMeshVector* pPositions = m_pNewPositions;
	TRndClothMeshConstraint* pConstraint = m_pBoundConstraints;


	__vector4 vAmount = {0.5f, 0.5f, 0.5f, 0.5f};

	for (unsigned int i = m_numOfBoundConstraints; i; --i, ++pConstraint)
	{
		TRndClothMeshVector* pPos0 = &pPositions[pConstraint->m_index0];
		TRndClothMeshVector* pPos1 = &pPositions[pConstraint->m_index1];


		__vector4 vPos0 = __lvx(pPos0, 0);
		__vector4 vPos1 = __lvx(pPos1, 0);




		__vector4 vPos = __vmaddfp(__vsubfp(vPos1, vPos0), vAmount, vPos0);



		__stvx(vPos, pPos0, 0);


		__stvx(vPos, pPos1, 0);
	}
}

static __forceinline void ApplyStiffConstraintPrivate(const __vector4& vConstraint, const __vector4& vInVert0,
	const __vector4& vInVert1, __vector4& vNewVert0, __vector4& vNewVert1, const __vector4& vZero,
	const __vector4& v0_5_scale) // FUNCTION: SHH360 0x829891a0 static ApplyStiffConstraintPrivate
{

	__vector4 vDelta = __vsubfp(vInVert1, vInVert0);
	__vector4 vLength, vInverseLength;
	VMXVector4LengthEstimate(vDelta, vLength, vInverseLength);

	__vector4 vRestLength = __vspltw(vConstraint, 0);
	__vector4 vBias0 = __vspltw(vConstraint, 1);
	__vector4 vBias1 = __vspltw(vConstraint, 2);

	__vector4 vDiff = __vmulfp(__vsubfp(vLength, vRestLength), vInverseLength);
	__vector4 vCorrection = __vmulfp(__vmulfp(vDiff, v0_5_scale), vDelta);
	vCorrection = __vsel(vZero, vCorrection, __vcmpgtfp(vLength, vZero));


	vCorrection = __vsel(vZero, vCorrection, __vcmpgtfp(vRestLength, vLength));





	vNewVert0 = __vmaddfp(vCorrection, vBias0, vInVert0);
	vNewVert1 = __vnmsubfp(vCorrection, vBias1, vInVert1);
}



void TRndClothMesh::ApplyStiffConstraints() // FUNCTION: SHH360 0x82989218
{
	TRndClothMeshConstraint* __restrict pConstraints = m_pStiffConstraints;
	TRndClothMeshVector* __restrict pPositions = m_pNewPositions;


	__dcbt(0, pConstraints);
	__dcbt(128, pConstraints);





	const unsigned int batchSize = 8;

	ASSERTMSG(( m_numOfStiffConstraints % batchSize ) == 0, "The number of stiff constraints does not match up exactly with the batch size! Please re-export the cloth mesh and/or tell Khoi");




	__vector4 vConstants = __lvx(&m_vConstants, 0);
	__vector4 v0_5_scale = __vspltw(vConstants, 2);
	__vector4 vZero = __vspltisw(0);








	for (unsigned int i = 0; i < m_numOfStiffConstraints; i += batchSize)
	{

		__dcbt(128, pConstraints);


		TRndClothMeshVector* pVert00 = &pPositions[pConstraints[0].m_index0];
		TRndClothMeshVector* pVert01 = &pPositions[pConstraints[0].m_index1];
		TRndClothMeshVector* pVert10 = &pPositions[pConstraints[1].m_index0];
		TRndClothMeshVector* pVert11 = &pPositions[pConstraints[1].m_index1];
		TRndClothMeshVector* pVert20 = &pPositions[pConstraints[2].m_index0];
		TRndClothMeshVector* pVert21 = &pPositions[pConstraints[2].m_index1];
		TRndClothMeshVector* pVert30 = &pPositions[pConstraints[3].m_index0];
		TRndClothMeshVector* pVert31 = &pPositions[pConstraints[3].m_index1];
		TRndClothMeshVector* pVert40 = &pPositions[pConstraints[4].m_index0];
		TRndClothMeshVector* pVert41 = &pPositions[pConstraints[4].m_index1];
		TRndClothMeshVector* pVert50 = &pPositions[pConstraints[5].m_index0];
		TRndClothMeshVector* pVert51 = &pPositions[pConstraints[5].m_index1];
		TRndClothMeshVector* pVert60 = &pPositions[pConstraints[6].m_index0];
		TRndClothMeshVector* pVert61 = &pPositions[pConstraints[6].m_index1];
		TRndClothMeshVector* pVert70 = &pPositions[pConstraints[7].m_index0];
		TRndClothMeshVector* pVert71 = &pPositions[pConstraints[7].m_index1];

		__vector4 vVert00 = __lvx(pVert00, 0);
		__vector4 vVert01 = __lvx(pVert01, 0);
		__vector4 vVert10 = __lvx(pVert10, 0);
		__vector4 vVert11 = __lvx(pVert11, 0);
		__vector4 vVert20 = __lvx(pVert20, 0);
		__vector4 vVert21 = __lvx(pVert21, 0);
		__vector4 vVert30 = __lvx(pVert30, 0);
		__vector4 vVert31 = __lvx(pVert31, 0);
		__vector4 vVert40 = __lvx(pVert40, 0);
		__vector4 vVert41 = __lvx(pVert41, 0);
		__vector4 vVert50 = __lvx(pVert50, 0);
		__vector4 vVert51 = __lvx(pVert51, 0);
		__vector4 vVert60 = __lvx(pVert60, 0);
		__vector4 vVert61 = __lvx(pVert61, 0);
		__vector4 vVert70 = __lvx(pVert70, 0);
		__vector4 vVert71 = __lvx(pVert71, 0);
		__vector4 vConstraint00 = __lvx(pConstraints, 0);
		__vector4 vConstraint01 = __lvx(pConstraints, 16);
		__vector4 vConstraint02 = __lvx(pConstraints, 32);
		__vector4 vConstraint03 = __lvx(pConstraints, 48);
		__vector4 vConstraint04 = __lvx(pConstraints, 64);
		__vector4 vConstraint05 = __lvx(pConstraints, 80);
		__vector4 vConstraint06 = __lvx(pConstraints, 96);
		__vector4 vConstraint07 = __lvx(pConstraints, 112);


		__vector4 vNewVert00, vNewVert01;
		__vector4 vNewVert10, vNewVert11;
		__vector4 vNewVert20, vNewVert21;
		__vector4 vNewVert30, vNewVert31;
		__vector4 vNewVert40, vNewVert41;
		__vector4 vNewVert50, vNewVert51;
		__vector4 vNewVert60, vNewVert61;
		__vector4 vNewVert70, vNewVert71;





		ApplyStiffConstraintPrivate(vConstraint00, vVert00, vVert01, vNewVert00, vNewVert01, vZero, v0_5_scale);
		ApplyStiffConstraintPrivate(vConstraint01, vVert10, vVert11, vNewVert10, vNewVert11, vZero, v0_5_scale);
		ApplyStiffConstraintPrivate(vConstraint02, vVert20, vVert21, vNewVert20, vNewVert21, vZero, v0_5_scale);
		ApplyStiffConstraintPrivate(vConstraint03, vVert30, vVert31, vNewVert30, vNewVert31, vZero, v0_5_scale);
		ApplyStiffConstraintPrivate(vConstraint04, vVert40, vVert41, vNewVert40, vNewVert41, vZero, v0_5_scale);
		ApplyStiffConstraintPrivate(vConstraint05, vVert50, vVert51, vNewVert50, vNewVert51, vZero, v0_5_scale);
		ApplyStiffConstraintPrivate(vConstraint06, vVert60, vVert61, vNewVert60, vNewVert61, vZero, v0_5_scale);
		ApplyStiffConstraintPrivate(vConstraint07, vVert70, vVert71, vNewVert70, vNewVert71, vZero, v0_5_scale);




		__stvx(vNewVert00, pVert00, 0);
		__stvx(vNewVert01, pVert01, 0);
		__stvx(vNewVert10, pVert10, 0);
		__stvx(vNewVert11, pVert11, 0);
		__stvx(vNewVert20, pVert20, 0);
		__stvx(vNewVert21, pVert21, 0);
		__stvx(vNewVert30, pVert30, 0);
		__stvx(vNewVert31, pVert31, 0);
		__stvx(vNewVert40, pVert40, 0);
		__stvx(vNewVert41, pVert41, 0);
		__stvx(vNewVert50, pVert50, 0);
		__stvx(vNewVert51, pVert51, 0);
		__stvx(vNewVert60, pVert60, 0);
		__stvx(vNewVert61, pVert61, 0);
		__stvx(vNewVert70, pVert70, 0);
		__stvx(vNewVert71, pVert71, 0);






		pConstraints += batchSize;
	}
}



void TRndClothMesh::UpdateRenderData(bool bNormalizeNormals) // FUNCTION: SHH360 0x82989778
{

	TRndClothMeshVector* __restrict pSimVertBuffer = m_pNewPositions;
	TRndClothMeshVector* __restrict pNormals = m_pNormals;
	TRndClothMeshVector* __restrict pTangents = m_pTangents;
	TRndClothMeshVector* __restrict pBitangents = m_pBitangents;
	TRndClothMeshRenderVertexUV* __restrict pRenderVertexUVs = m_pRenderVertexUVs;
	TRndClothMeshRenderTriangle* __restrict pRenderTriangles = m_pRenderTriangles;




	XMemSet(pNormals, 0, m_numOfVertices * sizeof(TRndClothMeshVector));
	XMemSet(pTangents, 0, m_numOfVertices * sizeof(TRndClothMeshVector));
	XMemSet(pBitangents, 0, m_numOfVertices * sizeof(TRndClothMeshVector));


	__dcbt(0, pRenderTriangles);
	__dcbt(128, pRenderTriangles);


	__vector4 vZero = __vspltisw(0);
	__vector4 vNegOne = __vcfsx(__vspltisb(-1), 0);
	const unsigned int simVertexSize = sizeof(TRndClothMeshVector);
	const unsigned int renderVertUVSize = sizeof(TRndClothMeshRenderVertexUV);








	for (unsigned int i = 0; i < m_numOfRenderTriangles; ++i)
	{

		__dcbt(256, pRenderTriangles);


		unsigned int i0 = pRenderTriangles->m_indices[0];
		unsigned int i1 = pRenderTriangles->m_indices[1];
		unsigned int i2 = pRenderTriangles->m_indices[2];



		unsigned int byteOffsetToNormal0 = i0 * simVertexSize;
		unsigned int byteOffsetToTangent0 = i0 * simVertexSize;
		unsigned int byteOffsetToBitagent0 = i0 * simVertexSize;

		unsigned int byteOffsetToNormal1 = i1 * simVertexSize;
		unsigned int byteOffsetToTangent1 = i1 * simVertexSize;
		unsigned int byteOffsetToBitagent1 = i1 * simVertexSize;

		unsigned int byteOffsetToNormal2 = i2 * simVertexSize;
		unsigned int byteOffsetToTangent2 = i2 * simVertexSize;
		unsigned int byteOffsetToBitagent2 = i2 * simVertexSize;




		__vector4 normal0 = __lvx(pNormals, byteOffsetToNormal0);
		__vector4 tangent0 = __lvx(pTangents, byteOffsetToTangent0);
		__vector4 bitangent0 = __lvx(pBitangents, byteOffsetToBitagent0);

		__vector4 normal1 = __lvx(pNormals, byteOffsetToNormal1);
		__vector4 tangent1 = __lvx(pTangents, byteOffsetToTangent1);
		__vector4 bitangent1 = __lvx(pBitangents, byteOffsetToBitagent1);

		__vector4 normal2 = __lvx(pNormals, byteOffsetToNormal2);
		__vector4 tangent2 = __lvx(pTangents, byteOffsetToTangent2);
		__vector4 bitangent2 = __lvx(pBitangents, byteOffsetToBitagent2);







		__vector4 vSimVert0 = __lvx(pSimVertBuffer, i0 * simVertexSize);
		__vector4 vSimVert1 = __lvx(pSimVertBuffer, i1 * simVertexSize);
		__vector4 vSimVert2 = __lvx(pSimVertBuffer, i2 * simVertexSize);


		__vector4 vDelta1 = __vsubfp(vSimVert1, vSimVert0);
		__vector4 vDelta2 = __vsubfp(vSimVert2, vSimVert0);


		__vector4 vNormal = XMVector3Cross(vDelta2, vDelta1);


		__vector4 uv0 = __lvx(pRenderVertexUVs, i0 * renderVertUVSize);
		__vector4 uv1 = __lvx(pRenderVertexUVs, i1 * renderVertUVSize);
		__vector4 uv2 = __lvx(pRenderVertexUVs, i2 * renderVertUVSize);


		__vector4 s1 = __vsubfp(__vspltw(uv0, 0), __vspltw(uv1, 0));
		__vector4 t1 = __vsubfp(__vspltw(uv0, 1), __vspltw(uv1, 1));
		__vector4 s2 = __vsubfp(__vspltw(uv0, 0), __vspltw(uv2, 0));
		__vector4 t2 = __vsubfp(__vspltw(uv0, 1), __vspltw(uv2, 1));



		__vector4 scale = __vsubfp(__vmulfp(s1, t2), __vmulfp(s2, t1));

		scale = __vsel(__vrefp(scale), vZero, __vcmpeqfp(scale, vZero));


		__vector4 vTangent = __vmulfp(__vaddfp(__vmulfp(t2, vDelta1),
			__vmulfp(__vmulfp(t1, vNegOne), vDelta2)), scale);

		__vector4 vBitangent = __vmulfp(__vaddfp(__vmulfp(__vmulfp(s2, vNegOne), vDelta1),
			__vmulfp(s1, vDelta2)), scale);


		vTangent = __vrlimi(vTangent, __vmulfp(vTangent, vNegOne), 2, 0);
		vBitangent = __vrlimi(vBitangent, __vmulfp(vBitangent, vNegOne), 2, 0);


		normal0 = __vaddfp(normal0, vNormal);
		normal1 = __vaddfp(normal1, vNormal);
		normal2 = __vaddfp(normal2, vNormal);

		tangent0 = __vaddfp(tangent0, vTangent);
		tangent1 = __vaddfp(tangent1, vTangent);
		tangent2 = __vaddfp(tangent2, vTangent);

		bitangent0 = __vaddfp(bitangent0, vBitangent);
		bitangent1 = __vaddfp(bitangent1, vBitangent);
		bitangent2 = __vaddfp(bitangent2, vBitangent);



		__stvx(normal0, pNormals, byteOffsetToNormal0);
		__stvx(tangent0, pTangents, byteOffsetToTangent0);
		__stvx(bitangent0, pBitangents, byteOffsetToBitagent0);

		__stvx(normal1, pNormals, byteOffsetToNormal1);
		__stvx(tangent1, pTangents, byteOffsetToTangent1);
		__stvx(bitangent1, pBitangents, byteOffsetToBitagent1);

		__stvx(normal2, pNormals, byteOffsetToNormal2);
		__stvx(tangent2, pTangents, byteOffsetToTangent2);
		__stvx(bitangent2, pBitangents, byteOffsetToBitagent2);



		++pRenderTriangles;
	}












	if (bNormalizeNormals)
	{
		pNormals = m_pNormals;

		__dcbt(0, pNormals);

		for (unsigned int i = 0; i < m_numOfVertices; ++i)
		{

			__dcbt(256, pNormals);


			__vector4 vNormal = __lvx(pNormals, 0);


			vNormal = __vmulfp(vNormal, __vrsqrtefp(__vmsum3fp(vNormal, vNormal)));


			__stvx(vNormal, pNormals, 0);

			++pNormals;
		}
	}
}



// PackClothBasis is an inferred name. Map the signed basis to color and preserve unsigned occlusion.
// Macro names inferred. Pack the basis as D3DCOLOR and write the unaligned position and normal together.
#define PACK_CLOTH_BASIS(src, dst) \
	dst = __vpermwi(src, VPERMWI_CONST(2, 1, 0, 3)); \
	dst = __vmaddfp(dst, pack[0], pack[1]); \
	dst = __vpkd3d(dst, dst, VPACK_D3DCOLOR, VPACK_32, 0); \
	dst = __vspltw(dst, 3)

#define STORE_CLOTH_VERTEX(position, buffer, offset) \
	__storeunalignedvector(position, (buffer) + (offset))






void TRndClothMesh::RenderToVertexBuffer(unsigned short streamIndex, const TRndVtxFormat* pVtxFormat, void* pVtxBuffer) // FUNCTION: SHH360 0x829899d0
{

	unsigned char* __restrict pOutVertBuffer = static_cast<unsigned char*>(pVtxBuffer);
	TRndClothMeshVector* __restrict pNormals = m_pNormals;
	TRndClothMeshVector* __restrict pTangents = m_pTangents;
	TRndClothMeshVector* __restrict pBitangents = m_pBitangents;
	TRndClothMeshVector* __restrict pSimVertBuffer = m_pNewPositions;


	const unsigned int positionOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_POSITION, 0, 0);
	const unsigned int normalAndAOOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 0);
	const unsigned int bitangentOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_BINORMAL, 0, 0);
	const unsigned int tangentOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TANGENT, 0, 0);
	const unsigned int colorOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_COLOR, 0, 0);



	const unsigned short vertexSize = const_cast<TRndVtxFormat*>(pVtxFormat)->CalculateVtxSizeForStream(0);


	__dcbt(0, pOutVertBuffer);
	__dcbt(0, pNormals);
	__dcbt(0, pTangents);
	__dcbt(0, pBitangents);
	__dcbt(0, pSimVertBuffer);


	const unsigned int sizeOfVector = sizeof(TRndClothMeshVector);
	const unsigned int batchSize = 16;

	const unsigned int numOfVerticesToBatch = (m_numOfVertices / batchSize) * batchSize;


	const unsigned int i00 = 0 * sizeOfVector;
	const unsigned int i01 = 1 * sizeOfVector;
	const unsigned int i02 = 2 * sizeOfVector;
	const unsigned int i03 = 3 * sizeOfVector;
	const unsigned int i04 = 4 * sizeOfVector;
	const unsigned int i05 = 5 * sizeOfVector;
	const unsigned int i06 = 6 * sizeOfVector;
	const unsigned int i07 = 7 * sizeOfVector;
	const unsigned int i08 = 8 * sizeOfVector;
	const unsigned int i09 = 9 * sizeOfVector;
	const unsigned int i10 = 10 * sizeOfVector;
	const unsigned int i11 = 11 * sizeOfVector;
	const unsigned int i12 = 12 * sizeOfVector;
	const unsigned int i13 = 13 * sizeOfVector;
	const unsigned int i14 = 14 * sizeOfVector;
	const unsigned int i15 = 15 * sizeOfVector;


	const unsigned int v00 = 0 * vertexSize;
	const unsigned int v01 = 1 * vertexSize;
	const unsigned int v02 = 2 * vertexSize;
	const unsigned int v03 = 3 * vertexSize;
	const unsigned int v04 = 4 * vertexSize;
	const unsigned int v05 = 5 * vertexSize;
	const unsigned int v06 = 6 * vertexSize;
	const unsigned int v07 = 7 * vertexSize;
	const unsigned int v08 = 8 * vertexSize;
	const unsigned int v09 = 9 * vertexSize;
	const unsigned int v10 = 10 * vertexSize;
	const unsigned int v11 = 11 * vertexSize;
	const unsigned int v12 = 12 * vertexSize;
	const unsigned int v13 = 13 * vertexSize;
	const unsigned int v14 = 14 * vertexSize;
	const unsigned int v15 = 15 * vertexSize;


	const unsigned int byteOffsetToNormal00 = i00;
	const unsigned int byteOffsetToNormal01 = i01;
	const unsigned int byteOffsetToNormal02 = i02;
	const unsigned int byteOffsetToNormal03 = i03;
	const unsigned int byteOffsetToNormal04 = i04;
	const unsigned int byteOffsetToNormal05 = i05;
	const unsigned int byteOffsetToNormal06 = i06;
	const unsigned int byteOffsetToNormal07 = i07;
	const unsigned int byteOffsetToNormal08 = i08;
	const unsigned int byteOffsetToNormal09 = i09;
	const unsigned int byteOffsetToNormal10 = i10;
	const unsigned int byteOffsetToNormal11 = i11;
	const unsigned int byteOffsetToNormal12 = i12;
	const unsigned int byteOffsetToNormal13 = i13;
	const unsigned int byteOffsetToNormal14 = i14;
	const unsigned int byteOffsetToNormal15 = i15;


	// Preserve ambient occlusion in the high byte of the packed normal.


	__vector4 vAOScale = { 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f };



	__vector4 vAOShift = __vslw(__vspltisw(12), __vspltisw(1));


	__vector4 vAOMask = __vor(__vspltisw(15), __vslw(__vspltisw(15), __vspltisw(4)));
	static const __vector4 pack[2] = {
		{ 127.5f / 4194304.0f, 127.5f / 4194304.0f, 127.5f / 4194304.0f, 255.0f / 4194304.0f },
		{ 3.0f + 128.0f / 4194304.0f, 3.0f + 128.0f / 4194304.0f, 3.0f + 128.0f / 4194304.0f, 3.0f } };

	TRndClothMeshVector minVec(5000000.0f, 5000000.0f, 5000000.0f, 5000000.0f);
	__vector4 vMinVertex = __lvx(&minVec, 0);
	__vector4 vMaxVertex = __vmulfp(vMinVertex, __vcfsx(__vspltisb(-1), 0));


	unsigned int vertIndex;
	for (vertIndex = 0; vertIndex < numOfVerticesToBatch; vertIndex += batchSize)
	{

		__dcbt(128, pNormals);
		__dcbt(128, pTangents);
		__dcbt(128, pBitangents);
		__dcbt(128, pSimVertBuffer);
		__dcbt(256, pNormals);
		__dcbt(256, pTangents);
		__dcbt(256, pBitangents);
		__dcbt(256, pSimVertBuffer);



















		__vector4 vNewPos00 = __lvx(pSimVertBuffer, i00);
		__vector4 vNewPos01 = __lvx(pSimVertBuffer, i01);
		__vector4 vNewPos02 = __lvx(pSimVertBuffer, i02);
		__vector4 vNewPos03 = __lvx(pSimVertBuffer, i03);
		__vector4 vNewPos04 = __lvx(pSimVertBuffer, i04);
		__vector4 vNewPos05 = __lvx(pSimVertBuffer, i05);
		__vector4 vNewPos06 = __lvx(pSimVertBuffer, i06);
		__vector4 vNewPos07 = __lvx(pSimVertBuffer, i07);
		__vector4 vNewPos08 = __lvx(pSimVertBuffer, i08);
		__vector4 vNewPos09 = __lvx(pSimVertBuffer, i09);
		__vector4 vNewPos10 = __lvx(pSimVertBuffer, i10);
		__vector4 vNewPos11 = __lvx(pSimVertBuffer, i11);
		__vector4 vNewPos12 = __lvx(pSimVertBuffer, i12);
		__vector4 vNewPos13 = __lvx(pSimVertBuffer, i13);
		__vector4 vNewPos14 = __lvx(pSimVertBuffer, i14);
		__vector4 vNewPos15 = __lvx(pSimVertBuffer, i15);



		__vector4 vNormal00 = __lvx(pNormals, byteOffsetToNormal00);
		__vector4 vNormal01 = __lvx(pNormals, byteOffsetToNormal01);
		__vector4 vNormal02 = __lvx(pNormals, byteOffsetToNormal02);
		__vector4 vNormal03 = __lvx(pNormals, byteOffsetToNormal03);
		__vector4 vNormal04 = __lvx(pNormals, byteOffsetToNormal04);
		__vector4 vNormal05 = __lvx(pNormals, byteOffsetToNormal05);
		__vector4 vNormal06 = __lvx(pNormals, byteOffsetToNormal06);
		__vector4 vNormal07 = __lvx(pNormals, byteOffsetToNormal07);
		__vector4 vNormal08 = __lvx(pNormals, byteOffsetToNormal08);
		__vector4 vNormal09 = __lvx(pNormals, byteOffsetToNormal09);
		__vector4 vNormal10 = __lvx(pNormals, byteOffsetToNormal10);
		__vector4 vNormal11 = __lvx(pNormals, byteOffsetToNormal11);
		__vector4 vNormal12 = __lvx(pNormals, byteOffsetToNormal12);
		__vector4 vNormal13 = __lvx(pNormals, byteOffsetToNormal13);
		__vector4 vNormal14 = __lvx(pNormals, byteOffsetToNormal14);
		__vector4 vNormal15 = __lvx(pNormals, byteOffsetToNormal15);

		__vector4 vTangent00 = __lvx(pTangents, byteOffsetToNormal00);
		__vector4 vTangent01 = __lvx(pTangents, byteOffsetToNormal01);
		__vector4 vTangent02 = __lvx(pTangents, byteOffsetToNormal02);
		__vector4 vTangent03 = __lvx(pTangents, byteOffsetToNormal03);
		__vector4 vTangent04 = __lvx(pTangents, byteOffsetToNormal04);
		__vector4 vTangent05 = __lvx(pTangents, byteOffsetToNormal05);
		__vector4 vTangent06 = __lvx(pTangents, byteOffsetToNormal06);
		__vector4 vTangent07 = __lvx(pTangents, byteOffsetToNormal07);
		__vector4 vTangent08 = __lvx(pTangents, byteOffsetToNormal08);
		__vector4 vTangent09 = __lvx(pTangents, byteOffsetToNormal09);
		__vector4 vTangent10 = __lvx(pTangents, byteOffsetToNormal10);
		__vector4 vTangent11 = __lvx(pTangents, byteOffsetToNormal11);
		__vector4 vTangent12 = __lvx(pTangents, byteOffsetToNormal12);
		__vector4 vTangent13 = __lvx(pTangents, byteOffsetToNormal13);
		__vector4 vTangent14 = __lvx(pTangents, byteOffsetToNormal14);
		__vector4 vTangent15 = __lvx(pTangents, byteOffsetToNormal15);

		__vector4 vBitangent00 = __lvx(pBitangents, byteOffsetToNormal00);
		__vector4 vBitangent01 = __lvx(pBitangents, byteOffsetToNormal01);
		__vector4 vBitangent02 = __lvx(pBitangents, byteOffsetToNormal02);
		__vector4 vBitangent03 = __lvx(pBitangents, byteOffsetToNormal03);
		__vector4 vBitangent04 = __lvx(pBitangents, byteOffsetToNormal04);
		__vector4 vBitangent05 = __lvx(pBitangents, byteOffsetToNormal05);
		__vector4 vBitangent06 = __lvx(pBitangents, byteOffsetToNormal06);
		__vector4 vBitangent07 = __lvx(pBitangents, byteOffsetToNormal07);
		__vector4 vBitangent08 = __lvx(pBitangents, byteOffsetToNormal08);
		__vector4 vBitangent09 = __lvx(pBitangents, byteOffsetToNormal09);
		__vector4 vBitangent10 = __lvx(pBitangents, byteOffsetToNormal10);
		__vector4 vBitangent11 = __lvx(pBitangents, byteOffsetToNormal11);
		__vector4 vBitangent12 = __lvx(pBitangents, byteOffsetToNormal12);
		__vector4 vBitangent13 = __lvx(pBitangents, byteOffsetToNormal13);
		__vector4 vBitangent14 = __lvx(pBitangents, byteOffsetToNormal14);
		__vector4 vBitangent15 = __lvx(pBitangents, byteOffsetToNormal15);



		vMinVertex = __vminfp(vMinVertex, vNewPos00);
		vMinVertex = __vminfp(vMinVertex, vNewPos01);
		vMinVertex = __vminfp(vMinVertex, vNewPos02);
		vMinVertex = __vminfp(vMinVertex, vNewPos03);
		vMinVertex = __vminfp(vMinVertex, vNewPos04);
		vMinVertex = __vminfp(vMinVertex, vNewPos05);
		vMinVertex = __vminfp(vMinVertex, vNewPos06);
		vMinVertex = __vminfp(vMinVertex, vNewPos07);
		vMinVertex = __vminfp(vMinVertex, vNewPos08);
		vMinVertex = __vminfp(vMinVertex, vNewPos09);
		vMinVertex = __vminfp(vMinVertex, vNewPos10);
		vMinVertex = __vminfp(vMinVertex, vNewPos11);
		vMinVertex = __vminfp(vMinVertex, vNewPos12);
		vMinVertex = __vminfp(vMinVertex, vNewPos13);
		vMinVertex = __vminfp(vMinVertex, vNewPos14);
		vMinVertex = __vminfp(vMinVertex, vNewPos15);

		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos00);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos01);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos02);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos03);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos04);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos05);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos06);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos07);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos08);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos09);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos10);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos11);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos12);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos13);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos14);
		vMaxVertex = __vmaxfp(vMaxVertex, vNewPos15);



		vNormal00 = __vmulfp(vNormal00, __vrsqrtefp(__vmsum3fp(vNormal00, vNormal00)));
		vNormal01 = __vmulfp(vNormal01, __vrsqrtefp(__vmsum3fp(vNormal01, vNormal01)));
		vNormal02 = __vmulfp(vNormal02, __vrsqrtefp(__vmsum3fp(vNormal02, vNormal02)));
		vNormal03 = __vmulfp(vNormal03, __vrsqrtefp(__vmsum3fp(vNormal03, vNormal03)));
		vNormal04 = __vmulfp(vNormal04, __vrsqrtefp(__vmsum3fp(vNormal04, vNormal04)));
		vNormal05 = __vmulfp(vNormal05, __vrsqrtefp(__vmsum3fp(vNormal05, vNormal05)));
		vNormal06 = __vmulfp(vNormal06, __vrsqrtefp(__vmsum3fp(vNormal06, vNormal06)));
		vNormal07 = __vmulfp(vNormal07, __vrsqrtefp(__vmsum3fp(vNormal07, vNormal07)));
		vNormal08 = __vmulfp(vNormal08, __vrsqrtefp(__vmsum3fp(vNormal08, vNormal08)));
		vNormal09 = __vmulfp(vNormal09, __vrsqrtefp(__vmsum3fp(vNormal09, vNormal09)));
		vNormal10 = __vmulfp(vNormal10, __vrsqrtefp(__vmsum3fp(vNormal10, vNormal10)));
		vNormal11 = __vmulfp(vNormal11, __vrsqrtefp(__vmsum3fp(vNormal11, vNormal11)));
		vNormal12 = __vmulfp(vNormal12, __vrsqrtefp(__vmsum3fp(vNormal12, vNormal12)));
		vNormal13 = __vmulfp(vNormal13, __vrsqrtefp(__vmsum3fp(vNormal13, vNormal13)));
		vNormal14 = __vmulfp(vNormal14, __vrsqrtefp(__vmsum3fp(vNormal14, vNormal14)));
		vNormal15 = __vmulfp(vNormal15, __vrsqrtefp(__vmsum3fp(vNormal15, vNormal15)));

		vTangent00 = __vmulfp(vTangent00, __vrsqrtefp(__vmsum3fp(vTangent00, vTangent00)));
		vTangent01 = __vmulfp(vTangent01, __vrsqrtefp(__vmsum3fp(vTangent01, vTangent01)));
		vTangent02 = __vmulfp(vTangent02, __vrsqrtefp(__vmsum3fp(vTangent02, vTangent02)));
		vTangent03 = __vmulfp(vTangent03, __vrsqrtefp(__vmsum3fp(vTangent03, vTangent03)));
		vTangent04 = __vmulfp(vTangent04, __vrsqrtefp(__vmsum3fp(vTangent04, vTangent04)));
		vTangent05 = __vmulfp(vTangent05, __vrsqrtefp(__vmsum3fp(vTangent05, vTangent05)));
		vTangent06 = __vmulfp(vTangent06, __vrsqrtefp(__vmsum3fp(vTangent06, vTangent06)));
		vTangent07 = __vmulfp(vTangent07, __vrsqrtefp(__vmsum3fp(vTangent07, vTangent07)));
		vTangent08 = __vmulfp(vTangent08, __vrsqrtefp(__vmsum3fp(vTangent08, vTangent08)));
		vTangent09 = __vmulfp(vTangent09, __vrsqrtefp(__vmsum3fp(vTangent09, vTangent09)));
		vTangent10 = __vmulfp(vTangent10, __vrsqrtefp(__vmsum3fp(vTangent10, vTangent10)));
		vTangent11 = __vmulfp(vTangent11, __vrsqrtefp(__vmsum3fp(vTangent11, vTangent11)));
		vTangent12 = __vmulfp(vTangent12, __vrsqrtefp(__vmsum3fp(vTangent12, vTangent12)));
		vTangent13 = __vmulfp(vTangent13, __vrsqrtefp(__vmsum3fp(vTangent13, vTangent13)));
		vTangent14 = __vmulfp(vTangent14, __vrsqrtefp(__vmsum3fp(vTangent14, vTangent14)));
		vTangent15 = __vmulfp(vTangent15, __vrsqrtefp(__vmsum3fp(vTangent15, vTangent15)));

		vBitangent00 = __vmulfp(vBitangent00, __vrsqrtefp(__vmsum3fp(vBitangent00, vBitangent00)));
		vBitangent01 = __vmulfp(vBitangent01, __vrsqrtefp(__vmsum3fp(vBitangent01, vBitangent01)));
		vBitangent02 = __vmulfp(vBitangent02, __vrsqrtefp(__vmsum3fp(vBitangent02, vBitangent02)));
		vBitangent03 = __vmulfp(vBitangent03, __vrsqrtefp(__vmsum3fp(vBitangent03, vBitangent03)));
		vBitangent04 = __vmulfp(vBitangent04, __vrsqrtefp(__vmsum3fp(vBitangent04, vBitangent04)));
		vBitangent05 = __vmulfp(vBitangent05, __vrsqrtefp(__vmsum3fp(vBitangent05, vBitangent05)));
		vBitangent06 = __vmulfp(vBitangent06, __vrsqrtefp(__vmsum3fp(vBitangent06, vBitangent06)));
		vBitangent07 = __vmulfp(vBitangent07, __vrsqrtefp(__vmsum3fp(vBitangent07, vBitangent07)));
		vBitangent08 = __vmulfp(vBitangent08, __vrsqrtefp(__vmsum3fp(vBitangent08, vBitangent08)));
		vBitangent09 = __vmulfp(vBitangent09, __vrsqrtefp(__vmsum3fp(vBitangent09, vBitangent09)));
		vBitangent10 = __vmulfp(vBitangent10, __vrsqrtefp(__vmsum3fp(vBitangent10, vBitangent10)));
		vBitangent11 = __vmulfp(vBitangent11, __vrsqrtefp(__vmsum3fp(vBitangent11, vBitangent11)));
		vBitangent12 = __vmulfp(vBitangent12, __vrsqrtefp(__vmsum3fp(vBitangent12, vBitangent12)));
		vBitangent13 = __vmulfp(vBitangent13, __vrsqrtefp(__vmsum3fp(vBitangent13, vBitangent13)));
		vBitangent14 = __vmulfp(vBitangent14, __vrsqrtefp(__vmsum3fp(vBitangent14, vBitangent14)));
		vBitangent15 = __vmulfp(vBitangent15, __vrsqrtefp(__vmsum3fp(vBitangent15, vBitangent15)));



		__vector4 vAO_00 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v00 + normalAndAOOffset)), 0);
		__vector4 vAO_01 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v01 + normalAndAOOffset)), 0);
		__vector4 vAO_02 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v02 + normalAndAOOffset)), 0);
		__vector4 vAO_03 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v03 + normalAndAOOffset)), 0);
		__vector4 vAO_04 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v04 + normalAndAOOffset)), 0);
		__vector4 vAO_05 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v05 + normalAndAOOffset)), 0);
		__vector4 vAO_06 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v06 + normalAndAOOffset)), 0);
		__vector4 vAO_07 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v07 + normalAndAOOffset)), 0);
		__vector4 vAO_08 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v08 + normalAndAOOffset)), 0);
		__vector4 vAO_09 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v09 + normalAndAOOffset)), 0);
		__vector4 vAO_10 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v10 + normalAndAOOffset)), 0);
		__vector4 vAO_11 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v11 + normalAndAOOffset)), 0);
		__vector4 vAO_12 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v12 + normalAndAOOffset)), 0);
		__vector4 vAO_13 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v13 + normalAndAOOffset)), 0);
		__vector4 vAO_14 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v14 + normalAndAOOffset)), 0);
		__vector4 vAO_15 = __vspltw(__loadunalignedvector(pOutVertBuffer + (v15 + normalAndAOOffset)), 0);




		vAO_00 = __vmulfp(__vcfux(__vand(__vsrw(vAO_00, vAOShift), vAOMask), 0), vAOScale);
		vAO_01 = __vmulfp(__vcfux(__vand(__vsrw(vAO_01, vAOShift), vAOMask), 0), vAOScale);
		vAO_02 = __vmulfp(__vcfux(__vand(__vsrw(vAO_02, vAOShift), vAOMask), 0), vAOScale);
		vAO_03 = __vmulfp(__vcfux(__vand(__vsrw(vAO_03, vAOShift), vAOMask), 0), vAOScale);
		vAO_04 = __vmulfp(__vcfux(__vand(__vsrw(vAO_04, vAOShift), vAOMask), 0), vAOScale);
		vAO_05 = __vmulfp(__vcfux(__vand(__vsrw(vAO_05, vAOShift), vAOMask), 0), vAOScale);
		vAO_06 = __vmulfp(__vcfux(__vand(__vsrw(vAO_06, vAOShift), vAOMask), 0), vAOScale);
		vAO_07 = __vmulfp(__vcfux(__vand(__vsrw(vAO_07, vAOShift), vAOMask), 0), vAOScale);
		vAO_08 = __vmulfp(__vcfux(__vand(__vsrw(vAO_08, vAOShift), vAOMask), 0), vAOScale);
		vAO_09 = __vmulfp(__vcfux(__vand(__vsrw(vAO_09, vAOShift), vAOMask), 0), vAOScale);
		vAO_10 = __vmulfp(__vcfux(__vand(__vsrw(vAO_10, vAOShift), vAOMask), 0), vAOScale);
		vAO_11 = __vmulfp(__vcfux(__vand(__vsrw(vAO_11, vAOShift), vAOMask), 0), vAOScale);
		vAO_12 = __vmulfp(__vcfux(__vand(__vsrw(vAO_12, vAOShift), vAOMask), 0), vAOScale);
		vAO_13 = __vmulfp(__vcfux(__vand(__vsrw(vAO_13, vAOShift), vAOMask), 0), vAOScale);
		vAO_14 = __vmulfp(__vcfux(__vand(__vsrw(vAO_14, vAOShift), vAOMask), 0), vAOScale);
		vAO_15 = __vmulfp(__vcfux(__vand(__vsrw(vAO_15, vAOShift), vAOMask), 0), vAOScale);


		vNormal00 = __vrlimi(vNormal00, vAO_00, 1, 0);
		vNormal01 = __vrlimi(vNormal01, vAO_01, 1, 0);
		vNormal02 = __vrlimi(vNormal02, vAO_02, 1, 0);
		vNormal03 = __vrlimi(vNormal03, vAO_03, 1, 0);
		vNormal04 = __vrlimi(vNormal04, vAO_04, 1, 0);
		vNormal05 = __vrlimi(vNormal05, vAO_05, 1, 0);
		vNormal06 = __vrlimi(vNormal06, vAO_06, 1, 0);
		vNormal07 = __vrlimi(vNormal07, vAO_07, 1, 0);
		vNormal08 = __vrlimi(vNormal08, vAO_08, 1, 0);
		vNormal09 = __vrlimi(vNormal09, vAO_09, 1, 0);
		vNormal10 = __vrlimi(vNormal10, vAO_10, 1, 0);
		vNormal11 = __vrlimi(vNormal11, vAO_11, 1, 0);
		vNormal12 = __vrlimi(vNormal12, vAO_12, 1, 0);
		vNormal13 = __vrlimi(vNormal13, vAO_13, 1, 0);
		vNormal14 = __vrlimi(vNormal14, vAO_14, 1, 0);
		vNormal15 = __vrlimi(vNormal15, vAO_15, 1, 0);


		__vector4 vPackedNormal00, vPackedTangent00, vPackedBitangent00;
		__vector4 vPackedNormal01, vPackedTangent01, vPackedBitangent01;
		__vector4 vPackedNormal02, vPackedTangent02, vPackedBitangent02;
		__vector4 vPackedNormal03, vPackedTangent03, vPackedBitangent03;
		__vector4 vPackedNormal04, vPackedTangent04, vPackedBitangent04;
		__vector4 vPackedNormal05, vPackedTangent05, vPackedBitangent05;
		__vector4 vPackedNormal06, vPackedTangent06, vPackedBitangent06;
		__vector4 vPackedNormal07, vPackedTangent07, vPackedBitangent07;
		__vector4 vPackedNormal08, vPackedTangent08, vPackedBitangent08;
		__vector4 vPackedNormal09, vPackedTangent09, vPackedBitangent09;
		__vector4 vPackedNormal10, vPackedTangent10, vPackedBitangent10;
		__vector4 vPackedNormal11, vPackedTangent11, vPackedBitangent11;
		__vector4 vPackedNormal12, vPackedTangent12, vPackedBitangent12;
		__vector4 vPackedNormal13, vPackedTangent13, vPackedBitangent13;
		__vector4 vPackedNormal14, vPackedTangent14, vPackedBitangent14;
		__vector4 vPackedNormal15, vPackedTangent15, vPackedBitangent15;


		PACK_CLOTH_BASIS(vNormal00, vPackedNormal00);
		PACK_CLOTH_BASIS(vNormal01, vPackedNormal01);
		PACK_CLOTH_BASIS(vNormal02, vPackedNormal02);
		PACK_CLOTH_BASIS(vNormal03, vPackedNormal03);
		PACK_CLOTH_BASIS(vNormal04, vPackedNormal04);
		PACK_CLOTH_BASIS(vNormal05, vPackedNormal05);
		PACK_CLOTH_BASIS(vNormal06, vPackedNormal06);
		PACK_CLOTH_BASIS(vNormal07, vPackedNormal07);
		PACK_CLOTH_BASIS(vNormal08, vPackedNormal08);
		PACK_CLOTH_BASIS(vNormal09, vPackedNormal09);
		PACK_CLOTH_BASIS(vNormal10, vPackedNormal10);
		PACK_CLOTH_BASIS(vNormal11, vPackedNormal11);
		PACK_CLOTH_BASIS(vNormal12, vPackedNormal12);
		PACK_CLOTH_BASIS(vNormal13, vPackedNormal13);
		PACK_CLOTH_BASIS(vNormal14, vPackedNormal14);
		PACK_CLOTH_BASIS(vNormal15, vPackedNormal15);

		PACK_CLOTH_BASIS(vTangent00, vPackedTangent00);
		PACK_CLOTH_BASIS(vTangent01, vPackedTangent01);
		PACK_CLOTH_BASIS(vTangent02, vPackedTangent02);
		PACK_CLOTH_BASIS(vTangent03, vPackedTangent03);
		PACK_CLOTH_BASIS(vTangent04, vPackedTangent04);
		PACK_CLOTH_BASIS(vTangent05, vPackedTangent05);
		PACK_CLOTH_BASIS(vTangent06, vPackedTangent06);
		PACK_CLOTH_BASIS(vTangent07, vPackedTangent07);
		PACK_CLOTH_BASIS(vTangent08, vPackedTangent08);
		PACK_CLOTH_BASIS(vTangent09, vPackedTangent09);
		PACK_CLOTH_BASIS(vTangent10, vPackedTangent10);
		PACK_CLOTH_BASIS(vTangent11, vPackedTangent11);
		PACK_CLOTH_BASIS(vTangent12, vPackedTangent12);
		PACK_CLOTH_BASIS(vTangent13, vPackedTangent13);
		PACK_CLOTH_BASIS(vTangent14, vPackedTangent14);
		PACK_CLOTH_BASIS(vTangent15, vPackedTangent15);

		PACK_CLOTH_BASIS(vBitangent00, vPackedBitangent00);
		PACK_CLOTH_BASIS(vBitangent01, vPackedBitangent01);
		PACK_CLOTH_BASIS(vBitangent02, vPackedBitangent02);
		PACK_CLOTH_BASIS(vBitangent03, vPackedBitangent03);
		PACK_CLOTH_BASIS(vBitangent04, vPackedBitangent04);
		PACK_CLOTH_BASIS(vBitangent05, vPackedBitangent05);
		PACK_CLOTH_BASIS(vBitangent06, vPackedBitangent06);
		PACK_CLOTH_BASIS(vBitangent07, vPackedBitangent07);
		PACK_CLOTH_BASIS(vBitangent08, vPackedBitangent08);
		PACK_CLOTH_BASIS(vBitangent09, vPackedBitangent09);
		PACK_CLOTH_BASIS(vBitangent10, vPackedBitangent10);
		PACK_CLOTH_BASIS(vBitangent11, vPackedBitangent11);
		PACK_CLOTH_BASIS(vBitangent12, vPackedBitangent12);
		PACK_CLOTH_BASIS(vBitangent13, vPackedBitangent13);
		PACK_CLOTH_BASIS(vBitangent14, vPackedBitangent14);
		PACK_CLOTH_BASIS(vBitangent15, vPackedBitangent15);




		vNewPos00 = __vrlimi(vNewPos00, vPackedNormal00, 1, 0);
		vNewPos01 = __vrlimi(vNewPos01, vPackedNormal01, 1, 0);
		vNewPos02 = __vrlimi(vNewPos02, vPackedNormal02, 1, 0);
		vNewPos03 = __vrlimi(vNewPos03, vPackedNormal03, 1, 0);
		vNewPos04 = __vrlimi(vNewPos04, vPackedNormal04, 1, 0);
		vNewPos05 = __vrlimi(vNewPos05, vPackedNormal05, 1, 0);
		vNewPos06 = __vrlimi(vNewPos06, vPackedNormal06, 1, 0);
		vNewPos07 = __vrlimi(vNewPos07, vPackedNormal07, 1, 0);
		vNewPos08 = __vrlimi(vNewPos08, vPackedNormal08, 1, 0);
		vNewPos09 = __vrlimi(vNewPos09, vPackedNormal09, 1, 0);
		vNewPos10 = __vrlimi(vNewPos10, vPackedNormal10, 1, 0);
		vNewPos11 = __vrlimi(vNewPos11, vPackedNormal11, 1, 0);
		vNewPos12 = __vrlimi(vNewPos12, vPackedNormal12, 1, 0);
		vNewPos13 = __vrlimi(vNewPos13, vPackedNormal13, 1, 0);
		vNewPos14 = __vrlimi(vNewPos14, vPackedNormal14, 1, 0);
		vNewPos15 = __vrlimi(vNewPos15, vPackedNormal15, 1, 0);



		STORE_CLOTH_VERTEX(vNewPos00, pOutVertBuffer + v00, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos01, pOutVertBuffer + v01, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos02, pOutVertBuffer + v02, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos03, pOutVertBuffer + v03, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos04, pOutVertBuffer + v04, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos05, pOutVertBuffer + v05, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos06, pOutVertBuffer + v06, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos07, pOutVertBuffer + v07, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos08, pOutVertBuffer + v08, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos09, pOutVertBuffer + v09, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos10, pOutVertBuffer + v10, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos11, pOutVertBuffer + v11, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos12, pOutVertBuffer + v12, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos13, pOutVertBuffer + v13, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos14, pOutVertBuffer + v14, positionOffset);
		STORE_CLOTH_VERTEX(vNewPos15, pOutVertBuffer + v15, positionOffset);





		__stvewx(vPackedTangent00, pOutVertBuffer + v00 + tangentOffset, 0);
		__stvewx(vPackedTangent01, pOutVertBuffer + v01 + tangentOffset, 0);
		__stvewx(vPackedTangent02, pOutVertBuffer + v02 + tangentOffset, 0);
		__stvewx(vPackedTangent03, pOutVertBuffer + v03 + tangentOffset, 0);
		__stvewx(vPackedTangent04, pOutVertBuffer + v04 + tangentOffset, 0);
		__stvewx(vPackedTangent05, pOutVertBuffer + v05 + tangentOffset, 0);
		__stvewx(vPackedTangent06, pOutVertBuffer + v06 + tangentOffset, 0);
		__stvewx(vPackedTangent07, pOutVertBuffer + v07 + tangentOffset, 0);
		__stvewx(vPackedTangent08, pOutVertBuffer + v08 + tangentOffset, 0);
		__stvewx(vPackedTangent09, pOutVertBuffer + v09 + tangentOffset, 0);
		__stvewx(vPackedTangent10, pOutVertBuffer + v10 + tangentOffset, 0);
		__stvewx(vPackedTangent11, pOutVertBuffer + v11 + tangentOffset, 0);
		__stvewx(vPackedTangent12, pOutVertBuffer + v12 + tangentOffset, 0);
		__stvewx(vPackedTangent13, pOutVertBuffer + v13 + tangentOffset, 0);
		__stvewx(vPackedTangent14, pOutVertBuffer + v14 + tangentOffset, 0);
		__stvewx(vPackedTangent15, pOutVertBuffer + v15 + tangentOffset, 0);

		__stvewx(vPackedBitangent00, pOutVertBuffer + v00 + bitangentOffset, 0);
		__stvewx(vPackedBitangent01, pOutVertBuffer + v01 + bitangentOffset, 0);
		__stvewx(vPackedBitangent02, pOutVertBuffer + v02 + bitangentOffset, 0);
		__stvewx(vPackedBitangent03, pOutVertBuffer + v03 + bitangentOffset, 0);
		__stvewx(vPackedBitangent04, pOutVertBuffer + v04 + bitangentOffset, 0);
		__stvewx(vPackedBitangent05, pOutVertBuffer + v05 + bitangentOffset, 0);
		__stvewx(vPackedBitangent06, pOutVertBuffer + v06 + bitangentOffset, 0);
		__stvewx(vPackedBitangent07, pOutVertBuffer + v07 + bitangentOffset, 0);
		__stvewx(vPackedBitangent08, pOutVertBuffer + v08 + bitangentOffset, 0);
		__stvewx(vPackedBitangent09, pOutVertBuffer + v09 + bitangentOffset, 0);
		__stvewx(vPackedBitangent10, pOutVertBuffer + v10 + bitangentOffset, 0);
		__stvewx(vPackedBitangent11, pOutVertBuffer + v11 + bitangentOffset, 0);
		__stvewx(vPackedBitangent12, pOutVertBuffer + v12 + bitangentOffset, 0);
		__stvewx(vPackedBitangent13, pOutVertBuffer + v13 + bitangentOffset, 0);
		__stvewx(vPackedBitangent14, pOutVertBuffer + v14 + bitangentOffset, 0);
		__stvewx(vPackedBitangent15, pOutVertBuffer + v15 + bitangentOffset, 0);



		__stvx(vNormal00, pNormals, byteOffsetToNormal00);
		__stvx(vNormal01, pNormals, byteOffsetToNormal01);
		__stvx(vNormal02, pNormals, byteOffsetToNormal02);
		__stvx(vNormal03, pNormals, byteOffsetToNormal03);
		__stvx(vNormal04, pNormals, byteOffsetToNormal04);
		__stvx(vNormal05, pNormals, byteOffsetToNormal05);
		__stvx(vNormal06, pNormals, byteOffsetToNormal06);
		__stvx(vNormal07, pNormals, byteOffsetToNormal07);
		__stvx(vNormal08, pNormals, byteOffsetToNormal08);
		__stvx(vNormal09, pNormals, byteOffsetToNormal09);
		__stvx(vNormal10, pNormals, byteOffsetToNormal10);
		__stvx(vNormal11, pNormals, byteOffsetToNormal11);
		__stvx(vNormal12, pNormals, byteOffsetToNormal12);
		__stvx(vNormal13, pNormals, byteOffsetToNormal13);
		__stvx(vNormal14, pNormals, byteOffsetToNormal14);
		__stvx(vNormal15, pNormals, byteOffsetToNormal15);

		__stvx(vTangent00, pTangents, byteOffsetToNormal00);
		__stvx(vTangent01, pTangents, byteOffsetToNormal01);
		__stvx(vTangent02, pTangents, byteOffsetToNormal02);
		__stvx(vTangent03, pTangents, byteOffsetToNormal03);
		__stvx(vTangent04, pTangents, byteOffsetToNormal04);
		__stvx(vTangent05, pTangents, byteOffsetToNormal05);
		__stvx(vTangent06, pTangents, byteOffsetToNormal06);
		__stvx(vTangent07, pTangents, byteOffsetToNormal07);
		__stvx(vTangent08, pTangents, byteOffsetToNormal08);
		__stvx(vTangent09, pTangents, byteOffsetToNormal09);
		__stvx(vTangent10, pTangents, byteOffsetToNormal10);
		__stvx(vTangent11, pTangents, byteOffsetToNormal11);
		__stvx(vTangent12, pTangents, byteOffsetToNormal12);
		__stvx(vTangent13, pTangents, byteOffsetToNormal13);
		__stvx(vTangent14, pTangents, byteOffsetToNormal14);
		__stvx(vTangent15, pTangents, byteOffsetToNormal15);

		__stvx(vBitangent00, pBitangents, byteOffsetToNormal00);
		__stvx(vBitangent01, pBitangents, byteOffsetToNormal01);
		__stvx(vBitangent02, pBitangents, byteOffsetToNormal02);
		__stvx(vBitangent03, pBitangents, byteOffsetToNormal03);
		__stvx(vBitangent04, pBitangents, byteOffsetToNormal04);
		__stvx(vBitangent05, pBitangents, byteOffsetToNormal05);
		__stvx(vBitangent06, pBitangents, byteOffsetToNormal06);
		__stvx(vBitangent07, pBitangents, byteOffsetToNormal07);
		__stvx(vBitangent08, pBitangents, byteOffsetToNormal08);
		__stvx(vBitangent09, pBitangents, byteOffsetToNormal09);
		__stvx(vBitangent10, pBitangents, byteOffsetToNormal10);
		__stvx(vBitangent11, pBitangents, byteOffsetToNormal11);
		__stvx(vBitangent12, pBitangents, byteOffsetToNormal12);
		__stvx(vBitangent13, pBitangents, byteOffsetToNormal13);
		__stvx(vBitangent14, pBitangents, byteOffsetToNormal14);
		__stvx(vBitangent15, pBitangents, byteOffsetToNormal15);



		pNormals += batchSize;
		pTangents += batchSize;
		pBitangents += batchSize;
		pSimVertBuffer += batchSize;
		pOutVertBuffer += vertexSize * batchSize;
	}


	for (; vertIndex < m_numOfVertices; ++vertIndex)
	{


		__vector4 vRenderVert = __lvx(pSimVertBuffer, 0);


		vMinVertex = __vminfp(vMinVertex, vRenderVert);
		vMaxVertex = __vmaxfp(vMaxVertex, vRenderVert);


		__vector4 vNormal = __lvx(pNormals, 0);
		__vector4 vTangent = __lvx(pTangents, 0);
		__vector4 vBitangent = __lvx(pBitangents, 0);


		vNormal = __vmulfp(vNormal, __vrsqrtefp(__vmsum3fp(vNormal, vNormal)));
		vTangent = __vmulfp(vTangent, __vrsqrtefp(__vmsum3fp(vTangent, vTangent)));
		vBitangent = __vmulfp(vBitangent, __vrsqrtefp(__vmsum3fp(vBitangent, vBitangent)));


		__vector4 vAO = __vspltw(__loadunalignedvector(pOutVertBuffer + normalAndAOOffset), 0);




		vAO = __vmulfp(__vcfux(__vand(__vsrw(vAO, vAOShift), vAOMask), 0), vAOScale);


		vNormal = __vrlimi(vNormal, vAO, 1, 0);

		__vector4 vPackedNormal, vPackedTangent, vPackedBitangent;

		PACK_CLOTH_BASIS(vNormal, vPackedNormal);
		PACK_CLOTH_BASIS(vTangent, vPackedTangent);
		PACK_CLOTH_BASIS(vBitangent, vPackedBitangent);



		vRenderVert = __vrlimi(vRenderVert, vPackedNormal, 1, 0);


		STORE_CLOTH_VERTEX(vRenderVert, pOutVertBuffer, positionOffset);




		__stvewx(vPackedTangent, pOutVertBuffer + tangentOffset, 0);
		__stvewx(vPackedBitangent, pOutVertBuffer + bitangentOffset, 0);


		__stvx(vNormal, pNormals, 0);
		__stvx(vTangent, pTangents, 0);
		__stvx(vBitangent, pBitangents, 0);


		++pNormals;
		++pTangents;
		++pBitangents;
		++pSimVertBuffer;
		pOutVertBuffer += vertexSize;
	}


	__stvx(vMinVertex, &m_vMinPosition, 0);
	__stvx(vMaxVertex, &m_vMaxPosition, 0);
}
#undef STORE_CLOTH_VERTEX
#undef PACK_CLOTH_BASIS
#endif
