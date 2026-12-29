// FXParticleEmitterMesh.cpp -- model-backed particle emitter

#include "FXParticleEmitterMesh.h"
#include "StdAssert.h"



// TFXParticleEmitterMesh::TFXParticleEmitterMesh
TFXParticleEmitterMesh::TFXParticleEmitterMesh() // FUNCTION: SHH 0x10feb670 // FUNCTION: SHH360 0x8282b998
{
	m_pMesh = 0;
	m_bWarned = false;
	m_Types = tecMesh;

}
// TFXParticleEmitterMesh::GetVector
bool TFXParticleEmitterMesh::GetVector(TVector& aPosition, TVector& aVector) // FUNCTION: SHH 0x10feb6d0 // FUNCTION: SHH360 0x8282b980
{
	return false;
}
// TFXParticleEmitterMesh::GetDims
TVector* TFXParticleEmitterMesh::GetDims() // FUNCTION: SHH 0x10feb6e0 // FUNCTION: SHH360 0x8282b988
{
	return 0;
}
// TFXParticleEmitterMesh::SetMesh
void TFXParticleEmitterMesh::SetMesh(TResource<TRndModel>& pMeshInstance) // FUNCTION: SHH 0x10feb6f0 // FUNCTION: SHH360 0x8282ba58
{
	ASSERT(pMeshInstance.IsPtrValid());
}

// TFXParticleEmitterMesh::GetMesh
TResource<TRndModel>& TFXParticleEmitterMesh::GetMesh() // FUNCTION: SHH 0x10feb750 // FUNCTION: SHH360 0x8282b990
{
	return m_pMesh;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10feb7c0 ??_ETFXParticleEmitterMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x8282ba08

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8282ba00 ??1TFXParticleEmitterMesh@@UAA@XZ
