#ifndef FXMESHTEMPLATE_H
#define FXMESHTEMPLATE_H

#include "FXTemplate.h"
#include "FXModAttribute.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndModel;
struct TFileName;
struct TArchiveReadFile;
struct TFileDependency;
struct TMatrix4;

struct TFXMeshTemplate : public TFXTemplate
{
	RTTI_DECLARE_NO_ID(TFXMeshTemplate, TFXTemplate) // FUNCTION: SHH 0x11013d10 // FUNCTION: SHH 0x11013d40 // FUNCTION: SHH 0x11013dc0 // FUNCTION: SHH 0x11013df0 // FUNCTION: SHH360 0x82842ce0 // FUNCTION: SHH360 0x82842d18 // FUNCTION: SHH360 0x82842da8 // FUNCTION: SHH360 0x82842c78
	TString m_strMeshName;
	TString m_strMeshFilename;
	TString m_strBoneAnimFilename;
	TResource<TRndModel> m_pModelTemplate;
	float m_fLifetime;
	TFXModRGBAttribute m_aColor;
	TFXModAttribute m_anOpacity;
	TFXModAttribute m_aDistortion;
	TFXModVectorAttribute m_aScale;
	TFXModVectorAttribute m_aOffset;
	TFXModVectorAttribute m_aRotation;
	TFXModTexUVAttribute m_aTextureCoords;
	unsigned int m_flgOptions;
	bool m_bRequiresMaterialOveride;
	TFXMeshTemplate();

	virtual ~TFXMeshTemplate();
	virtual TFXType GetType() const { return FXMESH; } // FUNCTION: SHH 0x11013e10 // FUNCTION: SHH360 0x82842c88
	virtual const char* GetName() const { return *m_strMeshFilename; } // FUNCTION: SHH 0x11013e30 // FUNCTION: SHH360 0x82842de0
	virtual void SetName(const char* pszName) { m_strMeshFilename.Set("%s", pszName); } // FUNCTION: SHH 0x11013e50 // FUNCTION: SHH360 0x82842c90
	virtual bool IsNamed(const char* pszNameToCheck) const { return StrICmp(*m_strMeshName, pszNameToCheck) == 0; } // FUNCTION: SHH 0x11013e80 // FUNCTION: SHH360 0x82842de8
	virtual bool PreCache();
	virtual void Serialize(TArchive& aArchive);
	bool isAdditive() const;
	bool isTextureClamped() const;
	virtual TString toString() const;
	static void* ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData);
	static void ResourceFree(void* pData);
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies);
	static void Setup();
#ifdef _XBOX
	void GetTemplateOptions(TOptionsList& aOptionsList);
#else
	virtual void GetTemplateOptions(TOptionsList& aOptionsList);
#endif

	static float sm_nMatrixCount;



};

#endif
