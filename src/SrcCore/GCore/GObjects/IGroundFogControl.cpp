// include: c:\slayer\pc\slayer\stdglobal
// include: c:\slayer\pc\slayer\engine\egraphics\geometry
#include "StdGlobalResource.h"
#include "IGroundFogControl.h"
#include "InstanceManager.h"
#include "GO.h"
#include "IMesh.h"
#include "TInstRenderData.h"
#include "StdMathInclude.h"
#include "RndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_GroundFogHole.h"
#include "../../GMesh/GMMesh.h"
INSTANCE_IMPLEMENT(IGroundFogControl, IEntity) // FUNCTION: SHH 0x1029c4d0 // FUNCTION: SHH 0x1029c4e0 // FUNCTION: SHH 0x1029c4f0 // FUNCTION: SHH 0x1029c500 // FUNCTION: SHH 0x1029c510 // FUNCTION: SHH360 0x82380c30 // FUNCTION: SHH360 0x82380c40 // FUNCTION: SHH360 0x82380c50 // FUNCTION: SHH360 0x82380c58 // FUNCTION: SHH360 0x82380c68
// flags: /D RND_EXTERNAL






























IGroundFogControl::IGroundFogControl() // FUNCTION: SHH 0x1029c550 // FUNCTION: SHH360 0x82380ee8
	: m_pRndMeshStatic(0), m_pFogObject(0), m_pObjectToCenterOn(0),
	  m_FogHoleDelayTime(1.0f), m_FogHoleDelayTimer(0.0f), m_ForwardTime(15.0f), m_ReverseTime(15.0f),
	  m_Timer(0.0f), m_StartHeight(50.0f), m_EndHeight(0.0f), m_StartSize(1000.0f), m_EndSize(0.0f),
	  m_FadeTimer(0.0f), m_FadeInTime(0.5f), m_StartAlpha(0.0f), m_EndAlpha(1.0f),
	  m_IsReversed(false), m_IsFading(false), m_StartOff(false), m_EndOff(false)
{}

IGroundFogControl::~IGroundFogControl() // FUNCTION: SHH 0x1029c730 // FUNCTION: SHH360 0x823810e0
{
}





void IGroundFogControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1029c790
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (m_pFogObject)
		dList.Add(new TInstRenderDataLink(this, m_pFogObject, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}





void IGroundFogControl::Prop_Serialize() // FUNCTION: SHH 0x1029c910 // FUNCTION: SHH360 0x82381df0
{
	IObject::Prop_Serialize();
	TProperty* pProp = 0;
	pProp = GetScriptDef()->Prop_AddInstPtr("Fog", m_pFogObject, 0);
	pProp = GetScriptDef()->Prop_AddComp("Fog Name", m_FogModelName, 0, ESceneComponentType(6));
	pProp = GetScriptDef()->Prop_AddFlt("Hole Control Delay", m_FogHoleDelayTime, 0, -1e38f, 1e38f);
	pProp->SetHelpText("This is the time to wait before the hole starts changing size.");
	pProp = GetScriptDef()->Prop_AddFlt("Start Size", m_StartSize, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("End Size", m_EndSize, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("Start Height", m_StartHeight, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("End Height", m_EndHeight, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("Forward Time", m_ForwardTime, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("Fade In Time", m_FadeInTime, 0, -1e38f, 1e38f);
	pProp->SetHelpText("This is the time in seconds it takes for the fog mesh to fade in.");
	pProp = GetScriptDef()->Prop_AddFlt("Start Alpha", m_StartAlpha, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddFlt("End Alpha", m_EndAlpha, 0, -1e38f, 1e38f);
	pProp = GetScriptDef()->Prop_AddInstPtr("Trigger When Done", m_pTriggerWhenDone, 0);
	pProp = GetScriptDef()->Prop_AddBool("Start with Fog Invisible", m_StartOff, 0);
	pProp->SetHelpText("When the game starts the fog will be turned off.");
	pProp = GetScriptDef()->Prop_AddBool("End with Fog Invisible", m_EndOff, 0);
	pProp->SetHelpText("When this object is untriggered and finishes its control the fog mesh will be set invisible.");
	pProp = GetScriptDef()->Prop_AddInstPtr("Object to center on", m_pObjectToCenterOn, 0);
	pProp->SetHelpText("The fog hole will center on this object.  NULL means it will center on the player.");
}





bool IGroundFogControl::Init() // FUNCTION: SHH 0x1029cdf0 // FUNCTION: SHH360 0x823813d0
{
	if (!IEntity::Init())
		return false;

	if (!m_pObjectToCenterOn)
		m_pObjectToCenterOn = TGO::GetPlayer();

	return true;
}





void IGroundFogControl::InitInLevel() // FUNCTION: SHH 0x1029ce80 // FUNCTION: SHH360 0x82381448
{
	IObject::InitInLevel();

	if (m_pFogObject && m_pFogObject->m_pMesh)
		m_FogModel = m_pFogObject->m_pMesh->m_pModel;

	if (!m_FogModel.IsPtrValid())
	{
		char* pName = StrChr(*m_FogModelName, ':');
		TResource<TRndWorld>& World = TRndWorld::GetWorld();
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
				for (int j = 0, nModels = pSector->GetModelCount(); j < nModels; j++)
				{
					TResource<TRndModel>& Model = pSector->GetModel(j);
					if (!Model.IsPtrValid())
						continue;
					TRndModel& rModel = *Model;
					unsigned short MeshIndex;
					if (!rModel.GetMesh(TIDString(pName), MeshIndex))
						continue;
					m_pRndMeshStatic = rModel.GetMesh(MeshIndex);
					break;
				}
			}
		}
	}

	TRndRenderable* pRndRenderable = 0;
	if (m_FogModel.IsPtrValid())
		pRndRenderable = &(*m_FogModel);
	else
		pRndRenderable = m_pRndMeshStatic;

	if (!pRndRenderable)
		return;

	if (m_StartOff)
		pRndRenderable->SetGhostingStateFlag();
}





void IGroundFogControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1029d290 // FUNCTION: SHH360 0x82381810
{
	IObject::Tick(params);

	TRndRenderable* pRndRenderable = 0;
	if (m_FogModel.IsResourceValid())
		pRndRenderable = &(*m_FogModel);
	else
		pRndRenderable = m_pRndMeshStatic;

	if (!pRndRenderable)
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
		return;
	}

	IObject* pObject = m_pObjectToCenterOn;
	const TMatrix4& PlayerMatrix = pObject->Mtx_GetWorld();

	if (!m_IsReversed)
	{
		m_FogHoleDelayTimer -= params.elapsed;
		if (m_FogHoleDelayTimer <= 0.0f)
		{
			float Time = m_Timer + params.elapsed;
			if (Time >= m_ForwardTime)
			{
				if (m_pTriggerWhenDone)
					SendTrigger(m_pTriggerWhenDone, false);
				SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
			}
			m_Timer = MathRange(Time, 0.0f, m_ForwardTime);
			float Scale = m_Timer / m_ForwardTime;
			float Size = m_StartSize + (m_EndSize - m_StartSize) * Scale;
			float Height = m_StartHeight + (m_EndHeight - m_StartHeight) * Scale;
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, Size, 0.0f, Height, TResource<TRndMaterial>::Null);
		}
		else
		{
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, m_StartSize, 0.0f, m_StartHeight, TResource<TRndMaterial>::Null);
		}
	}
	else
	{
		m_FogHoleDelayTimer -= params.elapsed;
		if (m_FogHoleDelayTimer <= 0.0f)
			m_IsFading = true;

		if (m_Timer < m_ReverseTime)
		{
			float Time = m_Timer + params.elapsed;
			m_Timer = MathRange(Time, 0.0f, m_ReverseTime);
			float Scale = 1.0f - (m_Timer / m_ReverseTime);
			float Size = m_StartSize + (m_EndSize - m_StartSize) * Scale;
			float Height = m_StartHeight + (m_EndHeight - m_StartHeight) * Scale;
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, Size, 0.0f, Height, TResource<TRndMaterial>::Null);
		}
		else
		{
			pRndRenderable->VisualHint_GroundFogHole(PlayerMatrix.rl.x, PlayerMatrix.rl.z, m_EndSize, 0.0f, m_EndHeight, TResource<TRndMaterial>::Null);
		}
	}

	if (m_IsFading)
	{
		float Time = m_FadeTimer + params.elapsed;
		if (Time >= m_FadeInTime)
		{
			m_IsFading = false;
			if (m_IsReversed)
			{
				SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
				if (m_EndOff)
					pRndRenderable->SetGhostingStateFlag();
			}
		}
		m_FadeTimer = MathRange(Time, 0.0f, m_FadeInTime);
		float Scale = m_FadeTimer / m_FadeInTime;
		if (m_IsReversed)
			Scale = 1.0f - Scale;
		float Alpha = m_StartAlpha + (m_EndAlpha - m_StartAlpha) * Scale;
		pRndRenderable->VisualHint_Tint(Alpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
	}
}

































































































// }





void IGroundFogControl::Trigger() // FUNCTION: SHH 0x1029dac0 // FUNCTION: SHH360 0x82381b58
{
	IObject::Trigger();

	m_FogHoleDelayTimer = m_FogHoleDelayTime;
	m_FadeTimer = 0.0f;
	m_Timer = 0.0f;

	m_IsReversed = false;
	m_IsFading = true;

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	TRndRenderable* pRndRenderable = 0;
	if (m_FogModel.IsResourceValid())
		pRndRenderable = &(*m_FogModel);
	else
		pRndRenderable = m_pRndMeshStatic;

	if (pRndRenderable)
	{
		pRndRenderable->ClearGhostingStateFlag();
		pRndRenderable->VisualHint_Tint(m_StartAlpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
	}
}





















// }





void IGroundFogControl::UnTrigger() // FUNCTION: SHH 0x1029dc60 // FUNCTION: SHH360 0x82380c98
{
	IEntity::UnTrigger();

	m_FogHoleDelayTimer = m_FogHoleDelayTime + m_ReverseTime;
	m_FadeTimer = 0.0f;
	m_Timer = 0.0f;

	m_IsReversed = true;
	m_IsFading = false;


	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1029e410 ??_EIGroundFogControl@@UAEPAXI@Z // FUNCTION: SHH360 0x82381368
// FUNCTION: SHH 0x1029e930 ??_GTRndVisualHint_GroundFogHole@@UAEPAXI@Z // FUNCTION: SHH360 0x82380a40
// FUNCTION: SHH 0x1029eed0 ??_E?$TScriptDefTemplate@UIGroundFogControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82380e38

// FUNCTION: SHH 0x1029e450 ?GetMesh@TRndModel@@QBEPAUTRndMeshStatic@@G@Z // FUNCTION: SHH360 0x82380b18
// FUNCTION: SHH 0x1029e960 ??D?$TResource@UTRndModel@@@@QAEAAUTRndModel@@XZ // FUNCTION: SHH360 0x82381128
template TRndModel& TResource<TRndModel>::operator*();
// FUNCTION: SHH 0x1029ea10 ??D?$TResource@UTRndWorld@@@@QAEAAUTRndWorld@@XZ // FUNCTION: SHH360 0x823811a8
struct TRndWorld;
template TRndWorld& TResource<TRndWorld>::operator*();
// FUNCTION: SHH 0x1029eac0 ??$Prop_AddInstPtr@UIMesh@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIMesh@@@@G@Z // FUNCTION: SHH360 0x82381d48
template TProperty* TScriptDef::Prop_AddInstPtr<IMesh>(const char*, IInstancePtr<IMesh>&, unsigned short);
// FUNCTION: SHH 0x1029eb80 ?CreateInstance@?$TScriptDefTemplate@UIGroundFogControl@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82380d60
template IInstance* TScriptDefTemplate<IGroundFogControl>::CreateInstance();
// FUNCTION: SHH 0x1029ed00 ?GetTypeInfo@?$TScriptDefTemplate@UIGroundFogControl@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82381228
template TTypeInfoPrim TScriptDefTemplate<IGroundFogControl>::GetTypeInfo();
// FUNCTION: SHH 0x1029ed30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIGroundFogControl@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82381260
template IInstance* TScriptDefTemplate<IGroundFogControl>::CreateDefaultInstance();

// FUNCTION: SHH360 0x823808a8 ?Init@TRndVisualHint_GroundFogHole@@QAAXMMMMM@Z
// FUNCTION: SHH360 0x823808d0 ??0TRndVisualHint_GroundFogHole@@QAA@MMMMM@Z
// FUNCTION: SHH360 0x82380970 ??1TRndVisualHint_GroundFogHole@@UAA@XZ
// FUNCTION: SHH360 0x82380980 ??2TRndVisualHint_GroundFogHole@@SAPAXI@Z
// FUNCTION: SHH360 0x82380c28 ??1?$TScriptDefTemplate@UIGroundFogControl@@@@UAA@XZ
// FUNCTION: SHH360 0x82380d08 ??0?$TScriptDefTemplate@UIGroundFogControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82380d50 ?GetRTTIName@IGroundFogControl@@SAPBDXZ
// FUNCTION: SHH360 0x82380e88 ??0?$IInstancePtr@UIMesh@@@@QAA@H@Z
// FUNCTION: SHH360 0x82380e90 ??1?$IInstancePtr@UIMesh@@@@QAA@XZ
// FUNCTION: SHH360 0x82380e98 ??$?0UIMesh@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIMesh@@@@@Z
// FUNCTION: SHH360 0x82380ea8 ?GetPtr@?$IInstancePtr@UIMesh@@@@QBAPAUIMesh@@XZ
// FUNCTION: SHH360 0x82380eb0 ?GetRTTI@IGroundFogControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82381358 ??B?$IInstancePtr@UIMesh@@@@QBAPAUIMesh@@XZ
// FUNCTION: SHH360 0x82381360 ??C?$IInstancePtr@UIMesh@@@@QBAPAUIMesh@@XZ
// FUNCTION: SHH360 0x82381c78 ?SlayEd_QueryDrawInfo@IGroundFogControl@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x8318db68 static ??__E__s_IGroundFogControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de090 static ??__F__s_IGroundFogControlScriptDef@@YAXXZ
