#ifndef BREAKPROPERTIES_H
#define BREAKPROPERTIES_H

#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "TProperty.h"
#include "ChunkMeshTemplate.h"

struct TScriptDef;
struct TInstRenderData;
struct TGDamage;
struct IObject;
struct IMesh;

namespace ChunkSystem
{

struct TBreakTrait : public TRTTI
{
	RTTI_DECLARE(TBreakTrait, TRTTI) // FUNCTION: SHH 0x104fe520 // FUNCTION: SHH 0x104fe550 // FUNCTION: SHH 0x104fe5f0 // FUNCTION: SHH 0x104fe620 // Verify the base trait RTTI family. // FUNCTION: SHH360 0x8251f2a0 // FUNCTION: SHH360 0x8251f2d8 // FUNCTION: SHH360 0x8251f370 // FUNCTION: SHH360 0x8251eec8
	TBreakTrait() : m_pParent(0) {}
	virtual ~TBreakTrait() {} // FUNCTION: SHH 0x104fe640 // Verify the base destructor. // FUNCTION: SHH360 0x8251eed8
	virtual void PreCache() {} // FUNCTION: SHH 0x104fe670 // Verify the default callback. // FUNCTION: SHH360 0x8251eee8
	virtual bool Init(IObject* pParent) { m_pParent = pParent; return true; } // FUNCTION: SHH 0x104fe680 // Verify the parent assignment and success return. // FUNCTION: SHH360 0x8251eef0
	virtual void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList) {} // FUNCTION: SHH 0x104fe6a0 // Verify the default draw callback. // FUNCTION: SHH360 0x8251ef00
	virtual void Break(const TGDamage& damage) {} // FUNCTION: SHH 0x104fe6b0 // Verify the default break callback. // FUNCTION: SHH360 0x8251ef08
	virtual void TakeDamage(const TGDamage& damage) {} // FUNCTION: SHH 0x104fe6c0 // Verify the default damage callback. // FUNCTION: SHH360 0x8251ef10
	virtual bool Breakable() const { return false; } // FUNCTION: SHH 0x104fe6d0 // Verify the default breakability. // FUNCTION: SHH360 0x8251ef18
	virtual void Cleanup() {} // FUNCTION: SHH 0x104fe6e0 // Verify the default cleanup callback. // FUNCTION: SHH360 0x8251ef20
	enum TType
	{
		TYPE_None = 0,
		TYPE_Chunk = 1,
		TYPE_MultiStageChunk = 2,
		TYPE_Glass = 3,
		TYPE_Count = 4
	};
protected:
	IObject* m_pParent;
};

struct TBreakChunkTrait : public TBreakTrait, public TControllerItemInterface<TBreakChunkTrait>
{
	RTTI_DECLARE(TBreakChunkTrait, TBreakTrait) // FUNCTION: SHH 0x104fe740 // FUNCTION: SHH 0x104fe770 // FUNCTION: SHH 0x104fe7f0 // FUNCTION: SHH 0x104fe820 // Verify the chunk trait RTTI family. // FUNCTION: SHH360 0x82521320 // FUNCTION: SHH360 0x82521358 // FUNCTION: SHH360 0x825213e8 // FUNCTION: SHH360 0x82521308
	TBreakChunkTrait();
	virtual ~TBreakChunkTrait();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual void PreCache();
	virtual bool Init(IObject* pParent);
	virtual void Break(const TGDamage& damage);
	virtual bool Breakable() const { return true; } // FUNCTION: SHH 0x104fe840 // Verify breakability. // FUNCTION: SHH360 0x82521318
	virtual void TakeDamage(const TGDamage& damage);
	TSharedPhysicsProperties& GetPhysicsProps();
	TArray<TChunkMeshTemplate>& GetMeshTemplates();
	void AddMeshTemplate(const TString& chunkFile);
	virtual void Cleanup();
private:
	bool m_distributeInVolume;
	TSharedPhysicsProperties m_physicsProps;
	TArray<TChunkMeshTemplate> m_meshTemplates;
};

struct TMultiStageBreakChunkTrait : public TBreakTrait, public TControllerItemInterface<TMultiStageBreakChunkTrait>
{
	RTTI_DECLARE(TMultiStageBreakChunkTrait, TBreakTrait) // FUNCTION: SHH 0x104fe8b0 // FUNCTION: SHH 0x104fe8e0 // FUNCTION: SHH 0x104fe960 // FUNCTION: SHH 0x104fe990 // Verify the multi-stage trait RTTI family. // FUNCTION: SHH360 0x82521640 // FUNCTION: SHH360 0x82521678 // FUNCTION: SHH360 0x82521708 // FUNCTION: SHH360 0x825215f0
	TMultiStageBreakChunkTrait();
	virtual ~TMultiStageBreakChunkTrait();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual void PreCache();
	virtual bool Init(IObject* pParent);
	virtual void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList);
	virtual void Break(const TGDamage& damage);
	virtual void TakeDamage(const TGDamage& damage);
	virtual bool Breakable() const { return true; } // FUNCTION: SHH 0x104fe9b0 // Verify breakability. // FUNCTION: SHH360 0x82521600
	float GetTotalHealthPercent() const;
	TSharedPhysicsProperties& GetPhysicsProps();
private:
	bool m_applyOutwardVelocity;
	float m_impactVelocityScalar;
	float m_startingChunkHealth;
	TSharedPhysicsProperties m_physicsProps;
	TArray<TChunkMeshTemplate> m_meshTemplates;
	TArray<TChunk*> m_chunks;
	TArray<float> m_chunkHealths;
};

struct TBreakController : public TControllerInterface<TBreakTrait::TType, TBreakTrait>
{
	TBreakController();
	~TBreakController();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void PreCache();
	bool Init(IObject* pParent);
	void SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList);
	bool Break(const TGDamage& damage);
	void TakeDamage(const TGDamage& damage);
	bool Breakable() const { return GetData() ? GetData()->Breakable() : 0; } // breakproperties.h:118 // FUNCTION: SHH 0x10422340 // FUNCTION: SHH360 0x82489cf0
	void SetTrait(TBreakTrait::TType trait);
	TGDamage CreateBreakDamage(IObject* parent, IObject* instigator) const;
	float GetDamageThreshold() const { return m_damageThreshold; } // breakproperties.h:121
	void Cleanup();
	void SetTriggerDamage(float);
	bool m_broken;
private:
	float m_triggerDamage;
	float m_damageThreshold;
};

}

#endif
