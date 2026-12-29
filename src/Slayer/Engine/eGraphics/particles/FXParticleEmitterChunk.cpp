// FXParticleEmitterChunk.cpp -- particle emission from chunk transforms

#include "FXParticleEmitterChunk.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
// TFXParticleEmitterChunk::TFXParticleEmitterChunk
TFXParticleEmitterChunk::TFXParticleEmitterChunk(TArray<TMatrix4*>* pdEmissionArray) : m_nIndex(0) // FUNCTION: SHH 0x10feafa0 // FUNCTION: SHH360 0x8282b670
{
	ASSERTMSG(pdEmissionArray, TString("TParticleChunkEmitter() - ERROR: A valid array of chunks MUST be used!  -DAM"));


	m_pdEmissionArray = pdEmissionArray;
	m_Types = tecChunks;
	if (m_pdEmissionArray)
		m_EmissionMultipier = m_pdEmissionArray->Length();
}
// TFXParticleEmitterChunk::GetVector
bool TFXParticleEmitterChunk::GetVector(TVector& aPosition, TVector& aVector) // FUNCTION: SHH 0x10feb0e0 // FUNCTION: SHH360 0x8282b7a8
{
	ASSERTMSG(m_pdEmissionArray, TString("TParticleChunkEmitter::GetVector() - In order to attach particles to Chunks, a valid emission array MUST be created and passed in to the IFXGroup!  -DAM"));



	bool wasEmitted = false;


	TFXParticleEmitterObject::GetVector(aPosition, aVector);

	if (m_nIndex >= m_pdEmissionArray->Length())
		m_nIndex = 0;

	ASSERTMSG((m_nIndex < m_pdEmissionArray->Length()), TString("TParticleChunkEmitter::GetVector() - Index (%d) is out of bounds (%d)  -DAM", m_nIndex, m_pdEmissionArray->Length()));

	TMatrix4* pMatrix = (*m_pdEmissionArray)[m_nIndex];

	ASSERTMSG(pMatrix, "TParticleChunkEmitter::GetVector() - Invalid matrix!");

	aPosition += pMatrix->GetTranslation();
	wasEmitted = true;
	++m_nIndex;


	return wasEmitted;
}
// TFXParticleEmitterChunk::UpdateEmitter
void TFXParticleEmitterChunk::UpdateEmitter() // FUNCTION: SHH 0x10feb3e0 // FUNCTION: SHH360 0x8282b5d8
{
	TFXParticleEmitterObject::UpdateEmitter();
}
// TFXParticleEmitterChunk::GetDims
TVector* TFXParticleEmitterChunk::GetDims() // FUNCTION: SHH 0x10feb400 // FUNCTION: SHH360 0x8282b5e0
{
	return TFXParticleEmitterObject::GetDims();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10feb530 ??_ETFXParticleEmitterChunk@@UAEPAXI@Z // FUNCTION: SHH360 0x8282b740

// FUNCTION: SHH 0x10feb580 ?At@?$TArray@PAUTMatrix4@@@@QAEAAPAUTMatrix4@@H@Z // FUNCTION: SHH360 0x8282b5e8

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8282b730 ??1TFXParticleEmitterChunk@@UAA@XZ
// FUNCTION: SHH360 0x8282b7a0 ??A?$TArray@PAUTMatrix4@@@@QAAAAPAUTMatrix4@@H@Z
