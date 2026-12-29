#ifndef FXPARTICLEEMITTEROBJECT_H
#define FXPARTICLEEMITTEROBJECT_H

#include "FXParticleEmitter.h"

template <class T> struct TArray;
struct TString;

enum TFXParticleEmitterObjectType
{
	eoSphere = 0,
	eoPlane = 1,
	eoRectangle = 2,
	eoCylinder = 3,
	eoCone = 4
};

class TFXParticleEmitterObject : public TFXParticleEmitter
{
	unsigned int m_iObjectType;
	TFXModAttribute m_Width;
	TFXModAttribute m_Height;
	TFXModAttribute m_Depth;
	TVector m_Dims;
	float m_fTempVelocity;
	void CylinderShellEmission(TVector& vPoint, TVector& vDirection, float fRandom);
	void DiskEmission(TVector& vPoint, TVector& vDirection);
	void GenerateBox();
	void GeneratePlane();
	void GenerateSphere();
	void GenerateCylinder();
	static TArray<TString> m_strEmitterTypes;
	static TArray<TString> m_strLiveUntilUntriggerTypes;
public:
	TFXParticleEmitterObject();

	virtual ~TFXParticleEmitterObject();
	void SetGeometry(TFXParticleEmitterObjectType);
	void SetDimensions(TFXModAttribute, TFXModAttribute, TFXModAttribute);
	TFXParticleEmitterObjectType GetGeometry();
	void GetDimensions(TFXModAttribute& Width, TFXModAttribute& Height, TFXModAttribute& Depth);
	TFXModAttribute& GetWidth();
	TFXModAttribute& GetHeight();
	TFXModAttribute& GetDepth();
	virtual bool GetVector(TVector& aPosition, TVector& aVector);
	virtual void UpdateEmitter();
	virtual TVector* GetDims() { return &m_Dims; } // FUNCTION: SHH 0x10fee250 // FUNCTION: SHH360 0x8282b5d0
	virtual void Copy(TFXParticleEmitter* pSrcEmitter);
	virtual void Serialize(TArchive& aArchive);
	unsigned int GetObjectType();
#ifdef _XBOX
	void GetOptionsList(TOptionsList& aOptionsList);
#else
	virtual void GetOptionsList(TOptionsList& aOptionsList);
#endif
	void GetEmitterOptionsList(TOptionsList& aOptionsList);
	void GetFlagOptionsList(TOptionsList& aOptionsList);
	void GetVelocityOptionsList(TOptionsList& aOptionsList);
};
inline void TFXParticleEmitterObject::SetDimensions(TFXModAttribute Width, TFXModAttribute Height, TFXModAttribute Depth) // FUNCTION: SHH 0x10ff70c0 // FUNCTION: SHH360 0x8282e788
{
	m_Width = Width;
	m_Height = Height;
	m_Depth = Depth;
}

inline void TFXParticleEmitterObject::GetDimensions(TFXModAttribute& Width, TFXModAttribute& Height, TFXModAttribute& Depth) // FUNCTION: SHH 0x10ff7280 // FUNCTION: SHH360 0x8282e8a0
{
	Width = m_Width;
	Height = m_Height;
	Depth = m_Depth;
}

#endif
