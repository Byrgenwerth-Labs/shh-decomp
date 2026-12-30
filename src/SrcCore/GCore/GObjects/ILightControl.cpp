// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "ILightControl.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "IDynamicLight.h"
#include "GO.h"
#include "../../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
// include: c:\slayer\PC
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "StdMathInclude.h"
INSTANCE_IMPLEMENT(ILightControl, IEntity) // FUNCTION: SHH 0x1029ef20 // FUNCTION: SHH 0x1029ef30 // FUNCTION: SHH 0x1029ef40 // FUNCTION: SHH 0x1029ef50 // FUNCTION: SHH 0x1029ef60 // FUNCTION: SHH360 0x823823a8 // FUNCTION: SHH360 0x823823b8 // FUNCTION: SHH360 0x823823c8 // FUNCTION: SHH360 0x823823d0 // FUNCTION: SHH360 0x823823e0




#include "TInstRenderData.h"

// GLOBAL: SHH 0x118e3dc4
const char* g_LightControlString[2] = { "Light Control", "Light Projector Exclusion" };









TResource<TRndWorld> GetRndWorld() // FUNCTION: SHH 0x1029efa0 // FUNCTION: SHH360 0x82382410
{
#ifndef _XBOX
	if (TGO::RunningEditor())
		return TRndWorld::GetWorld();
#endif

	return TRndWorld::GetWorld(); // NOTE: both PC branches use the renderer's world.
}















ILightControl::ILightControl() // FUNCTION: SHH 0x1029efd0 // FUNCTION: SHH360 0x82389c88
	: m_LightControlMode(0)
{
}




ILightControl::~ILightControl() // FUNCTION: SHH 0x1029f050 // FUNCTION: SHH360 0x82389e38
{
}





const char* ILightControl::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1029f0c0
{
	return "lightcolormod";
}





void ILightControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x1029f0d0
{
	IEntity::SlayEd_QueryDrawInfo(renderList);
	for (int i = 0; i < m_dLights.Length(); ++i)
	{
		renderList.Add(new TInstRenderDataLink(this, m_dLights[i].m_LightInstance, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
}





void ILightControl::Prop_Serialize() // FUNCTION: SHH 0x1029f270 // FUNCTION: SHH360 0x8238b138
{
	IObject::Prop_Serialize();

	TProperty* pProperty = 0; // R36: unused local recorded in Slayer_d.pdb at line 100

	if (GetScriptDef()->Prop_AddFltrGrpBegin_("Light Control Type", m_LightControlMode, 0, __FILE__, __LINE__))
	{
		GetScriptDef()->Prop_AddFltrGrp_Label(g_LightControlString[0]);

		GetScriptDef()->Prop_AddGrpList_("Lights to control", m_dLights, 256, 0, __FILE__, __LINE__);

		GetScriptDef()->Prop_AddFltrGrp_Label(g_LightControlString[1]);

		GetScriptDef()->Prop_AddGrpList_("Lights to exclude", m_dLightsToExclude, 256, 0, __FILE__, __LINE__);

		GetScriptDef()->Prop_AddFltrGrp_End();
	}
}





bool ILightControl::Init() // FUNCTION: SHH 0x1029f410 // FUNCTION: SHH360 0x82382430
{
	if (!IEntity::Init())
		return false;

	return true;
}





void ILightControl::InitInLevel() // FUNCTION: SHH 0x1029f430 // FUNCTION: SHH360 0x82385c50
{
	IEntity::InitInLevel();
	LinkSectors();
}






void ILightControl::LinkSectors() // FUNCTION: SHH 0x1029f450 // FUNCTION: SHH360 0x82385370
{
	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		LinkSectors(Light, this);
	}
}



void ILightControl::LinkSectors(TControlledLight& light, IObject* pCaller) // FUNCTION: SHH 0x1029f4b0 // FUNCTION: SHH360 0x82383d28
{
	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;
	TRndWorld& world = *World;
	const TArray<TString>& dSectorNames = world.GetSectorFileNames();
	TIDString SectorString;
	enum { SECTOR_NAME_LENGTH = 256 };
	char SectorName[SECTOR_NAME_LENGTH];

	if (light.m_LightInstance)
	{
		return;
	}
	else
	{
		char* pColon = StrChr(*light.m_LightName, ':');
		if (!pColon)
		{
			Warning(WARNING_LevelDesign, TString("ILightControl %s is trying to use a light that is named incorrectly. Light name: \"%s\".", *pCaller->m_instanceName.ToString(), *light.m_LightName));
			return;
		}
		int SectorNameLength = pColon - *light.m_LightName;


		ASSERT(SectorNameLength < SECTOR_NAME_LENGTH);
		StrNCpy(SectorName, *light.m_LightName, SectorNameLength);
		SectorName[SectorNameLength] = '\0';
		SectorString = TIDString(SectorName);

		for (unsigned int i = 0; i < world.GetNumOfSectors(); i++)
		{
			if (SectorString == TIDString(*dSectorNames[i]))
			{
				light.m_LightNameId = TIDString(pColon + 1);
				light.m_SectorIndex = i;
				break;
			}
		}

		if (light.m_SectorIndex == -1)
		{
			for (unsigned int i = 0; i < world.GetNumOfSectors(); i++)
			{
				if (StrIStr(*dSectorNames[i], SectorName) == *dSectorNames[i])
				{
					light.m_LightNameId = TIDString(pColon + 1);
					light.m_SectorIndex = i;
					break;
				}
			}
		}
	}
}






void ILightControl::LinkResources() // FUNCTION: SHH 0x1029fa50 // FUNCTION: SHH360 0x82385420
{
	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		LinkResources(Light, this, true);
	}
}


void ILightControl::LinkResources(TControlledLight& light, IObject* pCaller, bool bActivate) // FUNCTION: SHH 0x1029fab0 // FUNCTION: SHH360 0x82384090
{
	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;
	TRndWorld& world = *World;

	if (light.m_LightInstance)
	{
		light.m_pRndLight = light.m_LightInstance->GetLight();
	}
	else
	{
		light.m_pRndLight = 0;
		if (light.m_SectorIndex == -1)
			return;
		TResource<TRndSector> Sector = world.GetSector(light.m_SectorIndex, false);
		if (!Sector.IsPtrValid())
			return;
		light.m_pRndLight = GetLight(light.m_LightNameId, Sector.GetPtr());
	}

	if (light.m_pRndLight && !light.m_bLightInitialized)
	{
		const TRndColor& Color = light.m_pRndLight->GetColor();
		light.m_SrcColor.Set(Color.r, Color.g, Color.b);
		light.m_bLightInitialized = true;
		if (bActivate)
			light.m_pRndLight->SetActive(Color.r != 0.0f || Color.g != 0.0f || Color.b != 0.0f);
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("ILightControl %s could not find light \"%s\".", *pCaller->m_instanceName.ToString(), *light.m_LightName));
	}
}













void ILightControl::ProcessLightExclusion() // FUNCTION: SHH 0x1029fdd0 // FUNCTION: SHH360 0x82387670
{
	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &(*World);

	for (int i = 0, Count = m_dLightsToExclude.Length(); i < Count; ++i)
	{
		TControlledLightExclusion& Light = m_dLightsToExclude[i];

		if (!Light.m_ExcludeAllButThese)
		{
			if (Light.m_dObjectsToExclude.IsEmpty())
				continue;

			for (int k = 0, kCount = Light.m_dLightNames.Length(); k < kCount; ++k)
			{
				TRndLight* pRndLight = GetLight(Light.m_dLightNames[k]);
				if (!pRndLight)
				{
					Warning(WARNING_LevelDesign, TString("ILightControl %s could not find light %s.", *m_instanceName.ToString(), *Light.m_dLightNames[k]));
					continue;
				}

				for (int j = 0, jCount = Light.m_dObjectsToExclude.Length(); j < jCount; ++j)
					Light.m_dObjectsToExclude[j]->AddLightExclusion(pRndLight);

				for (int j = 0, jCount = Light.m_dModelNames.Length(); j < jCount; ++j)
				{
					TRndMeshStatic* pRndMeshStatic = GetMesh(Light.m_dModelNames[j]);
					if (!pRndMeshStatic)
					{
						Warning(WARNING_LevelDesign, TString("ILightControl %s could not find mesh %s.", *m_instanceName.ToString(), *Light.m_dModelNames[j]));
						continue;
					}
				}
			}
		}
		else
		{
			if (!Light.m_dObjectsToExclude.IsEmpty())
			{
				for (int j = 0, jCount = Light.m_dObjectsToExclude.Length(); j < jCount; ++j)
				{
					TArray<TRndLight*> dLights;

					for (int s = 0, sCount = pWorld->GetNumOfSectors(); s < sCount; ++s)
					{
						// R36: original passes outer index i instead of s
						TResource<TRndSector> Sector = pWorld->GetSector(i, false);
						if (!Sector.IsPtrValid())
							continue;

						TRndSector* pSector = Sector.GetPtr();

						for (int l = 0, lCount = pSector->GetNumProjectors(); l < lCount; ++l)
						{
							TRndProjectorLight* pLight = pSector->GetProjectorLight(l);
							dLights.Add(pLight);
						}
					}

					// R36: original increments l instead of decrementing in reverse loop
					for (int l = dLights.Length() - 1; l >= 0; ++l)
					{
						for (int k = 0, kCount = Light.m_dLightNames.Length(); k < kCount; ++k)
						{
							TRndLight* pRndLight = GetLight(Light.m_dLightNames[k]);
							if (!pRndLight)
							{
								Warning(WARNING_LevelDesign, TString("ILightControl %s could not find light %s.", *m_instanceName.ToString(), *Light.m_dLightNames[k]));
								continue;
							}

							if (pRndLight == dLights[l])
								dLights.Remove(l);
						}
					}

					for (int l = 0, lCount = dLights.Length(); l < lCount; ++l)
						Light.m_dObjectsToExclude[l]->AddLightExclusion(dLights[l]);
				}
			}
		}
	}
}







TRndMeshStatic* ILightControl::GetMesh(const TString& MeshName) // FUNCTION: SHH 0x102a06c0 // FUNCTION: SHH360 0x823842e8
{
	char* pName = StrChr(*MeshName, ':');
	TResource<TRndWorld> World = GetRndWorld();
	if (pName && World.IsPtrValid())
	{
		pName++;
		TRndWorld& rWorld = *World;
		for (int i = 0, sectorCount = rWorld.GetNumOfSectors(); i < sectorCount; i++)
		{
			TResource<TRndSector> Sector = rWorld.GetSector(i, false);
			if (!Sector.IsPtrValid())
				continue;
			TRndSector* pSector = Sector.GetPtr();
			for (int j = 0, modelCount = pSector->GetModelCount(); j < modelCount; j++)
			{
				TResource<TRndModel>& Model = pSector->GetModel(j);
				if (!Model.IsPtrValid())
					continue;
				TRndModel& rModel = *Model;
				unsigned short MeshIndex;
				if (!rModel.GetMesh(TIDString(pName), MeshIndex))
					continue;
				return rModel.GetMesh(MeshIndex);
			}
		}
	}
	return 0;
}












TRndLight* ILightControl::GetLight(const TIDString& LightName, TRndSector* pSector) // FUNCTION: SHH 0x102a0930 // FUNCTION: SHH360 0x82382460
{
	TRndLight* pRndLight = 0;

	for (int j = 0, CountJ = pSector->GetNumProjectors(); j < CountJ; ++j)
	{
		TRndProjectorLight* pLight = pSector->GetProjectorLight(j);

		if (LightName == pLight->Name())
		{
			pRndLight = pLight;
			break;
		}
	}

	if (!pRndLight)
	{
		for (int j = 0, CountJ = pSector->GetNumPixelLights(); j < CountJ; ++j)
		{
			TRndPixelLight* pLight = pSector->GetPixelLight(j);

			if (LightName == pLight->Name())
			{
				pRndLight = pLight;
				break;
			}
		}
	}

	return pRndLight;
}







TRndLight* ILightControl::GetLight(const TString& LightName) // FUNCTION: SHH 0x102a0a00 // FUNCTION: SHH360 0x82383388
{
	TRndLight* pResult = 0;
	char* pColon = StrChr(*LightName, ':');
	TIDString LightNameId;
	if (pColon)
		LightNameId = TIDString(pColon + 1);
	else
		LightNameId = TIDString(LightName);

	TResource<TRndWorld> World = GetRndWorld();
	if (World.IsPtrValid())
	{
		TRndWorld& rWorld = *World;
		for (int i = 0, sectorCount = rWorld.GetNumOfSectors(); i < sectorCount; i++)
		{
			TResource<TRndSector> Sector = rWorld.GetSector(i, false);
			if (!Sector.IsPtrValid())
				continue;
			TRndSector* pSector = Sector.GetPtr();

			for (int j = 0, CountJ = pSector->GetNumProjectors(); j < CountJ; ++j)
			{
				TRndProjectorLight* pLight = pSector->GetProjectorLight(j);
				if (LightNameId == pLight->Name())
				{
					pResult = pLight;
					break;
				}
			}

			if (!pResult)
			{
				for (int j = 0, CountJ = pSector->GetNumPixelLights(); j < CountJ; ++j)
				{
					TRndPixelLight* pLight = pSector->GetPixelLight(j);
					if (LightNameId == pLight->Name())
					{
						pResult = pLight;
						break;
					}
				}
			}

			if (pResult)
				break;
		}
	}
	return pResult;
}
















void ILightControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102a0df0 // FUNCTION: SHH360 0x82384590
{
	IObject::Tick(params);

	TResource<TRndWorld> World = GetRndWorld();
	if (!World.IsPtrValid())
		return;
	TRndWorld& rWorld = *World;

	bool bAnyChanging = false;
	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		if (!Light.m_IsChanging)
			continue;

		if (Light.m_SectorIndex != -1)
		{
			TResource<TRndSector> Sector = rWorld.GetSector(Light.m_SectorIndex, false);
			if (!Sector.IsPtrValid())
			{
				Light.m_IsChanging = false;
				continue;
			}
		}

		bAnyChanging = true;
		float Scale = 0.0f;

		if (!Light.m_IsReversed)
		{
			float Time = Light.m_Timer + params.elapsed;
			if (Time >= Light.m_LerpTime)
				Light.m_IsChanging = false;
			Light.m_Timer = MathRange(Time, 0.0f, Light.m_LerpTime);
			if (0.0f != Light.m_LerpTime)
				Scale = Light.m_Timer / Light.m_LerpTime;
			else
				Scale = 1.0f;
			Light.m_LerpColor = Light.m_SrcColor + ((Light.m_DestColor * Light.m_DestIntensity) - Light.m_SrcColor) * Scale;
		}
		else
		{
			float Time = Light.m_Timer + params.elapsed;
			if (Time >= Light.m_LerpTimeReverse)
				Light.m_IsChanging = false;
			Light.m_Timer = MathRange(Time, 0.0f, Light.m_LerpTimeReverse);
			if (0.0f != Light.m_LerpTimeReverse)
				Scale = Light.m_Timer / Light.m_LerpTimeReverse;
			else
				Scale = 1.0f;
			Light.m_LerpColor = (Light.m_DestColor * Light.m_DestIntensity) + (Light.m_SrcColor - (Light.m_DestColor * Light.m_DestIntensity)) * Scale;
		}

		Light.m_pRndLight->SetColor(Light.m_LerpColor);

		if (!Light.m_IsChanging && 0.0f == Light.m_LerpColor.r && 0.0f == Light.m_LerpColor.g && 0.0f == Light.m_LerpColor.b)
			Light.m_pRndLight->SetActive(false);
	}

	if (!bAnyChanging)
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}





















void ILightControl::Trigger() // FUNCTION: SHH 0x102a1450 // FUNCTION: SHH360 0x82387f58
{
	IObject::Trigger();
	LinkResources();
	ProcessLightExclusion();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		if (!Light.m_pRndLight)
		{
			Light.m_IsChanging = false;
			continue;
		}
		Light.m_Timer = 0.0f;
		Light.m_IsChanging = true;
		Light.m_IsReversed = false;
		const TRndColor& Color = Light.m_pRndLight->GetColor();
		Light.m_LerpColor.Set(Color.r, Color.g, Color.b);
		if (!Light.m_pRndLight->IsActive())
			Light.m_pRndLight->SetActive(true);
		if (Light.m_LightInstance)
			Light.m_LightInstance->Trigger();
	}
}

void ILightControl::UnTrigger() // FUNCTION: SHH 0x102a15c0 // FUNCTION: SHH360 0x82384960
{
	IObject::UnTrigger();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (int i = 0, Count = m_dLights.Length(); i < Count; i++)
	{
		TControlledLight& Light = m_dLights[i];
		if (!Light.m_pRndLight)
		{
			Light.m_IsChanging = false;
			continue;
		}
		Light.m_Timer = 0.0f;
		Light.m_IsChanging = true;
		Light.m_IsReversed = true;
		if (!Light.m_pRndLight->IsActive())
			Light.m_pRndLight->SetActive(true);
		const TRndColor& Color = Light.m_pRndLight->GetColor();
		Light.m_LerpColor.Set(Color.r, Color.g, Color.b);
	}
}





































ILightControl::TControlledLight::TControlledLight() // FUNCTION: SHH 0x102a16e0 // FUNCTION: SHH360 0x823835b8
	: m_pRndLight(0), m_DestIntensity(1.0f), m_LerpTime(0.0f),
	  m_LerpTimeReverse(0.0f), m_Timer(0.0f), m_SectorIndex(-1), m_IsChanging(false), m_bLightInitialized(false)
{
}



void ILightControl::TControlledLight::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102a1860 // FUNCTION: SHH360 0x82389288
{
	TProperty* pProp = 0; // The original assigns the returned properties to this local without reading it.

	pProp = pScriptDef->Prop_AddComp("Light", m_LightName, 0, esctLight);
	pScriptDef->Prop_AddInstPtr("Instanced Light", m_LightInstance, 0)->nSlayEdPropType = 2;
	pProp = pScriptDef->Prop_AddClr("Destination Color", m_DestColor, 0);
	pProp = pScriptDef->Prop_AddFlt("Destination Intensity", m_DestIntensity, 0, -1e38f, 1e38f);
	pProp = pScriptDef->Prop_AddFlt("Forward Time", m_LerpTime, 0, -1e38f, 1e38f);
	pProp = pScriptDef->Prop_AddFlt("Reverse Time", m_LerpTimeReverse, 0, -1e38f, 1e38f);
}














ILightControl::TControlledLightExclusion::TControlledLightExclusion() // FUNCTION: SHH 0x102a1970 // FUNCTION: SHH360 0x82385c88
	: m_ExcludeAllButThese(false)
{
}




void ILightControl::TControlledLightExclusion::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102a19e0 // FUNCTION: SHH360 0x823893d0
{
	TProperty* pProperty = 0;
	pProperty = pScriptDef->Prop_AddBool("Exclude all but these", m_ExcludeAllButThese, 0);
	pProperty->SetHelpText("When TRUE all lights are excluded except the lights listed.");
	pProperty = pScriptDef->Prop_AddCompList("Light", m_dLightNames, 256, 0, esctLight);
	pProperty->SetHelpText("Lights to be excluded.");
	pProperty = pScriptDef->Prop_AddInstPtrList("Object to exclude", m_dObjectsToExclude, 256, 0);
	pProperty->SetHelpText("SlayEd object to add to the lights exclusion list.");
}











INSTANCE_IMPLEMENT(ISectorControl, IEntity) // FUNCTION: SHH 0x102a1a80 // FUNCTION: SHH 0x102a1a90 // FUNCTION: SHH 0x102a1aa0 // FUNCTION: SHH 0x102a1ab0 // FUNCTION: SHH 0x102a1ac0 // FUNCTION: SHH360 0x82382568 // FUNCTION: SHH360 0x82382578 // FUNCTION: SHH360 0x82382588 // FUNCTION: SHH360 0x82382590 // FUNCTION: SHH360 0x823825a0
ISectorControl::ISectorControl() // FUNCTION: SHH 0x102a1b00 // FUNCTION: SHH360 0x82385d38
{
}
void ISectorControl::Prop_Serialize() // FUNCTION: SHH 0x102a1b60 // FUNCTION: SHH360 0x8238a3f8
{
	IObject::Prop_Serialize();
	GetScriptDef()->Prop_AddGrpList_("Sectors", m_sectors, 16, 0, __FILE__, __LINE__);
}


bool ISectorControl::Init() // FUNCTION: SHH 0x102a1bd0 // FUNCTION: SHH360 0x82385f00
{
	if (!IObject::Init())
		return false;

	for (int i = 0; i < m_sectors.Length(); ++i)
	{
		TString& name = m_sectors[i].m_sectorName;
		if (name.Contains(':'))
		{
			TArray<TString> tokens;
			name.GetDelimited(tokens, ':', false);
			if (!tokens.IsEmpty())
				name = tokens[0];
		}
	}
	return true;
}



TRndSector* ISectorControl::GetSector(const char* name) // FUNCTION: SHH 0x102a1d00 // STUB: SHH360 0x82383648
{
	TString lowerName(name);
	lowerName.ToLower();
	TResource<TRndWorld> world = TRndWorld::GetWorld();
	if (world.IsPtrValid())
	{
		TRndWorld* w = world.GetPtr();
		for (unsigned int i = 0; i < w->GetNumOfSectors(); ++i)
		{
			if (EqualsI(*w->GetSectorFileName(i), name) || TIDString(lowerName) == w->GetSectorName(i))
			{
				ASSERT(w->GetSector(i).IsPtrValid());
				return w->GetSector(i).GetPtr();
			}
		}
	}
	return 0;
}


void ISectorControl::Trigger() // FUNCTION: SHH 0x102a2030 // FUNCTION: SHH360 0x82384ad8
{
	IObject::Trigger();

	for (int i = 0; i < m_sectors.Length(); ++i)
	{
		TSector& aSector = m_sectors[i];
		TRndSector* pRndSector = GetSector(*aSector.m_sectorName);
		if (pRndSector)
			pRndSector->AdjustAmbientLight(aSector.m_ambientTint, TRGB(0.0f, 0.0f, 0.0f));
	}
}
void ISectorControl::UnTrigger() // FUNCTION: SHH 0x102a20e0 // FUNCTION: SHH360 0x82384bc0
{
	IObject::UnTrigger();

	for (int i = 0; i < m_sectors.Length(); ++i)
	{
		TSector& aSector = m_sectors[i];
		TRndSector* pRndSector = GetSector(*aSector.m_sectorName);
		if (pRndSector)
			pRndSector->AdjustAmbientLight(TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f));
	}
}
void ISectorControl::TSector::Prop_Serialize(TScriptDef* scriptDef) // FUNCTION: SHH 0x102a21c0 // FUNCTION: SHH360 0x823825d0
{
	scriptDef->Prop_AddComp("Name", m_sectorName, 0, esctSector);
	scriptDef->Prop_AddClr("Ambient Tint", m_ambientTint, 0);
}



// FUNCTION: SHH 0x102a2ff0 // FUNCTION: SHH360 0x8238a388
// FUNCTION: SHH 0x102a32b0 // FUNCTION: SHH360 0x82388108
// FUNCTION: SHH 0x102a5260 // FUNCTION: SHH360 0x82382e30
// FUNCTION: SHH 0x102a52f0 // FUNCTION: SHH360 0x823858e0
// FUNCTION: SHH 0x102a8880 // FUNCTION: SHH360 0x82383af8
// FUNCTION: SHH 0x102a8a70 // FUNCTION: SHH360 0x8238a4d0
// FUNCTION: SHH 0x102a8b20 // FUNCTION: SHH360 0x823859e0

// FUNCTION: SHH 0x102a3b40 ??0?$TArray@PAUTRndLight@@@@QAE@XZ // FUNCTION: SHH360 0x82382ae8
// FUNCTION: SHH 0x102a3bc0 ??1?$TArray@PAUTRndLight@@@@UAE@XZ // FUNCTION: SHH360 0x82384cc0
// FUNCTION: SHH 0x102a3cb0 ?OnHeapSwitch@?$TArray@PAUTRndLight@@@@UAEXXZ // FUNCTION: SHH360 0x82382b40
// FUNCTION: SHH 0x102a3cf0 ?OnHeapReset@?$TArray@PAUTRndLight@@@@UAEXXZ // FUNCTION: SHH360 0x82384d38
// FUNCTION: SHH 0x102a3db0 ?Add@?$TArray@PAUTRndLight@@@@QAEHABQAUTRndLight@@@Z // FUNCTION: SHH360 0x823861c0
// FUNCTION: SHH 0x102a3f10 ?Remove@?$TArray@PAUTRndLight@@@@QAE_NH@Z // FUNCTION: SHH360 0x82385738
// FUNCTION: SHH 0x102a4100 ??_E?$TArray@PAUTRndLight@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82384da0
// FUNCTION: SHH 0x102a4520 ?At@?$TArray@PAUTRndLight@@@@QAEAAPAUTRndLight@@H@Z // FUNCTION: SHH360 0x82382da8
// FUNCTION: SHH 0x102a4610 ?Erase@?$TArray@PAUTRndLight@@@@QAEXPAPAUTRndLight@@0@Z // FUNCTION: SHH360 0x82384e50
// FUNCTION: SHH 0x102a46f0 ?Expand@?$TArray@PAUTRndLight@@@@AAEXH@Z // FUNCTION: SHH360 0x82385838
// FUNCTION: SHH 0x102a4790 ?MoveToNewBuffer@?$TArray@PAUTRndLight@@@@AAEXXZ // FUNCTION: SHH360 0x82384ef8
// FUNCTION: SHH 0x102a8530 ?SetAllocLength@?$TArray@PAUTRndLight@@@@QAEXH@Z // FUNCTION: SHH360 0x82384f88
// FUNCTION: SHH 0x102a86e0 ?Allocate@?$TArray@PAUTRndLight@@@@CAPAPAUTRndLight@@H@Z // FUNCTION: SHH360 0x82383078

template TArray<TRndLight*>::TArray();
template TArray<TRndLight*>::~TArray();
template void TArray<TRndLight*>::OnHeapSwitch();
template void TArray<TRndLight*>::OnHeapReset();
template int TArray<TRndLight*>::Add(TRndLight* const&);
template bool TArray<TRndLight*>::Remove(int);
template TRndLight*& TArray<TRndLight*>::At(int);
template void TArray<TRndLight*>::Erase(TRndLight**, TRndLight**);
template void TArray<TRndLight*>::Expand(int);
template void TArray<TRndLight*>::MoveToNewBuffer();
template void TArray<TRndLight*>::SetAllocLength(int);
template TRndLight** TArray<TRndLight*>::Allocate(int);
// FUNCTION: SHH 0x102a3340 ??1?$IInstancePtr@UIDynamicLight@@@@QAE@XZ // FUNCTION: SHH360 0x82382960
template IInstancePtr<IDynamicLight>::~IInstancePtr();

// FUNCTION: SHH 0x102a3350 ??0?$TArray@UTControlledLight@ILightControl@@@@QAE@XZ // FUNCTION: SHH360 0x82382968
template TArray<ILightControl::TControlledLight>::TArray();
// FUNCTION: SHH 0x102a33d0 ??1?$TArray@UTControlledLight@ILightControl@@@@UAE@XZ // FUNCTION: SHH360 0x823854d8
template TArray<ILightControl::TControlledLight>::~TArray();
// FUNCTION: SHH 0x102a34d0 ?OnHeapSwitch@?$TArray@UTControlledLight@ILightControl@@@@UAEXXZ // FUNCTION: SHH360 0x823829c0
template void TArray<ILightControl::TControlledLight>::OnHeapSwitch();
// FUNCTION: SHH 0x102a3510 ?OnHeapReset@?$TArray@UTControlledLight@ILightControl@@@@UAEXXZ // FUNCTION: SHH360 0x82385578
template void TArray<ILightControl::TControlledLight>::OnHeapReset();
// FUNCTION: SHH 0x102a35e0 ??0?$TArray@UTControlledLightExclusion@ILightControl@@@@QAE@XZ // FUNCTION: SHH360 0x823829e8
template TArray<ILightControl::TControlledLightExclusion>::TArray();
// FUNCTION: SHH 0x102a3660 ??1?$TArray@UTControlledLightExclusion@ILightControl@@@@UAE@XZ // FUNCTION: SHH360 0x82389470
template TArray<ILightControl::TControlledLightExclusion>::~TArray();
// FUNCTION: SHH 0x102a3780 ?OnHeapSwitch@?$TArray@UTControlledLightExclusion@ILightControl@@@@UAEXXZ // FUNCTION: SHH360 0x82382a40
template void TArray<ILightControl::TControlledLightExclusion>::OnHeapSwitch();
// FUNCTION: SHH 0x102a37c0 ?OnHeapReset@?$TArray@UTControlledLightExclusion@ILightControl@@@@UAEXXZ // FUNCTION: SHH360 0x82389510
template void TArray<ILightControl::TControlledLightExclusion>::OnHeapReset();
// FUNCTION: SHH 0x102a38b0 ??0?$TArray@UTSector@ISectorControl@@@@QAE@XZ // FUNCTION: SHH360 0x82382a68
template TArray<ISectorControl::TSector>::TArray();
// FUNCTION: SHH 0x102a3930 ??1?$TArray@UTSector@ISectorControl@@@@UAE@XZ // FUNCTION: SHH360 0x82385608
template TArray<ISectorControl::TSector>::~TArray();
// FUNCTION: SHH 0x102a3a30 ?OnHeapSwitch@?$TArray@UTSector@ISectorControl@@@@UAEXXZ // FUNCTION: SHH360 0x82382ac0
template void TArray<ISectorControl::TSector>::OnHeapSwitch();
// FUNCTION: SHH 0x102a3a70 ?OnHeapReset@?$TArray@UTSector@ISectorControl@@@@UAEXXZ // FUNCTION: SHH360 0x823856a8
template void TArray<ISectorControl::TSector>::OnHeapReset();
// FUNCTION: SHH 0x102a4040 ??_G?$TArray@UTControlledLight@ILightControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82385798
// FUNCTION: SHH 0x102a4080 ??_G?$TArray@UTControlledLightExclusion@ILightControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823895a0
// FUNCTION: SHH 0x102a40c0 ??_E?$TArray@UTSector@ISectorControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823857e8
// FUNCTION: SHH 0x102a4140 ?At@?$TArray@UTControlledLight@ILightControl@@@@QAEAAUTControlledLight@ILightControl@@H@Z // FUNCTION: SHH360 0x82382bb0
template ILightControl::TControlledLight& TArray<ILightControl::TControlledLight>::At(int);
// FUNCTION: SHH 0x102a4230 ??$Destroy@PAUTControlledLight@ILightControl@@@opt@@YAXPAUTControlledLight@ILightControl@@0@Z // FUNCTION: SHH360 0x82384df0
template void opt::Destroy<ILightControl::TControlledLight*>(ILightControl::TControlledLight*, ILightControl::TControlledLight*);
// FUNCTION: SHH 0x102a42e0 ?At@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEAAUTControlledLightExclusion@ILightControl@@H@Z // FUNCTION: SHH360 0x82382c58
template ILightControl::TControlledLightExclusion& TArray<ILightControl::TControlledLightExclusion>::At(int);
// FUNCTION: SHH 0x102a43d0 ?At@?$TArray@UTSector@ISectorControl@@@@QAEAAUTSector@ISectorControl@@H@Z // FUNCTION: SHH360 0x82382d00
template ISectorControl::TSector& TArray<ISectorControl::TSector>::At(int);
// FUNCTION: SHH 0x102a44c0 ??$Destroy@PAUTSector@ISectorControl@@@opt@@YAXPAUTSector@ISectorControl@@0@Z // FUNCTION: SHH360 0x82384e20
template void opt::Destroy<ISectorControl::TSector*>(ISectorControl::TSector*, ISectorControl::TSector*);
// FUNCTION: SHH 0x102a5240 ??1?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAE@XZ // FUNCTION: SHH360 0x82388240
template TProperty_GroupList<ILightControl::TControlledLight>::~TProperty_GroupList();
// FUNCTION: SHH 0x102a52d0 ??1?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAE@XZ // FUNCTION: SHH360 0x82388298
template TProperty_GroupList<ILightControl::TControlledLightExclusion>::~TProperty_GroupList();
// FUNCTION: SHH 0x102a5370 ??1?$TProperty_GroupList@UTSector@ISectorControl@@@@UAE@XZ // FUNCTION: SHH360 0x823882f0
template TProperty_GroupList<ISectorControl::TSector>::~TProperty_GroupList();
// FUNCTION: SHH 0x102a53b0 ?GetTypeInfo@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82388530
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLight>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102a53e0 ?IsTypeOf@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82388568
template bool TProperty_GroupList<ILightControl::TControlledLight>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102a5460 ?GetParentTypeInfo@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823884f8
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLight>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102a5490 ?GetTypeName@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAEPBDXZ // FUNCTION: SHH360 0x82388388
template char const* TProperty_GroupList<ILightControl::TControlledLight>::GetTypeName();
// FUNCTION: SHH 0x102a54b0 ?NewProperty@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82388688
template TProperty* TProperty_GroupList<ILightControl::TControlledLight>::NewProperty()const ;
// FUNCTION: SHH 0x102a5590 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82388398
template void* TProperty_GroupList<ILightControl::TControlledLight>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102a55c0 ?GetValue@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UBEPAUTControlledLight@ILightControl@@QAXF@Z // FUNCTION: SHH360 0x823883a8
template ILightControl::TControlledLight* TProperty_GroupList<ILightControl::TControlledLight>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102a5660 ?SetValue@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAEXPAXABQAUTControlledLight@ILightControl@@F@Z // FUNCTION: SHH360 0x823885f8
template void TProperty_GroupList<ILightControl::TControlledLight>::SetValue(void*, ILightControl::TControlledLight* const&, short);
// FUNCTION: SHH 0x102a5760 ?SerializeList@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x8238a190
template void TProperty_GroupList<ILightControl::TControlledLight>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102a58b0 ?SerializeItem@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82388440
template void TProperty_GroupList<ILightControl::TControlledLight>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a5910 ?ConstrainItem@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x823884b0
template void TProperty_GroupList<ILightControl::TControlledLight>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102a5950 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82389808
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::NewProperty()const ;
// FUNCTION: SHH 0x102a5a00 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // FUNCTION: SHH360 0x8238a290
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102a5ad0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // FUNCTION: SHH360 0x823867a8
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102a5b10 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // FUNCTION: SHH360 0x823863e8
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102a5b50 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82386418
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102a5bb0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82386478
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a5c30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // FUNCTION: SHH360 0x823864b0
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::Constrain(void*, short);
// FUNCTION: SHH 0x102a5ce0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTControlledLight@ILightControl@@@@QAX@Z // FUNCTION: SHH360 0x82386550
template TArray<ILightControl::TControlledLight>& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102a5d40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTControlledLight@ILightControl@@QAXF@Z // FUNCTION: SHH360 0x823865d0
template ILightControl::TControlledLight& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102a5e00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x823866f8
template bool TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLight>, ILightControl::TControlledLight, TProperty_GroupInterface, ILightControl::TControlledLight*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102a5e80 ?GetTypeInfo@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823888e0
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102a5eb0 ?IsTypeOf@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82388918
template bool TProperty_GroupList<ILightControl::TControlledLightExclusion>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102a5f30 ?GetParentTypeInfo@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823888a8
template TTypeInfoPrim TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102a5f60 ?GetTypeName@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAEPBDXZ // FUNCTION: SHH360 0x82388738
template char const* TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetTypeName();
// FUNCTION: SHH 0x102a5f80 ?NewProperty@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823889a8
template TProperty* TProperty_GroupList<ILightControl::TControlledLightExclusion>::NewProperty()const ;
// FUNCTION: SHH 0x102a6060 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82388748
template void* TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102a6090 ?GetValue@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UBEPAUTControlledLightExclusion@ILightControl@@QAXF@Z // FUNCTION: SHH360 0x82388758
template ILightControl::TControlledLightExclusion* TProperty_GroupList<ILightControl::TControlledLightExclusion>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102a6130 ?SetValue@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAEXPAXABQAUTControlledLightExclusion@ILightControl@@F@Z // FUNCTION: SHH360 0x8238a6b0
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::SetValue(void*, ILightControl::TControlledLightExclusion* const&, short);
// FUNCTION: SHH 0x102a6270 ?SerializeList@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x8238af98
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102a63f0 ?SerializeItem@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823887f0
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a6450 ?ConstrainItem@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82388860
template void TProperty_GroupList<ILightControl::TControlledLightExclusion>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102a6490 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82389880
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::NewProperty()const ;
// FUNCTION: SHH 0x102a6540 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // FUNCTION: SHH360 0x8238b0a0
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102a6640 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // FUNCTION: SHH360 0x8238a8d0
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102a6680 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // FUNCTION: SHH360 0x82386848
template int TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102a66c0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82386878
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102a6720 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823868d8
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a67a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82386910
template void TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::Constrain(void*, short);
// FUNCTION: SHH 0x102a6850 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTControlledLightExclusion@ILightControl@@@@QAX@Z // FUNCTION: SHH360 0x823869b0
template TArray<ILightControl::TControlledLightExclusion>& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102a68b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTControlledLightExclusion@ILightControl@@QAXF@Z // FUNCTION: SHH360 0x82386a30
template ILightControl::TControlledLightExclusion& TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102a6970 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82386b58
template bool TPropertyTemplateBase<TProperty_GroupList<ILightControl::TControlledLightExclusion>, ILightControl::TControlledLightExclusion, TProperty_GroupInterface, ILightControl::TControlledLightExclusion*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102a69f0 ?GetTypeInfo@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82388cb8
template TTypeInfoPrim TProperty_GroupList<ISectorControl::TSector>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102a6a20 ?IsTypeOf@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82388cf0
template bool TProperty_GroupList<ISectorControl::TSector>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102a6aa0 ?GetParentTypeInfo@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82388bc8
template TTypeInfoPrim TProperty_GroupList<ISectorControl::TSector>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102a6ad0 ?GetTypeName@?$TProperty_GroupList@UTSector@ISectorControl@@@@UAEPBDXZ // FUNCTION: SHH360 0x82388a58
template char const* TProperty_GroupList<ISectorControl::TSector>::GetTypeName();
// FUNCTION: SHH 0x102a6af0 ?NewProperty@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82388d80
template TProperty* TProperty_GroupList<ISectorControl::TSector>::NewProperty()const ;
// FUNCTION: SHH 0x102a6bd0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82388a68
template void* TProperty_GroupList<ISectorControl::TSector>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102a6c00 ?GetValue@?$TProperty_GroupList@UTSector@ISectorControl@@@@UBEPAUTSector@ISectorControl@@QAXF@Z // FUNCTION: SHH360 0x82388a78
template ISectorControl::TSector* TProperty_GroupList<ISectorControl::TSector>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102a6ca0 ?SetValue@?$TProperty_GroupList@UTSector@ISectorControl@@@@UAEXPAXABQAUTSector@ISectorControl@@F@Z // FUNCTION: SHH360 0x82388c00
template void TProperty_GroupList<ISectorControl::TSector>::SetValue(void*, ISectorControl::TSector* const&, short);
// FUNCTION: SHH 0x102a6df0 ?SerializeList@?$TProperty_GroupList@UTSector@ISectorControl@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x823898f8
template void TProperty_GroupList<ISectorControl::TSector>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102a6f60 ?SerializeItem@?$TProperty_GroupList@UTSector@ISectorControl@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82388b10
template void TProperty_GroupList<ISectorControl::TSector>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a6fc0 ?ConstrainItem@?$TProperty_GroupList@UTSector@ISectorControl@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82388b80
template void TProperty_GroupList<ISectorControl::TSector>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102a7000 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82389a00
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::NewProperty()const ;
// FUNCTION: SHH 0x102a70b0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82389a78
template int TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102a71b0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82387008
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102a71f0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // FUNCTION: SHH360 0x82386c48
template int TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102a7230 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82386c78
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102a7290 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82386cd8
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102a7310 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82386d10
template void TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::Constrain(void*, short);
// FUNCTION: SHH 0x102a73c0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTSector@ISectorControl@@@@QAX@Z // FUNCTION: SHH360 0x82386db0
template TArray<ISectorControl::TSector>& TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102a7420 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTSector@ISectorControl@@QAXF@Z // FUNCTION: SHH360 0x82386e30
template ISectorControl::TSector& TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102a74e0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82386f58
template bool TPropertyTemplateBase<TProperty_GroupList<ISectorControl::TSector>, ISectorControl::TSector, TProperty_GroupInterface, ISectorControl::TSector*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102a7560 ??_E?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82388df0
// FUNCTION: SHH 0x102a76f0 ??_E?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82388e70
// FUNCTION: SHH 0x102a77a0 ??_E?$TProperty_GroupList@UTSector@ISectorControl@@@@UAEPAXI@Z// FUNCTION: SHH 0x102a78a0 ?SetLength@?$TArray@UTControlledLight@ILightControl@@@@QAEXHABUTControlledLight@ILightControl@@@Z // FUNCTION: SHH360 0x82388ef0 // FUNCTION: SHH360 0x82389b08
template void TArray<ILightControl::TControlledLight>::SetLength(int, ILightControl::TControlledLight const&);
// FUNCTION: SHH 0x102a79e0 ?Add@?$TArray@UTControlledLight@ILightControl@@@@QAEHABUTControlledLight@ILightControl@@@Z // FUNCTION: SHH360 0x82389bb0
template int TArray<ILightControl::TControlledLight>::Add(ILightControl::TControlledLight const&);
// FUNCTION: SHH 0x102a7c20 ?Remove@?$TArray@UTControlledLight@ILightControl@@@@QAE_NH@Z // FUNCTION: SHH360 0x82385920
template bool TArray<ILightControl::TControlledLight>::Remove(int);
// FUNCTION: SHH 0x102a7c90 ?SetLength@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEXHABUTControlledLightExclusion@ILightControl@@@Z // FUNCTION: SHH360 0x8238ac00
template void TArray<ILightControl::TControlledLightExclusion>::SetLength(int, ILightControl::TControlledLightExclusion const&);
// FUNCTION: SHH 0x102a7dd0 ?Add@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEHABUTControlledLightExclusion@ILightControl@@@Z // FUNCTION: SHH360 0x8238aca8
template int TArray<ILightControl::TControlledLightExclusion>::Add(ILightControl::TControlledLightExclusion const&);
// FUNCTION: SHH 0x102a8030 ?Remove@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAE_NH@Z // FUNCTION: SHH360 0x8238a768
template bool TArray<ILightControl::TControlledLightExclusion>::Remove(int);
// FUNCTION: SHH 0x102a80a0 ?SetLength@?$TArray@UTSector@ISectorControl@@@@QAEXHABUTSector@ISectorControl@@@Z // FUNCTION: SHH360 0x82389030
template void TArray<ISectorControl::TSector>::SetLength(int, ISectorControl::TSector const&);
// FUNCTION: SHH 0x102a8230 ?Add@?$TArray@UTSector@ISectorControl@@@@QAEHABUTSector@ISectorControl@@@Z // FUNCTION: SHH360 0x823890f8
template int TArray<ISectorControl::TSector>::Add(ISectorControl::TSector const&);
// FUNCTION: SHH 0x102a84c0 ?Remove@?$TArray@UTSector@ISectorControl@@@@QAE_NH@Z // FUNCTION: SHH360 0x82385980
template bool TArray<ISectorControl::TSector>::Remove(int);
// FUNCTION: SHH 0x102a8730 ??$rtti_cast@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@@@YAPAU?$TProperty_GroupList@UTControlledLight@ILightControl@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82386688
template TProperty_GroupList<ILightControl::TControlledLight>* rtti_cast<TProperty_GroupList<ILightControl::TControlledLight> >(TRTTI*);
// FUNCTION: SHH 0x102a87a0 ??$rtti_cast@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@@@YAPAU?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82386ae8
template TProperty_GroupList<ILightControl::TControlledLightExclusion>* rtti_cast<TProperty_GroupList<ILightControl::TControlledLightExclusion> >(TRTTI*);
// FUNCTION: SHH 0x102a8810 ??$rtti_cast@U?$TProperty_GroupList@UTSector@ISectorControl@@@@@@YAPAU?$TProperty_GroupList@UTSector@ISectorControl@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82386ee8
template TProperty_GroupList<ISectorControl::TSector>* rtti_cast<TProperty_GroupList<ISectorControl::TSector> >(TRTTI*);
// FUNCTION: SHH 0x102a8bc0 ?Erase@?$TArray@UTControlledLight@ILightControl@@@@QAEXPAUTControlledLight@ILightControl@@0@Z // FUNCTION: SHH360 0x823850a0
template void TArray<ILightControl::TControlledLight>::Erase(ILightControl::TControlledLight*, ILightControl::TControlledLight*);
// FUNCTION: SHH 0x102a8cb0 ?Expand@?$TArray@UTControlledLight@ILightControl@@@@AAEXH@Z // FUNCTION: SHH360 0x823891e0
template void TArray<ILightControl::TControlledLight>::Expand(int);
// FUNCTION: SHH 0x102a8d50 ?MoveToNewBuffer@?$TArray@UTControlledLight@ILightControl@@@@AAEXXZ // FUNCTION: SHH360 0x82387288
template void TArray<ILightControl::TControlledLight>::MoveToNewBuffer();
// FUNCTION: SHH 0x102a8dd0 ?Erase@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEXPAUTControlledLightExclusion@ILightControl@@0@Z // FUNCTION: SHH360 0x8238a5a8
template void TArray<ILightControl::TControlledLightExclusion>::Erase(ILightControl::TControlledLightExclusion*, ILightControl::TControlledLightExclusion*);
// FUNCTION: SHH 0x102a8ef0 ?Expand@?$TArray@UTControlledLightExclusion@ILightControl@@@@AAEXH@Z // FUNCTION: SHH360 0x8238ab58
template void TArray<ILightControl::TControlledLightExclusion>::Expand(int);
// FUNCTION: SHH 0x102a8f90 ?MoveToNewBuffer@?$TArray@UTControlledLightExclusion@ILightControl@@@@AAEXXZ // FUNCTION: SHH360 0x8238a9b0
template void TArray<ILightControl::TControlledLightExclusion>::MoveToNewBuffer();
// FUNCTION: SHH 0x102a9010 ?Erase@?$TArray@UTSector@ISectorControl@@@@QAEXPAUTSector@ISectorControl@@0@Z // FUNCTION: SHH360 0x82385170
template void TArray<ISectorControl::TSector>::Erase(ISectorControl::TSector*, ISectorControl::TSector*);
// FUNCTION: SHH 0x102a9110 ?Expand@?$TArray@UTSector@ISectorControl@@@@AAEXH@Z // FUNCTION: SHH360 0x82387318
template void TArray<ISectorControl::TSector>::Expand(int);
// FUNCTION: SHH 0x102a91b0 ?MoveToNewBuffer@?$TArray@UTSector@ISectorControl@@@@AAEXXZ // FUNCTION: SHH360 0x82385a48
template void TArray<ISectorControl::TSector>::MoveToNewBuffer();
// FUNCTION: SHH 0x102a9270 ?SetAllocLength@?$TArray@UTControlledLight@ILightControl@@@@QAEXH@Z // FUNCTION: SHH360 0x823873c0
template void TArray<ILightControl::TControlledLight>::SetAllocLength(int);
// FUNCTION: SHH 0x102a93e0 ?Allocate@?$TArray@UTControlledLight@ILightControl@@@@CAPAUTControlledLight@ILightControl@@H@Z // FUNCTION: SHH360 0x82383218
template ILightControl::TControlledLight* TArray<ILightControl::TControlledLight>::Allocate(int);
// FUNCTION: SHH 0x102a94f0 ?SetAllocLength@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAEXH@Z // FUNCTION: SHH360 0x8238aa40
template void TArray<ILightControl::TControlledLightExclusion>::SetAllocLength(int);
// FUNCTION: SHH 0x102a96a0 ?Allocate@?$TArray@UTControlledLightExclusion@ILightControl@@@@CAPAUTControlledLightExclusion@ILightControl@@H@Z // FUNCTION: SHH360 0x82383240
template ILightControl::TControlledLightExclusion* TArray<ILightControl::TControlledLightExclusion>::Allocate(int);
// FUNCTION: SHH 0x102a97b0 ?SetAllocLength@?$TArray@UTSector@ISectorControl@@@@QAEXH@Z // FUNCTION: SHH360 0x82385b28
template void TArray<ISectorControl::TSector>::SetAllocLength(int);
// FUNCTION: SHH 0x102a9910 ?Allocate@?$TArray@UTSector@ISectorControl@@@@CAPAUTSector@ISectorControl@@H@Z // FUNCTION: SHH360 0x82383268
template ISectorControl::TSector* TArray<ISectorControl::TSector>::Allocate(int);
// FUNCTION: SHH 0x102a9cf0 ?CreateInstance@?$TScriptDefTemplate@UILightControl@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823826a8
template IInstance* TScriptDefTemplate<ILightControl>::CreateInstance();
// FUNCTION: SHH 0x102a9e70 ?GetTypeInfo@?$TScriptDefTemplate@UILightControl@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82383880
template TTypeInfoPrim TScriptDefTemplate<ILightControl>::GetTypeInfo();
// FUNCTION: SHH 0x102a9ea0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILightControl@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82389e88
template IInstance* TScriptDefTemplate<ILightControl>::CreateDefaultInstance();
// FUNCTION: SHH 0x102aa090 ?CreateInstance@?$TScriptDefTemplate@UISectorControl@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823827d8
template IInstance* TScriptDefTemplate<ISectorControl>::CreateInstance();
// FUNCTION: SHH 0x102aa210 ?GetTypeInfo@?$TScriptDefTemplate@UISectorControl@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823838b8
template TTypeInfoPrim TScriptDefTemplate<ISectorControl>::GetTypeInfo();
// FUNCTION: SHH 0x102aa240 ?CreateDefaultInstance@?$TScriptDefTemplate@UISectorControl@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823860c8
template IInstance* TScriptDefTemplate<ISectorControl>::CreateDefaultInstance();

// Remaining functions owned by this object.










// FUNCTION: SHH 0x102a3030 ??HTRGB@@QBE?AU0@ABU0@@Z // FUNCTION: SHH360 0x823821d8
// FUNCTION: SHH 0x102a30e0 ??GTRGB@@QBE?AU0@ABU0@@Z // FUNCTION: SHH360 0x82382210
// FUNCTION: SHH 0x102a3f80 ??$Prop_AddInstPtr@UIDynamicLight@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIDynamicLight@@@@G@Z // FUNCTION: SHH360 0x82388168
template TProperty* TScriptDef::Prop_AddInstPtr<IDynamicLight>(const char*, IInstancePtr<IDynamicLight>&, unsigned short);
// FUNCTION: SHH 0x102a4840 ??$Prop_AddGrpList__@UTControlledLight@ILightControl@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTControlledLight@ILightControl@@@@FG0H@Z // FUNCTION: SHH360 0x82389f88
template TProperty* TPropertySystem::Prop_AddGrpList__<ILightControl::TControlledLight, TScriptDef>(const char*, TArray<ILightControl::TControlledLight>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x102a4b80 ??$Prop_AddGrpList__@UTControlledLightExclusion@ILightControl@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTControlledLightExclusion@ILightControl@@@@FG0H@Z // FUNCTION: SHH360 0x8238ad88
template TProperty* TPropertySystem::Prop_AddGrpList__<ILightControl::TControlledLightExclusion, TScriptDef>(const char*, TArray<ILightControl::TControlledLightExclusion>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x102a4ed0 ??$Prop_AddGrpList__@UTSector@ISectorControl@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSector@ISectorControl@@@@FG0H@Z // FUNCTION: SHH360 0x823895f0
// FUNCTION: SHH 0x102a5390 ??1TSector@ISectorControl@@QAE@XZ // FUNCTION: SHH360 0x82382e68
// FUNCTION: SHH 0x102a75a0 ??4TControlledLight@ILightControl@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82383928
// FUNCTION: SHH 0x102a7730 ??4TControlledLightExclusion@ILightControl@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x8238a468
// FUNCTION: SHH 0x102a77e0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // FUNCTION: SHH360 0x82387068
// FUNCTION: SHH 0x102a7820 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // FUNCTION: SHH360 0x823870e8
// FUNCTION: SHH 0x102a7860 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // FUNCTION: SHH360 0x82387168
// FUNCTION: SHH 0x102a9430 ??$UninitializedCopy@PAUTControlledLight@ILightControl@@PAU12@@opt@@YAXPAUTControlledLight@ILightControl@@00@Z // FUNCTION: SHH360 0x82385ad8
// FUNCTION: SHH 0x102a96f0 ??$UninitializedCopy@PAUTControlledLightExclusion@ILightControl@@PAU12@@opt@@YAXPAUTControlledLightExclusion@ILightControl@@00@Z // FUNCTION: SHH360 0x8238a930
// FUNCTION: SHH 0x102a9960 ??$UninitializedCopy@PAUTSector@ISectorControl@@PAU12@@opt@@YAXPAUTSector@ISectorControl@@00@Z // FUNCTION: SHH360 0x82385260
// FUNCTION: SHH 0x102a99d0 ??$Move@PAUTControlledLightExclusion@ILightControl@@PAU12@@opt@@YAXPAUTControlledLightExclusion@ILightControl@@00@Z // FUNCTION: SHH360 0x8238a980
// FUNCTION: SHH 0x102a9aa0 ??$Move@PAUTSector@ISectorControl@@PAU12@@opt@@YAXPAUTSector@ISectorControl@@00@Z // FUNCTION: SHH360 0x823852e0
// FUNCTION: SHH 0x102a9b30 ??$MoveOpt@PAUTControlledLight@ILightControl@@PAU12@@detail@opt@@YAXPAUTControlledLight@ILightControl@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82385310
// FUNCTION: SHH 0x102a9c20 ??$placement_new@UTSector@ISectorControl@@U12@@@YAPAUTSector@ISectorControl@@PAXABU01@@Z // FUNCTION: SHH360 0x823832b0
// FUNCTION: SHH 0x102aa040 ??_G?$TScriptDefTemplate@UILightControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823828b0
// FUNCTION: SHH 0x102aa3e0 ??_E?$TScriptDefTemplate@UISectorControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82382900

// FUNCTION: SHH360 0x82382248 ?GetLight@IDynamicLight@@QAAPAUTRndLight@@XZ
// FUNCTION: SHH360 0x82382250 ??0TSector@ISectorControl@@QAA@XZ
// FUNCTION: SHH360 0x82382298 ?SetActive@TRndLight@@QAAX_N@Z
// FUNCTION: SHH360 0x823822d8 ?IsActive@TRndLight@@QBA_NXZ
// FUNCTION: SHH360 0x82382328 ?GetColor@TRndLight@@QBAABUTRndColor@@XZ
// FUNCTION: SHH360 0x82382380 ?Name@TRndLight@@QAAABUTIDString@@XZ
// FUNCTION: SHH360 0x82382388 ?GetNumProjectors@TRndSector@@QAAHXZ
// FUNCTION: SHH360 0x82382390 ?GetNumPixelLights@TRndSector@@QAAHXZ
// FUNCTION: SHH360 0x82382398 ?GetSectorFileNames@TRndWorld@@QBAABU?$TArray@UTString@@@@XZ
// FUNCTION: SHH360 0x823823a0 ??1?$TScriptDefTemplate@UILightControl@@@@UAA@XZ
// FUNCTION: SHH360 0x82382560 ??1?$TScriptDefTemplate@UISectorControl@@@@UAA@XZ
// FUNCTION: SHH360 0x82382650 ??0?$TScriptDefTemplate@UILightControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82382698 ?GetRTTIName@ILightControl@@SAPBDXZ
// FUNCTION: SHH360 0x82382780 ??0?$TScriptDefTemplate@UISectorControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x823827c8 ?GetRTTIName@ISectorControl@@SAPBDXZ
// FUNCTION: SHH360 0x82382950 ??0?$IInstancePtr@UIDynamicLight@@@@QAA@XZ
// FUNCTION: SHH360 0x823829e0 ?Length@?$TArray@UTControlledLight@ILightControl@@@@QBAHXZ
// FUNCTION: SHH360 0x82382a60 ?Length@?$TArray@UTControlledLightExclusion@ILightControl@@@@QBAHXZ
// FUNCTION: SHH360 0x82382ae0 ?Length@?$TArray@UTSector@ISectorControl@@@@QBAHXZ
// FUNCTION: SHH360 0x82382b60 ?Length@?$TArray@PAUTRndLight@@@@QBAHXZ
// FUNCTION: SHH360 0x82382b68 ??$?0UIDynamicLight@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIDynamicLight@@@@@Z
// FUNCTION: SHH360 0x82382b78 ?IsPtrType@?$type_utils@PAUTRndLight@@@@SA_NXZ
// FUNCTION: SHH360 0x82382b80 ?IsInGlobalHeap@?$type_utils@PAUTRndLight@@@@SA_NPBUTRndLight@@@Z
// FUNCTION: SHH360 0x82382b88 ?GetPtr@?$IInstancePtr@UIDynamicLight@@@@QBAPAUIDynamicLight@@XZ
// FUNCTION: SHH360 0x82382b90 ?Begin@?$TArray@UTControlledLight@ILightControl@@@@QAAPAUTControlledLight@ILightControl@@XZ
// FUNCTION: SHH360 0x82382b98 ?End@?$TArray@UTControlledLight@ILightControl@@@@QAAPAUTControlledLight@ILightControl@@XZ
// FUNCTION: SHH360 0x82382c38 ?Begin@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAAPAUTControlledLightExclusion@ILightControl@@XZ
// FUNCTION: SHH360 0x82382c40 ?End@?$TArray@UTControlledLightExclusion@ILightControl@@@@QAAPAUTControlledLightExclusion@ILightControl@@XZ
// FUNCTION: SHH360 0x82382ce0 ?Begin@?$TArray@UTSector@ISectorControl@@@@QAAPAUTSector@ISectorControl@@XZ
// FUNCTION: SHH360 0x82382ce8 ?End@?$TArray@UTSector@ISectorControl@@@@QAAPAUTSector@ISectorControl@@XZ
// FUNCTION: SHH360 0x82382d88 ?Begin@?$TArray@PAUTRndLight@@@@QAAPAPAUTRndLight@@XZ
// FUNCTION: SHH360 0x82382d90 ?End@?$TArray@PAUTRndLight@@@@QAAPAPAUTRndLight@@XZ
// FUNCTION: SHH360 0x82382e70 ??4TSector@ISectorControl@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82382ed0 ??4?$IInstancePtr@UIDynamicLight@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x823830a0 ??$DestroyOpt@PAPAUTRndLight@@@detail@opt@@YAXPAPAUTRndLight@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823830a8 ??_GTControlledLight@ILightControl@@QAAPAXI@Z
// FUNCTION: SHH360 0x82383108 ??0TSector@ISectorControl@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82383160 ??_GTSector@ISectorControl@@QAAPAXI@Z
// FUNCTION: SHH360 0x823831b0 ?IsPtrType@?$type_utils@UTControlledLight@ILightControl@@@@SA_NXZ
// FUNCTION: SHH360 0x823831b8 ?IsInGlobalHeap@?$type_utils@UTControlledLight@ILightControl@@@@SA_NABUTControlledLight@ILightControl@@@Z
// FUNCTION: SHH360 0x823831c0 ?IsPtrType@?$type_utils@UTControlledLightExclusion@ILightControl@@@@SA_NXZ
// FUNCTION: SHH360 0x823831c8 ?IsInGlobalHeap@?$type_utils@UTControlledLightExclusion@ILightControl@@@@SA_NABUTControlledLightExclusion@ILightControl@@@Z
// FUNCTION: SHH360 0x823831d0 ?IsPtrType@?$type_utils@UTSector@ISectorControl@@@@SA_NXZ
// FUNCTION: SHH360 0x823831d8 ?IsInGlobalHeap@?$type_utils@UTSector@ISectorControl@@@@SA_NABUTSector@ISectorControl@@@Z
// FUNCTION: SHH360 0x823831e0 ??0?$IInstancePtr@UIDynamicLight@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x823831f0 ??$UninitializedCopyOpt@PAPAUTRndLight@@PAPAU1@@detail@opt@@YAXPAPAUTRndLight@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82383290 ??$MoveOpt@PAUTRndLight@@@detail@opt@@YAXPAPAUTRndLight@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82383318 ?GetRTTI@ILightControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82383350 ?GetRTTI@ISectorControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823838f0 ??B?$IInstancePtr@UIDynamicLight@@@@QBAPAUIDynamicLight@@XZ
// FUNCTION: SHH360 0x823838f8 ??C?$IInstancePtr@UIDynamicLight@@@@QBAPAUIDynamicLight@@XZ
// FUNCTION: SHH360 0x82383900 ??A?$TArray@UTControlledLight@ILightControl@@@@QAAAAUTControlledLight@ILightControl@@H@Z
// FUNCTION: SHH360 0x82383908 ??A?$TArray@UTControlledLightExclusion@ILightControl@@@@QAAAAUTControlledLightExclusion@ILightControl@@H@Z
// FUNCTION: SHH360 0x82383910 ??A?$TArray@UTSector@ISectorControl@@@@QAAAAUTSector@ISectorControl@@H@Z
// FUNCTION: SHH360 0x82383918 ??A?$TArray@PAUTRndLight@@@@QAAAAPAUTRndLight@@H@Z
// FUNCTION: SHH360 0x82383920 ??$Destroy@PAPAUTRndLight@@@opt@@YAXPAPAUTRndLight@@0@Z
// FUNCTION: SHH360 0x82383a28 ??$DestroyOpt@PAUTControlledLight@ILightControl@@@detail@opt@@YAXPAUTControlledLight@ILightControl@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82383a80 ??$DestroyOpt@PAUTSector@ISectorControl@@@detail@opt@@YAXPAUTSector@ISectorControl@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82383ad0 ??$UninitializedCopy@PAPAUTRndLight@@PAPAU1@@opt@@YAXPAPAUTRndLight@@00@Z
// FUNCTION: SHH360 0x82383bf8 ??$Move@PAPAUTRndLight@@PAPAU1@@opt@@YAXPAPAUTRndLight@@00@Z
// FUNCTION: SHH360 0x82383c18 ??$UninitializedCopyOpt@PAUTSector@ISectorControl@@PAU12@@detail@opt@@YAXPAUTSector@ISectorControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82383c90 ??$placement_new@UTControlledLight@ILightControl@@U12@@@YAPAUTControlledLight@ILightControl@@PAXABU01@@Z
// FUNCTION: SHH360 0x82383ca8 ??$MoveOpt@PAUTSector@ISectorControl@@PAU12@@detail@opt@@YAXPAUTSector@ISectorControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82385290 ??$UninitializedCopyOpt@PAUTControlledLight@ILightControl@@PAU12@@detail@opt@@YAXPAUTControlledLight@ILightControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82385c20 ??$Move@PAUTControlledLight@ILightControl@@PAU12@@opt@@YAXPAUTControlledLight@ILightControl@@00@Z
// FUNCTION: SHH360 0x82385ec8 ??1ISectorControl@@UAA@XZ
// FUNCTION: SHH360 0x823862a0 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x823862f8 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x82386350 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x823863a8 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLight@ILightControl@@@@UTControlledLight@ILightControl@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x823865c0 ?GetRTTIName@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@SAPBDXZ
// FUNCTION: SHH360 0x82386650 ?GetRTTI@?$TProperty_GroupList@UTControlledLight@ILightControl@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82386808 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@UTControlledLightExclusion@ILightControl@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x82386a20 ?GetRTTIName@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@SAPBDXZ
// FUNCTION: SHH360 0x82386ab0 ?GetRTTI@?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82386c08 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSector@ISectorControl@@@@UTSector@ISectorControl@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x82386e20 ?GetRTTIName@?$TProperty_GroupList@UTSector@ISectorControl@@@@SAPBDXZ
// FUNCTION: SHH360 0x82386eb0 ?GetRTTI@?$TProperty_GroupList@UTSector@ISectorControl@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823871e8 ??$DestroyOpt@PAUTControlledLightExclusion@ILightControl@@@detail@opt@@YAXPAUTControlledLightExclusion@ILightControl@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82388210 ??$Destroy@PAUTControlledLightExclusion@ILightControl@@@opt@@YAXPAUTControlledLightExclusion@ILightControl@@0@Z
// FUNCTION: SHH360 0x82388348 ??0?$TProperty_GroupList@UTControlledLight@ILightControl@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x823886f8 ??0?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82388a18 ??0?$TProperty_GroupList@UTSector@ISectorControl@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82388f70 ??0?$TProperty_GroupList@UTControlledLight@ILightControl@@@@QAA@XZ
// FUNCTION: SHH360 0x82388fb0 ??0?$TProperty_GroupList@UTControlledLightExclusion@ILightControl@@@@QAA@XZ
// FUNCTION: SHH360 0x82388ff0 ??0?$TProperty_GroupList@UTSector@ISectorControl@@@@QAA@XZ
// FUNCTION: SHH360 0x82389f80 ??$Prop_AddGrpList_@UTSector@ISectorControl@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTSector@ISectorControl@@@@FG0H@Z
// FUNCTION: SHH360 0x8238a318 ??0?$TArray@UTString@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x8238a460 ??$Prop_AddGrpList_@UTControlledLight@ILightControl@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTControlledLight@ILightControl@@@@FG0H@Z
// FUNCTION: SHH360 0x8238a698 ??$placement_new@UTControlledLightExclusion@ILightControl@@U12@@@YAPAUTControlledLightExclusion@ILightControl@@PAXABU01@@Z
// FUNCTION: SHH360 0x8238a7c8 ??$UninitializedCopyOpt@PAUTControlledLightExclusion@ILightControl@@PAU12@@detail@opt@@YAXPAUTControlledLightExclusion@ILightControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8238a818 ??$MoveOpt@PAUTControlledLightExclusion@ILightControl@@PAU12@@detail@opt@@YAXPAUTControlledLightExclusion@ILightControl@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8238b130 ??$Prop_AddGrpList_@UTControlledLightExclusion@ILightControl@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTControlledLightExclusion@ILightControl@@@@FG0H@Z
// FUNCTION: SHH360 0x82382420 ?SlayEd_QueryDrawSpriteID@ILightControl@@QAAPBDXZ
// FUNCTION: SHH360 0x823874d8 ?SlayEd_QueryDrawInfo@ILightControl@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x8318dbd8 static ??__E__s_ILightControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318dc48 static ??__E__s_ISectorControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de0a0 static ??__F__s_ILightControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de0b0 static ??__F__s_ISectorControlScriptDef@@YAXXZ
