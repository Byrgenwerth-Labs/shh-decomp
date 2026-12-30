// include: c:\slayer\pc\slayer\stdglobal
#include <StdGlobalResource.h>
#include "IFXGroup.h"
#include "InstanceManager.h"
#include "../TGCoreInterface.h"
#include "GO.h"
#include "GWatchState.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include <StdDynArray.hpp>
#include "../../../Slayer/Engine/eGraphics/particles/FXGroupTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXParticleInstance.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXMeshTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "StdAssert.h"
#include "TInstRenderData.h"
#include "StdTimer.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"
#include "../../../_unplaced/IParticleSynthTemplate.h"
#include "ICharacter.h"
#include "../../GMesh/GMAttachment.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
// FUNCTION: SHH 0x107b9230 ??0?$TArray@PAUTMatrix4@@@@QAE@XZ // FUNCTION: SHH360 0x826f8058
// FUNCTION: SHH 0x107b92b0 ??1?$TArray@PAUTMatrix4@@@@UAE@XZ // FUNCTION: SHH360 0x826f9c18
// FUNCTION: SHH 0x107b93a0 ?OnHeapSwitch@?$TArray@PAUTMatrix4@@@@UAEXXZ // FUNCTION: SHH360 0x826f80b0
// FUNCTION: SHH 0x107b93e0 ?OnHeapReset@?$TArray@PAUTMatrix4@@@@UAEXXZ // FUNCTION: SHH360 0x826f9c90
// FUNCTION: SHH 0x107b94a0 ?SetLength@?$TArray@PAUTMatrix4@@@@QAEXHABQAUTMatrix4@@@Z // FUNCTION: SHH360 0x826fa548
// FUNCTION: SHH 0x107b95a0 ??_G?$TArray@PAUTMatrix4@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826f9cf8
// FUNCTION: SHH 0x107b95e0 ?Erase@?$TArray@PAUTMatrix4@@@@QAEXPAPAUTMatrix4@@0@Z // FUNCTION: SHH360 0x826f9d48
// FUNCTION: SHH 0x107b96c0 ?Expand@?$TArray@PAUTMatrix4@@@@AAEXH@Z // FUNCTION: SHH360 0x826fa378
// FUNCTION: SHH 0x107b9760 ?SetAllocLength@?$TArray@PAUTMatrix4@@@@QAEXH@Z // FUNCTION: SHH360 0x826f9df0
// FUNCTION: SHH 0x107b9910 ?Allocate@?$TArray@PAUTMatrix4@@@@CAPAPAUTMatrix4@@H@Z // FUNCTION: SHH360 0x826f8110
#include <StdGlobalParams.h>
template TArray<TMatrix4*>::TArray();
template TArray<TMatrix4*>::~TArray();
template void TArray<TMatrix4*>::OnHeapSwitch();
template void TArray<TMatrix4*>::OnHeapReset();
template void TArray<TMatrix4*>::SetLength(int, TMatrix4* const&);
template void TArray<TMatrix4*>::Erase(TMatrix4**, TMatrix4**);
template void TArray<TMatrix4*>::Expand(int);
template void TArray<TMatrix4*>::SetAllocLength(int);
template TMatrix4** TArray<TMatrix4*>::Allocate(int);
#include "../../GMesh/GMAttachment.h"
struct TFXMeshInstance;
struct TInstRenderDataMeshEffect : public TInstRenderDataMesh
{
	RTTI_DECLARE(TInstRenderDataMeshEffect, TInstRenderDataMesh) // FUNCTION: SHH 0x107b8e30 // FUNCTION: SHH 0x107b8e60 // FUNCTION: SHH 0x107b8ee0 // FUNCTION: SHH 0x107b8f10
	TFXMeshInstance* pFXMesh;
	TInstRenderDataMeshEffect(const char* path, const char* name, TFXMeshInstance* mesh);
};
INSTANCE_IMPLEMENT(IFXGroup, IGroupEntity) // FUNCTION: SHH 0x107b4780 // FUNCTION: SHH 0x107b4790 // FUNCTION: SHH 0x107b47a0 // FUNCTION: SHH 0x107b47b0 // FUNCTION: SHH 0x107b47c0 // FUNCTION: SHH360 0x826f77e0 // FUNCTION: SHH360 0x826f77f0 // FUNCTION: SHH360 0x826f7800 // FUNCTION: SHH360 0x826f7808 // FUNCTION: SHH360 0x826f7818
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
IFXGroup::IFXGroup() // FUNCTION: SHH 0x107b4800 // FUNCTION: SHH360 0x826f9f08
	: m_nBoneIndex(-1),
	  m_pMesh(0),
	  m_aAttachmentType(EPT_Default),
	  m_attachmentObjectId(0),
	  m_bPlaced(false),
	  m_pAttachmentSafetyMesh(0)
{
	managerFlags |= 0x80088;
	m_timerGroup = 1;
	Ghost();
	Reset();
}
#include "../../GMesh/GMMesh.h"
IFXGroup::~IFXGroup() // FUNCTION: SHH 0x107b4900 // FUNCTION: SHH360 0x826fa088
{
}

void IFXGroup::Reset() // FUNCTION: SHH 0x107b4980 // FUNCTION: SHH360 0x826f7848
{
	m_GroupInstance.Reset();
	m_tmRotation.Identity();
	m_vOffsetPos.Set(0.0f, 0.0f, 0.0f);
}

void IFXGroup::PreCache() // FUNCTION: SHH 0x107b49f0 // FUNCTION: SHH360 0x826f78c8
{
	m_GroupInstance.PreCache();
}

bool IFXGroup::Init() // FUNCTION: SHH 0x107b4a10 // The group lock, sleep flag and UI transform await byte verification. // FUNCTION: SHH360 0x826f81b0
{
	if (!IObject::Init())
		return false;

	bool bSleep = true;
	TParticleSynthInterface* pParticleSynth = TParticleSynthInterface::GetInterface();
	TResource<TFXGroupTemplate> groupTemplate = pParticleSynth->Group_Lock(*m_GroupInstance.GetGroupName());
	SetGroupTemplate(groupTemplate);

	if (m_GroupInstance.Init(TGCoreInterface::GetGCoreInterface()->GetParticleCollisionDistanceScale(), bSleep))
	{
		SetSleeper(bSleep);
		if (m_GroupInstance.GetGroupTemplate()->UseUIList() && !TGO::RunningEditor())
		{
			TMatrix4 oldMat(Mtx_GetWorld());
			oldMat.rl = TVector(0.0f, 0.0f, 10.0f);
			IObject::Mtx_SetWorld(oldMat, true);
		}
		return true;
	}
	else
	{
		return false;
	}
}

void IFXGroup::KillParticles() // FUNCTION: SHH 0x107b4b80 // FUNCTION: SHH360 0x826f78d0
{
	m_GroupInstance.KillParticles();
}

void IFXGroup::PreTick(float fElapsed, int nCount) // FUNCTION: SHH 0x107b4ba0 // FUNCTION: SHH360 0x826f8338
{
	m_GroupInstance.PreTick(fElapsed, nCount, Mtx_GetWorld(), m_tmLastPosition.rl - Mtx_GetWorld().rl, m_vMovementNorm, IsPositionDirty());
}

void IFXGroup::Ghost() // FUNCTION: SHH 0x107b4c20 // FUNCTION: SHH360 0x826f83d0
{
	if (!Ghosted())
	{
		IObject::Ghost();
		Instance_Release();
	}
}

void IFXGroup::UnGhost() // FUNCTION: SHH 0x107b4c60 // FUNCTION: SHH360 0x826fa498
{
	if (Ghosted())
	{
		IObject::UnGhost();
		Instance_Restore();
	}
}

void IFXGroup::Event_Sleep() // FUNCTION: SHH 0x107b4ca0 // FUNCTION: SHH360 0x826f8410
{
	Instance_Release();
}

void IFXGroup::Event_Wake() // FUNCTION: SHH 0x107b4cc0 // FUNCTION: SHH360 0x826fa4f8
{
	Instance_Restore();
}

void IFXGroup::Instance_Release() // FUNCTION: SHH 0x107b4ce0 // FUNCTION: SHH360 0x826f78d8
{
	m_GroupInstance.Instance_Release();
}

void IFXGroup::Instance_Restore() // FUNCTION: SHH 0x107b4d00 // FUNCTION: SHH360 0x826fa0e0
{
	m_GroupInstance.Instance_Restore();
	UpdateGroupPosition();
	UpdateLastPosition();
}

void IFXGroup::SetSleeper(bool bCanSleep) // FUNCTION: SHH 0x107b4d40 // FUNCTION: SHH360 0x826f78e0
{
	m_sleepData.neverSleep = !bCanSleep;
}

void IFXGroup::RenderIndices(TFXParticleBasic* pList) // FUNCTION: SHH 0x107b4d70 // FUNCTION: SHH360 0x826f8418
{
	TFXParticleBasic* pParticle = pList;
	TString strIndex;
	TColor clrText(255, 255, 255, 255);
	while (pParticle)
	{
		TVector2 vPos;
		TGO::WorldToScreen(vPos, pParticle->wsPt, false);
		int nIndex = TGO::ParticlePool()->GetIndex(pParticle);
		strIndex.Set("%d", nIndex);
		TRndFont::DebugText(vPos.x, vPos.y, *strIndex, clrText, 0.5f);
		pParticle = pParticle->Next();
	}
}

void IFXGroup::SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices) // FUNCTION: SHH 0x107b4f10 // FUNCTION: SHH360 0x826f78f8
{
	m_GroupInstance.SetMatrixSeries(pMatrixList, numMatrices);
}

void IFXGroup::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x107b4f40 // FUNCTION: SHH360 0x826f7900
{
	bool bDrawBoundSphere = IStandard->base.pIF->pDynamicParams->conRenderOptions.particleBoundSphere;
	bool bRenderParticleAxis = IStandard->base.pIF->pDynamicParams->conRenderOptions.particleAxis;
	float fParticleAxisSize = IStandard->base.pIF->pDynamicParams->particleAxisSize;
	const TMatrix4& tmCamera = TGO::GetCamera()->Mtx_GetWorld();
	m_GroupInstance.RenderSetup(bDrawBoundSphere, tmCamera, Mtx_GetWorld(), bRenderParticleAxis, fParticleAxisSize);
}

bool IFXGroup::SetupMatrixSeries() // FUNCTION: SHH 0x107b4fd0 // FUNCTION: SHH360 0x826f7970
{
	return m_GroupInstance.SetupMatrixSeries();
}

void IFXGroup::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x107b4ff0 // FUNCTION: SHH360 0x826f8560
{
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		if (!m_GroupInstance.GetGroupTemplate()->UseUIList() || (m_GroupInstance.GetGroupTemplate()->UseUIList() && TGO::RunningEditor()))
		{
			IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
		}
	}
	else
	{
		IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
	}
}

bool IFXGroup::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x107b50b0 // FUNCTION: SHH360 0x826fa5f0
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);

	TWatchText text;
	text.color = TColor(255, 255, 255, 0);
	text.string = TString((char*)"Group Name '%s'", *m_GroupInstance.GetGroupName());
	dList.Add(text);
	return true;
}

void IFXGroup::Render_UpdateAttachmentBoundSphere() // FUNCTION: SHH 0x107b5180 // FUNCTION: SHH360 0x826f85f8
{
	IObject* pAttachedTo = TGO::GetObject(m_nObjectID, false);
	if (!pAttachedTo)
	{
		m_nObjectID = 0;
		return;
	}
	switch (m_aAttachmentType)
	{
	case EPT_Mesh:
	case EPT_MeshOrigin:
		{
			TGMMesh* pMesh = pAttachedTo->Mesh();
			if (pMesh && pMesh->m_pModel.IsPtrValid())
			{
				TBoundSphere boundSphere = *pMesh->m_pModel->GetBoundingSphere();
				boundSphere.m_radius *= 2.0f;
				m_GroupInstance.SetBoundSpherePosition(boundSphere.GetCenter());
				m_GroupInstance.SetBoundSphereRadius(boundSphere.m_radius);
			}
		}
		break;
	case EPT_Bone:
		break;
	case EPT_BoneToBone:
		break;
	case EPT_AttachmentPoint:
		{
			TGMAttachment* pAttach = Attachment();
			if (pAttach)
			{
				m_GroupInstance.SetBoundSpherePosition(pAttach->GetWorld().rl);
				m_GroupInstance.SetBoundSphereRadius(m_GroupInstance.GetGroupTemplate()->GetBoundingRadius());
			}
		}
		break;
	}
}

void IFXGroup::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x107b5410 // FUNCTION: SHH360 0x826f7978
{
	if (m_GroupInstance.IsSphereEnabled())
	{
		TRnd3DPrim::Sphere(Mtx_GetWorld(), 5.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 5, 5, true, false, -1);
	}
}
void IFXGroup::SlayEd_Init() // FUNCTION: SHH 0x107b5490 // The editor resource lookup awaits byte verification. // FUNCTION: SHH360 0x826f7a00
{
#ifndef _XBOX
	TParticleSynthInterface* pParticleSynth = TParticleSynthInterface::GetInterface();
	if (pParticleSynth && !m_GroupInstance.GetGroupName().IsEmpty())
	{
		SetGroupTemplate(pParticleSynth->Group_Lock(*m_GroupInstance.GetGroupName()));
	}
#endif
}
int IFXGroup::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x107b5520 // FUNCTION: SHH360 0x826f7a08
{
#ifndef _XBOX
	IInstance::SlayEd_Tick(fElapsed);
	// The original keeps the tick result and returns a constant.
	int nTickResult = m_GroupInstance.DoTick(fElapsed, Mtx_GetWorld(), m_tmLastPosition.rl - Mtx_GetWorld().rl, m_vMovementNorm, IsPositionDirty());
	bool bActive = false;
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
		bActive = IsActive();
	if (!bActive && !Ghosted())
		Ghost();
#endif
	return 2;
}
void IFXGroup::SlayEd_Trigger() // FUNCTION: SHH 0x107b5ce0 // FUNCTION: SHH360 0x826f7a18
{
#ifndef _XBOX
	m_GroupInstance.SendEvent(TFXEvent(PEM_TRIGGER));
#endif
}
void IFXGroup::Prop_Serialize() // FUNCTION: SHH 0x107b5d10 // FUNCTION: SHH360 0x826f7a20
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddRes("Group Filename", "ParticleSynth", "ParticleSynth", ".pgp", m_GroupInstance.GetGroupNameRef(), 2)->nSlayEdPropType = 3;
}

IFXGroup* IFXGroup::Alloc(const char* pszFilename, const TIDString& pID) // FUNCTION: SHH 0x107b5f80 // FUNCTION: SHH360 0x826f9100
{
	if (!StrLen(pszFilename))
		return 0;
	IFXGroup* pNewGroup = rtti_cast<IFXGroup>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pNewGroup->m_GroupInstance.SetGroupName(pszFilename);
	if (!pID.IsEmpty())
		pNewGroup->m_GroupInstance.SetGroupID(pID);
	if (!TGO::Object_SpawnEnd(pNewGroup, 0, m4Identity, true))
		pNewGroup = 0;
	return pNewGroup;
}

void IFXGroup::UnLock() // FUNCTION: SHH 0x107b60b0 // FUNCTION: SHH360 0x826f7a90
{
	m_GroupInstance.UnLock();
}

bool IFXGroup::PreCache(const char* pszFilename, const TIDString& pszKey) // FUNCTION: SHH 0x107b60d0 // FUNCTION: SHH360 0x826f7a98
{
	return TFXGroupInstance::PreCache(pszFilename, pszKey);
}

void IFXGroup::Validate() // FUNCTION: SHH 0x107b60f0 // FUNCTION: SHH360 0x826f7aa0
{
}

void IFXGroup::SendEvent(const TFXEvent& aEvent) // FUNCTION: SHH 0x107b6100 // FUNCTION: SHH360 0x826f8760
{
	bool bCreate = (aEvent.m_msg == PEM_CREATION);
	m_GroupInstance.SendEvent(aEvent);
	bool bActive = IsActive();
	if (bActive || bCreate)
	{
		if (Ghosted())
		{
			UnGhost();
		}
	}
	else
	{
		if (!Ghosted())
		{
			Ghost();
		}
	}
}

bool IFXGroup::IsFinished() // FUNCTION: SHH 0x107b61a0 // FUNCTION: SHH360 0x826f7aa8
{
	return m_GroupInstance.IsFinished();
}

bool IFXGroup::IsActive() // FUNCTION: SHH 0x107b61c0 // FUNCTION: SHH360 0x826f7ab0
{
	return m_GroupInstance.IsActive(true);
}

void IFXGroup::UpdatePosition(const TVector& pos) // FUNCTION: SHH 0x107b61e0 // FUNCTION: SHH360 0x826f8800
{
	TMatrix4 mat(Mtx_GetWorld());

	mat.rl = pos;

	Mtx_SetWorld(mat, true);

	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}

void IFXGroup::UpdatePosition(const TMatrix4& mat) // FUNCTION: SHH 0x107b6280 // FUNCTION: SHH360 0x826f7ac0
{
	Mtx_SetWorld(mat, true);

	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}


































void IFXGroup::Tick(const TGTickParams& params) // FUNCTION: SHH 0x107b5d70 // FUNCTION: SHH360 0x826fa130
{ TScopeTimer st_IFXGroup_Tick(__FILE__, __LINE__, "IFXGroup_Tick");
	IObject::Tick(params);
	if (m_nObjectID)
		Render_UpdateAttachmentBoundSphere();
	UpdateGroupPosition();
	Tick_PreProcess();
	m_GroupInstance.Tick(params.elapsed, TGO::ConsideredOnscreen(this), Mtx_GetWorld(), Mtx_GetWorld().rl - Mtx_GetLastWorld().rl, GetMovementNorm(), IsPositionDirty());
	bool bIsActive = m_GroupInstance.IsActive(true);
	if (!bIsActive && !Ghosted())
		Ghost();
	Tick_PostProcess();
}
void IFXGroup::UpdateGroupPosition_Mesh(IObject* pAttachedTo, bool bIsEPTMeshOrigin) // FUNCTION: SHH 0x107b62e0 // FUNCTION: SHH360 0x826f91f0
{
	TMatrix4 tmObject(true);
	if (bIsEPTMeshOrigin)
	{
		if (pAttachedTo)
		{
			TMatrix4 tmRot(m_tmRotation);
			tmRot.rl.Set(m_vOffsetPos);
			tmObject = tmRot * pAttachedTo->Mtx_GetWorld();
			m_pMesh = pAttachedTo->Mesh();
		}
	}
	else if (pAttachedTo)
	{
		m_pMesh = pAttachedTo->Mesh();
		tmObject = pAttachedTo->Mtx_GetWorld();
	}
	else
	{
		Attach_MeshToInstances(0);
		m_aAttachmentType = EPT_Default;
	}

	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}

	Mtx_SetWorld(tmObject, true);
}

void IFXGroup::UpdateGroupPosition_Bone(IObject* pAttachedTo) // FUNCTION: SHH 0x107b64c0 // FUNCTION: SHH360 0x826f88e0
{
	TGMMesh* mesh = pAttachedTo->Mesh();
	if (mesh)
	{
		m_pMesh = mesh;
		TMatrix4 tmObject;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), m_nBoneIndex, tmObject);
		if (m_bBoneOrientation)
		{
			TMatrix4 tmRot(m_tmRotation);
			tmRot.rl.Set(m_vOffsetPos);
			tmObject = tmRot * tmObject;
		}
		else
		{
			TMatrix4 tmCharacter(pAttachedTo->Mtx_GetWorld());
			tmCharacter.rl = tmObject.rl;
			TMatrix4 tmRot(m_tmRotation);
			tmRot.rl.Set(m_vOffsetPos);
			tmObject = tmRot * tmCharacter;
		}

		if (!m_bPlaced)
		{
			UpdateLastPosition();
			m_bPlaced = true;
		}

		Mtx_SetWorld(tmObject, true);
	}
}





void IFXGroup::UpdateGroupPosition_Attachment(IObject* pAttachedTo) // FUNCTION: SHH 0x107b6780 // FUNCTION: SHH360 0x826f8b38
{
	if (pAttachedTo)
	{
		TMatrix4 tmAttachment;
		TGMAttachment* pAttach = Attachment();
		if (pAttach)
			tmAttachment = pAttach->GetWorld();
		else
			tmAttachment = pAttachedTo->Mtx_GetWorld();

		TMatrix4 tmRot(m_tmRotation);
		tmRot.rl.Set(m_vOffsetPos);
		tmAttachment = tmRot * tmAttachment;

		UpdateLastPosition();
		m_bPlaced = true;
		Mtx_SetWorld(tmAttachment, true);
	}
}

void IFXGroup::UpdateGroupPosition_Chunks() // FUNCTION: SHH 0x107b6900 // FUNCTION: SHH360 0x826f93c8
{
	if (m_dEmissionArray.IsEmpty())
	{
		SendEvent(TFXEvent(PEM_FINISH));
	}
}

void IFXGroup::UpdateGroupPosition() // FUNCTION: SHH 0x107b6950 // Attachment dispatch awaits verification with the cached mesh reset on a valid parent. // FUNCTION: SHH360 0x826f9420
{
	IObject* pAttachedTo = TGO::GetObject(m_nObjectID, false);
	if (!pAttachedTo)
	{
		return;
	}

	m_pMesh = 0;
	switch (m_aAttachmentType)
	{
	case EPT_Mesh:
		UpdateGroupPosition_Mesh(pAttachedTo, false);
		break;
	case EPT_MeshOrigin:
		UpdateGroupPosition_Mesh(pAttachedTo, true);
		break;
	case EPT_Bone:
		UpdateGroupPosition_Bone(pAttachedTo);
		break;
	case EPT_AttachmentPoint:
		UpdateGroupPosition_Attachment(pAttachedTo);
		break;
	case EPT_Chunks:
		UpdateGroupPosition_Chunks();
		break;
	}
}

void IFXGroup::SetAbsPosition(const TVector& pos) // FUNCTION: SHH 0x107b6a10 // FUNCTION: SHH360 0x826f8cb0
{
	UpdatePosition(pos);
}

void IFXGroup::SetAbsPosition(const TMatrix4& pos) // FUNCTION: SHH 0x107b6a30 // FUNCTION: SHH360 0x826f7b30
{
	UpdatePosition(pos);
}

bool IFXGroup::SetGroupTemplate(TResource<TFXGroupTemplate>& pGroup) // FUNCTION: SHH 0x107b6a50 // FUNCTION: SHH360 0x826f7ba0
{
	return m_GroupInstance.SetGroupTemplate(pGroup);
}

bool IFXGroup::RemoveInstance(int nIdx) // FUNCTION: SHH 0x107b6a70 // FUNCTION: SHH360 0x826f7ba8
{
	return m_GroupInstance.RemoveInstance(nIdx);
}

void IFXGroup::UpdateOffsets() // FUNCTION: SHH 0x107b6a90 // FUNCTION: SHH360 0x826f7bb0
{
	m_GroupInstance.UpdateOffsets();
}

TFXInstance* IFXGroup::GetInstance(int nIdx) // FUNCTION: SHH 0x107b6ab0 // FUNCTION: SHH360 0x826f7bb8
{
	return m_GroupInstance.GetInstance(nIdx);
}

void IFXGroup::SetProgrammableModulator(int nModIndex, float fValue) // FUNCTION: SHH 0x107b6ad0 // FUNCTION: SHH360 0x826f7bc0
{
	m_GroupInstance.SetProgrammableModulator(nModIndex, fValue);
}

void IFXGroup::SetTemplateScale(TFXEventMapper* pEventMapper, float fValue) // FUNCTION: SHH 0x107b6b00 // FUNCTION: SHH360 0x826f7bc8
{
	m_GroupInstance.SetTemplateScale(pEventMapper, fValue);
}

void IFXGroup::Scale(float fScale) // FUNCTION: SHH 0x107b6b30 // FUNCTION: SHH360 0x826f7bd0
{
	m_GroupInstance.Scale(fScale);
}

void IFXGroup::Attach_MeshToInstances(TGMMesh* pMeshInstance) // FUNCTION: SHH 0x107b6b60 // FUNCTION: SHH360 0x826f8cb8
{
	for (int i = 0, iMax = m_GroupInstance.GetInstanceCount(); i < iMax; ++i)
	{
		TFXInstance* pInstance = m_GroupInstance.GetInstance(i);
		if (pInstance && pInstance->GetType() == FXPARTICLE)
		{
			static_cast<TFXParticleInstance*>(pInstance)->SetMesh();
		}
	}
}

void IFXGroup::Attach_Mesh(int nObjectID, const TIDString& meshName, TGMMesh* pMesh, bool bSetAttachmentType) // FUNCTION: SHH 0x107b6be0 // FUNCTION: SHH360 0x826f8d28
{
	if (m_nObjectID == GetID())
	{
		Warning(WARNING_Programming, TString("Cannot attach a mesh (%s) to the group '%s' because this group already contains emitter mesh(s)!", meshName.ToCharPtr(), *m_GroupInstance.GetGroupName()));
		return;
	}

	TGMMesh* pMeshToAttach = 0;
	TGMMeshSpec* pMeshSpec = 0;
	IObject* pAttachedTo = TGO::GetObject(nObjectID, false);
	if (pMesh)
	{
		m_nObjectID = nObjectID;
		pMeshToAttach = pMesh;
		if (bSetAttachmentType)
			m_aAttachmentType = EPT_MeshOrigin;
	}
	else if (pAttachedTo->Mesh_Get(pMeshSpec, pMeshToAttach))
	{
		m_nObjectID = nObjectID;
	}

	if (pMeshToAttach)
		Attach_MeshToInstances(pMeshToAttach);
}

void IFXGroup::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x107b5630 // FUNCTION: SHH360 0x826f7a10
{
#ifndef _XBOX
	dList.Add(new TInstRenderDataSprite("Particle", 32.0f));
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_GroupInstance.GetGroupTemplate()->GetBoundingRadius());
		pSphere->m_nFilter = RENDER_BOUND;
		dList.Add(pSphere);
		TFileName meshName;
		TFXInstance* pInst = 0;
		for (int i = 0, iTotal = m_GroupInstance.GetInstanceCount(); i < iTotal; ++i)
		{
			pInst = m_GroupInstance.GetInstance(i);
			if (pInst)
			{
				switch (pInst->GetType())
				{
				case FXPARTICLE:
					dList.Add(new TInstRenderDataParticleSynth((TFXParticleInstance*)pInst));
					break;
				case FXMESH:
					{
						meshName.Clear();
						TFXEventMapper* pMap = m_GroupInstance.GetGroupTemplate()->GetEventMapper(i);
						if (pMap && pMap->m_aTemplateType == FXMESH && pMap->m_pTemplate.IsPtrValid())
						{
							TResource<TFXMeshTemplate> pMeshTemplate(pMap->m_pTemplate.m_pResBase);
							meshName = pMeshTemplate->m_strMeshFilename;
						}
						if (meshName.GetFile(REMOVE_EXT))
						{
							dList.Add(new TInstRenderDataMeshEffect(meshName.GetPath(), meshName.GetFile(REMOVE_EXT), (TFXMeshInstance*)pInst));
						}
					}
					break;
				}
			}
		}
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
#endif
}






























































































void IFXGroup::Attach_Bone(int nObjectID, short nBoneIndex, bool bBoneOrientation) // FUNCTION: SHH 0x107b6d70 // The bone-index assertion and attachment assignments await byte verification. // FUNCTION: SHH360 0x826f7bd8
{
	ASSERTMSG(nBoneIndex!=-1, TString("IFXGroup::AttachBone: bad bone index %d", nBoneIndex));
	m_nObjectID = nObjectID;
	m_aAttachmentType = EPT_Bone;
	m_nBoneIndex = nBoneIndex;
	m_bBoneOrientation = bBoneOrientation;
}

static IObject* g_pLastAttached;

TGMAttachment* IFXGroup::Attachment() const // FUNCTION: SHH 0x107b6e80 // FUNCTION: SHH360 0x826f7c88
{
	if (!m_attachmentObjectId)
		return 0;

	IObject* pObject = TGO::GetObject(m_attachmentObjectId, false);
	if (!pObject)
	{
		m_attachmentObjectId = 0;
		return 0;
	}

	if (pObject->Mesh() != m_pAttachmentSafetyMesh)
	{
		m_attachmentObjectId = 0;
		return 0;
	}

	g_pLastAttached = pObject;
	return m_pInternalAttachmentPtr;
}

void IFXGroup::Attach_Attachment(int nObjectID, const TIDString& strAttachmentName) // FUNCTION: SHH 0x107b6f10 // FUNCTION: SHH360 0x826f9528
{
	m_nObjectID = nObjectID;
	IObject* pObject = rtti_cast<IObject>(TGO::GetObject(nObjectID, false));
	if (pObject)
	{

		ASSERTMSG(!strAttachmentName.IsEmpty(), TString("Attempted to set attachment point when no attachment string was sent! - DAM"));
		m_pInternalAttachmentPtr = pObject->Attachment_Get(strAttachmentName, true);
		if (m_pInternalAttachmentPtr)
		{
			m_attachmentObjectId = pObject->id;
			m_pAttachmentSafetyMesh = pObject->Mesh();
			m_aAttachmentType = EPT_AttachmentPoint;
		}
	}
}

bool IFXGroup::Attach_Chunks(int nObjectID, const TArray<int>& dChunkArray) // FUNCTION: SHH 0x107b70a0 // FUNCTION: SHH360 0x826fa690
{
	if (m_nObjectID == GetID())
	{
		Warning(WARNING_Programming, TString("Cannot attach chunk meshes to the group '%s'!", *m_GroupInstance.GetGroupName()));
		return false;
	}
	else
	{
		IObject* pObj = TGO::GetObject(nObjectID, false);
		if (pObj)
			Mtx_SetWorld(pObj->Mtx_GetWorld(), true);
	}

	m_dChunkArray.Clear();
	m_dChunkArray = dChunkArray;
	m_dEmissionArray.SetLength(dChunkArray.Length(), 0);

	for (int i = 0, iTotal = m_GroupInstance.GetInstanceCount(); i < iTotal; ++i)
	{
		TFXInstance* pInstance = m_GroupInstance.GetInstance(i);
		if (pInstance && pInstance->GetType() == FXPARTICLE)
		{
			static_cast<TFXParticleInstance*>(pInstance)->Attach_Chunks(&m_dEmissionArray);
			m_aAttachmentType = EPT_Chunks;
		}
	}

	return true;
}

bool IFXGroup::Attach_StripBindings(int nObjectID, const char* pszStripName, const char* pszBindingName, const TGObjectBind& aBinding) // FUNCTION: SHH 0x107b7290 // FUNCTION: SHH360 0x826f9658
{
	bool bReturn = false;
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		for (int i = 0, iTotal = m_GroupInstance.GetGroupTemplate()->GetEventMapperCount(); i < iTotal; ++i)
		{
			TFXEventMapper* pMap = m_GroupInstance.GetGroupTemplate()->GetEventMapper(i);
			if (pMap->m_pTemplate.IsPtrValid() && pMap->m_pTemplate->GetType() == 3)
			{
				TResource<TFXStripTemplate> pStripTemplate(pMap->m_pTemplate.m_pResBase);
				if (pMap->IsEventLayerNamed(pszStripName))
				{
					int nBindingIndex;
					if (pStripTemplate->GetBindingIndex(nBindingIndex, pszBindingName))
					{
						if (i < m_GroupInstance.GetInstanceCount() && m_GroupInstance.GetInstance(i) && m_GroupInstance.GetInstance(i)->GetType() == 3)
						{
							TFXStripInstance* pStripInstance = (TFXStripInstance*)m_GroupInstance.GetInstance(i);
							(void)pStripInstance;
							break;
						}
					}
				}
			}
		}
	}
	return bReturn;
}

void IFXGroup::SetOffset(const TVector& vOffPos, const TVector& vOffRot) // FUNCTION: SHH 0x107b7450 // FUNCTION: SHH360 0x826f8e78
{
	TMatrix4 tmRotation;
	tmRotation.Identity();
	m_tmRotation.Identity();
	TQuat spinx(TAxisAngle(m_tmRotation.rx, vOffRot.x));
	TQuat spiny(TAxisAngle(m_tmRotation.ry, vOffRot.y));
	TQuat spinz(TAxisAngle(m_tmRotation.rz, vOffRot.z));
	spinx = spinx * spiny * spinz;
	spinx.MakeMatrix(tmRotation);
	m_tmRotation *= tmRotation;
	m_vOffsetPos = vOffPos;
}

void IFXGroup::SetOffset(const TMatrix4& tmOffset) // FUNCTION: SHH 0x107b76f0 // FUNCTION: SHH360 0x826f7d18
{
	m_tmRotation = tmOffset;
	m_vOffsetPos = tmOffset.rl;
	m_tmRotation.rl.Set(0.0f, 0.0f, 0.0f);
}

const TString IFXGroup::toString() // FUNCTION: SHH 0x107b7780 // FUNCTION: SHH360 0x826f97e0
{
	TString strDebug;
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		strDebug.Set("\nIFXGroup Name: %s\nMappers: %d; Instances: %d\n", m_GroupInstance.GetGroupTemplate()->GetName(), m_GroupInstance.GetGroupTemplate()->GetEventMapperCount(), m_GroupInstance.GetInstanceCount());
		for (int i = 0, iTotal = MathMin(m_GroupInstance.GetInstanceCount(), m_GroupInstance.GetGroupTemplate()->GetEventMapperCount()); i < iTotal; ++i)
		{
			TFXEventMapper* pMap = m_GroupInstance.GetGroupTemplate()->GetEventMapper(i);
			if (pMap)
			{
				TResource<TFXTemplate> pTestTemplate = TParticleSynthInterface::GetInterface()->Template_Lock(*pMap->GetTemplateName(), pMap->m_aTemplateType);
				pMap->m_pTemplate->SetName(*pMap->GetTemplateName());
				strDebug += TString("  [%d] Mapper = %s (%s); Instance = %x\n", i, *pMap->GetTemplateName(), pTestTemplate.IsPtrValid() ? "Success" : "FAILED", m_GroupInstance.GetInstance(i));
			}
		}
		IObject* pAttachedTo = TGO::GetObject(m_nObjectID, false);
		strDebug += TString("Parent Object: %s [0x%x]\nAttachment: ", pAttachedTo ? pAttachedTo->GetName() : "[No Parent]", pAttachedTo);
		switch (m_aAttachmentType)
		{
		case EPT_Default:
			strDebug += TString("[None]\n");
			break;
		case EPT_Mesh:
			strDebug += TString("Mesh\n");
			break;
		case EPT_MeshOrigin:
			strDebug += TString("MeshOrigin\n");
			break;
		case EPT_Bone:
			strDebug += TString("Bone ");
			if (ICharacter* pCharacter = rtti_cast<ICharacter>(pAttachedTo))
			{
				strDebug += TString("{%s}", *pCharacter->m_className);
			}
			break;
		case EPT_BoneToBone:
			strDebug += TString("Bone to Bone ");
			break;
		case EPT_AttachmentPoint:
			strDebug += TString("Attachment Point ");
			if (pAttachedTo && Attachment())
			{
				strDebug += TString("(%s)", Attachment()->GetName()); // R36: original passes TIDString by value to %s
			}
			break;
		case EPT_Chunks:
			strDebug += TString("Chunks");
			break;
		}
	}
	else
	{
		strDebug = "[No Group Template!]";
	}
	strDebug += TString("\n");
	return strDebug;
}

void IFXGroup::OnResourceReloaded() // FUNCTION: SHH 0x107b7e60 // FUNCTION: SHH360 0x826f7d78
{
	KillParticles();
	bool bSleep = false;
	m_GroupInstance.Clear();
	m_GroupInstance.Init(TGCoreInterface::GetGCoreInterface()->GetParticleCollisionDistanceScale(), bSleep);
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x107b8d20 ??_EIFXGroup@@UAEPAXI@Z // FUNCTION: SHH360 0x826fa420

TInstRenderDataMeshEffect::TInstRenderDataMeshEffect(const char* path, const char* name, TFXMeshInstance* mesh) // FUNCTION: SHH 0x107b8d60
	: TInstRenderDataMesh(path, name, false, 0), pFXMesh(mesh)
{
	bCanBeBuffered = false;
}

// FUNCTION: SHH 0x107b8f30 ??_GTInstRenderDataMeshEffect@@UAEPAXI@Z
// FUNCTION: SHH 0x107b8f70 ??C?$TResource@UTFXTemplate@@@@QAEPAUTFXTemplate@@XZ // FUNCTION: SHH360 0x826f7e10
// FUNCTION: SHH 0x107b90d0 ??C?$TResource@UTFXMeshTemplate@@@@QAEPAUTFXMeshTemplate@@XZ
// FUNCTION: SHH 0x107b9960 ?CreateInstance@?$TScriptDefTemplate@UIFXGroup@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826f7f28
// FUNCTION: SHH 0x107b9ae0 ?GetTypeInfo@?$TScriptDefTemplate@UIFXGroup@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826f9058
// FUNCTION: SHH 0x107b9b10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFXGroup@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826fa280
// FUNCTION: SHH 0x107b9cb0 ??_E?$TScriptDefTemplate@UIFXGroup@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826f8000

template TFXTemplate* TResource<TFXTemplate>::operator->();
template TFXMeshTemplate* TResource<TFXMeshTemplate>::operator->();

// FUNCTION: SHH360 0x826f7750 ??0TQuat@@QAA@ABUTAxisAngle@@@Z
// FUNCTION: SHH360 0x826f7780 ??0TBoundSphere@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x826f77a8 ?Mtx_GetLastWorld@IGroupEntity@@QAAAAUTMatrix4@@XZ
// FUNCTION: SHH360 0x826f77b0 ?GetMovementNorm@IGroupEntity@@QAAAAUTVector@@XZ
// FUNCTION: SHH360 0x826f77b8 ?IsPositionDirty@IGroupEntity@@QAA_NXZ
// FUNCTION: SHH360 0x826f77c0 ?GetTemplateName@TFXEventMapper@@QAAAAUTString@@XZ
// FUNCTION: SHH360 0x826f77c8 ?UseUIList@TFXGroupTemplate@@QAA_NXZ
// FUNCTION: SHH360 0x826f77d0 ?IsSphereEnabled@TFXGroupInstance@@QAA_NXZ
// FUNCTION: SHH360 0x826f77d8 ??1?$TScriptDefTemplate@UIFXGroup@@@@UAA@XZ
// FUNCTION: SHH360 0x826f7de8 ?IsPtrValid@?$TResource@UTFXTemplate@@@@QBA_NXZ
// FUNCTION: SHH360 0x826f7ee0 ??0?$TScriptDefTemplate@UIFXGroup@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826f8050 ?Length@?$TArray@PAUTFXInstance@@@@QBAHXZ
// FUNCTION: SHH360 0x826f80d0 ??$MathMin@HH@@YAHHH@Z
// FUNCTION: SHH360 0x826f80e0 ?Length@?$TArray@PAUTMatrix4@@@@QBAHXZ
// FUNCTION: SHH360 0x826f80e8 ?Begin@?$TArray@PAUTMatrix4@@@@QAAPAPAUTMatrix4@@XZ
// FUNCTION: SHH360 0x826f80f0 ?End@?$TArray@PAUTMatrix4@@@@QAAPAPAUTMatrix4@@XZ
// FUNCTION: SHH360 0x826f8108 ??$DestroyOpt@PAPAUTMatrix4@@@detail@opt@@YAXPAPAUTMatrix4@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826f8138 ??$UninitializedCopyOpt@PAPAUTMatrix4@@PAPAU1@@detail@opt@@YAXPAPAUTMatrix4@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826f8160 ??$MoveOpt@PAUTMatrix4@@@detail@opt@@YAXPAPAUTMatrix4@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826f81a8 ?GetInstanceCount@TFXGroupInstance@@QAAHXZ
// FUNCTION: SHH360 0x826f9090 ?IsEmpty@?$TArray@PAUTMatrix4@@@@QBA_NXZ
// FUNCTION: SHH360 0x826f90b0 ??$Destroy@PAPAUTMatrix4@@@opt@@YAXPAPAUTMatrix4@@0@Z
// FUNCTION: SHH360 0x826f90b8 ??$UninitializedCopy@PAPAUTMatrix4@@PAPAU1@@opt@@YAXPAPAUTMatrix4@@00@Z
// FUNCTION: SHH360 0x826f90e0 ??$Move@PAPAUTMatrix4@@PAPAU1@@opt@@YAXPAPAUTMatrix4@@00@Z

// FUNCTION: SHH360 0x83193270 static ??__E__s_IFXGroupScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df4e0 static ??__F__s_IFXGroupScriptDef@@YAXXZ
