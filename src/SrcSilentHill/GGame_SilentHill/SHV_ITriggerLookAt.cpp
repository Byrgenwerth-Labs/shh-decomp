// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include "InstanceManager.h"
#endif
#include "SHV_ITriggerLookAt.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include <limits.h>
#include "TProperty.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "SHV_ICharacterSilentHill.h"
#include "IMesh.h"
#include "GO.h"
#include "TInstRenderData.h"
#include "StdMem_Helper.h"
#include "StdAssert.h"
INSTANCE_IMPLEMENT(ITriggerLookAt, IBound) // FUNCTION: SHH 0x10e39550 // FUNCTION: SHH 0x10e39560 // FUNCTION: SHH 0x10e39570 // FUNCTION: SHH 0x10e39580 // FUNCTION: SHH 0x10e39590 // FUNCTION: SHH360 0x82b33f00 // FUNCTION: SHH360 0x82b33f10 // FUNCTION: SHH360 0x82b33f20 // FUNCTION: SHH360 0x82b33f28 // FUNCTION: SHH360 0x82b33f38
ITriggerLookAt::ITriggerLookAt() : m_fFOV(115.0f), m_fDelayBeforeLook(0.0f), m_fLookDuration(-1.0f), m_bTrackGhosted(false), m_bMustHaveLineOfSight(true), m_nPriority(0), m_pLookAtObject(0), m_pBlurObject(0) // FUNCTION: SHH 0x10e395d0 // FUNCTION: SHH360 0x82b344f0
{
}
void ITriggerLookAt::Prop_Serialize() // FUNCTION: SHH 0x10e39680 // FUNCTION: SHH360 0x82b35528
{
	Parent::Prop_Serialize();
	TScriptDef* pScriptDef = GetClassScriptDef();
	TProperty* pProp;
	pProp = pScriptDef->Prop_AddFlt("Char FOV", m_fFOV, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Angle from character forward to object.  Outside of this angle the character will not look at this trigger.");

	pProp = pScriptDef->Prop_AddFlt("Delay before looking", m_fDelayBeforeLook, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("How long to delay before looking here. Zero (0) or less means instantaneous.");

	pProp = pScriptDef->Prop_AddFlt("Duration of look", m_fLookDuration, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("How long to looking at our objects. Zero (0) or less means continue to look until you exit the bound.");

	pProp = pScriptDef->Prop_AddBool("Track Ghosted", m_bTrackGhosted, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("TRUE or (FALSE) - does the character look at our objects if they are ghosted.");

	pProp = pScriptDef->Prop_AddBool("Test line of sight", m_bMustHaveLineOfSight, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("TRUE or (FALSE) - is line of sight required for this item.");

	pProp = pScriptDef->Prop_AddInt("Zone Priority", m_nPriority, 0, INT_MIN, INT_MAX);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("What is the priority of this zone.  If this zone overlaps another bound zone the one with the higher priority wins.");

	pProp = pScriptDef->Prop_AddInstPtr("Look At Object", m_pLookAtObject, 0);
	pProp->SetHelpText("If assigned, the character will headtrack this object instead of the ITriggerLookAt.");

	pProp = pScriptDef->Prop_AddInstPtr("Blur Object", m_pBlurObject, 0);
	pProp->SetHelpText("If assigned, the object will motion blur when looked at.");
}

void ITriggerLookAt::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e398a0 // FUNCTION: SHH360 0x82b34b40
{
	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(params.m_pObject);
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pLookAtObject.GetPtr());

		if (!m_bTrackGhosted && pLookAtObj && pLookAtObj->Ghosted())
			return;

		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : this;
		IMesh* pBlurObj = rtti_cast<IMesh>(m_pBlurObject.GetPtr());
		if (pBlurObj)
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pBlurObj);
		else
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pLookAtObj);
		TrackingInfo.m_bTrackGhosted = m_bTrackGhosted;
		TrackingInfo.m_fDelayBeforeLook = m_fDelayBeforeLook;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = 160000.0f;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;


		pCharSHV->m_LookAtTracker.RemoveTrackable(TrackingInfo);


		pCharSHV->m_LookAtTracker.AddTrackable(TrackingInfo);

		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}

void ITriggerLookAt::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10e39af0 // FUNCTION: SHH360 0x82b34cf8
{
	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(params.m_pObject);
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pLookAtObject.GetPtr());
		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : this;
		IMesh* pBlurObj = rtti_cast<IMesh>(m_pBlurObject.GetPtr());
		if (pBlurObj)
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pBlurObj);
		else
			TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(pLookAtObj);
		TrackingInfo.m_bTrackGhosted = m_bTrackGhosted;
		TrackingInfo.m_fDelayBeforeLook = m_fDelayBeforeLook;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = 160000.0f;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;

		pCharSHV->m_LookAtTracker.RemoveTrackable(TrackingInfo);
	}
}

void ITriggerLookAt::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e39cd0
{
	dList.Add(new TInstRenderDataFOV(m_fFOV, 240.0f, 0.0f));

	if (m_pLookAtObject.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pLookAtObject, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	if (m_pBlurObject.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pBlurObject, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}

	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* ITriggerLookAt::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e3a060
{
	return "target";
}









INSTANCE_IMPLEMENT(ICharHeadTracker, IEntity) // FUNCTION: SHH 0x10e3a070 // FUNCTION: SHH 0x10e3a080 // FUNCTION: SHH 0x10e3a090 // FUNCTION: SHH 0x10e3a0a0 // FUNCTION: SHH 0x10e3a0b0 // FUNCTION: SHH360 0x82b33f80 // FUNCTION: SHH360 0x82b33f90 // FUNCTION: SHH360 0x82b33fa0 // FUNCTION: SHH360 0x82b33fa8 // FUNCTION: SHH360 0x82b33fb8








ICharHeadTracker::ICharHeadTracker() : m_fFOV(115.0f), m_fLookDuration(-1.0f), m_bMustHaveLineOfSight(true), m_nPriority(0), m_fTrackingDistance(400.0f), m_pTracker(0), m_pTracked(0) // FUNCTION: SHH 0x10e3a0f0 // FUNCTION: SHH360 0x82b34688
{
}

void ICharHeadTracker::Prop_Serialize() // FUNCTION: SHH 0x10e3a190 // FUNCTION: SHH360 0x82b356b8
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();
	TProperty* pProp;

	pProp = pScriptDef->Prop_AddFlt("Char FOV", m_fFOV, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Angle from character forward to object.  Outside of this angle the character will not look at the target character.");

	pProp = pScriptDef->Prop_AddFlt("Duration of look", m_fLookDuration, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("How long to looking at the target character. Zero (0) or less means continue to look until untriggered.");

	pProp = pScriptDef->Prop_AddBool("Test line of sight", m_bMustHaveLineOfSight, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("TRUE or (FALSE) - TRUE means line of sight is required to maintain looking at the target character.  FALSE means look always.");

	pProp = pScriptDef->Prop_AddFlt("Tracking distance", m_fTrackingDistance, 0, -1.0e38f, 1.0e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Max tracking distance in inches.");

	pProp = pScriptDef->Prop_AddInt("Zone Priority", m_nPriority, 0, INT_MIN, INT_MAX);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("What is the priority of this zone.  If this zone overlaps another bound zone the one with the higher priority wins.");

	pProp = pScriptDef->Prop_AddInstPtr("Char doing the looking", m_pTracker, 0);
	pProp->SetHelpText("This character is the one doing the headtracking.  [none] mean the player character.");

	pProp = pScriptDef->Prop_AddInstPtr("Look At Character", m_pTracked, 0);
	pProp->SetHelpText("This is the character that will be looked at. [none] means the player character.");
}
void ICharHeadTracker::Trigger() // FUNCTION: SHH 0x10e3a380 // FUNCTION: SHH360 0x82b34ec0
{
	ICharacterSilentHill* pCharSHV = 0;
	if (!m_pTracker)
		pCharSHV = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	else
#ifdef _XBOX
		pCharSHV = rtti_cast<ICharacterSilentHill>(m_pTracker);
#else
		pCharSHV = rtti_cast<ICharacterSilentHill>(m_pTracker.GetPtr());
#endif
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pTracked.GetPtr());
		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : rtti_cast<IObject>(TGO::GetPlayer());

		ASSERT(pLookAtObj != m_pTracker.GetPtr());

		TrackingInfo.m_pBlurTarget = 0;
		TrackingInfo.m_bTrackGhosted = false;
		TrackingInfo.m_fDelayBeforeLook = 0.0f;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = m_fTrackingDistance * m_fTrackingDistance;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;

		pCharSHV->m_LookAtTracker.AddTrackable(TrackingInfo);

		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}
void ICharHeadTracker::UnTrigger() // FUNCTION: SHH 0x10e3a5e0 // FUNCTION: SHH360 0x82b35050
{
	ICharacterSilentHill* pCharSHV = 0;
	if (!m_pTracked) // Original checks !m_pTracked instead of !m_pTracker.
		pCharSHV = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	else
#ifdef _XBOX
		pCharSHV = rtti_cast<ICharacterSilentHill>(m_pTracker);
#else
		pCharSHV = rtti_cast<ICharacterSilentHill>(m_pTracker.GetPtr());
#endif
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		IObject* pLookAtObj = rtti_cast<IObject>(m_pTracked.GetPtr());
		TrackingInfo.m_pTarget = pLookAtObj ? pLookAtObj : rtti_cast<IObject>(TGO::GetPlayer());

		ASSERT(pLookAtObj != m_pTracker.GetPtr());

		TrackingInfo.m_pBlurTarget = 0;
		TrackingInfo.m_bTrackGhosted = false;
		TrackingInfo.m_fDelayBeforeLook = 0.0f;
		TrackingInfo.m_fLookDuration = m_fLookDuration;
		TrackingInfo.m_fTrackingDistSq = m_fTrackingDistance * m_fTrackingDistance;
		TrackingInfo.m_bTestLineOfSight = m_bMustHaveLineOfSight;
		TrackingInfo.m_fFOV = m_fFOV;

		pCharSHV->m_LookAtTracker.RemoveTrackable(TrackingInfo);
	}
}

void ICharHeadTracker::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e3a830
{
	dList.Add(new TInstRenderDataFOV(m_fFOV, m_fTrackingDistance, 0.0f));

	if (m_pTracker.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pTracker, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	if (m_pTracked.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pTracked, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}

	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* ICharHeadTracker::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e3abe0
{
	return "target";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e3b2d0 ??_EITriggerLookAt@@UAEPAXI@Z // FUNCTION: SHH360 0x82b34af0
// FUNCTION: SHH 0x10e3b430 ??_GICharHeadTracker@@UAEPAXI@Z // FUNCTION: SHH360 0x82b34e70
// FUNCTION: SHH 0x10e3b7c0 ??_G?$TScriptDefTemplate@UITriggerLookAt@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b34258
// FUNCTION: SHH 0x10e3bb60 ??_E?$TScriptDefTemplate@UICharHeadTracker@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b342a8
// FUNCTION: SHH 0x10e3b470 ?CreateInstance@?$TScriptDefTemplate@UITriggerLookAt@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b34050
// FUNCTION: SHH 0x10e3b5f0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerLookAt@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b34818
// FUNCTION: SHH 0x10e3b620 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerLookAt@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b34850
// FUNCTION: SHH 0x10e3b810 ?CreateInstance@?$TScriptDefTemplate@UICharHeadTracker@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b34180
// FUNCTION: SHH 0x10e3b990 ?GetTypeInfo@?$TScriptDefTemplate@UICharHeadTracker@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b34948
// FUNCTION: SHH 0x10e3b9c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharHeadTracker@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b34980

// FUNCTION: SHH360 0x82b33e60 ??0TInstRenderDataFOV@@QAA@MMM@Z
// FUNCTION: SHH360 0x82b33ed0 ?GetRTTIName@TInstRenderDataFOV@@SAPBDXZ
// FUNCTION: SHH360 0x82b33ee0 ?GetTypeName@TInstRenderDataFOV@@UAAPBDXZ
// FUNCTION: SHH360 0x82b33ef0 ??1TInstRenderDataFOV@@UAA@XZ
// FUNCTION: SHH360 0x82b33ef8 ??1?$TScriptDefTemplate@UITriggerLookAt@@@@UAA@XZ
// FUNCTION: SHH360 0x82b33f78 ??1?$TScriptDefTemplate@UICharHeadTracker@@@@UAA@XZ
// FUNCTION: SHH360 0x82b33ff8 ??0?$TScriptDefTemplate@UITriggerLookAt@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b34040 ?GetRTTIName@ITriggerLookAt@@SAPBDXZ
// FUNCTION: SHH360 0x82b34128 ??0?$TScriptDefTemplate@UICharHeadTracker@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b34170 ?GetRTTIName@ICharHeadTracker@@SAPBDXZ
// FUNCTION: SHH360 0x82b342f8 ?GetRTTI@TInstRenderDataFOV@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b34330 ?GetTypeInfo@TInstRenderDataFOV@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b34368 ?IsTypeOf@TInstRenderDataFOV@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x82b343f8 ?GetParentTypeInfo@TInstRenderDataFOV@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b34430 ??_ETInstRenderDataFOV@@UAAPAXI@Z
// FUNCTION: SHH360 0x82b34480 ?GetRTTI@ITriggerLookAt@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b344b8 ?GetRTTI@ICharHeadTracker@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b33f68 ?SlayEd_QueryDrawSpriteID@ITriggerLookAt@@QAAPBDXZ
// FUNCTION: SHH360 0x82b33fe8 ?SlayEd_QueryDrawSpriteID@ICharHeadTracker@@QAAPBDXZ
// FUNCTION: SHH360 0x82b351c8 ?SlayEd_QueryDrawInfo@ITriggerLookAt@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z
// FUNCTION: SHH360 0x82b35378 ?SlayEd_QueryDrawInfo@ICharHeadTracker@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x82b34a78 ??$rtti_cast@UICharacterSilentHill@@UICharacter@@@@YAPAUICharacterSilentHill@@AAU?$IInstancePtr@UICharacter@@@@@Z

// FUNCTION: SHH360 0x83197c78 static ??__E__s_ITriggerLookAtScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197ce8 static ??__E__s_ICharHeadTrackerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0908 static ??__F__s_ITriggerLookAtScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0918 static ??__F__s_ICharHeadTrackerScriptDef@@YAXXZ
