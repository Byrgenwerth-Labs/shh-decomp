// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include <RndCamera.hpp>
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "XMLSpecialFXManager.h"
#include <XMLSpecialFXStateManager.hpp>
#include "InstanceManager.h"
#include "XMLDataLoader.hpp"
#include "StdMemory.h"
#include "StdFileName.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
static const char* s_effectNames[XML_SFX_COUNT] = {
	"SFX_DepthOfField", "SFX_Fog", "SFX_WeatherTextures", "SFX_WeatherRain", "SFX_WeatherSnow",
	"SFX_WeatherFog", "SFX_WeatherParticleFog", "SFX_CinemaFilterTint", "SFX_CinemaFilterBrightness", "SFX_CinemaFilterToneMap",
	"SFX_CinemaFilterBloom", "SFX_CinemaFilterGrain", "SFX_CinemaFilterDepthOfField", "SFX_MotionBlur", "SFX_HeatHaze"
};
INSTANCE_IMPLEMENT(TXMLSpecialFXManager, IObject) // FUNCTION: SHH 0x10818060 // FUNCTION: SHH 0x10818070 // FUNCTION: SHH 0x10818080 // FUNCTION: SHH 0x10818090 // FUNCTION: SHH 0x108180a0 // FUNCTION: SHH360 0x82746c88 // FUNCTION: SHH360 0x82746c98 // FUNCTION: SHH360 0x82746ca8 // FUNCTION: SHH360 0x82746cb0 // FUNCTION: SHH360 0x82746cc0
// include: c:\slayer\pc\slayer\engine\egraphics\scene
XMLSpecialFXType GetEffectEnumeration(const char* pEffectTypeName) // FUNCTION: SHH 0x108180e0 // FUNCTION: SHH360 0x82746cf0
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		if (StrICmp(pEffectTypeName, s_effectNames[i]) == 0)
			return static_cast<XMLSpecialFXType>(i);
	return XML_SFX_NONE;
}
// include: c:\slayer\PC
int GetEffectsGroup(const char* pLabel, const TXMLEffectsGroupManager& groupManger) // FUNCTION: SHH 0x10818130 // FUNCTION: SHH360 0x82752f68
{

	int numEffectsGroups = groupManger.m_effectsGroup.Length();
	int groupIdx = -1;

	for (int i = 0; i < numEffectsGroups; ++i)
	{
		if (StrICmp(groupManger.m_effectsGroup[i]->m_name.GetBufPtr(), pLabel) == 0)
		{
			groupIdx = i;
			break;
		}
	}
	return groupIdx;
}
TXMLSpecialFXManager::TXMLSpecialFXManager() // FUNCTION: SHH 0x108181a0 // FUNCTION: SHH360 0x82757d60
{	TPersistentData<TXMLStateManager>::Init_(__FILE__, __LINE__);
	managerFlags |= MANAGERFLAG_SINGLETON | 0x400 | MANAGERFLAG_UNK8;
	m_timerGroup = 1;
}


TXMLSpecialFXManager::~TXMLSpecialFXManager() // FUNCTION: SHH 0x10818260 // STUB: SHH360 0x82758cf8
{	TPersistentData<TXMLStateManager>::Deinit_(__FILE__, __LINE__);
}












void TXMLSpecialFXManager::BeginSerialization() // FUNCTION: SHH 0x10818300 // FUNCTION: SHH360 0x82755e08
{

	m_effectsGroupMgr.m_effectsGroup.Reset();

	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);

}









bool TXMLSpecialFXManager::MergeEffectSubGroups(const char* pGroupName, TXMLEffectsGroupManager& targetGroup, const TXMLEffectsGroupManager& sourceGroup) // FUNCTION: SHH 0x10818330 // FUNCTION: SHH360 0x82757160
{

	int idx = GetEffectsGroup(pGroupName, sourceGroup);
	if (idx == -1)
	{
		Warning(WARNING_FXArt, TString("Attempting to insert an effect from a non existant sub group.", pGroupName));
		return false;
	}
	TXMLEffectsGroup* sourceSubGroup = sourceGroup.m_effectsGroup[idx];


	idx = GetEffectsGroup(pGroupName, targetGroup);
	if (idx == -1)
	{
		Warning(WARNING_FXArt, TString("Attempting to insert an effect into a non existant group.", pGroupName));
		return false;
	}
	TXMLEffectsGroup* targetSubGroup = targetGroup.m_effectsGroup[idx];


	bool isGlobal = targetSubGroup->IsGlobal();



	int newEntryCount = sourceSubGroup->m_effects.Length();
	for (int newEntry = 0; newEntry < newEntryCount; ++newEntry)
	{
		int currentEntryCount = targetSubGroup->m_effects.Length();
		bool matched = false;
		for (int currentEntry = 0; currentEntry < currentEntryCount; ++currentEntry)
		{
			TXMLSpecialFX* oldEffect = targetSubGroup->m_effects.At(currentEntry);
			TXMLSpecialFX* newEffect = sourceSubGroup->m_effects.At(newEntry);
			bool match = false;
			match = (oldEffect->GetType() == newEffect->GetType());
			if (!isGlobal)
			{
				match = match && (newEffect->m_name == oldEffect->m_name);
			}
			if (match)
			{
				*oldEffect = *newEffect;
				matched = true;
				break;
			}
		}










		if (!matched)
		{

			TXMLSpecialFX* effectCopy = sourceSubGroup->m_effects[newEntry]->CreateCopy();
			targetSubGroup->m_effects.Add(effectCopy);
		}
	}

	return true;
}



bool TXMLSpecialFXManager::SerializeDataFromXML(const char* pFilename, bool reload) // FUNCTION: SHH 0x108186c0 // FUNCTION: SHH360 0x8275b920
{
	TFileName path(pFilename, LOWERCASE);

	if (reload)
	{
		TXMLEffectsGroupManager xmlEffects;
		bool bDebugLocked = StdGetInterface()->base.pIF->pRes->IsDebugLockEnabled();
		if (!bDebugLocked)
			StdGetInterface()->base.pIF->pRes->BeginDebugLock();

		bool success = TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, path, true);

		if (!bDebugLocked)
			StdGetInterface()->base.pIF->pRes->EndDebugLock();

		if (success && xmlEffects.m_effectsGroup.Length() > 0)
		{
			MergeEffectSubGroups("Global", m_effectsGroupMgr, xmlEffects);
			MergeEffectSubGroups("Triggerable", m_effectsGroupMgr, xmlEffects);
		}
		return success;
	}






	if (m_effectsGroupMgr.m_effectsGroup.Length() <= 0)
		return TXMLDataLoader::XML_Deserialize("SpecialFX", m_effectsGroupMgr, path, true);

	TXMLEffectsGroupManager xmlEffects;
	if (!TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, path, true))
		return false;

	MergeEffectSubGroups("Global", m_effectsGroupMgr, xmlEffects);
	MergeEffectSubGroups("Triggerable", m_effectsGroupMgr, xmlEffects);

	return true;
}


void TXMLSpecialFXManager::EndSerialization() // FUNCTION: SHH 0x10818920 // FUNCTION: SHH360 0x82753040
{

	int count = m_effectsGroupMgr.m_effectsGroup.Length();

	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(i);
		for (int j = 0; j < pGroup->m_effects.Length(); ++j)
		{
			pGroup->m_effects[j]->LockResources();
		}
	}




	ReInitEffects();


	Mem_PopCategory("XML SFXManager Data");
}

void TXMLSpecialFXManager::CleanupSingleton() // FUNCTION: SHH 0x108189e0 // FUNCTION: SHH360 0x82755e80
{	TXMLStateManager& stateMgr = TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__);

	stateMgr.Reset();
	stateMgr.ReleaseAll();
	stateMgr.HandleMapUnload();

	int count = m_effectsGroupMgr.m_effectsGroup.Length();
	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(i);
		for (unsigned int j = 0; j < (unsigned int)pGroup->m_effects.Length(); ++j)
		{
			delete pGroup->m_effects.At(j);
		}
		pGroup->m_effects.Reset();
		delete pGroup;
	}
	m_effectsGroupMgr.m_effectsGroup.Reset();
}









void TXMLSpecialFXManager::BeginPreCache() // FUNCTION: SHH 0x10818b50 // FUNCTION: SHH360 0x82746d50
{
}


void TXMLSpecialFXManager::PreCacheDataFromXML(const char* pFilename) // FUNCTION: SHH 0x10818b60 // FUNCTION: SHH360 0x8275bb00
{
	TFileName xmlFile(pFilename, LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
	TXMLEffectsGroupManager xmlEffects;

	if (!TXMLDataLoader::XML_Deserialize("SpecialFX", xmlEffects, xmlFile, true))
	{
		Warning(WARNING_FXArt, TString("Failed to precache Special Effect file %s.", pFilename));
		return;
	}



	int count = xmlEffects.m_effectsGroup.Length();
	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = xmlEffects.m_effectsGroup.At(i);
		for (int j = 0; j < pGroup->m_effects.Length(); ++j)
		{
			pGroup->m_effects[j]->PreCacheResources();
			TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).PreCache(pGroup->m_effects[j]);
		}
	}
}

void TXMLSpecialFXManager::EndPreCache() // FUNCTION: SHH 0x10818e20 // FUNCTION: SHH360 0x82746d58
{
}












bool TXMLSpecialFXManager::SetTriggerableEffect(const char* effectTypeName, const char* effectName, int channel) // FUNCTION: SHH 0x10818e30 // FUNCTION: SHH360 0x82758d68
{
	return SetEffect(TTriggerableEffectsList::XML_GetName(), effectTypeName, effectName, channel);
}



bool TXMLSpecialFXManager::SetEffect(const char* groupName, const char* effectTypeName, const char* effectName, int channel) // FUNCTION: SHH 0x10818e60 // FUNCTION: SHH360 0x82757ef8
{
	int subGroupID = GetEffectsGroup(groupName, m_effectsGroupMgr);
	if (subGroupID == -1)
	{
		Warning(WARNING_FXArt, TString("Attempting to set an effect from a non existant group.", groupName));
		return false;
	}
	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup[subGroupID];


	TArray<int> indices;
	GetEffectInGroup(pGroup, effectTypeName, effectName, indices);
	for (int i = 0; i < indices.Length(); ++i)
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Push(pGroup->m_effects[indices[i]], channel);
	}


	if (indices.Length() == 0)
	{
		Warning(WARNING_FXArt, TString("Failed to find any effects to set by the name %s, of type %s, from group %s.", effectName, effectTypeName, groupName));
		return false;
	}

	return true;
}




bool TXMLSpecialFXManager::ResetTriggerableEffect(const char* effectTypeName, bool firstTime) // FUNCTION: SHH 0x10819100 // FUNCTION: SHH360 0x82758238
{

	XMLSpecialFXType type = GetEffectEnumeration(effectTypeName);


	int groupIdx = GetEffectsGroup("Global", m_effectsGroupMgr);
	if (groupIdx == -1)
	{

		return false;
	}

	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup[groupIdx];


	TArray<int> indices;
	GetEffectInGroup(pGroup, effectTypeName, 0, indices);
	ASSERTMSG(indices.Length()<=1, TString("Have more than one global default setting specified for %s!", effectTypeName));

	if (firstTime && pGroup && indices.Length() > 0)
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Init(pGroup->m_effects[indices[0]]);
	}

	TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).ClearEffectToGlobal(type);

	return true;
}


bool TXMLSpecialFXManager::Init() // FUNCTION: SHH 0x10819320 // FUNCTION: SHH360 0x82746d60
{
	return true;
}




void TXMLSpecialFXManager::ReInitEffects() // FUNCTION: SHH 0x10819330 // FUNCTION: SHH360 0x82753198
{
	TXMLStateManager& stateMgr = TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__);
	int count = m_effectsGroupMgr.m_effectsGroup.Length();
	for (int i = 0; i < count; ++i)
	{
		TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(i);
		if (pGroup->IsGlobal())
		{
			for (int j = 0; j < pGroup->m_effects.Length(); ++j)
			{
				TXMLSpecialFX* pEffect = pGroup->m_effects.At(j);
				stateMgr.Push(pEffect, 0);
			}
		}
	}
}




void TXMLSpecialFXManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10819410 // FUNCTION: SHH360 0x82753368
{	TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Tick(params.elapsed);
}


void TXMLSpecialFXManager::ClearEffectChannel(int channel) // FUNCTION: SHH 0x10819450 // FUNCTION: SHH360 0x82756088
{	TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).ClearChannel(channel);
}


void TXMLSpecialFXManager::GetEffectInGroup(TXMLEffectsGroup* pGroup, const char* groupName, const char* effectName, TArray<int>& indices) // FUNCTION: SHH 0x10819490 // FUNCTION: SHH360 0x827574e0
{

	XMLSpecialFXType effectType = GetEffectEnumeration(groupName);
	if (effectType == XML_SFX_NONE)
		return;

	int count = pGroup->m_effects.Length();

	for (int i = 0; i < count; ++i)
	{



		bool match = pGroup->m_effects[i]->GetType() == effectType;


		if (effectName)
			match = match && StrICmp(*pGroup->m_effects[i]->m_name, effectName) == 0;

		if (match)
			indices.Add(i);
	}
}


// TXMLSpecialFXManager::SerializeConsoleDbgInfo
void TXMLSpecialFXManager::SerializeConsoleDbgInfo(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10819590 // FUNCTION: SHH360 0x82746d68
{
	f.SerializeFXGroup(&m_effectsGroupMgr);
}

bool TXMLSpecialFXManager::SetEditorEffect(bool triggerable, const char* groupName, const char* effectName) // FUNCTION: SHH 0x108195b0 // FUNCTION: SHH360 0x82757628
{
	int subGroupID;
	if (triggerable)
		subGroupID = GetEffectsGroup(TTriggerableEffectsList::XML_GetName(), m_effectsGroupMgr);
	else
		subGroupID = GetEffectsGroup(TGlobalEffectsList::XML_GetName(), m_effectsGroupMgr);




	if (subGroupID == -1)
	{
		return false;
	}

	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup.At(subGroupID);


	TArray<int> indices;
	GetEffectInGroup(pGroup, groupName, effectName, indices);
	for (int i = 0; i < indices.Length(); ++i)
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Push(pGroup->m_effects[indices[0]], XMLSpecialFXConstants::EDITOR_CHANNEL); // Original bug: uses indices[0] instead of indices[i].
	}

	return true;
}


TXMLSpecialFX* TXMLSpecialFXManager::CreateNewFX(bool triggerable, const char* groupName, const char* effectName) // FUNCTION: SHH 0x10819700 // FUNCTION: SHH360 0x82757898
{
	int groupIdx;
	if (triggerable)
		groupIdx = GetEffectsGroup(TTriggerableEffectsList::XML_GetName(), m_effectsGroupMgr);
	else
		groupIdx = GetEffectsGroup(TGlobalEffectsList::XML_GetName(), m_effectsGroupMgr);



	if (groupIdx == -1)
	{
		return 0;
	}


	XMLSpecialFXType effectType = GetEffectEnumeration(groupName);

	if (effectType == XML_SFX_NONE)
	{
		return 0;
	}


	TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup[groupIdx];
	TXMLSpecialFX* newFX;
	switch (effectType)
	{
		case XML_SFX_DEPTH_OF_FIELD:
			newFX = new TDepthOfFieldFX();
			break;
		case XML_SFX_FOG:
			newFX = new TFogFX();
			break;
		case XML_SFX_CINEMAFILTERTINT:
			newFX = new TCinemaFilterTintFX();
			break;
		case XML_SFX_CINEMAFILTERBRIGHTNESS:
			newFX = new TCinemaFilterBrightnessFX();
			break;
		case XML_SFX_CINEMAFILTERTONEMAP:
			newFX = new TCinemaFilterToneMapFX();
			break;
		case XML_SFX_CINEMAFILTERBLOOM:
			newFX = new TCinemaFilterBloomFX();
			break;
		case XML_SFX_CINEMAFILTERDEPTHOFFIELD:
			newFX = new TCinemaFilterDepthOfFieldFX();
			break;
		case XML_SFX_CINEMAFILTERGRAIN:
			newFX = new TCinemaFilterGrainFX();
			break;
		case XML_SFX_WEATHER_TEXTURES:
			newFX = new TWeatherFXTextures();
			break;
		case XML_SFX_WEATHER_FOG:
			newFX = new TWeatherFogFX();
			break;
		case XML_SFX_WEATHER_PARTICLEFOG:
			newFX = new TWeatherParticleFogFX();
			break;
		case XML_SFX_WEATHER_RAIN:
			newFX = new TWeatherRainFX();
			break;
		case XML_SFX_WEATHER_SNOW:
			newFX = new TWeatherSnowFX();
			break;
		case XML_SFX_MOTION_BLUR:
			newFX = new TMotionBlurFX(); // Original bug: missing break falls through to XML_SFX_HEAT_HAZE.
		case XML_SFX_HEAT_HAZE:
			newFX = new THeatHazeFX(); // Original bug: missing break falls through to default.
		default:
			return 0;
	}

	newFX->m_name.Set(effectName);
	pGroup->m_effects.Add(newFX);
	return newFX;
}




bool TXMLSpecialFXManager::IsActiveFX(TXMLSpecialFX* fx) // FUNCTION: SHH 0x10819df0 // FUNCTION: SHH360 0x827533c8
{	TXMLStateManager& stateMgr = TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__); return stateMgr.IsCurrentTarget(fx);
}



const char* TXMLSpecialFXManager::GetEffectGroupNameByType(int type) // FUNCTION: SHH 0x10819e40
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		if (i == type)
			return s_effectNames[i];
	return 0;
}









void TXMLSpecialFXManager::SHVDOFHackFunction(float Near, float FocusPoint, float Far, float Power, bool bEnabled, float rampTime, int channel) // FUNCTION: SHH 0x10819e80 // FUNCTION: SHH360 0x827560e8
{
	if (bEnabled)
	{
		if (Near >= 0.0)
		{
			m_SHVHack.m_Near = Near;
		}
		if (FocusPoint >= 0.0)
		{
			m_SHVHack.m_FocusPoint = FocusPoint;
		}
		if (Far >= 0.0)
		{
			m_SHVHack.m_Far = Far;
		}
		if (Power >= 0.0)
		{
			m_SHVHack.m_Power = Power;
		}
		if (rampTime >= 0.0)
		{
			m_SHVHack.SetRampTime(rampTime);
		}
		m_SHVHack.m_enable = true;
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).Push(&m_SHVHack, channel);
	}
	else
	{
		TPersistentData<TXMLStateManager>::Get_(__FILE__, __LINE__).ClearChannel(channel);
	}
}

struct TXMLSpecialFX;
struct TXMLEffectsGroup;

// FUNCTION: SHH 0x10825180 ?Reset@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ // FUNCTION: SHH360 0x82754ac8
// FUNCTION: SHH 0x10826700 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QBEABQAUTXMLEffectsGroup@@H@Z // FUNCTION: SHH360 0x82748ad0

template void TArray<TXMLSpecialFX*>::Reset();
template TXMLEffectsGroup* const& TArray<TXMLEffectsGroup*>::At(int)const ;

// FUNCTION: SHH 0x108267f0 ?CreateInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82746f80
template IInstance* TScriptDefTemplate<TXMLSpecialFXManager>::CreateInstance();
// FUNCTION: SHH 0x10826970 ?GetTypeInfo@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82750ad8
template TTypeInfoPrim TScriptDefTemplate<TXMLSpecialFXManager>::GetTypeInfo();
// FUNCTION: SHH 0x108269a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x827583d0
template IInstance* TScriptDefTemplate<TXMLSpecialFXManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10826b40 // FUNCTION: SHH360 0x827473e8
// FUNCTION: SHH 0x10819fb0 static ValidateName // FUNCTION: SHH360 0x82743518 static ValidateName
// FUNCTION: SHH 0x1081ab40 ??1TDepthOfFieldFX@@UAE@XZ // FUNCTION: SHH360 0x82745298
// FUNCTION: SHH 0x1081ac80 ??_GTXMLSpecialFXManager@@UAEPAXI@Z // STUB: SHH360 0x82759db0
// FUNCTION: SHH 0x1081ad20 ?Init@?$TPersistentData@UTXMLStateManager@@@@SA_NXZ // FUNCTION: SHH360 0x82756d50
// FUNCTION: SHH 0x1081b250 ??1TRndVFXFog@@UAE@XZ // FUNCTION: SHH360 0x827435e8
// FUNCTION: SHH 0x1081b2b0 ??_GTRndVFXFog@@UAEPAXI@Z // FUNCTION: SHH360 0x82743610
// FUNCTION: SHH 0x1081b300 ??1TRndVFXCinemaFilters@@UAE@XZ // FUNCTION: SHH360 0x82743670
// FUNCTION: SHH 0x1081b330 ??_ETRndVFXCinemaFilters@@UAEPAXI@Z // FUNCTION: SHH360 0x82743680
// FUNCTION: SHH 0x1081b380 ??1TRndVFXDepthOfField@@UAE@XZ // FUNCTION: SHH360 0x827436e0
// FUNCTION: SHH 0x1081b3b0 ??_GTRndVFXDepthOfField@@UAEPAXI@Z // FUNCTION: SHH360 0x827436f0
// FUNCTION: SHH 0x1081b4c0 ??1?$DisplayObjectBase@UTWeatherFXTextures@@@@QAE@XZ // FUNCTION: SHH360 0x827524e0
// FUNCTION: SHH 0x1081b5b0 ??1?$DisplayObjectBase@UTWeatherFogFX@@@@QAE@XZ // FUNCTION: SHH360 0x82746938
// FUNCTION: SHH 0x1081b6a0 ??1TWeatherFogFX@@UAE@XZ // FUNCTION: SHH360 0x82745940
// FUNCTION: SHH 0x1081b720 ??1?$DisplayObjectBase@UTWeatherParticleFogFX@@@@QAE@XZ // FUNCTION: SHH360 0x82752738
// FUNCTION: SHH 0x1081b820 ??1?$DisplayObjectBase@UTWeatherRainFX@@@@QAE@XZ // FUNCTION: SHH360 0x827469b0
// FUNCTION: SHH 0x1081b950 ??1TWeatherRainFX@@UAE@XZ // FUNCTION: SHH360 0x82745e70
// FUNCTION: SHH 0x1081ba10 ??1?$DisplayObjectBase@UTWeatherSnowFX@@@@QAE@XZ // FUNCTION: SHH360 0x82746a48
// FUNCTION: SHH 0x1081baf0 ??1TWeatherSnowFX@@UAE@XZ // FUNCTION: SHH360 0x82746338
// FUNCTION: SHH 0x1081bb50 ??0?$DisplayObjectBase@UTWeatherFXTextures@@@@QAE@XZ // FUNCTION: SHH360 0x82753428
// FUNCTION: SHH 0x1081bc70 ?ClearChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXH@Z // FUNCTION: SHH360 0x827537a0
// FUNCTION: SHH 0x1081bd20 ?PushNewState@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x82753820
// FUNCTION: SHH 0x1081bed0 ?Tick@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAE_NM@Z // FUNCTION: SHH360 0x82753940
// FUNCTION: SHH 0x1081c020 ?Reset@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXXZ // FUNCTION: SHH360 0x827534b8
// FUNCTION: SHH 0x1081c0f0 ?OnMapUnload@?$DisplayObjectBase@UTWeatherFXTextures@@@@UAEXXZ // FUNCTION: SHH360 0x82753a18
// FUNCTION: SHH 0x1081c170 ??0?$DisplayObjectBase@UTWeatherFogFX@@@@QAE@XZ // FUNCTION: SHH360 0x8274c9e8
// FUNCTION: SHH 0x1081c2a0 ?ClearChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274cab0
// FUNCTION: SHH 0x1081c350 ?PushNewState@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274cb30
// FUNCTION: SHH 0x1081c510 ?Tick@?$DisplayObjectBase@UTWeatherFogFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274cc50
// FUNCTION: SHH 0x1081c680 ?Reset@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274bbf0
// FUNCTION: SHH 0x1081c750 ?OnMapUnload@?$DisplayObjectBase@UTWeatherFogFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274cd28
// FUNCTION: SHH 0x1081c7d0 ??0?$DisplayObjectBase@UTWeatherParticleFogFX@@@@QAE@XZ // FUNCTION: SHH360 0x82753a80
// FUNCTION: SHH 0x1081c900 ?ClearChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXH@Z // FUNCTION: SHH360 0x82753d70
// FUNCTION: SHH 0x1081c9b0 ?Tick@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x82753df0
// FUNCTION: SHH 0x1081cb20 ?Reset@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXXZ // FUNCTION: SHH360 0x82753b58
// FUNCTION: SHH 0x1081cbf0 ?OnMapUnload@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXXZ // FUNCTION: SHH360 0x82753ec8
// FUNCTION: SHH 0x1081cc70 ??0?$DisplayObjectBase@UTWeatherRainFX@@@@QAE@XZ // FUNCTION: SHH360 0x8274cd90
// FUNCTION: SHH 0x1081cd90 ?ClearChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274ce20
// FUNCTION: SHH 0x1081ce40 ?Tick@?$DisplayObjectBase@UTWeatherRainFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274cea0
// FUNCTION: SHH 0x1081cf90 ?Reset@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274bf90
// FUNCTION: SHH 0x1081d060 ?OnMapUnload@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274cf80
// FUNCTION: SHH 0x1081d0e0 ??0?$DisplayObjectBase@UTWeatherSnowFX@@@@QAE@XZ // FUNCTION: SHH360 0x8274cfe8
// FUNCTION: SHH 0x1081d200 ?ClearChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274d078
// FUNCTION: SHH 0x1081d2b0 ?Tick@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274d0f8
// FUNCTION: SHH 0x1081d400 ?Reset@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274c0f8
// FUNCTION: SHH 0x1081d4d0 ?OnMapUnload@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274d1d8
// FUNCTION: SHH 0x1081d550 ??0?$DisplayObjectBase@UTMotionBlurFX@@@@QAE@XZ // FUNCTION: SHH360 0x8274d240
// FUNCTION: SHH 0x1081d670 ??1TMotionBlurFX@@UAE@XZ // FUNCTION: SHH360 0x827465b0
// FUNCTION: SHH 0x1081d6a0 ?ClearChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274d310
// FUNCTION: SHH 0x1081d750 ?PushNewState@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274d390
// FUNCTION: SHH 0x1081d8f0 ?Reset@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274c268
// FUNCTION: SHH 0x1081d9b0 ?OnMapUnload@?$DisplayObjectBase@UTMotionBlurFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274d4b8
// FUNCTION: SHH 0x1081da30 ??0?$DisplayObjectBase@UTHeatHazeFX@@@@QAE@XZ // FUNCTION: SHH360 0x8274d520
// FUNCTION: SHH 0x1081db50 ??1THeatHazeFX@@UAE@XZ // FUNCTION: SHH360 0x82746920
// FUNCTION: SHH 0x1081db80 ?ClearChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274d5b0
// FUNCTION: SHH 0x1081dc30 ?PushNewState@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274d630
// FUNCTION: SHH 0x1081ddd0 ?Reset@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXXZ // FUNCTION: SHH360 0x82746db8
// FUNCTION: SHH 0x1081de90 ?OnMapUnload@?$DisplayObjectBase@UTHeatHazeFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274d750
// FUNCTION: SHH 0x1081df10 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x8274d7b8
// FUNCTION: SHH 0x1081df40 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x8274d7c8
// FUNCTION: SHH 0x1081df60 ?ClearChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274dc08
// FUNCTION: SHH 0x1081e010 ?PushNewState@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274dc88
// FUNCTION: SHH 0x1081e1b0 ?Tick@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274ddb0
// FUNCTION: SHH 0x1081e300 ?Reset@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274d7d0
// FUNCTION: SHH 0x1081e3c0 ?OnMapUnload@?$DisplayObjectBase@UTDepthOfFieldFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274de90
// FUNCTION: SHH 0x1081e440 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@QAE@XZ // FUNCTION: SHH360 0x8274def8
// FUNCTION: SHH 0x1081e470 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x8274df08
// FUNCTION: SHH 0x1081e490 ?ClearChannel@?$DisplayObjectBase@UTFogFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274e380
// FUNCTION: SHH 0x1081e540 ?PushNewState@?$DisplayObjectBase@UTFogFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274e400
// FUNCTION: SHH 0x1081e6e0 ?Tick@?$DisplayObjectBase@UTFogFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274e520
// FUNCTION: SHH 0x1081e830 ?Reset@?$DisplayObjectBase@UTFogFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274df10
// FUNCTION: SHH 0x1081e8f0 ?OnMapUnload@?$DisplayObjectBase@UTFogFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274e5f8
// FUNCTION: SHH 0x1081e970 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x8274e660
// FUNCTION: SHH 0x1081e9a0 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x8274e670
// FUNCTION: SHH 0x1081e9c0 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274eac0
// FUNCTION: SHH 0x1081ea70 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274eb40
// FUNCTION: SHH 0x1081ec10 ?Tick@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274ec68
// FUNCTION: SHH 0x1081ed60 ?Reset@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274e678
// FUNCTION: SHH 0x1081ee20 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274ed48
// FUNCTION: SHH 0x1081eea0 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x82746d78
// FUNCTION: SHH 0x1081eed0 ??1?$DisplayObjectBase@UTHeatHazeFX@@@@QAE@XZ // FUNCTION: SHH360 0x82746b38
// FUNCTION: SHH 0x1081efb0 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x82746f20
// FUNCTION: SHH 0x1081efd0 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x8274ee08
// FUNCTION: SHH 0x1081f000 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x8274ee18
// FUNCTION: SHH 0x1081f020 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274f238
// FUNCTION: SHH 0x1081f0d0 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274f2b8
// FUNCTION: SHH 0x1081f270 ?Tick@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274f3d8
// FUNCTION: SHH 0x1081f3c0 ?Reset@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274ee20
// FUNCTION: SHH 0x1081f480 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274f4b0
// FUNCTION: SHH 0x1081f500 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x8274f518
// FUNCTION: SHH 0x1081f530 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x8274f528
// FUNCTION: SHH 0x1081f550 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXH@Z // FUNCTION: SHH360 0x8274f980
// FUNCTION: SHH 0x1081f600 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x8274fa00
// FUNCTION: SHH 0x1081f7a0 ?Tick@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x8274fb28
// FUNCTION: SHH 0x1081f8f0 ?Reset@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274f530
// FUNCTION: SHH 0x1081f9b0 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274fc08
// FUNCTION: SHH 0x1081fa30 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x8274fc70
// FUNCTION: SHH 0x1081fa60 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x8274fc80
// FUNCTION: SHH 0x1081fa80 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXH@Z // FUNCTION: SHH360 0x827500d8
// FUNCTION: SHH 0x1081fb30 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x82750158
// FUNCTION: SHH 0x1081fcd0 ?Tick@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x82750280
// FUNCTION: SHH 0x1081fe20 ?Reset@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXXZ // FUNCTION: SHH360 0x8274fc88
// FUNCTION: SHH 0x1081fee0 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@UAEXXZ // FUNCTION: SHH360 0x82750360
// FUNCTION: SHH 0x1081ff60 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x827503c8
// FUNCTION: SHH 0x1081ff90 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x827503d8
// FUNCTION: SHH 0x1081ffb0 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXH@Z // FUNCTION: SHH360 0x827507f8
// FUNCTION: SHH 0x10820060 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x82750878
// FUNCTION: SHH 0x10820200 ?Tick@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x82750998
// FUNCTION: SHH 0x10820350 ?Reset@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXXZ // FUNCTION: SHH360 0x827503e0
// FUNCTION: SHH 0x10820410 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@UAEXXZ // FUNCTION: SHH360 0x82750a70
// FUNCTION: SHH 0x10820490 ??1?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@QAE@XZ // FUNCTION: SHH360 0x827564e8
// FUNCTION: SHH 0x108204c0 ?IsCurrentTarget@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@UAE_NPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x82756230
// FUNCTION: SHH 0x108204e0 ?ClearChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXH@Z // FUNCTION: SHH360 0x82754728
// FUNCTION: SHH 0x10820590 ?PushNewState@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x827547a8
// FUNCTION: SHH 0x10820730 ?Tick@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x827548c8
// FUNCTION: SHH 0x10820880 ?Reset@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXXZ // FUNCTION: SHH360 0x82754348
// FUNCTION: SHH 0x10820940 ?OnMapUnload@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@UAEXXZ // FUNCTION: SHH360 0x827549a0
// FUNCTION: SHH 0x108209c0 ??1?$DisplayObjectBase@UTDepthOfFieldFX@@@@QAE@XZ // FUNCTION: SHH360 0x827470a0
// FUNCTION: SHH 0x10820aa0 ??1?$DisplayObjectBase@UTFogFX@@@@QAE@XZ // FUNCTION: SHH360 0x82747118
// FUNCTION: SHH 0x10820b80 ??1TFogFX@@UAE@XZ // FUNCTION: SHH360 0x82745768
// FUNCTION: SHH 0x10820bb0 ??1?$DisplayObjectBase@UTCinemaFilterTintFX@@@@QAE@XZ // FUNCTION: SHH360 0x82747190
// FUNCTION: SHH 0x10820c90 ??1TCinemaFilterTintFX@@UAE@XZ // FUNCTION: SHH360 0x82744aa0
// FUNCTION: SHH 0x10820cc0 ??1?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@QAE@XZ // FUNCTION: SHH360 0x82747208
// FUNCTION: SHH 0x10820da0 ??1TCinemaFilterBrightnessFX@@UAE@XZ // FUNCTION: SHH360 0x827441f0
// FUNCTION: SHH 0x10820dd0 ??1?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@QAE@XZ // FUNCTION: SHH360 0x82747280
// FUNCTION: SHH 0x10820eb0 ??1TCinemaFilterToneMapFX@@UAE@XZ // FUNCTION: SHH360 0x82744f00
// FUNCTION: SHH 0x10820ee0 ??1?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@QAE@XZ // FUNCTION: SHH360 0x827472f8
// FUNCTION: SHH 0x10820fc0 ??1TCinemaFilterBloomFX@@UAE@XZ // FUNCTION: SHH360 0x82743dc0
// FUNCTION: SHH 0x10820ff0 ??1?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@QAE@XZ // FUNCTION: SHH360 0x82747370
// FUNCTION: SHH 0x108210d0 ??1TCinemaFilterDepthOfFieldFX@@UAE@XZ // FUNCTION: SHH360 0x827445b0
// FUNCTION: SHH 0x10821100 ??1?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@QAE@XZ // FUNCTION: SHH360 0x82754198
// FUNCTION: SHH 0x108211a0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEHXZ // FUNCTION: SHH360 0x82753538
// FUNCTION: SHH 0x10821250 ?EnableChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEXH@Z // FUNCTION: SHH360 0x827535a0
// FUNCTION: SHH 0x108212e0 ?DisableChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEXH@Z // FUNCTION: SHH360 0x82753618
// FUNCTION: SHH 0x10821370 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEXH@Z // FUNCTION: SHH360 0x82753690
// FUNCTION: SHH 0x10821470 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherFXTextures@@@@IAEMXZ // FUNCTION: SHH360 0x82753748
// FUNCTION: SHH 0x108215a0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEHXZ // FUNCTION: SHH360 0x8274bcf8
// FUNCTION: SHH 0x10821650 ?EnableChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274bd60
// FUNCTION: SHH 0x108216e0 ?DisableChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274bdd8
// FUNCTION: SHH 0x10821770 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274be50
// FUNCTION: SHH 0x10821880 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherFogFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274bf20
// FUNCTION: SHH 0x108219b0 ?DisableChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82753ca0
// FUNCTION: SHH 0x10821a40 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEMXZ // FUNCTION: SHH360 0x82753d18
// FUNCTION: SHH 0x10821b70 ?DisableChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274c010
// FUNCTION: SHH 0x10821c00 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274c088
// FUNCTION: SHH 0x10821d30 ?DisableChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274c178
// FUNCTION: SHH 0x10821dc0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274c1f0
// FUNCTION: SHH 0x10821ef0 ?EnableChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274c358
// FUNCTION: SHH 0x10821f80 ?DisableChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274c3d0
// FUNCTION: SHH 0x10822010 ?SetupTransitionToChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274c448
// FUNCTION: SHH 0x10822110 ?EnableChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82747588
// FUNCTION: SHH 0x108221a0 ?DisableChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82747600
// FUNCTION: SHH 0x10822230 ?SetupTransitionToChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82747678
// FUNCTION: SHH 0x10822330 ??0?$DisplayObjectBase@UTDepthOfFieldFX@@@@QAE@XZ // FUNCTION: SHH360 0x82750b10
// FUNCTION: SHH 0x10822450 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEHXZ // FUNCTION: SHH360 0x8274d908
// FUNCTION: SHH 0x10822500 ?EnableChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274d970
// FUNCTION: SHH 0x10822590 ?DisableChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274d9e8
// FUNCTION: SHH 0x10822620 ?SetupTransitionToChannel@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274da60
// FUNCTION: SHH 0x10822720 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTDepthOfFieldFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274db20
// FUNCTION: SHH 0x10822850 ??0?$DisplayObjectBase@UTFogFX@@@@QAE@XZ // FUNCTION: SHH360 0x82750bf8
// FUNCTION: SHH 0x10822970 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTFogFX@@@@IAEHXZ // FUNCTION: SHH360 0x8274e088
// FUNCTION: SHH 0x10822a20 ?EnableChannel@?$DisplayObjectBase@UTFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274e0f0
// FUNCTION: SHH 0x10822ab0 ?DisableChannel@?$DisplayObjectBase@UTFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274e168
// FUNCTION: SHH 0x10822b40 ?SetupTransitionToChannel@?$DisplayObjectBase@UTFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274e1e0
// FUNCTION: SHH 0x10822c40 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTFogFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274e298
// FUNCTION: SHH 0x10822d70 ??0?$DisplayObjectBase@UTCinemaFilterTintFX@@@@QAE@XZ // FUNCTION: SHH360 0x82750c88
// FUNCTION: SHH 0x10822e90 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEHXZ // FUNCTION: SHH360 0x8274e7c0
// FUNCTION: SHH 0x10822f40 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274e828
// FUNCTION: SHH 0x10822fd0 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274e8a0
// FUNCTION: SHH 0x10823060 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274e918
// FUNCTION: SHH 0x10823160 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274e9d8
// FUNCTION: SHH 0x10823290 ??0?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@QAE@XZ // FUNCTION: SHH360 0x82750d60
// FUNCTION: SHH 0x108233b0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEHXZ // FUNCTION: SHH360 0x8274ef28
// FUNCTION: SHH 0x10823460 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274ef90
// FUNCTION: SHH 0x108234f0 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274f008
// FUNCTION: SHH 0x10823580 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274f080
// FUNCTION: SHH 0x10823680 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274f150
// FUNCTION: SHH 0x108237b0 ??0?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@QAE@XZ // FUNCTION: SHH360 0x82750e28
// FUNCTION: SHH 0x108238d0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEHXZ // FUNCTION: SHH360 0x8274f680
// FUNCTION: SHH 0x10823980 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274f6e8
// FUNCTION: SHH 0x10823a10 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274f760
// FUNCTION: SHH 0x10823aa0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274f7d8
// FUNCTION: SHH 0x10823ba0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274f898
// FUNCTION: SHH 0x10823cd0 ??0?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@QAE@XZ // FUNCTION: SHH360 0x82750f00
// FUNCTION: SHH 0x10823df0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEHXZ // FUNCTION: SHH360 0x8274fdd8
// FUNCTION: SHH 0x10823ea0 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274fe40
// FUNCTION: SHH 0x10823f30 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274feb8
// FUNCTION: SHH 0x10823fc0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEXH@Z // FUNCTION: SHH360 0x8274ff30
// FUNCTION: SHH 0x108240c0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@IAEMXZ // FUNCTION: SHH360 0x8274fff0
// FUNCTION: SHH 0x108241f0 ??0?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@QAE@XZ // FUNCTION: SHH360 0x82750f90
// FUNCTION: SHH 0x10824310 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEHXZ // FUNCTION: SHH360 0x827504e8
// FUNCTION: SHH 0x108243c0 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82750550
// FUNCTION: SHH 0x10824450 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEXH@Z // FUNCTION: SHH360 0x827505c8
// FUNCTION: SHH 0x108244e0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82750640
// FUNCTION: SHH 0x108245e0 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@IAEMXZ // FUNCTION: SHH360 0x82750710
// FUNCTION: SHH 0x10824710 ??0?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@QAE@XZ // FUNCTION: SHH360 0x827542b8
// FUNCTION: SHH 0x10824830 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEHXZ // FUNCTION: SHH360 0x827544c0
// FUNCTION: SHH 0x108248e0 ?EnableChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82754528
// FUNCTION: SHH 0x10824970 ?DisableChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEXH@Z // FUNCTION: SHH360 0x827545a0
// FUNCTION: SHH 0x10824a00 ?SetupTransitionToChannel@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82754618
// FUNCTION: SHH 0x10824b00 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@IAEMXZ // FUNCTION: SHH360 0x827546d0
// FUNCTION: SHH 0x10824c30 ?Deinit@?$TPersistentData@UTXMLStateManager@@@@SA_NXZ // STUB: SHH360 0x82757c58
// FUNCTION: SHH 0x10824cd0 ??1TXMLStateManager@@QAE@XZ // FUNCTION: SHH360 0x827564f8
// FUNCTION: SHH 0x108250a0 ??1?$DisplayObjectBase@UTMotionBlurFX@@@@QAE@XZ // FUNCTION: SHH360 0x82746ac0
// FUNCTION: SHH 0x10825230 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x82751060
// FUNCTION: SHH 0x108252b0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x8274db78
// FUNCTION: SHH 0x10825340 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x82754d28
// FUNCTION: SHH 0x10825480 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x82751178
// FUNCTION: SHH 0x10825500 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@UAEXXZ // FUNCTION: SHH360 0x8274e2f0
// FUNCTION: SHH 0x10825590 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@EAEXXZ // FUNCTION: SHH360 0x82754e30
// FUNCTION: SHH 0x108256d0 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x82751290
// FUNCTION: SHH 0x10825750 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x8274ea30
// FUNCTION: SHH 0x108257e0 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x82754f38
// FUNCTION: SHH 0x10825920 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x827513a8
// FUNCTION: SHH 0x108259a0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x827489f0
// FUNCTION: SHH 0x10825a30 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x82755040
// FUNCTION: SHH 0x10825b70 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x827514c0
// FUNCTION: SHH 0x10825bf0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x8274f1a8
// FUNCTION: SHH 0x10825c80 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x82755148
// FUNCTION: SHH 0x10825dc0 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x827515d8
// FUNCTION: SHH 0x10825e40 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x8274f8f0
// FUNCTION: SHH 0x10825ed0 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x82755250
// FUNCTION: SHH 0x10826010 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x827516f0
// FUNCTION: SHH 0x10826090 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x82750048
// FUNCTION: SHH 0x10826120 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x82755358
// FUNCTION: SHH 0x10826260 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x82751808
// FUNCTION: SHH 0x108262e0 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x82750768
// FUNCTION: SHH 0x10826370 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x82755460
// FUNCTION: SHH 0x108264b0 ?Init@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@UAEXPBUTXMLSpecialFX@@@Z // FUNCTION: SHH360 0x827562c8
// FUNCTION: SHH 0x10826530 ?Release@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@UAEXXZ // FUNCTION: SHH360 0x82756238
// FUNCTION: SHH 0x108265c0 ?UpdateEffect@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@EAEXXZ // FUNCTION: SHH360 0x827563e0

// FUNCTION: SHH360 0x82743838 ?SetRampTime@TXMLSpecialFX@@QAAMM@Z
// FUNCTION: SHH360 0x82743840 ??_ETXMLSpecialFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x827438a0 ?XML_GetName@TCinemaFilterBloomFX@@SAPBDXZ
// FUNCTION: SHH360 0x827439b0 ?SetActiveBloom@TRndVFXCinemaFilters@@QAAX_N@Z
// FUNCTION: SHH360 0x82743a18 ?SetBloomBand1@TRndVFXCinemaFilters@@QAAXIM@Z
// FUNCTION: SHH360 0x82743a28 ?SetBloomBand2@TRndVFXCinemaFilters@@QAAXIM@Z
// FUNCTION: SHH360 0x82743a38 ?SetBloomLuminanceThreshold@TRndVFXCinemaFilters@@QAAXM@Z
// FUNCTION: SHH360 0x82743a40 ?AssertType@TXMLSpecialFX@@QBA_NW4XMLSpecialFXType@@@Z
// FUNCTION: SHH360 0x82743aa8 ?InterpolateValue@TXMLSpecialFX@@IAAMMMM@Z
// FUNCTION: SHH360 0x82743d38 ??4TCinemaFilterBloomFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82743dd8 ??0TXMLSpecialFX@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82743e48 ?XML_GetName@TCinemaFilterBrightnessFX@@SAPBDXZ
// FUNCTION: SHH360 0x82743ed0 ?SetActiveBrightness@TRndVFXCinemaFilters@@QAAX_N@Z
// FUNCTION: SHH360 0x82743f38 ?SetBrightness@TRndVFXCinemaFilters@@QAAXM@Z
// FUNCTION: SHH360 0x82743f40 ?SetContrast@TRndVFXCinemaFilters@@QAAXM@Z
// FUNCTION: SHH360 0x82744180 ??4TCinemaFilterBrightnessFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82744208 ?XML_GetName@TCinemaFilterDepthOfFieldFX@@SAPBDXZ
// FUNCTION: SHH360 0x82744290 ?SetActiveDepthOfField@TRndVFXCinemaFilters@@QAAX_N@Z
// FUNCTION: SHH360 0x827442f8 ?SetDOFNearFarPlane@TRndVFXCinemaFilters@@QAAXMM@Z
// FUNCTION: SHH360 0x82744540 ??4TCinemaFilterDepthOfFieldFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827445c8 ?XML_GetName@TCinemaFilterGrainFX@@SAPBDXZ
// FUNCTION: SHH360 0x827445d8 ?XML_GetName@TCinemaFilterTintFX@@SAPBDXZ
// FUNCTION: SHH360 0x82744668 ?SetActiveTint@TRndVFXCinemaFilters@@QAAX_N@Z
// FUNCTION: SHH360 0x827446d0 ?SetTintColor@TRndVFXCinemaFilters@@QAAXMMM@Z
// FUNCTION: SHH360 0x827446e0 ?SetTintAmount@TRndVFXCinemaFilters@@QAAXM@Z
// FUNCTION: SHH360 0x82744a18 ??4TCinemaFilterTintFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82744ab8 ?XML_GetName@TCinemaFilterToneMapFX@@SAPBDXZ
// FUNCTION: SHH360 0x82744b48 ?SetActiveToneMap@TRndVFXCinemaFilters@@QAAX_N@Z
// FUNCTION: SHH360 0x82744bb0 ?SetToneMappingDarkThreshold@TRndVFXCinemaFilters@@QAAXMM@Z
// FUNCTION: SHH360 0x82744bc0 ?SetToneMappingBrightThreshold@TRndVFXCinemaFilters@@QAAXMM@Z
// FUNCTION: SHH360 0x82744bd0 ?SetToneMappingDampening@TRndVFXCinemaFilters@@QAAXM@Z
// FUNCTION: SHH360 0x82744e78 ??4TCinemaFilterToneMapFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82744f18 ?XML_GetName@TDepthOfFieldFX@@SAPBDXZ
// FUNCTION: SHH360 0x82745178 ??4TDepthOfFieldFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827451f8 ??0TDepthOfFieldFX@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827452b0 ?XML_GetName@TFogFX@@SAPBDXZ
// FUNCTION: SHH360 0x827456d0 ??4TFogFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82745780 ?XML_GetName@TWeatherFogFX@@SAPBDXZ
// FUNCTION: SHH360 0x827458d0 ??4TWeatherFogFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82745958 ?XML_GetName@TWeatherFXTextures@@SAPBDXZ
// FUNCTION: SHH360 0x827459f0 ?XML_GetName@TWeatherParticleFogFX@@SAPBDXZ
// FUNCTION: SHH360 0x82745a00 ?XML_GetName@TWeatherRainFX@@SAPBDXZ
// FUNCTION: SHH360 0x82745eb8 ?XML_GetName@TWeatherSnowFX@@SAPBDXZ
// FUNCTION: SHH360 0x82746350 ?XML_GetName@TMotionBlurFX@@SAPBDXZ
// FUNCTION: SHH360 0x827464c0 ??4TMotionBlurFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82746528 ??0TMotionBlurFX@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827465c8 ?XML_GetName@THeatHazeFX@@SAPBDXZ
// FUNCTION: SHH360 0x82746690 ?SetDistanceFalloffExponent@TRndVFXHeatHaze@@QAAXM@Z
// FUNCTION: SHH360 0x82746698 ?SetPixelDistortionRange@TRndVFXHeatHaze@@QAAXM@Z
// FUNCTION: SHH360 0x827466a0 ?SetSpeedMultiplier@TRndVFXHeatHaze@@QAAXM@Z
// FUNCTION: SHH360 0x827466a8 ?SetPerinUVScale@TRndVFXHeatHaze@@QAAXM@Z
// FUNCTION: SHH360 0x827466b0 ?SetSkyboxBlendFactor@TRndVFXHeatHaze@@QAAXM@Z
// FUNCTION: SHH360 0x827467e0 ??4THeatHazeFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82746870 ??0THeatHazeFX@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82746bb0 ?XML_GetName@TGlobalEffectsList@@SAPBDXZ
// FUNCTION: SHH360 0x82746bc0 ?XML_GetName@TTriggerableEffectsList@@SAPBDXZ
// FUNCTION: SHH360 0x82746bd0 ?IsValidXMLSpecialFXType@TXMLStateManager@@QAA_NW4XMLSpecialFXType@@@Z
// FUNCTION: SHH360 0x82746c28 ??0IDisplayObject@@QAA@XZ
// FUNCTION: SHH360 0x82746c80 ??1?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82746d88 ?AddVisualFX@TRndCamera@@QAAXPAUTRndVFX@@W4eFXPassType@@@Z
// FUNCTION: SHH360 0x82746f28 ??0?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82746f70 ?GetRTTIName@TXMLSpecialFXManager@@SAPBDXZ
// FUNCTION: SHH360 0x82747058 ?Get_@?$TPersistentData@UTXMLStateManager@@@@SAAAUTXMLStateManager@@PBDH@Z
// FUNCTION: SHH360 0x82747438 ?DefaultConstructor@?$DisplayObjectBase@UTWeatherFXTextures@@@@QAAXXZ
// FUNCTION: SHH360 0x82747468 ?DefaultConstructor@?$DisplayObjectBase@UTWeatherFogFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747498 ?DefaultConstructor@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@QAAXXZ
// FUNCTION: SHH360 0x827474c8 ?DefaultConstructor@?$DisplayObjectBase@UTWeatherRainFX@@@@QAAXXZ
// FUNCTION: SHH360 0x827474f8 ?DefaultConstructor@?$DisplayObjectBase@UTWeatherSnowFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747528 ?DefaultConstructor@?$DisplayObjectBase@UTMotionBlurFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747558 ?DefaultConstructor@?$DisplayObjectBase@UTHeatHazeFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747730 ?DefaultConstructor@?$DisplayObjectBase@UTDepthOfFieldFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747760 ?DefaultConstructor@?$DisplayObjectBase@UTFogFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747790 ?DefaultConstructor@?$DisplayObjectBase@UTCinemaFilterTintFX@@@@QAAXXZ
// FUNCTION: SHH360 0x827477c0 ?DefaultConstructor@?$DisplayObjectBase@UTCinemaFilterBrightnessFX@@@@QAAXXZ
// FUNCTION: SHH360 0x827477f0 ?DefaultConstructor@?$DisplayObjectBase@UTCinemaFilterToneMapFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747820 ?DefaultConstructor@?$DisplayObjectBase@UTCinemaFilterBloomFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747850 ?DefaultConstructor@?$DisplayObjectBase@UTCinemaFilterDepthOfFieldFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82747880 ?DefaultConstructor@?$DisplayObjectBase@UTCinemaFilterGrainFX@@@@QAAXXZ
// FUNCTION: SHH360 0x827478b0 ??$XML_Serialize_Common@UTDbgXmlPropertyReader@@@TXMLSpecialFX@@AAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82747938 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterBrightnessFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82747a18 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterDepthOfFieldFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82747aa8 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterTintFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82747ba0 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterToneMapFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82747d30 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TDepthOfFieldFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82747df8 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TFogFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82747eb8 ??$Serialize@UTDbgXmlPropertyReader@@@TWeatherFogFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82748350 ??$SerializeCommon@UTDbgXmlPropertyReader@@@TWeatherRainFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82748610 ??$CommonSerialize@UTDbgXmlPropertyReader@@@TWeatherSnowFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82748900 ??0?$TArray@PAUTXMLSpecialFX@@@@QAA@XZ
// FUNCTION: SHH360 0x82748958 ?OnHeapSwitch@?$TArray@PAUTXMLSpecialFX@@@@UAAXXZ
// FUNCTION: SHH360 0x82748978 ??0?$TArray@PAUTXMLEffectsGroup@@@@QAA@XZ
// FUNCTION: SHH360 0x827489d0 ?OnHeapSwitch@?$TArray@PAUTXMLEffectsGroup@@@@UAAXXZ
// FUNCTION: SHH360 0x82748a78 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x82748a80 ?IsPtrType@?$type_utils@PAUTXMLSpecialFX@@@@SA_NXZ
// FUNCTION: SHH360 0x82748a88 ?IsInGlobalHeap@?$type_utils@PAUTXMLSpecialFX@@@@SA_NPBUTXMLSpecialFX@@@Z
// FUNCTION: SHH360 0x82748a90 ?Begin@?$TArray@PAUTXMLSpecialFX@@@@QAAPAPAUTXMLSpecialFX@@XZ
// FUNCTION: SHH360 0x82748a98 ?End@?$TArray@PAUTXMLSpecialFX@@@@QAAPAPAUTXMLSpecialFX@@XZ
// FUNCTION: SHH360 0x82748ab0 ?Begin@?$TArray@PAUTXMLEffectsGroup@@@@QAAPAPAUTXMLEffectsGroup@@XZ
// FUNCTION: SHH360 0x82748ab8 ?End@?$TArray@PAUTXMLEffectsGroup@@@@QAAPAPAUTXMLEffectsGroup@@XZ
// FUNCTION: SHH360 0x82748cb8 ?Allocate@?$TArray@PAUTXMLSpecialFX@@@@CAPAPAUTXMLSpecialFX@@H@Z
// FUNCTION: SHH360 0x82748ce0 ??$DestroyOpt@PAPAUTXMLSpecialFX@@@detail@opt@@YAXPAPAUTXMLSpecialFX@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82748ce8 ??$DestroyOpt@PAPAUTXMLEffectsGroup@@@detail@opt@@YAXPAPAUTXMLEffectsGroup@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82748cf0 ?IsPtrType@?$type_utils@PAUTXMLEffectsGroup@@@@SA_NXZ
// FUNCTION: SHH360 0x82748cf8 ?IsInGlobalHeap@?$type_utils@PAUTXMLEffectsGroup@@@@SA_NPBUTXMLEffectsGroup@@@Z
// FUNCTION: SHH360 0x82748d00 ??$UninitializedCopyOpt@PAPAUTXMLSpecialFX@@PAPAU1@@detail@opt@@YAXPAPAUTXMLSpecialFX@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82748d28 ??$MoveOpt@PAUTXMLSpecialFX@@@detail@opt@@YAXPAPAUTXMLSpecialFX@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82748d48 ?Allocate@?$TArray@PAUTXMLEffectsGroup@@@@CAPAPAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH360 0x82748d70 ??$Serialize@UTXMLEffectsGroupManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82748d88 ??$UninitializedCopyOpt@PAPAUTXMLEffectsGroup@@PAPAU1@@detail@opt@@YAXPAPAUTXMLEffectsGroup@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82748db0 ??$Deserialize@UTXMLEffectsGroupManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82748dc8 ??$Deserialize@UTXMLEffectsGroupManager@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82748de0 ??$Deserialize@UTXMLEffectsGroupManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82748df8 ??$MoveOpt@PAUTXMLEffectsGroup@@@detail@opt@@YAXPAPAUTXMLEffectsGroup@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82748fd0 ??_GTCinemaFilterBloomFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x82749030 ??0TCinemaFilterBloomFX@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827491c0 ??_ETCinemaFilterBrightnessFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x82749308 ??_GTCinemaFilterDepthOfFieldFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x82749410 ?SetActiveGrain@TRndVFXCinemaFilters@@QAAX_N@Z
// FUNCTION: SHH360 0x82749738 ??4TCinemaFilterGrainFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827497c8 ??$XML_SerializeCommon@UTDbgXmlPropertyReader@@@TCinemaFilterGrainFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x82749aa0 ??_ETCinemaFilterTintFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x82749bc0 ??_GTCinemaFilterToneMapFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x82749da8 ??_ETDepthOfFieldFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x82749ec8 ??_ETFogFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x8274a3c8 ??_ETWeatherFogFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x8274a4e8 ?FormatFilenameForPlatform@TWeatherFXTextures@@QAAXAAUTString@@@Z
// FUNCTION: SHH360 0x8274a5f8 ??4TWeatherFXTextures@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8274a6b8 ??$CommonSerialize@UTDbgXmlPropertyReader@@@TWeatherFXTextures@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x8274a950 ?IsCreating@TDbgXmlPropertyReader@@QBA_NXZ
// FUNCTION: SHH360 0x8274aa50 ??$CommonSerialize@UTDbgXmlPropertyReader@@@TWeatherParticleFogFX@@QAAXAAUTDbgXmlPropertyReader@@@Z
// FUNCTION: SHH360 0x8274b350 ??0TParams@TRndWeatherParticleFog@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x8274b5b0 ??_GTWeatherRainFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x8274b6d8 ??_ETWeatherSnowFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x8274b8e0 ??_GTMotionBlurFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x8274bb78 ??_GTHeatHazeFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x8274c248 ??1TXML_SFX_MotionBlur_DisplayObj@@QAA@XZ
// FUNCTION: SHH360 0x8274c970 ?GetRTTI@TXMLSpecialFXManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8274c9a8 ??0DisplayObjectNULL@@QAA@XZ
// FUNCTION: SHH360 0x8274dc00 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x8274e378 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x8274eab8 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x8274edb0 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXHeatHaze@@UTHeatHazeFX@@$00@@QAA@AAUTRndVFXHeatHaze@@@Z
// FUNCTION: SHH360 0x8274f230 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x8274f978 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x827500d0 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x827507f0 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x82751058 ??A?$TArray@PAUTXMLEffectsGroup@@@@QBAABQAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH360 0x82751920 ??$Destroy@PAPAUTXMLSpecialFX@@@opt@@YAXPAPAUTXMLSpecialFX@@0@Z
// FUNCTION: SHH360 0x82751928 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z
// FUNCTION: SHH360 0x82751a98 ??$Destroy@PAPAUTXMLEffectsGroup@@@opt@@YAXPAPAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH360 0x82751aa0 ??$UninitializedCopy@PAPAUTXMLSpecialFX@@PAPAU1@@opt@@YAXPAPAUTXMLSpecialFX@@00@Z
// FUNCTION: SHH360 0x82751ac8 ?Erase@?$TArray@PAUTXMLSpecialFX@@@@QAAXPAPAUTXMLSpecialFX@@0@Z
// FUNCTION: SHH360 0x82751b70 ??$Move@PAPAUTXMLSpecialFX@@PAPAU1@@opt@@YAXPAPAUTXMLSpecialFX@@00@Z
// FUNCTION: SHH360 0x82751b90 ??$UninitializedCopy@PAPAUTXMLEffectsGroup@@PAPAU1@@opt@@YAXPAPAUTXMLEffectsGroup@@00@Z
// FUNCTION: SHH360 0x82751bb8 ?Erase@?$TArray@PAUTXMLEffectsGroup@@@@QAAXPAPAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH360 0x82751c60 ??$Move@PAPAUTXMLEffectsGroup@@PAPAU1@@opt@@YAXPAPAUTXMLEffectsGroup@@00@Z
// FUNCTION: SHH360 0x82751f40 ??_ETCinemaFilterGrainFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x82752278 ??_ETWeatherFXTextures@@UAAPAXI@Z
// FUNCTION: SHH360 0x82752470 ??_ETWeatherParticleFogFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x827526f8 ??0TXML_SFX_WeatherFog_DisplayObj@@QAA@XZ
// FUNCTION: SHH360 0x82752868 ??0TXML_SFX_WeatherRain_DisplayObj@@QAA@XZ
// FUNCTION: SHH360 0x827528b0 ??0TXML_SFX_WeatherSnow_DisplayObj@@QAA@XZ
// FUNCTION: SHH360 0x827528f8 ??0TXML_SFX_MotionBlur_DisplayObj@@QAA@XZ
// FUNCTION: SHH360 0x82753f30 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXDepthOfField@@UTDepthOfFieldFX@@$00@@QAA@AAUTRndVFXDepthOfField@@@Z
// FUNCTION: SHH360 0x82753f88 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXFog@@UTFogFX@@$0A@@@QAA@AAUTRndVFXFog@@@Z
// FUNCTION: SHH360 0x82753fe0 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterTintFX@@$00@@QAA@AAUTRndVFXCinemaFilters@@@Z
// FUNCTION: SHH360 0x82754038 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBrightnessFX@@$00@@QAA@AAUTRndVFXCinemaFilters@@@Z
// FUNCTION: SHH360 0x82754090 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterToneMapFX@@$00@@QAA@AAUTRndVFXCinemaFilters@@@Z
// FUNCTION: SHH360 0x827540e8 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterBloomFX@@$00@@QAA@AAUTRndVFXCinemaFilters@@@Z
// FUNCTION: SHH360 0x82754140 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterDepthOfFieldFX@@$00@@QAA@AAUTRndVFXCinemaFilters@@@Z
// FUNCTION: SHH360 0x82754a08 ??1?$TArray@PAUTXMLSpecialFX@@@@UAA@XZ
// FUNCTION: SHH360 0x82754a80 ?Clear@?$TArray@PAUTXMLSpecialFX@@@@QAAXXZ
// FUNCTION: SHH360 0x82754b30 ?OnHeapReset@?$TArray@PAUTXMLSpecialFX@@@@UAAXXZ
// FUNCTION: SHH360 0x82754b98 ??1?$TArray@PAUTXMLEffectsGroup@@@@UAA@XZ
// FUNCTION: SHH360 0x82754c10 ?Clear@?$TArray@PAUTXMLEffectsGroup@@@@QAAXXZ
// FUNCTION: SHH360 0x82754c58 ?Reset@?$TArray@PAUTXMLEffectsGroup@@@@QAAXXZ
// FUNCTION: SHH360 0x82754cc0 ?OnHeapReset@?$TArray@PAUTXMLEffectsGroup@@@@UAAXXZ
// FUNCTION: SHH360 0x82755568 ??_E?$TArray@PAUTXMLSpecialFX@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x827555b8 ??_E?$TArray@PAUTXMLEffectsGroup@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82755608 ?MoveToNewBuffer@?$TArray@PAUTXMLSpecialFX@@@@AAAXXZ
// FUNCTION: SHH360 0x82755698 ?SetAllocLength@?$TArray@PAUTXMLSpecialFX@@@@QAAXH@Z
// FUNCTION: SHH360 0x827557b0 ?MoveToNewBuffer@?$TArray@PAUTXMLEffectsGroup@@@@AAAXXZ
// FUNCTION: SHH360 0x82755840 ?SetAllocLength@?$TArray@PAUTXMLEffectsGroup@@@@QAAXH@Z
// FUNCTION: SHH360 0x82755958 ??0TXML_SFX_WeatherTexture_DisplayObj@@QAA@XZ
// FUNCTION: SHH360 0x82755a00 ??0TXML_SFX_WeatherParticleFog_DisplayObj@@QAA@XZ
// FUNCTION: SHH360 0x82755c48 ??0TGlobalEffectsList@@QAA@XZ
// FUNCTION: SHH360 0x82755ca0 ??0TTriggerableEffectsList@@QAA@XZ
// FUNCTION: SHH360 0x82755d78 ??_GTXMLEffectsGroup@@QAAPAXI@Z
// FUNCTION: SHH360 0x827561d8 ??0?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@QAA@AAUTRndVFXCinemaFilters@@@Z
// FUNCTION: SHH360 0x827562c0 ?GetFXPassType@?$TXML_SFX_SharedRNDVFX_DisplayObj@UTRndVFXCinemaFilters@@UTCinemaFilterGrainFX@@$00@@CA?AW4eFXPassType@@XZ
// FUNCTION: SHH360 0x827566a8 ?Expand@?$TArray@PAUTXMLSpecialFX@@@@AAAXH@Z
// FUNCTION: SHH360 0x82756750 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z
// FUNCTION: SHH360 0x82756960 ?Expand@?$TArray@PAUTXMLEffectsGroup@@@@AAAXH@Z
// FUNCTION: SHH360 0x82756de8 ??_GTXMLStateManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82756e38 ?Add@?$TArray@PAUTXMLSpecialFX@@@@QAAHABQAUTXMLSpecialFX@@@Z
// FUNCTION: SHH360 0x82756f18 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z
// FUNCTION: SHH360 0x82756fc8 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z
// FUNCTION: SHH360 0x82757080 ?Add@?$TArray@PAUTXMLEffectsGroup@@@@QAAHABQAUTXMLEffectsGroup@@@Z
// FUNCTION: SHH360 0x82757c20 ?Init_@?$TPersistentData@UTXMLStateManager@@@@SA_NPBDH@Z
// FUNCTION: SHH360 0x82757cc0 ??$XML_ElementInstanceList@UTXMLSpecialFX@@UTXMLSpecialFXGroupList@@@TXMLPropertyFormatter@@QAAXABUTXMLSpecialFXGroupList@@AAU?$TArray@PAUTXMLSpecialFX@@@@H@Z
// FUNCTION: SHH360 0x82758548 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterBrightnessFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x827585f0 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterDepthOfFieldFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82758650 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterToneMapFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82758798 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TDepthOfFieldFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82758820 ??$Serialize@UTXMLPropertyFormatter@@@TWeatherFogFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82758d88 ??$XML_Serialize_Common@UTXMLPropertyFormatter@@@TXMLSpecialFX@@AAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82758e00 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterGrainFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82758e98 ??$CommonSerialize@UTXMLPropertyFormatter@@@TWeatherFXTextures@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82758f58 ??$SerializeCommon@UTXMLPropertyFormatter@@@TWeatherRainFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82759170 ??$CommonSerialize@UTXMLPropertyFormatter@@@TWeatherSnowFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82759388 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH360 0x82759438 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH360 0x827594f0 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH360 0x82759720 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@ABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH360 0x82759e40 ??$XML_ElementInstanceList@UTXMLEffectsGroup@@UTXMLEffectsGroupList@@@TXMLPropertyFormatter@@QAAXABUTXMLEffectsGroupList@@AAU?$TArray@PAUTXMLEffectsGroup@@@@H@Z
// FUNCTION: SHH360 0x82759ee0 ?XML_Serialize@TXMLEffectsGroupManager@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82759f20 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TCinemaFilterTintFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8275a018 ??$XML_SerializeCommon@UTXMLPropertyFormatter@@@TFogFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8275a0a8 ??$CommonSerialize@UTXMLPropertyFormatter@@@TWeatherParticleFogFX@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8275a420 ??$Serialize@UTXMLEffectsGroupManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8275a460 ??$Serialize@UTXMLEffectsGroupManager@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8275a550 ??$Serialize@UTXMLEffectsGroupManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8275a590 ??$Deserialize@UTXMLEffectsGroupManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLEffectsGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8275a6e8 ??$Serialize@UTXMLEffectsGroupManager@@@TXMLPropertyFormatter@@AAAXPBDAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8275a7f8 ??$Deserialize@UTXMLEffectsGroupManager@@@TXMLPropertyFormatter@@AAAXPBDAAUTXMLEffectsGroupManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8275a928 ??$XML_DeserializeBinary@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAA_NAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8275aab0 ??$XML_SerializeBinary@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAA_NAAUTXMLEffectsGroupManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8275ab90 ??$XML_DeserializeText@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAA_NPBDAAUTXMLEffectsGroupManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH360 0x8275af60 ??$XML_DeserializeText@UTXMLEffectsGroupManager@@@TXMLPropertyArchiveHandler@@QAA_NPBDAAUTXMLEffectsGroupManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
// FUNCTION: SHH360 0x8275b148 ??$XML_Deserialize@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTXMLEffectsGroupManager@@ABUTFileName@@_N@Z

// FUNCTION: SHH360 0x82743ab8 ?InterpolateValue@TXMLSpecialFX@@IAAHHHM@Z
// FUNCTION: SHH360 0x82748b58 ??$XML_DeserializeDelegate@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTXMLEffectsGroupManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH360 0x83193510 static ??__E__s_TXMLSpecialFXManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df540 static ??__F__s_TXMLSpecialFXManagerScriptDef@@YAXXZ

// FUNCTION: SHH360 0x8275ac50 ??$Res_DeserializeBinary@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH360 0x8275ad50 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLEffectsGroupManager@@@TXMLDataLoader@@SAXAAUTXMLEffectsGroupManager@@ABUTFileName@@I@Z
