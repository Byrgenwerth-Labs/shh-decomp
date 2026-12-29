#ifndef ILIGHTEFFECTSMANAGERENTITY_H
#define ILIGHTEFFECTSMANAGERENTITY_H

#include "ILightEffectsManager.h"
#include "TLightFan.h"
#include "../../GMesh/GMMeshSpec.h"

// IObject includes the effects records before IEntity is defined.

struct TLightEffectTemplate
{
	TString m_strTemplateName;
	TLightFanFlare m_aLightEffect;
	float m_fBoundingSphere;
	TGMMeshSpec m_meshSpec;
	TLightEffectTemplate(); // ilighteffectsmanager.cpp:16
	bool Init(); // ilighteffectsmanager.cpp:20
	void Prop_Serialize(TScriptDef* pDef); // ilighteffectsmanager.cpp:26
	TLightFanFlare* GetLightEffect(); // ilighteffectsmanager.cpp:36
	void PreCache(); // ilighteffectsmanager.cpp:40
};

struct ILightEffect : public IEntity
{









































































































	INSTANCE_DECLARE(ILightEffect, IEntity, true) // FUNCTION: SHH 0x107c19d0 // FUNCTION: SHH 0x107c1a00 // FUNCTION: SHH 0x107c1a90 // FUNCTION: SHH 0x107c1ac0 // FUNCTION: SHH 0x107c1ae0 // FUNCTION: SHH360 0x826fc4a8 // FUNCTION: SHH360 0x826fc4e0 // FUNCTION: SHH360 0x826fc570 // FUNCTION: SHH360 0x826fb6a0 // FUNCTION: SHH360 0x826fb6b0
	virtual void Prop_Serialize(); // ilighteffectsmanager.cpp:1352
	ILightEffect(); // ilighteffectsmanager.cpp:1359
	bool m_bSerializeOutLightFX;
};

struct TLensFlareStripped
{
	TRGBA m_color;
	TLensFlare m_flare;
	TLensFlareStripped& operator=(const TLensFlareStripped& other) { m_color = other.m_color; m_flare = other.m_flare; return *this; }
	TLensFlareStripped() {}
	TLensFlareStripped(const TLensFlareStripped& other) { *this = other; }
	void Prop_Serialize(TScriptDef* pDef); // ilighteffectsmanager.cpp:1364
};

struct ILightEffectsManager : public IEntity
{



	INSTANCE_DECLARE(ILightEffectsManager, IEntity, true) // FUNCTION: SHH 0x107c1570 // FUNCTION: SHH 0x107c15a0 // FUNCTION: SHH 0x107c1630 // FUNCTION: SHH 0x107c1660 // FUNCTION: SHH 0x107c1680 // FUNCTION: SHH360 0x827002b0 // FUNCTION: SHH360 0x827002e8 // FUNCTION: SHH360 0x82700378 // FUNCTION: SHH360 0x82700298 // FUNCTION: SHH360 0x827002a8
	int m_nRenderTemplateIndex;
	unsigned int m_nextInstanceID;
	TArray<TLightEffectTemplate> m_dLightEffectTemplates;
	TArray<TLightEffectInstance> m_dLightEffectInstances;
	TArray<TLensFlareStripped> m_dLensFlares;
	ILightEffectsManager(); // ilighteffectsmanager.cpp:717
#ifdef _XBOX
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	void SlayEd_Init();
	int SlayEd_Tick(float fElapsed);
#else
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // ilighteffectsmanager.cpp:724
	virtual void SlayEd_Init(); // ilighteffectsmanager.cpp:753
	virtual int SlayEd_Tick(float fElapsed); // ilighteffectsmanager.cpp:772
#endif
	virtual void Prop_Serialize(); // ilighteffectsmanager.cpp:854
	virtual bool Init(); // ilighteffectsmanager.cpp:794
	virtual void InitInLevel(); // ilighteffectsmanager.cpp:820
	virtual void PreCache(); // ilighteffectsmanager.cpp:805
	virtual void Tick(const TGTickParams& params); // ilighteffectsmanager.cpp:880
	virtual void RenderSetup(const TGTickParams& params); // ilighteffectsmanager.cpp:902
	virtual void Ghost(); // ilighteffectsmanager.cpp:1264
	virtual void FadeOut(const float& time); // ilighteffectsmanager.cpp:1286
	virtual bool AddInstanceToAttachment(IObject* pObject, const TIDString& AttachmentName, const TString& TemplateName, unsigned int& instanceID); // ilighteffectsmanager.cpp:1154
	virtual bool AddInstanceToBone(IObject* pObject, const TIDString& BoneName, const TString& TemplateName, unsigned int& instanceID); // ilighteffectsmanager.cpp:1190
	virtual bool AddInstance(IObject* pObject, const TString& TemplateName, unsigned int& instanceID); // ilighteffectsmanager.cpp:1225
	virtual void DeleteInstance(const unsigned int& instanceID); // ilighteffectsmanager.cpp:1138
	virtual TLightEffectInstance* GetInstance(const unsigned int& instanceID); // ilighteffectsmanager.cpp:1121
	virtual TLightEffectTemplate* GetTemplate(const char* pszTemplateName); // ilighteffectsmanager.cpp:1108
#ifdef _XBOX
	bool SlayEd_BorrowData(IObject* pObject);
#else
	virtual bool SlayEd_BorrowData(IObject* pObject); // ilighteffectsmanager.cpp:1294
#endif
};

#endif
