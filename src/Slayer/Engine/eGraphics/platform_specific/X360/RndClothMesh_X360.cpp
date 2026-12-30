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
	__vector4 vWind = __vmulfp(vWindFactor, __vandc(__vmsum3fp(_vNormal, vWindDirection), vSignMask));
	__vector4 vVelocity = __vmaddfp(__vsubfp(__vsubfp(_vNewPos, _vOldPos), vWind), vDamping, vWind);
	_vOldPos = __vaddfp(__vmaddfp(vGravity, __vspltw(_vNewPos, 3), vVelocity), _vNewPos);
}


void TRndClothMesh::Integrate() // STUB: SHH360 0x82986740 // The XDK spills one fewer vector in the 16-vertex loop.
{

	TRndClothMeshVector* __restrict pOldPositions = m_pOldPositions;
	TRndClothMeshVector* __restrict pNewPositions = m_pNewPositions;
	TRndClothMeshVector* __restrict pNormals = m_pNormals;


	__dcbt(0, pOldPositions);
	__dcbt(0, pNewPositions);
	__dcbt(0, pNormals);
	__dcbt(128, pOldPositions);
	__dcbt(128, pNewPositions);
	__dcbt(128, pNormals);





























	__vector4 vConstants = __lvx(&m_vConstants, 0);
	__vector4 vWindDirection = __lvx(&m_vWindDirection, 0);
	__vector4 vWindFactor = __lvx(&m_vWindFactor, 0);
	__vector4 vDamping = __vspltw(vConstants, 1);
	__vector4 vGravity = __vspltisw(0);
	vGravity.y = vConstants.x;
	__vector4 vSignMask = __vspltisw(-1);
	vSignMask = __vslw(vSignMask, vSignMask);





























	const unsigned int batchSize = 16;
	const unsigned int numOfVerticesToBatch = m_numOfVertices & ~(batchSize - 1);
	unsigned int vertIndex;

	for (vertIndex = 0; vertIndex < numOfVerticesToBatch; vertIndex += batchSize)
	{

		__dcbt(128, pOldPositions);
		__dcbt(128, pNewPositions);
		__dcbt(128, pNormals);
		__dcbt(256, pOldPositions);
		__dcbt(256, pNewPositions);
		__dcbt(256, pNormals);



		__vector4 vOldPos00 = __lvx(pOldPositions, 0);
		__vector4 vOldPos01 = __lvx(pOldPositions, 16);
		__vector4 vOldPos02 = __lvx(pOldPositions, 32);
		__vector4 vOldPos03 = __lvx(pOldPositions, 48);
		__vector4 vOldPos04 = __lvx(pOldPositions, 64);
		__vector4 vOldPos05 = __lvx(pOldPositions, 80);
		__vector4 vOldPos06 = __lvx(pOldPositions, 96);
		__vector4 vOldPos07 = __lvx(pOldPositions, 112);
		__vector4 vOldPos08 = __lvx(pOldPositions, 128);
		__vector4 vOldPos09 = __lvx(pOldPositions, 144);
		__vector4 vOldPos10 = __lvx(pOldPositions, 160);
		__vector4 vOldPos11 = __lvx(pOldPositions, 176);
		__vector4 vOldPos12 = __lvx(pOldPositions, 192);
		__vector4 vOldPos13 = __lvx(pOldPositions, 208);
		__vector4 vOldPos14 = __lvx(pOldPositions, 224);
		__vector4 vOldPos15 = __lvx(pOldPositions, 240);


		__vector4 vNormal00 = __lvx(pNormals, 0);
		__vector4 vNormal01 = __lvx(pNormals, 16);
		__vector4 vNormal02 = __lvx(pNormals, 32);
		__vector4 vNormal03 = __lvx(pNormals, 48);
		__vector4 vNormal04 = __lvx(pNormals, 64);
		__vector4 vNormal05 = __lvx(pNormals, 80);
		__vector4 vNormal06 = __lvx(pNormals, 96);
		__vector4 vNormal07 = __lvx(pNormals, 112);
		__vector4 vNormal08 = __lvx(pNormals, 128);
		__vector4 vNormal09 = __lvx(pNormals, 144);
		__vector4 vNormal10 = __lvx(pNormals, 160);
		__vector4 vNormal11 = __lvx(pNormals, 176);
		__vector4 vNormal12 = __lvx(pNormals, 192);
		__vector4 vNormal13 = __lvx(pNormals, 208);
		__vector4 vNormal14 = __lvx(pNormals, 224);
		__vector4 vNormal15 = __lvx(pNormals, 240);


		__vector4 vNewPos00 = __lvx(pNewPositions, 0);
		__vector4 vNewPos01 = __lvx(pNewPositions, 16);
		__vector4 vNewPos02 = __lvx(pNewPositions, 32);
		__vector4 vNewPos03 = __lvx(pNewPositions, 48);
		__vector4 vNewPos04 = __lvx(pNewPositions, 64);
		__vector4 vNewPos05 = __lvx(pNewPositions, 80);
		__vector4 vNewPos06 = __lvx(pNewPositions, 96);
		__vector4 vNewPos07 = __lvx(pNewPositions, 112);
		__vector4 vNewPos08 = __lvx(pNewPositions, 128);
		__vector4 vNewPos09 = __lvx(pNewPositions, 144);
		__vector4 vNewPos10 = __lvx(pNewPositions, 160);
		__vector4 vNewPos11 = __lvx(pNewPositions, 176);
		__vector4 vNewPos12 = __lvx(pNewPositions, 192);
		__vector4 vNewPos13 = __lvx(pNewPositions, 208);
		__vector4 vNewPos14 = __lvx(pNewPositions, 224);
		__vector4 vNewPos15 = __lvx(pNewPositions, 240);


		VerletIntegratePrivate(vOldPos00, vNewPos00, vNormal00, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos01, vNewPos01, vNormal01, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos02, vNewPos02, vNormal02, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos03, vNewPos03, vNormal03, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos04, vNewPos04, vNormal04, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos05, vNewPos05, vNormal05, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos06, vNewPos06, vNormal06, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos07, vNewPos07, vNormal07, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos08, vNewPos08, vNormal08, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos09, vNewPos09, vNormal09, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos10, vNewPos10, vNormal10, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos11, vNewPos11, vNormal11, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos12, vNewPos12, vNormal12, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos13, vNewPos13, vNormal13, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos14, vNewPos14, vNormal14, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);
		VerletIntegratePrivate(vOldPos15, vNewPos15, vNormal15, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);









		__stvx(vOldPos00, pOldPositions + 0, 0);
		__stvx(vOldPos01, pOldPositions + 1, 0);
		__stvx(vOldPos02, pOldPositions + 2, 0);
		__stvx(vOldPos03, pOldPositions + 3, 0);
		__stvx(vOldPos04, pOldPositions + 4, 0);
		__stvx(vOldPos05, pOldPositions + 5, 0);
		__stvx(vOldPos06, pOldPositions + 6, 0);
		__stvx(vOldPos07, pOldPositions + 7, 0);
		__stvx(vOldPos08, pOldPositions + 8, 0);
		__stvx(vOldPos09, pOldPositions + 9, 0);
		__stvx(vOldPos10, pOldPositions + 10, 0);
		__stvx(vOldPos11, pOldPositions + 11, 0);
		__stvx(vOldPos12, pOldPositions + 12, 0);
		__stvx(vOldPos13, pOldPositions + 13, 0);
		__stvx(vOldPos14, pOldPositions + 14, 0);
		__stvx(vOldPos15, pOldPositions + 15, 0);


		pOldPositions += batchSize;
		pNewPositions += batchSize;
		pNormals += batchSize;
	}











	for (vertIndex = numOfVerticesToBatch; vertIndex < m_numOfVertices; ++vertIndex)
	{
		__vector4 vOldPos = __lvx(pOldPositions, 0);
		__vector4 vNewPos = __lvx(pNewPositions, 0);
		__vector4 vNormal = __lvx(pNormals, 0);

		VerletIntegratePrivate(vOldPos, vNewPos, vNormal, vDamping, vGravity, vWindDirection, vWindFactor, vSignMask);

		__stvx(vOldPos, pOldPositions, 0);

		++pOldPositions;
		++pNewPositions;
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
	__vector4 vBack = __vcmpgtfp(vZero_, __vmsum3fp(vDelta, vNormal_));
	__vector4 vDirection = __vsel(vDelta, vNormal_, vBack);
	__vector4 vScale = __vsel(__vmulfp(vRadius_, vInverseLength), vRadius_, vBack);
	__vector4 vPosition = __vmaddfp(vScale, vDirection, vCenter_);








	vNewVertOut_ = __vsel(vNewVert_, vPosition, __vcmpgtfp(vLength, vZero_));
	vNewVertOut_ = __vsel(vNewVert_, vNewVertOut_, __vcmpgtfp(vRadius_, vLength));
	vNewVertOut_ = __vrlimi(vNewVertOut_, vNewVert_, 1, 0);

	// Suppress gravity if the next step would penetrate the sphere.
	__vector4 vNext = __vaddfp(vNewVertOut_, vGravity_);
	vDelta = __vsubfp(vNext, vCenter_);
	VMXVector4LengthEstimateInlined(vZero_, vDelta, vLength, vInverseLength);
	__vector4 vNoGravity = __vrlimi(vNewVertOut_, __vspltisb(0), 1, 0);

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
	const __vector4& vNormal, const __vector4& vGravity) // STUB: SHH360 0x82986de0 static ApplyTaperedCapsuleConstraintPrivateInlined // The inlined sphere test retains an extra copy of the input position.
{

	__vector4 vOffset = __vsubfp(vNewVert, vEndPoint);
	__vector4 vProjection = __vmsum3fp(vOffset, vAxisNormalized);
	vProjection = __vmaxfp(vZero, __vminfp(vProjection, vCapLength));

	__vector4 vCenter = __vmaddfp(vAxisNormalized, vProjection, vEndPoint);
	__vector4 vAmount = __vmulfp(vProjection, vInverseLength);
	__vector4 vRadius = __vmaddfp(__vsubfp(vRadius1, vRadius0), vAmount, vRadius0);





	SphereConstraintVectorizedInlined(vNewVert, vNewVertOut, vCenter, vRadius, vZero, vNormal, vGravity);
}


void TRndClothMesh::ApplyTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint,
	bool bCapsuleExitingCorrection) // STUB: SHH360 0x82986ee0 // Prefetch registers and vector spills differ in the batched projection.
{

	TRndClothMeshVector* __restrict pNewPositions = m_pNewPositions;
	TRndClothMeshVector* __restrict pNormals = m_pNormals;

	__dcbt(0, pNewPositions);
	__dcbt(0, pNormals);
	__dcbt(128, pNewPositions);
	__dcbt(128, pNormals);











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
















































	__vector4 vConstants = __lvx(&m_vConstants, 0);
	__vector4 vGravity = __vspltisw(0);
	vGravity.y = vConstants.x;


	const unsigned int batchSize = 16;
	const unsigned int numOfVerticesToBatch = m_numOfVertices & ~(batchSize - 1);
	unsigned int vertIndex;

	for (vertIndex = 0; vertIndex < numOfVerticesToBatch; vertIndex += batchSize)
	{

		__dcbt(128, m_pNewPositions);
		__dcbt(128, m_pNormals);
		__dcbt(256, m_pNewPositions);
		__dcbt(256, m_pNormals);



		__vector4 vNewPos00 = __lvx(pNewPositions, 0);
		__vector4 vNewPos01 = __lvx(pNewPositions, 16);
		__vector4 vNewPos02 = __lvx(pNewPositions, 32);
		__vector4 vNewPos03 = __lvx(pNewPositions, 48);
		__vector4 vNewPos04 = __lvx(pNewPositions, 64);
		__vector4 vNewPos05 = __lvx(pNewPositions, 80);
		__vector4 vNewPos06 = __lvx(pNewPositions, 96);
		__vector4 vNewPos07 = __lvx(pNewPositions, 112);
		__vector4 vNewPos08 = __lvx(pNewPositions, 128);
		__vector4 vNewPos09 = __lvx(pNewPositions, 144);
		__vector4 vNewPos10 = __lvx(pNewPositions, 160);
		__vector4 vNewPos11 = __lvx(pNewPositions, 176);
		__vector4 vNewPos12 = __lvx(pNewPositions, 192);
		__vector4 vNewPos13 = __lvx(pNewPositions, 208);
		__vector4 vNewPos14 = __lvx(pNewPositions, 224);
		__vector4 vNewPos15 = __lvx(pNewPositions, 240);


		__vector4 vNormal00 = __lvx(pNormals, 0);
		__vector4 vNormal01 = __lvx(pNormals, 16);
		__vector4 vNormal02 = __lvx(pNormals, 32);
		__vector4 vNormal03 = __lvx(pNormals, 48);
		__vector4 vNormal04 = __lvx(pNormals, 64);
		__vector4 vNormal05 = __lvx(pNormals, 80);
		__vector4 vNormal06 = __lvx(pNormals, 96);
		__vector4 vNormal07 = __lvx(pNormals, 112);
		__vector4 vNormal08 = __lvx(pNormals, 128);
		__vector4 vNormal09 = __lvx(pNormals, 144);
		__vector4 vNormal10 = __lvx(pNormals, 160);
		__vector4 vNormal11 = __lvx(pNormals, 176);
		__vector4 vNormal12 = __lvx(pNormals, 192);
		__vector4 vNormal13 = __lvx(pNormals, 208);
		__vector4 vNormal14 = __lvx(pNormals, 224);
		__vector4 vNormal15 = __lvx(pNormals, 240);

		__vector4 vOutPos00;
		__vector4 vOutPos01;
		__vector4 vOutPos02;
		__vector4 vOutPos03;
		__vector4 vOutPos04;
		__vector4 vOutPos05;
		__vector4 vOutPos06;
		__vector4 vOutPos07;
		__vector4 vOutPos08;
		__vector4 vOutPos09;
		__vector4 vOutPos10;
		__vector4 vOutPos11;
		__vector4 vOutPos12;
		__vector4 vOutPos13;
		__vector4 vOutPos14;
		__vector4 vOutPos15;


		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos00, vOutPos00, vNormal00, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos01, vOutPos01, vNormal01, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos02, vOutPos02, vNormal02, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos03, vOutPos03, vNormal03, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos04, vOutPos04, vNormal04, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos05, vOutPos05, vNormal05, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos06, vOutPos06, vNormal06, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos07, vOutPos07, vNormal07, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos08, vOutPos08, vNormal08, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos09, vOutPos09, vNormal09, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos10, vOutPos10, vNormal10, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos11, vOutPos11, vNormal11, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos12, vOutPos12, vNormal12, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos13, vOutPos13, vNormal13, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos14, vOutPos14, vNormal14, vGravity);
		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos15, vOutPos15, vNormal15, vGravity);







		__stvx(vOutPos00, pNewPositions + 0, 0);
		__stvx(vOutPos01, pNewPositions + 1, 0);
		__stvx(vOutPos02, pNewPositions + 2, 0);
		__stvx(vOutPos03, pNewPositions + 3, 0);
		__stvx(vOutPos04, pNewPositions + 4, 0);
		__stvx(vOutPos05, pNewPositions + 5, 0);
		__stvx(vOutPos06, pNewPositions + 6, 0);
		__stvx(vOutPos07, pNewPositions + 7, 0);
		__stvx(vOutPos08, pNewPositions + 8, 0);
		__stvx(vOutPos09, pNewPositions + 9, 0);
		__stvx(vOutPos10, pNewPositions + 10, 0);
		__stvx(vOutPos11, pNewPositions + 11, 0);
		__stvx(vOutPos12, pNewPositions + 12, 0);
		__stvx(vOutPos13, pNewPositions + 13, 0);
		__stvx(vOutPos14, pNewPositions + 14, 0);
		__stvx(vOutPos15, pNewPositions + 15, 0);









		pNewPositions += batchSize;
		pNormals += batchSize;
	}






	for (vertIndex = numOfVerticesToBatch; vertIndex < m_numOfVertices; ++vertIndex)
	{
		__vector4 vNewPos = __lvx(pNewPositions, 0);
		__vector4 vOutPos;
		__vector4 vNormal = __lvx(pNormals, 0);

		ApplyTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos, vOutPos, vNormal, vGravity);

		__stvx(vOutPos, pNewPositions, 0);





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





static inline void ApplyExternalTaperedCapsuleConstraintPrivateInlined(
	const __vector4& vZero, const __vector4& vRadius0, const __vector4& vRadius1, const __vector4& vEndPoint,
	const __vector4& vAxisNormalized, const __vector4& vInverseLength, const __vector4& vCapLength,
	const __vector4& vNewVert, __vector4& vNewVertOut, __vector4& vAmount)
{
	__vector4 vOffset = __vsubfp(vNewVert, vEndPoint);
	__vector4 vProjection = __vmulfp(__vmsum3fp(vOffset, vAxisNormalized), __vrefp(__vmsum3fp(vAxisNormalized, vAxisNormalized)));
	vProjection = __vmaxfp(vZero, __vminfp(vProjection, vCapLength));

	__vector4 vCenter = __vmaddfp(vAxisNormalized, vProjection, vEndPoint);
	vAmount = __vmulfp(vProjection, vInverseLength);
	__vector4 vRadius = XMVectorLerp(vRadius0, vRadius1, vAmount.x);

	__vector4 vDelta = __vsubfp(vNewVert, vCenter);
	__vector4 vLength, vReciprocal;
	VMXVector4LengthEstimate(vDelta, vLength, vReciprocal);
	__vector4 vPosition = __vmaddfp(__vmulfp(vRadius, vReciprocal), vDelta, vCenter);
	vPosition = __vsel(vNewVert, vPosition, __vcmpgtfp(vLength, vZero));
	vNewVertOut = __vsel(vNewVert, vPosition, __vcmpgtfp(vRadius, vLength));
}























void TRndClothMesh::ApplyExternalTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint) // STUB: SHH360 0x829880b0 // The interpolated radii spill into a larger VMX save frame.
{

	TRndClothMeshVector* __restrict pNewPositions = m_pNewPositions;


	__dcbt(0, pNewPositions);
	__dcbt(128, pNewPositions);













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

	vInverseLength = __vrefp(vCapLength);





























	__vector4 vAmount;

	const unsigned int batchSize = 16;
	const unsigned int numOfVerticesToBatch = m_numOfVertices & ~(batchSize - 1);
	unsigned int vertIndex;

	for (vertIndex = 0; vertIndex < numOfVerticesToBatch; vertIndex += batchSize)
	{

		__dcbt(128, pNewPositions);
		__dcbt(256, pNewPositions);





		__vector4 vNewPos00 = __lvx(pNewPositions, 0);
		__vector4 vNewPos01 = __lvx(pNewPositions + 1, 0);
		__vector4 vNewPos02 = __lvx(pNewPositions + 2, 0);
		__vector4 vNewPos03 = __lvx(pNewPositions + 3, 0);
		__vector4 vNewPos04 = __lvx(pNewPositions + 4, 0);
		__vector4 vNewPos05 = __lvx(pNewPositions + 5, 0);
		__vector4 vNewPos06 = __lvx(pNewPositions + 6, 0);
		__vector4 vNewPos07 = __lvx(pNewPositions + 7, 0);
		__vector4 vNewPos08 = __lvx(pNewPositions + 8, 0);
		__vector4 vNewPos09 = __lvx(pNewPositions + 9, 0);
		__vector4 vNewPos10 = __lvx(pNewPositions + 10, 0);
		__vector4 vNewPos11 = __lvx(pNewPositions + 11, 0);
		__vector4 vNewPos12 = __lvx(pNewPositions + 12, 0);
		__vector4 vNewPos13 = __lvx(pNewPositions + 13, 0);
		__vector4 vNewPos14 = __lvx(pNewPositions + 14, 0);
		__vector4 vNewPos15 = __lvx(pNewPositions + 15, 0);

		__vector4 vOutPos00;
		__vector4 vOutPos01;
		__vector4 vOutPos02;
		__vector4 vOutPos03;
		__vector4 vOutPos04;
		__vector4 vOutPos05;
		__vector4 vOutPos06;
		__vector4 vOutPos07;
		__vector4 vOutPos08;
		__vector4 vOutPos09;
		__vector4 vOutPos10;
		__vector4 vOutPos11;
		__vector4 vOutPos12;
		__vector4 vOutPos13;
		__vector4 vOutPos14;
		__vector4 vOutPos15;


		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos00, vOutPos00, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos01, vOutPos01, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos02, vOutPos02, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos03, vOutPos03, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos04, vOutPos04, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos05, vOutPos05, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos06, vOutPos06, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos07, vOutPos07, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos08, vOutPos08, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos09, vOutPos09, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos10, vOutPos10, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos11, vOutPos11, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos12, vOutPos12, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos13, vOutPos13, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos14, vOutPos14, vAmount);
		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos15, vOutPos15, vAmount);



		__stvx(vOutPos00, pNewPositions + 0, 0);
		__stvx(vOutPos01, pNewPositions + 1, 0);
		__stvx(vOutPos02, pNewPositions + 2, 0);
		__stvx(vOutPos03, pNewPositions + 3, 0);
		__stvx(vOutPos04, pNewPositions + 4, 0);
		__stvx(vOutPos05, pNewPositions + 5, 0);
		__stvx(vOutPos06, pNewPositions + 6, 0);
		__stvx(vOutPos07, pNewPositions + 7, 0);
		__stvx(vOutPos08, pNewPositions + 8, 0);
		__stvx(vOutPos09, pNewPositions + 9, 0);
		__stvx(vOutPos10, pNewPositions + 10, 0);
		__stvx(vOutPos11, pNewPositions + 11, 0);
		__stvx(vOutPos12, pNewPositions + 12, 0);
		__stvx(vOutPos13, pNewPositions + 13, 0);
		__stvx(vOutPos14, pNewPositions + 14, 0);
		__stvx(vOutPos15, pNewPositions + 15, 0);
















		pNewPositions += batchSize;
	}


	for (vertIndex = numOfVerticesToBatch; vertIndex < m_numOfVertices; ++vertIndex)
	{
		__vector4 vNewPos = __lvx(pNewPositions, 0);
		__vector4 vOutPos;

		ApplyExternalTaperedCapsuleConstraintPrivateInlined(vZero, vRadius0, vRadius1, vCenter0, vAxisNormalized, vInverseLength, vCapLength, vNewPos, vOutPos, vAmount);

		__stvx(vOutPos, pNewPositions, 0);





		++pNewPositions;
	}
}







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



void TRndClothMesh::UpdateRenderData(bool bNormalizeNormals) // STUB: SHH360 0x82989778 // Basis accumulation loads and stores are scheduled differently.
{

	TRndClothMeshVector* __restrict pNewPositions = m_pNewPositions;
	TRndClothMeshVector* __restrict pNormals = m_pNormals;
	TRndClothMeshVector* __restrict pTangents = m_pTangents;
	TRndClothMeshVector* __restrict pBitangents = m_pBitangents;
	TRndClothMeshRenderVertexUV* __restrict pUVs = m_pRenderVertexUVs;
	TRndClothMeshRenderTriangle* __restrict pTriangle = m_pRenderTriangles;




	XMemSet(pNormals, 0, m_numOfVertices * sizeof(TRndClothMeshVector));
	XMemSet(pTangents, 0, m_numOfVertices * sizeof(TRndClothMeshVector));
	XMemSet(pBitangents, 0, m_numOfVertices * sizeof(TRndClothMeshVector));


	__dcbt(0, pTriangle);
	__dcbt(128, pTriangle);

	__vector4 vNegOne = __vcfsx(__vspltisb(-1), 0);
	__vector4 vZero = __vspltisw(0);











	unsigned int numTriangles = m_numOfRenderTriangles;
	while (numTriangles)
	{
		__dcbt(256, pTriangle);


		unsigned int i0 = pTriangle->m_indices[0];
		unsigned int i1 = pTriangle->m_indices[1];
		unsigned int i2 = pTriangle->m_indices[2];


		__vector4 vPos0 = __lvx(&pNewPositions[i0], 0);
		__vector4 vPos1 = __lvx(&pNewPositions[i1], 0);
		__vector4 vPos2 = __lvx(&pNewPositions[i2], 0);

		__vector4 vUV0 = __lvx(&pUVs[i0], 0);
		__vector4 vUV1 = __lvx(&pUVs[i1], 0);
		__vector4 vUV2 = __lvx(&pUVs[i2], 0);

		__vector4 vNormal0 = __lvx(&pNormals[i0], 0);
		__vector4 vNormal1 = __lvx(&pNormals[i1], 0);
		__vector4 vNormal2 = __lvx(&pNormals[i2], 0);

		__vector4 vTangent0 = __lvx(&pTangents[i0], 0);
		__vector4 vTangent1 = __lvx(&pTangents[i1], 0);
		__vector4 vTangent2 = __lvx(&pTangents[i2], 0);

		__vector4 vBitangent0 = __lvx(&pBitangents[i0], 0);
		__vector4 vBitangent1 = __lvx(&pBitangents[i1], 0);
		__vector4 vBitangent2 = __lvx(&pBitangents[i2], 0);



		__vector4 vDelta1 = __vsubfp(vPos1, vPos0);
		__vector4 vDelta2 = __vsubfp(vPos2, vPos0);
		__vector4 vNormal = XMVector3Cross(vDelta2, vDelta1);

		__vector4 vS0 = __vspltw(vUV0, 0);
		__vector4 vT0 = __vspltw(vUV0, 1);
		__vector4 vS1 = __vsubfp(vS0, __vspltw(vUV1, 0));
		__vector4 vT1 = __vsubfp(vT0, __vspltw(vUV1, 1));
		__vector4 vS2 = __vsubfp(vS0, __vspltw(vUV2, 0));
		__vector4 vT2 = __vsubfp(vT0, __vspltw(vUV2, 1));

		__vector4 vDet = __vsubfp(__vmulfp(vS1, vT2), __vmulfp(vS2, vT1));
		__vector4 vScale = __vsel(__vrefp(vDet), vZero, __vcmpeqfp(vDet, vZero));

		__vector4 vTangent = __vmaddfp(vT2, vDelta1, __vmulfp(__vmulfp(vT1, vNegOne), vDelta2));
		__vector4 vBitangent = __vmaddfp(__vmulfp(vS2, vNegOne), vDelta1, __vmulfp(vS1, vDelta2));
		vTangent = __vmulfp(vTangent, vScale);
		vBitangent = __vmulfp(vBitangent, vScale);

		vTangent = __vrlimi(vTangent, __vmulfp(vTangent, vNegOne), 2, 0);
		vBitangent = __vrlimi(vBitangent, __vmulfp(vBitangent, vNegOne), 2, 0);





































		vNormal0 = __vaddfp(vNormal0, vNormal);
		vNormal1 = __vaddfp(vNormal1, vNormal);
		vNormal2 = __vaddfp(vNormal2, vNormal);
		vTangent0 = __vaddfp(vTangent0, vTangent);
		vTangent1 = __vaddfp(vTangent1, vTangent);
		vTangent2 = __vaddfp(vTangent2, vTangent);
		vBitangent0 = __vaddfp(vBitangent0, vBitangent);
		vBitangent1 = __vaddfp(vBitangent1, vBitangent);
		vBitangent2 = __vaddfp(vBitangent2, vBitangent);



		--numTriangles;
		++pTriangle;








		__stvx(vNormal0, &pNormals[i0], 0);
		__stvx(vTangent0, &pTangents[i0], 0);
		__stvx(vBitangent0, &pBitangents[i0], 0);
		__stvx(vNormal1, &pNormals[i1], 0);
		__stvx(vTangent1, &pTangents[i1], 0);
		__stvx(vBitangent1, &pBitangents[i1], 0);
		__stvx(vNormal2, &pNormals[i2], 0);
		__stvx(vTangent2, &pTangents[i2], 0);
		__stvx(vBitangent2, &pBitangents[i2], 0);
	}




	if (bNormalizeNormals)
	{
		TRndClothMeshVector* pNormal = m_pNormals;

		__dcbt(0, pNormal);

		for (unsigned int i = m_numOfVertices; i; --i)
		{

			__dcbt(256, pNormal);


			__vector4 vNormal = __lvx(pNormal, 0);


			vNormal = __vmulfp(vNormal, __vrsqrtefp(__vmsum3fp(vNormal, vNormal)));


			__stvx(vNormal, pNormal, 0);

			++pNormal;
		}
	}
}



// PackClothBasis is an inferred name. Map the signed basis to color and preserve unsigned occlusion.
static __forceinline __vector4 PackClothBasis(__vector4 v)
{
	static const __vector4 pack[2] = {
		{ 127.5f / 4194304.0f, 127.5f / 4194304.0f, 127.5f / 4194304.0f, 255.0f / 4194304.0f },
		{ 3.0f + 128.0f / 4194304.0f, 3.0f + 128.0f / 4194304.0f, 3.0f + 128.0f / 4194304.0f, 3.0f } };
	v = __vpermwi(v, VPERMWI_CONST(2, 1, 0, 3));
	v = __vmaddfp(v, pack[0], pack[1]);
	v = __vpkd3d(v, v, VPACK_D3DCOLOR, VPACK_32, 0);
	return __vspltw(v, 3);
}





void TRndClothMesh::RenderToVertexBuffer(unsigned short streamIndex, const TRndVtxFormat* pVtxFormat, void* pVtxBuffer) // STUB: SHH360 0x829899d0 // The 16-vertex packing loop uses different addressing and VMX spills.
{
	TRndClothMeshVector* __restrict pNormals = m_pNormals;
	TRndClothMeshVector* __restrict pTangents = m_pTangents;
	TRndClothMeshVector* __restrict pBitangents = m_pBitangents;
	TRndClothMeshVector* __restrict pNewPositions = m_pNewPositions;

	unsigned char* __restrict pOutVertBuffer = static_cast<unsigned char*>(pVtxBuffer);


	const unsigned int posOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_POSITION, 0, 0);
	const unsigned int normalOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 0);
	const unsigned int bitangentOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_BINORMAL, 0, 0);
	const unsigned int tangentOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TANGENT, 0, 0);
	const unsigned int colorOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_COLOR, 0, 0);



	unsigned short stride = const_cast<TRndVtxFormat*>(pVtxFormat)->CalculateVtxSizeForStream(0);


	__dcbt(0, pOutVertBuffer);
	__dcbt(0, pNormals);
	__dcbt(0, pTangents);
	__dcbt(0, pBitangents);
	__dcbt(0, pNewPositions);


	const unsigned int batchSize = 16;
	const unsigned int numOfVerticesToBatch = m_numOfVertices & ~(batchSize - 1);






















	const unsigned int v0 = 0 * stride;
	const unsigned int v1 = 1 * stride;
	const unsigned int v2 = 2 * stride;
	const unsigned int v3 = 3 * stride;
	const unsigned int v4 = 4 * stride;
	const unsigned int v5 = 5 * stride;
	const unsigned int v6 = 6 * stride;
	const unsigned int v7 = 7 * stride;
	const unsigned int v8 = 8 * stride;
	const unsigned int v9 = 9 * stride;
	const unsigned int v10 = 10 * stride;
	const unsigned int v11 = 11 * stride;
	const unsigned int v12 = 12 * stride;
	const unsigned int v13 = 13 * stride;
	const unsigned int v14 = 14 * stride;
	const unsigned int v15 = 15 * stride;







	TRndClothMeshVector minVec(5000000.0f, 5000000.0f, 5000000.0f, 5000000.0f);
	__vector4 vMin = __lvx(&minVec, 0);
	__vector4 vMax = __vmulfp(vMin, __vcfsx(__vspltisb(-1), 0));






















	// Retain the ambient occlusion byte in the original normal.
	__vector4 vAOScale = { 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f, 1.0f / 255.0f };
	__vector4 vNibble = __vspltisw(15);
	__vector4 vMask = __vor(vNibble, __vslw(vNibble, __vspltisw(4)));

	__vector4 vShift = __vslw(__vspltisw(12), __vspltisw(1));

	unsigned int vertIndex;

	for (vertIndex = 0; vertIndex < numOfVerticesToBatch; vertIndex += batchSize)
	{

		__dcbt(128, pNormals);
		__dcbt(128, pTangents);
		__dcbt(128, pBitangents);
		__dcbt(128, pNewPositions);
		__dcbt(256, pNormals);
		__dcbt(256, pTangents);
		__dcbt(256, pBitangents);
		__dcbt(256, pNewPositions);


		__vector4 vPos0 = __lvx(pNewPositions, 0 * sizeof(TRndClothMeshVector));
		__vector4 vPos1 = __lvx(pNewPositions, 1 * sizeof(TRndClothMeshVector));
		__vector4 vPos2 = __lvx(pNewPositions, 2 * sizeof(TRndClothMeshVector));
		__vector4 vPos3 = __lvx(pNewPositions, 3 * sizeof(TRndClothMeshVector));
		__vector4 vPos4 = __lvx(pNewPositions, 4 * sizeof(TRndClothMeshVector));
		__vector4 vPos5 = __lvx(pNewPositions, 5 * sizeof(TRndClothMeshVector));
		__vector4 vPos6 = __lvx(pNewPositions, 6 * sizeof(TRndClothMeshVector));
		__vector4 vPos7 = __lvx(pNewPositions, 7 * sizeof(TRndClothMeshVector));
		__vector4 vPos8 = __lvx(pNewPositions, 8 * sizeof(TRndClothMeshVector));
		__vector4 vPos9 = __lvx(pNewPositions, 9 * sizeof(TRndClothMeshVector));
		__vector4 vPos10 = __lvx(pNewPositions, 10 * sizeof(TRndClothMeshVector));
		__vector4 vPos11 = __lvx(pNewPositions, 11 * sizeof(TRndClothMeshVector));
		__vector4 vPos12 = __lvx(pNewPositions, 12 * sizeof(TRndClothMeshVector));
		__vector4 vPos13 = __lvx(pNewPositions, 13 * sizeof(TRndClothMeshVector));
		__vector4 vPos14 = __lvx(pNewPositions, 14 * sizeof(TRndClothMeshVector));
		__vector4 vPos15 = __lvx(pNewPositions, 15 * sizeof(TRndClothMeshVector));



		__vector4 vNormal0 = __lvx(pNormals + 0, 0);
		__vector4 vNormal1 = __lvx(pNormals + 1, 0);
		__vector4 vNormal2 = __lvx(pNormals + 2, 0);
		__vector4 vNormal3 = __lvx(pNormals + 3, 0);
		__vector4 vNormal4 = __lvx(pNormals + 4, 0);
		__vector4 vNormal5 = __lvx(pNormals + 5, 0);
		__vector4 vNormal6 = __lvx(pNormals + 6, 0);
		__vector4 vNormal7 = __lvx(pNormals + 7, 0);
		__vector4 vNormal8 = __lvx(pNormals + 8, 0);
		__vector4 vNormal9 = __lvx(pNormals + 9, 0);
		__vector4 vNormal10 = __lvx(pNormals + 10, 0);
		__vector4 vNormal11 = __lvx(pNormals + 11, 0);
		__vector4 vNormal12 = __lvx(pNormals + 12, 0);
		__vector4 vNormal13 = __lvx(pNormals + 13, 0);
		__vector4 vNormal14 = __lvx(pNormals + 14, 0);
		__vector4 vNormal15 = __lvx(pNormals + 15, 0);


		__vector4 vTangent0 = __lvx(pTangents + 0, 0);
		__vector4 vTangent1 = __lvx(pTangents + 1, 0);
		__vector4 vTangent2 = __lvx(pTangents + 2, 0);
		__vector4 vTangent3 = __lvx(pTangents + 3, 0);
		__vector4 vTangent4 = __lvx(pTangents + 4, 0);
		__vector4 vTangent5 = __lvx(pTangents + 5, 0);
		__vector4 vTangent6 = __lvx(pTangents + 6, 0);
		__vector4 vTangent7 = __lvx(pTangents + 7, 0);
		__vector4 vTangent8 = __lvx(pTangents + 8, 0);
		__vector4 vTangent9 = __lvx(pTangents + 9, 0);
		__vector4 vTangent10 = __lvx(pTangents + 10, 0);
		__vector4 vTangent11 = __lvx(pTangents + 11, 0);
		__vector4 vTangent12 = __lvx(pTangents + 12, 0);
		__vector4 vTangent13 = __lvx(pTangents + 13, 0);
		__vector4 vTangent14 = __lvx(pTangents + 14, 0);
		__vector4 vTangent15 = __lvx(pTangents + 15, 0);


		__vector4 vBitangent0 = __lvx(pBitangents + 0, 0);
		__vector4 vBitangent1 = __lvx(pBitangents + 1, 0);
		__vector4 vBitangent2 = __lvx(pBitangents + 2, 0);
		__vector4 vBitangent3 = __lvx(pBitangents + 3, 0);
		__vector4 vBitangent4 = __lvx(pBitangents + 4, 0);
		__vector4 vBitangent5 = __lvx(pBitangents + 5, 0);
		__vector4 vBitangent6 = __lvx(pBitangents + 6, 0);
		__vector4 vBitangent7 = __lvx(pBitangents + 7, 0);
		__vector4 vBitangent8 = __lvx(pBitangents + 8, 0);
		__vector4 vBitangent9 = __lvx(pBitangents + 9, 0);
		__vector4 vBitangent10 = __lvx(pBitangents + 10, 0);
		__vector4 vBitangent11 = __lvx(pBitangents + 11, 0);
		__vector4 vBitangent12 = __lvx(pBitangents + 12, 0);
		__vector4 vBitangent13 = __lvx(pBitangents + 13, 0);
		__vector4 vBitangent14 = __lvx(pBitangents + 14, 0);
		__vector4 vBitangent15 = __lvx(pBitangents + 15, 0);



		vNormal0 = __vmulfp(vNormal0, __vrsqrtefp(__vmsum3fp(vNormal0, vNormal0)));
		vNormal1 = __vmulfp(vNormal1, __vrsqrtefp(__vmsum3fp(vNormal1, vNormal1)));
		vNormal2 = __vmulfp(vNormal2, __vrsqrtefp(__vmsum3fp(vNormal2, vNormal2)));
		vNormal3 = __vmulfp(vNormal3, __vrsqrtefp(__vmsum3fp(vNormal3, vNormal3)));
		vNormal4 = __vmulfp(vNormal4, __vrsqrtefp(__vmsum3fp(vNormal4, vNormal4)));
		vNormal5 = __vmulfp(vNormal5, __vrsqrtefp(__vmsum3fp(vNormal5, vNormal5)));
		vNormal6 = __vmulfp(vNormal6, __vrsqrtefp(__vmsum3fp(vNormal6, vNormal6)));
		vNormal7 = __vmulfp(vNormal7, __vrsqrtefp(__vmsum3fp(vNormal7, vNormal7)));
		vNormal8 = __vmulfp(vNormal8, __vrsqrtefp(__vmsum3fp(vNormal8, vNormal8)));
		vNormal9 = __vmulfp(vNormal9, __vrsqrtefp(__vmsum3fp(vNormal9, vNormal9)));
		vNormal10 = __vmulfp(vNormal10, __vrsqrtefp(__vmsum3fp(vNormal10, vNormal10)));
		vNormal11 = __vmulfp(vNormal11, __vrsqrtefp(__vmsum3fp(vNormal11, vNormal11)));
		vNormal12 = __vmulfp(vNormal12, __vrsqrtefp(__vmsum3fp(vNormal12, vNormal12)));
		vNormal13 = __vmulfp(vNormal13, __vrsqrtefp(__vmsum3fp(vNormal13, vNormal13)));
		vNormal14 = __vmulfp(vNormal14, __vrsqrtefp(__vmsum3fp(vNormal14, vNormal14)));
		vNormal15 = __vmulfp(vNormal15, __vrsqrtefp(__vmsum3fp(vNormal15, vNormal15)));


		vTangent0 = __vmulfp(vTangent0, __vrsqrtefp(__vmsum3fp(vTangent0, vTangent0)));
		vTangent1 = __vmulfp(vTangent1, __vrsqrtefp(__vmsum3fp(vTangent1, vTangent1)));
		vTangent2 = __vmulfp(vTangent2, __vrsqrtefp(__vmsum3fp(vTangent2, vTangent2)));
		vTangent3 = __vmulfp(vTangent3, __vrsqrtefp(__vmsum3fp(vTangent3, vTangent3)));
		vTangent4 = __vmulfp(vTangent4, __vrsqrtefp(__vmsum3fp(vTangent4, vTangent4)));
		vTangent5 = __vmulfp(vTangent5, __vrsqrtefp(__vmsum3fp(vTangent5, vTangent5)));
		vTangent6 = __vmulfp(vTangent6, __vrsqrtefp(__vmsum3fp(vTangent6, vTangent6)));
		vTangent7 = __vmulfp(vTangent7, __vrsqrtefp(__vmsum3fp(vTangent7, vTangent7)));
		vTangent8 = __vmulfp(vTangent8, __vrsqrtefp(__vmsum3fp(vTangent8, vTangent8)));
		vTangent9 = __vmulfp(vTangent9, __vrsqrtefp(__vmsum3fp(vTangent9, vTangent9)));
		vTangent10 = __vmulfp(vTangent10, __vrsqrtefp(__vmsum3fp(vTangent10, vTangent10)));
		vTangent11 = __vmulfp(vTangent11, __vrsqrtefp(__vmsum3fp(vTangent11, vTangent11)));
		vTangent12 = __vmulfp(vTangent12, __vrsqrtefp(__vmsum3fp(vTangent12, vTangent12)));
		vTangent13 = __vmulfp(vTangent13, __vrsqrtefp(__vmsum3fp(vTangent13, vTangent13)));
		vTangent14 = __vmulfp(vTangent14, __vrsqrtefp(__vmsum3fp(vTangent14, vTangent14)));
		vTangent15 = __vmulfp(vTangent15, __vrsqrtefp(__vmsum3fp(vTangent15, vTangent15)));


		vBitangent0 = __vmulfp(vBitangent0, __vrsqrtefp(__vmsum3fp(vBitangent0, vBitangent0)));
		vBitangent1 = __vmulfp(vBitangent1, __vrsqrtefp(__vmsum3fp(vBitangent1, vBitangent1)));
		vBitangent2 = __vmulfp(vBitangent2, __vrsqrtefp(__vmsum3fp(vBitangent2, vBitangent2)));
		vBitangent3 = __vmulfp(vBitangent3, __vrsqrtefp(__vmsum3fp(vBitangent3, vBitangent3)));
		vBitangent4 = __vmulfp(vBitangent4, __vrsqrtefp(__vmsum3fp(vBitangent4, vBitangent4)));
		vBitangent5 = __vmulfp(vBitangent5, __vrsqrtefp(__vmsum3fp(vBitangent5, vBitangent5)));
		vBitangent6 = __vmulfp(vBitangent6, __vrsqrtefp(__vmsum3fp(vBitangent6, vBitangent6)));
		vBitangent7 = __vmulfp(vBitangent7, __vrsqrtefp(__vmsum3fp(vBitangent7, vBitangent7)));
		vBitangent8 = __vmulfp(vBitangent8, __vrsqrtefp(__vmsum3fp(vBitangent8, vBitangent8)));
		vBitangent9 = __vmulfp(vBitangent9, __vrsqrtefp(__vmsum3fp(vBitangent9, vBitangent9)));
		vBitangent10 = __vmulfp(vBitangent10, __vrsqrtefp(__vmsum3fp(vBitangent10, vBitangent10)));
		vBitangent11 = __vmulfp(vBitangent11, __vrsqrtefp(__vmsum3fp(vBitangent11, vBitangent11)));
		vBitangent12 = __vmulfp(vBitangent12, __vrsqrtefp(__vmsum3fp(vBitangent12, vBitangent12)));
		vBitangent13 = __vmulfp(vBitangent13, __vrsqrtefp(__vmsum3fp(vBitangent13, vBitangent13)));
		vBitangent14 = __vmulfp(vBitangent14, __vrsqrtefp(__vmsum3fp(vBitangent14, vBitangent14)));
		vBitangent15 = __vmulfp(vBitangent15, __vrsqrtefp(__vmsum3fp(vBitangent15, vBitangent15)));




		vMin = __vminfp(vMin, vPos0);
		vMin = __vminfp(vMin, vPos1);
		vMin = __vminfp(vMin, vPos2);
		vMin = __vminfp(vMin, vPos3);
		vMin = __vminfp(vMin, vPos4);
		vMin = __vminfp(vMin, vPos5);
		vMin = __vminfp(vMin, vPos6);
		vMin = __vminfp(vMin, vPos7);
		vMin = __vminfp(vMin, vPos8);
		vMin = __vminfp(vMin, vPos9);
		vMin = __vminfp(vMin, vPos10);
		vMin = __vminfp(vMin, vPos11);
		vMin = __vminfp(vMin, vPos12);
		vMin = __vminfp(vMin, vPos13);
		vMin = __vminfp(vMin, vPos14);
		vMin = __vminfp(vMin, vPos15);

		vMax = __vmaxfp(vMax, vPos0);
		vMax = __vmaxfp(vMax, vPos1);
		vMax = __vmaxfp(vMax, vPos2);
		vMax = __vmaxfp(vMax, vPos3);
		vMax = __vmaxfp(vMax, vPos4);
		vMax = __vmaxfp(vMax, vPos5);
		vMax = __vmaxfp(vMax, vPos6);
		vMax = __vmaxfp(vMax, vPos7);
		vMax = __vmaxfp(vMax, vPos8);
		vMax = __vmaxfp(vMax, vPos9);
		vMax = __vmaxfp(vMax, vPos10);
		vMax = __vmaxfp(vMax, vPos11);
		vMax = __vmaxfp(vMax, vPos12);
		vMax = __vmaxfp(vMax, vPos13);
		vMax = __vmaxfp(vMax, vPos14);
		vMax = __vmaxfp(vMax, vPos15);


		__vector4 vAO0 = __loadunalignedvector(pOutVertBuffer + normalOffset + v0);
		__vector4 vAO1 = __loadunalignedvector(pOutVertBuffer + normalOffset + v1);
		__vector4 vAO2 = __loadunalignedvector(pOutVertBuffer + normalOffset + v2);
		__vector4 vAO3 = __loadunalignedvector(pOutVertBuffer + normalOffset + v3);
		__vector4 vAO4 = __loadunalignedvector(pOutVertBuffer + normalOffset + v4);
		__vector4 vAO5 = __loadunalignedvector(pOutVertBuffer + normalOffset + v5);
		__vector4 vAO6 = __loadunalignedvector(pOutVertBuffer + normalOffset + v6);
		__vector4 vAO7 = __loadunalignedvector(pOutVertBuffer + normalOffset + v7);
		__vector4 vAO8 = __loadunalignedvector(pOutVertBuffer + normalOffset + v8);
		__vector4 vAO9 = __loadunalignedvector(pOutVertBuffer + normalOffset + v9);
		__vector4 vAO10 = __loadunalignedvector(pOutVertBuffer + normalOffset + v10);
		__vector4 vAO11 = __loadunalignedvector(pOutVertBuffer + normalOffset + v11);
		__vector4 vAO12 = __loadunalignedvector(pOutVertBuffer + normalOffset + v12);
		__vector4 vAO13 = __loadunalignedvector(pOutVertBuffer + normalOffset + v13);
		__vector4 vAO14 = __loadunalignedvector(pOutVertBuffer + normalOffset + v14);
		__vector4 vAO15 = __loadunalignedvector(pOutVertBuffer + normalOffset + v15);


		vAO0 = __vsrw(__vspltw(vAO0, 0), vShift);
		vAO1 = __vsrw(__vspltw(vAO1, 0), vShift);
		vAO2 = __vsrw(__vspltw(vAO2, 0), vShift);
		vAO3 = __vsrw(__vspltw(vAO3, 0), vShift);
		vAO4 = __vsrw(__vspltw(vAO4, 0), vShift);
		vAO5 = __vsrw(__vspltw(vAO5, 0), vShift);
		vAO6 = __vsrw(__vspltw(vAO6, 0), vShift);
		vAO7 = __vsrw(__vspltw(vAO7, 0), vShift);
		vAO8 = __vsrw(__vspltw(vAO8, 0), vShift);
		vAO9 = __vsrw(__vspltw(vAO9, 0), vShift);
		vAO10 = __vsrw(__vspltw(vAO10, 0), vShift);
		vAO11 = __vsrw(__vspltw(vAO11, 0), vShift);
		vAO12 = __vsrw(__vspltw(vAO12, 0), vShift);
		vAO13 = __vsrw(__vspltw(vAO13, 0), vShift);
		vAO14 = __vsrw(__vspltw(vAO14, 0), vShift);
		vAO15 = __vsrw(__vspltw(vAO15, 0), vShift);


		vAO0 = __vmulfp(__vcfux(__vand(vAO0, vMask), 0), vAOScale);
		vAO1 = __vmulfp(__vcfux(__vand(vAO1, vMask), 0), vAOScale);
		vAO2 = __vmulfp(__vcfux(__vand(vAO2, vMask), 0), vAOScale);
		vAO3 = __vmulfp(__vcfux(__vand(vAO3, vMask), 0), vAOScale);
		vAO4 = __vmulfp(__vcfux(__vand(vAO4, vMask), 0), vAOScale);
		vAO5 = __vmulfp(__vcfux(__vand(vAO5, vMask), 0), vAOScale);
		vAO6 = __vmulfp(__vcfux(__vand(vAO6, vMask), 0), vAOScale);
		vAO7 = __vmulfp(__vcfux(__vand(vAO7, vMask), 0), vAOScale);
		vAO8 = __vmulfp(__vcfux(__vand(vAO8, vMask), 0), vAOScale);
		vAO9 = __vmulfp(__vcfux(__vand(vAO9, vMask), 0), vAOScale);
		vAO10 = __vmulfp(__vcfux(__vand(vAO10, vMask), 0), vAOScale);
		vAO11 = __vmulfp(__vcfux(__vand(vAO11, vMask), 0), vAOScale);
		vAO12 = __vmulfp(__vcfux(__vand(vAO12, vMask), 0), vAOScale);
		vAO13 = __vmulfp(__vcfux(__vand(vAO13, vMask), 0), vAOScale);
		vAO14 = __vmulfp(__vcfux(__vand(vAO14, vMask), 0), vAOScale);
		vAO15 = __vmulfp(__vcfux(__vand(vAO15, vMask), 0), vAOScale);


		vNormal0 = __vrlimi(vNormal0, vAO0, 1, 0);
		vNormal1 = __vrlimi(vNormal1, vAO1, 1, 0);
		vNormal2 = __vrlimi(vNormal2, vAO2, 1, 0);
		vNormal3 = __vrlimi(vNormal3, vAO3, 1, 0);
		vNormal4 = __vrlimi(vNormal4, vAO4, 1, 0);
		vNormal5 = __vrlimi(vNormal5, vAO5, 1, 0);
		vNormal6 = __vrlimi(vNormal6, vAO6, 1, 0);
		vNormal7 = __vrlimi(vNormal7, vAO7, 1, 0);
		vNormal8 = __vrlimi(vNormal8, vAO8, 1, 0);
		vNormal9 = __vrlimi(vNormal9, vAO9, 1, 0);
		vNormal10 = __vrlimi(vNormal10, vAO10, 1, 0);
		vNormal11 = __vrlimi(vNormal11, vAO11, 1, 0);
		vNormal12 = __vrlimi(vNormal12, vAO12, 1, 0);
		vNormal13 = __vrlimi(vNormal13, vAO13, 1, 0);
		vNormal14 = __vrlimi(vNormal14, vAO14, 1, 0);
		vNormal15 = __vrlimi(vNormal15, vAO15, 1, 0);


		__vector4 vPackedNormal0 = PackClothBasis(vNormal0);
		__vector4 vPackedNormal1 = PackClothBasis(vNormal1);
		__vector4 vPackedNormal2 = PackClothBasis(vNormal2);
		__vector4 vPackedNormal3 = PackClothBasis(vNormal3);
		__vector4 vPackedNormal4 = PackClothBasis(vNormal4);
		__vector4 vPackedNormal5 = PackClothBasis(vNormal5);
		__vector4 vPackedNormal6 = PackClothBasis(vNormal6);
		__vector4 vPackedNormal7 = PackClothBasis(vNormal7);
		__vector4 vPackedNormal8 = PackClothBasis(vNormal8);
		__vector4 vPackedNormal9 = PackClothBasis(vNormal9);
		__vector4 vPackedNormal10 = PackClothBasis(vNormal10);
		__vector4 vPackedNormal11 = PackClothBasis(vNormal11);
		__vector4 vPackedNormal12 = PackClothBasis(vNormal12);
		__vector4 vPackedNormal13 = PackClothBasis(vNormal13);
		__vector4 vPackedNormal14 = PackClothBasis(vNormal14);
		__vector4 vPackedNormal15 = PackClothBasis(vNormal15);


		__vector4 vPackedTangent0 = PackClothBasis(vTangent0);
		__vector4 vPackedTangent1 = PackClothBasis(vTangent1);
		__vector4 vPackedTangent2 = PackClothBasis(vTangent2);
		__vector4 vPackedTangent3 = PackClothBasis(vTangent3);
		__vector4 vPackedTangent4 = PackClothBasis(vTangent4);
		__vector4 vPackedTangent5 = PackClothBasis(vTangent5);
		__vector4 vPackedTangent6 = PackClothBasis(vTangent6);
		__vector4 vPackedTangent7 = PackClothBasis(vTangent7);
		__vector4 vPackedTangent8 = PackClothBasis(vTangent8);
		__vector4 vPackedTangent9 = PackClothBasis(vTangent9);
		__vector4 vPackedTangent10 = PackClothBasis(vTangent10);
		__vector4 vPackedTangent11 = PackClothBasis(vTangent11);
		__vector4 vPackedTangent12 = PackClothBasis(vTangent12);
		__vector4 vPackedTangent13 = PackClothBasis(vTangent13);
		__vector4 vPackedTangent14 = PackClothBasis(vTangent14);
		__vector4 vPackedTangent15 = PackClothBasis(vTangent15);


		__vector4 vPackedBitangent0 = PackClothBasis(vBitangent0);
		__vector4 vPackedBitangent1 = PackClothBasis(vBitangent1);
		__vector4 vPackedBitangent2 = PackClothBasis(vBitangent2);
		__vector4 vPackedBitangent3 = PackClothBasis(vBitangent3);
		__vector4 vPackedBitangent4 = PackClothBasis(vBitangent4);
		__vector4 vPackedBitangent5 = PackClothBasis(vBitangent5);
		__vector4 vPackedBitangent6 = PackClothBasis(vBitangent6);
		__vector4 vPackedBitangent7 = PackClothBasis(vBitangent7);
		__vector4 vPackedBitangent8 = PackClothBasis(vBitangent8);
		__vector4 vPackedBitangent9 = PackClothBasis(vBitangent9);
		__vector4 vPackedBitangent10 = PackClothBasis(vBitangent10);
		__vector4 vPackedBitangent11 = PackClothBasis(vBitangent11);
		__vector4 vPackedBitangent12 = PackClothBasis(vBitangent12);
		__vector4 vPackedBitangent13 = PackClothBasis(vBitangent13);
		__vector4 vPackedBitangent14 = PackClothBasis(vBitangent14);
		__vector4 vPackedBitangent15 = PackClothBasis(vBitangent15);


		vPos0 = __vrlimi(vPos0, vPackedNormal0, 1, 0);
		vPos1 = __vrlimi(vPos1, vPackedNormal1, 1, 0);
		vPos2 = __vrlimi(vPos2, vPackedNormal2, 1, 0);
		vPos3 = __vrlimi(vPos3, vPackedNormal3, 1, 0);
		vPos4 = __vrlimi(vPos4, vPackedNormal4, 1, 0);
		vPos5 = __vrlimi(vPos5, vPackedNormal5, 1, 0);
		vPos6 = __vrlimi(vPos6, vPackedNormal6, 1, 0);
		vPos7 = __vrlimi(vPos7, vPackedNormal7, 1, 0);
		vPos8 = __vrlimi(vPos8, vPackedNormal8, 1, 0);
		vPos9 = __vrlimi(vPos9, vPackedNormal9, 1, 0);
		vPos10 = __vrlimi(vPos10, vPackedNormal10, 1, 0);
		vPos11 = __vrlimi(vPos11, vPackedNormal11, 1, 0);
		vPos12 = __vrlimi(vPos12, vPackedNormal12, 1, 0);
		vPos13 = __vrlimi(vPos13, vPackedNormal13, 1, 0);
		vPos14 = __vrlimi(vPos14, vPackedNormal14, 1, 0);
		vPos15 = __vrlimi(vPos15, vPackedNormal15, 1, 0);


		__storeunalignedvector(vPos0, pOutVertBuffer + posOffset + v0);
		__storeunalignedvector(vPos1, pOutVertBuffer + posOffset + v1);
		__storeunalignedvector(vPos2, pOutVertBuffer + posOffset + v2);
		__storeunalignedvector(vPos3, pOutVertBuffer + posOffset + v3);
		__storeunalignedvector(vPos4, pOutVertBuffer + posOffset + v4);
		__storeunalignedvector(vPos5, pOutVertBuffer + posOffset + v5);
		__storeunalignedvector(vPos6, pOutVertBuffer + posOffset + v6);
		__storeunalignedvector(vPos7, pOutVertBuffer + posOffset + v7);
		__storeunalignedvector(vPos8, pOutVertBuffer + posOffset + v8);
		__storeunalignedvector(vPos9, pOutVertBuffer + posOffset + v9);
		__storeunalignedvector(vPos10, pOutVertBuffer + posOffset + v10);
		__storeunalignedvector(vPos11, pOutVertBuffer + posOffset + v11);
		__storeunalignedvector(vPos12, pOutVertBuffer + posOffset + v12);
		__storeunalignedvector(vPos13, pOutVertBuffer + posOffset + v13);
		__storeunalignedvector(vPos14, pOutVertBuffer + posOffset + v14);
		__storeunalignedvector(vPos15, pOutVertBuffer + posOffset + v15);


		__stvewx(vPackedTangent0, pOutVertBuffer, tangentOffset + v0);
		__stvewx(vPackedTangent1, pOutVertBuffer, tangentOffset + v1);
		__stvewx(vPackedTangent2, pOutVertBuffer, tangentOffset + v2);
		__stvewx(vPackedTangent3, pOutVertBuffer, tangentOffset + v3);
		__stvewx(vPackedTangent4, pOutVertBuffer, tangentOffset + v4);
		__stvewx(vPackedTangent5, pOutVertBuffer, tangentOffset + v5);
		__stvewx(vPackedTangent6, pOutVertBuffer, tangentOffset + v6);
		__stvewx(vPackedTangent7, pOutVertBuffer, tangentOffset + v7);
		__stvewx(vPackedTangent8, pOutVertBuffer, tangentOffset + v8);
		__stvewx(vPackedTangent9, pOutVertBuffer, tangentOffset + v9);
		__stvewx(vPackedTangent10, pOutVertBuffer, tangentOffset + v10);
		__stvewx(vPackedTangent11, pOutVertBuffer, tangentOffset + v11);
		__stvewx(vPackedTangent12, pOutVertBuffer, tangentOffset + v12);
		__stvewx(vPackedTangent13, pOutVertBuffer, tangentOffset + v13);
		__stvewx(vPackedTangent14, pOutVertBuffer, tangentOffset + v14);
		__stvewx(vPackedTangent15, pOutVertBuffer, tangentOffset + v15);


		__stvewx(vPackedBitangent0, pOutVertBuffer, bitangentOffset + v0);
		__stvewx(vPackedBitangent1, pOutVertBuffer, bitangentOffset + v1);
		__stvewx(vPackedBitangent2, pOutVertBuffer, bitangentOffset + v2);
		__stvewx(vPackedBitangent3, pOutVertBuffer, bitangentOffset + v3);
		__stvewx(vPackedBitangent4, pOutVertBuffer, bitangentOffset + v4);
		__stvewx(vPackedBitangent5, pOutVertBuffer, bitangentOffset + v5);
		__stvewx(vPackedBitangent6, pOutVertBuffer, bitangentOffset + v6);
		__stvewx(vPackedBitangent7, pOutVertBuffer, bitangentOffset + v7);
		__stvewx(vPackedBitangent8, pOutVertBuffer, bitangentOffset + v8);
		__stvewx(vPackedBitangent9, pOutVertBuffer, bitangentOffset + v9);
		__stvewx(vPackedBitangent10, pOutVertBuffer, bitangentOffset + v10);
		__stvewx(vPackedBitangent11, pOutVertBuffer, bitangentOffset + v11);
		__stvewx(vPackedBitangent12, pOutVertBuffer, bitangentOffset + v12);
		__stvewx(vPackedBitangent13, pOutVertBuffer, bitangentOffset + v13);
		__stvewx(vPackedBitangent14, pOutVertBuffer, bitangentOffset + v14);
		__stvewx(vPackedBitangent15, pOutVertBuffer, bitangentOffset + v15);


		__stvx(vNormal0, pNormals + 0, 0);
		__stvx(vNormal1, pNormals + 1, 0);
		__stvx(vNormal2, pNormals + 2, 0);
		__stvx(vNormal3, pNormals + 3, 0);
		__stvx(vNormal4, pNormals + 4, 0);
		__stvx(vNormal5, pNormals + 5, 0);
		__stvx(vNormal6, pNormals + 6, 0);
		__stvx(vNormal7, pNormals + 7, 0);
		__stvx(vNormal8, pNormals + 8, 0);
		__stvx(vNormal9, pNormals + 9, 0);
		__stvx(vNormal10, pNormals + 10, 0);
		__stvx(vNormal11, pNormals + 11, 0);
		__stvx(vNormal12, pNormals + 12, 0);
		__stvx(vNormal13, pNormals + 13, 0);
		__stvx(vNormal14, pNormals + 14, 0);
		__stvx(vNormal15, pNormals + 15, 0);


		__stvx(vTangent0, pTangents + 0, 0);
		__stvx(vTangent1, pTangents + 1, 0);
		__stvx(vTangent2, pTangents + 2, 0);
		__stvx(vTangent3, pTangents + 3, 0);
		__stvx(vTangent4, pTangents + 4, 0);
		__stvx(vTangent5, pTangents + 5, 0);
		__stvx(vTangent6, pTangents + 6, 0);
		__stvx(vTangent7, pTangents + 7, 0);
		__stvx(vTangent8, pTangents + 8, 0);
		__stvx(vTangent9, pTangents + 9, 0);
		__stvx(vTangent10, pTangents + 10, 0);
		__stvx(vTangent11, pTangents + 11, 0);
		__stvx(vTangent12, pTangents + 12, 0);
		__stvx(vTangent13, pTangents + 13, 0);
		__stvx(vTangent14, pTangents + 14, 0);
		__stvx(vTangent15, pTangents + 15, 0);


		__stvx(vBitangent0, pBitangents + 0, 0);
		__stvx(vBitangent1, pBitangents + 1, 0);
		__stvx(vBitangent2, pBitangents + 2, 0);
		__stvx(vBitangent3, pBitangents + 3, 0);
		__stvx(vBitangent4, pBitangents + 4, 0);
		__stvx(vBitangent5, pBitangents + 5, 0);
		__stvx(vBitangent6, pBitangents + 6, 0);
		__stvx(vBitangent7, pBitangents + 7, 0);
		__stvx(vBitangent8, pBitangents + 8, 0);
		__stvx(vBitangent9, pBitangents + 9, 0);
		__stvx(vBitangent10, pBitangents + 10, 0);
		__stvx(vBitangent11, pBitangents + 11, 0);
		__stvx(vBitangent12, pBitangents + 12, 0);
		__stvx(vBitangent13, pBitangents + 13, 0);
		__stvx(vBitangent14, pBitangents + 14, 0);
		__stvx(vBitangent15, pBitangents + 15, 0);




















		pNormals += batchSize;
		pTangents += batchSize;
		pBitangents += batchSize;
		pNewPositions += batchSize;
		pOutVertBuffer += batchSize * stride;
	}


	for (; vertIndex < m_numOfVertices; ++vertIndex)
	{



















		__vector4 vNormal = __lvx(pNormals, 0);
		__vector4 vTangent = __lvx(pTangents, 0);
		__vector4 vBitangent = __lvx(pBitangents, 0);
		__vector4 vPos = __lvx(pNewPositions, 0);

		__vector4 vAO = __loadunalignedvector(pOutVertBuffer + normalOffset);
		vAO = __vsrw(__vspltw(vAO, 0), vShift);
		vAO = __vmulfp(__vcfux(__vand(vAO, vMask), 0), vAOScale);

		vMin = __vminfp(vMin, vPos);
		vMax = __vmaxfp(vMax, vPos);



		vNormal = __vmulfp(vNormal, __vrsqrtefp(__vmsum3fp(vNormal, vNormal)));
		vTangent = __vmulfp(vTangent, __vrsqrtefp(__vmsum3fp(vTangent, vTangent)));
		vBitangent = __vmulfp(vBitangent, __vrsqrtefp(__vmsum3fp(vBitangent, vBitangent)));

		vNormal = __vrlimi(vNormal, vAO, 1, 0);

		__vector4 vPackedNormal = PackClothBasis(vNormal);
		__vector4 vPackedTangent = PackClothBasis(vTangent);
		__vector4 vPackedBitangent = PackClothBasis(vBitangent);

		vPos = __vrlimi(vPos, vPackedNormal, 1, 0);
		__storeunalignedvector(vPos, pOutVertBuffer + posOffset);
		__stvewx(vPackedTangent, pOutVertBuffer, tangentOffset);
		__stvewx(vPackedBitangent, pOutVertBuffer, bitangentOffset);

		__stvx(vNormal, pNormals, 0);
		__stvx(vTangent, pTangents, 0);
		__stvx(vBitangent, pBitangents, 0);

		++pNormals;
		++pTangents;
		++pBitangents;

		++pNewPositions;

		pOutVertBuffer += stride;
	}


	__stvx(vMin, &m_vMinPosition, 0);
	__stvx(vMax, &m_vMaxPosition, 0);
}
#endif
