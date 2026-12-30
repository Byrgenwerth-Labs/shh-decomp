#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "StdGlobalResource.h"
#include "IWoundManager.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXInstance.h"
#include "StdRTTI.h"
#include "Material/RndMaterial.h"
#include "StdIDString.hpp"
#include "../../../Slayer/Engine/eGraphics/material/RndTextureProcedure_TextureHint.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "StdSequenceOptimizers.hpp"
struct TXMLPropertyFormatter; struct TRTTI;
// include: c:\slayer\pc\slayer\engine\egraphics
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "StdMem_Track.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/Engine/eGraphics/material/RndDynamicTexture.h"
#include "../../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "../../../Slayer/Engine/eGraphics/material/RndDynamicTextureManager.h"
#undef GetObject
#include "ICharacter.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "GO.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "HitLocations.h"
#include "StdCollision.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "GameDecalManager.h"
#include "XMLDataLoader.hpp"
#include "StdFile.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "StdMathLineSeg.h"
#include "../../../Slayer/Engine/eGraphics/material/RndTextureProcedure_ProjectedDamage.h"
#include "../../../Slayer/Engine/eGraphics/material/RndTextureProcedureList.h"
#include "../../../Slayer/Engine/eGraphics/material/RndTextureProcedureManager.h"
#include "Geometry/RndIMM.h"
#include "PC/StdMathMatrix_pc.hpp"
#include "GCoreReal.h"










IWoundManager::TWoundXML::TBase::TBase() : m_bInited(false), m_bDontUpdateRelative(false), m_startVelocity(0.0f), m_acceleration(0.0f), m_overrideDistanceFromCapsuleCenter(-1.0f), m_overrideDirection(0.0f, 0.0f, 0.0f), m_offset(true), m_bConstantOverrideDirection(false), m_relativeTo(TIDStringLiteral("Character")) // FUNCTION: SHH 0x102be4b0 // FUNCTION: SHH360 0x8239f528
{}

void IWoundManager::TWoundXML::TBase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102be5e0 // FUNCTION: SHH360 0x823bae10
{
	f.XML_Attr("Name", m_idsName);
	f.XML_Attr("RelativeTo", m_relativeTo);
	f.XML_Attr("InitialOrientation", m_initalOrientation);
	f.XML_Attr("OverrideDistanceFromCapsuleCenter", m_overrideDistanceFromCapsuleCenter);
	f.XML_Element("OverrideDirection", m_overrideDirection, 0, "id");
	if (f.XML_IsReading() &&
		!m_overrideDirection.IsZero())
		m_overrideDirection.Normalize();

	f.XML_Element("Offset", m_offset, 0, "id");
	f.XML_Attr("ConstantOverrideDirection", m_bConstantOverrideDirection);
	f.XML_Attr("DontUpdateRelative", m_bDontUpdateRelative);
	f.XML_Attr("StartVelocity", m_startVelocity);
	f.XML_Attr("Acceleration", m_acceleration);
}
bool IWoundManager::TWoundXML::TBase::Init() // FUNCTION: SHH 0x102be770 // FUNCTION: SHH360 0x8239ba28
{
	m_bInited = true;
	return true;
}
// FUNCTION: SHH 0x102d8c00 static ValidateName // FUNCTION: SHH360 0x8239b570 static ValidateName
void IWoundManager::TWoundXML::TBase::PreCache() // FUNCTION: SHH 0x102be790 // FUNCTION: SHH360 0x8239ba40
{
}













IWoundManager::TWoundXML::TSeverConstraint::TSeverConstraint() : m_bOverridePhysics(false), m_mass(30.0f), m_friction(150.0f), m_angularDamping(5.0f), m_linearDamping(1.0f), m_restitution(0.4f), m_bUseBoneLinearVelocity(false), m_linearVelocity(0.0f, 0.0f, 0.0f), m_angularVelocity(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x102be7a0 // FUNCTION: SHH360 0x8239f7d0
{}


void IWoundManager::TWoundXML::TSeverConstraint::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102be900 // XML helper expansion and temporary layout still differ. // FUNCTION: SHH360 0x823bafc0
{
	TBase::XML_Serialize(f);
	f.XML_Attr("BoneName", m_strBoneName);
	f.XML_Attr("RigidBodyName", m_strRigidBodyName);
	f.XML_Attr("OverridePhysics", m_bOverridePhysics);
	f.XML_Attr("Mass", m_mass);
	f.XML_Attr("Friction", m_friction);
	f.XML_Attr("AngularDamping", m_angularDamping);
	f.XML_Attr("LinearDamping", m_linearDamping);
	f.XML_Attr("Restitution", m_restitution);
	f.XML_Attr("UseBoneLinearVelocity", m_bUseBoneLinearVelocity);
	f.XML_Element("LinearVelocity", m_linearVelocity, 0, "id");
	f.XML_Element("AngularVelocity", m_angularVelocity, 0, "id");
}














IWoundManager::TWoundXML::TChunk::TChunk() : m_idsChunkType(TIDStringLiteral("RandomMeshIndex")), m_subMeshIndex(0), m_bUseBoneLinearVelocity(false), m_linearVelocity(0.0f, 0.0f, 0.0f), m_impactForce(0.0f), m_randomVelocityVerticalBias(0.0f), m_randomVelocityHorizontal(0.0f), m_randomVelocityHorizontalDeviation(0.0f), m_playerCostumeIndex(-1) // FUNCTION: SHH 0x102bea30 // FUNCTION: SHH360 0x823ae9b0
{}


void IWoundManager::TWoundXML::TChunk::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102beb90 // FUNCTION: SHH360 0x823bb0d8
{
	TBase::XML_Serialize(f);
	f.XML_Element("chunk:Chunk", m_chunkDef, 0, "id");
	f.XML_Attr("BoneName", m_idsBoneName);
	f.XML_Attr("ChunkType", m_idsChunkType);
	f.XML_Attr("SubMeshIndex", m_subMeshIndex);
	f.XML_Element("LinearVelocity", m_linearVelocity, 0, "id");
	f.XML_Attr("RandomVelocityVerticalBias", m_randomVelocityVerticalBias);
	f.XML_Attr("RandomVelocityHorizontal", m_randomVelocityHorizontal);
	f.XML_Attr("RandomVelocityHorizontalDeviation", m_randomVelocityHorizontalDeviation);
	f.XML_Attr("ImpactForce", m_impactForce);
	f.XML_Attr("UseBoneLinearVelocity", m_bUseBoneLinearVelocity);
	f.XML_Attr("PlayerCostumeIndex", m_playerCostumeIndex);
}

void IWoundManager::TWoundXML::TChunk::PreCache() // FUNCTION: SHH 0x102becc0 // FUNCTION: SHH360 0x8239bab8
{
	TBase::PreCache();
	m_chunkDef.PreCache();
}

bool IWoundManager::TWoundXML::TChunk::Init() // FUNCTION: SHH 0x102becf0 // FUNCTION: SHH360 0x8239bac0
{
	if (m_bInited)
		return true;

	bool result = TBase::Init();
	if (m_playerCostumeIndex > -1 && m_playerCostumeIndex != IStandard->base.pIF->pStaticParams->costumeIndex)
		result = false;
	else if (!m_chunkDef.Init())
		result = false;

	return result;
}


void IWoundManager::TWoundXML::TChunk::OnMapUnload() // FUNCTION: SHH 0x102bed60 // FUNCTION: SHH360 0x8239bb58
{
	m_chunkDef.OnMapUnload();
	m_bInited = false;
}







IWoundManager::TWoundXML::TWorldDecal::TWorldDecal() : m_numDecals(1), m_spreadAngle(60.0f), m_rayLength(300.0f) // FUNCTION: SHH 0x102bed80 // FUNCTION: SHH360 0x8239fa98
{}


void IWoundManager::TWoundXML::TWorldDecal::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102bee10 // FUNCTION: SHH360 0x823bb1f0
{
	TBase::XML_Serialize(f);
	f.XML_Attr("DecalTemplateName", m_idsDecalTemplateName);
	f.XML_Attr("NumDecals", m_numDecals);
	f.XML_Attr("SpreadAngle", m_spreadAngle);
	f.XML_Attr("RayLength", m_rayLength);
	if (f.XML_IsReading() && m_numDecals < 1)
		m_numDecals = 1;
}






















IWoundManager::TWoundXML::TSpawnGroup::TSpawnGroup() : m_numRespawns(0), m_respawnTime(0.0f), m_respawnTimeVariance(0.0f), m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_bSpawnOnWorldImpact(false), m_bSpawnOnCharacterImpact(false), m_bNoWorldDecalTrace(false), m_numPickRandom(0) // FUNCTION: SHH 0x102beed0 // FUNCTION: SHH360 0x823acc08
{}


void IWoundManager::TWoundXML::TSpawnGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102bf080 // FUNCTION: SHH360 0x823bb2a0
{
	TBase::XML_Serialize(f);
	f.XML_Attr("NumberOfRespawns", m_numRespawns);
	f.XML_Attr("RespawnTime", m_respawnTime);
	if (f.XML_IsReading() && m_respawnTime == 0.0)
		m_respawnTime = 0.001f;
	f.XML_Attr("RespawnTimeVariance", m_respawnTimeVariance);
	f.XML_Attr("DelayTime", m_delayTime);
	f.XML_Attr("DelayTimeVariance", m_delayTimeVariance);
	f.XML_Attr("SpawnOnWorldImpact", m_bSpawnOnWorldImpact);
	f.XML_Attr("NoWorldDecalTrace", m_bNoWorldDecalTrace);
	f.XML_Attr("SpawnOnCharacterImpact", m_bSpawnOnCharacterImpact);
	f.XML_Attr("RandomlyPick", m_numPickRandom);
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
	f.XML_ChildValueList("SeverConstraintInstance", m_dSeverConstraintInstance);
	f.XML_ChildValueList("ReattachConstraint", m_dReattachConstraint);
	f.XML_ChildValueList("WorldDecalInstance", m_dWorldDecalInstance);
	f.XML_ChildValueList("SoundInstance", m_dSoundInstance);
	f.XML_ChildValueList("FXInstance", m_dFXInstance);
	f.XML_ChildValueList("ChunkInstance", m_dChunkInstance);
	f.XML_ChildValueList("BillboardInstance", m_dBillboardInstance);
	f.XML_ChildValueList("CharacterDecalInstance", m_dCharacterDecalInstance);
	f.XML_ChildValueList("SpawnGroupInstance", m_dSpawnGroupInstance);
	f.XML_ChildValueList("KillGroupInstance", m_dKillGroupInstance);
}

void IWoundManager::TWoundXML::TSpawnGroup::PreCache() // FUNCTION: SHH 0x102bf2d0 // FUNCTION: SHH360 0x823c8970
{
	for (unsigned int i = 0, max = m_dChunkInstance.Length(); i < max; i++)
	{
		if (!m_dChunkInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TChunk* pChunk = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindChunk(m_dChunkInstance[i]);
			if (pChunk)
				pChunk->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dSpawnGroupInstance.Length(); i < max; i++)
	{
		if (!m_dSpawnGroupInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TSpawnGroup* pSpawnGroup = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSpawnGroup(m_dSpawnGroupInstance[i]);
			if (pSpawnGroup)
				pSpawnGroup->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dFXInstance.Length(); i < max; i++)
	{
		if (!m_dFXInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TFX* pFX = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindFX(m_dFXInstance[i]);
			if (pFX)
				pFX->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dBillboardInstance.Length(); i < max; i++)
	{
		if (!m_dBillboardInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TBillboard* pBillboard = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindBillboard(m_dBillboardInstance[i]);
			if (pBillboard)
				pBillboard->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dCharacterDecalInstance.Length(); i < max; i++)
	{
		if (!m_dCharacterDecalInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TCharacterDecal* pCharacterDecal = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindCharacterDecal(m_dCharacterDecalInstance[i]);
			if (pCharacterDecal)
				pCharacterDecal->PreCache();
		}
	}
}


bool IWoundManager::TWoundXML::TSpawnGroup::Init() // FUNCTION: SHH 0x102bf720 // FUNCTION: SHH360 0x823c8f18
{
	bool ret = true;
	for (unsigned int i = 0, num = m_dSoundInstance.Length(); i < num; ++i)
	{
		if (!m_dSoundInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TSound* pSound = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSound(m_dSoundInstance[i]);
			if (!pSound)
			{
				Warning(WARNING_Scripting, TString("Could not find Sound '%s' in any Wound xml file", m_dSoundInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pSound->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("SoundInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dFXInstance.Length(); i < num; ++i)
	{
		if (!m_dFXInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TFX* pFX = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindFX(m_dFXInstance[i]);
			if (!pFX)
			{
				Warning(WARNING_Scripting, TString("Could not find FX '%s' in any Wound xml file", m_dFXInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pFX->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("FXInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dChunkInstance.Length(); i < num; ++i)
	{
		if (!m_dChunkInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TChunk* pChunk = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindChunk(m_dChunkInstance[i]);
			if (!pChunk)
			{
				Warning(WARNING_Scripting, TString("Could not find Chunk '%s' in any Wound xml file", m_dChunkInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pChunk->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("ChunkInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dBillboardInstance.Length(); i < num; ++i)
	{
		if (!m_dBillboardInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TBillboard* pBillboard = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindBillboard(m_dBillboardInstance[i]);
			if (!pBillboard)
			{
				Warning(WARNING_Scripting, TString("Could not find Billboard '%s' in any Wound xml file", m_dBillboardInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pBillboard->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("BillboardInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dCharacterDecalInstance.Length(); i < num; ++i)
	{
		if (!m_dCharacterDecalInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TCharacterDecal* pDecal = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindCharacterDecal(m_dCharacterDecalInstance[i]);
			if (!pDecal)
			{
				Warning(WARNING_Scripting, TString("Could not find Character Decal '%s' in any Wound System xml", m_dCharacterDecalInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pDecal->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("Character Decal Instance is empty in a Wound System xml"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dSpawnGroupInstance.Length(); i < num; ++i)
	{
		if (!m_dSpawnGroupInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TSpawnGroup* pSpawnGroup = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSpawnGroup(m_dSpawnGroupInstance[i]);
			if (!pSpawnGroup)
			{
				Warning(WARNING_Scripting, TString("Could not find Spawn Group '%s' in any Wound System xml", m_dSpawnGroupInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pSpawnGroup->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("SpawnGroup Instance is empty in a Wound System xml"));
			ret = false;
		}
	}
	return ret;
}













































IWoundManager::TWoundXML::TKillGroup::TKillGroup() : m_numRekills(0), m_rekillTime(0.0f), m_rekillTimeVariance(0.0f), m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_numPickRandom(0), m_bAllCharacters(false), m_bAllBones(false), m_bAllMatches(false) // FUNCTION: SHH 0x102c0710 // FUNCTION: SHH360 0x823ad060
{}


void IWoundManager::TWoundXML::TKillGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c0880 // FUNCTION: SHH360 0x823bb4b0
{
	TBase::XML_Serialize(f);
	f.XML_Attr("NumberOfKills", m_numRekills);
	f.XML_Attr("KillTime", m_rekillTime);
	if (f.XML_IsReading() && m_rekillTime == 0.0)
		m_rekillTime = 0.001f;
	f.XML_Attr("KillTimeVariance", m_rekillTimeVariance);
	f.XML_Attr("DelayTime", m_delayTime);
	f.XML_Attr("DelayTimeVariance", m_delayTimeVariance);
	f.XML_Attr("RandomlyPick", m_numPickRandom);
	f.XML_ChildValueList("SoundInstance", m_dSoundInstance);
	f.XML_ChildValueList("FXInstance", m_dFXInstance);
	f.XML_ChildValueList("ChunkInstance", m_dChunkInstance);
	f.XML_ChildValueList("BillboardInstance", m_dBillboardInstance);
	f.XML_ChildValueList("SpawnGroupInstance", m_dSpawnGroupInstance);
	f.XML_ChildValueList("KillGroupInstance", m_dKillGroupInstance);
	f.XML_Attr("AllCharacters", m_bAllCharacters);
	f.XML_Attr("AllBones", m_bAllBones);
	f.XML_Attr("AllMatches", m_bAllMatches);
}














IWoundManager::TWoundXML::TLimitedLife::TLimitedLife() : m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_fadeInTime(0.0f), m_fadeInTimeVariance(0.0f), m_lifeTime(1.0f), m_lifeTimeVariance(0.0f), m_delayLifeTime(1.0f), m_delayLifeTimeVariance(0.0f), m_fadeOutTime(0.0f), m_fadeOutTimeVariance(0.0f) // FUNCTION: SHH 0x102c0a50 // FUNCTION: SHH360 0x8239fcd0
{}


void IWoundManager::TWoundXML::TLimitedLife::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c0b30 // XML helper expansion and temporary layout still differ. // FUNCTION: SHH360 0x823bb648
{
	TBase::XML_Serialize(f);
	f.XML_Attr("DelayTime", m_delayTime);
	f.XML_Attr("DelayTimeVariance", m_delayTimeVariance);
	f.XML_Attr("FadeInTime", m_fadeInTime);
	f.XML_Attr("FadeInTimeVariance", m_fadeInTimeVariance);
	f.XML_Attr("LifeTime", m_lifeTime);
	f.XML_Attr("LifeTimeVariance", m_lifeTimeVariance);
	f.XML_Attr("DelayLifeTime", m_delayLifeTime);
	f.XML_Attr("DelayLifeTimeVariance", m_delayLifeTimeVariance);
	f.XML_Attr("FadeOutTime", m_fadeOutTime);
	f.XML_Attr("FadeOutTimeVariance", m_fadeOutTimeVariance);
}








IWoundManager::TWoundXML::TSound::TSound() : m_delayTime(0.0f), m_delayTimeVariance(0.0f), m_bIs3D(false), m_updatePositionTime(1.0f) // FUNCTION: SHH 0x102c0c30 // FUNCTION: SHH360 0x8239ff10
{}



void IWoundManager::TWoundXML::TSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c0cd0 // FUNCTION: SHH360 0x823bb748
{
	TBase::XML_Serialize(f);
	f.XML_Attr("SoundCue", m_strSoundCueName);
	f.XML_Attr("DelayTime", m_delayTime);
	f.XML_Attr("DelayTimeVariance", m_delayTimeVariance);
	f.XML_Attr("Is3D", m_bIs3D);
	f.XML_Attr("UpdatePositionTime", m_updatePositionTime);
}

bool IWoundManager::TWoundXML::TSound::Init() // FUNCTION: SHH 0x102c0d60 // FUNCTION: SHH360 0x8239bc90
{
	if (m_bInited)
		return true;

	bool result = TBase::Init();
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	unsigned int hSound = pSoundAPI->PrepareSound(TString("Bogus"), m_strSoundCueName, true);
	if (!pSoundAPI->IsValidSoundHandle(hSound))
	{
		Warning(WARNING_Scripting, TString("WoundManager Sound Error: Failed to find Sound %s", *m_strSoundCueName));
		result = false;
	}
	else
		pSoundAPI->ReleaseHandle(hSound);

	return result;
}








IWoundManager::TWoundXML::TFX::TFX() : m_numRespawn(0) // FUNCTION: SHH 0x102c0ed0 // FUNCTION: SHH360 0x823a0148
{}


void IWoundManager::TWoundXML::TFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c0f40 // XML helper expansion and temporary layout still differ. // FUNCTION: SHH360 0x823bb7e8
{
	TLimitedLife::XML_Serialize(f);
	f.XML_Attr("ImpactParticleFXID", m_idsParticleFX);
	f.XML_Attr("NumRespawn", m_numRespawn);
}

void IWoundManager::TWoundXML::TFX::PreCache() // FUNCTION: SHH 0x102c0f90 // FUNCTION: SHH360 0x8239bdf0
{
	TBase::PreCache();
	if (!m_idsParticleFX.IsEmpty())
	{
		IFXHandleManager::PreCacheEffect(m_idsParticleFX);
	}
}
















IWoundManager::TWoundXML::TBillboard::TBillboard() : m_color(255, 255, 255, 255), m_NumberOfStrips(1), m_HalfHeight(5), m_HalfWidth(10), m_CenterHalfHeight(10), m_CenterHalfWidth(10), m_fUseCenterTexOrMat(0.0f), m_fUse360Angle(0.0f), m_fSquashStretchPercentage(0.0f), m_fCenterSpread(20.0f), m_fSpread(20.0f), m_fTimesThrough(1.0f), m_bUseCenterAndRectangles(false) // FUNCTION: SHH 0x102c0ff0 // FUNCTION: SHH360 0x823ad420
{}


void IWoundManager::TWoundXML::TBillboard::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c1170 // FUNCTION: SHH360 0x823bb848
{
	TBase::XML_Serialize(f);
	f.XML_ChildValueList("BillboardMaterialData", m_dMaterialNames);
	f.XML_ChildValueList("BillboardCenterMaterialData", m_dCenterMaterialNames);
	f.XML_Attr("SpurtsPerHit", m_NumberOfStrips);
	f.XML_Attr("HalfHeight", m_HalfHeight);
	f.XML_Attr("HalfWidth", m_HalfWidth);
	f.XML_Attr("CenterHalfHeight", m_CenterHalfHeight);
	f.XML_Attr("CenterHalfWidth", m_CenterHalfWidth);
	f.XML_Attr("CenterHitDistance", m_fUseCenterTexOrMat);
	f.XML_Attr("CircleHitDistance", m_fUse360Angle);
	f.XML_Attr("UseCenterAndOutside", m_bUseCenterAndRectangles);
	f.XML_Attr("Repeats", m_fTimesThrough);

	// The XML holds percentages; the members hold fractions.
	float fSquashStretchPercentage;
	float fSpread;
	float fCenterSpread;
	f.XML_Attr("SpurtScalePercentage", fSquashStretchPercentage);
	f.XML_Attr("SpreadPercentage", fSpread);
	f.XML_Attr("CenterSpreadPercentage", fCenterSpread);

	if (f.XML_IsReading())
	{
#ifdef _XBOX
		m_fSquashStretchPercentage = fSquashStretchPercentage / 100.0f;
		m_fSpread = fSpread / 100.0f;
		m_fCenterSpread = fCenterSpread / 100.0f;
#else
		m_fSquashStretchPercentage = fSquashStretchPercentage / 100.0;
		m_fSpread = fSpread / 100.0;
		m_fCenterSpread = fCenterSpread / 100.0;
#endif
	}
}

void IWoundManager::TWoundXML::TBillboard::PreCache() // FUNCTION: SHH 0x102c1340 // FUNCTION: SHH360 0x823a45d0
{
	TBase::PreCache();
	for (int i = 0, nMaterials = m_dMaterialNames.Length(); i < nMaterials; i++)
	{
		IStandard->base.pIF->pRes->PreCache(m_dMaterialNames[i], RESOURCETYPE_MATERIAL, 0);

	}
	for (int i = 0, nCenterMaterials = m_dCenterMaterialNames.Length(); i < nCenterMaterials; i++)
	{
		IStandard->base.pIF->pRes->PreCache(m_dCenterMaterialNames[i], RESOURCETYPE_MATERIAL, 0);

	}
}
bool IWoundManager::TWoundXML::TBillboard::Init() // FUNCTION: SHH 0x102c1480 // FUNCTION: SHH360 0x823b2748
{
	if (m_bInited)
		return true;
	bool bBaseInit = TBase::Init();
	TResource<TRndMaterial> mat(0);
	bool bCenter = false;
	bool bHasMat = false;
	int count = m_dMaterialNames.Length();
	int i;
	for (i = 0; i < count; i++)
	{
		TFileName file(m_dMaterialNames[i].GetBufPtr());
		if (!IEngine()->Res()->QueryResourceExists(file, RESOURCETYPE_MATERIAL))
		{
			Warning((TWarningCategory)6, TString("Invalid resource %s is not a material", m_dMaterialNames[i].GetBufPtr()));
			continue;
		}
		bHasMat = true;
		mat = TRndMaterial::CreateFromAsset(m_dMaterialNames[i].GetBufPtr());
		m_dMaterials.Add(mat);
	}
	count = m_dCenterMaterialNames.Length();
	for (i = 0; i < count; i++)
	{
		TFileName file(m_dCenterMaterialNames[i].GetBufPtr());
		if (!IEngine()->Res()->QueryResourceExists(file, RESOURCETYPE_MATERIAL))
		{
			Warning((TWarningCategory)6, TString("Invalid resource %s is not a material", m_dCenterMaterialNames[i].GetBufPtr()));
			continue;
		}
		bCenter = true;
		mat = TRndMaterial::CreateFromAsset(m_dCenterMaterialNames[i].GetBufPtr());
		m_dCenterMaterials.Add(mat);
	}
	if (!bCenter && m_fUseCenterTexOrMat > 0.0f)
	{
		Warning((TWarningCategory)6, TString("There are no center materials for a blood spurt the distance to use the center texture will be set to 0"));
		m_fUseCenterTexOrMat = 0.0f;
	}
	m_bCreateBillboard = bHasMat;
	return true;
}

























IWoundManager::TWoundXML::TCharacterDecal::TCharacterDecal() : m_scale(10.0f), m_idsType(TIDStringLiteral("Projected")), m_destinationRect(0.0f, 0.0f, 1.0f, 1.0f) // FUNCTION: SHH 0x102c1a10 // FUNCTION: SHH360 0x823ad730
{}


void IWoundManager::TWoundXML::TCharacterDecal::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c1b10 // FUNCTION: SHH360 0x823bb9f0
{
	TBase::XML_Serialize(f);
	f.XML_ChildValueList("MeshName", m_dMeshName);
	f.XML_Attr("TextureName", m_strTextureName);
	f.XML_Attr("Type", m_idsType);
	f.XML_Attr("Scale", m_scale);
	f.XML_Element("DestinationRect", m_destinationRect, 0, "id");
}

void IWoundManager::TWoundXML::TCharacterDecal::PreCache() // FUNCTION: SHH 0x102c1bb0 // FUNCTION: SHH360 0x8239be28
{
	TBase::PreCache();
	IStandard->base.pIF->pRes->PreCache(m_strTextureName, RESOURCETYPE_TEXTURE, 0);

}
bool IWoundManager::TWoundXML::TCharacterDecal::Init() // FUNCTION: SHH 0x102c1c20 // FUNCTION: SHH360 0x823a0368
{
	if (m_bInited)
		return true;

	bool result = TBase::Init();
	m_RndTexture = TRndTexture::CreateFromAsset(*m_strTextureName);
	if (!m_RndTexture.IsPtrValid())
	{
		Warning(WARNING_Scripting, TString("IWoundManager CharacterDecal: Failed to Create Texture %s", *m_strTextureName));
		result = false;
	}

	return result;
}







IWoundManager::TWoundXML::TDamageLocation::TDamageLocation() : m_offset(0.0f, 0.0f, 0.0f), m_radius(2.0f) // FUNCTION: SHH 0x102c1d80 // FUNCTION: SHH360 0x823a0458
{}


void IWoundManager::TWoundXML::TDamageLocation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c1de0 // FUNCTION: SHH360 0x823b88d8
{
	f.XML_Attr("BoneName", m_idsBoneName);
	f.XML_Element("Offset", m_offset, 0, "id");
	f.XML_Attr("Radius", m_radius);
}




IWoundManager::TWoundXML::TDamage::TDamage() // FUNCTION: SHH 0x102c1e40 // FUNCTION: SHH360 0x823b45c0
{}


void IWoundManager::TWoundXML::TDamage::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c1f80 // FUNCTION: SHH360 0x823bc958
{
	f.XML_Attr("Type", m_idsType);
	f.XML_Element("DamageLocation", m_damageLocation, 0, "id");
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
	f.XML_ChildValueList("SeverConstraintInstance", m_dSeverConstraintInstance);
	f.XML_ChildValueList("ReattachConstraint", m_dReattachConstraint);
	f.XML_ChildValueList("SoundInstance", m_dSoundInstance);
	f.XML_ChildValueList("FXInstance", m_dFXInstance);
	f.XML_ChildValueList("WorldDecalInstance", m_dWorldDecalInstance);
	f.XML_ChildValueList("ChunkInstance", m_dChunkInstance);
	f.XML_ChildValueList("BillboardInstance", m_dBillboardInstance);
	f.XML_ChildValueList("CharacterDecalInstance", m_dCharacterDecalInstance);
	f.XML_ChildValueList("SpawnGroupInstance", m_dSpawnGroupInstance);
	f.XML_ChildValueList("KillGroupInstance", m_dKillGroupInstance);
	f.XML_ElementList("Damage", m_dDamage, INT_MAX);
}

void IWoundManager::TWoundXML::TDamage::PreCache() // FUNCTION: SHH 0x102c20f0 // FUNCTION: SHH360 0x823c9d88
{
	for (unsigned int i = 0, max = m_dChunkInstance.Length(); i < max; i++)
	{
		if (!m_dChunkInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TChunk* pChunk = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindChunk(m_dChunkInstance[i]);
			if (pChunk)
				pChunk->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dSpawnGroupInstance.Length(); i < max; i++)
	{
		if (!m_dSpawnGroupInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TSpawnGroup* pSpawnGroup = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSpawnGroup(m_dSpawnGroupInstance[i]);
			if (pSpawnGroup)
				pSpawnGroup->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dFXInstance.Length(); i < max; i++)
	{
		if (!m_dFXInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TFX* pFX = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindFX(m_dFXInstance[i]);
			if (pFX)
				pFX->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dBillboardInstance.Length(); i < max; i++)
	{
		if (!m_dBillboardInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TBillboard* pBillboard = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindBillboard(m_dBillboardInstance[i]);
			if (pBillboard)
				pBillboard->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dCharacterDecalInstance.Length(); i < max; i++)
	{
		if (!m_dCharacterDecalInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TCharacterDecal* pCharacterDecal = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindCharacterDecal(m_dCharacterDecalInstance[i]);
			if (pCharacterDecal)
				pCharacterDecal->PreCache();
		}
	}


	for (unsigned int i = 0, max = m_dDamage.Length(); i < max; i++)
		m_dDamage[i].PreCache();
}


bool IWoundManager::TWoundXML::TDamage::Init() // FUNCTION: SHH 0x102c2590 // FUNCTION: SHH360 0x823ca3a8
{
	bool ret = true;
	for (unsigned int i = 0, num = m_dSoundInstance.Length(); i < num; ++i)
	{
		if (!m_dSoundInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TSound* pSound = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSound(m_dSoundInstance[i]);
			if (!pSound)
			{
				Warning(WARNING_Scripting, TString("Could not find Sound '%s' in any Wound xml file", m_dSoundInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pSound->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("SoundInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dFXInstance.Length(); i < num; ++i)
	{
		if (!m_dFXInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TFX* pFX = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindFX(m_dFXInstance[i]);
			if (!pFX)
			{
				Warning(WARNING_Scripting, TString("Could not find FX '%s' in any Wound xml file", m_dFXInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pFX->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("FXInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dChunkInstance.Length(); i < num; ++i)
	{
		if (!m_dChunkInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TChunk* pChunk = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindChunk(m_dChunkInstance[i]);
			if (!pChunk)
			{
				Warning(WARNING_Scripting, TString("Could not find Chunk '%s' in any Wound xml file", m_dChunkInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pChunk->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("ChunkInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dBillboardInstance.Length(); i < num; ++i)
	{
		if (!m_dBillboardInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TBillboard* pBillboard = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindBillboard(m_dBillboardInstance[i]);
			if (!pBillboard)
			{
				Warning(WARNING_Scripting, TString("Could not find Billboard '%s' in any Wound xml file", m_dBillboardInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pBillboard->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("BillboardInstance is empty in a Wound xml file"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dCharacterDecalInstance.Length(); i < num; ++i)
	{
		if (!m_dCharacterDecalInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TCharacterDecal* pDecal = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindCharacterDecal(m_dCharacterDecalInstance[i]);
			if (!pDecal)
			{
				Warning(WARNING_Scripting, TString("Could not find Character Decal '%s' in any Wound System xml", m_dCharacterDecalInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pDecal->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("Character Decal Instance is empty in a Wound System xml"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dSpawnGroupInstance.Length(); i < num; ++i)
	{
		if (!m_dSpawnGroupInstance[i].IsEmpty())
		{
			IWoundManager::TWoundXML::TSpawnGroup* pSpawnGroup = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSpawnGroup(m_dSpawnGroupInstance[i]);
			if (!pSpawnGroup)
			{
				Warning(WARNING_Scripting, TString("Could not find Spawn Group '%s' in any Wound System xml", m_dSpawnGroupInstance[i].ToCharPtr()));
				ret = false;
			}
			else if (!pSpawnGroup->Init())
				ret = false;
		}
		else
		{
			Warning(WARNING_Scripting, TString("SpawnGroup Instance is empty in a Wound System xml"));
			ret = false;
		}
	}
	for (unsigned int i = 0, num = m_dDamage.Length(); i < num; ++i)
	{
		if (!m_dDamage[i].Init())
			ret = false;
	}
	return ret;
}




































IWoundManager::TWoundXML::TMeshPart::TMeshPart() // FUNCTION: SHH 0x102c3600 // FUNCTION: SHH360 0x823b4830
{}


void IWoundManager::TWoundXML::TMeshPart::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c3650 // FUNCTION: SHH360 0x823c3290
{
	f.XML_Attr("MeshName", m_idsMeshName);
	if (f.XML_IsReading() && m_idsMeshName.IsEmpty())
		m_idsMeshName = TIDStringLiteral("Any");

	f.XML_ElementList("Damage", m_dDamage, INT_MAX);
}
void IWoundManager::TWoundXML::TMeshPart::PreCache() // FUNCTION: SHH 0x102c3780 // FUNCTION: SHH360 0x823cb2a8
{
	for (unsigned int i = 0, damageCount = m_dDamage.Length(); i < damageCount; ++i)
		m_dDamage.At(i).PreCache();
}

bool IWoundManager::TWoundXML::TMeshPart::Init() // FUNCTION: SHH 0x102c37d0 // FUNCTION: SHH360 0x823cb358
{
	bool bResult = true;
	for (unsigned int i = 0, damageCount = m_dDamage.Length(); i < damageCount; ++i)
	{
		if (!m_dDamage[i].Init())
			bResult = false;
	}
	return bResult;
}





IWoundManager::TWoundXML::TDamagablePart::TDamagablePart() : m_hitLocation(0) // FUNCTION: SHH 0x102c3840 // FUNCTION: SHH360 0x823b9b28
{}


void IWoundManager::TWoundXML::TDamagablePart::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c38a0 // FUNCTION: SHH360 0x823c4290
{
	f.XML_ChildValueList("HitLocation", dHitLocation);
	if (f.XML_IsReading())
	{
		for (unsigned int i = 0, nHitLocations = dHitLocation.Length(); i < nHitLocations; ++i)
			m_hitLocation |= THitLocations::NameToFlag(dHitLocation[i]);
	}
	f.XML_ElementList("MeshPart", m_dMeshPart, INT_MAX);
}





void IWoundManager::TWoundXML::TDamagablePart::PreCache() // FUNCTION: SHH 0x102c3980 // FUNCTION: SHH360 0x823cb420
{
	for (unsigned int i = 0, nMeshParts = m_dMeshPart.Length(); i < nMeshParts; ++i)
		m_dMeshPart.At(i).PreCache();
}

bool IWoundManager::TWoundXML::TDamagablePart::Init() // FUNCTION: SHH 0x102c39d0 // FUNCTION: SHH360 0x823cb4d0
{
	bool bResult = true;
	for (unsigned int i = 0, nMeshParts = m_dMeshPart.Length(); i < nMeshParts; ++i)
	{
		if (!m_dMeshPart[i].Init())
			bResult = false;
	}
	return bResult;
}




IWoundManager::TWoundXML::TCharacter::TRenderTarget::TRenderTarget() // FUNCTION: SHH 0x102c3a40 // FUNCTION: SHH360 0x823ad998
{}


void IWoundManager::TWoundXML::TCharacter::TRenderTarget::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c3a90 // FUNCTION: SHH360 0x823b48a0
{
	f.XML_ChildValueList("MeshName", m_dMeshName);
	f.XML_Attr("Format", format);
	if (f.XML_IsReading())
	{
		m_renderTargetFormat = TRndDynamicTexture::GetFormatFromString(format.GetBufPtr());
	}
}






IWoundManager::TWoundXML::TCharacter::TCharacter() // FUNCTION: SHH 0x102c3b10 // FUNCTION: SHH360 0x823c0298
{}


void IWoundManager::TWoundXML::TCharacter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c3b70 // FUNCTION: SHH360 0x823c5260
{
	f.XML_Attr("Name", m_strName);
	f.XML_ElementList("DamagablePart", m_dDamagablePart, INT_MAX);
	f.XML_ElementList("RenderTarget", m_dRenderTarget, INT_MAX);
}

void IWoundManager::TWoundXML::TCharacter::PreCache() // FUNCTION: SHH 0x102c3be0 // FUNCTION: SHH360 0x823cb598
{
	for (unsigned int i = 0, nDamagableParts = m_dDamagablePart.Length(); i < nDamagableParts; ++i)
		m_dDamagablePart.At(i).PreCache();
}

bool IWoundManager::TWoundXML::TCharacter::Init() // FUNCTION: SHH 0x102c3c30 // FUNCTION: SHH360 0x823cb648
{
	bool bResult = true;
	for (unsigned int i = 0, nDamagableParts = m_dDamagablePart.Length(); i < nDamagableParts; ++i)
	{
		if (!m_dDamagablePart[i].Init())
			bResult = false;
	}
	return bResult;
}





IWoundManager::TWoundXML::TWoundXML() : m_bLoaded(false) // FUNCTION: SHH 0x102c3ca0 // FUNCTION: SHH360 0x823c2768
{}


void IWoundManager::TWoundXML::Reset() // FUNCTION: SHH 0x102c3d90 // FUNCTION: SHH360 0x823c2968
{
	m_bLoaded = false;
	m_dWorldDecal.Reset();
	m_dSound.Reset();
	m_dFX.Reset();
	m_dSeverConstraint.Reset();
	m_dChunk.Reset();
	m_dBillboard.Reset();
	m_dCharacterDecal.Reset();
	m_dSpawnGroup.Reset();
	m_dKillGroup.Reset();
	m_dCharacter.Reset();
}

bool IWoundManager::TWoundXML::Load() // FUNCTION: SHH 0x102c3e50 // FUNCTION: SHH360 0x823c75e8
{
	m_bLoaded = true;
	bool bForceGen = false;
	TFileName PathFilename("gameinfo\\woundmanager\\*.*");
	TFileName fileName("gameinfo\\WoundSystem.xml");
	TFileName finalFile("gameinfo\\FinalWounds.xmb");
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		bForceGen = IStandard->base.pIF->pStaticParams->forceGenBinaryXML;
		if (!bForceGen && IStandard->base.pIF->pStaticParams->genBinaryXML)
		{
			unsigned int binTime = 0;
			if (const TStdFileHandle* pFinalFile = StdFile::Open(ReadAccess, finalFile.GetFullFilePath(), false))
			{
				binTime = StdFile::TimeAndDate(pFinalFile);
				StdFile::Close(pFinalFile);
			}
			unsigned int fileTime = 0;
			if (const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fileName.GetFullFilePath(), false))
			{
				fileTime = StdFile::TimeAndDate(fileHandle);
				if (fileTime > binTime)
					bForceGen = true;
				StdFile::Close(fileHandle);
			}


			if (!bForceGen)
			{
				TArray<TFileName> dSearch;
				if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
				{
					for (int i = 0; !bForceGen && i < dSearch.Length(); i++)
					{
						const TStdFileHandle* pSearchFile = StdFile::Open(ReadAccess, dSearch[i].GetFullFilePath(), false);
						if (pSearchFile)
						{
							fileTime = StdFile::TimeAndDate(pSearchFile);
							if (fileTime > binTime)
								bForceGen = true;
							StdFile::Close(pSearchFile);
						}
					}
				}
			}
		}
		if (!bForceGen && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
		{
			if (!TXMLDataLoader::XML_Deserialize("WoundSystem", *this, finalFile, true))
			{
				Warning((TWarningCategory)7, TString("WoundSystem: Parse failed for %s file", finalFile));
			}
			return true;
		}
	}
	if (!TXMLDataLoader::XML_Deserialize("WoundSystem", *this, fileName, false))
	{
		Warning((TWarningCategory)7, TString("WoundManager Parse failed for %s file", "WoundSystem.xml"));
		return false;
	}
	TArray<TFileName> dSearch;
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
	{
		for (int i = 0; i < dSearch.Length(); i++)
		{
			if (!TXMLDataLoader::XML_Deserialize("WoundSystem", *this, dSearch[i], false))
			{
				Warning((TWarningCategory)7, TString("WoundManager Parse failed for %s file", dSearch[i]));
				return false;
			}
		}
	}
	if (bForceGen)
	{
		TXMLDataLoader::XML_SerializeBinary(*this, finalFile);
	}
	return true;
}


















void IWoundManager::TWoundXML::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102c4580 // FUNCTION: SHH360 0x823c60c8
{
	f.XML_ElementList("WorldDecal", m_dWorldDecal, INT_MAX);
	f.XML_ElementList("Sound", m_dSound, INT_MAX);
	f.XML_ElementList("FX", m_dFX, INT_MAX);
	f.XML_ElementList("SeverConstraint", m_dSeverConstraint, INT_MAX);
	f.XML_ElementList("Chunk", m_dChunk, INT_MAX);
	f.XML_ElementList("Billboard", m_dBillboard, INT_MAX);
	f.XML_ElementList("CharacterDecal", m_dCharacterDecal, INT_MAX);
	f.XML_ElementList("SpawnGroup", m_dSpawnGroup, INT_MAX);
	f.XML_ElementList("KillGroup", m_dKillGroup, INT_MAX);
	f.XML_ElementList("Character", m_dCharacter, INT_MAX);
}










IWoundManager::TInstance::TInstance() : m_charID(0), m_pBase(0), m_matWorldImpact(true), m_matBoneLocal(true), m_boneIndex(0), m_velocity(0.0f) // FUNCTION: SHH 0x102c46a0 // FUNCTION: SHH360 0x823a04a8
{}


IWoundManager::TInstance::~TInstance() // FUNCTION: SHH 0x102c4760 // FUNCTION: SHH360 0x823a06a8
{
	Kill();
}

bool IWoundManager::TInstance::Init(ICharacter* pChar, TWoundXML::TBase* pBase, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102c47c0 // STUB: SHH360 0x823a06c0 // The prototype inlines the offset matrix comparison.
{
	if (!pChar || !pBase)
		return false;
	m_charID = pChar->GetID();

	m_pBase = pBase;

	m_velocity = m_pBase->m_startVelocity;

	m_boneIndex = boneIndex;

	m_matWorldImpact = matWorldImpact;


	TMatrix4 matBone;
	TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), boneIndex, matBone);


	if (!pBase->m_initalOrientation.IsEmpty())
	{
		TVector pos = m_matWorldImpact.rl;

		if (pBase->m_initalOrientation == TIDStringLiteral("Bone"))
			m_matWorldImpact = matBone;
		else if (pBase->m_initalOrientation == TIDStringLiteral("World"))
			m_matWorldImpact = TMatrix4::IDENTITY;
		else if (pBase->m_initalOrientation == TIDStringLiteral("Character"))
			m_matWorldImpact = pChar->Mtx_GetWorld();
		else
		{
			if (pBase->m_initalOrientation == TIDStringLiteral("TowardCharacterBase"))

				m_matWorldImpact.rz = pChar->Mtx_GetPosition() - m_matWorldImpact.rl;

			else if (pBase->m_initalOrientation == TIDStringLiteral("AwayFromCharacterBase"))

				m_matWorldImpact.rz = m_matWorldImpact.rl - pChar->Mtx_GetWorld().rl;

			else if (pBase->m_initalOrientation == TIDStringLiteral("TowardHitBone"))

				m_matWorldImpact.rz = matBone.rl - m_matWorldImpact.rl;

			else if (pBase->m_initalOrientation == TIDStringLiteral("AwayFromHitBone"))

				m_matWorldImpact.rz = m_matWorldImpact.rl - matBone.rl;

			else if (pBase->m_initalOrientation == TIDStringLiteral("TowardCharacter"))
			{
				m_matWorldImpact.rz = pChar->Mtx_GetPosition() - m_matWorldImpact.rl;
				m_matWorldImpact.rz.y = 0.0f;
			}
			else if (pBase->m_initalOrientation == TIDStringLiteral("AwayFromCharacter"))
			{
				m_matWorldImpact.rz = m_matWorldImpact.rl - pChar->Mtx_GetPosition();
				m_matWorldImpact.rz.y = 0.0f;
			}
			else if (pBase->m_initalOrientation == TIDStringLiteral("TowardPlayerBase"))

				m_matWorldImpact.rz = TGO::GetPlayer()->Mtx_GetPosition() - m_matWorldImpact.rl;

			else if (pBase->m_initalOrientation == TIDStringLiteral("AwayFromPlayerBase"))

				m_matWorldImpact.rz = m_matWorldImpact.rl - TGO::GetPlayer()->Mtx_GetWorld().rl;

			else if (pBase->m_initalOrientation == TIDStringLiteral("TowardPlayer"))
			{
				m_matWorldImpact.rz = TGO::GetPlayer()->Mtx_GetWorld().rl - m_matWorldImpact.rl;
				m_matWorldImpact.rz.y = 0.0f;
			}
			else if (pBase->m_initalOrientation == TIDStringLiteral("AwayFromPlayer"))
			{
				m_matWorldImpact.rz = m_matWorldImpact.rl - TGO::GetPlayer()->Mtx_GetPosition();
				m_matWorldImpact.rz.y = 0.0f;
			}
			else if (pBase->m_initalOrientation == TIDStringLiteral("Up"))

				m_matWorldImpact.rz = TVector::UNITY;

			else if (pBase->m_initalOrientation == TIDStringLiteral("Down"))

				m_matWorldImpact.rz = TVector::NEG_UNITY;


			if (m_matWorldImpact.rz.IsZero())
				m_matWorldImpact.rz = TVector::UNITZ;
			else
				m_matWorldImpact.rz.Normalize();

			m_matWorldImpact.rx = TVector::UNITY % m_matWorldImpact.rz;

			if (m_matWorldImpact.rx.IsZero())
				m_matWorldImpact.rx = TVector::UNITX;
			else
				m_matWorldImpact.rx.Normalize();

			m_matWorldImpact.ry = m_matWorldImpact.rz % m_matWorldImpact.rx;
			if (m_matWorldImpact.ry.IsZero())
				m_matWorldImpact.ry = TVector::UNITY;
		}

		m_matWorldImpact.rl = pos;
	}


	if (!pBase->m_overrideDirection.IsZero())
	{
		if (pBase->m_relativeTo == TIDStringLiteral("Bone"))


		{
			TVector BoneRelDir;
			Matrix3TransformList(&BoneRelDir, matBone.Get_Matrix3(), &pBase->m_overrideDirection, 1, sizeof(TVector));
			m_matWorldImpact.rz = BoneRelDir;
		}
		else if (pBase->m_relativeTo == TIDStringLiteral("World"))

			m_matWorldImpact.rz = pBase->m_overrideDirection;

		else if (pBase->m_relativeTo == TIDStringLiteral("Character"))
		{
			TMatrix4 CharMat(pChar->Mtx_GetWorld());
			TVector CharRelDir;
			Matrix3TransformList(&CharRelDir, CharMat.Get_Matrix3(), &pBase->m_overrideDirection, 1, sizeof(TVector));

			m_matWorldImpact.rz = CharRelDir;
		}
		m_matWorldImpact.rx = TVector::UNITY % m_matWorldImpact.rz;
		if (m_matWorldImpact.rx.IsZero())
			m_matWorldImpact.rx = TVector::UNITX;
		else
			m_matWorldImpact.rx.Normalize();
		m_matWorldImpact.ry = m_matWorldImpact.rz % m_matWorldImpact.rx;

		if (m_matWorldImpact.ry.IsZero())
			m_matWorldImpact.ry = TVector::UNITY;

	}

	if (m_pBase->m_offset != TMatrix4::IDENTITY)
		m_matWorldImpact = m_pBase->m_offset * m_matWorldImpact;


	if (pBase->m_overrideDistanceFromCapsuleCenter >= 0.0)
	{
		TVector start = matBone.rl + matBone.ry * 20.0f;
		TVector end = matBone.rl - matBone.ry * 20.0f;
		TVector pos = ClosestPointOnLineToPosition(start, end, matWorldImpact.rl);
		TVector dir = matWorldImpact.rl - pos;
		dir.Normalize();
		m_matWorldImpact.rl = pos + dir * pBase->m_overrideDistanceFromCapsuleCenter;
		TVector toBone = matBone.rl - m_matWorldImpact.rl;
		for (unsigned int i = 0; i < 4 && toBone.LengthSquared() > 100.0; ++i)
		{


			float len = toBone.Normalize();
			toBone = toBone * (len * GCORE_REAL(0.5));
			m_matWorldImpact.rl += toBone;
			toBone = matBone.rl - m_matWorldImpact.rl;

		}

	}


	TMatrix4 matInvBone;
	Matrix4Inverse(&matInvBone, &matBone);
	Matrix4Mul(&m_matBoneLocal, &m_matWorldImpact, &matInvBone);
	return true;
}


void IWoundManager::TInstance::Kill() // FUNCTION: SHH 0x102c7350 // FUNCTION: SHH360 0x8239be80
{
	m_charID = 0;
}

void IWoundManager::TInstance::PreTick() // FUNCTION: SHH 0x102c7370 // FUNCTION: SHH360 0x8239be90
{
}


void IWoundManager::TInstance::Tick(float elapsed) // FUNCTION: SHH 0x102c7380 // FUNCTION: SHH360 0x823a4798
{
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(m_charID, false));
	if (!pChar || !pChar->m_pMesh->GetSkelInst())
	{
		Kill();
		return;
	}

	TMatrix4 matBone;
	TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), m_boneIndex, matBone);

	if (m_pBase->m_bConstantOverrideDirection && !m_pBase->m_overrideDirection.IsZero())
	{
		if (m_pBase->m_relativeTo == TIDStringLiteral("Character"))
		{
			TMatrix4 CharMat(pChar->Mtx_GetWorld());
			TVector CharRelDir;
			Matrix3Transform(&CharRelDir, CharMat.Get_Matrix3(), &m_pBase->m_overrideDirection, 1, sizeof(TVector));
			m_matWorldImpact.rz = CharRelDir;
			m_matWorldImpact.rx = TVector::UNITY % CharRelDir;
		}
		else if (m_pBase->m_relativeTo == TIDStringLiteral("Bone"))
		{
			TVector BoneRelDir;
			Matrix3Transform(&BoneRelDir, matBone.Get_Matrix3(), &m_pBase->m_overrideDirection, 1, sizeof(TVector));
			m_matWorldImpact.rz = BoneRelDir;
			m_matWorldImpact.rx = TVector::UNITY % BoneRelDir;
		}
		else
		{
			m_matWorldImpact.rz = m_pBase->m_overrideDirection;
			m_matWorldImpact.rx = TVector::UNITY % m_pBase->m_overrideDirection;
		}

		if (m_matWorldImpact.rx.IsZero())
			m_matWorldImpact.rx = TVector::UNITX;
		else
			m_matWorldImpact.rx.Normalize();

		m_matWorldImpact.ry = m_matWorldImpact.rz % m_matWorldImpact.rx;
		if (m_matWorldImpact.ry.IsZero())
			m_matWorldImpact.ry = TVector::UNITY;
	}

	if (!m_pBase->m_bDontUpdateRelative)
	{
		Matrix4Mul(&m_matWorldImpact, &m_matBoneLocal, &matBone);
	}
	else
	{
		m_velocity += m_pBase->m_acceleration * elapsed;
		m_matWorldImpact.rl += m_matWorldImpact.rz * m_velocity;
	}

	if (IStandard->base.pIF->pDynamicParams->woundmanager)
	{
		TVector start = matBone.rl + matBone.ry * 20.0f;
		TVector end = matBone.rl - matBone.ry * 20.0f;
		TVector pos = ClosestPointOnLineToPosition(start, end, m_matWorldImpact.rl);
#ifdef _XBOX
		TRnd3DPrim::RealLine(pos, m_matWorldImpact.rl, TRGBA::White(), false, -1);
		TRnd3DPrim::RealLine(start, end, TRGBA::White(), false, -1);
#else
		TRnd3DPrim::RealLine(pos, m_matWorldImpact.rl, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, -1);
		TRnd3DPrim::RealLine(start, end, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, -1);
#endif
		TRnd3DPrim::Matrix(m_matWorldImpact, 5.0f, 0.1f);
		TRndFont::DebugText3D(TRndCamera::GetCurrent(), m_pBase->m_idsName.ToCharPtr(), m_matWorldImpact.rl, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));

	}
}


IWoundManager::TChunkInstance::TChunkInstance() : m_bChunked(false), m_pXMLChunk(0), m_lastBoneWorldMatrix(true), m_overrideBoneIndex(0) // FUNCTION: SHH 0x102c7fa0 // FUNCTION: SHH360 0x823ab0e8
{}


IWoundManager::TChunkInstance::~TChunkInstance() // FUNCTION: SHH 0x102c8040 // FUNCTION: SHH360 0x823ab320
{
	Kill();
}

bool IWoundManager::TChunkInstance::Init(ICharacter* pChar, TIDString idsChunkName, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102c80b0 // FUNCTION: SHH360 0x823cb710
{
	m_pXMLChunk = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindChunk(idsChunkName);
	if (!m_pXMLChunk)
	{
		Kill();
		return false;
	}

	if (!TInstance::Init(pChar, m_pXMLChunk, matWorldImpact, boneIndex))
	{
		Kill();
		return false;
	}

	if (!m_pXMLChunk->m_idsBoneName.IsEmpty())
	{
		pChar->GetBoneIndex(m_pXMLChunk->m_idsBoneName, m_overrideBoneIndex);
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), m_overrideBoneIndex, m_lastBoneWorldMatrix);
	}
	else
	{
		TMatrix4 BoneMatrix;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), m_boneIndex, BoneMatrix);
		Matrix4Mul(&m_lastBoneWorldMatrix, &m_matBoneLocal, &BoneMatrix);
	}

	return true;
}

void IWoundManager::TChunkInstance::Tick(float elapsed) // FUNCTION: SHH 0x102c82c0 // FUNCTION: SHH360 0x823aedc0
{
	TInstance::Tick(elapsed);

	if (!m_bChunked && elapsed > 0.0)
	{
		m_bChunked = true;

		ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(m_charID));
		if (!pChar)
		{
			Kill();
			return;
		}

		TMatrix4 BoneMatrix(m_matWorldImpact);
		if (m_overrideBoneIndex != 0)
		{
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), m_overrideBoneIndex, BoneMatrix);
		}

		TVector BoneLinearVelocity = TVector::ZERO;
		if (m_pXMLChunk->m_bUseBoneLinearVelocity)
		{
			BoneLinearVelocity = BoneMatrix.rl - m_lastBoneWorldMatrix.rl;
			BoneLinearVelocity /= elapsed;
		}

		for (unsigned int i = 0, num = m_pXMLChunk->m_chunkDef.m_template.GetNumMeshes(); i < num; ++i)
		{
			int MeshIndex = m_pXMLChunk->m_subMeshIndex;
			if (m_pXMLChunk->m_idsChunkType == TIDStringLiteral("RandomSubMeshIndex"))
			{
				if (MeshIndex)
					MeshIndex = TGO::RandInt(MeshIndex);
				else
					MeshIndex = TGO::RandInt(num);
				i = num;
			}
			else if (m_pXMLChunk->m_idsChunkType == TIDStringLiteral("AllSubMeshs"))
			{
				MeshIndex = i;
			}
			else if (m_pXMLChunk->m_idsChunkType == TIDStringLiteral("SpecificSubMeshIndex"))
			{
				i = num;
			}

			TMatrix4 mat(pChar->Mtx_GetWorld());
			mat.rl.Set(0.0f, 0.0f, 0.0f);
			TVector LinearVelocity;
			Matrix3Transform(&LinearVelocity, mat.Get_Matrix3(), &m_pXMLChunk->m_linearVelocity, 1, sizeof(TVector));
			LinearVelocity += BoneLinearVelocity;
			LinearVelocity += (-m_matWorldImpact.rz) * m_pXMLChunk->m_impactForce;

			if (m_pXMLChunk->m_randomVelocityHorizontal != 0.0 ||
				m_pXMLChunk->m_randomVelocityHorizontalDeviation != 0.0 ||
				m_pXMLChunk->m_randomVelocityVerticalBias != 0.0)
			{
				TVector vRandom;
				vRandom.x = 1.0f - TGO::Rand(2.0f);
				vRandom.z = 1.0f - TGO::Rand(2.0f);
				vRandom.y = TGO::Rand(m_pXMLChunk->m_randomVelocityVerticalBias);
				vRandom.Normalize();
				vRandom *= m_pXMLChunk->m_randomVelocityHorizontal + (m_pXMLChunk->m_randomVelocityHorizontalDeviation - TGO::Rand(m_pXMLChunk->m_randomVelocityHorizontalDeviation) * 2.0f);
				LinearVelocity += vRandom;
			}

			if (pChar)
				IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(pChar));

			ChunkSystem::TSpawningChunk chunk = ChunkSystem::IChunkSystemManager::Instance()->ChunkSpawnBegin();
			ChunkSystem::TChunk* pChunk = chunk.Inst();
			m_pXMLChunk->m_chunkDef.m_template.SetupChunk(pChunk, MeshIndex, NULL);
			pChunk->m_props = m_pXMLChunk->m_chunkDef.m_physicsProps;
			pChunk->m_commonProps = &m_pXMLChunk->m_chunkDef.m_sharedPhysicsProps;
			pChunk->m_owner = static_cast<IObject*>(IWoundManager::GetSingleton());
			pChunk->EnableTimer(true);
			pChunk->m_position = BoneMatrix.rl;
			pChunk->m_orientation.Set(BoneMatrix);
			pChunk->m_velocity += LinearVelocity;
			ChunkSystem::IChunkSystemManager::Instance()->ChunkSpawnEnd(chunk);
			m_dpChunk.Add(pChunk);

			if (pChar)
				IStandard->base.pIF->pRes->EndStreamGroup();
		}
	}
	else if (m_bChunked)
	{
		bool bDone = true;
		const TArray<ChunkSystem::TChunk*>& dActiveChunk = ChunkSystem::IChunkSystemManager::Instance()->GetActiveChunkList();
		for (unsigned int i = 0, num = m_dpChunk.Length(); i < num; ++i)
		{
			if (dActiveChunk.Contains(m_dpChunk[i]))
				bDone = false;
		}

		if (bDone)
			Kill();
	}
}




void IWoundManager::TChunkInstance::Kill() // FUNCTION: SHH 0x102c9030 // FUNCTION: SHH360 0x823a4e70
{
	const TArray<ChunkSystem::TChunk *>& dActiveChunks = ChunkSystem::IChunkSystemManager::Instance()->GetActiveChunkList();

	for (unsigned int i = 0, chunkCount = m_dpChunk.Length(); i < chunkCount; i++)
		if (dActiveChunks.Contains(m_dpChunk[i]))
			m_dpChunk[i]->Kill();

	TInstance::Kill();
}









IWoundManager::TSeverConstraintInstance::TSeverConstraintInstance() : m_pXMLSeverConstraint(0), m_lastBoneWorldMatrix(true), m_linearVelocity(0.0f, 0.0f, 0.0f), m_overrideBoneIndex(0) // FUNCTION: SHH 0x102c90f0 // FUNCTION: SHH360 0x823a1a18
{}


bool IWoundManager::TSeverConstraintInstance::Init(ICharacter* pChar, TIDString idsSeverConstraintName, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102c91b0 // FUNCTION: SHH360 0x823cb8c0
{
	m_pXMLSeverConstraint = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSeverConstraint(idsSeverConstraintName);
	if (!m_pXMLSeverConstraint)
	{
		Kill();
		return false;
	}

	if (!TInstance::Init(pChar, m_pXMLSeverConstraint, matWorldImpact, boneIndex))
	{
		Kill();
		return false;
	}

	if (!m_pXMLSeverConstraint->m_strBoneName.IsEmpty())
	{
		pChar->GetBoneIndex(TIDString(m_pXMLSeverConstraint->m_strBoneName), m_overrideBoneIndex);
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), m_overrideBoneIndex, m_lastBoneWorldMatrix);
	}
	else
	{
		TMatrix4 BoneMatrix;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), m_boneIndex, BoneMatrix);
		Matrix4Mul(&m_lastBoneWorldMatrix, &m_matBoneLocal, &BoneMatrix);
	}

	return true;
}

void IWoundManager::TSeverConstraintInstance::Tick(float elapsed) // FUNCTION: SHH 0x102c9420 // FUNCTION: SHH360 0x823a4fd8
{
	TInstance::Tick(elapsed);
	Kill();
}




















































































































IWoundManager::TLimitedLifeInstance::TLimitedLifeInstance() : m_delayTime(0.0f), m_fadeInTime(0.0f), m_lifeTime(0.0f), m_delayLifeTime(0.0f), m_fadeOutTime(0.0f), m_delayTimer(0.0f), m_lifeTimer(0.0f), m_delayLifeTimer(0.0f), m_fadeInTimer(0.0f), m_fadeOutTimer(0.0f) // FUNCTION: SHH 0x102c9450 // FUNCTION: SHH360 0x823a1c10
{}


bool IWoundManager::TLimitedLifeInstance::Init(ICharacter* pChar, IWoundManager::TWoundXML::TLimitedLife* pLimitedLife, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102c9530 // FUNCTION: SHH360 0x823a1e30
{
	if (!pLimitedLife)
	{
		Kill();
		return false;
	}

	if (!TInstance::Init(pChar, pLimitedLife, matWorldImpact, boneIndex))
	{
		Kill();
		return false;
	}

	m_delayTime = pLimitedLife->m_delayTime + (pLimitedLife->m_delayTimeVariance - TGO::Rand(pLimitedLife->m_delayTimeVariance) * 2.0f);
	if (m_delayTime < 0.0)
		m_delayTime = pLimitedLife->m_delayTime;
	m_delayTimer = m_delayTime;

	m_fadeInTime = pLimitedLife->m_fadeInTime + (pLimitedLife->m_fadeInTimeVariance - TGO::Rand(pLimitedLife->m_fadeInTimeVariance) * 2.0f);
	if (m_fadeInTime < 0.0)
		m_fadeInTime = pLimitedLife->m_fadeInTime;
	m_fadeInTimer = m_fadeInTime;

	m_lifeTime = pLimitedLife->m_lifeTime + (pLimitedLife->m_lifeTimeVariance - TGO::Rand(pLimitedLife->m_lifeTimeVariance) * 2.0f);
	if (m_lifeTime < 0.0)
		m_lifeTime = pLimitedLife->m_lifeTime;
	m_lifeTimer = m_lifeTime;

	m_delayLifeTime = pLimitedLife->m_delayLifeTime + (pLimitedLife->m_delayLifeTimeVariance - TGO::Rand(pLimitedLife->m_delayLifeTimeVariance) * 2.0f);
	if (m_delayLifeTime < 0.0)
		m_delayLifeTime = pLimitedLife->m_delayLifeTime;
	m_delayLifeTimer = m_delayLifeTime;

	m_fadeOutTime = pLimitedLife->m_fadeOutTime + (pLimitedLife->m_fadeOutTimeVariance - TGO::Rand(pLimitedLife->m_fadeOutTimeVariance) * 2.0f);
	if (m_fadeOutTime < 0.0)
		m_fadeOutTime = pLimitedLife->m_fadeOutTime;
	m_fadeOutTimer = m_fadeOutTime;

	return true;
}

void IWoundManager::TLimitedLifeInstance::Tick(float elapsed) // FUNCTION: SHH 0x102c97c0 // FUNCTION: SHH360 0x823a5018
{
	TInstance::Tick(elapsed);

	if (m_delayTimer > 0.0)
	{
		m_delayTimer -= elapsed;
		if (m_delayTimer < 0.0)
			m_delayTimer = 0.0f;
	}
	else if (m_fadeInTimer > 0.0)
	{
		m_fadeInTimer -= elapsed;
		if (m_fadeInTimer < 0.0)
			m_fadeInTimer = 0.0f;
	}
	else if (m_lifeTimer > 0.0)
	{
		m_lifeTimer -= elapsed;
		if (m_lifeTimer < 0.0)
			m_lifeTimer = 0.0f;
	}
	else if (m_delayLifeTimer > 0.0)
	{
		m_delayLifeTimer -= elapsed;
		if (m_delayLifeTimer < 0.0)
			m_delayLifeTimer = 0.0f;
	}
	else if (m_fadeOutTimer > 0.0)
	{
		m_fadeOutTimer -= elapsed;
		if (m_fadeOutTimer < 0.0)
			m_fadeOutTimer = 0.0f;
	}
	else
		Kill();
}














IWoundManager::TSpawnGroupInstance::TSpawnGroupInstance() : m_pSpawnGroup(0), m_numRespawns(0), m_delayTime(0.0f), m_respawnTime(0.0f), m_delayTimer(0.0f), m_respawnTimer(0.0f), m_lastWorldMatrix(true), m_surfaceMaterialId(0) // FUNCTION: SHH 0x102c99f0 // FUNCTION: SHH360 0x823a1fe0
{}


bool IWoundManager::TSpawnGroupInstance::Init(ICharacter* pChar, TIDString idsSpawnGroup, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102c9ad0 // FUNCTION: SHH360 0x823cba90
{
	m_pSpawnGroup = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSpawnGroup(idsSpawnGroup);
	if (!m_pSpawnGroup)
	{
		Kill();
		return false;
	}

	if (!TInstance::Init(pChar, m_pSpawnGroup, matWorldImpact, boneIndex))
	{
		Kill();
		return false;
	}

#ifdef _XBOX
	m_delayTime = m_pSpawnGroup->m_delayTime + (m_pSpawnGroup->m_delayTimeVariance - TGO::Rand(m_pSpawnGroup->m_delayTimeVariance * 2.0f));
#else
	m_delayTime = m_pSpawnGroup->m_delayTime + (m_pSpawnGroup->m_delayTimeVariance - TGO::Rand(m_pSpawnGroup->m_delayTimeVariance * 2.0));
#endif
	if (m_delayTime < 0.0)
		m_delayTime = m_pSpawnGroup->m_delayTime;
	m_delayTimer = m_delayTime;

#ifdef _XBOX
	m_respawnTime = m_pSpawnGroup->m_respawnTime + (m_pSpawnGroup->m_respawnTimeVariance - TGO::Rand(m_pSpawnGroup->m_respawnTimeVariance * 2.0f));
#else
	m_respawnTime = m_pSpawnGroup->m_respawnTime + (m_pSpawnGroup->m_respawnTimeVariance - TGO::Rand(m_pSpawnGroup->m_respawnTimeVariance * 2.0));
#endif
	if (m_respawnTime < 0.0)
		m_respawnTime = m_pSpawnGroup->m_respawnTime;
	m_respawnTimer = m_respawnTime;

	if (m_pSpawnGroup->m_numRespawns > -1)
		m_numRespawns = m_pSpawnGroup->m_numRespawns + 1;

	m_lastWorldMatrix = m_matWorldImpact;
	return true;
}


void IWoundManager::TSpawnGroupInstance::Tick(float elapsed) // FUNCTION: SHH 0x102c9d40 // FUNCTION: SHH360 0x823a5120
{
	TInstance::Tick(elapsed);
	if (m_delayTimer > 0.0f)
	{
		m_delayTimer -= elapsed;
	}
	else if (m_pSpawnGroup->m_bDontUpdateRelative && (m_velocity != 0.0f || m_pSpawnGroup->m_acceleration != 0.0f)
		&& (m_pSpawnGroup->m_bSpawnOnCharacterImpact || m_pSpawnGroup->m_bSpawnOnWorldImpact))
	{
		TCollision col;
		unsigned int mask = 0;
		if (m_pSpawnGroup->m_bSpawnOnCharacterImpact)
			mask |= 0x60;
		if (m_pSpawnGroup->m_bSpawnOnWorldImpact)
			mask |= 0x6001c;
		if (TGO::TestCollision_LineTrace(col, m_lastWorldMatrix.rl, m_matWorldImpact.rl, 0.0f, mask, 0, 0))
		{
			m_matWorldImpact.rl = col.contactPoint;
			m_matWorldImpact.rz = col.normal;
			m_matWorldImpact.rx = TVector::UNITY % m_matWorldImpact.rz;
			m_surfaceMaterialId = col.m_surfaceMaterialId;
			if (m_matWorldImpact.rx.IsZero())
				m_matWorldImpact.rx = TVector::UNITX;
			else
				m_matWorldImpact.rx.Normalize();
			m_matWorldImpact.ry = m_matWorldImpact.rz % m_matWorldImpact.rx;
			if (m_matWorldImpact.ry.IsZero())
				m_matWorldImpact.ry = TVector::UNITY;
			SpawnGroup();
			Kill();
		}
	}
	else if (m_respawnTimer > 0.0f)
	{
		m_respawnTimer -= elapsed;
		if (m_respawnTimer < 0.0f && m_numRespawns != 0)
		{
			m_numRespawns--;
			SpawnGroup();
			m_respawnTime = m_pSpawnGroup->m_respawnTime + (m_pSpawnGroup->m_respawnTimeVariance - TGO::Rand(m_pSpawnGroup->m_respawnTimeVariance * 2.0f));
			if (m_respawnTime < 0.0f)
				m_respawnTime = m_pSpawnGroup->m_respawnTime;
			m_respawnTimer = m_respawnTime;
		}
	}
	else
	{
		Kill();
	}
	m_lastWorldMatrix = m_matWorldImpact;
}




void IWoundManager::TSpawnGroupInstance::SpawnGroup() // FUNCTION: SHH 0x102ca2d0 // FUNCTION: SHH360 0x823cbc68
{
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(m_charID));
	if (!pChar)
	{
		Kill();
		return;
	}

	unsigned int numTotal =
		m_pSpawnGroup->m_dTurnPartOff.Length() +
		m_pSpawnGroup->m_dTurnPartOn.Length() +
		m_pSpawnGroup->m_dSeverConstraintInstance.Length() +
		m_pSpawnGroup->m_dReattachConstraint.Length() +
		m_pSpawnGroup->m_dChunkInstance.Length() +
		m_pSpawnGroup->m_dWorldDecalInstance.Length() +
		m_pSpawnGroup->m_dFXInstance.Length() +
		m_pSpawnGroup->m_dSoundInstance.Length() +
		m_pSpawnGroup->m_dBillboardInstance.Length() +
		m_pSpawnGroup->m_dCharacterDecalInstance.Length() +
		m_pSpawnGroup->m_dSpawnGroupInstance.Length() +
		m_pSpawnGroup->m_dKillGroupInstance.Length();

	TArray<bool> dPicks;
	dPicks.SetLength(numTotal, false);
	for (unsigned int i = 0; i < numTotal; ++i)
		dPicks[i] = true;

	if (m_pSpawnGroup->m_numPickRandom > 0 && m_pSpawnGroup->m_numPickRandom < numTotal)
	{
		for (int i = 0, num = numTotal - m_pSpawnGroup->m_numPickRandom; i < num; ++i)
		{
			unsigned int idx = TGO::RandInt(numTotal);
			if (!dPicks[idx])
			{
				bool bFound = false;
				while (!bFound)
				{
					++idx;
					if (idx >= numTotal)
						idx = 0;
					if (dPicks[idx])
						bFound = true;
				}
			}

			dPicks[idx] = false;
		}
	}





	for (unsigned int i = 0, num = m_pSpawnGroup->m_dSeverConstraintInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TSeverConstraintInstance* pInst = new TSeverConstraintInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dSeverConstraintInstance[i], m_matWorldImpact, m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	TArray<TString> dReattach;
	for (unsigned int i = 0; i < m_pSpawnGroup->m_dReattachConstraint.Length(); ++i)
	{
		if (dPicks[--numTotal])
			dReattach.Add(m_pSpawnGroup->m_dReattachConstraint[i]);
	}
	if (dReattach.Length())
		((IWoundManager*)IWoundManager::GetSingleton())->ReattachConstraint(pChar, dReattach);

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dChunkInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TChunkInstance* pInst = new TChunkInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dChunkInstance[i], m_matWorldImpact, m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dWorldDecalInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TWoundXML::TWorldDecal* pDecal = ((IWoundManager*)IWoundManager::GetSingleton())->FindWorldDecal(m_pSpawnGroup->m_dWorldDecalInstance[i]);
			if (pDecal)
			{
				if (m_pSpawnGroup->m_bSpawnOnWorldImpact && m_pSpawnGroup->m_bNoWorldDecalTrace)
				{
					((IGameDecalManager*)IGameDecalManager::GetSingleton())->CreateDecal(pDecal->m_idsDecalTemplateName, m_matWorldImpact.rl, m_matWorldImpact.rz, m_surfaceMaterialId, NULL, TVector(0.0f, 0.0f, 0.0f));
				}
				else
				{
					TInstance inst;
					inst.Init(pChar, pDecal, m_matWorldImpact, m_boneIndex);
					((IWoundManager*)IWoundManager::GetSingleton())->SpawnWorldDecals(pDecal->m_idsDecalTemplateName, inst.m_matWorldImpact.rl, inst.m_matWorldImpact.rz, pDecal->m_numDecals, pDecal->m_spreadAngle, pDecal->m_rayLength);
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dFXInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TFXInstance* pInst = new TFXInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dFXInstance[i], m_matWorldImpact, m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dSoundInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TSoundInstance* pInst = new TSoundInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dSoundInstance[i], m_matWorldImpact, m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dBillboardInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TBillboardInstance* pInst = new TBillboardInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dBillboardInstance[i], m_matWorldImpact, m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dCharacterDecalInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TCharacterDecalInstance* pInst = new TCharacterDecalInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dCharacterDecalInstance[i], m_matWorldImpact, m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dSpawnGroupInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TSpawnGroupInstance* pInst = new TSpawnGroupInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dSpawnGroupInstance[i], m_matWorldImpact, m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	for (unsigned int i = 0, num = m_pSpawnGroup->m_dKillGroupInstance.Length(); i < num; ++i)
	{
		if (dPicks[--numTotal])
		{
			TKillGroupInstance* pInst = new TKillGroupInstance;
			if (pInst)
			{
				pInst->Init(pChar, m_pSpawnGroup->m_dKillGroupInstance[i], m_boneIndex);
				((IWoundManager*)IWoundManager::GetSingleton())->m_dpInstance.Add(pInst);
			}
		}
	}

	TArray<TIDString> dTurnOffPart;
	for (unsigned int i = 0; i < m_pSpawnGroup->m_dTurnPartOff.Length(); ++i)
	{
		if (dPicks[--numTotal])
			dTurnOffPart.Add(m_pSpawnGroup->m_dTurnPartOff[i]);
	}
	if (dTurnOffPart.Length())
		((IWoundManager*)IWoundManager::GetSingleton())->EnableParts(pChar, dTurnOffPart, false);

	TArray<TIDString> dTurnOnPart;
	for (unsigned int i = 0; i < m_pSpawnGroup->m_dTurnPartOn.Length(); ++i)
	{
		if (dPicks[--numTotal])
			dTurnOnPart.Add(m_pSpawnGroup->m_dTurnPartOn[i]);
	}
	if (dTurnOnPart.Length())
		((IWoundManager*)IWoundManager::GetSingleton())->EnableParts(pChar, dTurnOnPart, true);
}














IWoundManager::TKillGroupInstance::TKillGroupInstance() : m_pKillGroup(0), m_numRekills(0), m_delayTime(0.0f), m_rekillTime(0.0f), m_delayTimer(0.0f), m_rekillTimer(0.0f) // FUNCTION: SHH 0x102cbaf0 // FUNCTION: SHH360 0x823a21e0
{}


bool IWoundManager::TKillGroupInstance::Init(ICharacter* pChar, TIDString idsKillGroup, short boneIndex) // FUNCTION: SHH 0x102cbb80 // FUNCTION: SHH360 0x823cd2c8
{
	m_pKillGroup = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindKillGroup(idsKillGroup);
	if (!m_pKillGroup)
	{
		Kill();
		return false;
	}

	TMatrix4 matIdentity(true);
	if (!TInstance::Init(pChar, m_pKillGroup, matIdentity, boneIndex))
	{
		Kill();
		return false;
	}

#ifdef _XBOX
	m_delayTime = m_pKillGroup->m_delayTime + (m_pKillGroup->m_delayTimeVariance - TGO::Rand(m_pKillGroup->m_delayTimeVariance * 2.0f));
#else
	m_delayTime = m_pKillGroup->m_delayTime + (m_pKillGroup->m_delayTimeVariance - TGO::Rand(m_pKillGroup->m_delayTimeVariance * 2.0));
#endif
	if (m_delayTime < 0.0)
		m_delayTime = m_pKillGroup->m_delayTime;
	m_delayTimer = m_delayTime;

#ifdef _XBOX
	m_rekillTime = m_pKillGroup->m_rekillTime + (m_pKillGroup->m_rekillTimeVariance - TGO::Rand(m_pKillGroup->m_rekillTimeVariance * 2.0f));
#else
	m_rekillTime = m_pKillGroup->m_rekillTime + (m_pKillGroup->m_rekillTimeVariance - TGO::Rand(m_pKillGroup->m_rekillTimeVariance * 2.0));
#endif
	if (m_rekillTime < 0.0)
		m_rekillTime = m_pKillGroup->m_rekillTime;
	m_rekillTimer = m_rekillTime;

	if (m_pKillGroup->m_numRekills > -1)
		m_numRekills = m_pKillGroup->m_numRekills + 1;

	return true;
}

void IWoundManager::TKillGroupInstance::Tick(float elapsed) // FUNCTION: SHH 0x102cbe20 // FUNCTION: SHH360 0x823a54e0
{
	TInstance::Tick(elapsed);

	if (m_delayTimer > 0.0)
		m_delayTimer -= elapsed;
	else if (m_rekillTimer > 0.0)
	{
		m_rekillTimer -= elapsed;
		if (m_rekillTimer < 0.0 && m_numRekills)
		{
			m_numRekills--;
			KillGroup();

#ifdef _XBOX
			m_rekillTime = m_pKillGroup->m_rekillTime + (m_pKillGroup->m_rekillTimeVariance - TGO::Rand(m_pKillGroup->m_rekillTimeVariance * 2.0f));
#else
			m_rekillTime = m_pKillGroup->m_rekillTime + (m_pKillGroup->m_rekillTimeVariance - TGO::Rand(m_pKillGroup->m_rekillTimeVariance * 2.0));
#endif
			if (m_rekillTime < 0.0)
				m_rekillTime = m_pKillGroup->m_rekillTime;
			m_rekillTimer = m_rekillTime;
		}
	}
	else
		KillGroup();
}


void IWoundManager::TKillGroupInstance::KillGroup() // FUNCTION: SHH 0x102cbfb0 // FUNCTION: SHH360 0x823af440
{
	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(m_charID));
	if (!pChar)
	{
		Kill();
		return;
	}

	unsigned int total =
		m_pKillGroup->m_dSeverConstraintInstance.Length() +
		m_pKillGroup->m_dWorldDecalInstance.Length() +
		m_pKillGroup->m_dChunkInstance.Length() +
		m_pKillGroup->m_dFXInstance.Length() +
		m_pKillGroup->m_dSoundInstance.Length() +
		m_pKillGroup->m_dBillboardInstance.Length() +
		m_pKillGroup->m_dCharacterDecalInstance.Length() +
		m_pKillGroup->m_dSpawnGroupInstance.Length() +
		m_pKillGroup->m_dKillGroupInstance.Length();

	IWoundManager* pWoundManager = (IWoundManager*)IWoundManager::GetSingleton();
	if (!total)
	{
		if (m_pKillGroup->m_bAllCharacters)
			pWoundManager->KillAll(-1);
		else
			pWoundManager->KillAll(m_charID);
		return;
	}

	TArray<bool> dPicks;
	dPicks.SetLength(total, false);
	for (unsigned int i = 0; i < total; ++i)
		dPicks[i] = true;

	if (m_pKillGroup->m_numPickRandom > 0 && m_pKillGroup->m_numPickRandom < total)
	{
		for (int i = 0, num = total - m_pKillGroup->m_numPickRandom; i < num; ++i)
		{
			unsigned int pick = TGO::RandInt(total);
			if (!dPicks[pick])
			{
				bool bFound = false;
				while (!bFound)
				{
					++pick;
					if (pick >= total)
						pick = 0;
					if (dPicks[pick])
						bFound = true;
				}
			}

			dPicks[pick] = false;
		}
	}

	TIDString wildCard = TIDStringLiteral("*");

	for (unsigned int i = 0, num = m_pKillGroup->m_dSeverConstraintInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TSeverConstraintInstance* pInst = rtti_cast<TSeverConstraintInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dSeverConstraintInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dSeverConstraintInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dSeverConstraintInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pKillGroup->m_dChunkInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TChunkInstance* pInst = rtti_cast<TChunkInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dChunkInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dChunkInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dChunkInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pKillGroup->m_dFXInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TFXInstance* pInst = rtti_cast<TFXInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dFXInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dFXInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dFXInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pKillGroup->m_dSoundInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TSoundInstance* pInst = rtti_cast<TSoundInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dSoundInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dSoundInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dSoundInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pKillGroup->m_dBillboardInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TBillboardInstance* pInst = rtti_cast<TBillboardInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dBillboardInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dBillboardInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dBillboardInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pKillGroup->m_dCharacterDecalInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TCharacterDecalInstance* pInst = rtti_cast<TCharacterDecalInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dCharacterDecalInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dCharacterDecalInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dCharacterDecalInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pKillGroup->m_dSpawnGroupInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TSpawnGroupInstance* pInst = rtti_cast<TSpawnGroupInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dSpawnGroupInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dSpawnGroupInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dSpawnGroupInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	for (unsigned int i = 0, num = m_pKillGroup->m_dKillGroupInstance.Length(); i < num; ++i)
	{
		if (dPicks[--total])
		{
			for (int j = pWoundManager->m_dpInstance.Length() - 1; j > -1; --j)
			{
				TKillGroupInstance* pInst = rtti_cast<TKillGroupInstance>(pWoundManager->m_dpInstance[j]);
				if (pInst &&
					(m_pKillGroup->m_bAllCharacters || pInst->m_charID == m_charID) &&
					(m_pKillGroup->m_bAllBones || pInst->m_boneIndex == m_boneIndex) &&
					(m_pKillGroup->m_dKillGroupInstance[i] == wildCard ||
						pInst->m_pBase->m_idsName == m_pKillGroup->m_dKillGroupInstance[i]))
				{
					pInst->Kill();

					if (!(m_pKillGroup->m_dKillGroupInstance[i] == wildCard) && !m_pKillGroup->m_bAllMatches)
						j = -1;
				}
			}
		}
	}

	Kill();
}






IWoundManager::TSoundInstance::TSoundInstance() : m_pSound(0), m_soundHandle(0), m_bPlayed(false), m_delayTime(0), m_updatePositionTimer(0.5f), m_checkTimer(10.0f) // FUNCTION: SHH 0x102ce390 // FUNCTION: SHH360 0x823a23a8
{}


bool IWoundManager::TSoundInstance::Init(ICharacter* pChar, TIDString idsSound, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102ce410 // FUNCTION: SHH360 0x823cd4b0
{
	m_pSound = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindSound(idsSound);
	if (!m_pSound)
	{
		Kill();
		return false;
	}

	if (!TInstance::Init(pChar, m_pSound, matWorldImpact, boneIndex))
	{
		Kill();
		return false;
	}

	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	m_soundHandle = pSoundAPI->PrepareSound(TString("BogusBank"), m_pSound->m_strSoundCueName, true);
	if (!pSoundAPI->IsValidSoundHandle(m_soundHandle))
	{
		Kill();
		return false;
	}

#ifdef _XBOX
	float fDelay = (m_pSound->m_delayTime + (m_pSound->m_delayTimeVariance - TGO::Rand(m_pSound->m_delayTimeVariance) * 2.0f)) * 1000.0f;
#else
	float fDelay = (m_pSound->m_delayTime + (m_pSound->m_delayTimeVariance - TGO::Rand(m_pSound->m_delayTimeVariance) * 2.0f)) * 1000.0;
#endif
	m_delayTime = (int)fDelay;
	if (m_delayTime < 0)
		m_delayTime = 0;

	return true;
}


void IWoundManager::TSoundInstance::Tick(float elapsed) // FUNCTION: SHH 0x102ce610 // FUNCTION: SHH360 0x823a55f0
{
	TInstance::Tick(elapsed);

	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	if (!m_bPlayed)
	{
		if (m_pSound->m_bIs3D)
			pSoundAPI->SetSoundEmitterPosition(m_soundHandle, m_matWorldImpact);
		pSoundAPI->Play(m_soundHandle, TString(), m_pSound->m_strSoundCueName, (int)m_pSound->m_delayTime, true);
		m_bPlayed = true;
	}
	else
	{
		m_checkTimer -= elapsed;
		if (m_checkTimer < 0.0)
			Kill();
		else if (m_pSound->m_bIs3D)
		{
			m_updatePositionTimer -= elapsed;
			if (m_updatePositionTimer < 0.0)
			{
				pSoundAPI->SetSoundEmitterPosition(m_soundHandle, m_matWorldImpact);
				m_updatePositionTimer = m_pSound->m_updatePositionTime;
			}
		}
	}
}








void IWoundManager::TSoundInstance::Kill() // FUNCTION: SHH 0x102ce7e0 // FUNCTION: SHH360 0x8239be98
{
	TSoundAPI* pSoundAPI = TSoundAPI::GetSingleton();
	if (pSoundAPI->IsValidSoundHandle(m_soundHandle))
	{
		pSoundAPI->StopSound(m_soundHandle, 0);
	}
	m_soundHandle = 0;
	TInstance::Kill();
}






IWoundManager::TFXInstance::TFXInstance() : m_pFX(0), m_timer(0.0f), m_numTimes(0), m_fxID(0) // FUNCTION: SHH 0x102ce840 // FUNCTION: SHH360 0x823a5720
{}


IWoundManager::TFXInstance::~TFXInstance() // FUNCTION: SHH 0x102ce8a0 // FUNCTION: SHH360 0x823a5878
{
	Kill();
}

bool IWoundManager::TFXInstance::Init(ICharacter* pChar, TIDString idsFX, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102ce900 // FUNCTION: SHH360 0x823cd668
{
	m_pFX = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindFX(idsFX);
	if (!m_pFX)
	{
		Kill();
		return false;
	}

	if (!TLimitedLifeInstance::Init(pChar, m_pFX, matWorldImpact, boneIndex))
	{
		Kill();
		return false;
	}

	m_numTimes = m_pFX->m_numRespawn;
	if (m_pFX->m_lifeTime == 0.0)
		m_lifeTimer = 1.0f;

	return true;
}



void IWoundManager::TFXInstance::Tick(float elapsed) // FUNCTION: SHH 0x102cea40 // FUNCTION: SHH360 0x823a58f8
{
	TLimitedLifeInstance::Tick(elapsed);
	if (!m_pFX)
	{
		Kill();
		return;
	}
	if (m_delayTimer > 0.0f)
		return;
	if (m_pFX->m_lifeTime != 0.0f)
	{
		if (m_lifeTimer > 0.0f || m_pFX->m_lifeTime < 0.0f)
		{
			if (!m_fxID && !m_pFX->m_idsParticleFX.IsEmpty())
			{
				TFXHandle* pHandle = IFXHandleManager::SpawnTransientEffect(m_pFX->m_idsParticleFX);
				if (pHandle)
				{
					m_fxID = pHandle->GetID();
					pHandle->SetPosition(m_matWorldImpact);
					pHandle->ProcEvent(TFXEvent(PEM_TRIGGER));
				}
				else
				{
					Kill();
				}
			}
			else if (m_fxID)
			{
				TFXHandle* pHandle = IFXHandleManager::GetHandle(m_fxID);
				if (pHandle)
				{
					if (pHandle->IsActive())
						pHandle->SetPosition(m_matWorldImpact);
				}
				else
				{
					m_fxID = 0;
				}
			}
		}
		else if (m_delayLifeTimer > 0.0f)
		{
			if (m_fxID)
			{
				TFXHandle* pHandle = IFXHandleManager::GetHandle(m_fxID);
				if (pHandle)
				{
					if (pHandle->IsActive())
						pHandle->ProcEvent(TFXEvent(PEM_UNTRIGGER));
				}
				else
				{
					m_fxID = 0;
				}
			}
		}
		else if (m_numTimes > 0)
		{
			m_numTimes--;
			m_lifeTimer = m_pFX->m_lifeTime;
			m_delayLifeTimer = m_pFX->m_delayLifeTime;
		}
	}
	else if (m_lifeTimer > 0.0f)
	{
		m_lifeTimer = -1.0f;
		if (!m_fxID && !m_pFX->m_idsParticleFX.IsEmpty())
		{
			TFXHandle* pHandle = IFXHandleManager::SpawnTransientEffect(m_pFX->m_idsParticleFX);
			if (pHandle)
			{
				m_lifeTimer = 1.0f;
				m_fxID = pHandle->GetID();
				pHandle->SetPosition(m_matWorldImpact);
				pHandle->ProcEvent(TFXEvent(PEM_TRIGGER));
				pHandle->ForceTick();
			}
			else
			{
				Kill();
			}
		}
		else if (m_fxID)
		{
			TFXHandle* pHandle = IFXHandleManager::GetHandle(m_fxID);
			if (pHandle)
			{
				if (pHandle->IsActive())
				{
					m_lifeTimer = 1.0f;
					pHandle->SetPosition(m_matWorldImpact);
				}
			}
			else
			{
				m_fxID = 0;
			}
		}
	}
	else if (m_delayLifeTimer > 0.0f)
	{
		if (m_fxID)
		{
			TFXHandle* pHandle = IFXHandleManager::GetHandle(m_fxID);
			if (pHandle)
			{
				if (pHandle->IsActive())
					pHandle->ProcEvent(TFXEvent(PEM_UNTRIGGER));
			}
			else
			{
				m_fxID = 0;
			}
		}
	}
	else if (m_numTimes > 0)
	{
		m_numTimes--;
		m_lifeTimer = 1.0f;
		m_delayLifeTimer = m_pFX->m_delayLifeTime;
	}
}






void IWoundManager::TFXInstance::Kill() // FUNCTION: SHH 0x102cf080 // FUNCTION: SHH360 0x8239bf00
{
	if (m_fxID)
	{
		TFXHandle* pFX = IFXHandleManager::GetHandle(m_fxID);
		if (pFX)
		{
			pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));
#ifndef _XBOX
			IFXHandleManager::ReleaseHandle(pFX, true);
#endif
			m_fxID = 0;
		}
	}
	TInstance::Kill();
}
IWoundManager::TBillboardInstance::TBillboardInstance() : m_FramesElapsed(0) // FUNCTION: SHH 0x102cf100 // FUNCTION: SHH360 0x823ab3c8
{}
bool IWoundManager::TBillboardInstance::Init(ICharacter* charHit, TIDString idsBillboard, const TMatrix4& impactMatrix, short boneIndex) // FUNCTION: SHH 0x102cf190 // FUNCTION: SHH360 0x823cd788
{
	m_pInitData = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindBillboard(idsBillboard);
	if (!m_pInitData)
	{
		Kill();
		return false;
	}

	if (!TInstance::Init(charHit, m_pInitData, impactMatrix, boneIndex))
	{
		Kill();
		return false;
	}

	if (!m_pInitData->m_bCreateBillboard)
	{
		Kill();
		return false;
	}

	m_impactMatrix = m_matWorldImpact;
	m_FramesElapsed = 0;
	m_elapsed = 0.0f;

	IObject* camera = TGO::GetCamera();
	if (!camera)
	{
		Kill();
		return false;
	}

	float CenterDistanceSquared = (m_impactMatrix.rl - charHit->Mtx_GetWorld().rl).LengthSquared();

#ifdef _XBOX
	if (m_pInitData->m_fUseCenterTexOrMat * m_pInitData->m_fUseCenterTexOrMat >= CenterDistanceSquared)
#else
	if (CenterDistanceSquared <= m_pInitData->m_fUseCenterTexOrMat * m_pInitData->m_fUseCenterTexOrMat)
#endif
	{
		m_bUseCenter = true;
		m_CenterMatIndex = TGO::RandInt(m_pInitData->m_dCenterMaterials.Length());
		m_NumberOfFrames = m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetTexture(0)->NumFrames();
		m_SPF = (float)m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetTexture(0)->GetFPS();
		for (int j = 1, numTex = m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetNumTextures(); j < numTex; ++j)
		{
			if (m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetTexture(j)->NumFrames() > m_NumberOfFrames)
			{
				m_NumberOfFrames = m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetTexture(j)->NumFrames();
				m_SPF = (float)m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetTexture(j)->GetFPS();
			}
		}

		m_CenterHalfWidth = (int)(m_pInitData->m_CenterHalfWidth + m_pInitData->m_CenterHalfWidth * TGO::RandInRange(-m_pInitData->m_fCenterSpread, m_pInitData->m_fCenterSpread));
		m_CenterHalfHeight = (int)(m_pInitData->m_CenterHalfHeight + m_pInitData->m_CenterHalfHeight * TGO::RandInRange(-m_pInitData->m_fCenterSpread, m_pInitData->m_fCenterSpread));
	}
	else
	{
		m_bUseCenter = false;
	}

	if (!m_bUseCenter || (m_bUseCenter && m_pInitData->m_bUseCenterAndRectangles))
	{
		if (m_pInitData->m_dMaterials.Length() > 0)
		{
			m_MatIndex = TGO::RandInt(m_pInitData->m_dMaterials.Length());
			if (!m_bUseCenter)
			{
				m_NumberOfFrames = m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetTexture(0)->NumFrames();
				m_SPF = (float)m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetTexture(0)->GetFPS();
			}

			for (int j = 0, numTex = m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetNumTextures(); j < numTex; ++j)
			{
				if (m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetTexture(0)->NumFrames() > m_NumberOfFrames)
				{
					m_NumberOfFrames = m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetTexture(j)->NumFrames();
					m_SPF = (float)m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetTexture(j)->GetFPS();
				}
			}
		}

		m_dRandomRotationAngles.SetLength(m_pInitData->m_NumberOfStrips, 0.0f);
		m_dHeight.SetLength(m_pInitData->m_NumberOfStrips, 0.0f);
		m_dWidth.SetLength(m_pInitData->m_NumberOfStrips, 0.0f);

#ifdef _XBOX
		bool CenterHit = m_pInitData->m_fUse360Angle * m_pInitData->m_fUse360Angle >= CenterDistanceSquared;
		float Angle;
		if (CenterHit)
			Angle = m_pInitData->m_fSpread * 1.57079637f;
		else
			Angle = m_pInitData->m_fCenterSpread * 1.57079637f;

#else
		bool CenterHit = CenterDistanceSquared <= m_pInitData->m_fUse360Angle * m_pInitData->m_fUse360Angle;
		float Angle;
		if (CenterHit)
			Angle = (float)(m_pInitData->m_fSpread * (double)1.57079637f);
		else
			Angle = (float)(m_pInitData->m_fCenterSpread * (double)1.57079637f);

#endif
		for (int i = 0; i < m_pInitData->m_NumberOfStrips; ++i)
		{
			if (CenterHit && TGO::RandInRange(-1.0f, 1.0f) < 0.0f)
#ifdef _XBOX
				m_dRandomRotationAngles[i] = TGO::RandInRange(Angle * -1.0f, Angle) + 3.1415927f;
#else
				m_dRandomRotationAngles[i] = (float)(TGO::RandInRange(Angle * -1.0f, Angle) + (double)3.1415927f);
#endif
			else
				m_dRandomRotationAngles[i] = TGO::RandInRange(Angle * -1.0f, Angle);

			m_dWidth[i] = m_pInitData->m_HalfWidth + m_pInitData->m_HalfWidth * TGO::RandInRange(-m_pInitData->m_fSquashStretchPercentage, m_pInitData->m_fSquashStretchPercentage);
			m_dHeight[i] = m_pInitData->m_HalfHeight + m_pInitData->m_HalfHeight * TGO::RandInRange(-m_pInitData->m_fSquashStretchPercentage, m_pInitData->m_fSquashStretchPercentage);
		}

		m_bInitialDirectionIsLeft = (charHit->Mtx_GetWorld().rx ^ (m_impactMatrix.rl - charHit->Mtx_GetWorld().rl)) < 0.0f;
	}

#ifdef _XBOX
	m_SPF = 1.0f / m_SPF;
#else
	m_SPF = (float)(1.0 / m_SPF);
#endif
	m_NumberOfFrames = (int)(m_pInitData->m_fTimesThrough * (float)m_NumberOfFrames);
	return true;
}

void IWoundManager::TBillboardInstance::Tick(float elapsed) // FUNCTION: SHH 0x102d0830 // STUB: SHH360 0x823a5be0
{
	TInstance::Tick(elapsed);

	if (!m_charID)
		return;


	IObject* camera = TGO::GetCamera();
	ICharacter* charHit = rtti_cast<ICharacter>(TGO::GetObject(m_charID));
	if (!camera || !charHit)
	{

		Kill();
		return;
	}


	m_elapsed += elapsed;
	if (m_elapsed > m_SPF)
	{
		m_FramesElapsed++;
		m_elapsed = 0.0f;
	}

	if (m_FramesElapsed >= m_NumberOfFrames)
	{
		Kill();
		return;
	}



	TVector Up = camera->Mtx_GetWorld().ry;
	TVector ToCamera = camera->Mtx_GetWorld().rl - charHit->Mtx_GetWorld().rl;
	TVector Left = ToCamera % Up;
	Left.Normalize();
	Up.Normalize();

	TVector UL, UR, LL, LR;

	if (m_bUseCenter != false)
	{

		int numtex = m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetNumTextures();
		for (int j = 0; j < numtex; ++j)
		{
			int curFrame = m_FramesElapsed % m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetTexture(j).GetPtr()->NumFrames();
			m_pInitData->m_dCenterMaterials[m_CenterMatIndex].GetPtr()->GetTexture(j).GetPtr()->SetFrame(curFrame);
		}


		TRndImm::SetMaterial(m_pInitData->m_dCenterMaterials[m_CenterMatIndex]);
		TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 0x41, 4, (eRndCoordSystem)0, 3);
		if (pVtx)
		{
			UL = Up * (float)m_pInitData->m_HalfHeight + Left * (float)m_pInitData->m_HalfWidth + m_impactMatrix.rl;
			LL = (Up * -1.0f) * (float)m_pInitData->m_HalfHeight + Left * (float)m_pInitData->m_HalfWidth + m_impactMatrix.rl;
			UR = Up * (float)m_pInitData->m_HalfHeight - Left * (float)m_pInitData->m_HalfWidth + m_impactMatrix.rl;
			LR = (Up * -1.0f) * (float)m_pInitData->m_HalfHeight - Left * (float)m_pInitData->m_HalfWidth + m_impactMatrix.rl;

			pVtx->SetPosition(UL.x, UL.y, UL.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(0.0f, 0.0f);
			pVtx->Next();

			pVtx->SetPosition(UR.x, UR.y, UR.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(1.0f, 0.0f);
			pVtx->Next();

			pVtx->SetPosition(LL.x, LL.y, LL.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(0.0f, 1.0f);
			pVtx->Next();

			pVtx->SetPosition(LR.x, LR.y, LR.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(1.0f, 1.0f);
			pVtx->Next();

			TRndImm::End();
		}
		ASSERT(pVtx);
	}


	if (m_bUseCenter == false || (m_bUseCenter != false && m_pInitData->m_bUseCenterAndRectangles != false))
	{
		TVector rotationAxis = camera->Mtx_GetWorld().rl - m_impactMatrix.rl;
		rotationAxis.Normalize();
		TQuat rotatePoints;

		int numtex = m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetNumTextures();
		for (int j = 0; j < numtex; ++j)
		{
			int curFrame = m_FramesElapsed % m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetTexture(j).GetPtr()->NumFrames();
			m_pInitData->m_dMaterials[m_MatIndex].GetPtr()->GetTexture(j).GetPtr()->SetFrame(curFrame);
		}

		TRndImm::SetMaterial(m_pInitData->m_dMaterials[m_MatIndex]);
		TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 0x41, m_pInitData->m_NumberOfStrips * 4, (eRndCoordSystem)0, 3);
		for (int i = 0; pVtx && i < m_pInitData->m_NumberOfStrips; ++i)
		{


			rotatePoints = MQuatFromAxisAng(m_dRandomRotationAngles[i], rotationAxis);
			if (m_bInitialDirectionIsLeft == false)
			{


				LR = Up * m_dHeight[i];
				LR = MQuatRotate(rotatePoints, LR);
				LR = LR + m_impactMatrix.rl;
				UR = (Up * -1.0f) * m_dHeight[i];
				UR = MQuatRotate(rotatePoints, UR);
				UR = UR + m_impactMatrix.rl;
				LL = Up * m_dHeight[i] - (Left * m_dWidth[i]) * 2.0f;
				LL = MQuatRotate(rotatePoints, LL);
				LL = LL + m_impactMatrix.rl;
				UL = (Up * m_dHeight[i] + (Left * m_dWidth[i]) * 2.0f) * -1.0f;
				UL = MQuatRotate(rotatePoints, UL);
				UL = UL + m_impactMatrix.rl;
			}
			else
			{
				UL = Up * m_dHeight[i] + (Left * m_dWidth[i]) * 2.0f;
				UL = MQuatRotate(rotatePoints, UL);
				UL = UL + m_impactMatrix.rl;
				LL = (Up * -1.0f) * m_dHeight[i] + (Left * m_dWidth[i]) * 2.0f;
				LL = MQuatRotate(rotatePoints, LL);
				LL = LL + m_impactMatrix.rl;
				UR = Up * m_dHeight[i];
				UR = MQuatRotate(rotatePoints, UR);
				UR = UR + m_impactMatrix.rl;
				LR = (Up * m_dHeight[i]) * -1.0f;
				LR = MQuatRotate(rotatePoints, LR);
				LR = LR + m_impactMatrix.rl;
			}


			pVtx->SetPosition(UL.x, UL.y, UL.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(0.0f, 0.0f);
			pVtx->Next();

			pVtx->SetPosition(UR.x, UR.y, UR.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(1.0f, 0.0f);
			pVtx->Next();

			pVtx->SetPosition(LL.x, LL.y, LL.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(0.0f, 1.0f);
			pVtx->Next();

			pVtx->SetPosition(LR.x, LR.y, LR.z);
			pVtx->SetColor(m_pInitData->m_color);
			pVtx->SetUV(1.0f, 1.0f);
			pVtx->Next();

		}
		TRndImm::End();
		ASSERT(pVtx);
	}
}


















IWoundManager::TCharacterDecalInstance::TCharacterDecalInstance() : m_pCharacterDecal(0), m_matProjection(true), m_timer(10.0f) // FUNCTION: SHH 0x102d2500 // FUNCTION: SHH360 0x823a2580
{}

TRndMaterialType FilterMaterial(TRndMeshStatic* pRndMesh, TRndMaterialType materialType) // FUNCTION: SHH 0x102d2590 // Verify the material validity check and warning's unwind layout. // FUNCTION: SHH360 0x823a2780
{
	for (int i = 0; i < pRndMesh->GetNumGeometries(); ++i)
	{
		TResource<TRndMaterial> material = pRndMesh->GetMaterial(i);
		if (material.IsPtrValid())
		{
			TRndMaterialType type = material->GetType();
			if (type == RND_MATERIAL_LERPMASKSKIN || type == RND_MATERIAL_LERPMASKNORMALMAP)
			{
				if (materialType == RND_MATERIAL_NONE)
					materialType = type;
				if (type != materialType)
					Warning(WARNING_CharacterArt, "A character was found that has both Lerp Mask Skin and Lerp Mask Normal Map materials on it. Please remove one of the types");
			}
		}
	}
	return materialType;
}

TRndTextureProcedure_TextureHint* CreateTextureHintProcedure(TRndMeshStatic* pRndMesh, TRndModel* model) // FUNCTION: SHH 0x102d26c0 // FUNCTION: SHH360 0x823a2890
{
	TResource<TRndMaterial> noMaterial;
	TRndMaterialType materialType = RND_MATERIAL_NONE;

	if (pRndMesh)
		materialType = FilterMaterial(pRndMesh, materialType);
	else if (model)
	{
		for (int i = 0; i < model->GetNumMeshes(); ++i)
		{
			TRndMeshStatic* mesh = model->GetMesh(i);
			if (mesh)
				materialType = FilterMaterial(mesh, materialType);
		}
	}

	TRndTextureProcedure_TextureHint* procedure;
	switch (materialType)
	{
	case RND_MATERIAL_LERPMASKNORMALMAP:
		procedure = new TRndTextureProcedure_TextureHint(noMaterial, 6);
		break;
	default:
		procedure = new TRndTextureProcedure_TextureHint(noMaterial, 8);
		break;
	}
	return procedure;
}




bool IWoundManager::TCharacterDecalInstance::Init(ICharacter* pChar, TIDString idsCharacterDecal, const TMatrix4& matWorldImpact, short boneIndex) // FUNCTION: SHH 0x102d2820 // FUNCTION: SHH360 0x823ce140
{
	m_pCharacterDecal = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindCharacterDecal(idsCharacterDecal);
	if (!m_pCharacterDecal)
	{
		Kill();
		return false;
	}
	if (!TInstance::Init(pChar, m_pCharacterDecal, matWorldImpact, boneIndex))
	{
		Kill();
		return false;
	}
	bool bCameraUpdated = false;
	if (m_pCharacterDecal->m_dMeshName.Length() != 0)
	{
		for (unsigned int i = 0, numi = m_pCharacterDecal->m_dMeshName.Length(); i < numi; ++i)
		{
			unsigned short meshIndex;
			if (!pChar->m_pMesh->m_pModel->GetMesh(m_pCharacterDecal->m_dMeshName[i], meshIndex))
				continue;
			TRndMeshStatic* pMesh = pChar->m_pMesh->m_pModel->GetMesh(meshIndex);
			if (!pMesh)
				continue;
			bool bAlloced = false;
			TRndDynamicTexture* pRT = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindRenderTarget(m_charID, m_pCharacterDecal->m_dMeshName[i], bAlloced);
			if (!pRT)
				continue;
			TRndTextureProcedure_ProjectedDamage* pProc = 0;
			TRndTextureProcedureList* pProcList = TRndTextureProcedureManager::GetTextureProcedureList(pMesh, 0);
			if (!pProcList)
			{
				pProcList = TRndTextureProcedureManager::AddNewTextureProcedureList(pMesh);
				if (!pProcList)
					continue;
				pProc = new TRndTextureProcedure_ProjectedDamage(pChar->m_pMesh->m_pModel, pRT);
				if (!pProc)
					continue;
				pProcList->AddProcedure(pProc);
				if (bAlloced)
				{
					TRndTextureProcedure_ProjectedDamage::Instruction clear(TColor(0, 0, 0, 0));
					pProc->PushInstruction(clear);
				}
				TRndTextureProcedure_TextureHint* pHint = CreateTextureHintProcedure(pMesh, 0);
				pHint->SetInputProcedure(0, pProc, 0);
				pProcList->AddProcedure(pHint);
			}
			else
			{
				pProc = static_cast<TRndTextureProcedure_ProjectedDamage*>(pProcList->FindProcedure(TRndTextureProcedure::TYPE_PROJECTEDDAMAGE));
			}
			if (!pProcList || !pProc)
				continue;
			if (pMesh->IsGhosted())
				continue;
			if (m_pCharacterDecal->m_idsType == TIDStringLiteral("Projected"))
			{
				if (!bCameraUpdated)
				{
					bCameraUpdated = true;
					TMatrix4 matCamera(m_matWorldImpact);
					matCamera.rz *= -1.0f;
					matCamera.rx *= -1.0f;
					s_pTmpCam->SetMatrix(matCamera);
					s_pTmpCam->SetFOV(m_pCharacterDecal->m_scale);
					m_matProjection = s_pTmpCam->GetShaderTextureMatrix();
				}
				TRndTextureProcedure_ProjectedDamage::Instruction decal(m_pCharacterDecal->m_RndTexture, m_matProjection, 0.0f, 20.0f, RND_FINALBLEND_ADD);
				pProc->PushInstruction(decal);
			}
			else if (m_pCharacterDecal->m_idsType == TIDStringLiteral("Rectangle"))
			{
				TRndTextureProcedure_ProjectedDamage::Instruction decal(m_pCharacterDecal->m_RndTexture, m_pCharacterDecal->m_destinationRect, RND_FINALBLEND_ADD);
				pProc->PushInstruction(decal);
			}
		}
	}
	else
	{
		TRndModel* pModel = pChar->m_pMesh->m_pModel.GetPtr();
		if (!pModel)
		{
			Kill();
			return false;
		}
		bool bAlloced = false;
		TRndDynamicTexture* pRT = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->FindRenderTarget(m_charID, TIDString(), bAlloced);
		if (!pRT)
		{
			Kill();
			return false;
		}
		TRndTextureProcedure_ProjectedDamage* pProc = 0;
		TRndTextureProcedureList* pProcList = TRndTextureProcedureManager::GetTextureProcedureList(pModel, 0);
		if (!pProcList)
		{
			pProcList = TRndTextureProcedureManager::AddNewTextureProcedureList(pModel);
			if (!pProcList)
			{
				Kill();
				return false;
			}
			pProc = new TRndTextureProcedure_ProjectedDamage(pChar->m_pMesh->m_pModel, pRT);
			if (!pProc)
			{
				Kill();
				return false;
			}
			pProcList->AddProcedure(pProc);
			if (bAlloced)
			{
				TRndTextureProcedure_ProjectedDamage::Instruction clear(TColor(0, 0, 0, 0));
				pProc->PushInstruction(clear);
			}
			TRndTextureProcedure_TextureHint* pHint = CreateTextureHintProcedure(0, pModel);
			pHint->SetInputProcedure(0, pProc, 0);
			pProcList->AddProcedure(pHint);
		}
		else
		{
			pProc = static_cast<TRndTextureProcedure_ProjectedDamage*>(pProcList->FindProcedure(TRndTextureProcedure::TYPE_PROJECTEDDAMAGE));
		}
		if (!pProcList || !pProc)
		{
			Kill();
			return false;
		}
		if (pModel->IsGhosted())
		{
			Kill();
			return false;
		}
		if (m_pCharacterDecal->m_idsType == TIDStringLiteral("Projected"))
		{
			if (!bCameraUpdated)
			{
				bCameraUpdated = true;
				TMatrix4 matCamera(m_matWorldImpact);
				matCamera.rz *= -1.0f;
				matCamera.rx *= -1.0f;
				s_pTmpCam->SetMatrix(matCamera);
				s_pTmpCam->SetFOV(m_pCharacterDecal->m_scale);
				m_matProjection = s_pTmpCam->GetShaderTextureMatrix();
			}
			TRndTextureProcedure_ProjectedDamage::Instruction decal(m_pCharacterDecal->m_RndTexture, m_matProjection, 0.0f, 20.0f, RND_FINALBLEND_ADD);
			pProc->PushInstruction(decal);
		}
		else if (m_pCharacterDecal->m_idsType == TIDStringLiteral("Rectangle"))
		{
			TRndTextureProcedure_ProjectedDamage::Instruction decal(m_pCharacterDecal->m_RndTexture, m_pCharacterDecal->m_destinationRect, RND_FINALBLEND_ADD);
			pProc->PushInstruction(decal);
		}
	}
	if (!IStandard->base.pIF->pDynamicParams->woundmanager)
		Kill();
	return true;
}









































void IWoundManager::TCharacterDecalInstance::Kill() // FUNCTION: SHH 0x102d3cc0 // FUNCTION: SHH360 0x8239bf68
{
	TInstance::Kill();
}

void IWoundManager::TCharacterDecalInstance::Tick(float elapsed) // FUNCTION: SHH 0x102d3ce0 // FUNCTION: SHH360 0x823a7d80
{
	TInstance::Tick(elapsed);


	if (IStandard->base.pIF->pDynamicParams->woundmanager)
	{
		m_timer -= elapsed;
		if (m_timer < 0.0)
			Kill();
	}


}








IWoundManager::TWoundRenderTarget::TWoundRenderTarget() : m_charID(0), m_renderTargetFormat(-1), m_pRenderTarget(0) // FUNCTION: SHH 0x102d3d60 // FUNCTION: SHH360 0x823ada80
{}

// GLOBAL: SHH 0x11a93900
TRndCamera* IWoundManager::s_pTmpCam;

INSTANCE_IMPLEMENT(IWoundManager, IObject) // FUNCTION: SHH 0x102d3da0 // FUNCTION: SHH 0x102d3db0 // FUNCTION: SHH 0x102d3dc0 // FUNCTION: SHH 0x102d3dd0 // FUNCTION: SHH 0x102d3de0 // FUNCTION: SHH360 0x8239bf80 // FUNCTION: SHH360 0x8239bf90 // FUNCTION: SHH360 0x8239bfa0 // FUNCTION: SHH360 0x8239bfa8 // FUNCTION: SHH360 0x8239bfb8




IWoundManager* GetWoundManager() // FUNCTION: SHH 0x102d3e20 // FUNCTION: SHH360 0x8239bfe8
{
	return static_cast<IWoundManager*>(IWoundManager::GetSingleton());
}


IWoundManager::IWoundManager() : m_bTest(false) // FUNCTION: SHH 0x102d3e30 // FUNCTION: SHH360 0x823c2f10
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	s_pTmpCam = new TRndCamera(RND_CAMERA_2D);
	m_timerGroup = 19;
}



IWoundManager::~IWoundManager() // FUNCTION: SHH 0x102d3f40 // FUNCTION: SHH360 0x823c2a60
{
	KillAll(-1);
	s_pTmpCam->MarkForDeletion();
	s_pTmpCam = 0;
}

void IWoundManager::PreCache() // FUNCTION: SHH 0x102d4010 // FUNCTION: SHH360 0x823adae0
{
	TFileName finalFile("gameinfo\\FinalWounds.xmb", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(finalFile, RESOURCETYPE_BINARY_XML, 0);
		if (!IStandard->base.pIF->pStaticParams->genBinaryXML && !IStandard->base.pIF->pStaticParams->forceGenBinaryXML)
			return;
	}

	TFileName fileName("gameinfo\\WoundSystem.xml", LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);

	TArray<TFileName> dSearch;
	TFileName PathFilename("gameinfo\\woundmanager\\*.*", LOWERCASE);
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
	{
		for (int i = 0; i < dSearch.Length(); i++)
			IStandard->base.pIF->pRes->PreCache(dSearch[i], RESOURCETYPE_XML, 0);
	}
}









bool IWoundManager::Init() // FUNCTION: SHH 0x102d41f0 // FUNCTION: SHH360 0x8239c018
{
	bool bResult = IEntity::Init();

	if (!Load())
		Warning(WARNING_Scripting, TString("WoundManager: Warning load not entirely successful."));

	return bResult;
}

bool IWoundManager::Load() // FUNCTION: SHH 0x102d42e0 // FUNCTION: SHH360 0x823c7b28
{
	bool bResult = true;

	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		Warning(WARNING_Scripting, TString("Woundmanager failed to init XML"));

	if (!m_woundXML.m_dCharacter.Length())
	{
		Warning(WARNING_Scripting, TString("WoundSystem Failed to find any characters"));
		return false;
	}

	return bResult;
}




bool IWoundManager::Reload() // FUNCTION: SHH 0x102d4480 // FUNCTION: SHH360 0x823c2bf8
{
	m_woundXML.Reset();
	return Load();
}

TRndDynamicTexture* IWoundManager::FindRenderTarget(int CharID, TIDString idsSubMeshName, bool& bAllocated) // FUNCTION: SHH 0x102d44b0 // FUNCTION: SHH360 0x823a7e08
{
	bAllocated = false;
	for (unsigned int i = 0, max = m_dRenderTargets.Length(); i < max; i++)
	{
		TWoundRenderTarget& renderTarget = m_dRenderTargets[i];
		if (CharID == renderTarget.m_charID)
		{
			if (renderTarget.m_dMeshName.IsEmpty())
			{
				if (!renderTarget.m_pRenderTarget)
				{
					renderTarget.m_pRenderTarget = TRndDynamicTextureManager::AcquireTexture((TRndDynamicTextureFormat)renderTarget.m_renderTargetFormat);
					bAllocated = true;
				}
				return renderTarget.m_pRenderTarget;
			}
			for (unsigned int j = 0, meshCount = renderTarget.m_dMeshName.Length(); j < meshCount; j++)
				if (idsSubMeshName == renderTarget.m_dMeshName[j])
				{
					if (!renderTarget.m_pRenderTarget)
					{
						renderTarget.m_pRenderTarget = TRndDynamicTextureManager::AcquireTexture((TRndDynamicTextureFormat)renderTarget.m_renderTargetFormat);
						bAllocated = true;
					}
					return renderTarget.m_pRenderTarget;
				}
		}
	}
	return 0;
}

void IWoundManager::DumpAllRenderTargets(int CharID) // FUNCTION: SHH 0x102d46c0 // FUNCTION: SHH360 0x823b9ba8
{
	// BUG: The original unsigned loop index can never be greater than unsigned -1.
	for (unsigned int i = m_dRenderTargets.Length() - 1; i > -1; --i)
	{
		TWoundRenderTarget& target = m_dRenderTargets[i];
		if (CharID == -1 || CharID == target.m_charID)
		{
			if (target.m_pRenderTarget)
				TRndDynamicTextureManager::ReleaseTexture(target.m_pRenderTarget);

			m_dRenderTargets.Remove(i);
		}
	}
}













void IWoundManager::PreCacheCharacterWounds(scripting::TScriptCharacter* pScriptChar) // FUNCTION: SHH 0x102d4750 // FUNCTION: SHH360 0x823cede0
{
	if (!pScriptChar)
		return;

	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return;

	TArray<const char*> dWoundCharacterName;
#ifndef _XBOX
	dWoundCharacterName.SetAllocLength(20);
#endif
	pScriptChar->GetHierarchyNames(dWoundCharacterName);
	// NOTE: retail builds and destroys this list without using it (the X360 build records it too).
	TArray<IWoundManager::TWoundXML::TCharacter *> dpWoundCharacter;
	for (unsigned int i = 0, nameCount = dWoundCharacterName.Length(); i < nameCount; i++)
	{
		IWoundManager::TWoundXML::TCharacter* pWoundCharacter = FindCharacter(dWoundCharacterName[i]);
		if (pWoundCharacter)
			pWoundCharacter->PreCache();
	}
}















bool IWoundManager::InitCharacterWounds(ICharacter* pChar) // FUNCTION: SHH 0x102d4870 // FUNCTION: SHH360 0x823cef70
{
	if (!pChar)
		return false;

	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return false;

	TArray<const char*> dWoundCharacterName;
#ifndef _XBOX
	dWoundCharacterName.SetAllocLength(20);
#endif
	pChar->GetScriptCharacterHierarchyNames(dWoundCharacterName);
	// NOTE: retail builds and destroys this list without using it (the X360 build records it too).
	TArray<IWoundManager::TWoundXML::TCharacter *> dpWoundCharacter;
	for (unsigned int i = 0, nameCount = dWoundCharacterName.Length(); i < nameCount; i++)
	{
		IWoundManager::TWoundXML::TCharacter* pWoundCharacter = FindCharacter(dWoundCharacterName[i]);
		if (pWoundCharacter)
			pWoundCharacter->Init();
	}
	return true;
}
















#ifdef _XBOX
bool IWoundManager::ResetCharacterWounds(ICharacter* pChar) // FUNCTION: SHH360 0x823cf110
#else
bool IWoundManager::ResetCharacterWounds(ICharacter* pChar, bool bResetOnly) // FUNCTION: SHH 0x102d49a0
#endif
{
	if (!pChar)
		return false;

	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return false;

	pChar->m_wounds.Reset();
	DumpAllRenderTargets(pChar->GetID());
#ifndef _XBOX
	if (bResetOnly)
		return true;
#endif

	TArray<const char*> dWoundCharacterName;
	dWoundCharacterName.SetAllocLength(20);
	pChar->GetScriptCharacterHierarchyNames(dWoundCharacterName);
	TArray<IWoundManager::TWoundXML::TCharacter *> dpWoundCharacter;
	for (unsigned int i = 0, nameCount = dWoundCharacterName.Length(); i < nameCount; i++)
	{
		IWoundManager::TWoundXML::TCharacter* pWoundCharacter = FindCharacter(dWoundCharacterName[i]);
		if (pWoundCharacter)
			dpWoundCharacter.Add(pWoundCharacter);
	}
	return pChar->m_wounds.AddWoundCharacterWounds(pChar, dpWoundCharacter);
}












































void IWoundManager::Test(TString str) // FUNCTION: SHH 0x102d4b20 // FUNCTION: SHH360 0x8239c0e8
{
	if (str.IsEmpty())
	{
		m_bTest = false;
		return;
	}
	m_bTest = true;
	m_strTestName = str;
}


void IWoundManager::KillAll(int CharID) // FUNCTION: SHH 0x102d4bd0 // FUNCTION: SHH360 0x823a8020
{
	for (int i = m_dpInstance.Length() - 1; i > -1; i--)
	{
		if (m_dpInstance[i])
		{
			if (CharID == -1 || m_dpInstance[i]->m_charID == CharID)
			{
				m_dpInstance[i]->Kill();
			}
		}
	}
}









void IWoundManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102d4c80 // FUNCTION: SHH360 0x823b9ca8
{
	IObject::Tick(params);

	for (int i = m_dpInstance.Length() - 1; i > -1; i--)
	{
		TInstance* pInstance = m_dpInstance[i];
		pInstance->PreTick();
		if (!pInstance->m_charID)
		{
			delete m_dpInstance[i];
			m_dpInstance.Remove(i);
		}
	}

	for (int i = m_dRenderTargets.Length() - 1; i > -1; i--)
	{
		IObject* pObject = TGO::GetObject(m_dRenderTargets[i].m_charID, false);
		if (!pObject)
		{
			if (m_dRenderTargets[i].m_pRenderTarget)
			{
				TRndDynamicTextureManager::ReleaseTexture(m_dRenderTargets[i].m_pRenderTarget);
				m_dRenderTargets[i].m_pRenderTarget = 0;
			}
			m_dRenderTargets.Remove(i);
		}
	}

	for (int i = 0, max = m_dpInstance.Length(); i < max; i++)
	{
		TInstance* pInstance = m_dpInstance[i];
		pInstance->Tick(params.elapsed);
	}
}




void IWoundManager::SpawnWorldDecals(TIDString idsDecal, const TVector& startPos, const TVector& dir, int numDecals, float spreadAngle, float rayLength) // FUNCTION: SHH 0x102d4e70 // FUNCTION: SHH360 0x823a2a90
{
	TCollision col;
	IObject* pHitObj = 0;
	TVector vDir = dir;
	vDir.Normalize();
	TVector vRight = vDir % TVector::UNITY;
	vRight.Normalize();
	if (TGO::TestCollision_LineTrace(col, startPos, startPos + vDir * rayLength, 0.0f, 0x6001c, &pHitObj, 0) && !pHitObj)
	{
		int count = numDecals;
		if (count == -1)
			count = (int)TGO::RandPlusMinus(15.0f, 0.5f);
		for (int i = 0; i < count; i++)
		{
			TVector2 r = TGO::RandInUnitCircle();
			TVector rayDir = vDir * 10.0f + vRight * r.x + TVector::UNITY * r.y;
			rayDir.Normalize();
			if (TGO::TestCollision_LineTrace(col, startPos, startPos + rayDir * rayLength, 0.0f, 0x6001c, &pHitObj, 0))
			{
				static_cast<IGameDecalManager*>(IGameDecalManager::GetSingleton())->CreateDecal(idsDecal, col.contactPoint, col.normal, col.m_surfaceMaterialId, 0, TVector(0.0f, 0.0f, 0.0f));
			}
		}
	}
}
















void IWoundManager::CleanupSingleton() // FUNCTION: SHH 0x102d5590 // FUNCTION: SHH360 0x823add28
{
	KillAll(-1);

	for (unsigned int i = 0, chunkCount = m_woundXML.m_dChunk.Length(); i < chunkCount; i++)
		m_woundXML.m_dChunk[i].OnMapUnload();

	for (int i = m_dpInstance.Length() - 1; i >= 0; i--)
	{
		bool bRemove = false;
		TInstance* pInstance = m_dpInstance[i];
		if (!pInstance->m_charID)
			bRemove = true;
		else if (!Mem_DataIsInGlobalHeap(TGO::GetObject(pInstance->m_charID, false)))
			bRemove = true;

		if (bRemove)
		{
			delete m_dpInstance[i];
			m_dpInstance.Remove(i);
		}
	}
}







void IWoundManager::EnableParts(ICharacter* pChar, TArray<TIDString>& dPartName, bool bEnable) // FUNCTION: SHH 0x102d56d0 // FUNCTION: SHH360 0x823a8118
{
	if (!pChar)
		return;

	ICharacterVariationManager* pVariationManager = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());
	for (unsigned int i = 0, partCount = dPartName.Length(); i < partCount; i++)
	{
		if (bEnable)
			pVariationManager->TurnPartOn(pChar, dPartName[i]);
		else
			pVariationManager->TurnPartOff(pChar, dPartName[i]);
	}
}

void IWoundManager::ReattachConstraint(ICharacter* pChar, TArray<TString>& dConstraintName) // FUNCTION: SHH 0x102d5790 // FUNCTION: SHH360 0x8239c178
{





























}


void IWoundManager::WoundCharacter(ICharacter* pChar, unsigned int hitLocation, TIDString idsDamageType, TIDString idsBoneName) // FUNCTION: SHH 0x102d57a0 // FUNCTION: SHH360 0x823c7c40
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return;

	if (!pChar)
		return;

	if (pChar->m_wounds.m_bInited)
	{
		short boneIndex = 0;
		if (pChar->GetBoneIndex(idsBoneName, boneIndex))
		{
			TMatrix4 matBone;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), boneIndex, matBone);
			WoundCharacter(pChar, hitLocation, idsDamageType, boneIndex, matBone.rl, matBone.rz);
		}
	}
}



void IWoundManager::WoundCharacter(ICharacter* pChar, unsigned int hitLocation, TIDString DamageType, const short boneIndex, const TVector& impactPos, const TVector& impactNormal) // FUNCTION: SHH 0x102d5910 // FUNCTION: SHH360 0x823cf308
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return;

	if (!pChar)
		return;

	if (pChar->m_wounds.m_bInited)
	{
		TMatrix4 matImpact;
		matImpact.rl = impactPos;
		matImpact.rz = impactNormal;
		matImpact.rz.Normalize();
		matImpact.rx = TVector::UNITY % impactNormal;
		if (matImpact.rx.IsZero())
			matImpact.rx = TVector::UNITX;
		else
			matImpact.rx.Normalize();
		matImpact.ry = matImpact.rz % matImpact.rx;
		if (matImpact.ry.IsZero())
			matImpact.ry = TVector::UNITY;

		TArray<TPart*> dParts;
		pChar->m_wounds.GetActiveParts(pChar, hitLocation, dParts);
		pChar->m_wounds.GetActiveParts(pChar, 0, dParts);

		TArray<TDamageChoice> dDamageChoice;
		for (int i = 0, num = dParts.Length(); i < num; ++i)
		{
			dParts[i]->FindDamageChoices(DamageType, dDamageChoice);
			dParts[i]->FindDamageChoices(TIDStringLiteral("Any"), dDamageChoice);
		}

		if (dDamageChoice.IsEmpty())
			return;

		TMatrix4 boneMat;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), boneIndex, boneMat);
		for (unsigned int i = 0, num = dDamageChoice.Length(); i < num; ++i)
		{
			TDamageChoice* pChoice = &dDamageChoice[i];
			if (!pChoice->m_pDamage->m_damageLocation.m_idsBoneName.IsEmpty())
			{
				pChoice->m_boneIndex = TAnimationAPI::Skel_GetBoneIndex(pChar->m_pMesh->GetSkelInst(), pChoice->m_pDamage->m_damageLocation.m_idsBoneName);
				TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), pChoice->m_boneIndex, boneMat);
			}

			TVector pos;
			if (!pChoice->m_pDamage->m_damageLocation.m_offset.IsZero())
				Matrix4Transform(&pos, &boneMat, &pChoice->m_pDamage->m_damageLocation.m_offset, 1, sizeof(TVector));
			else
				pos = boneMat.rl;
			TVector delta = impactPos - pos;
			pChoice->m_distance = delta.LengthSquared() - (pChoice->m_pDamage->m_damageLocation.m_radius * pChoice->m_pDamage->m_damageLocation.m_radius);
		}

		float minDist = 1e38f;
		for (unsigned int i = 0, num = dDamageChoice.Length(); i < num; ++i)
		{
			if (dDamageChoice[i].m_distance < minDist)
				minDist = dDamageChoice[i].m_distance;
		}
		TArray<TDamageChoice> dFinalChoice;
		for (unsigned int i = 0, num = dDamageChoice.Length(); i < num; ++i)
		{
#ifdef _XBOX
			if (dDamageChoice[i].m_distance <= minDist + 25.0f)
#else
			if (minDist + 25.0 >= dDamageChoice[i].m_distance)
#endif
				dFinalChoice.Add(dDamageChoice[i]);
		}
		if (dFinalChoice.IsEmpty())
			return;
		TDamageChoice* pChoice = &dFinalChoice[TGO::RandInt(dFinalChoice.Length())];
		short useBone = boneIndex;
		if (pChoice->m_boneIndex != -1)
			useBone = pChoice->m_boneIndex;
		pChoice->m_pPart->UseDamage(pChoice->m_pDamage);

		TWoundXML::TDamage* pDamage = pChoice->m_pDamage;

		if (pDamage->m_dReattachConstraint.Length())
			ReattachConstraint(pChar, pDamage->m_dReattachConstraint);

		for (unsigned int i = 0, num = pDamage->m_dChunkInstance.Length(); i < num; ++i)
		{
			TChunkInstance* pInst = new TChunkInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dChunkInstance[i], matImpact, useBone);
				m_dpInstance.Add(pInst);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dSeverConstraintInstance.Length(); i < num; ++i)
		{
			TSeverConstraintInstance* pInst = new TSeverConstraintInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dSeverConstraintInstance[i], matImpact, useBone);
				m_dpInstance.Add(pInst);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dWorldDecalInstance.Length(); i < num; ++i)
		{
			TWoundXML::TWorldDecal* pDecal = FindWorldDecal(pDamage->m_dWorldDecalInstance[i]);
			if (pDecal)
			{
				TInstance inst;
				inst.Init(pChar, pDecal, matImpact, useBone);
				SpawnWorldDecals(pDecal->m_idsDecalTemplateName, inst.m_matWorldImpact.rl, inst.m_matWorldImpact.rz, pDecal->m_numDecals, pDecal->m_spreadAngle, pDecal->m_rayLength);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dFXInstance.Length(); i < num; ++i)
		{
			TFXInstance* pInst = new TFXInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dFXInstance[i], matImpact, useBone);
				m_dpInstance.Add(pInst);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dSoundInstance.Length(); i < num; ++i)
		{
			TSoundInstance* pInst = new TSoundInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dSoundInstance[i], matImpact, useBone);
				m_dpInstance.Add(pInst);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dBillboardInstance.Length(); i < num; ++i)
		{
			TBillboardInstance* pInst = new TBillboardInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dBillboardInstance[i], matImpact, useBone);
				m_dpInstance.Add(pInst);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dCharacterDecalInstance.Length(); i < num; ++i)
		{
			TCharacterDecalInstance* pInst = new TCharacterDecalInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dCharacterDecalInstance[i], matImpact, useBone);
				m_dpInstance.Add(pInst);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dSpawnGroupInstance.Length(); i < num; ++i)
		{
			TSpawnGroupInstance* pInst = new TSpawnGroupInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dSpawnGroupInstance[i], matImpact, useBone);
				m_dpInstance.Add(pInst);
			}
		}

		for (unsigned int i = 0, num = pDamage->m_dKillGroupInstance.Length(); i < num; ++i)
		{
			TKillGroupInstance* pInst = new TKillGroupInstance;
			if (pInst)
			{
				pInst->Init(pChar, pDamage->m_dKillGroupInstance[i], useBone);
				m_dpInstance.Add(pInst);
			}
		}

		if (pDamage->m_dTurnPartOff.Length())
			EnableParts(pChar, pDamage->m_dTurnPartOff, false);
		if (pDamage->m_dTurnPartOn.Length())
			EnableParts(pChar, pDamage->m_dTurnPartOn, true);
	}
}
IWoundManager::TWoundXML::TCharacter* IWoundManager::FindCharacter(const char* name) // FUNCTION: SHH 0x102d7060 // FUNCTION: SHH360 0x823c7d38
{

	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dCharacter.Length(); i < max; ++i)
	{
		if (!StrICmp(m_woundXML.m_dCharacter.At(i).m_strName.GetBufPtr(), name))
			return &m_woundXML.m_dCharacter.At(i);
	}
	return 0;
}



























IWoundManager::TWoundXML::TWorldDecal* IWoundManager::FindWorldDecal(TIDString name) // FUNCTION: SHH 0x102d7110 // FUNCTION: SHH360 0x823c7e30
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dWorldDecal.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dWorldDecal[i].m_idsName == name)
			return &m_woundXML.m_dWorldDecal.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TSound* IWoundManager::FindSound(TIDString name) // FUNCTION: SHH 0x102d72a0 // FUNCTION: SHH360 0x823c7f70
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dSound.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dSound[i].m_idsName == name)
			return &m_woundXML.m_dSound.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TFX* IWoundManager::FindFX(TIDString name) // FUNCTION: SHH 0x102d7430 // FUNCTION: SHH360 0x823c80b0
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dFX.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dFX[i].m_idsName == name)
			return &m_woundXML.m_dFX.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TSeverConstraint* IWoundManager::FindSeverConstraint(TIDString name) // FUNCTION: SHH 0x102d75c0 // FUNCTION: SHH360 0x823c81f0
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dSeverConstraint.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dSeverConstraint[i].m_idsName == name)
			return &m_woundXML.m_dSeverConstraint.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TChunk* IWoundManager::FindChunk(TIDString name) // FUNCTION: SHH 0x102d7750 // FUNCTION: SHH360 0x823c8330
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dChunk.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dChunk[i].m_idsName == name)
			return &m_woundXML.m_dChunk.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TBillboard* IWoundManager::FindBillboard(TIDString name) // FUNCTION: SHH 0x102d78e0 // FUNCTION: SHH360 0x823c8470
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dBillboard.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dBillboard[i].m_idsName == name)
			return &m_woundXML.m_dBillboard.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TCharacterDecal* IWoundManager::FindCharacterDecal(TIDString name) // FUNCTION: SHH 0x102d7a70 // FUNCTION: SHH360 0x823c85b0
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dCharacterDecal.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dCharacterDecal[i].m_idsName == name)
			return &m_woundXML.m_dCharacterDecal.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TSpawnGroup* IWoundManager::FindSpawnGroup(TIDString name) // FUNCTION: SHH 0x102d7c00 // FUNCTION: SHH360 0x823c86f0
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dSpawnGroup.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dSpawnGroup[i].m_idsName == name)
			return &m_woundXML.m_dSpawnGroup.At(i);
	}
	return 0;
}


IWoundManager::TWoundXML::TKillGroup* IWoundManager::FindKillGroup(TIDString name) // FUNCTION: SHH 0x102d7d90 // FUNCTION: SHH360 0x823c8830
{
	if (!m_woundXML.m_bLoaded && !m_woundXML.Load())
		return 0;

	for (unsigned int i = 0, max = m_woundXML.m_dKillGroup.Length(); i < max; ++i)
	{
		if (m_woundXML.m_dKillGroup[i].m_idsName == name)
			return &m_woundXML.m_dKillGroup.At(i);
	}
	return 0;
}









IWoundManager::TDamageChoice::TDamageChoice(IWoundManager::TPart* pPart, IWoundManager::TWoundXML::TDamage* pDamage) : m_pPart(pPart), m_pDamage(pDamage), m_boneIndex(-1), m_distance(0.0f) // FUNCTION: SHH 0x102d7f20 // FUNCTION: SHH360 0x8239c180
{}







IWoundManager::TPart::TPart() : m_pDamagablePart(0), m_pMeshPart(0) // FUNCTION: SHH 0x102d7f60 // FUNCTION: SHH360 0x823ab6f8
{}


void IWoundManager::TPart::FindDamageChoices(TIDString idsType, TArray<IWoundManager::TDamageChoice>& dChoices) // FUNCTION: SHH 0x102d7fd0 // FUNCTION: SHH360 0x823b2b98
{
	for (unsigned int i = 0, damageCount = m_dpDamage.Length(); i < damageCount; i++)
	{
		IWoundManager::TWoundXML::TDamage* pDamage = m_dpDamage[i];
		if (pDamage->m_idsType == idsType)
			dChoices.Add(TDamageChoice(this, pDamage));
	}
}

void IWoundManager::TPart::UseDamage(IWoundManager::TWoundXML::TDamage* pDamage) // FUNCTION: SHH 0x102d80f0 // FUNCTION: SHH360 0x823a81c0
{
	for (unsigned int i = 0, damageCount = m_dpDamage.Length(); i < damageCount; i++)
	{
		if (m_dpDamage[i] == pDamage)
		{
			unsigned int nCount = pDamage->m_dDamage.Length();
			if (nCount)
				m_dpDamage[i] = &pDamage->m_dDamage[TGO::RandInt(nCount)];
			return;
		}
	}
}







IWoundManager::TWounds::TWounds() : m_pICharacter(0), m_bInited(false) // FUNCTION: SHH 0x102d81a0 // FUNCTION: SHH360 0x823b4930
{}

void IWoundManager::TWounds::GetActiveParts(ICharacter* pChar, unsigned int HitLocation, TArray<IWoundManager::TPart *>& dParts) // FUNCTION: SHH 0x102d8200 // FUNCTION: SHH360 0x823b1230
{
	for (unsigned int i = 0, partCount = m_parts.Length(); i < partCount; i++)
	{
		TPart& part = m_parts[i];
		if ((part.m_pDamagablePart->m_hitLocation & HitLocation) || (!HitLocation && !part.m_pDamagablePart->m_hitLocation))
		{
			if (part.m_idsMeshName.IsEmpty() || part.m_idsMeshName == TIDStringLiteral("Any"))
				dParts.Add(&part);
			else
			{
				ICharacterVariationManager* pVariationManager = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());
				if (pVariationManager->IsPartOn(pChar, part.m_idsMeshName))
					dParts.Add(&part);
			}
		}
	}
}

IWoundManager::TPart* IWoundManager::TWounds::FindMeshPart(TIDString idsMeshName) // FUNCTION: SHH 0x102d83f0 // FUNCTION: SHH360 0x823a82b0
{
	for (unsigned int i = 0, partCount = m_parts.Length(); i < partCount; i++)
	{
		TPart* pPart = &m_parts[i];
		if (pPart->m_idsMeshName == idsMeshName)
			return pPart;
	}
	return 0;
}

void IWoundManager::TWounds::Reset() // FUNCTION: SHH 0x102d8520 // FUNCTION: SHH360 0x823b49b0
{
#ifdef _XBOX
	m_dpTCharacter.Clear();

	for (unsigned int i = 0, nParts = m_parts.Length(); i < nParts; ++i)
		m_parts.At(i).m_dpDamage.Clear();

	m_parts.Clear();
#else
	m_dpTCharacter.Reset();

	for (unsigned int i = 0, nParts = m_parts.Length(); i < nParts; ++i)
		m_parts.At(i).m_dpDamage.Reset();

	m_parts.Reset();
#endif
}


bool IWoundManager::TWounds::AddWoundCharacterWounds(ICharacter* pICharacter, TArray<IWoundManager::TWoundXML::TCharacter*>& dpTCharacter) // FUNCTION: SHH 0x102d8590 // FUNCTION: SHH360 0x823c10e8
{
	if (!pICharacter || dpTCharacter.Length() == 0)
		return false;
	m_bInited = true;
	m_dpTCharacter = dpTCharacter;
	m_pICharacter = pICharacter;
	ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());
	for (unsigned int k = 0, numk = m_dpTCharacter.Length(); k < numk; ++k)
	{
		TWoundXML::TCharacter* pTCharacter = m_dpTCharacter[k];
		for (unsigned int i = 0, numi = pTCharacter->m_dRenderTarget.Length(); i < numi; ++i)
		{
			TWoundXML::TCharacter::TRenderTarget& XMLRenderTarget = pTCharacter->m_dRenderTarget[i];
			TWoundRenderTarget& woundRenderTarget = static_cast<IWoundManager*>(IWoundManager::GetSingleton())->m_dRenderTargets.AddAndGet(TWoundRenderTarget());
			woundRenderTarget.m_charID = pICharacter->GetID();
			woundRenderTarget.m_dMeshName = XMLRenderTarget.m_dMeshName;
			woundRenderTarget.m_renderTargetFormat = XMLRenderTarget.m_renderTargetFormat;
		}
		for (unsigned int i = 0, numi = pTCharacter->m_dDamagablePart.Length(); i < numi; ++i)
		{
			for (unsigned int j = 0, numj = pTCharacter->m_dDamagablePart[i].m_dMeshPart.Length(); j < numj; ++j)
			{
				if (pTCharacter->m_dDamagablePart[i].m_dMeshPart[j].m_idsMeshName != TIDStringLiteral("Any"))
				{
					if (!pCharVarMan->PartExists(pICharacter, pTCharacter->m_dDamagablePart[i].m_dMeshPart[j].m_idsMeshName))
					{
						Warning((TWarningCategory)7, TString("Failed to find %s in model %s.", pTCharacter->m_dDamagablePart[i].m_dMeshPart[j].m_idsMeshName.ToCharPtr(), pICharacter->m_pMesh->m_pModel->GetName()));
						continue;
					}
				}
				TPart& part = m_parts.AddAndGet(TPart());
				part.m_pDamagablePart = &pTCharacter->m_dDamagablePart[i];
				part.m_pMeshPart = &pTCharacter->m_dDamagablePart[i].m_dMeshPart[j];
				part.m_idsMeshName = pTCharacter->m_dDamagablePart[i].m_dMeshPart[j].m_idsMeshName;
				for (unsigned int z = 0, numz = part.m_pMeshPart->m_dDamage.Length(); z < numz; ++z)
				{
					part.m_dpDamage.Add(&part.m_pMeshPart->m_dDamage[z]);
				}
			}
		}
	}
	return true;
}



















// FUNCTION: SHH 0x102df860 // ??_GTBase@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x8239f760
// FUNCTION: SHH 0x102df8a0 // ??1TBase@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239b9d8
// FUNCTION: SHH 0x102dfa30 // ??_GTSeverConstraint@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x8239f9e0
// FUNCTION: SHH 0x102dfbd0 // ??_ETChunk@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aebb8
// FUNCTION: SHH 0x102dfc80 // ??1TChunk@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823acb88
// FUNCTION: SHH 0x102dffb0 // ??_GTWorldDecal@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x8239fc58
// FUNCTION: SHH 0x102e0130 // ??_GTSpawnGroup@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aec08
// FUNCTION: SHH 0x102e0180 // ??1TSpawnGroup@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823acfb0
// FUNCTION: SHH 0x102e0420 // ??_ETKillGroup@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aec58
// FUNCTION: SHH 0x102e0470 // ??1TKillGroup@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823ad388
// FUNCTION: SHH 0x102e06c0 // ??_ETLimitedLife@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x8239fea0
// FUNCTION: SHH 0x102e0800 // ??_GTSound@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a00d0
// FUNCTION: SHH 0x102e0980 // ??1TLimitedLife@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239bbe8
// FUNCTION: SHH 0x102e09a0 // ??_ETFX@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a02f0
// FUNCTION: SHH 0x102e0b20 // ??_ETBillboard@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aeca8
// FUNCTION: SHH 0x102e0b60 // ??1TBillboard@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823ad6c0
// FUNCTION: SHH 0x102e0d10 // ??_ETCharacterDecal@TWoundXML@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aed38
// FUNCTION: SHH 0x102e0d50 // ??1TCharacterDecal@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823ad930
// FUNCTION: SHH 0x102e0df0 // ??1TDamageLocation@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239be78
// FUNCTION: SHH 0x102e0f30 // ??_ETInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a4748
// FUNCTION: SHH 0x102e12e0 // ??_ETChunkInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823ada08
// FUNCTION: SHH 0x102e1590 // ??_GTSeverConstraintInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a4390
// FUNCTION: SHH 0x102e16e0 // ??_GTLimitedLifeInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a43e0
// FUNCTION: SHH 0x102e1830 // ??_ETSpawnGroupInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a4430
// FUNCTION: SHH 0x102e1980 // ??_GTKillGroupInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a4480
// FUNCTION: SHH 0x102e1ad0 // ??_GTSoundInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a44d0
// FUNCTION: SHH 0x102e1c20 // ??_ETFXInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823ab378
// FUNCTION: SHH 0x102e1d90 // ??_ETBillboardInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823ab670
// FUNCTION: SHH 0x102e2520 // ??_ETCharacterDecalInstance@IWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a4520
// FUNCTION: SHH 0x102e2690 // ??_GIWoundManager@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823c3018
// FUNCTION: SHH 0x102e26d0 // ??1TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823c29e8
// FUNCTION: SHH 0x102e2810 ??1TWoundRenderTarget@IWoundManager@@QAE@XZ // The compiler does not emit this member until its owning caller or copy operation is reconstructed. // FUNCTION: SHH360 0x823adf40
// FUNCTION: SHH 0x102e2830 ??1TPart@IWoundManager@@QAE@XZ // The compiler does not emit this member until its owning caller or copy operation is reconstructed. // FUNCTION: SHH360 0x823ab758
// FUNCTION: SHH 0x102f3550 // ??1TWorldDecal@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239bb90
// FUNCTION: SHH 0x102f3bb0 // ??1TSound@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239bc38
// FUNCTION: SHH 0x102f4210 // ??1TFX@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239bd98
// FUNCTION: SHH 0x102f4890 // ??1TSeverConstraint@TWoundXML@IWoundManager@@UAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239ba48
// FUNCTION: SHH 0x102f72e0 // ??1TDamage@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823abf08
// FUNCTION: SHH 0x102f74b0 // ??1TMeshPart@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823b3570
// FUNCTION: SHH 0x102f7510 // ??1TDamagablePart@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823b8d50
// FUNCTION: SHH 0x102f7570 // ??1TRenderTarget@TCharacter@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823abfa8
// FUNCTION: SHH 0x102f75d0 ??4TWoundXML@IWoundManager@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x102f7700 // ??1TCharacter@TWoundXML@IWoundManager@@QAE@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823bfa48
// FUNCTION: SHH 0x102faae0 // ??0TDamage@TWoundXML@IWoundManager@@QAE@ABU012@@Z is emitted by the compiler when used. // STUB: SHH360 0x823b6960
// FUNCTION: SHH 0x102fad80 ??0TWorldDecal@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823aabc0
// FUNCTION: SHH 0x102fae20 ??0TSound@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823aac40
// FUNCTION: SHH 0x102faf10 ??0TSeverConstraint@TWoundXML@IWoundManager@@QAE@ABU012@@Z // The compiler-generated member copy sequence still differs. // FUNCTION: SHH360 0x823aad28
// FUNCTION: SHH 0x102fb0f0 ??0TChunk@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823b6c68
// FUNCTION: SHH 0x102fb310 ??0TBillboard@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823b6d70
// FUNCTION: SHH 0x102fb550 ??0TCharacterDecal@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823b3a88
// FUNCTION: SHH 0x102fb6b0 ??0TSpawnGroup@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823b6ef8
// FUNCTION: SHH 0x102fb980 ??0TKillGroup@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823b3b58
// FUNCTION: SHH 0x102fbbf0 // ??0TCharacter@TWoundXML@IWoundManager@@QAE@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823c5150
// FUNCTION: SHH 0x102fbc80 // ??_GTCharacter@TWoundXML@IWoundManager@@QAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823bfce8
// FUNCTION: SHH 0x102fbd20 ??0TBase@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823a3748
// FUNCTION: SHH 0x102fbec0 ??0TLimitedLife@TWoundXML@IWoundManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x823a3878
// FUNCTION: SHH 0x10302970 // ??4TDamage@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823c0fa8
// FUNCTION: SHH 0x10302b70 // ??4TWorldDecal@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aae40
// FUNCTION: SHH 0x10302c00 // ??4TSound@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aaea0
// FUNCTION: SHH 0x10302ca0 // ??4TSeverConstraint@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823aaf58
// FUNCTION: SHH 0x10302e00 ??4TChunk@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z // The compiler-generated member copy sequence still differs. // FUNCTION: SHH360 0x823b7490
// FUNCTION: SHH 0x10302fb0 // ??4TBillboard@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823b7548
// FUNCTION: SHH 0x10303190 // ??4TCharacterDecal@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823b5a50
// FUNCTION: SHH 0x10303270 // ??4TSpawnGroup@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823b7648
// FUNCTION: SHH 0x103034c0 // ??4TKillGroup@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823b5ae8
// FUNCTION: SHH 0x103036c0 // ??4TCharacter@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823c51f0
// FUNCTION: SHH 0x10303710 // ??4TBase@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a3df8
// FUNCTION: SHH 0x10303820 // ??4TLimitedLife@TWoundXML@IWoundManager@@QAEAAU012@ABU012@@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x823a3ec8
// FUNCTION: SHH 0x10306870 ??4TPart@IWoundManager@@QAEAAU01@ABU01@@Z // The compiler does not emit this member until its owning caller or copy operation is reconstructed. // FUNCTION: SHH360 0x823b4310
// FUNCTION: SHH 0x10307530 // ?CreateInstance@?$TScriptDefTemplate@UIWoundManager@@@@UAEPAUIInstance@@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x8239c308
// FUNCTION: SHH 0x103076b0 // ?GetTypeInfo@?$TScriptDefTemplate@UIWoundManager@@@@UAE?AUTTypeInfoPrim@@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823a2dd0
// FUNCTION: SHH 0x103076e0 // ?CreateDefaultInstance@?$TScriptDefTemplate@UIWoundManager@@@@MAEPAUIInstance@@XZ is emitted by the compiler when used. // FUNCTION: SHH360 0x823c3068
// FUNCTION: SHH 0x10307880 // ??_G?$TScriptDefTemplate@UIWoundManager@@@@UAEPAXI@Z is emitted by the compiler when used. // FUNCTION: SHH360 0x8239c3e0


// FUNCTION: SHH 0x102e2a00 ??0?$TArray@_N@@QAE@XZ // FUNCTION: SHH360 0x8239c440
template TArray<bool>::TArray();
// FUNCTION: SHH 0x102e2c30 ??0?$TArray@PAUTChunk@ChunkSystem@@@@QAE@XZ // FUNCTION: SHH360 0x8239c4c0
template TArray<ChunkSystem::TChunk*>::TArray();
// FUNCTION: SHH 0x102e2cb0 ??1?$TArray@PAUTChunk@ChunkSystem@@@@UAE@XZ // FUNCTION: SHH360 0x823a84a0
template TArray<ChunkSystem::TChunk*>::~TArray();
// FUNCTION: SHH 0x102e2da0 ?OnHeapSwitch@?$TArray@PAUTChunk@ChunkSystem@@@@UAEXXZ // FUNCTION: SHH360 0x8239c518
template void TArray<ChunkSystem::TChunk*>::OnHeapSwitch();
// FUNCTION: SHH 0x102e2de0 ?OnHeapReset@?$TArray@PAUTChunk@ChunkSystem@@@@UAEXXZ // FUNCTION: SHH360 0x823a8518
template void TArray<ChunkSystem::TChunk*>::OnHeapReset();
// FUNCTION: SHH 0x102e2ea0 ?Add@?$TArray@PAUTChunk@ChunkSystem@@@@QAEHABQAUTChunk@ChunkSystem@@@Z // FUNCTION: SHH360 0x823adfe0
template int TArray<ChunkSystem::TChunk*>::Add(ChunkSystem::TChunk* const&);
// FUNCTION: SHH 0x102e3000 ?Contains@?$TArray@PAUTChunk@ChunkSystem@@@@QBE_NABQAUTChunk@ChunkSystem@@@Z // FUNCTION: SHH360 0x8239c540
template bool TArray<ChunkSystem::TChunk*>::Contains(ChunkSystem::TChunk* const&)const ;
// FUNCTION: SHH 0x102e9ca0 ??0?$TArray@UTFileName@@@@QAE@XZ
template TArray<TFileName>::TArray();
// FUNCTION: SHH 0x102edc30 ?At@?$TArray@PAUTChunk@ChunkSystem@@@@QAEAAPAUTChunk@ChunkSystem@@H@Z // FUNCTION: SHH360 0x8239d128
template ChunkSystem::TChunk*& TArray<ChunkSystem::TChunk*>::At(int);
// FUNCTION: SHH 0x102edd20 ?Expand@?$TArray@PAUTChunk@ChunkSystem@@@@AAEXH@Z // FUNCTION: SHH360 0x823ab898
template void TArray<ChunkSystem::TChunk*>::Expand(int);
// FUNCTION: SHH 0x102eddc0 ?MoveToNewBuffer@?$TArray@PAUTChunk@ChunkSystem@@@@AAEXXZ // FUNCTION: SHH360 0x823aa010
template void TArray<ChunkSystem::TChunk*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102ede70 ?At@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEAAU?$TResource@UTRndMaterial@@@@H@Z // FUNCTION: SHH360 0x8239d1d8
template TResource<TRndMaterial>& TArray<TResource<TRndMaterial> >::At(int);
// FUNCTION: SHH 0x102f7780 ?SetAllocLength@?$TArray@PAUTChunk@ChunkSystem@@@@QAEXH@Z // FUNCTION: SHH360 0x823aa598
template void TArray<ChunkSystem::TChunk*>::SetAllocLength(int);
// FUNCTION: SHH 0x102f7930 ?Allocate@?$TArray@PAUTChunk@ChunkSystem@@@@CAPAPAUTChunk@ChunkSystem@@H@Z // FUNCTION: SHH360 0x8239e280
template ChunkSystem::TChunk** TArray<ChunkSystem::TChunk*>::Allocate(int);
// FUNCTION: SHH 0x102f7980 ??0?$TArray@UTIDString@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823b35a8
template TArray<TIDString>::TArray(TArray<TIDString> const&);
// FUNCTION: SHH 0x102fc390 ?Erase@?$TArray@PAUTChunk@ChunkSystem@@@@QAEXPAPAUTChunk@ChunkSystem@@0@Z // FUNCTION: SHH360 0x823a3a50
template void TArray<ChunkSystem::TChunk*>::Erase(ChunkSystem::TChunk**, ChunkSystem::TChunk**);
// FUNCTION: SHH 0x102fc470 ??0?$TArray@U?$TResource@UTRndMaterial@@@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823b5990
template TArray<TResource<TRndMaterial> >::TArray(TArray<TResource<TRndMaterial> > const&);
// FUNCTION: SHH 0x103068d0 ?Reset@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXXZ // FUNCTION: SHH360 0x823a4098
template void TArray<TResource<TRndMaterial> >::Reset();
// FUNCTION: SHH 0x103069a0 ??$Add@PBU?$TResource@UTRndMaterial@@@@@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXPBU?$TResource@UTRndMaterial@@@@0@Z // FUNCTION: SHH360 0x823b2550
template void TArray<TResource<TRndMaterial> >::Add<TResource<TRndMaterial> const*>(TResource<TRndMaterial> const*, TResource<TRndMaterial> const*);
// FUNCTION: SHH 0x102ecbd0 ??_G?$TArray@PAUTChunk@ChunkSystem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9ac8
// FUNCTION: SHH 0x10303ce0 ?Add@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823b42a8
template void TArray<TResource<TRndMaterial> >::Add(TArray<TResource<TRndMaterial> > const&);
// FUNCTION: SHH 0x10303c00 ??4?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823b5c50
template TArray<TResource<TRndMaterial> >& TArray<TResource<TRndMaterial> >::operator=(TArray<TResource<TRndMaterial> > const&);



// FUNCTION: SHH 0x102e9020 ??$XML_Attr@I@TXMLPropertyFormatter@@QAE_NPBDAAI@Z // FUNCTION: SHH360 0x823b32e8
template bool TXMLPropertyFormatter::XML_Attr<unsigned int>(const char*, unsigned int&);
// FUNCTION: SHH 0x102f0d00 ??$XML_Attr@I@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAI@Z // FUNCTION: SHH360 0x823abd30

// FUNCTION: SHH 0x102e5e30 ??0?$TArray@PAUTInstance@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239cc88
template TArray<IWoundManager::TInstance*>::TArray();
// FUNCTION: SHH 0x102e5eb0 ??1?$TArray@PAUTInstance@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a9588
template TArray<IWoundManager::TInstance*>::~TArray();
// FUNCTION: SHH 0x102e5fa0 ?OnHeapSwitch@?$TArray@PAUTInstance@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cce0
template void TArray<IWoundManager::TInstance*>::OnHeapSwitch();
// FUNCTION: SHH 0x102e5fe0 ?OnHeapReset@?$TArray@PAUTInstance@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a9600
template void TArray<IWoundManager::TInstance*>::OnHeapReset();
// FUNCTION: SHH 0x102e60a0 ?Add@?$TArray@PAUTInstance@IWoundManager@@@@QAEHABQAUTInstance@IWoundManager@@@Z // FUNCTION: SHH360 0x823ae0c0
template int TArray<IWoundManager::TInstance*>::Add(IWoundManager::TInstance* const&);
// FUNCTION: SHH 0x102e6200 ?Remove@?$TArray@PAUTInstance@IWoundManager@@@@QAE_NH@Z // FUNCTION: SHH360 0x823ab790
template bool TArray<IWoundManager::TInstance*>::Remove(int);
// FUNCTION: SHH 0x102ec1b0 ??$rtti_cast@UTFXInstance@IWoundManager@@@@YAPAUTFXInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a3028
template IWoundManager::TFXInstance* rtti_cast<IWoundManager::TFXInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec450 ??1?$TArray@PAUTPart@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a98b8
template TArray<IWoundManager::TPart*>::~TArray();
// FUNCTION: SHH 0x102ec540 ?OnHeapSwitch@?$TArray@PAUTPart@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cf60
template void TArray<IWoundManager::TPart*>::OnHeapSwitch();
// FUNCTION: SHH 0x102ec580 ?OnHeapReset@?$TArray@PAUTPart@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a9930
template void TArray<IWoundManager::TPart*>::OnHeapReset();
// FUNCTION: SHH 0x102ec640 ?Add@?$TArray@PAUTPart@IWoundManager@@@@QAEHABQAUTPart@IWoundManager@@@Z // FUNCTION: SHH360 0x823ae360
template int TArray<IWoundManager::TPart*>::Add(IWoundManager::TPart* const&);
// FUNCTION: SHH 0x102eefa0 ?At@?$TArray@PAUTInstance@IWoundManager@@@@QAEAAPAUTInstance@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239dbf0
template IWoundManager::TInstance*& TArray<IWoundManager::TInstance*>::At(int);
// FUNCTION: SHH 0x102ef090 ?Erase@?$TArray@PAUTInstance@IWoundManager@@@@QAEXPAPAUTInstance@IWoundManager@@0@Z // FUNCTION: SHH360 0x823aa0a0
template void TArray<IWoundManager::TInstance*>::Erase(IWoundManager::TInstance**, IWoundManager::TInstance**);
// FUNCTION: SHH 0x102ef170 ?Expand@?$TArray@PAUTInstance@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823ab940
template void TArray<IWoundManager::TInstance*>::Expand(int);
// FUNCTION: SHH 0x102ef210 ?MoveToNewBuffer@?$TArray@PAUTInstance@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823aa148
template void TArray<IWoundManager::TInstance*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102f6e20 ?At@?$TArray@PAUTPart@IWoundManager@@@@QAEAAPAUTPart@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e128
template IWoundManager::TPart*& TArray<IWoundManager::TPart*>::At(int);
// FUNCTION: SHH 0x102f6f10 ?Expand@?$TArray@PAUTPart@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823abdb0
template void TArray<IWoundManager::TPart*>::Expand(int);
// FUNCTION: SHH 0x102f6fb0 ?MoveToNewBuffer@?$TArray@PAUTPart@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823aa408
template void TArray<IWoundManager::TPart*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102f9640 ?SetAllocLength@?$TArray@PAUTInstance@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823aa6b0
template void TArray<IWoundManager::TInstance*>::SetAllocLength(int);
// FUNCTION: SHH 0x102f97f0 ?Allocate@?$TArray@PAUTInstance@IWoundManager@@@@CAPAPAUTInstance@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e610
template IWoundManager::TInstance** TArray<IWoundManager::TInstance*>::Allocate(int);
// FUNCTION: SHH 0x102fa640 ?SetAllocLength@?$TArray@PAUTPart@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823aaa58
template void TArray<IWoundManager::TPart*>::SetAllocLength(int);
// FUNCTION: SHH 0x102fa7f0 ?Allocate@?$TArray@PAUTPart@IWoundManager@@@@CAPAPAUTPart@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e6a8
template IWoundManager::TPart** TArray<IWoundManager::TPart*>::Allocate(int);
// FUNCTION: SHH 0x10302780 ?Erase@?$TArray@PAUTPart@IWoundManager@@@@QAEXPAPAUTPart@IWoundManager@@0@Z // FUNCTION: SHH360 0x823a3c20
template void TArray<IWoundManager::TPart*>::Erase(IWoundManager::TPart**, IWoundManager::TPart**);

// FUNCTION: SHH 0x102ed290 ??_G?$TArray@PAUTInstance@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9de8
// FUNCTION: SHH 0x102ed3d0 ??_G?$TArray@PAUTPart@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9ed8

// FUNCTION: SHH 0x102e3060 ??0?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c588
template TArray<IWoundManager::TWoundXML::TDamage>::TArray();
// FUNCTION: SHH 0x102e30e0 ?OnHeapSwitch@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c5e0
template void TArray<IWoundManager::TWoundXML::TDamage>::OnHeapSwitch();
// FUNCTION: SHH 0x102e3120 ?OnHeapReset@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823b2d60
template void TArray<IWoundManager::TWoundXML::TDamage>::OnHeapReset();
// FUNCTION: SHH 0x102e31f0 ??0?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c608
template TArray<IWoundManager::TWoundXML::TMeshPart>::TArray();
// FUNCTION: SHH 0x102e3270 ?OnHeapSwitch@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c660
template void TArray<IWoundManager::TWoundXML::TMeshPart>::OnHeapSwitch();
// FUNCTION: SHH 0x102e32b0 ?OnHeapReset@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823b89f8
template void TArray<IWoundManager::TWoundXML::TMeshPart>::OnHeapReset();
// FUNCTION: SHH 0x102e3380 ??0?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c688
template TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::TArray();
// FUNCTION: SHH 0x102e3400 ??1?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823b2df0
template TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::~TArray();
// FUNCTION: SHH 0x102e3500 ?OnHeapSwitch@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c6e0
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::OnHeapSwitch();
// FUNCTION: SHH 0x102e3540 ?OnHeapReset@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823b2e98
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::OnHeapReset();
// FUNCTION: SHH 0x102e3610 ??0?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c708
template TArray<IWoundManager::TWoundXML::TDamagablePart>::TArray();
// FUNCTION: SHH 0x102e3690 ?OnHeapSwitch@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c760
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::OnHeapSwitch();
// FUNCTION: SHH 0x102e36d0 ?OnHeapReset@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823bcb78
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::OnHeapReset();
// FUNCTION: SHH 0x102e37a0 ??0?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c788
template TArray<IWoundManager::TWoundXML::TWorldDecal>::TArray();
// FUNCTION: SHH 0x102e3820 ??1?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a8580
template TArray<IWoundManager::TWoundXML::TWorldDecal>::~TArray();
// FUNCTION: SHH 0x102e3950 ?Reset@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a8628
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::Reset();
// FUNCTION: SHH 0x102e3a40 ?OnHeapSwitch@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c7e0
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::OnHeapSwitch();
// FUNCTION: SHH 0x102e3a80 ?OnHeapReset@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a86c0
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::OnHeapReset();
// FUNCTION: SHH 0x102e3b80 ??0?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c808
template TArray<IWoundManager::TWoundXML::TSound>::TArray();
// FUNCTION: SHH 0x102e3c00 ??1?$TArray@UTSound@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a8758
template TArray<IWoundManager::TWoundXML::TSound>::~TArray();
// FUNCTION: SHH 0x102e3d30 ?Reset@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a8800
template void TArray<IWoundManager::TWoundXML::TSound>::Reset();
// FUNCTION: SHH 0x102e3e20 ?OnHeapSwitch@?$TArray@UTSound@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c860
template void TArray<IWoundManager::TWoundXML::TSound>::OnHeapSwitch();
// FUNCTION: SHH 0x102e3e60 ?OnHeapReset@?$TArray@UTSound@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a8898
template void TArray<IWoundManager::TWoundXML::TSound>::OnHeapReset();
// FUNCTION: SHH 0x102e3f60 ??0?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c888
template TArray<IWoundManager::TWoundXML::TFX>::TArray();
// FUNCTION: SHH 0x102e3fe0 ??1?$TArray@UTFX@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a8930
template TArray<IWoundManager::TWoundXML::TFX>::~TArray();
// FUNCTION: SHH 0x102e4110 ?Reset@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a89d0
template void TArray<IWoundManager::TWoundXML::TFX>::Reset();
// FUNCTION: SHH 0x102e4200 ?OnHeapSwitch@?$TArray@UTFX@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c8e0
template void TArray<IWoundManager::TWoundXML::TFX>::OnHeapSwitch();
// FUNCTION: SHH 0x102e4240 ?OnHeapReset@?$TArray@UTFX@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a8a60
template void TArray<IWoundManager::TWoundXML::TFX>::OnHeapReset();
// FUNCTION: SHH 0x102e4340 ??0?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c908
template TArray<IWoundManager::TWoundXML::TSeverConstraint>::TArray();
// FUNCTION: SHH 0x102e43c0 ??1?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a8af0
template TArray<IWoundManager::TWoundXML::TSeverConstraint>::~TArray();
// FUNCTION: SHH 0x102e44f0 ?Reset@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a8b90
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::Reset();
// FUNCTION: SHH 0x102e45e0 ?OnHeapSwitch@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c960
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::OnHeapSwitch();
// FUNCTION: SHH 0x102e4620 ?OnHeapReset@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a8c20
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::OnHeapReset();
// FUNCTION: SHH 0x102e4720 ??0?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239c988
template TArray<IWoundManager::TWoundXML::TChunk>::TArray();
// FUNCTION: SHH 0x102e47a0 ??1?$TArray@UTChunk@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a8cb0
template TArray<IWoundManager::TWoundXML::TChunk>::~TArray();
// FUNCTION: SHH 0x102e48d0 ?Reset@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a8d50
template void TArray<IWoundManager::TWoundXML::TChunk>::Reset();
// FUNCTION: SHH 0x102e49c0 ?OnHeapSwitch@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239c9e0
template void TArray<IWoundManager::TWoundXML::TChunk>::OnHeapSwitch();
// FUNCTION: SHH 0x102e4a00 ?OnHeapReset@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a8de0
template void TArray<IWoundManager::TWoundXML::TChunk>::OnHeapReset();
// FUNCTION: SHH 0x102e4b00 ??0?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239ca08
template TArray<IWoundManager::TWoundXML::TBillboard>::TArray();
// FUNCTION: SHH 0x102e4b80 ??1?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a8e70
template TArray<IWoundManager::TWoundXML::TBillboard>::~TArray();
// FUNCTION: SHH 0x102e4cb0 ?Reset@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a8f10
template void TArray<IWoundManager::TWoundXML::TBillboard>::Reset();
// FUNCTION: SHH 0x102e4da0 ?OnHeapSwitch@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239ca60
template void TArray<IWoundManager::TWoundXML::TBillboard>::OnHeapSwitch();
// FUNCTION: SHH 0x102e4de0 ?OnHeapReset@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a8fa0
template void TArray<IWoundManager::TWoundXML::TBillboard>::OnHeapReset();
// FUNCTION: SHH 0x102e4ee0 ??0?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239ca88
template TArray<IWoundManager::TWoundXML::TCharacterDecal>::TArray();
// FUNCTION: SHH 0x102e4f60 ??1?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a9030
template TArray<IWoundManager::TWoundXML::TCharacterDecal>::~TArray();
// FUNCTION: SHH 0x102e5090 ?Reset@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a90d0
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::Reset();
// FUNCTION: SHH 0x102e5180 ?OnHeapSwitch@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cae0
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::OnHeapSwitch();
// FUNCTION: SHH 0x102e51c0 ?OnHeapReset@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a9160
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::OnHeapReset();
// FUNCTION: SHH 0x102e52c0 ??0?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239cb08
template TArray<IWoundManager::TWoundXML::TSpawnGroup>::TArray();
// FUNCTION: SHH 0x102e5340 ??1?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a91f0
template TArray<IWoundManager::TWoundXML::TSpawnGroup>::~TArray();
// FUNCTION: SHH 0x102e5470 ?Reset@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a9298
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::Reset();
// FUNCTION: SHH 0x102e5560 ?OnHeapSwitch@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cb60
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x102e55a0 ?OnHeapReset@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a9330
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::OnHeapReset();
// FUNCTION: SHH 0x102e56a0 ??0?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239cb88
template TArray<IWoundManager::TWoundXML::TKillGroup>::TArray();
// FUNCTION: SHH 0x102e5720 ??1?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a93c8
template TArray<IWoundManager::TWoundXML::TKillGroup>::~TArray();
// FUNCTION: SHH 0x102e5850 ?Reset@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a9468
template void TArray<IWoundManager::TWoundXML::TKillGroup>::Reset();
// FUNCTION: SHH 0x102e5940 ?OnHeapSwitch@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cbe0
template void TArray<IWoundManager::TWoundXML::TKillGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x102e5980 ?OnHeapReset@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a94f8
template void TArray<IWoundManager::TWoundXML::TKillGroup>::OnHeapReset();
// FUNCTION: SHH 0x102e5a80 ??0?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239cc08
template TArray<IWoundManager::TWoundXML::TCharacter>::TArray();
// FUNCTION: SHH 0x102e5b00 ??1?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823c2250
template TArray<IWoundManager::TWoundXML::TCharacter>::~TArray();
// FUNCTION: SHH 0x102e5c20 ?Reset@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823c22f0
template void TArray<IWoundManager::TWoundXML::TCharacter>::Reset();
// FUNCTION: SHH 0x102e5d00 ?OnHeapSwitch@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cc60
template void TArray<IWoundManager::TWoundXML::TCharacter>::OnHeapSwitch();
// FUNCTION: SHH 0x102e5d40 ?OnHeapReset@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823c2380
template void TArray<IWoundManager::TWoundXML::TCharacter>::OnHeapReset();
// FUNCTION: SHH 0x102e6270 ??0?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239cd08
template TArray<IWoundManager::TWoundXML::TDamage*>::TArray();
// FUNCTION: SHH 0x102e62f0 ??1?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a9668
template TArray<IWoundManager::TWoundXML::TDamage*>::~TArray();
// FUNCTION: SHH 0x102e63e0 ?Reset@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823a4100
template void TArray<IWoundManager::TWoundXML::TDamage*>::Reset();
// FUNCTION: SHH 0x102e6490 ?OnHeapSwitch@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cd60
template void TArray<IWoundManager::TWoundXML::TDamage*>::OnHeapSwitch();
// FUNCTION: SHH 0x102e64d0 ?OnHeapReset@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a9728
template void TArray<IWoundManager::TWoundXML::TDamage*>::OnHeapReset();
// FUNCTION: SHH 0x102e6590 ?Add@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEHABQAUTDamage@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ae1a0
template int TArray<IWoundManager::TWoundXML::TDamage*>::Add(IWoundManager::TWoundXML::TDamage* const&);
// FUNCTION: SHH 0x102e66f0 ??0?$TArray@UTPart@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239cd88
template TArray<IWoundManager::TPart>::TArray();
// FUNCTION: SHH 0x102e6770 ??1?$TArray@UTPart@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823b2f30
template TArray<IWoundManager::TPart>::~TArray();
// FUNCTION: SHH 0x102e6870 ?Reset@?$TArray@UTPart@IWoundManager@@@@QAEXXZ
template void TArray<IWoundManager::TPart>::Reset();
// FUNCTION: SHH 0x102e6930 ?OnHeapSwitch@?$TArray@UTPart@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cde0
template void TArray<IWoundManager::TPart>::OnHeapSwitch();
// FUNCTION: SHH 0x102e6970 ?OnHeapReset@?$TArray@UTPart@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823b3058
template void TArray<IWoundManager::TPart>::OnHeapReset();
// FUNCTION: SHH 0x102e6a40 ??0?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239ce08
template TArray<IWoundManager::TWoundXML::TCharacter*>::TArray();
// FUNCTION: SHH 0x102e6ac0 ??1?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a9790
template TArray<IWoundManager::TWoundXML::TCharacter*>::~TArray();
// FUNCTION: SHH 0x102e6bb0 ??4?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823b30e8
template TArray<IWoundManager::TWoundXML::TCharacter*>& TArray<IWoundManager::TWoundXML::TCharacter*>::operator=(TArray<IWoundManager::TWoundXML::TCharacter*> const&);
// FUNCTION: SHH 0x102e6c90 ?Reset@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823aa268
template void TArray<IWoundManager::TWoundXML::TCharacter*>::Reset();
// FUNCTION: SHH 0x102e6d40 ?OnHeapSwitch@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239ce60
template void TArray<IWoundManager::TWoundXML::TCharacter*>::OnHeapSwitch();
// FUNCTION: SHH 0x102e6d80 ?OnHeapReset@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a9850
template void TArray<IWoundManager::TWoundXML::TCharacter*>::OnHeapReset();
// FUNCTION: SHH 0x102e6e40 ?Add@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEHABQAUTCharacter@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ae280
template int TArray<IWoundManager::TWoundXML::TCharacter*>::Add(IWoundManager::TWoundXML::TCharacter* const&);
// FUNCTION: SHH 0x102e6fa0 ??0?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239ce88
template TArray<IWoundManager::TWoundRenderTarget>::TArray();
// FUNCTION: SHH 0x102e7020 ??1?$TArray@UTWoundRenderTarget@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823b4b80
template TArray<IWoundManager::TWoundRenderTarget>::~TArray();
// FUNCTION: SHH 0x102e7120 ?OnHeapSwitch@?$TArray@UTWoundRenderTarget@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cee0
template void TArray<IWoundManager::TWoundRenderTarget>::OnHeapSwitch();
// FUNCTION: SHH 0x102e7160 ?OnHeapReset@?$TArray@UTWoundRenderTarget@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823b4c20
template void TArray<IWoundManager::TWoundRenderTarget>::OnHeapReset();
// FUNCTION: SHH 0x102e7230 ?Remove@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAE_NH@Z // FUNCTION: SHH360 0x823b8a88
template bool TArray<IWoundManager::TWoundRenderTarget>::Remove(int);
// FUNCTION: SHH 0x102ec0d0 ??$rtti_cast@UTSeverConstraintInstance@IWoundManager@@@@YAPAUTSeverConstraintInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a2f48
template IWoundManager::TSeverConstraintInstance* rtti_cast<IWoundManager::TSeverConstraintInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec140 ??$rtti_cast@UTChunkInstance@IWoundManager@@@@YAPAUTChunkInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a2fb8
template IWoundManager::TChunkInstance* rtti_cast<IWoundManager::TChunkInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec220 ??$rtti_cast@UTSoundInstance@IWoundManager@@@@YAPAUTSoundInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a3098
template IWoundManager::TSoundInstance* rtti_cast<IWoundManager::TSoundInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec290 ??$rtti_cast@UTBillboardInstance@IWoundManager@@@@YAPAUTBillboardInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a3108
template IWoundManager::TBillboardInstance* rtti_cast<IWoundManager::TBillboardInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec300 ??$rtti_cast@UTCharacterDecalInstance@IWoundManager@@@@YAPAUTCharacterDecalInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a3178
template IWoundManager::TCharacterDecalInstance* rtti_cast<IWoundManager::TCharacterDecalInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec370 ??$rtti_cast@UTSpawnGroupInstance@IWoundManager@@@@YAPAUTSpawnGroupInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a31e8
template IWoundManager::TSpawnGroupInstance* rtti_cast<IWoundManager::TSpawnGroupInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec3e0 ??$rtti_cast@UTKillGroupInstance@IWoundManager@@@@YAPAUTKillGroupInstance@IWoundManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823a3258
template IWoundManager::TKillGroupInstance* rtti_cast<IWoundManager::TKillGroupInstance>(TRTTI*);
// FUNCTION: SHH 0x102ec7a0 ??0?$TArray@UTDamageChoice@IWoundManager@@@@QAE@XZ // FUNCTION: SHH360 0x8239cf88
template TArray<IWoundManager::TDamageChoice>::TArray();
// FUNCTION: SHH 0x102ec820 ??1?$TArray@UTDamageChoice@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823a9998
template TArray<IWoundManager::TDamageChoice>::~TArray();
// FUNCTION: SHH 0x102ec930 ?OnHeapSwitch@?$TArray@UTDamageChoice@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x8239cfe0
template void TArray<IWoundManager::TDamageChoice>::OnHeapSwitch();
// FUNCTION: SHH 0x102ec970 ?OnHeapReset@?$TArray@UTDamageChoice@IWoundManager@@@@UAEXXZ // FUNCTION: SHH360 0x823a9a10
template void TArray<IWoundManager::TDamageChoice>::OnHeapReset();
// FUNCTION: SHH 0x102eca50 ?Add@?$TArray@UTDamageChoice@IWoundManager@@@@QAEHABUTDamageChoice@IWoundManager@@@Z // FUNCTION: SHH360 0x823b13f8
template int TArray<IWoundManager::TDamageChoice>::Add(IWoundManager::TDamageChoice const&);
// FUNCTION: SHH 0x102ecc50 ??1?$TArray@UTDamage@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823b2cc0
template TArray<IWoundManager::TWoundXML::TDamage>::~TArray();
// FUNCTION: SHH 0x102ecd90 ??1?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823b8958
template TArray<IWoundManager::TWoundXML::TMeshPart>::~TArray();
// FUNCTION: SHH 0x102ecf10 ??1?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@UAE@XZ // FUNCTION: SHH360 0x823bcad8
template TArray<IWoundManager::TWoundXML::TDamagablePart>::~TArray();
// FUNCTION: SHH 0x102edf60 ?At@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEAAUTDamage@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d280
template IWoundManager::TWoundXML::TDamage& TArray<IWoundManager::TWoundXML::TDamage>::At(int);
// FUNCTION: SHH 0x102ee060 ??$Destroy@PAUTDamage@TWoundXML@IWoundManager@@@opt@@YAXPAUTDamage@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b1508
template void opt::Destroy<IWoundManager::TWoundXML::TDamage*>(IWoundManager::TWoundXML::TDamage*, IWoundManager::TWoundXML::TDamage*);
// FUNCTION: SHH 0x102ee0e0 ?At@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEAAUTMeshPart@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d328
template IWoundManager::TWoundXML::TMeshPart& TArray<IWoundManager::TWoundXML::TMeshPart>::At(int);
// FUNCTION: SHH 0x102ee1d0 ??$Destroy@PAUTMeshPart@TWoundXML@IWoundManager@@@opt@@YAXPAUTMeshPart@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b64f8
template void opt::Destroy<IWoundManager::TWoundXML::TMeshPart*>(IWoundManager::TWoundXML::TMeshPart*, IWoundManager::TWoundXML::TMeshPart*);
// FUNCTION: SHH 0x102ee280 ?At@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEAAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d3d8
template IWoundManager::TWoundXML::TCharacter::TRenderTarget& TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::At(int);
// FUNCTION: SHH 0x102ee370 ??$Destroy@PAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@opt@@YAXPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b1538
template void opt::Destroy<IWoundManager::TWoundXML::TCharacter::TRenderTarget*>(IWoundManager::TWoundXML::TCharacter::TRenderTarget*, IWoundManager::TWoundXML::TCharacter::TRenderTarget*);
// FUNCTION: SHH 0x102ee420 ?At@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEAAUTDamagablePart@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d488
template IWoundManager::TWoundXML::TDamagablePart& TArray<IWoundManager::TWoundXML::TDamagablePart>::At(int);
// FUNCTION: SHH 0x102ee510 ??$Destroy@PAUTDamagablePart@TWoundXML@IWoundManager@@@opt@@YAXPAUTDamagablePart@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823bbb78
template void opt::Destroy<IWoundManager::TWoundXML::TDamagablePart*>(IWoundManager::TWoundXML::TDamagablePart*, IWoundManager::TWoundXML::TDamagablePart*);
// FUNCTION: SHH 0x102ee5c0 ?At@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEAAUTWorldDecal@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d538
template IWoundManager::TWoundXML::TWorldDecal& TArray<IWoundManager::TWoundXML::TWorldDecal>::At(int);
// FUNCTION: SHH 0x102ee6c0 ?At@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEAAUTSound@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d5f0
template IWoundManager::TWoundXML::TSound& TArray<IWoundManager::TWoundXML::TSound>::At(int);
// FUNCTION: SHH 0x102ee7c0 ?At@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEAAUTFX@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d6a0
template IWoundManager::TWoundXML::TFX& TArray<IWoundManager::TWoundXML::TFX>::At(int);
// FUNCTION: SHH 0x102ee8c0 ?At@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEAAUTSeverConstraint@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d748
template IWoundManager::TWoundXML::TSeverConstraint& TArray<IWoundManager::TWoundXML::TSeverConstraint>::At(int);
// FUNCTION: SHH 0x102ee9c0 ?At@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEAAUTChunk@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d7f0
template IWoundManager::TWoundXML::TChunk& TArray<IWoundManager::TWoundXML::TChunk>::At(int);
// FUNCTION: SHH 0x102eeab0 ?At@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEAAUTBillboard@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d898
template IWoundManager::TWoundXML::TBillboard& TArray<IWoundManager::TWoundXML::TBillboard>::At(int);
// FUNCTION: SHH 0x102eebb0 ?At@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEAAUTCharacterDecal@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d940
template IWoundManager::TWoundXML::TCharacterDecal& TArray<IWoundManager::TWoundXML::TCharacterDecal>::At(int);
// FUNCTION: SHH 0x102eecb0 ?At@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEAAUTSpawnGroup@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239d9f0
template IWoundManager::TWoundXML::TSpawnGroup& TArray<IWoundManager::TWoundXML::TSpawnGroup>::At(int);
// FUNCTION: SHH 0x102eedb0 ?At@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEAAUTKillGroup@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239daa0
template IWoundManager::TWoundXML::TKillGroup& TArray<IWoundManager::TWoundXML::TKillGroup>::At(int);
// FUNCTION: SHH 0x102eeeb0 ?At@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEAAUTCharacter@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239db48
template IWoundManager::TWoundXML::TCharacter& TArray<IWoundManager::TWoundXML::TCharacter>::At(int);
// FUNCTION: SHH 0x102ef2c0 ?At@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEAAPAUTDamage@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239dc98
template IWoundManager::TWoundXML::TDamage*& TArray<IWoundManager::TWoundXML::TDamage*>::At(int);
// FUNCTION: SHH 0x102ef3b0 ?Expand@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823ab9e8
template void TArray<IWoundManager::TWoundXML::TDamage*>::Expand(int);
// FUNCTION: SHH 0x102ef450 ?MoveToNewBuffer@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823aa1d8
template void TArray<IWoundManager::TWoundXML::TDamage*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102ef500 ?At@?$TArray@UTPart@IWoundManager@@@@QAEAAUTPart@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239dd40
template IWoundManager::TPart& TArray<IWoundManager::TPart>::At(int);
// FUNCTION: SHH 0x102ef5f0 ?Add@?$TArray@UTPart@IWoundManager@@@@QAEHABUTPart@IWoundManager@@@Z // FUNCTION: SHH360 0x823bcc58
template int TArray<IWoundManager::TPart>::Add(IWoundManager::TPart const&);
// FUNCTION: SHH 0x102ef8b0 ??$Destroy@PAUTPart@IWoundManager@@@opt@@YAXPAUTPart@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b1568
template void opt::Destroy<IWoundManager::TPart*>(IWoundManager::TPart*, IWoundManager::TPart*);
// FUNCTION: SHH 0x102ef960 ?At@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEAAPAUTCharacter@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239de08
template IWoundManager::TWoundXML::TCharacter*& TArray<IWoundManager::TWoundXML::TCharacter*>::At(int);
// FUNCTION: SHH 0x102efa50 ?Add@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823b1598
template void TArray<IWoundManager::TWoundXML::TCharacter*>::Add(TArray<IWoundManager::TWoundXML::TCharacter*> const&);
// FUNCTION: SHH 0x102efae0 ?Erase@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEXPAPAUTCharacter@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823aa2d0
template void TArray<IWoundManager::TWoundXML::TCharacter*>::Erase(IWoundManager::TWoundXML::TCharacter**, IWoundManager::TWoundXML::TCharacter**);
// FUNCTION: SHH 0x102efbc0 ?Expand@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823aba90
template void TArray<IWoundManager::TWoundXML::TCharacter*>::Expand(int);
// FUNCTION: SHH 0x102efc60 ?MoveToNewBuffer@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823aa378
template void TArray<IWoundManager::TWoundXML::TCharacter*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102efd10 ?At@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAEAAUTWoundRenderTarget@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239deb0
template IWoundManager::TWoundRenderTarget& TArray<IWoundManager::TWoundRenderTarget>::At(int);
// FUNCTION: SHH 0x102efe00 ?Add@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAEHABUTWoundRenderTarget@IWoundManager@@@Z // FUNCTION: SHH360 0x823bcd30
template int TArray<IWoundManager::TWoundRenderTarget>::Add(IWoundManager::TWoundRenderTarget const&);
// FUNCTION: SHH 0x102f0050 ?Erase@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAEXPAUTWoundRenderTarget@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b6528
template void TArray<IWoundManager::TWoundRenderTarget>::Erase(IWoundManager::TWoundRenderTarget*, IWoundManager::TWoundRenderTarget*);
// FUNCTION: SHH 0x102f0170 ??$Destroy@PAUTWoundRenderTarget@IWoundManager@@@opt@@YAXPAUTWoundRenderTarget@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b3540
template void opt::Destroy<IWoundManager::TWoundRenderTarget*>(IWoundManager::TWoundRenderTarget*, IWoundManager::TWoundRenderTarget*);
// FUNCTION: SHH 0x102f1380 ??$XML_ElementList@UTDamage@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamage@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c2c40
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TDamage>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TDamage>&, int);
// FUNCTION: SHH 0x102f15d0 ??$XML_ElementList@UTDamage@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamage@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c2d88
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TDamage>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TDamage>&, int);
// FUNCTION: SHH 0x102f1760 ??$XML_ElementList@UTDamage@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamage@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c0800
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TDamage>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TDamage>&, int);
// FUNCTION: SHH 0x102f1930 ??$XML_ElementList@UTMeshPart@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c3e68
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TMeshPart>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TMeshPart>&, int);
// FUNCTION: SHH 0x102f1af0 ??$XML_ElementList@UTMeshPart@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c3c70
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TMeshPart>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TMeshPart>&, int);
// FUNCTION: SHH 0x102f1c20 ??$XML_ElementList@UTMeshPart@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c3548
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TMeshPart>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TMeshPart>&, int);
// FUNCTION: SHH 0x102f1df0 ??$XML_ElementList@UTDamagablePart@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c4e08
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TDamagablePart>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TDamagablePart>&, int);
// FUNCTION: SHH 0x102f1fb0 ??$XML_ElementList@UTDamagablePart@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c4c40
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TDamagablePart>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TDamagablePart>&, int);
// FUNCTION: SHH 0x102f2110 ??$XML_ElementList@UTDamagablePart@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c44d8
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TDamagablePart>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TDamagablePart>&, int);
// FUNCTION: SHH 0x102f22e0 ??$XML_ElementList@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bce00
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TCharacter::TRenderTarget>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>&, int);
// FUNCTION: SHH 0x102f24a0 ??$XML_ElementList@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bbba8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TCharacter::TRenderTarget>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>&, int);
// FUNCTION: SHH 0x102f25d0 ??$XML_ElementList@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823b6610
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TCharacter::TRenderTarget>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>&, int);
// FUNCTION: SHH 0x102f32e0 ??$XML_ElementList@UTWorldDecal@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bd080
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TWorldDecal>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TWorldDecal>&, int);
// FUNCTION: SHH 0x102f35c0 ??$XML_ElementList@UTWorldDecal@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bd238
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TWorldDecal>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TWorldDecal>&, int);
// FUNCTION: SHH 0x102f3770 ??$XML_ElementList@UTWorldDecal@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bd3b0
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TWorldDecal>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TWorldDecal>&, int);
// FUNCTION: SHH 0x102f3940 ??$XML_ElementList@UTSound@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSound@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bd608
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TSound>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSound>&, int);
// FUNCTION: SHH 0x102f3c20 ??$XML_ElementList@UTSound@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSound@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bd7c8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TSound>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSound>&, int);
// FUNCTION: SHH 0x102f3dd0 ??$XML_ElementList@UTSound@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSound@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bd940
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TSound>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSound>&, int);
// FUNCTION: SHH 0x102f3fa0 ??$XML_ElementList@UTFX@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFX@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bdb98
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TFX>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TFX>&, int);
// FUNCTION: SHH 0x102f4280 ??$XML_ElementList@UTFX@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFX@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bdd98
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TFX>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TFX>&, int);
// FUNCTION: SHH 0x102f4430 ??$XML_ElementList@UTFX@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFX@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bdf20
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TFX>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TFX>&, int);
// FUNCTION: SHH 0x102f4600 ??$XML_ElementList@UTSeverConstraint@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823be250
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TSeverConstraint>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSeverConstraint>&, int);
// FUNCTION: SHH 0x102f4910 ??$XML_ElementList@UTSeverConstraint@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823be3c8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TSeverConstraint>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSeverConstraint>&, int);
// FUNCTION: SHH 0x102f4ae0 ??$XML_ElementList@UTSeverConstraint@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823be508
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TSeverConstraint>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSeverConstraint>&, int);
// FUNCTION: SHH 0x102f4cb0 ??$XML_ElementList@UTChunk@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTChunk@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c1a48
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TChunk>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TChunk>&, int);
// FUNCTION: SHH 0x102f4f00 ??$XML_ElementList@UTChunk@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTChunk@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c0ac0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TChunk>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TChunk>&, int);
// FUNCTION: SHH 0x102f5090 ??$XML_ElementList@UTChunk@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTChunk@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823be7c8
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TChunk>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TChunk>&, int);
// FUNCTION: SHH 0x102f5260 ??$XML_ElementList@UTBillboard@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c1c30
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TBillboard>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TBillboard>&, int);
// FUNCTION: SHH 0x102f54b0 ??$XML_ElementList@UTBillboard@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c0bd8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TBillboard>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TBillboard>&, int);
// FUNCTION: SHH 0x102f5640 ??$XML_ElementList@UTBillboard@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bea88
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TBillboard>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TBillboard>&, int);
// FUNCTION: SHH 0x102f5810 ??$XML_ElementList@UTCharacterDecal@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bed48
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TCharacterDecal>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacterDecal>&, int);
// FUNCTION: SHH 0x102f5a60 ??$XML_ElementList@UTCharacterDecal@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823beec8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TCharacterDecal>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacterDecal>&, int);
// FUNCTION: SHH 0x102f5bf0 ??$XML_ElementList@UTCharacterDecal@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bf010
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TCharacterDecal>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacterDecal>&, int);
// FUNCTION: SHH 0x102f5dc0 ??$XML_ElementList@UTSpawnGroup@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c1e40
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TSpawnGroup>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSpawnGroup>&, int);
// FUNCTION: SHH 0x102f6010 ??$XML_ElementList@UTSpawnGroup@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c0d28
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TSpawnGroup>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSpawnGroup>&, int);
// FUNCTION: SHH 0x102f61a0 ??$XML_ElementList@UTSpawnGroup@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bf2d0
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TSpawnGroup>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TSpawnGroup>&, int);
// FUNCTION: SHH 0x102f6370 ??$XML_ElementList@UTKillGroup@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bf528
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TKillGroup>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TKillGroup>&, int);
// FUNCTION: SHH 0x102f65c0 ??$XML_ElementList@UTKillGroup@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bf670
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TKillGroup>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TKillGroup>&, int);
// FUNCTION: SHH 0x102f6750 ??$XML_ElementList@UTKillGroup@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823bf788
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TKillGroup>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TKillGroup>&, int);
// FUNCTION: SHH 0x102f6920 ??$XML_ElementList@UTCharacter@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c5e20
template void TXMLPropertyTextStreamReader::XML_ElementList<IWoundManager::TWoundXML::TCharacter>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacter>&, int);
// FUNCTION: SHH 0x102f6af0 ??$XML_ElementList@UTCharacter@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c5c68
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IWoundManager::TWoundXML::TCharacter>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacter>&, int);
// FUNCTION: SHH 0x102f6c50 ??$XML_ElementList@UTCharacter@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c5488
template void TXMLPropertyTextStreamWriter::XML_ElementList<IWoundManager::TWoundXML::TCharacter>(TXMLPropertyFormatter&, char const*, TArray<IWoundManager::TWoundXML::TCharacter>&, int);
// FUNCTION: SHH 0x102f7060 ?At@?$TArray@UTDamageChoice@IWoundManager@@@@QAEAAUTDamageChoice@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e1d0
template IWoundManager::TDamageChoice& TArray<IWoundManager::TDamageChoice>::At(int);
// FUNCTION: SHH 0x102f7150 ?Expand@?$TArray@UTDamageChoice@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823ae440
template void TArray<IWoundManager::TDamageChoice>::Expand(int);
// FUNCTION: SHH 0x102f71f0 ?MoveToNewBuffer@?$TArray@UTDamageChoice@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823abe58
template void TArray<IWoundManager::TDamageChoice>::MoveToNewBuffer();
// FUNCTION: SHH 0x102f7a50 ?SetLength@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEXHABUTDamage@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c2640
template void TArray<IWoundManager::TWoundXML::TDamage>::SetLength(int, IWoundManager::TWoundXML::TDamage const&);
// FUNCTION: SHH 0x102f7ba0 ?SetLength@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEXHABUTMeshPart@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c3a98
template void TArray<IWoundManager::TWoundXML::TMeshPart>::SetLength(int, IWoundManager::TWoundXML::TMeshPart const&);
// FUNCTION: SHH 0x102f7d20 ?SetLength@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEXHABUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ba368
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::SetLength(int, IWoundManager::TWoundXML::TCharacter::TRenderTarget const&);
// FUNCTION: SHH 0x102f7ea0 ?SetLength@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEXHABUTDamagablePart@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c4a68
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::SetLength(int, IWoundManager::TWoundXML::TDamagablePart const&);
// FUNCTION: SHH 0x102f8020 ??4?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TWorldDecal>& TArray<IWoundManager::TWoundXML::TWorldDecal>::operator=(TArray<IWoundManager::TWoundXML::TWorldDecal> const&);
// FUNCTION: SHH 0x102f8250 ??4?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TSound>& TArray<IWoundManager::TWoundXML::TSound>::operator=(TArray<IWoundManager::TWoundXML::TSound> const&);
// FUNCTION: SHH 0x102f8480 ??4?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TFX>& TArray<IWoundManager::TWoundXML::TFX>::operator=(TArray<IWoundManager::TWoundXML::TFX> const&);
// FUNCTION: SHH 0x102f8710 ??4?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TSeverConstraint>& TArray<IWoundManager::TWoundXML::TSeverConstraint>::operator=(TArray<IWoundManager::TWoundXML::TSeverConstraint> const&);
// FUNCTION: SHH 0x102f8940 ??4?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TChunk>& TArray<IWoundManager::TWoundXML::TChunk>::operator=(TArray<IWoundManager::TWoundXML::TChunk> const&);
// FUNCTION: SHH 0x102f8b60 ??4?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TBillboard>& TArray<IWoundManager::TWoundXML::TBillboard>::operator=(TArray<IWoundManager::TWoundXML::TBillboard> const&);
// FUNCTION: SHH 0x102f8d90 ??4?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TCharacterDecal>& TArray<IWoundManager::TWoundXML::TCharacterDecal>::operator=(TArray<IWoundManager::TWoundXML::TCharacterDecal> const&);
// FUNCTION: SHH 0x102f8fc0 ??4?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TSpawnGroup>& TArray<IWoundManager::TWoundXML::TSpawnGroup>::operator=(TArray<IWoundManager::TWoundXML::TSpawnGroup> const&);
// FUNCTION: SHH 0x102f91f0 ??4?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TKillGroup>& TArray<IWoundManager::TWoundXML::TKillGroup>::operator=(TArray<IWoundManager::TWoundXML::TKillGroup> const&);
// FUNCTION: SHH 0x102f9420 ??4?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z
template TArray<IWoundManager::TWoundXML::TCharacter>& TArray<IWoundManager::TWoundXML::TCharacter>::operator=(TArray<IWoundManager::TWoundXML::TCharacter> const&);
// FUNCTION: SHH 0x102f9500 ?SetLength@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEXHABUTCharacter@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c5ac8
template void TArray<IWoundManager::TWoundXML::TCharacter>::SetLength(int, IWoundManager::TWoundXML::TCharacter const&);
// FUNCTION: SHH 0x102f9840 ??0?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823b3948
template TArray<IWoundManager::TWoundXML::TDamage*>::TArray(TArray<IWoundManager::TWoundXML::TDamage*> const&);
// FUNCTION: SHH 0x102f9910 ?SetAllocLength@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823aa7c8
template void TArray<IWoundManager::TWoundXML::TDamage*>::SetAllocLength(int);
// FUNCTION: SHH 0x102f9ac0 ?Allocate@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@CAPAPAUTDamage@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e640
template IWoundManager::TWoundXML::TDamage** TArray<IWoundManager::TWoundXML::TDamage*>::Allocate(int);
// FUNCTION: SHH 0x102f9b10 ?Expand@?$TArray@UTPart@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823bbeb0
template void TArray<IWoundManager::TPart>::Expand(int);
// FUNCTION: SHH 0x102f9bb0 ?MoveToNewBuffer@?$TArray@UTPart@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823ba618
template void TArray<IWoundManager::TPart>::MoveToNewBuffer();
// FUNCTION: SHH 0x102f9c70 ?SetAllocLength@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823aa8e0
template void TArray<IWoundManager::TWoundXML::TCharacter*>::SetAllocLength(int);
// FUNCTION: SHH 0x102f9e20 ?Allocate@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@CAPAPAUTCharacter@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e670
template IWoundManager::TWoundXML::TCharacter** TArray<IWoundManager::TWoundXML::TCharacter*>::Allocate(int);
// FUNCTION: SHH 0x102f9e70 ??$Add@PBQAUTCharacter@TWoundXML@IWoundManager@@@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAEXPBQAUTCharacter@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823ae640
template void TArray<IWoundManager::TWoundXML::TCharacter*>::Add<IWoundManager::TWoundXML::TCharacter* const*>(IWoundManager::TWoundXML::TCharacter* const*, IWoundManager::TWoundXML::TCharacter* const*);
// FUNCTION: SHH 0x102f9eb0 ?Expand@?$TArray@UTWoundRenderTarget@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823bbf58
template void TArray<IWoundManager::TWoundRenderTarget>::Expand(int);
// FUNCTION: SHH 0x102f9f50 ?MoveToNewBuffer@?$TArray@UTWoundRenderTarget@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823ba6a8
template void TArray<IWoundManager::TWoundRenderTarget>::MoveToNewBuffer();
// FUNCTION: SHH 0x102fa840 ?SetAllocLength@?$TArray@UTDamageChoice@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823ac060
template void TArray<IWoundManager::TDamageChoice>::SetAllocLength(int);
// FUNCTION: SHH 0x102faa90 ?Allocate@?$TArray@UTDamageChoice@IWoundManager@@@@CAPAUTDamageChoice@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e6d8
template IWoundManager::TDamageChoice* TArray<IWoundManager::TDamageChoice>::Allocate(int);
// FUNCTION: SHH 0x102fc540 ??0?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823c2ea0
template TArray<IWoundManager::TWoundXML::TDamage>::TArray(TArray<IWoundManager::TWoundXML::TDamage> const&);
// FUNCTION: SHH 0x102fc610 ?Add@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEHABUTDamage@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823bfd50
template int TArray<IWoundManager::TWoundXML::TDamage>::Add(IWoundManager::TWoundXML::TDamage const&);
// FUNCTION: SHH 0x102fc870 ?Erase@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEXPAUTDamage@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823c1f90
template void TArray<IWoundManager::TWoundXML::TDamage>::Erase(IWoundManager::TWoundXML::TDamage*, IWoundManager::TWoundXML::TDamage*);
// FUNCTION: SHH 0x102fc970 ?SetAllocLength@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823c2060
template void TArray<IWoundManager::TWoundXML::TDamage>::SetAllocLength(int);
// FUNCTION: SHH 0x102fcaf0 ?Expand@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x8239e778
template void TArray<IWoundManager::TWoundXML::TDamage>::Expand(int);
// FUNCTION: SHH 0x102fcb90 ??0?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823c3fe8
template TArray<IWoundManager::TWoundXML::TMeshPart>::TArray(TArray<IWoundManager::TWoundXML::TMeshPart> const&);
// FUNCTION: SHH 0x102fcc60 ?Add@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEHABUTMeshPart@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c3b58
template int TArray<IWoundManager::TWoundXML::TMeshPart>::Add(IWoundManager::TWoundXML::TMeshPart const&);
// FUNCTION: SHH 0x102fcec0 ?Erase@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEXPAUTMeshPart@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823c2178
template void TArray<IWoundManager::TWoundXML::TMeshPart>::Erase(IWoundManager::TWoundXML::TMeshPart*, IWoundManager::TWoundXML::TMeshPart*);
// FUNCTION: SHH 0x102fcfc0 ?SetAllocLength@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823c3868
template void TArray<IWoundManager::TWoundXML::TMeshPart>::SetAllocLength(int);
// FUNCTION: SHH 0x102fd130 ?Expand@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823c3960
template void TArray<IWoundManager::TWoundXML::TMeshPart>::Expand(int);
// FUNCTION: SHH 0x102fd1d0 ??0?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823bfe20
template TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::TArray(TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget> const&);
// FUNCTION: SHH 0x102fd2a0 ?Add@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEHABUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ba738
template int TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::Add(IWoundManager::TWoundXML::TCharacter::TRenderTarget const&);
// FUNCTION: SHH 0x102fd500 ?Erase@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEXPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b71f8
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::Erase(IWoundManager::TWoundXML::TCharacter::TRenderTarget*, IWoundManager::TWoundXML::TCharacter::TRenderTarget*);
// FUNCTION: SHH 0x102fd610 ?SetAllocLength@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823b8df0
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::SetAllocLength(int);
// FUNCTION: SHH 0x102fd7b0 ?Expand@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823b8f10
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::Expand(int);
// FUNCTION: SHH 0x102fd850 ??0?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823c4fb0
template TArray<IWoundManager::TWoundXML::TDamagablePart>::TArray(TArray<IWoundManager::TWoundXML::TDamagablePart> const&);
// FUNCTION: SHH 0x102fd920 ?Add@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEHABUTDamagablePart@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c4b28
template int TArray<IWoundManager::TWoundXML::TDamagablePart>::Add(IWoundManager::TWoundXML::TDamagablePart const&);
// FUNCTION: SHH 0x102fdbe0 ?Erase@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEXPAUTDamagablePart@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823c4348
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::Erase(IWoundManager::TWoundXML::TDamagablePart*, IWoundManager::TWoundXML::TDamagablePart*);
// FUNCTION: SHH 0x102fdcf0 ?SetAllocLength@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823c4818
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::SetAllocLength(int);
// FUNCTION: SHH 0x102fdee0 ?Expand@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823c4930
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::Expand(int);
// FUNCTION: SHH 0x102fdf80 ?Add@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::Add(TArray<IWoundManager::TWoundXML::TWorldDecal> const&);
// FUNCTION: SHH 0x102fe020 ?Add@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEHABUTWorldDecal@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823b3e48
template int TArray<IWoundManager::TWoundXML::TWorldDecal>::Add(IWoundManager::TWoundXML::TWorldDecal const&);
// FUNCTION: SHH 0x102fe2a0 ?Erase@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEXPAUTWorldDecal@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823ac2d8
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::Erase(IWoundManager::TWoundXML::TWorldDecal*, IWoundManager::TWoundXML::TWorldDecal*);
// FUNCTION: SHH 0x102fe540 ?Expand@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823b1cb8
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::Expand(int);
// FUNCTION: SHH 0x102fe5e0 ?Add@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TSound>::Add(TArray<IWoundManager::TWoundXML::TSound> const&);
// FUNCTION: SHH 0x102fe680 ?Add@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEHABUTSound@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823b3f40
template int TArray<IWoundManager::TWoundXML::TSound>::Add(IWoundManager::TWoundXML::TSound const&);
// FUNCTION: SHH 0x102fe900 ?Erase@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEXPAUTSound@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823ac3e0
template void TArray<IWoundManager::TWoundXML::TSound>::Erase(IWoundManager::TWoundXML::TSound*, IWoundManager::TWoundXML::TSound*);
// FUNCTION: SHH 0x102feba0 ?Expand@?$TArray@UTSound@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823b1e80
template void TArray<IWoundManager::TWoundXML::TSound>::Expand(int);
// FUNCTION: SHH 0x102fec40 ?Add@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TFX>::Add(TArray<IWoundManager::TWoundXML::TFX> const&);
// FUNCTION: SHH 0x102fece0 ?Add@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEHABUTFX@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823b4038
template int TArray<IWoundManager::TWoundXML::TFX>::Add(IWoundManager::TWoundXML::TFX const&);
// FUNCTION: SHH 0x102ff050 ?Erase@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEXPAUTFX@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823ac4f0
template void TArray<IWoundManager::TWoundXML::TFX>::Erase(IWoundManager::TWoundXML::TFX*, IWoundManager::TWoundXML::TFX*);
// FUNCTION: SHH 0x102ff1b0 ?SetAllocLength@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823b1f28
template void TArray<IWoundManager::TWoundXML::TFX>::SetAllocLength(int);
// FUNCTION: SHH 0x102ff370 ?Expand@?$TArray@UTFX@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823b2020
template void TArray<IWoundManager::TWoundXML::TFX>::Expand(int);
// FUNCTION: SHH 0x102ff410 ?Add@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::Add(TArray<IWoundManager::TWoundXML::TSeverConstraint> const&);
// FUNCTION: SHH 0x102ff4b0 ?Add@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEHABUTSeverConstraint@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823b4120
template int TArray<IWoundManager::TWoundXML::TSeverConstraint>::Add(IWoundManager::TWoundXML::TSeverConstraint const&);
// FUNCTION: SHH 0x102ff740 ?Erase@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEXPAUTSeverConstraint@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823ac5d0
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::Erase(IWoundManager::TWoundXML::TSeverConstraint*, IWoundManager::TWoundXML::TSeverConstraint*);
// FUNCTION: SHH 0x102ff870 ?SetAllocLength@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823b20c8
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::SetAllocLength(int);
// FUNCTION: SHH 0x102ff9e0 ?Expand@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823b21e0
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::Expand(int);
// FUNCTION: SHH 0x102ffa80 ?Add@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TChunk>::Add(TArray<IWoundManager::TWoundXML::TChunk> const&);
// FUNCTION: SHH 0x102ffb10 ?Add@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEHABUTChunk@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823bfe90
template int TArray<IWoundManager::TWoundXML::TChunk>::Add(IWoundManager::TWoundXML::TChunk const&);
// FUNCTION: SHH 0x102ffd60 ?Erase@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEXPAUTChunk@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b8fb8
template void TArray<IWoundManager::TWoundXML::TChunk>::Erase(IWoundManager::TWoundXML::TChunk*, IWoundManager::TWoundXML::TChunk*);
// FUNCTION: SHH 0x102ffe80 ?SetAllocLength@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823bc0a0
template void TArray<IWoundManager::TWoundXML::TChunk>::SetAllocLength(int);
// FUNCTION: SHH 0x102fffe0 ?Expand@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823bc1b8
template void TArray<IWoundManager::TWoundXML::TChunk>::Expand(int);
// FUNCTION: SHH 0x10300080 ?Add@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TBillboard>::Add(TArray<IWoundManager::TWoundXML::TBillboard> const&);
// FUNCTION: SHH 0x10300120 ?Add@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEHABUTBillboard@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823bff78
template int TArray<IWoundManager::TWoundXML::TBillboard>::Add(IWoundManager::TWoundXML::TBillboard const&);
// FUNCTION: SHH 0x10300380 ?Erase@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEXPAUTBillboard@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b9080
template void TArray<IWoundManager::TWoundXML::TBillboard>::Erase(IWoundManager::TWoundXML::TBillboard*, IWoundManager::TWoundXML::TBillboard*);
// FUNCTION: SHH 0x10300620 ?Expand@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823bc378
template void TArray<IWoundManager::TWoundXML::TBillboard>::Expand(int);
// FUNCTION: SHH 0x103006c0 ?Add@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::Add(TArray<IWoundManager::TWoundXML::TCharacterDecal> const&);
// FUNCTION: SHH 0x10300760 ?Add@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEHABUTCharacterDecal@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ba820
template int TArray<IWoundManager::TWoundXML::TCharacterDecal>::Add(IWoundManager::TWoundXML::TCharacterDecal const&);
// FUNCTION: SHH 0x103009c0 ?Erase@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEXPAUTCharacterDecal@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b72f0
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::Erase(IWoundManager::TWoundXML::TCharacterDecal*, IWoundManager::TWoundXML::TCharacterDecal*);
// FUNCTION: SHH 0x10300c60 ?Expand@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823b9268
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::Expand(int);
// FUNCTION: SHH 0x10300d00 ?Add@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::Add(TArray<IWoundManager::TWoundXML::TSpawnGroup> const&);
// FUNCTION: SHH 0x10300da0 ?Add@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEHABUTSpawnGroup@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c0048
template int TArray<IWoundManager::TWoundXML::TSpawnGroup>::Add(IWoundManager::TWoundXML::TSpawnGroup const&);
// FUNCTION: SHH 0x10301000 ?Erase@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEXPAUTSpawnGroup@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b9310
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::Erase(IWoundManager::TWoundXML::TSpawnGroup*, IWoundManager::TWoundXML::TSpawnGroup*);
// FUNCTION: SHH 0x10301130 ?SetAllocLength@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823bc420
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x103012a0 ?Expand@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823bc560
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::Expand(int);
// FUNCTION: SHH 0x10301340 ?Add@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TKillGroup>::Add(TArray<IWoundManager::TWoundXML::TKillGroup> const&);
// FUNCTION: SHH 0x103013e0 ?Add@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEHABUTKillGroup@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ba8f0
template int TArray<IWoundManager::TWoundXML::TKillGroup>::Add(IWoundManager::TWoundXML::TKillGroup const&);
// FUNCTION: SHH 0x10301640 ?Erase@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEXPAUTKillGroup@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b73c0
template void TArray<IWoundManager::TWoundXML::TKillGroup>::Erase(IWoundManager::TWoundXML::TKillGroup*, IWoundManager::TWoundXML::TKillGroup*);
// FUNCTION: SHH 0x10301770 ?SetAllocLength@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823b93f8
template void TArray<IWoundManager::TWoundXML::TKillGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x103018e0 ?Expand@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823b9510
template void TArray<IWoundManager::TWoundXML::TKillGroup>::Expand(int);
// FUNCTION: SHH 0x10301980 ?Add@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEXABU1@@Z
template void TArray<IWoundManager::TWoundXML::TCharacter>::Add(TArray<IWoundManager::TWoundXML::TCharacter> const&);
// FUNCTION: SHH 0x10301a10 ?Add@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEHABUTCharacter@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823c5b88
template int TArray<IWoundManager::TWoundXML::TCharacter>::Add(IWoundManager::TWoundXML::TCharacter const&);
// FUNCTION: SHH 0x10301c60 ?Erase@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEXPAUTCharacter@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823c52e8
template void TArray<IWoundManager::TWoundXML::TCharacter>::Erase(IWoundManager::TWoundXML::TCharacter*, IWoundManager::TWoundXML::TCharacter*);
// FUNCTION: SHH 0x10301d80 ?SetAllocLength@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823c5878
template void TArray<IWoundManager::TWoundXML::TCharacter>::SetAllocLength(int);
// FUNCTION: SHH 0x10301f30 ?Expand@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@AAEXH@Z // FUNCTION: SHH360 0x823c5990
template void TArray<IWoundManager::TWoundXML::TCharacter>::Expand(int);
// FUNCTION: SHH 0x10301fd0 ?Add@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823b2288
template void TArray<IWoundManager::TWoundXML::TDamage*>::Add(TArray<IWoundManager::TWoundXML::TDamage*> const&);
// FUNCTION: SHH 0x10302060 ?Erase@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEXPAPAUTDamage@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823a3b38
template void TArray<IWoundManager::TWoundXML::TDamage*>::Erase(IWoundManager::TWoundXML::TDamage**, IWoundManager::TWoundXML::TDamage**);
// FUNCTION: SHH 0x10302140 ?SetAllocLength@?$TArray@UTPart@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823ba9c0
template void TArray<IWoundManager::TPart>::SetAllocLength(int);
// FUNCTION: SHH 0x103022f0 ?Allocate@?$TArray@UTPart@IWoundManager@@@@CAPAUTPart@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e940
template IWoundManager::TPart* TArray<IWoundManager::TPart>::Allocate(int);
// FUNCTION: SHH 0x10302340 ?SetAllocLength@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823baad8
template void TArray<IWoundManager::TWoundRenderTarget>::SetAllocLength(int);
// FUNCTION: SHH 0x103024e0 ?Allocate@?$TArray@UTWoundRenderTarget@IWoundManager@@@@CAPAUTWoundRenderTarget@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239e990
template IWoundManager::TWoundRenderTarget* TArray<IWoundManager::TWoundRenderTarget>::Allocate(int);
// FUNCTION: SHH 0x10302860 ?Erase@?$TArray@UTDamageChoice@IWoundManager@@@@QAEXPAUTDamageChoice@IWoundManager@@0@Z // FUNCTION: SHH360 0x823a3ce8
template void TArray<IWoundManager::TDamageChoice>::Erase(IWoundManager::TDamageChoice*, IWoundManager::TDamageChoice*);
// FUNCTION: SHH 0x10303d70 ??4?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823c0128
template TArray<IWoundManager::TWoundXML::TDamage>& TArray<IWoundManager::TWoundXML::TDamage>::operator=(TArray<IWoundManager::TWoundXML::TDamage> const&);
// FUNCTION: SHH 0x10303e50 ?Add@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823c2700
template void TArray<IWoundManager::TWoundXML::TDamage>::Add(TArray<IWoundManager::TWoundXML::TDamage> const&);
// FUNCTION: SHH 0x10303ef0 ?Allocate@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@CAPAUTDamage@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ec48
template IWoundManager::TWoundXML::TDamage* TArray<IWoundManager::TWoundXML::TDamage>::Allocate(int);
// FUNCTION: SHH 0x10303f40 ?MoveToNewBuffer@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823bc608
template void TArray<IWoundManager::TWoundXML::TDamage>::MoveToNewBuffer();
// FUNCTION: SHH 0x10304090 ??4?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823c4058
template TArray<IWoundManager::TWoundXML::TMeshPart>& TArray<IWoundManager::TWoundXML::TMeshPart>::operator=(TArray<IWoundManager::TWoundXML::TMeshPart> const&);
// FUNCTION: SHH 0x10304170 ?Add@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823c3e00
template void TArray<IWoundManager::TWoundXML::TMeshPart>::Add(TArray<IWoundManager::TWoundXML::TMeshPart> const&);
// FUNCTION: SHH 0x10304200 ?Allocate@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@CAPAUTMeshPart@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ec70
template IWoundManager::TWoundXML::TMeshPart* TArray<IWoundManager::TWoundXML::TMeshPart>::Allocate(int);
// FUNCTION: SHH 0x10304250 ?MoveToNewBuffer@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823c3a08
template void TArray<IWoundManager::TWoundXML::TMeshPart>::MoveToNewBuffer();
// FUNCTION: SHH 0x103043c0 ??4?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823c01b8
template TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>& TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::operator=(TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget> const&);
// FUNCTION: SHH 0x103044a0 ?Add@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823bc698
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::Add(TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget> const&);
// FUNCTION: SHH 0x10304530 ?Allocate@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@CAPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ec98
template IWoundManager::TWoundXML::TCharacter::TRenderTarget* TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::Allocate(int);
// FUNCTION: SHH 0x10304580 ?MoveToNewBuffer@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823b9638
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::MoveToNewBuffer();
// FUNCTION: SHH 0x10304710 ??4?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823c5020
template TArray<IWoundManager::TWoundXML::TDamagablePart>& TArray<IWoundManager::TWoundXML::TDamagablePart>::operator=(TArray<IWoundManager::TWoundXML::TDamagablePart> const&);
// FUNCTION: SHH 0x103047f0 ?Add@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x823c4da0
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::Add(TArray<IWoundManager::TWoundXML::TDamagablePart> const&);
// FUNCTION: SHH 0x10304880 ?Allocate@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@CAPAUTDamagablePart@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ecc8
template IWoundManager::TWoundXML::TDamagablePart* TArray<IWoundManager::TWoundXML::TDamagablePart>::Allocate(int);
// FUNCTION: SHH 0x103048d0 ?MoveToNewBuffer@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823c49d8
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::MoveToNewBuffer();
// FUNCTION: SHH 0x10304a60 ?Allocate@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@CAPAUTWorldDecal@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ecf0
template IWoundManager::TWoundXML::TWorldDecal* TArray<IWoundManager::TWoundXML::TWorldDecal>::Allocate(int);
// FUNCTION: SHH 0x10304b30 ??$Add@PBUTWorldDecal@TWoundXML@IWoundManager@@@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEXPBUTWorldDecal@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::Add<IWoundManager::TWoundXML::TWorldDecal const*>(IWoundManager::TWoundXML::TWorldDecal const*, IWoundManager::TWoundXML::TWorldDecal const*);
// FUNCTION: SHH 0x10304d20 ?Allocate@?$TArray@UTSound@TWoundXML@IWoundManager@@@@CAPAUTSound@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ed20
template IWoundManager::TWoundXML::TSound* TArray<IWoundManager::TWoundXML::TSound>::Allocate(int);
// FUNCTION: SHH 0x10304df0 ??$Add@PBUTSound@TWoundXML@IWoundManager@@@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEXPBUTSound@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TSound>::Add<IWoundManager::TWoundXML::TSound const*>(IWoundManager::TWoundXML::TSound const*, IWoundManager::TWoundXML::TSound const*);
// FUNCTION: SHH 0x10304fe0 ?Allocate@?$TArray@UTFX@TWoundXML@IWoundManager@@@@CAPAUTFX@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ed50
template IWoundManager::TWoundXML::TFX* TArray<IWoundManager::TWoundXML::TFX>::Allocate(int);
// FUNCTION: SHH 0x103050f0 ??$Add@PBUTFX@TWoundXML@IWoundManager@@@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEXPBUTFX@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TFX>::Add<IWoundManager::TWoundXML::TFX const*>(IWoundManager::TWoundXML::TFX const*, IWoundManager::TWoundXML::TFX const*);
// FUNCTION: SHH 0x103051b0 ?Allocate@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@CAPAUTSeverConstraint@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ed78
template IWoundManager::TWoundXML::TSeverConstraint* TArray<IWoundManager::TWoundXML::TSeverConstraint>::Allocate(int);
// FUNCTION: SHH 0x10305280 ??$Add@PBUTSeverConstraint@TWoundXML@IWoundManager@@@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEXPBUTSeverConstraint@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::Add<IWoundManager::TWoundXML::TSeverConstraint const*>(IWoundManager::TWoundXML::TSeverConstraint const*, IWoundManager::TWoundXML::TSeverConstraint const*);
// FUNCTION: SHH 0x10305470 ?Allocate@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@CAPAUTChunk@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239eda0
template IWoundManager::TWoundXML::TChunk* TArray<IWoundManager::TWoundXML::TChunk>::Allocate(int);
// FUNCTION: SHH 0x10305540 ??$Add@PBUTChunk@TWoundXML@IWoundManager@@@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEXPBUTChunk@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TChunk>::Add<IWoundManager::TWoundXML::TChunk const*>(IWoundManager::TWoundXML::TChunk const*, IWoundManager::TWoundXML::TChunk const*);
// FUNCTION: SHH 0x10305730 ?Allocate@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@CAPAUTBillboard@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239edc8
template IWoundManager::TWoundXML::TBillboard* TArray<IWoundManager::TWoundXML::TBillboard>::Allocate(int);
// FUNCTION: SHH 0x10305800 ??$Add@PBUTBillboard@TWoundXML@IWoundManager@@@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEXPBUTBillboard@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TBillboard>::Add<IWoundManager::TWoundXML::TBillboard const*>(IWoundManager::TWoundXML::TBillboard const*, IWoundManager::TWoundXML::TBillboard const*);
// FUNCTION: SHH 0x103059f0 ?Allocate@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@CAPAUTCharacterDecal@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239edf0
template IWoundManager::TWoundXML::TCharacterDecal* TArray<IWoundManager::TWoundXML::TCharacterDecal>::Allocate(int);
// FUNCTION: SHH 0x10305ac0 ??$Add@PBUTCharacterDecal@TWoundXML@IWoundManager@@@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEXPBUTCharacterDecal@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::Add<IWoundManager::TWoundXML::TCharacterDecal const*>(IWoundManager::TWoundXML::TCharacterDecal const*, IWoundManager::TWoundXML::TCharacterDecal const*);
// FUNCTION: SHH 0x10305cb0 ?Allocate@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@CAPAUTSpawnGroup@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ee18
template IWoundManager::TWoundXML::TSpawnGroup* TArray<IWoundManager::TWoundXML::TSpawnGroup>::Allocate(int);
// FUNCTION: SHH 0x10305d80 ??$Add@PBUTSpawnGroup@TWoundXML@IWoundManager@@@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEXPBUTSpawnGroup@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::Add<IWoundManager::TWoundXML::TSpawnGroup const*>(IWoundManager::TWoundXML::TSpawnGroup const*, IWoundManager::TWoundXML::TSpawnGroup const*);
// FUNCTION: SHH 0x10305f70 ?Allocate@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@CAPAUTKillGroup@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ee48
template IWoundManager::TWoundXML::TKillGroup* TArray<IWoundManager::TWoundXML::TKillGroup>::Allocate(int);
// FUNCTION: SHH 0x10306040 ??$Add@PBUTKillGroup@TWoundXML@IWoundManager@@@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEXPBUTKillGroup@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TKillGroup>::Add<IWoundManager::TWoundXML::TKillGroup const*>(IWoundManager::TWoundXML::TKillGroup const*, IWoundManager::TWoundXML::TKillGroup const*);
// FUNCTION: SHH 0x10306230 ?Allocate@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@CAPAUTCharacter@TWoundXML@IWoundManager@@H@Z // FUNCTION: SHH360 0x8239ee70
template IWoundManager::TWoundXML::TCharacter* TArray<IWoundManager::TWoundXML::TCharacter>::Allocate(int);
// FUNCTION: SHH 0x10306280 ?MoveToNewBuffer@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823c5a38
template void TArray<IWoundManager::TWoundXML::TCharacter>::MoveToNewBuffer();
// FUNCTION: SHH 0x10306300 ??$Add@PBUTCharacter@TWoundXML@IWoundManager@@@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAEXPBUTCharacter@TWoundXML@IWoundManager@@0@Z
template void TArray<IWoundManager::TWoundXML::TCharacter>::Add<IWoundManager::TWoundXML::TCharacter const*>(IWoundManager::TWoundXML::TCharacter const*, IWoundManager::TWoundXML::TCharacter const*);
// FUNCTION: SHH 0x103064d0 ??$Add@PBQAUTDamage@TWoundXML@IWoundManager@@@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEXPBQAUTDamage@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823ae970
template void TArray<IWoundManager::TWoundXML::TDamage*>::Add<IWoundManager::TWoundXML::TDamage* const*>(IWoundManager::TWoundXML::TDamage* const*, IWoundManager::TWoundXML::TDamage* const*);
// FUNCTION: SHH 0x10306510 ?Erase@?$TArray@UTPart@IWoundManager@@@@QAEXPAUTPart@IWoundManager@@0@Z // FUNCTION: SHH360 0x823b5ce0
template void TArray<IWoundManager::TPart>::Erase(IWoundManager::TPart*, IWoundManager::TPart*);
// FUNCTION: SHH 0x103069e0 ?Reset@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823b2590
template void TArray<IWoundManager::TWoundXML::TDamage>::Reset();
// FUNCTION: SHH 0x10306aa0 ??$Add@PBUTDamage@TWoundXML@IWoundManager@@@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAEXPBUTDamage@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823c0258
template void TArray<IWoundManager::TWoundXML::TDamage>::Add<IWoundManager::TWoundXML::TDamage const*>(IWoundManager::TWoundXML::TDamage const*, IWoundManager::TWoundXML::TDamage const*);
// FUNCTION: SHH 0x10306bb0 ?Reset@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823b79f8
template void TArray<IWoundManager::TWoundXML::TMeshPart>::Reset();
// FUNCTION: SHH 0x10306c70 ??$Add@PBUTMeshPart@TWoundXML@IWoundManager@@@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAEXPBUTMeshPart@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823c3c30
template void TArray<IWoundManager::TWoundXML::TMeshPart>::Add<IWoundManager::TWoundXML::TMeshPart const*>(IWoundManager::TWoundXML::TMeshPart const*, IWoundManager::TWoundXML::TMeshPart const*);
// FUNCTION: SHH 0x10306dd0 ?Reset@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823b2620
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::Reset();
// FUNCTION: SHH 0x10306e90 ??$Add@PBUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAEXPBUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823badd0
template void TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget>::Add<IWoundManager::TWoundXML::TCharacter::TRenderTarget const*>(IWoundManager::TWoundXML::TCharacter::TRenderTarget const*, IWoundManager::TWoundXML::TCharacter::TRenderTarget const*);
// FUNCTION: SHH 0x10306ed0 ?Reset@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEXXZ // FUNCTION: SHH360 0x823bc8c8
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::Reset();
// FUNCTION: SHH 0x10306f90 ??$Add@PBUTDamagablePart@TWoundXML@IWoundManager@@@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAEXPBUTDamagablePart@TWoundXML@IWoundManager@@0@Z // FUNCTION: SHH360 0x823c4c00
template void TArray<IWoundManager::TWoundXML::TDamagablePart>::Add<IWoundManager::TWoundXML::TDamagablePart const*>(IWoundManager::TWoundXML::TDamagablePart const*, IWoundManager::TWoundXML::TDamagablePart const*);
// FUNCTION: SHH 0x10306fd0 ??4?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823b26b8
template TArray<IWoundManager::TWoundXML::TDamage*>& TArray<IWoundManager::TWoundXML::TDamage*>::operator=(TArray<IWoundManager::TWoundXML::TDamage*> const&);

// FUNCTION: SHH 0x102ecc10 ??_E?$TArray@UTDamage@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823b33e0
// FUNCTION: SHH 0x102ecd50 ??_G?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823b8ae8
// FUNCTION: SHH 0x102ece90 ??_G?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823b3430
// FUNCTION: SHH 0x102eced0 ??_E?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823bcc08
// FUNCTION: SHH 0x102ed010 ??_G?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9b18
// FUNCTION: SHH 0x102ed050 ??_E?$TArray@UTSound@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9b68
// FUNCTION: SHH 0x102ed090 ??_E?$TArray@UTFX@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9bb8
// FUNCTION: SHH 0x102ed0d0 ??_E?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9c08
// FUNCTION: SHH 0x102ed110 ??_G?$TArray@UTChunk@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9c58
// FUNCTION: SHH 0x102ed150 ??_E?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9ca8
// FUNCTION: SHH 0x102ed190 ??_E?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9cf8
// FUNCTION: SHH 0x102ed1d0 ??_G?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9d48
// FUNCTION: SHH 0x102ed210 ??_E?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9d98
// FUNCTION: SHH 0x102ed250 ??_E?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823c25f0
// FUNCTION: SHH 0x102ed2d0 ??_E?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9e38
// FUNCTION: SHH 0x102ed310 ??_E?$TArray@UTPart@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823b3480
// FUNCTION: SHH 0x102ed350 ??_E?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9e88
// FUNCTION: SHH 0x102ed390 ??_G?$TArray@UTWoundRenderTarget@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823b4cb0
// FUNCTION: SHH 0x102ed410 ??_G?$TArray@UTDamageChoice@IWoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823a9f28

// FUNCTION: SHH 0x103004b0 ?SetAllocLength@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEXH@Z // FUNCTION: SHH360 0x823bc260
template void TArray<IWoundManager::TWoundXML::TBillboard>::SetAllocLength(int);

// FUNCTION: SHH 0x102f8100 ?SetLength@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEXHABUTWorldDecal@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823b3618
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::SetLength(int, IWoundManager::TWoundXML::TWorldDecal const&);
// FUNCTION: SHH 0x102f8330 ?SetLength@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEXHABUTSound@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823b36f0
template void TArray<IWoundManager::TWoundXML::TSound>::SetLength(int, IWoundManager::TWoundXML::TSound const&);
// FUNCTION: SHH 0x102f8560 ?SetLength@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAEXHABUTFX@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823b37c8
template void TArray<IWoundManager::TWoundXML::TFX>::SetLength(int, IWoundManager::TWoundXML::TFX const&);
// FUNCTION: SHH 0x102f87f0 ?SetLength@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAEXHABUTSeverConstraint@TWoundXML@IWoundManager@@@Z // A retail referent still differs in the byte comparison. // FUNCTION: SHH360 0x823b3888
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::SetLength(int, IWoundManager::TWoundXML::TSeverConstraint const&);
// FUNCTION: SHH 0x102f8a20 ?SetLength@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAEXHABUTChunk@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823bfa88
template void TArray<IWoundManager::TWoundXML::TChunk>::SetLength(int, IWoundManager::TWoundXML::TChunk const&);
// FUNCTION: SHH 0x102f8c40 ?SetLength@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAEXHABUTBillboard@TWoundXML@IWoundManager@@@Z // A retail referent still differs in the byte comparison. // FUNCTION: SHH360 0x823bfb48
template void TArray<IWoundManager::TWoundXML::TBillboard>::SetLength(int, IWoundManager::TWoundXML::TBillboard const&);
// FUNCTION: SHH 0x102f8e70 ?SetLength@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEXHABUTCharacterDecal@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ba498
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::SetLength(int, IWoundManager::TWoundXML::TCharacterDecal const&);
// FUNCTION: SHH 0x102f90a0 ?SetLength@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAEXHABUTSpawnGroup@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823bfc08
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::SetLength(int, IWoundManager::TWoundXML::TSpawnGroup const&);
// FUNCTION: SHH 0x102f92d0 ?SetLength@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAEXHABUTKillGroup@TWoundXML@IWoundManager@@@Z // FUNCTION: SHH360 0x823ba558
template void TArray<IWoundManager::TWoundXML::TKillGroup>::SetLength(int, IWoundManager::TWoundXML::TKillGroup const&);
// FUNCTION: SHH 0x102fe3d0 ?SetAllocLength@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAEXH@Z // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823b1b98
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::SetAllocLength(int);
// FUNCTION: SHH 0x102fea30 ?SetAllocLength@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAEXH@Z // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823b1d60
template void TArray<IWoundManager::TWoundXML::TSound>::SetAllocLength(int);
// FUNCTION: SHH 0x10300af0 ?SetAllocLength@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAEXH@Z // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823b9150
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::SetAllocLength(int);
// FUNCTION: SHH 0x10304ab0 ?MoveToNewBuffer@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823b22f0
template void TArray<IWoundManager::TWoundXML::TWorldDecal>::MoveToNewBuffer();
// FUNCTION: SHH 0x10304d70 ?MoveToNewBuffer@?$TArray@UTSound@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823b2390
template void TArray<IWoundManager::TWoundXML::TSound>::MoveToNewBuffer();
// FUNCTION: SHH 0x10305030 ?MoveToNewBuffer@?$TArray@UTFX@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823b2430
template void TArray<IWoundManager::TWoundXML::TFX>::MoveToNewBuffer();
// FUNCTION: SHH 0x10305200 ?MoveToNewBuffer@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@AAEXXZ // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823b24c0
template void TArray<IWoundManager::TWoundXML::TSeverConstraint>::MoveToNewBuffer();
// FUNCTION: SHH 0x103054c0 ?MoveToNewBuffer@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@AAEXXZ // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823bc708
template void TArray<IWoundManager::TWoundXML::TChunk>::MoveToNewBuffer();
// FUNCTION: SHH 0x10305780 ?MoveToNewBuffer@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@AAEXXZ // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823bc798
template void TArray<IWoundManager::TWoundXML::TBillboard>::MoveToNewBuffer();
// FUNCTION: SHH 0x10305a40 ?MoveToNewBuffer@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@AAEXXZ // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823b96d8
template void TArray<IWoundManager::TWoundXML::TCharacterDecal>::MoveToNewBuffer();
// FUNCTION: SHH 0x10305d00 ?MoveToNewBuffer@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@AAEXXZ // The emitted instructions still differ from retail. // FUNCTION: SHH360 0x823bc828
template void TArray<IWoundManager::TWoundXML::TSpawnGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10305fc0 ?MoveToNewBuffer@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@AAEXXZ // FUNCTION: SHH360 0x823b9768
template void TArray<IWoundManager::TWoundXML::TKillGroup>::MoveToNewBuffer();

// Template instances and compiler-generated functions emitted by the recovered code.
// FUNCTION: SHH 0x102dfc10 ??1TXMLChunk@ChunkSystem@@QAE@XZ // FUNCTION: SHH360 0x823acb28
// FUNCTION: SHH 0x102dfd40 ??1TChunkMeshTemplate@ChunkSystem@@QAE@XZ // FUNCTION: SHH360 0x823ab090
// FUNCTION: SHH 0x102dfe10 ??1TChunkSetupProperties@ChunkSystem@@QAE@XZ // FUNCTION: SHH360 0x8239fa60
// FUNCTION: SHH 0x102dfe90 ??1TChunkEffectProperties@ChunkSystem@@QAE@XZ // FUNCTION: SHH360 0x8239bab0
// FUNCTION: SHH 0x102e2a80 ??$XML_Element@UTVector@@@TXMLPropertyFormatter@@QAEXPBDAAUTVector@@00@Z // FUNCTION: SHH360 0x823b6148
// FUNCTION: SHH 0x102e73f0 ??$XML_Element@UTMatrix4@@@TXMLPropertyFormatter@@QAEXPBDAAUTMatrix4@@00@Z // FUNCTION: SHH360 0x823ba070
// FUNCTION: SHH 0x102e8ee0 ??$XML_Element@UTXMLChunk@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLChunk@ChunkSystem@@00@Z // FUNCTION: SHH360 0x823b3208
// FUNCTION: SHH 0x102e91a0 ??$XML_Element@UTRectangle@@@TXMLPropertyFormatter@@QAEXPBDAAUTRectangle@@00@Z // FUNCTION: SHH360 0x823b6418
// FUNCTION: SHH 0x102e9360 ??$XML_Element@UTDamageLocation@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAUTDamageLocation@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823bba98
// FUNCTION: SHH 0x102e94a0 ??$XML_ElementList@UTDamage@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTDamage@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c3160
// FUNCTION: SHH 0x102e98a0 ??$XML_ElementList@UTDamagablePart@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c50b0
// FUNCTION: SHH 0x102e9aa0 ??$XML_ElementList@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c03a0
// FUNCTION: SHH 0x102eacd0 ??$XML_ElementList@UTWorldDecal@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c0440
// FUNCTION: SHH 0x102eaed0 ??$XML_ElementList@UTSound@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSound@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c04e0
// FUNCTION: SHH 0x102eb0d0 ??$XML_ElementList@UTFX@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTFX@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c0580
// FUNCTION: SHH 0x102eb2d0 ??$XML_ElementList@UTSeverConstraint@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c0620
// FUNCTION: SHH 0x102eb4d0 ??$XML_ElementList@UTChunk@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTChunk@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c2410
// FUNCTION: SHH 0x102eb6d0 ??$XML_ElementList@UTBillboard@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c24b0
// FUNCTION: SHH 0x102eb8d0 ??$XML_ElementList@UTCharacterDecal@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c06c0
// FUNCTION: SHH 0x102ebad0 ??$XML_ElementList@UTSpawnGroup@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c2550
// FUNCTION: SHH 0x102ebcd0 ??$XML_ElementList@UTKillGroup@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@H@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823c0760
// FUNCTION: SHH 0x102ebed0 ??$XML_ElementList@UTCharacter@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c6028
// FUNCTION: SHH 0x102ed450 ??$XML_Element@UTVector@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTVector@@11@Z // FUNCTION: SHH360 0x823b4dc8
// FUNCTION: SHH 0x102f07c0 ??$XML_Element@UTMatrix4@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTMatrix4@@11@Z // FUNCTION: SHH360 0x823b8b98
// FUNCTION: SHH 0x102f0a60 ??$XML_Element@UTXMLChunk@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLChunk@ChunkSystem@@11@Z // FUNCTION: SHH360 0x823b1900
// FUNCTION: SHH 0x102f0db0 ??$GetIntValue@I@@YAXAAIABUTString@@@Z // FUNCTION: SHH360 0x823a2e10
// FUNCTION: SHH 0x102f0e40 ??$XML_Element@UTRectangle@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRectangle@@11@Z // FUNCTION: SHH360 0x823b54a8
// FUNCTION: SHH 0x102f10e0 ??$XML_Element@UTDamageLocation@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTDamageLocation@TWoundXML@IWoundManager@@11@Z // FUNCTION: SHH360 0x823ba1b0
// FUNCTION: SHH 0x102fa010 ??$SerializeAttribute@I@TXMLPropNodeLink@@QAEXPBDABI@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823ae680
// FUNCTION: SHH 0x102fbfe0 ??0TChunkMeshTemplate@ChunkSystem@@QAE@ABU01@@Z // FUNCTION: SHH360 0x823b3db0
// FUNCTION: SHH 0x102fc1d0 ??0TChunkSetupProperties@ChunkSystem@@QAE@ABU01@@Z // FUNCTION: SHH360 0x823a3910
// FUNCTION: SHH 0x10303930 ??4TChunkMeshTemplate@ChunkSystem@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x823b4210
// FUNCTION: SHH 0x103039f0 ??4TSharedPhysicsProperties@ChunkSystem@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x8239ea60
// FUNCTION: SHH 0x10303a60 ??4TChunkSetupProperties@ChunkSystem@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x823a3f58
// FUNCTION: SHH 0x10303fc0 ??$UninitializedCopy@PAUTDamage@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTDamage@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823babd0
// FUNCTION: SHH 0x103042d0 ??$UninitializedCopy@PAUTMeshPart@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTMeshPart@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823c3808
// FUNCTION: SHH 0x10304640 ??$Move@PAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@PAU1234@@opt@@YAXPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823b7790
// FUNCTION: SHH 0x10304990 ??$Move@PAUTDamagablePart@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTDamagablePart@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823c47e8
// FUNCTION: SHH 0x10304b70 ??$UninitializedCopy@PAUTWorldDecal@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTWorldDecal@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823ae7d0
// FUNCTION: SHH 0x10304c40 ??$Move@PAUTWorldDecal@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTWorldDecal@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823ae800
// FUNCTION: SHH 0x10304e30 ??$UninitializedCopy@PAUTSound@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTSound@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823ae830
// FUNCTION: SHH 0x10304f00 ??$Move@PAUTSound@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTSound@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823ae860
// FUNCTION: SHH 0x10305130 ??$Move@PAUTFX@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTFX@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823ae8c0
// FUNCTION: SHH 0x103052c0 ??$UninitializedCopy@PAUTSeverConstraint@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTSeverConstraint@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823ae8f0
// FUNCTION: SHH 0x10305390 ??$Move@PAUTSeverConstraint@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTSeverConstraint@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823ae940
// FUNCTION: SHH 0x10305580 ??$UninitializedCopy@PAUTChunk@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTChunk@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823bac50
// FUNCTION: SHH 0x10305650 ??$Move@PAUTChunk@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTChunk@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823baca0
// FUNCTION: SHH 0x10305840 ??$UninitializedCopy@PAUTBillboard@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTBillboard@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823bacd0
// FUNCTION: SHH 0x10305910 ??$Move@PAUTBillboard@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTBillboard@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823bad20
// FUNCTION: SHH 0x10305b00 ??$UninitializedCopy@PAUTCharacterDecal@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTCharacterDecal@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823b77c0
// FUNCTION: SHH 0x10305bd0 ??$Move@PAUTCharacterDecal@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTCharacterDecal@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823b7810
// FUNCTION: SHH 0x10305dc0 ??$UninitializedCopy@PAUTSpawnGroup@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTSpawnGroup@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823bad50
// FUNCTION: SHH 0x10305e90 ??$Move@PAUTSpawnGroup@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTSpawnGroup@TWoundXML@IWoundManager@@00@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823bada0
// FUNCTION: SHH 0x10306080 ??$UninitializedCopy@PAUTKillGroup@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTKillGroup@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823b7840
// FUNCTION: SHH 0x10306150 ??$Move@PAUTKillGroup@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTKillGroup@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823b7890
// FUNCTION: SHH 0x10306340 ??$UninitializedCopy@PAUTCharacter@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTCharacter@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823c57f8
// FUNCTION: SHH 0x10306400 ??$Move@PAUTCharacter@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTCharacter@TWoundXML@IWoundManager@@00@Z // FUNCTION: SHH360 0x823c5848
// FUNCTION: SHH 0x10306600 ??$Move@PAUTWoundRenderTarget@IWoundManager@@PAU12@@opt@@YAXPAUTWoundRenderTarget@IWoundManager@@00@Z // FUNCTION: SHH360 0x823b9828
// FUNCTION: SHH 0x10306ae0 ??$MoveOpt@PAUTDamage@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTDamage@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z // The emitted function needs a retail comparison. // FUNCTION: SHH360 0x823b98a8
// FUNCTION: SHH 0x10306cb0 ??$MoveOpt@PAUTMeshPart@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTMeshPart@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z // STUB: SHH360 0x823c3458
// FUNCTION: SHH 0x103070b0 ??$MoveOpt@PAUTPart@IWoundManager@@PAU12@@detail@opt@@YAXPAUTPart@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x823b7a88
// FUNCTION: SHH 0x10307170 ??$placement_new@UTPart@IWoundManager@@U12@@@YAPAUTPart@IWoundManager@@PAXABU01@@Z // FUNCTION: SHH360 0x823b6118
// FUNCTION: SHH 0x10307240 ??$placement_new@UTWoundRenderTarget@IWoundManager@@U12@@@YAPAUTWoundRenderTarget@IWoundManager@@PAXABU01@@Z // FUNCTION: SHH360 0x823b6130
// FUNCTION: SHH 0x10307300 ??$placement_new@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@U1234@@@YAPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@PAXABU0123@@Z // FUNCTION: SHH360 0x823b4370
// FUNCTION: SHH 0x103073b0 ??$placement_new@UTDamagablePart@TWoundXML@IWoundManager@@U123@@@YAPAUTDamagablePart@TWoundXML@IWoundManager@@PAXABU012@@Z // FUNCTION: SHH360 0x823c4278
// FUNCTION: SHH 0x10307460 ??$placement_new@UTFX@TWoundXML@IWoundManager@@U123@@@YAPAUTFX@TWoundXML@IWoundManager@@PAXABU012@@Z // FUNCTION: SHH360 0x823ab060

// FUNCTION: SHH 0x102e28a0 ??C?$TResource@UTRndTexture@@@@QAEPAUTRndTexture@@XZ // FUNCTION: SHH360 0x8239c1a0
template TRndTexture* TResource<TRndTexture>::operator->();
// FUNCTION: SHH 0x10302620 ??$Serialize@UTWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823c61e8
template void TXMLPropertyTextStreamWriter::Serialize<IWoundManager::TWoundXML>(TXMLPropertyFormatter&, char const*, IWoundManager::TWoundXML&, TArchive&);
// FUNCTION: SHH 0x102e72a0 ??$XML_ChildValueList@UTIDString@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTIDString@@@@@Z // FUNCTION: SHH360 0x823b3178
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ChildValueList<TIDString>(char const*, TArray<TIDString>&);
// FUNCTION: SHH 0x102e8b60 ??$XML_Element@UTQuat@@@TXMLPropertyFormatter@@QAEXPBDAAUTQuat@@00@Z // FUNCTION: SHH360 0x823b6258
template void TXMLPropertyFormatter::XML_Element<TQuat>(char const*, TQuat&, char const*, char const*);
// FUNCTION: SHH 0x102e8d20 ??$XML_Element@UTAxisAngle@@@TXMLPropertyFormatter@@QAEXPBDAAUTAxisAngle@@00@Z // FUNCTION: SHH360 0x823b6338
template void TXMLPropertyFormatter::XML_Element<TAxisAngle>(char const*, TAxisAngle&, char const*, char const*);
// FUNCTION: SHH 0x102e96a0 ??$XML_ElementList@UTMeshPart@TWoundXML@IWoundManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@H@Z // FUNCTION: SHH360 0x823c40e8
template void TXMLPropertyFormatter::XML_ElementList<IWoundManager::TWoundXML::TMeshPart>(char const*, TArray<IWoundManager::TWoundXML::TMeshPart>&, int);
// FUNCTION: SHH 0x102eaae0 ??$XML_SerializeBinary@UTWoundXML@IWoundManager@@@TXMLDataLoader@@SA_NAAUTWoundXML@IWoundManager@@ABUTFileName@@@Z // FUNCTION: SHH360 0x823c6820
template bool TXMLDataLoader::XML_SerializeBinary<IWoundManager::TWoundXML>(IWoundManager::TWoundXML&, TFileName const&);
// FUNCTION: SHH 0x102ed6f0 ??$XML_Element@UTQuat@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTQuat@@11@Z // FUNCTION: SHH360 0x823b5078
template void TXMLPropertyTextStreamWriter::XML_Element<TQuat>(TXMLPropertyFormatter&, char const*, TQuat&, char const*, char const*);
// FUNCTION: SHH 0x102ed990 ??$XML_Element@UTAxisAngle@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAxisAngle@@11@Z // FUNCTION: SHH360 0x823b5290
template void TXMLPropertyTextStreamWriter::XML_Element<TAxisAngle>(TXMLPropertyFormatter&, char const*, TAxisAngle&, char const*, char const*);
// FUNCTION: SHH 0x102f01e0 ??$XML_ChildValueList@UTIDString@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIDString@@@@@Z // FUNCTION: SHH360 0x823b1600
template void TXMLPropertyTextStreamReader::XML_ChildValueList<TIDString>(TXMLPropertyFormatter&, char const*, TArray<TIDString>&);
// FUNCTION: SHH 0x102f0460 ??$XML_ChildValueList@UTIDString@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIDString@@@@@Z // FUNCTION: SHH360 0x823b17f8
template void TXMLPropertyBinaryStreamReader::XML_ChildValueList<TIDString>(TXMLPropertyFormatter&, char const*, TArray<TIDString>&);
// FUNCTION: SHH 0x102f0560 ??$XML_ChildValueList@UTIDString@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIDString@@@@@Z // FUNCTION: SHH360 0x823abb38
template void TXMLPropertyTextStreamWriter::XML_ChildValueList<TIDString>(TXMLPropertyFormatter&, char const*, TArray<TIDString>&);
// FUNCTION: SHH 0x102f0730 ??$XML_ChildValueList@UTIDString@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIDString@@@@@Z // FUNCTION: SHH360 0x823a34f0
template void TXMLPropertyBinaryStreamWriter::XML_ChildValueList<TIDString>(TXMLPropertyFormatter&, char const*, TArray<TIDString>&);
// FUNCTION: SHH 0x102f27a0 ??$Res_DeserializeBinary@UTWoundXML@IWoundManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x823c6918
template void* TXMLDataLoader::Res_DeserializeBinary<IWoundManager::TWoundXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x102f2cb0 ??$Res_DeserializeText@UTWoundXML@IWoundManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x823c6cf0
template void* TXMLDataLoader::Res_DeserializeText<IWoundManager::TWoundXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x102f31e0 ??$XML_SerializeBinary@UTWoundXML@IWoundManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTWoundXML@IWoundManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823c64f8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<IWoundManager::TWoundXML>(IWoundManager::TWoundXML&, TArchive&);
// FUNCTION: SHH 0x102fa1b0 ??$XML_DeserializeBinary@UTWoundXML@IWoundManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTWoundXML@IWoundManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823c65d8
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<IWoundManager::TWoundXML>(IWoundManager::TWoundXML&, TArchive&);
// FUNCTION: SHH 0x102fa400 ??$XML_DeserializeText@UTWoundXML@IWoundManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTWoundXML@IWoundManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x823c6c28
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IWoundManager::TWoundXML>(char const*, IWoundManager::TWoundXML&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x102fa530 ??$Serialize@UTWoundXML@IWoundManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTWoundXML@IWoundManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823c6330
template void TXMLPropertyFormatter::Serialize<IWoundManager::TWoundXML>(char const*, IWoundManager::TWoundXML&, TArchive&);
// FUNCTION: SHH 0x10302530 ??$XML_DeserializeText@UTWoundXML@IWoundManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTWoundXML@IWoundManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x823c6760
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IWoundManager::TWoundXML>(char const*, IWoundManager::TWoundXML&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10306690 ??$Deserialize@UTWoundXML@IWoundManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTWoundXML@IWoundManager@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x823c63c8
template void TXMLPropertyFormatter::Deserialize<IWoundManager::TWoundXML>(char const*, IWoundManager::TWoundXML&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x102e9d20 ??$XML_Deserialize@UTWoundXML@IWoundManager@@@TXMLDataLoader@@SA_NPBDAAUTWoundXML@IWoundManager@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x823c6e10
template bool TXMLDataLoader::XML_Deserialize<IWoundManager::TWoundXML>(const char*, IWoundManager::TWoundXML&, const TFileName&, bool);
// FUNCTION: SHH 0x102f2940 ??$XML_DeserializeDelegate@UTWoundXML@IWoundManager@@@TXMLDataLoader@@SA_NPBDAAUTWoundXML@IWoundManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x8239dfa8
template bool TXMLDataLoader::XML_DeserializeDelegate<IWoundManager::TWoundXML>(const char*, IWoundManager::TWoundXML&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x102f2e70 ??$XML_SerializeBinaryOnlyIfNeeded@UTWoundXML@IWoundManager@@@TXMLDataLoader@@SAXAAUTWoundXML@IWoundManager@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x823c6a18
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<IWoundManager::TWoundXML>(IWoundManager::TWoundXML&, const TFileName&, unsigned int);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8239b268 ?IsNonZero@TVector@@QBA_NXZ
// FUNCTION: SHH360 0x8239b460 ?Matrix3Transform@@YAXPAUTVector@@PBUTMatrix3@@PBU1@HH@Z
// FUNCTION: SHH360 0x8239b468 ?Matrix4Transform@@YAXPAUTVector@@PBUTMatrix4@@PBU1@HH@Z
// FUNCTION: SHH360 0x8239b470 ??0TMatrix4x4@@QAA@XZ
// FUNCTION: SHH360 0x8239b4d0 ??0TQuat@@QAA@MMMM@Z
// FUNCTION: SHH360 0x8239b640 ?XML_SerializationDelegate@@YAXAAUTString@@I@Z
// FUNCTION: SHH360 0x8239b650 ?Kill@TChunk@ChunkSystem@@QAAXXZ
// FUNCTION: SHH360 0x8239b688 ?EnableTimer@TChunk@ChunkSystem@@QAAX_N@Z
// FUNCTION: SHH360 0x8239b6f0 ??4TGMMeshSpec@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8239b7d8 ?Inst@TSpawningChunk@ChunkSystem@@QAAPAUTChunk@2@XZ
// FUNCTION: SHH360 0x8239b7e0 ?GetActiveChunkList@IChunkSystemManager@ChunkSystem@@QAAABU?$TArray@PAUTChunk@ChunkSystem@@@@XZ
// FUNCTION: SHH360 0x8239b7e8 ?Instance@IChunkSystemManager@ChunkSystem@@SAPAU12@XZ
// FUNCTION: SHH360 0x8239b870 ?IsActive@TFXHandle@@QBA_NXZ
// FUNCTION: SHH360 0x8239b878 ?GetID@TFXHandle@@QBAIXZ
// FUNCTION: SHH360 0x8239b880 ?NumFrames@TRndTexture@@QBAGXZ
// FUNCTION: SHH360 0x8239b888 ?GetFPS@TRndTexture@@QBAIXZ
// FUNCTION: SHH360 0x8239b890 ?SetFrame@TRndTexture@@QAAXI@Z
// FUNCTION: SHH360 0x8239b8a8 ?GetType@TRndMaterial@@QAA?AW4TRndMaterialType@@XZ
// FUNCTION: SHH360 0x8239b8b0 ?GetNumTextures@TRndMaterial@@QBAGXZ
// FUNCTION: SHH360 0x8239b950 ?GetShaderTextureMatrix@TRndCamera@@QAAABUTMatrix4x4@@XZ
// FUNCTION: SHH360 0x8239b998 ?GetNumGeometries@TRndMesh@@QBAGXZ
// FUNCTION: SHH360 0x8239b9a0 ?DebugText3D@TRndFont@@SAXPAUTRndCamera@@PBDABUTVector@@ABUTRGBA@@@Z
// FUNCTION: SHH360 0x8239baa8 ??1TSharedPhysicsProperties@ChunkSystem@@QAA@XZ
// FUNCTION: SHH360 0x8239bf78 ??1?$TScriptDefTemplate@UIWoundManager@@@@UAA@XZ
// FUNCTION: SHH360 0x8239c270 ?GetPtr@?$TResource@UTRndMaterial@@@@QAAPAUTRndMaterial@@XZ
// FUNCTION: SHH360 0x8239c2b0 ??0?$TScriptDefTemplate@UIWoundManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x8239c430 ??I?$TRndMergeableFlags@I@@QBAII@Z
// FUNCTION: SHH360 0x8239c498 ?OnHeapSwitch@?$TArray@_N@@UAAXXZ
// FUNCTION: SHH360 0x8239c4b8 ?Length@?$TArray@_N@@QBAHXZ
// FUNCTION: SHH360 0x8239c538 ?Length@?$TArray@PAUTChunk@ChunkSystem@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c600 ?Length@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c680 ?Length@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c700 ?Length@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c780 ?Length@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c800 ?Length@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c880 ?Length@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c900 ?Length@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239c980 ?Length@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239ca00 ?Length@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239ca80 ?Length@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cb00 ?Length@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cb80 ?Length@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cc00 ?Length@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cc80 ?Length@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cd00 ?Length@?$TArray@PAUTInstance@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cd80 ?Length@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239ce00 ?Length@?$TArray@UTPart@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239ce80 ?Length@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cf00 ?Length@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239cf08 ??0?$TArray@PAUTPart@IWoundManager@@@@QAA@XZ
// FUNCTION: SHH360 0x8239cf80 ?Length@?$TArray@PAUTPart@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239d000 ?Length@?$TArray@UTDamageChoice@IWoundManager@@@@QBAHXZ
// FUNCTION: SHH360 0x8239d008 ?IsPtrType@?$type_utils@PAUTChunk@ChunkSystem@@@@SA_NXZ
// FUNCTION: SHH360 0x8239d010 ?IsInGlobalHeap@?$type_utils@PAUTChunk@ChunkSystem@@@@SA_NPBUTChunk@ChunkSystem@@@Z
// FUNCTION: SHH360 0x8239d018 ?IsPtrType@?$type_utils@PAUTInstance@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239d020 ?IsInGlobalHeap@?$type_utils@PAUTInstance@IWoundManager@@@@SA_NPBUTInstance@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239d028 ?IsPtrType@?$type_utils@PAUTDamage@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239d030 ?IsInGlobalHeap@?$type_utils@PAUTDamage@TWoundXML@IWoundManager@@@@SA_NPBUTDamage@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239d038 ?IsPtrType@?$type_utils@PAUTCharacter@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239d040 ?IsInGlobalHeap@?$type_utils@PAUTCharacter@TWoundXML@IWoundManager@@@@SA_NPBUTCharacter@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239d048 ?IsPtrType@?$type_utils@PAUTPart@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239d050 ?IsInGlobalHeap@?$type_utils@PAUTPart@IWoundManager@@@@SA_NPBUTPart@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239d058 ?IsPtrType@?$type_utils@UTDamageChoice@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239d060 ?IsInGlobalHeap@?$type_utils@UTDamageChoice@IWoundManager@@@@SA_NABUTDamageChoice@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239d068 ?Begin@?$TArray@_N@@QAAPA_NXZ
// FUNCTION: SHH360 0x8239d070 ?End@?$TArray@_N@@QAAPA_NXZ
// FUNCTION: SHH360 0x8239d080 ?At@?$TArray@_N@@QAAAA_NH@Z
// FUNCTION: SHH360 0x8239d108 ?Begin@?$TArray@PAUTChunk@ChunkSystem@@@@QAAPAPAUTChunk@ChunkSystem@@XZ
// FUNCTION: SHH360 0x8239d110 ?End@?$TArray@PAUTChunk@ChunkSystem@@@@QAAPAPAUTChunk@ChunkSystem@@XZ
// FUNCTION: SHH360 0x8239d1b0 ?Begin@?$TArray@UTIDString@@@@QBAPBUTIDString@@XZ
// FUNCTION: SHH360 0x8239d1b8 ?End@?$TArray@UTIDString@@@@QBAPBUTIDString@@XZ
// FUNCTION: SHH360 0x8239d260 ?Begin@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAAPAUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d268 ?End@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAAPAUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d308 ?Begin@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAAPAUTMeshPart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d310 ?End@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAAPAUTMeshPart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d3b0 ?Begin@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAAPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d3b8 ?End@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAAPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d468 ?Begin@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAAPAUTDamagablePart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d470 ?End@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAAPAUTDamagablePart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d510 ?Begin@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAAPAUTWorldDecal@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d518 ?End@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAAPAUTWorldDecal@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d5c8 ?Begin@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAAPAUTSound@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d5d0 ?End@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAAPAUTSound@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d680 ?Begin@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAAPAUTFX@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d688 ?End@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAAPAUTFX@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d728 ?Begin@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAAPAUTSeverConstraint@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d730 ?End@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAAPAUTSeverConstraint@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d7d0 ?Begin@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAAPAUTChunk@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d7d8 ?End@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAAPAUTChunk@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d878 ?Begin@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAAPAUTBillboard@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d880 ?End@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAAPAUTBillboard@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d920 ?Begin@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAAPAUTCharacterDecal@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d928 ?End@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAAPAUTCharacterDecal@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d9c8 ?Begin@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAAPAUTSpawnGroup@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239d9d0 ?End@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAAPAUTSpawnGroup@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239da80 ?Begin@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAAPAUTKillGroup@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239da88 ?End@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAAPAUTKillGroup@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239db28 ?Begin@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAAPAUTCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239db30 ?End@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAAPAUTCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239dbd0 ?Begin@?$TArray@PAUTInstance@IWoundManager@@@@QAAPAPAUTInstance@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239dbd8 ?End@?$TArray@PAUTInstance@IWoundManager@@@@QAAPAPAUTInstance@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239dc78 ?Begin@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAAPAPAUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239dc80 ?End@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAAPAPAUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239dd20 ?Begin@?$TArray@UTPart@IWoundManager@@@@QAAPAUTPart@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239dd28 ?End@?$TArray@UTPart@IWoundManager@@@@QAAPAUTPart@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239ddc8 ?Begin@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAAPAPAUTCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239ddd0 ?Begin@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QBAPBQAUTCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239ddd8 ?End@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAAPAPAUTCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239ddf0 ?End@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QBAPBQAUTCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239de90 ?Begin@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAAPAUTWoundRenderTarget@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239de98 ?End@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAAPAUTWoundRenderTarget@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239df38 ??$XML_Attr@I@TXMLPropertyBinaryStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAI@Z
// FUNCTION: SHH360 0x8239df70 ??$XML_Attr@I@TXMLPropertyBinaryStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAI@Z
// FUNCTION: SHH360 0x8239e108 ?Begin@?$TArray@PAUTPart@IWoundManager@@@@QAAPAPAUTPart@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e110 ?End@?$TArray@PAUTPart@IWoundManager@@@@QAAPAPAUTPart@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e1b0 ?Begin@?$TArray@UTDamageChoice@IWoundManager@@@@QAAPAUTDamageChoice@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e1b8 ?End@?$TArray@UTDamageChoice@IWoundManager@@@@QAAPAUTDamageChoice@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e258 ?IsPtrType@?$type_utils@UTPart@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239e260 ?IsInGlobalHeap@?$type_utils@UTPart@IWoundManager@@@@SA_NABUTPart@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239e268 ?IsPtrType@?$type_utils@UTWoundRenderTarget@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239e270 ?IsInGlobalHeap@?$type_utils@UTWoundRenderTarget@IWoundManager@@@@SA_NABUTWoundRenderTarget@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239e278 ??$DestroyOpt@PA_N@detail@opt@@YAXPA_N0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e2a8 ??$DestroyOpt@PAPAUTChunk@ChunkSystem@@@detail@opt@@YAXPAPAUTChunk@ChunkSystem@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e2b0 ??$DestroyOpt@PAUTWorldDecal@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTWorldDecal@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e310 ??$DestroyOpt@PAUTSound@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTSound@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e370 ??$DestroyOpt@PAUTFX@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTFX@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e3d0 ??$DestroyOpt@PAUTSeverConstraint@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTSeverConstraint@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e430 ??$DestroyOpt@PAUTChunk@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTChunk@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e490 ??$DestroyOpt@PAUTBillboard@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTBillboard@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e4f0 ??$DestroyOpt@PAUTCharacterDecal@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTCharacterDecal@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e550 ??$DestroyOpt@PAUTSpawnGroup@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTSpawnGroup@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e5b0 ??$DestroyOpt@PAUTKillGroup@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTKillGroup@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e638 ??$DestroyOpt@PAPAUTInstance@IWoundManager@@@detail@opt@@YAXPAPAUTInstance@IWoundManager@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e668 ??$DestroyOpt@PAPAUTDamage@TWoundXML@IWoundManager@@@detail@opt@@YAXPAPAUTDamage@TWoundXML@IWoundManager@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e698 ??$DestroyOpt@PAPAUTCharacter@TWoundXML@IWoundManager@@@detail@opt@@YAXPAPAUTCharacter@TWoundXML@IWoundManager@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e6a0 ??$XML_SerializationDelegate@UTXMLChunk@ChunkSystem@@@@YAXAAUTXMLChunk@ChunkSystem@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8239e6d0 ??$DestroyOpt@PAPAUTPart@IWoundManager@@@detail@opt@@YAXPAPAUTPart@IWoundManager@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e700 ??$DestroyOpt@PAUTDamageChoice@IWoundManager@@@detail@opt@@YAXPAUTDamageChoice@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8239e708 ??0TRTTI@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x8239e718 ?Allocate@?$TArray@_N@@CAPA_NH@Z
// FUNCTION: SHH360 0x8239e740 ??$UninitializedCopyOpt@PAPAUTChunk@ChunkSystem@@PAPAU12@@detail@opt@@YAXPAPAUTChunk@ChunkSystem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e768 ?Back@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAAAAUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e820 ?Back@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAAAAUTMeshPart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e830 ?Back@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAAAAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e840 ?Back@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAAAAUTDamagablePart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e850 ?Back@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAAAAUTWorldDecal@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e860 ?Back@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAAAAUTSound@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e870 ?Back@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAAAAUTFX@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e880 ?Back@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAAAAUTSeverConstraint@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e890 ?Back@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAAAAUTChunk@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e8a0 ?Back@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAAAAUTBillboard@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e8b0 ?Back@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAAAAUTCharacterDecal@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e8c0 ?Back@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAAAAUTSpawnGroup@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e8d0 ?Back@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAAAAUTKillGroup@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e8e0 ?Back@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAAAAUTCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239e8f0 ??$UninitializedCopyOpt@PAPAUTInstance@IWoundManager@@PAPAU12@@detail@opt@@YAXPAPAUTInstance@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e918 ??$UninitializedCopyOpt@PAPAUTDamage@TWoundXML@IWoundManager@@PAPAU123@@detail@opt@@YAXPAPAUTDamage@TWoundXML@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e968 ??$UninitializedCopyOpt@PAPAUTCharacter@TWoundXML@IWoundManager@@PAPAU123@@detail@opt@@YAXPAPAUTCharacter@TWoundXML@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e9b8 ??$Serialize@UTWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8239e9d0 ??$UninitializedCopyOpt@PAPAUTPart@IWoundManager@@PAPAU12@@detail@opt@@YAXPAPAUTPart@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239e9f8 ??4TDamageLocation@TWoundXML@IWoundManager@@QAAAAU012@ABU012@@Z
// FUNCTION: SHH360 0x8239ea58 ??4TRTTI@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8239eac0 ??4TChunkEffectProperties@ChunkSystem@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x8239eb08 ?IsPtrType@?$type_utils@UTDamage@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb10 ?IsInGlobalHeap@?$type_utils@UTDamage@TWoundXML@IWoundManager@@@@SA_NABUTDamage@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb18 ?IsPtrType@?$type_utils@UTMeshPart@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb20 ?IsInGlobalHeap@?$type_utils@UTMeshPart@TWoundXML@IWoundManager@@@@SA_NABUTMeshPart@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb28 ?IsPtrType@?$type_utils@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb30 ?IsInGlobalHeap@?$type_utils@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@SA_NABUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb38 ?IsPtrType@?$type_utils@UTDamagablePart@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb40 ?IsInGlobalHeap@?$type_utils@UTDamagablePart@TWoundXML@IWoundManager@@@@SA_NABUTDamagablePart@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb48 ?IsPtrType@?$type_utils@UTWorldDecal@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb50 ?IsInGlobalHeap@?$type_utils@UTWorldDecal@TWoundXML@IWoundManager@@@@SA_NABUTWorldDecal@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb58 ?IsPtrType@?$type_utils@UTSound@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb60 ?IsInGlobalHeap@?$type_utils@UTSound@TWoundXML@IWoundManager@@@@SA_NABUTSound@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb68 ?IsPtrType@?$type_utils@UTFX@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb70 ?IsInGlobalHeap@?$type_utils@UTFX@TWoundXML@IWoundManager@@@@SA_NABUTFX@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb78 ?IsPtrType@?$type_utils@UTSeverConstraint@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb80 ?IsInGlobalHeap@?$type_utils@UTSeverConstraint@TWoundXML@IWoundManager@@@@SA_NABUTSeverConstraint@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb88 ?IsPtrType@?$type_utils@UTChunk@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eb90 ?IsInGlobalHeap@?$type_utils@UTChunk@TWoundXML@IWoundManager@@@@SA_NABUTChunk@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eb98 ?IsPtrType@?$type_utils@UTBillboard@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239eba0 ?IsInGlobalHeap@?$type_utils@UTBillboard@TWoundXML@IWoundManager@@@@SA_NABUTBillboard@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239eba8 ?IsPtrType@?$type_utils@UTCharacterDecal@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239ebb0 ?IsInGlobalHeap@?$type_utils@UTCharacterDecal@TWoundXML@IWoundManager@@@@SA_NABUTCharacterDecal@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239ebb8 ?IsPtrType@?$type_utils@UTSpawnGroup@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239ebc0 ?IsInGlobalHeap@?$type_utils@UTSpawnGroup@TWoundXML@IWoundManager@@@@SA_NABUTSpawnGroup@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239ebc8 ?IsPtrType@?$type_utils@UTKillGroup@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239ebd0 ?IsInGlobalHeap@?$type_utils@UTKillGroup@TWoundXML@IWoundManager@@@@SA_NABUTKillGroup@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239ebd8 ?IsPtrType@?$type_utils@UTCharacter@TWoundXML@IWoundManager@@@@SA_NXZ
// FUNCTION: SHH360 0x8239ebe0 ?IsInGlobalHeap@?$type_utils@UTCharacter@TWoundXML@IWoundManager@@@@SA_NABUTCharacter@TWoundXML@IWoundManager@@@Z
// FUNCTION: SHH360 0x8239ebe8 ??$UninitializedCopyOpt@PA_NPA_N@detail@opt@@YAXPA_N00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239ec10 ??$MoveOpt@_N@detail@opt@@YAXPA_N00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239ec28 ??$MoveOpt@PAUTChunk@ChunkSystem@@@detail@opt@@YAXPAPAUTChunk@ChunkSystem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239ee98 ??$MoveOpt@PAUTInstance@IWoundManager@@@detail@opt@@YAXPAPAUTInstance@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239eeb8 ?Begin@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QBAPBQAUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239eec0 ?End@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QBAPBQAUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239eed8 ??$MoveOpt@PAUTDamage@TWoundXML@IWoundManager@@@detail@opt@@YAXPAPAUTDamage@TWoundXML@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239eef8 ??$MoveOpt@PAUTCharacter@TWoundXML@IWoundManager@@@detail@opt@@YAXPAPAUTCharacter@TWoundXML@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239ef18 ??$MoveOpt@PAUTPart@IWoundManager@@@detail@opt@@YAXPAPAUTPart@IWoundManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8239ef38 ??$placement_new@UTDamageChoice@IWoundManager@@U12@@@YAPAUTDamageChoice@IWoundManager@@PAXABU01@@Z
// FUNCTION: SHH360 0x8239ef70 ?Begin@?$TArray@U?$TResource@UTRndMaterial@@@@@@QBAPBU?$TResource@UTRndMaterial@@@@XZ
// FUNCTION: SHH360 0x8239ef78 ?End@?$TArray@U?$TResource@UTRndMaterial@@@@@@QBAPBU?$TResource@UTRndMaterial@@@@XZ
// FUNCTION: SHH360 0x8239ef90 ?Begin@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QBAPBUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239ef98 ?End@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QBAPBUTDamage@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239efb0 ?Begin@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QBAPBUTMeshPart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239efb8 ?End@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QBAPBUTMeshPart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239efd0 ?Begin@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QBAPBUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239efd8 ?End@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QBAPBUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239eff8 ?Begin@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QBAPBUTDamagablePart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239f000 ?End@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QBAPBUTDamagablePart@TWoundXML@IWoundManager@@XZ
// FUNCTION: SHH360 0x8239f018 ??$Deserialize@UTWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8239f030 ??$Deserialize@UTWoundXML@IWoundManager@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8239f048 ??$Deserialize@UTWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8239f060 ??0TMatrix4x4@@QAA@_N@Z
// FUNCTION: SHH360 0x8239f1a0 ?GetNumMeshes@TChunkMeshTemplate@ChunkSystem@@QBAHXZ
// FUNCTION: SHH360 0x8239f460 ??0Instruction@TRndTextureProcedure_ProjectedDamage@@QAA@U?$TResource@UTRndTexture@@@@UTRectangle@@W4TRndFinalBlendType@@@Z
// FUNCTION: SHH360 0x8239f4a0 ??0Instruction@TRndTextureProcedure_ProjectedDamage@@QAA@U?$TResource@UTRndTexture@@@@ABUTMatrix4x4@@MMW4TRndFinalBlendType@@@Z
// FUNCTION: SHH360 0x8239f4f0 ??0Instruction@TRndTextureProcedure_ProjectedDamage@@QAA@ABUTColor@@@Z
// FUNCTION: SHH360 0x823a2d88 ??I?$TRndThreadSafeMergeableFlags@I@@QBAII@Z
// FUNCTION: SHH360 0x823a2e08 ??A?$TArray@_N@@QAAAA_NH@Z
// FUNCTION: SHH360 0x823a2ea0 ??A?$TArray@PAUTChunk@ChunkSystem@@@@QAAAAPAUTChunk@ChunkSystem@@H@Z
// FUNCTION: SHH360 0x823a2ea8 ??A?$TArray@U?$TResource@UTRndMaterial@@@@@@QAAAAU?$TResource@UTRndMaterial@@@@H@Z
// FUNCTION: SHH360 0x823a2eb0 ??A?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAAAAUTDamage@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2eb8 ??A?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAAAAUTMeshPart@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ec0 ??A?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAAAAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ec8 ??A?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAAAAUTDamagablePart@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ed0 ??A?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAAAAUTWorldDecal@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ed8 ??A?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAAAAUTSound@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ee0 ??A?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAAAAUTFX@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ee8 ??A?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAAAAUTSeverConstraint@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ef0 ??A?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAAAAUTChunk@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2ef8 ??A?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAAAAUTBillboard@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f00 ??A?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAAAAUTCharacterDecal@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f08 ??A?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAAAAUTSpawnGroup@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f10 ??A?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAAAAUTKillGroup@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f18 ??A?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAAAAUTCharacter@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f20 ??A?$TArray@PAUTInstance@IWoundManager@@@@QAAAAPAUTInstance@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f28 ??A?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAAAAPAUTDamage@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f30 ??A?$TArray@UTPart@IWoundManager@@@@QAAAAUTPart@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f38 ??A?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAAAAPAUTCharacter@TWoundXML@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a2f40 ??A?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAAAAUTWoundRenderTarget@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a32c8 ??A?$TArray@PAUTPart@IWoundManager@@@@QAAAAPAUTPart@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a32d0 ?IsEmpty@?$TArray@UTDamageChoice@IWoundManager@@@@QBA_NXZ
// FUNCTION: SHH360 0x823a32f0 ??A?$TArray@UTDamageChoice@IWoundManager@@@@QAAAAUTDamageChoice@IWoundManager@@H@Z
// FUNCTION: SHH360 0x823a32f8 ??$Destroy@PA_N@opt@@YAXPA_N0@Z
// FUNCTION: SHH360 0x823a3300 ??$Destroy@PAPAUTChunk@ChunkSystem@@@opt@@YAXPAPAUTChunk@ChunkSystem@@0@Z
// FUNCTION: SHH360 0x823a3308 ??$Destroy@PAUTWorldDecal@TWoundXML@IWoundManager@@@opt@@YAXPAUTWorldDecal@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3338 ??$Destroy@PAUTSound@TWoundXML@IWoundManager@@@opt@@YAXPAUTSound@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3368 ??$Destroy@PAUTFX@TWoundXML@IWoundManager@@@opt@@YAXPAUTFX@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3398 ??$Destroy@PAUTSeverConstraint@TWoundXML@IWoundManager@@@opt@@YAXPAUTSeverConstraint@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a33c8 ??$Destroy@PAUTChunk@TWoundXML@IWoundManager@@@opt@@YAXPAUTChunk@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a33f8 ??$Destroy@PAUTBillboard@TWoundXML@IWoundManager@@@opt@@YAXPAUTBillboard@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3428 ??$Destroy@PAUTCharacterDecal@TWoundXML@IWoundManager@@@opt@@YAXPAUTCharacterDecal@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3458 ??$Destroy@PAUTSpawnGroup@TWoundXML@IWoundManager@@@opt@@YAXPAUTSpawnGroup@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3488 ??$Destroy@PAUTKillGroup@TWoundXML@IWoundManager@@@opt@@YAXPAUTKillGroup@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a34b8 ??$Destroy@PAPAUTInstance@IWoundManager@@@opt@@YAXPAPAUTInstance@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a34c0 ??$Destroy@PAPAUTDamage@TWoundXML@IWoundManager@@@opt@@YAXPAPAUTDamage@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a34c8 ?Back@?$TArray@UTPart@IWoundManager@@@@QAAAAUTPart@IWoundManager@@XZ
// FUNCTION: SHH360 0x823a34d8 ??$Destroy@PAPAUTCharacter@TWoundXML@IWoundManager@@@opt@@YAXPAPAUTCharacter@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a34e0 ?Back@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAAAAUTWoundRenderTarget@IWoundManager@@XZ
// FUNCTION: SHH360 0x823a35c8 ??$XML_Element@UTXMLChunk@ChunkSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLChunk@ChunkSystem@@11@Z
// FUNCTION: SHH360 0x823a3620 ??$XML_Element@UTXMLChunk@ChunkSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLChunk@ChunkSystem@@11@Z
// FUNCTION: SHH360 0x823a3628 ??$XML_Element@UTXMLChunk@ChunkSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLChunk@ChunkSystem@@11@Z
// FUNCTION: SHH360 0x823a3630 ??$Destroy@PAPAUTPart@IWoundManager@@@opt@@YAXPAPAUTPart@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3638 ??$Destroy@PAUTDamageChoice@IWoundManager@@@opt@@YAXPAUTDamageChoice@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823a3640 ??$UninitializedCopy@PAPAUTChunk@ChunkSystem@@PAPAU12@@opt@@YAXPAPAUTChunk@ChunkSystem@@00@Z
// FUNCTION: SHH360 0x823a3668 ??$UninitializedCopy@PAPAUTInstance@IWoundManager@@PAPAU12@@opt@@YAXPAPAUTInstance@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a3690 ??$UninitializedCopy@PAPAUTDamage@TWoundXML@IWoundManager@@PAPAU123@@opt@@YAXPAPAUTDamage@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a36b8 ??$UninitializedCopy@PAPAUTCharacter@TWoundXML@IWoundManager@@PAPAU123@@opt@@YAXPAPAUTCharacter@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a36e0 ??$UninitializedCopy@PAPAUTPart@IWoundManager@@PAPAU12@@opt@@YAXPAPAUTPart@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a3708 ??0TDamageLocation@TWoundXML@IWoundManager@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x823a3a10 ??$UninitializedCopy@PA_NPA_N@opt@@YAXPA_N00@Z
// FUNCTION: SHH360 0x823a3a38 ??$Move@PA_NPA_N@opt@@YAXPA_N00@Z
// FUNCTION: SHH360 0x823a3af8 ??$Move@PAPAUTChunk@ChunkSystem@@PAPAU12@@opt@@YAXPAPAUTChunk@ChunkSystem@@00@Z
// FUNCTION: SHH360 0x823a3b18 ??$Move@PAPAUTInstance@IWoundManager@@PAPAU12@@opt@@YAXPAPAUTInstance@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a3be0 ??$Move@PAPAUTDamage@TWoundXML@IWoundManager@@PAPAU123@@opt@@YAXPAPAUTDamage@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a3c00 ??$Move@PAPAUTCharacter@TWoundXML@IWoundManager@@PAPAU123@@opt@@YAXPAPAUTCharacter@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a3cc8 ??$Move@PAPAUTPart@IWoundManager@@PAPAU12@@opt@@YAXPAPAUTPart@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823a3db0 ??$UninitializedCopyOpt@PAUTDamageChoice@IWoundManager@@PAU12@@detail@opt@@YAXPAUTDamageChoice@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823a4050 ??$MoveOpt@PAUTDamageChoice@IWoundManager@@PAU12@@detail@opt@@YAXPAUTDamageChoice@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823a42f8 ?XML_DeserializationDelegate@@YAXAAIABUTString@@@Z
// FUNCTION: SHH360 0x823a4300 ??1TSeverConstraintInstance@IWoundManager@@UAA@XZ
// FUNCTION: SHH360 0x823a4330 ??1TSpawnGroupInstance@IWoundManager@@UAA@XZ
// FUNCTION: SHH360 0x823a4348 ??1TKillGroupInstance@IWoundManager@@UAA@XZ
// FUNCTION: SHH360 0x823a4360 ??1TSoundInstance@IWoundManager@@UAA@XZ
// FUNCTION: SHH360 0x823a4378 ??1TCharacterDecalInstance@IWoundManager@@UAA@XZ
// FUNCTION: SHH360 0x823a4570 ?IsGhosted@TRndRenderable@@QBA_NXZ
// FUNCTION: SHH360 0x823a83c0 ??1?$TArray@_N@@UAA@XZ
// FUNCTION: SHH360 0x823a8438 ?OnHeapReset@?$TArray@_N@@UAAXXZ
// FUNCTION: SHH360 0x823a96e0 ?Clear@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAAXXZ
// FUNCTION: SHH360 0x823a9808 ?Clear@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAAXXZ
// FUNCTION: SHH360 0x823a9a78 ??_G?$TArray@_N@@UAAPAXI@Z
// FUNCTION: SHH360 0x823a9f78 ?Erase@?$TArray@_N@@QAAXPA_N0@Z
// FUNCTION: SHH360 0x823aa498 ?SetAllocLength@?$TArray@_N@@QAAXH@Z
// FUNCTION: SHH360 0x823aa9f8 ??$DeserializeAttribute@I@TXMLPropNodeLink@@QBA_NPBDAAI@Z
// FUNCTION: SHH360 0x823aab70 ??$UninitializedCopy@PAUTDamageChoice@IWoundManager@@PAU12@@opt@@YAXPAUTDamageChoice@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823aacb8 ??0TFX@TWoundXML@IWoundManager@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x823aadf0 ??$Move@PAUTDamageChoice@IWoundManager@@PAU12@@opt@@YAXPAUTDamageChoice@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823aaf08 ??4TFX@TWoundXML@IWoundManager@@QAAAAU012@ABU012@@Z
// FUNCTION: SHH360 0x823ab018 ?Reserve@?$TArray@PAUTDamage@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823ab030 ??$placement_new@UTWorldDecal@TWoundXML@IWoundManager@@U123@@@YAPAUTWorldDecal@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823ab048 ??$placement_new@UTSound@TWoundXML@IWoundManager@@U123@@@YAPAUTSound@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823ab078 ??$placement_new@UTSeverConstraint@TWoundXML@IWoundManager@@U123@@@YAPAUTSeverConstraint@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823ab7f0 ?Expand@?$TArray@_N@@AAAXH@Z
// FUNCTION: SHH360 0x823abfe0 ?Remove@?$TArray@UTIDString@@@@QAA_NH@Z
// FUNCTION: SHH360 0x823ac048 ?Reserve@?$TArray@PAUTCharacter@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823ac1c8 ??_GTDamage@TWoundXML@IWoundManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ac218 ??_GTRenderTarget@TCharacter@TWoundXML@IWoundManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ac278 ??_GTPart@IWoundManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ac6a0 ?Reserve@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAAXH@Z
// FUNCTION: SHH360 0x823ac6b8 ??$UninitializedCopyOpt@PAUTWorldDecal@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTWorldDecal@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ac748 ??$MoveOpt@PAUTWorldDecal@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTWorldDecal@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ac7f0 ??$UninitializedCopyOpt@PAUTSound@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTSound@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ac878 ??$MoveOpt@PAUTSound@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTSound@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ac918 ??$UninitializedCopyOpt@PAUTFX@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTFX@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ac998 ??$MoveOpt@PAUTFX@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTFX@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823aca30 ??$UninitializedCopyOpt@PAUTSeverConstraint@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTSeverConstraint@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823aca80 ??$MoveOpt@PAUTSeverConstraint@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTSeverConstraint@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823acae8 ??0TXMLChunk@ChunkSystem@@QAA@XZ
// FUNCTION: SHH360 0x823adf48 ?SetLength@?$TArray@_N@@QAAXHAB_N@Z
// FUNCTION: SHH360 0x823ae4e8 ?Reserve@?$TArray@UTIDString@@@@QAAXH@Z
// FUNCTION: SHH360 0x823ae500 ??$DestroyOpt@PAUTDamage@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTDamage@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ae550 ??$DestroyOpt@PAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ae5a8 ??$DestroyOpt@PAUTPart@IWoundManager@@@detail@opt@@YAXPAUTPart@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ae778 ??_GTWoundRenderTarget@IWoundManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ae890 ??$UninitializedCopy@PAUTFX@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTFX@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823b1ab0 ??$XML_Attr@I@TXMLPropertyTextStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAI@Z
// FUNCTION: SHH360 0x823b1b08 ??$Add@PBUTIDString@@@?$TArray@UTIDString@@@@QAAXPBUTIDString@@0@Z
// FUNCTION: SHH360 0x823b1b48 ??$DestroyOpt@PAUTWoundRenderTarget@IWoundManager@@@detail@opt@@YAXPAUTWoundRenderTarget@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b2fd0 ?Clear@?$TArray@UTPart@IWoundManager@@@@QAAXXZ
// FUNCTION: SHH360 0x823b34d0 ?Add@?$TArray@UTIDString@@@@QAAXABU1@@Z
// FUNCTION: SHH360 0x823b36d8 ?Reserve@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823b37b0 ?Reserve@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823b3870 ?Reserve@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823b3930 ?Reserve@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823b39b8 ??_GTMeshPart@TWoundXML@IWoundManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823b3a18 ??0TRenderTarget@TCharacter@TWoundXML@IWoundManager@@QAA@ABU0123@@Z
// FUNCTION: SHH360 0x823b4388 ??$placement_new@UTCharacterDecal@TWoundXML@IWoundManager@@U123@@@YAPAUTCharacterDecal@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823b43a0 ??$placement_new@UTKillGroup@TWoundXML@IWoundManager@@U123@@@YAPAUTKillGroup@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823b4ae0 ??4?$TArray@UTIDString@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x823b4d00 ??$XML_Element@UTVector@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTVector@@11@Z
// FUNCTION: SHH360 0x823b4d58 ??$XML_Element@UTVector@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTVector@@11@Z
// FUNCTION: SHH360 0x823b4fa8 ??$XML_Element@UTVector@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTVector@@11@Z
// FUNCTION: SHH360 0x823b5018 ??$XML_Element@UTQuat@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTQuat@@11@Z
// FUNCTION: SHH360 0x823b5070 ??$XML_Element@UTQuat@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTQuat@@11@Z
// FUNCTION: SHH360 0x823b5228 ??$XML_Element@UTQuat@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTQuat@@11@Z
// FUNCTION: SHH360 0x823b5230 ??$XML_Element@UTAxisAngle@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAxisAngle@@11@Z
// FUNCTION: SHH360 0x823b5288 ??$XML_Element@UTAxisAngle@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAxisAngle@@11@Z
// FUNCTION: SHH360 0x823b5440 ??$XML_Element@UTAxisAngle@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAxisAngle@@11@Z
// FUNCTION: SHH360 0x823b5448 ??$XML_Element@UTRectangle@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRectangle@@11@Z
// FUNCTION: SHH360 0x823b54a0 ??$XML_Element@UTRectangle@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRectangle@@11@Z
// FUNCTION: SHH360 0x823b5658 ??$XML_Element@UTRectangle@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRectangle@@11@Z
// FUNCTION: SHH360 0x823b5660 ??0TPart@IWoundManager@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x823b56f0 ??0TWoundRenderTarget@IWoundManager@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x823b5768 ??4TWoundRenderTarget@IWoundManager@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x823b57c8 ??$DestroyOpt@PAUTMeshPart@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTMeshPart@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b5820 ?AddAndGet@?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@QAAAAUTWorldDecal@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823b5860 ?AddAndGet@?$TArray@UTSound@TWoundXML@IWoundManager@@@@QAAAAUTSound@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823b58a0 ?AddAndGet@?$TArray@UTFX@TWoundXML@IWoundManager@@@@QAAAAUTFX@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823b58e0 ?AddAndGet@?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@QAAAAUTSeverConstraint@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823b5920 ??$XML_SerializationDelegate@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@YAXAAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823b5928 ??0TXMLChunk@ChunkSystem@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x823b5a00 ??4TRenderTarget@TCharacter@TWoundXML@IWoundManager@@QAAAAU0123@ABU0123@@Z
// FUNCTION: SHH360 0x823b5bd8 ??4TXMLChunk@ChunkSystem@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x823b5dc8 ??$UninitializedCopyOpt@PAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@PAU1234@@detail@opt@@YAXPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b5eb0 ??$MoveOpt@PAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@PAU1234@@detail@opt@@YAXPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b5fa8 ??$UninitializedCopyOpt@PAUTCharacterDecal@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTCharacterDecal@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b5ff8 ??$MoveOpt@PAUTCharacterDecal@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTCharacterDecal@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b6060 ??$UninitializedCopyOpt@PAUTKillGroup@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTKillGroup@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b60b0 ??$MoveOpt@PAUTKillGroup@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTKillGroup@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b6790 ??$XML_ElementList@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823b7760 ??$UninitializedCopy@PAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@PAU1234@@opt@@YAXPAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823b78c0 ??$UninitializedCopyOpt@PAUTPart@IWoundManager@@PAU12@@detail@opt@@YAXPAUTPart@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b7910 ??$UninitializedCopyOpt@PAUTWoundRenderTarget@IWoundManager@@PAU12@@detail@opt@@YAXPAUTWoundRenderTarget@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b7b38 ??$MoveOpt@PAUTWoundRenderTarget@IWoundManager@@PAU12@@detail@opt@@YAXPAUTWoundRenderTarget@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b7c28 ??$placement_new@UTDamage@TWoundXML@IWoundManager@@U123@@@YAPAUTDamage@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823b7c40 ??$placement_new@UTChunk@TWoundXML@IWoundManager@@U123@@@YAPAUTChunk@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823b7c58 ??$placement_new@UTBillboard@TWoundXML@IWoundManager@@U123@@@YAPAUTBillboard@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823b7c70 ??$placement_new@UTSpawnGroup@TWoundXML@IWoundManager@@U123@@@YAPAUTSpawnGroup@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823b8b38 ??$XML_Element@UTMatrix4@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTMatrix4@@11@Z
// FUNCTION: SHH360 0x823b8b90 ??$XML_Element@UTMatrix4@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTMatrix4@@11@Z
// FUNCTION: SHH360 0x823b8d48 ??$XML_Element@UTMatrix4@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTMatrix4@@11@Z
// FUNCTION: SHH360 0x823b8d88 ??$XML_SerializationDelegate@UTDamageLocation@TWoundXML@IWoundManager@@@@YAXAAUTDamageLocation@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823b8d90 ??_GTDamagablePart@TWoundXML@IWoundManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823b95b8 ??$UninitializedCopy@PAUTPart@IWoundManager@@PAU12@@opt@@YAXPAUTPart@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823b9608 ??$UninitializedCopy@PAUTWoundRenderTarget@IWoundManager@@PAU12@@opt@@YAXPAUTWoundRenderTarget@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823b97f8 ??$Move@PAUTPart@IWoundManager@@PAU12@@opt@@YAXPAUTPart@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823b9858 ??$UninitializedCopyOpt@PAUTDamage@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTDamage@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b9900 ??$UninitializedCopyOpt@PAUTChunk@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTChunk@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b9950 ??$MoveOpt@PAUTChunk@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTChunk@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b99b8 ??$UninitializedCopyOpt@PAUTBillboard@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTBillboard@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b9a08 ??$MoveOpt@PAUTBillboard@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTBillboard@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b9a70 ??$UninitializedCopyOpt@PAUTSpawnGroup@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTSpawnGroup@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823b9ac0 ??$MoveOpt@PAUTSpawnGroup@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTSpawnGroup@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ba150 ??$XML_Element@UTDamageLocation@TWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDamageLocation@TWoundXML@IWoundManager@@11@Z
// FUNCTION: SHH360 0x823ba1a8 ??$XML_Element@UTDamageLocation@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDamageLocation@TWoundXML@IWoundManager@@11@Z
// FUNCTION: SHH360 0x823ba360 ??$XML_Element@UTDamageLocation@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTDamageLocation@TWoundXML@IWoundManager@@11@Z
// FUNCTION: SHH360 0x823ba428 ?Reserve@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823ba440 ??$DestroyOpt@PAUTDamagablePart@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTDamagablePart@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ba540 ?Reserve@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823ba600 ?Reserve@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823bac20 ??$Move@PAUTDamage@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTDamage@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823bbdf0 ?AddAndGet@?$TArray@UTRenderTarget@TCharacter@TWoundXML@IWoundManager@@@@QAAAAUTRenderTarget@TCharacter@TWoundXML@IWoundManager@@ABU2345@@Z
// FUNCTION: SHH360 0x823bbe30 ?AddAndGet@?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@QAAAAUTCharacterDecal@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823bbe70 ?AddAndGet@?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@QAAAAUTKillGroup@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823bc000 ??$XML_SerializationDelegate@UTWorldDecal@TWoundXML@IWoundManager@@@@YAXAAUTWorldDecal@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc008 ??$XML_SerializationDelegate@UTSound@TWoundXML@IWoundManager@@@@YAXAAUTSound@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc010 ??$XML_SerializationDelegate@UTFX@TWoundXML@IWoundManager@@@@YAXAAUTFX@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc070 ??$XML_SerializationDelegate@UTSeverConstraint@TWoundXML@IWoundManager@@@@YAXAAUTSeverConstraint@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc078 ??$XML_SerializationDelegate@UTChunk@TWoundXML@IWoundManager@@@@YAXAAUTChunk@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc080 ??$XML_SerializationDelegate@UTBillboard@TWoundXML@IWoundManager@@@@YAXAAUTBillboard@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc088 ??$XML_SerializationDelegate@UTCharacterDecal@TWoundXML@IWoundManager@@@@YAXAAUTCharacterDecal@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc090 ??$XML_SerializationDelegate@UTSpawnGroup@TWoundXML@IWoundManager@@@@YAXAAUTSpawnGroup@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bc098 ??$XML_SerializationDelegate@UTKillGroup@TWoundXML@IWoundManager@@@@YAXAAUTKillGroup@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823bd530 ??$XML_ElementList@UTWorldDecal@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWorldDecal@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823bdac0 ??$XML_ElementList@UTSound@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSound@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823be140 ??$XML_ElementList@UTFX@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTFX@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823be6f0 ??$XML_ElementList@UTSeverConstraint@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSeverConstraint@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823be9b0 ??$XML_ElementList@UTChunk@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTChunk@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823bec70 ??$XML_ElementList@UTBillboard@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823bf1f8 ??$XML_ElementList@UTCharacterDecal@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacterDecal@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823bf450 ??$XML_ElementList@UTSpawnGroup@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823bf970 ??$XML_ElementList@UTKillGroup@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTKillGroup@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823bfb30 ?Reserve@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823bfbf0 ?Reserve@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823bfcc8 ?Reserve@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823bfce0 ??$XML_SerializationDelegate@UTDamage@TWoundXML@IWoundManager@@@@YAXAAUTDamage@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823c0320 ?AddAndGet@?$TArray@UTPart@IWoundManager@@@@QAAAAUTPart@IWoundManager@@ABU23@@Z
// FUNCTION: SHH360 0x823c0360 ?AddAndGet@?$TArray@UTWoundRenderTarget@IWoundManager@@@@QAAAAUTWoundRenderTarget@IWoundManager@@ABU23@@Z
// FUNCTION: SHH360 0x823c09e8 ??$XML_ElementList@UTDamage@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamage@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823c0e48 ?AddAndGet@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAAAAUTDamage@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823c0e88 ?AddAndGet@?$TArray@UTChunk@TWoundXML@IWoundManager@@@@QAAAAUTChunk@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823c0ec8 ?AddAndGet@?$TArray@UTBillboard@TWoundXML@IWoundManager@@@@QAAAAUTBillboard@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823c0f08 ?AddAndGet@?$TArray@UTSpawnGroup@TWoundXML@IWoundManager@@@@QAAAAUTSpawnGroup@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823c0f48 ??$DestroyOpt@PAUTCharacter@TWoundXML@IWoundManager@@@detail@opt@@YAXPAUTCharacter@TWoundXML@IWoundManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823c10a0 ??4TMeshPart@TWoundXML@IWoundManager@@QAAAAU012@ABU012@@Z
// FUNCTION: SHH360 0x823c1a18 ??$Destroy@PAUTCharacter@TWoundXML@IWoundManager@@@opt@@YAXPAUTCharacter@TWoundXML@IWoundManager@@0@Z
// FUNCTION: SHH360 0x823c26e8 ?Reserve@?$TArray@UTDamage@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823c3200 ??0TMeshPart@TWoundXML@IWoundManager@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x823c3278 ??$placement_new@UTMeshPart@TWoundXML@IWoundManager@@U123@@@YAPAUTMeshPart@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823c3370 ??$XML_SerializationDelegate@UTMeshPart@TWoundXML@IWoundManager@@@@YAXAAUTMeshPart@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// STUB: SHH360 0x823c3378 ??$UninitializedCopyOpt@PAUTMeshPart@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTMeshPart@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823c3730 ??$XML_ElementList@UTMeshPart@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823c3838 ??$Move@PAUTMeshPart@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTMeshPart@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823c3b40 ?Reserve@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823c3dc0 ?AddAndGet@?$TArray@UTMeshPart@TWoundXML@IWoundManager@@@@QAAAAUTMeshPart@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823c4188 ??0TDamagablePart@TWoundXML@IWoundManager@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x823c4228 ??4TDamagablePart@TWoundXML@IWoundManager@@QAAAAU012@ABU012@@Z
// FUNCTION: SHH360 0x823c4340 ??$XML_SerializationDelegate@UTDamagablePart@TWoundXML@IWoundManager@@@@YAXAAUTDamagablePart@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823c4428 ??$UninitializedCopyOpt@PAUTDamagablePart@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTDamagablePart@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823c4478 ??$MoveOpt@PAUTDamagablePart@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTDamagablePart@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823c46c0 ??$XML_ElementList@UTDamagablePart@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823c4798 ??$UninitializedCopy@PAUTDamagablePart@TWoundXML@IWoundManager@@PAU123@@opt@@YAXPAUTDamagablePart@TWoundXML@IWoundManager@@00@Z
// FUNCTION: SHH360 0x823c4b10 ?Reserve@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823c4d60 ?AddAndGet@?$TArray@UTDamagablePart@TWoundXML@IWoundManager@@@@QAAAAUTDamagablePart@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823c5248 ??$placement_new@UTCharacter@TWoundXML@IWoundManager@@U123@@@YAPAUTCharacter@TWoundXML@IWoundManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x823c52e0 ??$XML_SerializationDelegate@UTCharacter@TWoundXML@IWoundManager@@@@YAXAAUTCharacter@TWoundXML@IWoundManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823c53d0 ??$UninitializedCopyOpt@PAUTCharacter@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTCharacter@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823c5420 ??$MoveOpt@PAUTCharacter@TWoundXML@IWoundManager@@PAU123@@detail@opt@@YAXPAUTCharacter@TWoundXML@IWoundManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823c56d0 ??$XML_ElementList@UTCharacter@TWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@H@Z
// FUNCTION: SHH360 0x823c5b70 ?Reserve@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x823c5de0 ?AddAndGet@?$TArray@UTCharacter@TWoundXML@IWoundManager@@@@QAAAAUTCharacter@TWoundXML@IWoundManager@@ABU234@@Z
// FUNCTION: SHH360 0x823c61e0 ??$Serialize@UTWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823c62c0 ??$Serialize@UTWoundXML@IWoundManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823c62c8 ??$Deserialize@UTWoundXML@IWoundManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTWoundXML@IWoundManager@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x8318dfc8 static ??__E__s_IWoundManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de130 static ??__F__s_IWoundManagerScriptDef@@YAXXZ
