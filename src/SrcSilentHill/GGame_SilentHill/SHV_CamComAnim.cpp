// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#include <Slayer\standard\TPropertySystem.h>
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComAnim.h"
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include "InstanceManager.h"
#endif
#include "GO.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "StdDynArray.hpp"
#include <limits.h>
#include "TXMLPropertyFormatter.hpp"
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "ICameraControl.h"
#include "CameraTools.h"
#include "TInstRenderData.h"
#include "XMLDataLoader.hpp"
#include "StdMathQuat.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
TArray<TString> TCamComAnim::TCameraAnim::s_dAnimationNames;// Register the camera animation trigger with the instance manager.
INSTANCE_IMPLEMENT(ITriggerCamComAnim, IEntity) // FUNCTION: SHH 0x10cfbb30 // FUNCTION: SHH 0x10cfbb40 // FUNCTION: SHH 0x10cfbb50 // FUNCTION: SHH 0x10cfbb60 // FUNCTION: SHH 0x10cfbb70 // FUNCTION: SHH360 0x82a591b0 // FUNCTION: SHH360 0x82a591c0 // FUNCTION: SHH360 0x82a591d0 // FUNCTION: SHH360 0x82a591d8 // FUNCTION: SHH360 0x82a591e8






















TCamComAnim::TCamComAnim() : m_CurrentAnimation(0), m_ElapsedTime(0.0f), m_AnimationTweenTime(0.0f), m_AnimationTotalTweenTime(0.0f), m_CameraTweenTime(0.0f), m_CameraTotalTweenTime(0.0f), m_AnimationMatrix(true), m_LastAnimationMatrix(true), m_bTweenFov(false) // FUNCTION: SHH 0x10cfbbb0 // FUNCTION: SHH360 0x82a5aa28
{
}





TCamComAnim::~TCamComAnim() // FUNCTION: SHH 0x10cfbcb0 // FUNCTION: SHH360 0x82a5ac48
{
}





void TCamComAnim::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cfbd10 // FUNCTION: SHH360 0x82a5ca50
{
	f.XML_ElementList("CameraAnimation", m_dAnimations, INT_MAX);
	TCameraControlComponentBase::XML_Serialize(f);
}







void TCamComAnim::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10cfbd40 // FUNCTION: SHH360 0x82a59c78
{
	TCameraControlComponentBase::Init(pOwner);

	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		TCameraAnim& CamAnim = m_dAnimations[i];


		if (IStandard->base.pIF->Res()->QueryResourceExists(CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM))
		{
			TResource<HavokAnimationAPI::THavokAnimData> animHandle;
			animHandle = IStandard->base.pIF->Res()->GetResource(CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM);

			IStandard->base.pIF->Res()->Lock(animHandle.m_pResBase, 0);

			if (animHandle.IsPtrValid())
			{
				CamAnim.m_AnimationHandle = animHandle;
			}
			else
			{
				Warning(WARNING_Cinematics, TString("TCamComAnim: Corrupt camera animation file %s", CamAnim.m_AnimationName.GetBufPtr()));
			}
		}
		else
		{
			Warning(WARNING_Cinematics, TString("TCamComAnim: resource \"%s\" doesn't exist.", CamAnim.m_AnimationName.GetBufPtr()));
		}
	}

}


void TCamComAnim::PreCache(ICameraControl* pOwner) // FUNCTION: SHH 0x10cfc0c0 // FUNCTION: SHH360 0x82a59ee0
{


	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		TCameraAnim& CamAnim = m_dAnimations.At(i);


		if (IStandard->base.pIF->Res()->QueryResourceExists(CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM))
		{
			TResource<HavokAnimationAPI::THavokAnimData> animHandle;
			IStandard->base.pIF->Res()->PreCache(animHandle, CamAnim.m_AnimationName, RESOURCETYPE_SKELETON_ANIM);

		}
	}
}


void TCamComAnim::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10cfc220 // FUNCTION: SHH360 0x82a5a340
{
	if (m_CurrentAnimation >= m_dAnimations.Length())
		return;

	float Elapsed = TGO::Time_GetModifiedElapsed();
	TCameraAnim& CamAnim = m_dAnimations[m_CurrentAnimation];
	TResource<HavokAnimationAPI::THavokAnimData>& animHandle = CamAnim.m_AnimationHandle;
	if (!animHandle.IsPtrValid())
		return;

	float AnimLength = TAnimationAPI::Anim_GetLength(animHandle);
	m_ElapsedTime += Elapsed * CamAnim.m_TimeScale;
	if (m_ElapsedTime >= AnimLength)
	{
		if (CamAnim.m_pTriggerWhenAnimationIsDone)
			m_pOwner->SendTrigger(CamAnim.m_pTriggerWhenAnimationIsDone, false);

		m_ElapsedTime = 0.0f;
		PlayAnimation(0);
	}

	if (!TAnimationAPI::Anim_GetCameraData(animHandle, m_ElapsedTime, m_AnimationData, 0))
		return;

	{
		TQuat q(m_AnimationData.rotation.x, m_AnimationData.rotation.y, m_AnimationData.rotation.z, m_AnimationData.rotation.w);
		m_AnimationMatrix = MMatrixFromQuat(q);
		m_AnimationMatrix.rl = m_AnimationData.translation;
	}

	m_Fov = ConvertFOV(m_AnimationData.fov);

	if (m_AnimationTweenTime < m_AnimationTotalTweenTime)
	{
		float Scale = m_AnimationTweenTime / m_AnimationTotalTweenTime;
		TCameraUtility::InterpolateCameraMatrix(Scale, m_LastAnimationMatrix, m_AnimationMatrix);
		m_Fov = m_LastFov + (m_Fov - m_LastFov) * Scale;
		m_AnimationTweenTime += Elapsed;
	}

	float interpIn = 1.0f;
	if (m_CameraTweenTime < m_CameraTotalTweenTime)
	{
		interpIn = m_CameraTweenTime / m_CameraTotalTweenTime;
		m_CameraTweenTime += Elapsed;
	}

	TVector Direction = modified.m_foc - modified.m_pos;
	TVector focDirection = (*m_AnimationMatrix.Get_Matrix3()) * Direction;
	modified.m_foc = modified.m_pos + focDirection * interpIn + Direction * (1.0f - interpIn);

	if (m_bTweenFov)
	{
		modified.m_fov = modified.m_fov + (m_Fov - modified.m_fov) * interpIn;
	}
	else
	{
		modified.m_fov = m_Fov;
	}
}



























void TCamComAnim::Trigger() // FUNCTION: SHH 0x10cfc860 // FUNCTION: SHH360 0x82a596c0
{
	ResetVariables();
	m_CameraTweenTime = 0.0f;
	m_CameraTotalTweenTime = 0.5f;
	m_bTweenFov = true;
}







void TCamComAnim::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10cfc8a0 // FUNCTION: SHH360 0x82a596e8
{
	ResetVariables();
}





void TCamComAnim::ResetVariables() // FUNCTION: SHH 0x10cfc8c0 // FUNCTION: SHH360 0x82a59218
{
	m_ElapsedTime = 0.0f;
	m_CameraTweenTime = 0.0f;
	m_bTweenFov = false;
}







void TCamComAnim::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10cfc900 // FUNCTION: SHH360 0x82a5bb50
{
	dStrings.Add(TColorString(g_colorCyan, "    << Anim >>"));
	if (m_CurrentAnimation < m_dAnimations.Length())
	{
		dStrings.Add(TColorString(g_colorWhite, TString("      anim: %s time: %.2f", *m_dAnimations[m_CurrentAnimation].m_AnimationName, m_ElapsedTime)));
	}
	dStrings.Add(TColorString(g_colorWhite, TString("      anim offset: <%.3f %.3f %.3f> fov %.3f", m_AnimationData.translation.x, m_AnimationData.translation.y, m_AnimationData.translation.z, ConvertFOV(m_AnimationData.fov))));
	dStrings.Add(TColorString(g_colorWhite, TString("      anim rotation:  <%.3f %.3f %.3f %.3f>", m_AnimationData.rotation.x, m_AnimationData.rotation.y, m_AnimationData.rotation.z, m_AnimationData.rotation.w)));
}









void TCamComAnim::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10cfcd50 // FUNCTION: SHH360 0x82a59238
{
	// The original extracts the message ID but defines no handlers here.
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;
}



void TCamComAnim::PlayAnimation(const TString& AnimationName) // FUNCTION: SHH 0x10cfcd70 // FUNCTION: SHH360 0x82a5a648
{
	for (int i = 0, Count = m_dAnimations.Length(); i < Count; ++i)
	{
		if (m_dAnimations[i].m_AnimationName == AnimationName)
		{
			PlayAnimation(i);
			break;
		}
	}
}





void TCamComAnim::PlayAnimation(int Index) // FUNCTION: SHH 0x10cfce10 // FUNCTION: SHH360 0x82a5a010
{
	TCameraAnim& CamAnim = m_dAnimations[Index];
	TResource<HavokAnimationAPI::THavokAnimData>& animHandle = CamAnim.m_AnimationHandle;
	if (!animHandle.IsPtrValid())
		return;


	TCineCameraNode AnimationData;
	if (!TAnimationAPI::Anim_GetCameraData(animHandle, 0.0f, AnimationData, 0))
		return;

	m_LastAnimationMatrix = m_AnimationMatrix;
	m_LastFov = m_Fov;
	m_CurrentAnimation = Index;
	m_AnimationTweenTime = 0.0f;
	m_AnimationTotalTweenTime = 0.5f;


	ResetVariables();
}






void TCamComAnim::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10cfcef0 // FUNCTION: SHH360 0x82a5c390
{
	pScriptDef->Prop_AddGrpList_("Camera Animations", m_dAnimations, 256, 0, __FILE__, __LINE__);
}















TCamComAnim::TCameraAnim::TCameraAnim() : m_TimeScale(1.0f), m_pTriggerWhenAnimationIsDone(0) // FUNCTION: SHH 0x10cfcf30 // FUNCTION: SHH360 0x82a59708
{
}





void TCamComAnim::TCameraAnim::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cfcf80 // XML helper locals, stack layout or inline boundaries differ from retail. // FUNCTION: SHH360 0x82a5c2c8
{
	f.XML_Attr("Name", m_AnimationName);
	f.XML_Attr("TimeScale", m_TimeScale);
}





void TCamComAnim::TCameraAnim::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10cfcfc0 // FUNCTION: SHH360 0x82a5bd70
{
#ifndef _XBOX
	if (TGO::RunningEditor())
	{
		if (s_dAnimationNames.IsEmpty() || s_dAnimationNames[0] == TString("None"))
		{
			ICameraControl cam;
			TXMLDataLoader::XML_Deserialize("Camera", cam, "navigation", false);
			TCamComAnim* pCamComAnim = rtti_cast<TCamComAnim>(cam.FindComponent(0x1c));
			if (pCamComAnim)
			{
				const TArray<TCameraAnim>& dAnims = pCamComAnim->GetAnimations();
				for (int i = 0, Count = dAnims.Length(); i < Count; ++i)
				{
					s_dAnimationNames.Add(dAnims[i].m_AnimationName);
				}
			}
		}

		if (s_dAnimationNames.IsEmpty())
		{
			s_dAnimationNames.Add(TString("None"));
		}

		pScriptDef->Prop_AddDynDrpStr("Camera Animation", m_AnimationName, 0, s_dAnimationNames);
	}
	else
#endif
	{
		pScriptDef->Prop_AddStr("Camera Animation", m_AnimationName, 0);
	}
	pScriptDef->Prop_AddFlt("Time Scale", m_TimeScale, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddInstPtr("Trigger When Animation Is Done", m_pTriggerWhenAnimationIsDone, 0);
}



















ITriggerCamComAnim::ITriggerCamComAnim() : m_pCamera(0) // FUNCTION: SHH 0x10cfd330 // FUNCTION: SHH360 0x82a59750
{
}

#ifndef _XBOX
void ITriggerCamComAnim::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10cfd3c0
{
	Parent::SlayEd_QueryDrawInfo(dList);
	if (m_pCamera)
	{
		dList.Add(new TInstRenderDataLink(this, m_pCamera, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));
	}
	if (m_dAnimationNames.IsEmpty() || m_dAnimationNames[0] == TString("None"))
	{
		ICameraControl cam;
		TXMLDataLoader::XML_Deserialize("Camera", cam, "navigation", false);
		TCamComAnim* pCamComAnim = rtti_cast<TCamComAnim>(cam.FindComponent(0x1c));
		if (pCamComAnim)
		{
			const TArray<TCamComAnim::TCameraAnim>& dAnims = pCamComAnim->GetAnimations();
			for (int i = 0, Count = dAnims.Length(); i < Count; ++i)
			{
				m_dAnimationNames.Add(dAnims[i].m_AnimationName);
			}
		}
	}
}


#endif













void ITriggerCamComAnim::Prop_Serialize() // FUNCTION: SHH 0x10cfd830 // FUNCTION: SHH360 0x82a5be18
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;

	pProp = GetClassScriptDef()->Prop_AddInstPtr("Camera to use", m_pCamera, 0);
	pProp->nSlayEdPropType = 2; // The name of SlayEd property type 2 is unknown.
	pProp->SetHelpText("Leave blank in order to use the player camera.");

#ifndef _XBOX
	if (TGO::RunningEditor())
	{
		if (m_dAnimationNames.IsEmpty())
		{
			m_dAnimationNames.Add(TString("None"));
		}

		pProp = GetClassScriptDef()->Prop_AddDataDrpStr("Camera Animation", m_AnimationName, 0, m_dAnimationNames);
	}
	else
#endif
	{
		pProp = GetClassScriptDef()->Prop_AddStr("Camera Animation", m_AnimationName, 0);
	}
}





void ITriggerCamComAnim::Trigger() // FUNCTION: SHH 0x10cfd970 // FUNCTION: SHH360 0x82a5a720
{
	Parent::Trigger();
	if (m_AnimationName.IsEmpty())
		return;
	if (!m_pCamera)
	{
		ICameraControlManager* pManager = TGO::Interface_MasterCamera();
		ICameraControl* pCamera = pManager->GetPrimaryCamera();
		if (StrCmp("Navigation", pCamera->GetName()) == 0)
		{
			TCamComAnim* pCamComAnim = rtti_cast<TCamComAnim>(pCamera->FindComponent(0x1c));
			if (pCamComAnim)
			{
				pCamComAnim->PlayAnimation(m_AnimationName);
			}
		}
	}
}




// FUNCTION: SHH 0x10cfe610 ??_EITriggerCamComAnim@@UAEPAXI@Z // FUNCTION: SHH360 0x82a5a0f8
// FUNCTION: SHH 0x10d00be0 ?CreateInstance@?$TScriptDefTemplate@UITriggerCamComAnim@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a59298
// FUNCTION: SHH 0x10d00d60 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerCamComAnim@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a598f0
// FUNCTION: SHH 0x10d00d90 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerCamComAnim@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a59928
// FUNCTION: SHH 0x10d00f30 ??_G?$TScriptDefTemplate@UITriggerCamComAnim@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a59370

// FUNCTION: SHH 0x10cfe4b0 ??_ETCamComAnim@@UAEPAXI@Z // Body requires reconstruction. // FUNCTION: SHH360 0x82a5b3f8


// FUNCTION: SHH 0x10cff5d0 ??1TCameraAnim@TCamComAnim@@QAE@XZ // Body requires reconstruction. // FUNCTION: SHH360 0x82a59528
// FUNCTION: SHH 0x10cff5f0 ??1?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAE@XZ // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b460
// FUNCTION: SHH 0x10d000d0 ??_G?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAEPAXI@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b888
// FUNCTION: SHH 0x10d00110 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b148



#include "SHV_CamComAnim.h"
#include "StdRTTI.h"

struct TRTTI;

// FUNCTION: SHH 0x10cfeb40 ??$rtti_cast@UTCamComAnim@@@@YAPAUTCamComAnim@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a59aa0
template TCamComAnim* rtti_cast<TCamComAnim>(TRTTI*);

// FUNCTION: SHH 0x10cfe6b0 ??0?$TArray@UTCameraAnim@TCamComAnim@@@@QAE@XZ // FUNCTION: SHH360 0x82a593c0
template TArray<TCamComAnim::TCameraAnim>::TArray();
// FUNCTION: SHH 0x10cfe730 ??1?$TArray@UTCameraAnim@TCamComAnim@@@@UAE@XZ // FUNCTION: SHH360 0x82a5a7e8
template TArray<TCamComAnim::TCameraAnim>::~TArray();
// FUNCTION: SHH 0x10cfe830 ?OnHeapSwitch@?$TArray@UTCameraAnim@TCamComAnim@@@@UAEXXZ // FUNCTION: SHH360 0x82a59418
template void TArray<TCamComAnim::TCameraAnim>::OnHeapSwitch();
// FUNCTION: SHH 0x10cfe870 ?OnHeapReset@?$TArray@UTCameraAnim@TCamComAnim@@@@UAEXXZ // FUNCTION: SHH360 0x82a5a888
template void TArray<TCamComAnim::TCameraAnim>::OnHeapReset();
// FUNCTION: SHH 0x10cfebb0 ??_E?$TArray@UTCameraAnim@TCamComAnim@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a5a918
// FUNCTION: SHH 0x10cfebf0 ?At@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEAAUTCameraAnim@TCamComAnim@@H@Z // FUNCTION: SHH360 0x82a59460
template TCamComAnim::TCameraAnim& TArray<TCamComAnim::TCameraAnim>::At(int);
// FUNCTION: SHH 0x10cfece0 ?At@?$TArray@UTCameraAnim@TCamComAnim@@@@QBEABUTCameraAnim@TCamComAnim@@H@Z
template TCamComAnim::TCameraAnim const& TArray<TCamComAnim::TCameraAnim>::At(int) const;
// FUNCTION: SHH 0x10d00150 ?SetLength@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXHABUTCameraAnim@TCamComAnim@@@Z // FUNCTION: SHH360 0x82a5b948
template void TArray<TCamComAnim::TCameraAnim>::SetLength(int, TCamComAnim::TCameraAnim const&);
// FUNCTION: SHH 0x10d002d0 ?Add@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEHABUTCameraAnim@TCamComAnim@@@Z // FUNCTION: SHH360 0x82a5ba28
template int TArray<TCamComAnim::TCameraAnim>::Add(TCamComAnim::TCameraAnim const&);
// FUNCTION: SHH 0x10d00620 ?Erase@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXPAUTCameraAnim@TCamComAnim@@0@Z // FUNCTION: SHH360 0x82a5a188
template void TArray<TCamComAnim::TCameraAnim>::Erase(TCamComAnim::TCameraAnim*, TCamComAnim::TCameraAnim*);
// FUNCTION: SHH 0x10d00740 ?SetAllocLength@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXH@Z // FUNCTION: SHH360 0x82a5b1c8
template void TArray<TCamComAnim::TCameraAnim>::SetAllocLength(int);
// FUNCTION: SHH 0x10d008e0 ?Expand@?$TArray@UTCameraAnim@TCamComAnim@@@@AAEXH@Z // FUNCTION: SHH360 0x82a5b2c0
template void TArray<TCamComAnim::TCameraAnim>::Expand(int);
// FUNCTION: SHH 0x10d00980 ?MoveToNewBuffer@?$TArray@UTCameraAnim@TCamComAnim@@@@AAEXXZ // FUNCTION: SHH360 0x82a5b368
template void TArray<TCamComAnim::TCameraAnim>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d00a40 ?Allocate@?$TArray@UTCameraAnim@TCamComAnim@@@@CAPAUTCameraAnim@TCamComAnim@@H@Z // FUNCTION: SHH360 0x82a59628
template TCamComAnim::TCameraAnim* TArray<TCamComAnim::TCameraAnim>::Allocate(int);
























// FUNCTION: SHH 0x10cfe940 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // FUNCTION: SHH360 0x82a5c9b0
// FUNCTION: SHH 0x10cfedd0 ??$Destroy@PAUTCameraAnim@TCamComAnim@@@opt@@YAXPAUTCameraAnim@TCamComAnim@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a5a158
// FUNCTION: SHH 0x10cfee30 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a5c3c0
// FUNCTION: SHH 0x10cfefc0 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a5c550
// FUNCTION: SHH 0x10cff0e0 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a5c6a0
// FUNCTION: SHH 0x10cff2b0 ??$Prop_AddGrpList__@UTCameraAnim@TCamComAnim@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@FG0H@Z // FUNCTION: SHH360 0x82a5be98
// FUNCTION: SHH 0x10cff610 ?GetTypeInfo@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBE?AUTTypeInfoPrim@@XZ // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b6a0
// FUNCTION: SHH 0x10cff640 ?IsTypeOf@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBE_NUTTypeInfoPrim@@@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b6d8
// FUNCTION: SHH 0x10cff6c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBE?AUTTypeInfoPrim@@XZ // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b668
// FUNCTION: SHH 0x10cff6f0 ?GetTypeName@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAEPBDXZ // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b4f8
// FUNCTION: SHH 0x10cff710 ?NewProperty@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBEPAUTProperty@@XZ // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b818
// FUNCTION: SHH 0x10cff7f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBEPAXQAXF@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b508
// FUNCTION: SHH 0x10cff820 ?GetValue@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UBEPAUTCameraAnim@TCamComAnim@@QAXF@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b518
// FUNCTION: SHH 0x10cff8c0 ?SetValue@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UAEXPAXABQAUTCameraAnim@TCamComAnim@@F@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b768
// FUNCTION: SHH 0x10cff9e0 ?SerializeList@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@MAEXAAUTArchive@@PAX1@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5c0b0
// FUNCTION: SHH 0x10cffb10 ?SerializeItem@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@MAEXAAUTArchive@@PAX1F@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b5b0
// FUNCTION: SHH 0x10cffb70 ?ConstrainItem@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@MAEXPAXF@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b620
// FUNCTION: SHH 0x10cffbb0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5c1b8
// FUNCTION: SHH 0x10cffc60 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5c230
// FUNCTION: SHH 0x10cffd20 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b0e8
// FUNCTION: SHH 0x10cffd60 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5ad28
// FUNCTION: SHH 0x10cffda0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5ad58
// FUNCTION: SHH 0x10cffe00 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5adb8
// FUNCTION: SHH 0x10cffe80 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5adf0
// FUNCTION: SHH 0x10cfff30 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTCameraAnim@TCamComAnim@@@@QAX@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5ae90
// FUNCTION: SHH 0x10cfff90 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTCameraAnim@TCamComAnim@@QAXF@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5af10
// FUNCTION: SHH 0x10d00050 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5b038
// FUNCTION: SHH 0x10d00540 ?Remove@?$TArray@UTCameraAnim@TCamComAnim@@@@QAE_NH@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5a968
// FUNCTION: SHH 0x10d005b0 ??$rtti_cast@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@@@YAPAU?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@PAUTRTTI@@@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a5afc8
// FUNCTION: SHH 0x10d00a90 ??$Move@PAUTCameraAnim@TCamComAnim@@PAU12@@opt@@YAXPAUTCameraAnim@TCamComAnim@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a5a9f8
// FUNCTION: SHH 0x10d00b20 ??$placement_new@UTCameraAnim@TCamComAnim@@U12@@@YAPAUTCameraAnim@TCamComAnim@@PAXABU01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a59c10

// FUNCTION: SHH 0x10cfda40 static ValidateName // FUNCTION: SHH360 0x82a590c8 static ValidateName

// FUNCTION: SHH360 0x82a59198 ?GetRTTIName@TCamComAnim@@SAPBDXZ
// FUNCTION: SHH360 0x82a591a8 ??1?$TScriptDefTemplate@UITriggerCamComAnim@@@@UAA@XZ
// FUNCTION: SHH360 0x82a59240 ??0?$TScriptDefTemplate@UITriggerCamComAnim@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a59288 ?GetRTTIName@ITriggerCamComAnim@@SAPBDXZ
// FUNCTION: SHH360 0x82a59438 ?Length@?$TArray@UTCameraAnim@TCamComAnim@@@@QBAHXZ
// FUNCTION: SHH360 0x82a59440 ?Begin@?$TArray@UTCameraAnim@TCamComAnim@@@@QAAPAUTCameraAnim@TCamComAnim@@XZ
// FUNCTION: SHH360 0x82a59448 ?End@?$TArray@UTCameraAnim@TCamComAnim@@@@QAAPAUTCameraAnim@TCamComAnim@@XZ
// FUNCTION: SHH360 0x82a594e8 ??$PreCache@UTHavokAnimData@HavokAnimationAPI@@@TResourceManager@@QAAXAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@ABUTIDString@@II@Z
// FUNCTION: SHH360 0x82a595b8 ??_GTCameraAnim@TCamComAnim@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a59608 ?IsPtrType@?$type_utils@UTCameraAnim@TCamComAnim@@@@SA_NXZ
// FUNCTION: SHH360 0x82a59610 ?IsInGlobalHeap@?$type_utils@UTCameraAnim@TCamComAnim@@@@SA_NABUTCameraAnim@TCamComAnim@@@Z
// FUNCTION: SHH360 0x82a59618 ?Back@?$TArray@UTCameraAnim@TCamComAnim@@@@QAAAAUTCameraAnim@TCamComAnim@@XZ
// FUNCTION: SHH360 0x82a59650 ?GetRTTI@TCamComAnim@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a59688 ?GetRTTI@ITriggerCamComAnim@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a59a38 ??A?$TArray@UTCameraAnim@TCamComAnim@@@@QAAAAUTCameraAnim@TCamComAnim@@H@Z
// FUNCTION: SHH360 0x82a59a40 ??$PreCache@UTHavokAnimData@HavokAnimationAPI@@@TResourceManager@@QAAXAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@ABUTFileName@@II@Z
// FUNCTION: SHH360 0x82a59b10 ??4TCameraAnim@TCamComAnim@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a59b68 ??$DestroyOpt@PAUTCameraAnim@TCamComAnim@@@detail@opt@@YAXPAUTCameraAnim@TCamComAnim@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a59bb8 ??0TCameraAnim@TCamComAnim@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82a5a268 ??$UninitializedCopyOpt@PAUTCameraAnim@TCamComAnim@@PAU12@@detail@opt@@YAXPAUTCameraAnim@TCamComAnim@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a5a2d0 ??$MoveOpt@PAUTCameraAnim@TCamComAnim@@PAU12@@detail@opt@@YAXPAUTCameraAnim@TCamComAnim@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a5a9c8 ??$UninitializedCopy@PAUTCameraAnim@TCamComAnim@@PAU12@@opt@@YAXPAUTCameraAnim@TCamComAnim@@00@Z
// FUNCTION: SHH360 0x82a5ac90 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x82a5ace8 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@UTCameraAnim@TCamComAnim@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x82a5af00 ?GetRTTIName@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@SAPBDXZ
// FUNCTION: SHH360 0x82a5af90 ?GetRTTI@?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a5b4b8 ??0?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82a5b908 ??0?$TProperty_GroupList@UTCameraAnim@TCamComAnim@@@@QAA@XZ
// FUNCTION: SHH360 0x82a5ba10 ?Reserve@?$TArray@UTCameraAnim@TCamComAnim@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a5bb10 ?AddAndGet@?$TArray@UTCameraAnim@TCamComAnim@@@@QAAAAUTCameraAnim@TCamComAnim@@ABU23@@Z
// FUNCTION: SHH360 0x82a5c328 ??$Prop_AddGrpList_@UTCameraAnim@TCamComAnim@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@FG0H@Z
// FUNCTION: SHH360 0x82a5c330 ??$XML_SerializationDelegate@UTCameraAnim@TCamComAnim@@@@YAXAAUTCameraAnim@TCamComAnim@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a5c8b0 ??$XML_ElementList@UTCameraAnim@TCamComAnim@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraAnim@TCamComAnim@@@@H@Z
// FUNCTION: SHH360 0x82a598b8 ??1ITriggerCamComAnim@@UAA@XZ

// FUNCTION: SHH360 0x83196588 static ??__E__s_ITriggerCamComAnimScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0460 static ??__F__s_ITriggerCamComAnimScriptDef@@YAXXZ
