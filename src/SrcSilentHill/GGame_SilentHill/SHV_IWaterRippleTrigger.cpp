// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..\Slayer
#include <standard\TPropertySystem.h>
// include: c:\slayer\PC\Slayer
#include "SHV_IWaterRippleTrigger.h"
#include "TProperty.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdRTTI.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/IFXHandleManager.h"
#include "StdMemory.h"
#include "../../Slayer/Engine/eGraphics/material/RndTextureProcedureList.h"
#include "../../Slayer/Engine/eGraphics/material/RndTextureProcedureManager.h"
#include "../../Slayer/Engine/eGraphics/material/RndTextureProcedure_DynamicWater.h"
#include <math.h>
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
#include "ICharacter.h"
#include "GOTypes.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "TInstRenderData.h"
#include "IMesh.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../SrcCore/GCore/GOPhysics.h"
#include "../../SrcCore/GHavokPhysics/HavokShapes.h"
#include "../../Slayer/Engine/eGraphics/material/RndTextureProcedure_TextureHint.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial_DynamicWater.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
struct TRTTI;INSTANCE_IMPLEMENT(IWaterRippleTrigger, ITrigger) // FUNCTION: SHH 0x10e3bbb0 // FUNCTION: SHH 0x10e3bbc0 // FUNCTION: SHH 0x10e3bbd0 // FUNCTION: SHH 0x10e3bbe0 // FUNCTION: SHH 0x10e3bbf0 // FUNCTION: SHH360 0x82b35a38 // FUNCTION: SHH360 0x82b35a48 // FUNCTION: SHH360 0x82b35a58 // FUNCTION: SHH360 0x82b35a60 // FUNCTION: SHH360 0x82b35a70
INSTANCE_IMPLEMENT(IWaterRipplePoint, IPoint) // FUNCTION: SHH 0x10e3bc30 // FUNCTION: SHH 0x10e3bc40 // FUNCTION: SHH 0x10e3bc50 // FUNCTION: SHH 0x10e3bc60 // FUNCTION: SHH 0x10e3bc70 // FUNCTION: SHH360 0x82b35aa8 // FUNCTION: SHH360 0x82b35ab8 // FUNCTION: SHH360 0x82b35ac8 // FUNCTION: SHH360 0x82b35ad0 // FUNCTION: SHH360 0x82b35ae0
#include "GCoreReal.h"
IWaterRipplePoint::IWaterRipplePoint() // FUNCTION: SHH 0x10e3bcb0 // FUNCTION: SHH360 0x82b35b10
{
	m_width = 10.0f;
	m_dropFrequency = 1.0f;
	m_magnitude = 1.0f;
	m_period = 0.0f;
	m_interval = 0.0f;
	m_rippleFrequency = 3.0f;
}
void IWaterRipplePoint::Trigger() // FUNCTION: SHH 0x10e3be80 // FUNCTION: SHH360 0x82b35cc0
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}
void IWaterRipplePoint::UnTrigger() // FUNCTION: SHH 0x10e3bea0 // FUNCTION: SHH360 0x82b35cd0
{
	m_period = -1.0f;
	m_interval = 0.0f;
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

void IWaterRipplePoint::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10e3c020 // FUNCTION: SHH360 0x82b35d88
{
}

float IWaterRipplePoint::GetPower() const // FUNCTION: SHH 0x10e3c030 // FUNCTION: SHH360 0x82b35d90
{
	if (m_period < 0.0)
	{
		return 0.0f;
	}
	float fPeriod = m_period;
	float fSin = sin(fPeriod);
	return m_magnitude * fSin;
}

bool IWaterRipplePoint::IsDripping() const // FUNCTION: SHH 0x10e3c090 // FUNCTION: SHH360 0x82b35de0
{
	return m_period != -1.0;
}

TWaterRippleParticleData::TWaterRippleParticleData() : m_pFXEvent(0) // FUNCTION: SHH 0x10e3c0d0 // FUNCTION: SHH360 0x82b35e08
{
}

void IWaterRippleTrigger::ShutdownSimulation() // FUNCTION: SHH 0x10e3d5a0 // FUNCTION: SHH360 0x82b35f48
{
	if (m_SimulationIsAllocated && m_pProcedureListRenderable)
	{
		TRndTextureProcedureManager::RemoveTextureProcedureList(m_pProcedureListRenderable, 0);
		m_pProcedureListRenderable = 0;
	}
	m_SimulationIsAllocated = false;
}

TRndTextureProcedure_DynamicWater* IWaterRippleTrigger::GetDynamicWaterProcedure() // FUNCTION: SHH 0x10e3e840 // FUNCTION: SHH360 0x82b38928
{
	TRndTextureProcedureList* pList = TRndTextureProcedureManager::GetTextureProcedureList(GetRenderable(), 0);
	if (pList)
	{
		return (TRndTextureProcedure_DynamicWater*)pList->FindProcedure(TRndTextureProcedure::TYPE_DYNAMICWATER);
	}
	return 0;
}

const char* IWaterRippleTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e3f9e0 // FUNCTION: SHH360 0x82b360d8
{
	return "water_ripple";
}

void IWaterRippleTrigger::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10e3f460 // FUNCTION: SHH360 0x82b35ff0
{
	IWaterRippleTrigger* pRipple = (IWaterRippleTrigger*)pThisInstance;
	Mem_PushCategory("Stream_RippleAct", MEMORYGROUP_PROGRAMMING);
	if (pRipple->m_bActiveWhenStreamedOut)
	{
		pRipple->Trigger();
	}
	Mem_PopCategory("Stream_RippleAct");
}

void IWaterRippleTrigger::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10e3f4b0 // FUNCTION: SHH360 0x82b36060
{
	IWaterRippleTrigger* pRipple = (IWaterRippleTrigger*)pThisInstance;
	Mem_PushCategory("Stream_RippleDeact", MEMORYGROUP_PROGRAMMING);
	if (pRipple->m_SimulationIsAllocated)
	{
		pRipple->UnTrigger();
		pRipple->m_bActiveWhenStreamedOut = true;
	}
	Mem_PopCategory("Stream_RippleDeact");
}

float IWaterRippleTrigger::CalculatePower(float velocity, float width) // FUNCTION: SHH 0x10e3da10 // FUNCTION: SHH360 0x82b35fa8
{
	return MClamp(velocity * velocity * width / GCORE_REAL(500000.0), -1.0f, 1.0f);
}

TWaterRippleParticleData::~TWaterRippleParticleData() // FUNCTION: SHH 0x10e3c130 // FUNCTION: SHH360 0x82b35e50
{
	if (m_pFXEvent)
	{
		IFXHandleManager::ReleaseHandle(m_pFXEvent, false);
		m_pFXEvent = 0;
	}
}

void TWaterRippleParticleData::PreCache() // FUNCTION: SHH 0x10e3c270 // FUNCTION: SHH360 0x82b35ea8
{
	if (!m_particleEffectName.IsEmpty())
	{
		IFXHandleManager::PreCacheEffect(m_particleEffectName);
	}
}

void TWaterRippleParticleData::Init() // FUNCTION: SHH 0x10e3c2c0 // FUNCTION: SHH360 0x82b35ee0
{
	if (!m_particleEffectName.IsEmpty())
	{
		m_pFXEvent = IFXHandleManager::SpawnHandle(m_particleEffectName, 0);
	}
}

IWaterRippleTrigger::IWaterRippleTrigger() : m_SceneMeshID(-1), m_dimensions(128.0f, 128.0f, 128.0f), m_pProjectileFXEvent(0), m_pCharacterFXEvent(0), m_widthModifier(1.0f), m_frequenceyModifier(10.0f), m_magnitudeModifier(2.0f), m_pProcedureListRenderable(0), m_SimulationIsAllocated(false), m_bActiveWhenStreamedOut(false), m_bRegisteredStreamingMesh(false) // FUNCTION: SHH 0x10e3c320 // FUNCTION: SHH360 0x82b399b8
{
	managerFlags |= MANAGERFLAG_UNK40;
}

IWaterRippleTrigger::~IWaterRippleTrigger() // FUNCTION: SHH 0x10e3c4f0 // FUNCTION: SHH360 0x82b39bf8
{
	ShutdownSimulation();
}

void IWaterRipplePoint::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e3bef0 // FUNCTION: SHH360 0x82b35cf8
{
	m_interval += params.elapsed;
	float fDropInterval = 3.0f;
	if (m_dropFrequency > 0.0)
	{
		fDropInterval = GCORE_REAL(1.0) / m_dropFrequency;
	}
	if (m_interval > fDropInterval)
	{
		m_interval = 0.0f;
		m_period = 0.0f;
	}
	if (m_period >= 0.0)
	{
		m_period += params.elapsed * 3.14 * m_rippleFrequency;
		if (m_period > 3.14)
		{
			m_period = -1.0f;
		}
	}
}

void IWaterRipplePoint::Prop_Serialize() // FUNCTION: SHH 0x10e3bd50 // FUNCTION: SHH360 0x82b35ba0
{
	IPoint::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddFlt("Ripple Width", m_width, 0, 1.0f, 200.0f);
	pProperty->SetHelpText("The width of the ripples generated by this point.");
	pProperty = pDef->Prop_AddFlt("Drop Frequency", m_dropFrequency, 0, 0.01f, 20.0f);
	pProperty->SetHelpText("How often, in drops per second, a wave will be created.");
	pProperty = pDef->Prop_AddFlt("Ripple Frequency", m_rippleFrequency, 0, 0.01f, 20.0f);
	pProperty->SetHelpText("How quickly, in ripples per second, a droplet will ripple.");
	pProperty = pDef->Prop_AddFlt("Ripple Power", m_magnitude, 0, 0.1f, 2.0f);
	pProperty->SetHelpText("The severity of ripples generated by this point.");
}

void TWaterRippleParticleData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e3c1b0 // FUNCTION: SHH360 0x82b38300
{
	TArray<const char*> dCharacterNames;
	ICharacter::GetCharacterNames(dCharacterNames);
	pScriptDef->Prop_AddDrpStr("Character", m_characterName, 0, dCharacterNames);
	pScriptDef->Prop_AddDrpIDStr("Particle Effect Key", m_particleEffectName, 0, IFXHandleManager::GetStringTable()->GetIDList())->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.")->nSlayEdPropType = 3;
}

void IWaterRippleTrigger::Object_Remove() // FUNCTION: SHH 0x10e3ce80 // FUNCTION: SHH360 0x82b36cc0
{
	IObject::Object_Remove();
	if (m_pSplatTexture.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(m_pSplatTexture.m_pResBase, false, false);
	if (m_pProjectileFXEvent)
	{
		IFXHandleManager::ReleaseHandle(m_pProjectileFXEvent, false);
		m_pProjectileFXEvent = 0;
	}
	if (m_pCharacterFXEvent)
	{
		IFXHandleManager::ReleaseHandle(m_pCharacterFXEvent, false);
		m_pCharacterFXEvent = 0;
	}
}

int IWaterRippleTrigger::FindCharacter(IInstancePtr<ICharacter> pCharacter) const // FUNCTION: SHH 0x10e3d760 // FUNCTION: SHH360 0x82b376b8
{
	for (int i = 0; i < m_dActiveCharacterList.Length(); ++i)
	{
		if (pCharacter == m_dActiveCharacterList[i].m_pCharacter)
			return i;
	}
	return -1;
}

void IWaterRippleTrigger::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e3d830 // FUNCTION: SHH360 0x82b3b760
{
	ICharacter* pChar = rtti_cast<ICharacter>(params.m_pObject);
	if (!pChar)
		return;
	if (FindCharacter(pChar) != -1)
		return;
	TWaterRippleCharacterData data;
	data.m_pCharacter = pChar;
	data.m_lastLocation = pChar->Mtx_GetPosition();
	m_dActiveCharacterList.Add(data);
}

void IWaterRippleTrigger::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10e3d970 // FUNCTION: SHH360 0x82b3a6b0
{
	ICharacter* pChar = rtti_cast<ICharacter>(params.m_pObject);
	if (!pChar)
		return;
	int idx = FindCharacter(pChar);
	if (idx == -1)
		return;
	m_dActiveCharacterList.Remove(idx);
}

TFXHandle* IWaterRippleTrigger::GetCharacterFXHandle(IInstancePtr<ICharacter> pCharacter) const // FUNCTION: SHH 0x10e3dab0 // FUNCTION: SHH360 0x82b37790
{
	for (int i = 0; i < m_dParticleEffectList.Length(); ++i)
	{
		if (!StrICmp(*m_dParticleEffectList[i].m_characterName, pCharacter->GetName()))
			return m_dParticleEffectList[i].m_pFXEvent;
	}
	return m_pCharacterFXEvent;
}

// FUNCTION: SHH 0x10e43330 ??$UninitializedCopy@PAUTWaterRippleCharacterData@@PAU1@@opt@@YAXPAUTWaterRippleCharacterData@@00@Z // FUNCTION: SHH360 0x82b38cb0
template void opt::UninitializedCopy<TWaterRippleCharacterData*, TWaterRippleCharacterData*>(TWaterRippleCharacterData*, TWaterRippleCharacterData*, TWaterRippleCharacterData*);
// FUNCTION: SHH 0x10e43640 ??$Move@PAUTWaterRippleCharacterData@@PAU1@@opt@@YAXPAUTWaterRippleCharacterData@@00@Z // FUNCTION: SHH360 0x82b38d80
template void opt::Move<TWaterRippleCharacterData*, TWaterRippleCharacterData*>(TWaterRippleCharacterData*, TWaterRippleCharacterData*, TWaterRippleCharacterData*);
// FUNCTION: SHH 0x10e43990 ??$placement_new@UTWaterRippleCharacterData@@U1@@@YAPAUTWaterRippleCharacterData@@PAXABU0@@Z // FUNCTION: SHH360 0x82b37030
template TWaterRippleCharacterData* placement_new<TWaterRippleCharacterData, TWaterRippleCharacterData>(void*, const TWaterRippleCharacterData&);

// FUNCTION: SHH 0x10e40ab0 ??_GIWaterRipplePoint@@UAEPAXI@Z // FUNCTION: SHH360 0x82b36c70
// FUNCTION: SHH 0x10e40c20 ??_GIWaterRippleTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82b3a660
// FUNCTION: SHH 0x10e40cd0 ??1TWaterRippleCharacterData@@QAE@XZ // FUNCTION: SHH360 0x82b36df8
// FUNCTION: SHH 0x10e43880 ??$UninitializedCopy@PAUTWaterRippleParticleData@@PAU1@@opt@@YAXPAUTWaterRippleParticleData@@00@Z // FUNCTION: SHH360 0x82b38248
// FUNCTION: SHH 0x10e43a20 ??$MoveOpt@PAUTWaterRippleParticleData@@PAU1@@detail@opt@@YAXPAUTWaterRippleParticleData@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b370e0
// FUNCTION: SHH 0x10e43e80 ??_G?$TScriptDefTemplate@UIWaterRippleTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b36430




void IWaterRippleTrigger::Trigger() // FUNCTION: SHH 0x10e3cf50 // FUNCTION: SHH360 0x82b383d8
{
	if (m_SimulationIsAllocated)
		return;
	m_bActiveWhenStreamedOut = false;
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	TRndRenderable* renderable = GetRenderable();
	if (!renderable)
	{
		Warning(WARNING_LevelDesign, "Triggering IWaterRippleTrigger without a valid renderable!");
		return;
	}
	GetPhysics()->EnableAllCollision(true);
	TResource<TRndTexture> dampeningTexture;
	switch (renderable->GetRenderableType())
	{
	case RND_RENDERABLE_MODEL:
	{
		TRndModel* model = static_cast<TRndModel*>(renderable);
		if (model->GetNumMeshes() == 0)
		{
			Warning(WARNING_LevelDesign, "Triggering a water trigger when the mesh its pointing to isn't loaded");
			return;
		}
		for (int i = 0; i < model->GetNumMeshes(); ++i)
		{
			TRndMesh* mesh = model->GetMesh(i);
			for (int j = 0; j < mesh->GetNumGeometries(); ++j)
			{
				TResource<TRndMaterial> material = mesh->GetMaterial(j);
				if (material->GetType() == RND_MATERIAL_DYNAMICWATER)
					dampeningTexture = material->GetTexture(TRndMaterial_DynamicWater::DampeningTextureSlotIndex);
			}
		}
		model->SetReplacementReflectionPlaneName(m_ReflectionPlaneName);
		break;
	}
	case RND_RENDERABLE_MESH:
	{
		TRndMeshStatic* mesh = static_cast<TRndMeshStatic*>(renderable);
		for (int j = 0; j < mesh->GetNumGeometries(); ++j)
		{
			TResource<TRndMaterial> material = mesh->GetMaterial(j);
			if (material->GetType() == RND_MATERIAL_DYNAMICWATER)
				dampeningTexture = material->GetTexture(TRndMaterial_DynamicWater::DampeningTextureSlotIndex);
		}
		break;
	}
	default:
		ASSERTMSG(false, "Trying to trigger a water trigger on an unsupported mesh type");
	}
	ASSERTMSG(dampeningTexture.IsPtrValid(), "Trying to trigger a water trigger on a target with no Dynamic Water material");
	TRndTextureProcedureList* pTextureProcedureList = TRndTextureProcedureManager::AddNewTextureProcedureList(renderable);
	TRndTextureProcedure_DynamicWater* waterProcedure = new TRndTextureProcedure_DynamicWater();
	if (dampeningTexture.IsPtrValid())
		waterProcedure->SetControlTextures(TRndTexture::CreateFromAsset("black"), dampeningTexture);
	pTextureProcedureList->AddProcedure(waterProcedure);
	TRndTextureProcedure_TextureHint* vertexShaderHinter = new TRndTextureProcedure_TextureHint();
	vertexShaderHinter->SetSamplerIndex(TRndMaterial_DynamicWater::SimulationVertexTextureSlotIndex, true);
	vertexShaderHinter->SetInputProcedure(0, waterProcedure, 1);
	pTextureProcedureList->AddProcedure(vertexShaderHinter);
	TRndTextureProcedure_TextureHint* pixelShaderHinter = new TRndTextureProcedure_TextureHint();
	pixelShaderHinter->SetSamplerIndex(TRndMaterial_DynamicWater::SimulationPixelTextureSlotIndex, false);
	pixelShaderHinter->SetInputProcedure(0, waterProcedure, 0);
	pTextureProcedureList->AddProcedure(pixelShaderHinter);
	m_pProcedureListRenderable = renderable;
	m_SimulationIsAllocated = true;
}












































































void IWaterRippleTrigger::UnTrigger() // FUNCTION: SHH 0x10e3d560 // FUNCTION: SHH360 0x82b36d70
{
	GetPhysics()->EnableAllCollision(false);
	ShutdownSimulation();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

void IWaterRippleTrigger::PreCache() // FUNCTION: SHH 0x10e3c5d0 // FUNCTION: SHH360 0x82b37188
{
	IStandard->base.pIF->pRes->PreCache(m_pSplatTexture, TIDStringLiteral("watersplat"), RESOURCETYPE_TEXTURE, 0);
	if (!m_projectileParticleEffectName.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_projectileParticleEffectName);
	if (!m_characterParticleEffectName.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_characterParticleEffectName);
	for (int i = 0; i < m_dParticleEffectList.Length(); ++i)
		m_dParticleEffectList[i].PreCache();
}

void IWaterRippleTrigger::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x10e3d5f0 // STUB: SHH360 0x82b38ed0
{
	params.m_bDestroyObject = false;
	params.m_healthAfter->current = params.m_healthBefore->current;
	TMatrix4 mtx;
	mtx.Identity();
	mtx.rl = *params.m_vImpactPoint;
	m_sound.Set3DPosition(mtx);
	m_sound.Play();
	if (m_pProjectileFXEvent)
	{
		m_pProjectileFXEvent->SetPosition(mtx);
		m_pProjectileFXEvent->ProcEvent(TFXEvent((EParticleEventMsg)4));
	}
	float width = 2.0f;
	float velocity = (float)(TGO::RandInt(100) + 300);
	AddSplat(mtx.rl, TVector(0.0f, -1.0f, 0.0f), width, CalculatePower(velocity, width));
}

void IWaterRippleTrigger::AddSplat(const TVector& position, const TVector& direction, float width, float magnitude) // FUNCTION: SHH 0x10e3e880 // FUNCTION: SHH360 0x82b38978
{
	static const float MIN_MAGNITUDE = 0.05f;
	static const float MIN_WIDTH = 5.0f;
	TRndTextureProcedure_DynamicWater::Splat splat;
	splat.position = position;
	splat.direction = direction;
	splat.width = width * m_widthModifier;
	splat.magnitude = magnitude * m_magnitudeModifier;
	if (splat.width < MIN_WIDTH)
		splat.width = MIN_WIDTH;
	if (MAbs(splat.magnitude) < MIN_MAGNITUDE)
		return;
	splat.m_pSplatTexture = m_pSplatTexture;
	splat.model = GetModel();
	splat.meshID = m_SceneMeshID;
	TRndTextureProcedure_DynamicWater* pProc = GetDynamicWaterProcedure();
	if (pProc)
	{
		if (pProc && pProc->SplatsAreAvailable())
			pProc->PeturbWater(splat);
	}
}

void IWaterRippleTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e3f890 // FUNCTION: SHH360 0x82b39ca0
{
	ITrigger::SlayEd_QueryDrawInfo(dList);
	TInstRenderDataBox* pBox = new TInstRenderDataBox(m_dimensions, false, TVector(0.0f, 0.0f, 0.0f));
	pBox->m_nFilter = (ERenderFilter)5;
	dList.Add(pBox);
}

void IWaterRippleTrigger::UpdateActiveCharacterList() // FUNCTION: SHH 0x10e3dba0 // FUNCTION: SHH360 0x82b3a758
{
	for (int i = m_dActiveCharacterList.Length() - 1; i > -1; --i)
	{
#ifdef _XBOX
		if (m_dActiveCharacterList[i].m_pCharacter == 0)
#else
		if (!m_dActiveCharacterList[i].m_pCharacter)
#endif
		{
			m_dActiveCharacterList.Remove(i);
			continue;
		}
		TVector newLocation = m_dActiveCharacterList[i].m_pCharacter->Mtx_GetPosition();
		TVector deltaLocation = m_dActiveCharacterList[i].m_lastLocation - newLocation;
		if (deltaLocation.LengthSquared() > 10.0)
		{
			TFXHandle* pHandle = GetCharacterFXHandle(m_dActiveCharacterList[i].m_pCharacter);
			if (pHandle)
			{
				TVector effectLocation = newLocation;
				effectLocation.y = (float)(effectLocation.y + m_dimensions.y);
				pHandle->ProcEvent(TFXEvent((EParticleEventMsg)4));
				pHandle->SetPosition(effectLocation);
			}
		}
		m_dActiveCharacterList[i].m_lastLocation = newLocation;
	}
}

TResource<TRndModel> IWaterRippleTrigger::GetModel() // FUNCTION: SHH 0x10e3e9f0 // FUNCTION: SHH360 0x82b37898
{
	if (m_pWaterMesh)
		return m_pWaterMesh->Mesh()->m_pModel;
	if (m_SceneMeshName.Length() && TRndWorld::GetWorld().IsPtrValid())
	{
		int colonPos = m_SceneMeshName.FindNext(":", 0, false);
		TString sectorName = m_SceneMeshName.Mid(0, colonPos);
		TString meshName = m_SceneMeshName.Mid(colonPos + 1, m_SceneMeshName.Length() - colonPos - 1);
#ifdef _XBOX
		unsigned short meshIndex;
#endif
		TResource<TRndModel> pRndModel;
		TResource<TRndSector> pSector = TRndWorld::GetWorld()->GetSectorByName(TIDString(sectorName));
		if (pSector.IsPtrValid())
		{
#ifndef _XBOX
			unsigned short meshIndex;
#endif
			for (int i = 0, numModels = pSector->GetModelCount(); i < numModels; ++i)
			{
				pRndModel = pSector->GetModel(i);
				if (!pRndModel.IsPtrValid())
					continue;
				if (pRndModel->GetMesh(TIDString(meshName), meshIndex))
					return pRndModel;
			}
		}
	}
	return TResource<TRndModel>::Null;
}

bool IWaterRippleTrigger::Init() // FUNCTION: SHH 0x10e3c730 // FUNCTION: SHH360 0x82b37310
{
	if (!ITrigger::Init())
		return false;

	m_sound.Init();

	if (!m_projectileParticleEffectName.IsEmpty())
		m_pProjectileFXEvent = IFXHandleManager::SpawnHandle(m_projectileParticleEffectName, 0);

	if (!m_characterParticleEffectName.IsEmpty())
		m_pCharacterFXEvent = IFXHandleManager::SpawnHandle(m_characterParticleEffectName, 0);

	for (int i = 0; i < m_dParticleEffectList.Length(); ++i)
		m_dParticleEffectList[i].Init();

	physics::TRigidBodyProps props(PHYSICS_CLASS_ALL);
	physics::InitPhysics(this, physics::TObjectParams());

	props.m_myClass = (PHYSICS_CLASS)10;
	props.m_motionType = physics::TRigidBodyProps::Fixed;
	props.m_pSurfaceMaterial = TSurfaceEdgePropertyManager::GetInstance()->Find(TIDStringLiteral("Water"));

	if (m_dimensions.x <= 0.0f)
		m_dimensions.x = 0.1f;
	if (m_dimensions.y <= 0.0f)
		m_dimensions.y = 0.1f;
	// Original checks m_dimensions.y twice instead of m_dimensions.z.
	if (m_dimensions.y <= 0.0f)
		m_dimensions.y = 0.1f;

	physics::collision::CreateRigidBody(this, props, physics::CreateShape(physics::TBoxProps(m_dimensions * 0.5f), physics::TShapeProps()));

	physics::TPhantomProps PhantomProps((PHYSICS_CLASS)0x10);
	physics::collision::CreatePhantom(this, PhantomProps, physics::CreateShape(physics::TBoxProps(m_dimensions * 0.5f), physics::TShapeProps()));

	if (IStandard->base.pIF->pRes->QueryResourceExists("watersplat", RESOURCETYPE_TEXTURE))
	{
		IStandard->base.pIF->pRes->GetResource(m_pSplatTexture, "watersplat", RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(m_pSplatTexture.m_pResBase, 0);
	}
	return true;
}







TRndRenderable* IWaterRippleTrigger::GetRenderable() // FUNCTION: SHH 0x10e3ecc0 // FUNCTION: SHH360 0x82b37ae8
{
	TRndRenderable* pRenderable = 0;
	TResource_Base* pResource = 0;
	bool bRegisterCallback = !m_bRegisteredStreamingMesh;
	if (m_pWaterMesh && m_pWaterMesh->Mesh())
	{
		m_SceneMeshID = -1;
		if (!m_bRegisteredStreamingMesh)
		{
			TResource<TRndModel>& resModel = m_pWaterMesh->Mesh()->m_pModel;
			if (resModel.IsPtrValid() && resModel.CanBeStreamed() && resModel->IsInstanced())
			{
				TResource<TRndModel> pTemplate;
				TFileName fileName;
				m_pWaterMesh->mesh.GetResourceLockName(fileName);
				IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(m_pWaterMesh));
				IStandard->base.pIF->pRes->GetResource(pTemplate, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);
				IStandard->base.pIF->pRes->EndStreamGroup();
				pResource = pTemplate.m_pResBase;
			}
			else if (m_pWaterMesh->Mesh()->m_pModel.CanBeStreamed())
			{
				pResource = m_pWaterMesh->Mesh()->m_pModel.GetResourceBase();
			}
		}
		pRenderable = m_pWaterMesh->Mesh()->m_pModel.GetPtr();
	}
	if (!pResource && !m_SceneMeshName.IsEmpty() && TRndWorld::GetWorld().IsPtrValid())
	{
		int indexofColon = m_SceneMeshName.FindNext(":", 0, false);
		TString sectorName = m_SceneMeshName.Mid(0, indexofColon);
		TString meshName = m_SceneMeshName.Mid(indexofColon + 1, m_SceneMeshName.Length() - indexofColon - 1);
		TResource<TRndSector> pSector = TRndWorld::GetWorld()->GetSectorByName(TIDString(sectorName));
		if (pSector.IsPtrValid())
		{
			for (int i = 0, listLength = pSector->GetModelCount(); i < listLength; ++i)
			{
				TResource<TRndModel> pRndModel = pSector->GetModel(i);
				if (!pRndModel.IsPtrValid())
					continue;
				unsigned short meshIndex = 0xffff;
				if (pRndModel->GetMesh(TIDString(meshName), meshIndex))
				{
					m_SceneMeshID = meshIndex;
					pResource = pRndModel.m_pResBase;
					pRenderable = pRndModel->GetMesh(meshIndex);
					break;
				}
			}
		}
	}
	if (bRegisterCallback && pResource)
	{
		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pResource, this, 0, 0, StreamingCallbackActivate, StreamingCallbackDeactivate, 0);
		m_bRegisteredStreamingMesh = true;
	}
	return pRenderable;
}

void IWaterRippleTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e3de60 // FUNCTION: SHH360 0x82b3aa10
{
	if (!m_SimulationIsAllocated)
	{
		Trigger();
		if (!m_SimulationIsAllocated)
			UnTrigger();
		return;
	}

	float phase = sin(TGO::GetTotalElapsedGameTimeWithPause() * m_frequenceyModifier);
	UpdateActiveCharacterList();

	for (int i = 0; i < m_dActiveCharacterList.Length(); ++i)
	{
		ICharacter* pChar = m_dActiveCharacterList[i].m_pCharacter;
		if (pChar && !pChar->Ghosted() && !pChar->Disabled())
		{
			const TVector& velocity = pChar->GetInstantanousVelocity();
			AddSplat(m_dActiveCharacterList[i].m_lastLocation, TVector(0.0f, -1.0f, 0.0f), pChar->GetPrimaryBoundRadius(), CalculatePower(velocity.Length(), pChar->GetPrimaryBoundRadius()));
		}
	}

	TArray<IObject*> dNearbyRipplePoints;
	TGO::List_GetNearObject(dNearbyRipplePoints, TProximity(), IWaterRipplePoint::GetClassScriptDef(), true, -1, false);
	for (int i = 0, listLength = dNearbyRipplePoints.Length(); i < listLength; ++i)
	{
		IWaterRipplePoint* pPoint = rtti_cast<IWaterRipplePoint>(dNearbyRipplePoints[i]);
		if (!pPoint->IsDripping())
			continue;
#ifdef _XBOX
		AddSplat(pPoint->Mtx_GetWorld().GetTranslation() + TVector(0.0f, 100.0f, 0.0f),
			TVector(0.0f, -1.0f, 0.0f), pPoint->GetWidth(), pPoint->GetPower() * phase);
#else
		float fRadius = pPoint->GetWidth();
		AddSplat(pPoint->Mtx_GetWorld().GetTranslation() + TVector(0.0f, 100.0f, 0.0f), TVector(0.0f, -1.0f, 0.0f), fRadius, pPoint->GetPower() * phase);
#endif
		static bool debugDraw = false;
		if (debugDraw)
		{
			TRnd3DPrim::Sphere(pPoint->Mtx_GetWorld().GetTranslation(), pPoint->GetWidth(), TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 6, true, true, TRnd3DPrim::GetDefaultRenderList());
		}
	}

	if (m_pWaterMesh && m_pWaterMesh->Mesh())
	{
		TResource<TRndModel> model = GetModel();
		if (model.IsPtrValid() && TRndWorld::GetWorld().IsPtrValid())
		{
			TBoundBox box;
			float height = 0.0f;
			for (int i = 0; i < model->GetNumMeshes(); ++i)
			{
				model->GetCurrentBoundBox(i, box);
				if (i == 0)
					height = box.GetCenter().y;
				else
					height += box.GetCenter().y;
			}
			if (model->GetNumMeshes() > 0)
				height /= (float)model->GetNumMeshes();
			height += model->GetWorldTransform().rl.y;
			TResource<TRndWorld> world = TRndWorld::GetWorld();
			TMatrix4 matrix = world->GetReflectionPlaneMatrix(m_ReflectionPlaneName);
			matrix.rl.y = height;
			world->SetReflectionPlaneMatrix(m_ReflectionPlaneName, matrix);
			model->SetReplacementReflectionPlaneName(m_ReflectionPlaneName);
		}
	}

	TRndTextureProcedure_DynamicWater* pProc = GetDynamicWaterProcedure();
	if (pProc)
	{
		pProc->SetSimulationTimeStep(TGO::Time_GetModifiedElapsed());
		pProc->SetFlag(TRndTextureProcedure::EXECUTE_THIS_FRAME, true);
	}
}









































void IWaterRippleTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e3f510 // FUNCTION: SHH360 0x82b3b840
{
	ITrigger::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	m_sound.Prop_Serialize(pDef, 0);
	pProperty = pDef->Prop_AddDrpIDStr("Projectile Splash Effect", m_projectileParticleEffectName, 0, IFXHandleManager::GetStringTable()->GetIDList());
	pProperty->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.");
	pProperty->nSlayEdPropType = 3;
	pProperty = pDef->Prop_AddDrpIDStr("Character Splash Effect", m_characterParticleEffectName, 0, IFXHandleManager::GetStringTable()->GetIDList());
	pProperty->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.");
	pProperty->nSlayEdPropType = 3;
	pProperty = pDef->Prop_AddGrpList_("Override Character Splash Effect", m_dParticleEffectList, 256, 0, __FILE__, __LINE__);
	pProperty->SetHelpText("This allows specific characters to use different splash particle effects.");
	pProperty = pDef->Prop_AddInstPtr<IMesh>("Water Mesh", m_pWaterMesh, 0);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The water mesh prop this should affect");
	pProperty = pDef->Prop_AddComp("Scene Mesh", m_SceneMeshName, 0, esctModel);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The name of the mesh in a scene file that this should affect.");
	pProperty = pDef->Prop_AddFlt("Width Modifier", m_widthModifier, 0, 0.1f, 50.0f);
	pProperty->SetHelpText("A Modifier to adjust the width at which waves are generated.");
	pProperty = pDef->Prop_AddFlt("Frequency Modifier", m_frequenceyModifier, 0, 0.1f, 20.0f);
	pProperty->SetHelpText("A Modifier to adjust the frequency at which waves are generated.");
	pProperty = pDef->Prop_AddFlt("Magnitude Modifier", m_magnitudeModifier, 0, 0.1f, 2.0f);
	pProperty->SetHelpText("A Modifier to adjust the magnitude at which waves are generated.");
	pProperty = pDef->Prop_AddFlt("Width", m_dimensions.x, 0, 0.1f, 1e38f);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The width of the water.");
	pProperty = pDef->Prop_AddFlt("Height", m_dimensions.y, 0, 0.1f, 1e38f);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The height of the water.");
	pProperty = pDef->Prop_AddFlt("Depth", m_dimensions.z, 0, 0.1f, 1e38f);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The depth of the water.");
	pProperty = pDef->Prop_AddIDStr("Reflection Plane Name", m_ReflectionPlaneName, 0);
	pProperty->SetHelpText("The name of a reflection plane from the level that should be dynamically updated to match the prop this trigger affects.");
}

// FUNCTION: SHH 0x10e41e90 ??$Prop_AddGrpList__@UTWaterRippleParticleData@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTWaterRippleParticleData@@@@FG0H@Z // FUNCTION: SHH360 0x82b3b300

// FUNCTION: SHH 0x10e40ce0 ??0Splat@TRndTextureProcedure_DynamicWater@@QAE@XZ
// Compiler-generated in this object:
// FUNCTION: SHH 0x10e44220 ??_G?$TScriptDefTemplate@UIWaterRipplePoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b36480

// FUNCTION: SHH 0x10e410b0 ??0?$TArray@UTWaterRippleCharacterData@@@@QAE@XZ // FUNCTION: SHH360 0x82b36550
template TArray<TWaterRippleCharacterData>::TArray();
// FUNCTION: SHH 0x10e41130 ??1?$TArray@UTWaterRippleCharacterData@@@@UAE@XZ // FUNCTION: SHH360 0x82b39048
template TArray<TWaterRippleCharacterData>::~TArray();
// FUNCTION: SHH 0x10e41260 ?OnHeapSwitch@?$TArray@UTWaterRippleCharacterData@@@@UAEXXZ // FUNCTION: SHH360 0x82b365a8
template void TArray<TWaterRippleCharacterData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e412a0 ?OnHeapReset@?$TArray@UTWaterRippleCharacterData@@@@UAEXXZ // FUNCTION: SHH360 0x82b390c0
template void TArray<TWaterRippleCharacterData>::OnHeapReset();
// FUNCTION: SHH 0x10e413a0 ?Add@?$TArray@UTWaterRippleCharacterData@@@@QAEHABUTWaterRippleCharacterData@@@Z // FUNCTION: SHH360 0x82b3b218
template int TArray<TWaterRippleCharacterData>::Add(TWaterRippleCharacterData const&);
// FUNCTION: SHH 0x10e41670 ?Remove@?$TArray@UTWaterRippleCharacterData@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b39e38
template bool TArray<TWaterRippleCharacterData>::Remove(int);
// FUNCTION: SHH 0x10e416e0 ??$rtti_cast@UIWaterRipplePoint@@@@YAPAUIWaterRipplePoint@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b36ed0
template IWaterRipplePoint* rtti_cast<IWaterRipplePoint>(TRTTI*);
// FUNCTION: SHH 0x10e41a10 ?At@?$TArray@UTWaterRippleCharacterData@@@@QAEAAUTWaterRippleCharacterData@@H@Z // FUNCTION: SHH360 0x82b36750
template TWaterRippleCharacterData& TArray<TWaterRippleCharacterData>::At(int);
// FUNCTION: SHH 0x10e41b00 ?At@?$TArray@UTWaterRippleCharacterData@@@@QBEABUTWaterRippleCharacterData@@H@Z // FUNCTION: SHH360 0x82b367d8
template TWaterRippleCharacterData const& TArray<TWaterRippleCharacterData>::At(int)const ;
// FUNCTION: SHH 0x10e41bf0 ?Erase@?$TArray@UTWaterRippleCharacterData@@@@QAEXPAUTWaterRippleCharacterData@@0@Z // FUNCTION: SHH360 0x82b39178
template void TArray<TWaterRippleCharacterData>::Erase(TWaterRippleCharacterData*, TWaterRippleCharacterData*);
// FUNCTION: SHH 0x10e41d30 ?Expand@?$TArray@UTWaterRippleCharacterData@@@@AAEXH@Z // FUNCTION: SHH360 0x82b39e98
template void TArray<TWaterRippleCharacterData>::Expand(int);
// FUNCTION: SHH 0x10e41dd0 ?MoveToNewBuffer@?$TArray@UTWaterRippleCharacterData@@@@AAEXXZ // FUNCTION: SHH360 0x82b39248
template void TArray<TWaterRippleCharacterData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e43180 ?SetAllocLength@?$TArray@UTWaterRippleCharacterData@@@@QAEXH@Z // FUNCTION: SHH360 0x82b39818
template void TArray<TWaterRippleCharacterData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e432e0 ?Allocate@?$TArray@UTWaterRippleCharacterData@@@@CAPAUTWaterRippleCharacterData@@H@Z // FUNCTION: SHH360 0x82b36940
template TWaterRippleCharacterData* TArray<TWaterRippleCharacterData>::Allocate(int);
// FUNCTION: SHH 0x10e43b30 ?CreateInstance@?$TScriptDefTemplate@UIWaterRippleTrigger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b36140
template IInstance* TScriptDefTemplate<IWaterRippleTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e43cb0 ?GetTypeInfo@?$TScriptDefTemplate@UIWaterRippleTrigger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b36e00
template TTypeInfoPrim TScriptDefTemplate<IWaterRippleTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e43ce0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIWaterRippleTrigger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b39d40
template IInstance* TScriptDefTemplate<IWaterRippleTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e43ed0 ?CreateInstance@?$TScriptDefTemplate@UIWaterRipplePoint@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b36260
template IInstance* TScriptDefTemplate<IWaterRipplePoint>::CreateInstance();
// FUNCTION: SHH 0x10e44050 ?GetTypeInfo@?$TScriptDefTemplate@UIWaterRipplePoint@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b36e38
template TTypeInfoPrim TScriptDefTemplate<IWaterRipplePoint>::GetTypeInfo();
// FUNCTION: SHH 0x10e44080 ?CreateDefaultInstance@?$TScriptDefTemplate@UIWaterRipplePoint@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b36338
template IInstance* TScriptDefTemplate<IWaterRipplePoint>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e41790 ??_E?$TArray@UTWaterRippleCharacterData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b39128

// FUNCTION: SHH 0x10e40e20 ??0?$TArray@UTWaterRippleParticleData@@@@QAE@XZ // FUNCTION: SHH360 0x82b364d0
template TArray<TWaterRippleParticleData>::TArray();
// FUNCTION: SHH 0x10e40ea0 ??1?$TArray@UTWaterRippleParticleData@@@@UAE@XZ // FUNCTION: SHH360 0x82b38ab0
template TArray<TWaterRippleParticleData>::~TArray();
// FUNCTION: SHH 0x10e40fa0 ?OnHeapSwitch@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ // FUNCTION: SHH360 0x82b36528
template void TArray<TWaterRippleParticleData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e40fe0 ?OnHeapReset@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ // FUNCTION: SHH360 0x82b38b58
template void TArray<TWaterRippleParticleData>::OnHeapReset();
// FUNCTION: SHH 0x10e417d0 ?At@?$TArray@UTWaterRippleParticleData@@@@QAEAAUTWaterRippleParticleData@@H@Z // FUNCTION: SHH360 0x82b36610
template TWaterRippleParticleData& TArray<TWaterRippleParticleData>::At(int);
// FUNCTION: SHH 0x10e418c0 ?At@?$TArray@UTWaterRippleParticleData@@@@QBEABUTWaterRippleParticleData@@H@Z // FUNCTION: SHH360 0x82b366a0
template TWaterRippleParticleData const& TArray<TWaterRippleParticleData>::At(int)const ;
// FUNCTION: SHH 0x10e419b0 ??$Destroy@PAUTWaterRippleParticleData@@@opt@@YAXPAUTWaterRippleParticleData@@0@Z // FUNCTION: SHH360 0x82b380c0
template void opt::Destroy<TWaterRippleParticleData*>(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e421b0 ??1?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAE@XZ // FUNCTION: SHH360 0x82b39f40
// FUNCTION: SHH 0x10e421d0 ?GetTypeInfo@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b3a250
// FUNCTION: SHH 0x10e42200 ?IsTypeOf@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b3a288
// FUNCTION: SHH 0x10e42280 ?GetParentTypeInfo@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b3a148
// FUNCTION: SHH 0x10e422b0 ?GetTypeName@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEPBDXZ // FUNCTION: SHH360 0x82b39fd8
// FUNCTION: SHH 0x10e422d0 ?NewProperty@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b3a318
// FUNCTION: SHH 0x10e423b0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82b39fe8
// FUNCTION: SHH 0x10e423e0 ?GetValue@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAUTWaterRippleParticleData@@QAXF@Z // FUNCTION: SHH360 0x82b39ff8
// FUNCTION: SHH 0x10e42480 ?SetValue@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEXPAXABQAUTWaterRippleParticleData@@F@Z // FUNCTION: SHH360 0x82b3a180
// FUNCTION: SHH 0x10e42590 ?SerializeList@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82b3b510
// FUNCTION: SHH 0x10e426c0 ?SerializeItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b3a090
// FUNCTION: SHH 0x10e42720 ?ConstrainItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82b3a100
// FUNCTION: SHH 0x10e42c80 ??_E?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b3a388
template struct TProperty_GroupList<TWaterRippleParticleData>;
// FUNCTION: SHH 0x10e42760 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b3b638
// FUNCTION: SHH 0x10e42810 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82b3b6b0
// FUNCTION: SHH 0x10e428d0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82b39730
// FUNCTION: SHH 0x10e42910 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x82b39370
// FUNCTION: SHH 0x10e42950 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82b393a0
// FUNCTION: SHH 0x10e429b0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b39400
// FUNCTION: SHH 0x10e42a30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82b39438
// FUNCTION: SHH 0x10e42ae0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTWaterRippleParticleData@@@@QAX@Z // FUNCTION: SHH360 0x82b394d8
// FUNCTION: SHH 0x10e42b40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTWaterRippleParticleData@@QAXF@Z // FUNCTION: SHH360 0x82b39558
// FUNCTION: SHH 0x10e42c00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82b39680
// FUNCTION: SHH 0x10e42cc0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b39798
template struct TPropertyTemplateBase<TProperty_GroupList<TWaterRippleParticleData>, TWaterRippleParticleData, TProperty_GroupInterface, TWaterRippleParticleData*>;
// FUNCTION: SHH 0x10e433a0 ??$rtti_cast@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@@@YAPAU?$TProperty_GroupList@UTWaterRippleParticleData@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b39610
template TProperty_GroupList<TWaterRippleParticleData>* rtti_cast<TProperty_GroupList<TWaterRippleParticleData> >(TRTTI*);
// FUNCTION: SHH 0x10e42d00 ?SetLength@?$TArray@UTWaterRippleParticleData@@@@QAEXHABUTWaterRippleParticleData@@@Z // FUNCTION: SHH360 0x82b3a448
template void TArray<TWaterRippleParticleData>::SetLength(int, TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e42e90 ?Add@?$TArray@UTWaterRippleParticleData@@@@QAEHABUTWaterRippleParticleData@@@Z // FUNCTION: SHH360 0x82b3a538
template int TArray<TWaterRippleParticleData>::Add(TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e43110 ?Remove@?$TArray@UTWaterRippleParticleData@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b38c48
template bool TArray<TWaterRippleParticleData>::Remove(int);
// FUNCTION: SHH 0x10e43410 ?Erase@?$TArray@UTWaterRippleParticleData@@@@QAEXPAUTWaterRippleParticleData@@0@Z // FUNCTION: SHH360 0x82b380f8
template void TArray<TWaterRippleParticleData>::Erase(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e43520 ?Expand@?$TArray@UTWaterRippleParticleData@@@@AAEXH@Z // FUNCTION: SHH360 0x82b39910
template void TArray<TWaterRippleParticleData>::Expand(int);
// FUNCTION: SHH 0x10e435c0 ?MoveToNewBuffer@?$TArray@UTWaterRippleParticleData@@@@AAEXXZ // FUNCTION: SHH360 0x82b38ce0
template void TArray<TWaterRippleParticleData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e436c0 ?SetAllocLength@?$TArray@UTWaterRippleParticleData@@@@QAEXH@Z // FUNCTION: SHH360 0x82b38db0
template void TArray<TWaterRippleParticleData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e43830 ?Allocate@?$TArray@UTWaterRippleParticleData@@@@CAPAUTWaterRippleParticleData@@H@Z // FUNCTION: SHH360 0x82b36a50
template TWaterRippleParticleData* TArray<TWaterRippleParticleData>::Allocate(int);
// FUNCTION: SHH 0x10e41750 ??_E?$TArray@UTWaterRippleParticleData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b38bf0

// FUNCTION: SHH360 0x82b35820 ?GetRTTIName@IWaterRipplePoint@@SAPBDXZ
// FUNCTION: SHH360 0x82b35830 ?GetWidth@IWaterRipplePoint@@QBAMXZ
// FUNCTION: SHH360 0x82b358b8 ?IsInstanced@TRndModel@@QAA_NXZ
// FUNCTION: SHH360 0x82b35a30 ??1?$TScriptDefTemplate@UIWaterRippleTrigger@@@@UAA@XZ
// FUNCTION: SHH360 0x82b35aa0 ??1?$TScriptDefTemplate@UIWaterRipplePoint@@@@UAA@XZ
// FUNCTION: SHH360 0x82b360e8 ??0?$TScriptDefTemplate@UIWaterRippleTrigger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b36130 ?GetRTTIName@IWaterRippleTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82b36218 ??0?$TScriptDefTemplate@UIWaterRipplePoint@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b36548 ?Length@?$TArray@UTWaterRippleParticleData@@@@QBAHXZ
// FUNCTION: SHH360 0x82b365c8 ?Length@?$TArray@UTWaterRippleCharacterData@@@@QBAHXZ
// FUNCTION: SHH360 0x82b365d8 ?IsPtrType@?$type_utils@UTWaterRippleCharacterData@@@@SA_NXZ
// FUNCTION: SHH360 0x82b365e0 ?IsInGlobalHeap@?$type_utils@UTWaterRippleCharacterData@@@@SA_NABUTWaterRippleCharacterData@@@Z
// FUNCTION: SHH360 0x82b365e8 ?Begin@?$TArray@UTWaterRippleParticleData@@@@QAAPAUTWaterRippleParticleData@@XZ
// FUNCTION: SHH360 0x82b365f0 ?End@?$TArray@UTWaterRippleParticleData@@@@QAAPAUTWaterRippleParticleData@@XZ
// FUNCTION: SHH360 0x82b36730 ?Begin@?$TArray@UTWaterRippleCharacterData@@@@QAAPAUTWaterRippleCharacterData@@XZ
// FUNCTION: SHH360 0x82b36738 ?End@?$TArray@UTWaterRippleCharacterData@@@@QAAPAUTWaterRippleCharacterData@@XZ
// FUNCTION: SHH360 0x82b36860 ??4TWaterRippleParticleData@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b36968 ??0TWaterRippleParticleData@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b369c8 ??_GTWaterRippleParticleData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b36a40 ?IsPtrType@?$type_utils@UTWaterRippleParticleData@@@@SA_NXZ
// FUNCTION: SHH360 0x82b36a48 ?IsInGlobalHeap@?$type_utils@UTWaterRippleParticleData@@@@SA_NABUTWaterRippleParticleData@@@Z
// FUNCTION: SHH360 0x82b36a80 ??$placement_new@UTWaterRippleParticleData@@U1@@@YAPAUTWaterRippleParticleData@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b36b00 ?GetRTTI@IWaterRipplePoint@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b36c38 ?GetRTTI@IWaterRippleTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b36de8 ??0TWaterRippleCharacterData@@QAA@XZ
// FUNCTION: SHH360 0x82b36e70 ??A?$TArray@UTWaterRippleParticleData@@@@QAAAAUTWaterRippleParticleData@@H@Z
// FUNCTION: SHH360 0x82b36e78 ??A?$TArray@UTWaterRippleParticleData@@@@QBAABUTWaterRippleParticleData@@H@Z
// FUNCTION: SHH360 0x82b36e80 ??A?$TArray@UTWaterRippleCharacterData@@@@QAAAAUTWaterRippleCharacterData@@H@Z
// FUNCTION: SHH360 0x82b36e88 ??A?$TArray@UTWaterRippleCharacterData@@@@QBAABUTWaterRippleCharacterData@@H@Z
// FUNCTION: SHH360 0x82b36f40 ??0TWaterRippleCharacterData@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b36f68 ??4TWaterRippleCharacterData@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b36f90 ??$DestroyOpt@PAUTWaterRippleParticleData@@@detail@opt@@YAXPAUTWaterRippleParticleData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b36ff0 ??_GTWaterRippleCharacterData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b37068 ??$UninitializedCopyOpt@PAUTWaterRippleParticleData@@PAU1@@detail@opt@@YAXPAUTWaterRippleParticleData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b380f0 ??$DestroyOpt@PAUTWaterRippleCharacterData@@@detail@opt@@YAXPAUTWaterRippleCharacterData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b381f0 ??$UninitializedCopyOpt@PAUTWaterRippleCharacterData@@PAU1@@detail@opt@@YAXPAUTWaterRippleCharacterData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b38278 ??$MoveOpt@PAUTWaterRippleCharacterData@@PAU1@@detail@opt@@YAXPAUTWaterRippleCharacterData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b382d0 ??$Move@PAUTWaterRippleParticleData@@PAU1@@opt@@YAXPAUTWaterRippleParticleData@@00@Z
// FUNCTION: SHH360 0x82b38c40 ??$Destroy@PAUTWaterRippleCharacterData@@@opt@@YAXPAUTWaterRippleCharacterData@@0@Z
// FUNCTION: SHH360 0x82b392d8 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x82b39330 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x82b39548 ?GetRTTIName@?$TProperty_GroupList@UTWaterRippleParticleData@@@@SAPBDXZ
// FUNCTION: SHH360 0x82b395d8 ?GetRTTI@?$TProperty_GroupList@UTWaterRippleParticleData@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b39f98 ??0?$TProperty_GroupList@UTWaterRippleParticleData@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82b3a408 ??0?$TProperty_GroupList@UTWaterRippleParticleData@@@@QAA@XZ
// FUNCTION: SHH360 0x82b3b838 ??$Prop_AddGrpList_@UTWaterRippleParticleData@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTWaterRippleParticleData@@@@FG0H@Z

// FUNCTION: SHH360 0x82b358d0 ?GetCurrentBoundBox@TRndModel@@QBAXGAAUTBoundBox@@@Z
// FUNCTION: SHH360 0x83197d58 static ??__E__s_IWaterRippleTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197dc8 static ??__E__s_IWaterRipplePointScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0928 static ??__F__s_IWaterRippleTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0938 static ??__F__s_IWaterRipplePointScriptDef@@YAXXZ

// FUNCTION: SHH360 0x82b36e90 ??$?8UICharacter@@@@YA_NABU?$IInstancePtr@UICharacter@@@@H@Z
