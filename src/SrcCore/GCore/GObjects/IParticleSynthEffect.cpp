// include: c:\slayer\pc\slayer\stdglobal
#include <StdGlobalResource.h>
#include "IParticleSynthEffect.h"
#include "IFXHandleManager.h"
#include "InstanceManager.h"
#include "GO.h"
#include "GOTypes.h"
#include "../../GMesh/GMAttachment.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXGroupTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/rndParticleSynthImplement.h"
#include "GWatchState.h"
#include "../../../Slayer/Engine/eGraphics/material/RndMaterial.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
const float EFFECT_ACTIVE_CHECK_DELAY = 0.5f;




void TFXKeyTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d110 // FUNCTION: SHH360 0x826b05c8
{
	const TFXIDStringTable* pTable = IFXHandleManager::GetStringTable();
	pScriptDef->Prop_AddDrpIDStr("Key", m_data, 0, pTable->GetIDList())->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.")->nSlayEdPropType = 3;
}



void TFXFileTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d160 // FUNCTION: SHH360 0x826b0638
{
	pScriptDef->Prop_AddRes("Filename", "Effects", "Effects", ".pgp", m_data, 0)->SetHelpText("The actual particle group filename")->nSlayEdPropType = 3;
}



TFXDataController::TFXDataController() // FUNCTION: SHH 0x1073d1b0 // FUNCTION: SHH360 0x826b1c68
{
	SetTrait(FX_Key);
}



TFXDataController::~TFXDataController() // FUNCTION: SHH 0x1073d210 // FUNCTION: SHH360 0x826b1cb0
{
	SetTrait(-1);
}



TFXDataController::TFXDataController(const TFXDataController& copy) // FUNCTION: SHH 0x1073d260 // FUNCTION: SHH360 0x826b2770
{
	*this = copy;
}



TFXDataController& TFXDataController::operator=(const TFXDataController& copy) // FUNCTION: SHH 0x1073d2c0 // FUNCTION: SHH360 0x826b2590
{
	CopyTrait(copy.GetTrait(), copy.GetData());
	return *this;
}


void TFXDataController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1073d300 // FUNCTION: SHH360 0x826b2608
{
	pScriptDef->Prop_Controller_Begin_("Particle Effect Data", *GetController(), 0, __FILE__, __LINE__)->SetHelpText("Reference to the particle synth effect");

	TFXKeyTrait tFXKeyTrait;
	TFXFileTrait tFXFileTrait;
	pScriptDef->Prop_Controller_Add_("FX Key", tFXKeyTrait, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("ParticleGroup Filename", tFXFileTrait, __FILE__, __LINE__);

	pScriptDef->Prop_Controller_End();
}



void TFXDataController::SetTrait(unsigned int trait) // FUNCTION: SHH 0x1073d440 // FUNCTION: SHH360 0x826b1528
{
	switch (m_nTrait)
	{
	case FX_Key: TControllerItemInterface<TFXKeyTrait>::Destructor(m_pData); m_pData = 0; break;
	case FX_File: TControllerItemInterface<TFXFileTrait>::Destructor(m_pData); m_pData = 0; break;
	default: m_pData = 0; break;
	}
	m_nTrait = trait;
	switch (m_nTrait)
	{
	case FX_Key: m_pData = TControllerItemInterface<TFXKeyTrait>::Constructor(); break;
	case FX_File: m_pData = TControllerItemInterface<TFXFileTrait>::Constructor(); break;
	default: m_pData = 0; break;
	}
}



void TFXDataController::CopyTrait(unsigned int trait, TFXDataTrait* pTrait) // FUNCTION: SHH 0x1073d540 // FUNCTION: SHH360 0x826b1d20
{
	TFXDataTrait* pSrc = pTrait;
	SetTrait(trait);
	switch (GetTrait())
	{
	case FX_Key: *static_cast<TFXKeyTrait*>(m_pData) = *static_cast<TFXKeyTrait*>(pSrc); break;
	case FX_File: *static_cast<TFXFileTrait*>(m_pData) = *static_cast<TFXFileTrait*>(pSrc); break;
	}
}


INSTANCE_IMPLEMENT(IParticleSynthEffect, IFXGroup) // FUNCTION: SHH 0x1073d5c0 // FUNCTION: SHH 0x1073d5d0 // FUNCTION: SHH 0x1073d5e0 // FUNCTION: SHH 0x1073d5f0 // FUNCTION: SHH 0x1073d600 // FUNCTION: SHH360 0x826b0728 // FUNCTION: SHH360 0x826b0738 // FUNCTION: SHH360 0x826b0748 // FUNCTION: SHH360 0x826b0750 // FUNCTION: SHH360 0x826b0760

IParticleSynthEffect::IParticleSynthEffect() // FUNCTION: SHH 0x1073d640 // FUNCTION: SHH360 0x826b1d90
	: m_ghostWhenInactive(true),
	  m_glowEffect(false),
	  m_usePlacedWorldToCreateLocalOffset(true),
	  m_pChildOf(0),
	  m_triggered(false),
	  m_pFX(0),
	  m_pAttachment(0),
	  m_selected(false),
	  m_loaded(false),
	  m_triggerOnlyEffect(false),
	  m_hasLocalParentOffset(false),
	  m_effectActiveCheckDelay(EFFECT_ACTIVE_CHECK_DELAY)
{
	managerFlags |= 0x80088;
	m_localParentOffset.Identity();
	m_timerGroup = 13;
}



IParticleSynthEffect::~IParticleSynthEffect() // FUNCTION: SHH 0x1073d7a0 // FUNCTION: SHH360 0x826b2180
{
	IFXHandleManager::ReleaseHandle(m_pFX, true);
	m_pFX = 0;
}



void IParticleSynthEffect::Prop_Serialize() // FUNCTION: SHH 0x1073d850 // FUNCTION: SHH360 0x826b27b0
{
	IFXGroup::Prop_Serialize();
	m_fxDataController.Prop_Serialize(GetClassScriptDef());
	GetClassScriptDef()->Prop_AddBool("Ghost When Inactive?", m_ghostWhenInactive, 0)->SetHelpText("Object will ghost when particles are not rendering (optimization).");
	TProperty* pProp = GetClassScriptDef()->Prop_AddInstPtr("Link to Parent Object", m_pChildOf, 0);
	pProp->SetHelpText("Links to parent position");
	pProp->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Use Glow Effect?", m_glowEffect, 0)->SetHelpText("Renders behind the parent");
	GetClassScriptDef()->Prop_AddBool("Use Relative Position", m_usePlacedWorldToCreateLocalOffset, 0)->SetHelpText("If this is true, the local position and orientation in relation to the parent will bet set at startup.");
	GetClassScriptDef()->Prop_AddFlt("Parent Local Offset X", m_localParentOffset.rl.x, 0, -10000.0f, 10000.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Parent Local Offset Y", m_localParentOffset.rl.y, 0, -10000.0f, 10000.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Parent Local Offset Z", m_localParentOffset.rl.z, 0, -10000.0f, 10000.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("Parent Attachment Name", m_parentAttachmentName, 0);
	GetClassScriptDef()->Prop_AddClr("Sky ambient color", m_instanceAttributes.m_skyAmbientColor, 0)->SetHelpText("This applies ambient lighting from above");
	GetClassScriptDef()->Prop_AddClr("Floor ambient color", m_instanceAttributes.m_floorAmbientColor, 0)->SetHelpText("This applies ambient lighting from below");
	GetClassScriptDef()->Prop_AddClr("Overall ambient color", m_instanceAttributes.m_overallAmbientColor, 0)->SetHelpText("This applies ambient lighting overall");
	GetClassScriptDef()->Prop_AddBool("Override sunlight with local?", m_instanceAttributes.m_bOverrideLocalSunlight, 0)->SetHelpText("Object will take the local light in place of sunlight");
	GetClassScriptDef()->Prop_AddClr("Local Light Color", m_instanceAttributes.m_localLightColor, 0)->SetHelpText("Local light color");

	GetClassScriptDef()->Prop_AddGrpBegin_(this, "Local Light Direction", 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddFlt("Local Direction X", m_instanceAttributes.m_localLightDirection.x, 0, -1.0f, 1.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Local Direction Y", m_instanceAttributes.m_localLightDirection.y, 0, -1.0f, 1.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Local Direction Z", m_instanceAttributes.m_localLightDirection.z, 0, -1.0f, 1.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddGrpEnd();

	GetClassScriptDef()->Prop_AddGrpBegin_(this, "Sorting", 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddDrp("Sorting Group", m_instanceAttributes.m_sortingGroup, 0, TRndMaterial::GetSortingGroupTypeStrings())->SetHelpText("Use this to specify the sort group for this particle system, to solve rendering bugs caused by incorrect sorting.  Rarely needed.");
	GetClassScriptDef()->Prop_AddFlt("Sort Bias", m_instanceAttributes.m_sortBias, 0, -1.0f, 1.0f)->SetHelpText("Use this to specify sorting order for this particle system within its sort group.  Rarely needed.");
	GetClassScriptDef()->Prop_AddGrpEnd();


	GetClassScriptDef()->Prop_AddGrp_("Sound", mSound, 0, __FILE__, __LINE__);
}

bool IParticleSynthEffect::Init() // FUNCTION: SHH 0x1073dd80 // STUB: SHH360 0x826b1630
{
	if (m_fxDataController.GetTrait() == TFXDataController::FX_Key)
	{
		TFXKeyTrait* pKeyTrait = static_cast<TFXKeyTrait*>(m_fxDataController.GetData());
		m_GroupInstance.SetGroupID(TIDString(pKeyTrait->GetFXData()));
		IFXHandleManager::GetSingleton();
		m_GroupInstance.SetGroupName(IFXHandleManager::GetStringTable()->GetGroupFilePath(m_GroupInstance.GetGroupID()));
	}
	else
	{
		TFXFileTrait* pFileTrait = static_cast<TFXFileTrait*>(m_fxDataController.GetData());
		m_GroupInstance.SetGroupName(pFileTrait->GetFXData());
		m_GroupInstance.SetGroupID(TIDString(m_GroupInstance.GetGroupName()));
	}

	if (m_GroupInstance.GetGroupName().IsEmpty())
		return false;

	if (!IFXGroup::Init())
		return false;

	if (!m_pFX)
		m_pFX = IFXHandleManager::SpawnHandle(this, 0);

	if (!m_pFX)
		return false;

	m_triggerOnlyEffect = true;
	TResource<TFXGroupTemplate> pTemplate = GetGroupTemplate();
	for (int i = 0, count = pTemplate->GetEventMapperCount(); i < count; ++i)
	{
		TFXEventMapper* pMapper = pTemplate->GetEventMapper(i);
		if (pMapper->m_Start.m_nMsg != PEM_TRIGGER)
		{
			m_triggerOnlyEffect = false;
			break;
		}
	}

	if (m_usePlacedWorldToCreateLocalOffset && m_pChildOf)
	{
		if (m_localParentOffset.rl.IsNonZero())
		{
			Warning(WARNING_LevelDesign, "IParticleSynthEffect already has a local offset and 'Use World To Create Offset' is set to true");
		}
		TMatrix4 parentMatrix(m_pChildOf->Mtx_GetWorld());
		TMatrix4 parentMatrixInverse;
		Matrix4Inverse(&parentMatrixInverse, &parentMatrix);
		m_localParentOffset = Mtx_GetWorld() * parentMatrixInverse;
	}

	if (m_localParentOffset != TMatrix4::IDENTITY)
		m_hasLocalParentOffset = true;

	Mtx_SetWorld(Mtx_GetWorld(), true);
	mSound.Init();
	mSound.LinkToObject(GetID());
	return true;
}

void IParticleSynthEffect::InitInLevel() // FUNCTION: SHH 0x1073e4a0 // The parent attachment lookup and warning temporaries await byte verification. // FUNCTION: SHH360 0x826b2218
{
	if (m_pChildOf && !m_parentAttachmentName.IsEmpty() && m_pChildOf->Mesh())
	{
		m_pAttachment = m_pChildOf->Attachment_Get(m_parentAttachmentName, false);
		if (!m_pAttachment)
		{
			Warning(WARNING_FXArt, TString("[IParticleSynthEffect::Init] Attachment point specified ('%s') but not found on parent object ('%s')", m_parentAttachmentName.ToCharPtr(), m_pChildOf->GetScriptName()));
		}
	}

	if (m_pChildOf)
		CalcPosition();
	else
		m_pFX->SetPosition(Mtx_GetWorld());

	IObject::InitInLevel();
}

bool IParticleSynthEffect::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1073e6a0 // Watch labels and their temporary lifetimes await byte verification. // FUNCTION: SHH360 0x826b2b98
{
	IFXGroup::GetDebugWatchInfo(dList, mode, worldOrigin);

	TWatchText text;
	text.color = TColor(255, 255, 255, 0);
	// NOTE: The original watch labels are reversed.
	if (m_triggered)
	{
		text.string = TString("Not triggered");
	}
	else
	{
		text.string = TString("Triggered");
	}
	dList.Add(text);
	return true;
}

void IParticleSynthEffect::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x1073e7a0 // FUNCTION: SHH360 0x826b2380
{
	if (TGO::GetTotalElapsedGameTime() <= 0.0f)
	{
		return;
	}

	TParticleSynthSlayerInterface::SetInstanceAttributes(&m_instanceAttributes);
	if (m_pChildOf)
	{
		CalcPosition();
	}

	if (m_ghostWhenInactive)
	{
		m_effectActiveCheckDelay -= params.elapsed;
		if (m_effectActiveCheckDelay <= 0.0f)
		{
			if (!m_pFX->IsEffectActive() && m_triggerOnlyEffect)
			{
				Ghost();
			}
			m_effectActiveCheckDelay = EFFECT_ACTIVE_CHECK_DELAY;
		}
	}

	IFXGroup::RenderSetup(params);
	TParticleSynthSlayerInterface::SetInstanceAttributes(0);
}

void IParticleSynthEffect::CalcPosition() // FUNCTION: SHH 0x1073e8a0 // FUNCTION: SHH360 0x826b1b50
{
	TMatrix4 parentWorld;
	if (m_pAttachment)
	{
		parentWorld = m_pAttachment->GetWorld();
	}
	else
	{
		parentWorld = m_pChildOf->Mtx_GetWorld();
	}

	TMatrix4 renderWorld;
	if (m_hasLocalParentOffset)
	{
		renderWorld = m_localParentOffset * parentWorld;
	}
	else
	{
		renderWorld = parentWorld;
	}

	m_pFX->SetPosition(renderWorld);
}

void IParticleSynthEffect::Trigger() // FUNCTION: SHH 0x1073e9c0 // FUNCTION: SHH360 0x826b0790
{
	IObject::Trigger();
	UnGhost();
	m_pFX->ProcEvent(TFXEvent(PEM_TRIGGER));

	if (mSound.IsValid())
	{
		mSound.Play();
	}
}



void IParticleSynthEffect::UnTrigger() // FUNCTION: SHH 0x1073ea30 // FUNCTION: SHH360 0x826b0808
{
	IObject::UnTrigger();
	UnGhost();
	m_pFX->ProcEvent(TFXEvent(PEM_UNTRIGGER));

	if (mSound.IsValid())
	{
		mSound.Stop();
	}
}

void IParticleSynthEffect::SlayEd_Init() // FUNCTION: SHH 0x1073eaa0 // FUNCTION: SHH360 0x826b0880
{
#ifndef _XBOX
	m_GroupInstance.Clear();
	m_loaded = false;
	if (m_fxDataController.GetTrait() == TFXDataController::FX_File)
	{
		TFXFileTrait* pFileTrait = static_cast<TFXFileTrait*>(m_fxDataController.GetData());
		m_GroupInstance.SetGroupName(pFileTrait->GetFXData());
	}
	else
	{
		TFXKeyTrait* pKeyTrait = static_cast<TFXKeyTrait*>(m_fxDataController.GetData());
		TIDString key = pKeyTrait->GetFXData();
		IFXHandleManager::GetSingleton();
		m_GroupInstance.SetGroupName(TString("Effects\\%s", IFXHandleManager::GetStringTable()->GetGroupFilePath(key)));
	}
	if (!m_GroupInstance.GetGroupName().IsEmpty())
	{
		IFXGroup::SlayEd_Init();
		SendEvent(TFXEvent(PEM_CREATION));
		m_loaded = true;
	}
	mSound.Init();
	mSound.LinkToObject(GetID());
#endif
}
int IParticleSynthEffect::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x1073ece0 // FUNCTION: SHH360 0x826b0888
{
#ifndef _XBOX
	if (m_loaded)
	{
		SetAbsPosition(Mtx_GetWorld());
		IFXGroup::SlayEd_Tick(elapsed);
	}
	if (m_updateDraw)
	{
		m_updateDraw = false;
		return 2;
	}
#endif
	return 0;
}
void IParticleSynthEffect::SlayEd_Select(bool selected) // FUNCTION: SHH 0x1073ed40 // FUNCTION: SHH360 0x826b0890
{
#ifndef _XBOX
	m_updateDraw = true;
	m_selected = selected;
	if (m_loaded && selected)
	{
		SendEvent(TFXEvent(PEM_CREATION));
	}
#endif
}
void IParticleSynthEffect::SlayEd_Trigger() // FUNCTION: SHH 0x1073eda0 // FUNCTION: SHH360 0x826b0898
{
#ifndef _XBOX
	if (m_loaded)
	{
		if (m_triggered)
		{
			SendEvent(TFXEvent(PEM_UNTRIGGER));
			m_triggered = false;
		}
		else
		{
			m_updateDraw = true;
			SendEvent(TFXEvent(PEM_TRIGGER));
			m_triggered = true;
		}
	}
#endif
}
void IParticleSynthEffect::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1073ee30 // FUNCTION: SHH360 0x826b08a0
{
#ifndef _XBOX
	TParticleSynthSlayerInterface::SetInstanceAttributes(&m_instanceAttributes);
	dList.Add(new TInstRenderDataSprite("Particle", 32.0f));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_all));
	if (m_loaded && m_selected)
	{
		TInstRenderDataLink* pLink = new TInstRenderDataLink(this, m_pChildOf, TRGB(0.5f, 0.8f, 0.2f), true, 1.0f, false);
		pLink->offsetTo = m_localParentOffset.rl;
		dList.Add(pLink);
		IFXGroup::SlayEd_QueryDrawInfo(dList);
	}
	mSound.SlayEd_QueryDrawInfo(dList);
#endif
}
void IParticleSynthEffect::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1073f2a0 // FUNCTION: SHH360 0x826b08a8
{
	IFXGroup::Mtx_SetWorld(input, bUpdateRigidBodies);
	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x1073fe90 ??1TFXKeyTrait@@UAE@XZ // FUNCTION: SHH360 0x826b0f80
// FUNCTION: SHH 0x1073fef0 ??1TFXFileTrait@@UAE@XZ // FUNCTION: SHH360 0x826b1158
// FUNCTION: SHH 0x1073ff50 ??_ETFXKeyTrait@@UAEPAXI@Z // FUNCTION: SHH360 0x826b1198
// FUNCTION: SHH 0x1073ffd0 ??1TFXDataTrait@@UAE@XZ // FUNCTION: SHH360 0x826b06c8
// FUNCTION: SHH 0x1073fff0 ??_GTFXFileTrait@@UAEPAXI@Z // FUNCTION: SHH360 0x826b11f8
// FUNCTION: SHH 0x10740070 ??_GTFXDataTrait@@UAEPAXI@Z // FUNCTION: SHH360 0x826b06d8
// FUNCTION: SHH 0x10740400 ?IsTypeOf@IGroupEntity@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b1f60
// FUNCTION: SHH 0x107404f0 ??_GIParticleSynthEffect@@UAEPAXI@Z // FUNCTION: SHH360 0x826b2720
// FUNCTION: SHH 0x10740580 ??C?$TResource@UTFXGroupTemplate@@@@QAEPAUTFXGroupTemplate@@XZ // FUNCTION: SHH360 0x826b0930
// FUNCTION: SHH 0x107406e0 ?Constructor@?$TControllerItemInterface@UTFXKeyTrait@@@@SAPAUTFXKeyTrait@@XZ // FUNCTION: SHH360 0x826b1260
// FUNCTION: SHH 0x107407a0 ?Destructor@?$TControllerItemInterface@UTFXKeyTrait@@@@SAXPAX@Z // FUNCTION: SHH360 0x826b0a00
// FUNCTION: SHH 0x107407f0 ?Constructor@?$TControllerItemInterface@UTFXFileTrait@@@@SAPAUTFXFileTrait@@XZ // FUNCTION: SHH360 0x826b12d8
// FUNCTION: SHH 0x107408b0 ?Destructor@?$TControllerItemInterface@UTFXFileTrait@@@@SAXPAX@Z // FUNCTION: SHH360 0x826b0a20
// FUNCTION: SHH 0x10740900 ??1?$TControllerInterface@IUTFXDataTrait@@@@QAE@XZ // FUNCTION: SHH360 0x826b0a58
// FUNCTION: SHH 0x10740910 ?PropConstructor@?$TControllerItemInterface@UTFXKeyTrait@@@@SAPAXXZ // FUNCTION: SHH360 0x826b1388
// FUNCTION: SHH 0x10740930 ?PropConstructor@?$TControllerItemInterface@UTFXFileTrait@@@@SAPAXXZ // FUNCTION: SHH360 0x826b1390
// FUNCTION: SHH 0x10740950 ??$Prop_Controller_Add__@UTFXKeyTrait@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTFXKeyTrait@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x826b1398
// FUNCTION: SHH 0x10740a50 ??$Prop_Controller_Add__@UTFXFileTrait@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTFXFileTrait@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x826b1460
// FUNCTION: SHH 0x10740b50 ?CreateInstance@?$TScriptDefTemplate@UIParticleSynthEffect@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826b0ae0
// FUNCTION: SHH 0x10740cd0 ?GetTypeInfo@?$TScriptDefTemplate@UIParticleSynthEffect@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b1350
// FUNCTION: SHH 0x10740d00 ?CreateDefaultInstance@?$TScriptDefTemplate@UIParticleSynthEffect@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826b2458
// FUNCTION: SHH 0x10740ea0 ??_G?$TScriptDefTemplate@UIParticleSynthEffect@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826b0bb8

template TFXGroupTemplate* TResource<TFXGroupTemplate>::operator->();

// FUNCTION: SHH360 0x826b0508 ?SetInstanceAttributes@TParticleSynthSlayerInterface@@SAXPBUTRndParticleInstanceAttributes@@@Z
// FUNCTION: SHH360 0x826b0518 ?SetGroupID@TFXGroupInstance@@QAAXUTIDString@@@Z
// FUNCTION: SHH360 0x826b05b8 ?GetFXData@TFXKeyTrait@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x826b05c0 ?GetFXData@TFXFileTrait@@QBAABUTString@@XZ
// FUNCTION: SHH360 0x826b0698 ??0TFXDataTrait@@QAA@XZ
// FUNCTION: SHH360 0x826b06a8 ?GetRTTIName@TFXDataTrait@@SAPBDXZ
// FUNCTION: SHH360 0x826b0720 ??1?$TScriptDefTemplate@UIParticleSynthEffect@@@@UAA@XZ
// FUNCTION: SHH360 0x826b0908 ?IsPtrValid@?$TResource@UTFXGroupTemplate@@@@QBA_NXZ
// FUNCTION: SHH360 0x826b0a40 ??0?$TControllerInterface@IUTFXDataTrait@@@@QAA@XZ
// FUNCTION: SHH360 0x826b0a60 ?GetController@?$TControllerInterface@IUTFXDataTrait@@@@QAAPAU?$TControllerInterface@HX@@XZ
// FUNCTION: SHH360 0x826b0a68 ?GetTrait@?$TControllerInterface@IUTFXDataTrait@@@@QBAIXZ
// FUNCTION: SHH360 0x826b0a70 ?GetTrait@?$TControllerInterface@IUTFXDataTrait@@@@QAAIXZ
// FUNCTION: SHH360 0x826b0a78 ?GetData@?$TControllerInterface@IUTFXDataTrait@@@@QBAPAUTFXDataTrait@@XZ
// FUNCTION: SHH360 0x826b0a80 ?GetData@?$TControllerInterface@IUTFXDataTrait@@@@QAAPAUTFXDataTrait@@XZ
// FUNCTION: SHH360 0x826b0a88 ??0?$TScriptDefTemplate@UIParticleSynthEffect@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826b0ad0 ?GetRTTIName@IParticleSynthEffect@@SAPBDXZ
// FUNCTION: SHH360 0x826b0c70 ?GetRTTI@TFXDataTrait@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b0db0 ?GetRTTI@IParticleSynthEffect@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b0de8 ??0TFXKeyTrait@@QAA@XZ
// FUNCTION: SHH360 0x826b0e28 ?GetRTTIName@TFXKeyTrait@@SAPBDXZ
// FUNCTION: SHH360 0x826b0e48 ?GetRTTI@TFXKeyTrait@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b0fc0 ??0TFXFileTrait@@QAA@XZ
// FUNCTION: SHH360 0x826b1000 ?GetRTTIName@TFXFileTrait@@SAPBDXZ
// FUNCTION: SHH360 0x826b1020 ?GetRTTI@TFXFileTrait@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b1258 ??4TFXDataTrait@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826b15c0 ??4TFXKeyTrait@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826b15f8 ??4TFXFileTrait@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826b1ed8 ?GetRTTIName@IGroupEntity@@SAPBDXZ
// FUNCTION: SHH360 0x826b1ee8 ?Enable@TFXGroupInstance@@QAAX_N@Z
// FUNCTION: SHH360 0x826b1ef0 ?GetGroupTemplate@TFXGroupInstance@@QAAAAU?$TResource@UTFXGroupTemplate@@@@XZ
// FUNCTION: SHH360 0x826b1f28 ?GetRTTI@IGroupEntity@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b2550 ??$Prop_Controller_Add_@UTFXKeyTrait@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTFXKeyTrait@@0H@Z
// FUNCTION: SHH360 0x826b2570 ??$Prop_Controller_Add_@UTFXFileTrait@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTFXFileTrait@@0H@Z

// FUNCTION: SHH360 0x83192e10 static ??__E__s_IParticleSynthEffectScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df440 static ??__F__s_IParticleSynthEffectScriptDef@@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x826b1c58 ??$Prop_Controller_Add_@UTFXKeyTrait@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTFXKeyTrait@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TFXKeyTrait&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x826b1c60 ??$Prop_Controller_Add_@UTFXFileTrait@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTFXFileTrait@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TFXFileTrait&, void* (*)(), void (*)(void*), const char*, int);
#endif
