#ifndef FXPARTICLEEMITTER_H
#define FXPARTICLEEMITTER_H

#include "FXModAttribute.h"
#include "StdMathMatrix.h"

struct TOptionsList;

enum TEmitterClass
{
	tecBase = 0,
	tecGeometry = 1,
	tecMesh = 2,
	tecChunks = 3
};

enum
{
	EMIT_SHELL = 0x01,
	EMIT_TOP = 0x02,
	EMIT_BOTTOM = 0x04,
	EMIT_ALONG_NORMAL = 0x08,
	EMIT_NORMAL_INWARD = 0x10
};

struct TFXParticleEmitter
{

protected:
	TEmitterClass m_Types;
	unsigned int m_EmissionMultipier;
	int m_nEmissionCap;
	int m_liveUntilUntrigger;
	TFXModAttribute m_fVelocity;
	TFXModAttribute m_fEmissionRate;
	unsigned int m_Flags;
	TMatrix4 m_tmParent;
	static TVector s_Point;
	static TVector s_DirVector;
	static TVector& GetPoint() { return s_Point; } // FUNCTION: SHH360 0x8282b128 ?GetPoint@TFXParticleEmitter@@KAAAUTVector@@XZ
	static TVector& GetVector() { return s_DirVector; } // FUNCTION: SHH360 0x8282b138 ?GetVector@TFXParticleEmitter@@KAAAUTVector@@XZ
public:
	virtual bool GetVector(TVector&, TVector&) = 0;
	TFXParticleEmitter();

	virtual ~TFXParticleEmitter();
	void Reset();
	void SetNumberToEmit(int);
	void SetVelocity(TFXModAttribute);
	void SetEmissionRate(TFXModAttribute);
	int GetEmitCap() { return m_nEmissionCap; } // FUNCTION: SHH360 0x8282b148 ?GetEmitCap@TFXParticleEmitter@@QAAHXZ
	int GetLiveUntilUntrigger() { return m_liveUntilUntrigger; } // FUNCTION: SHH360 0x8282b150 ?GetLiveUntilUntrigger@TFXParticleEmitter@@QAAHXZ
	TFXModAttribute& GetVelocity() { return m_fVelocity; } // FUNCTION: SHH360 0x8282b158 ?GetVelocity@TFXParticleEmitter@@QAAAAUTFXModAttribute@@XZ
	TFXModAttribute& GetEmissionRate() { return m_fEmissionRate; } // FUNCTION: SHH360 0x8282b160 ?GetEmissionRate@TFXParticleEmitter@@QAAAAUTFXModAttribute@@XZ
	void Enable(unsigned int);
	void Disable(unsigned int);
	bool IsEnabled(unsigned int);
	unsigned int GetFlags();
	virtual void Copy(TFXParticleEmitter* pSrcEmitter);
	void UpdateParentMatrix(const TMatrix4& ptmParentMatrix) { m_tmParent = ptmParentMatrix; } // fxparticleemitter.h:85 // FUNCTION: SHH360 0x82837148 ?UpdateParentMatrix@TFXParticleEmitter@@QAAXABUTMatrix4@@@Z
	virtual void UpdateEmitter() = 0;
	virtual TVector* GetDims() = 0;
	virtual void Serialize(TArchive& aArchive);
#ifndef _XBOX
	virtual void GetOptionsList(TOptionsList&) = 0;
#endif
	int GetEmissionMultiplier() { return m_EmissionMultipier; } // FUNCTION: SHH360 0x82837170 ?GetEmissionMultiplier@TFXParticleEmitter@@QAAHXZ
	TEmitterClass GetClassType() { return m_Types; } // FUNCTION: SHH360 0x8282bad0 ?GetClassType@TFXParticleEmitter@@QAA?AW4TEmitterClass@@XZ



};

#endif
