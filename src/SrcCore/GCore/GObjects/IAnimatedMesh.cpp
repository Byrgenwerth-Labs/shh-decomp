// cwd-x360: SrcCore\GCore
// include-x360: ..\..
// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "IAnimatedMesh.h"
#include "InstanceManager.h"
#include "../../GMesh/GMAnimMesh.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "StdMathBound.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "GPhysicsInterface.h"
#include "../THavokRagdollManager.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "GO.h"
#include "GWatchState.h"
#include "IMessenger.h"
#include "IPickup.h"
#include "ICharacter.h"
#include "../../../Slayer/Standard/StdTime.h"
// flags-x360: /D RND_EXTERNAL
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
INSTANCE_IMPLEMENT(IAnimatedMesh, IMesh) // FUNCTION: SHH 0x1034b550 // FUNCTION: SHH 0x1034b560 // FUNCTION: SHH 0x1034b570 // FUNCTION: SHH 0x1034b580 // FUNCTION: SHH 0x1034b590 // FUNCTION: SHH360 0x8240b4d0 // FUNCTION: SHH360 0x8240b4e0 // FUNCTION: SHH360 0x8240b4f0 // FUNCTION: SHH360 0x8240b4f8 // FUNCTION: SHH360 0x8240b508

TArray<TString> IAnimatedMesh::m_dSequenceList; // GLOBAL: SHH 0x11a950fc











IAnimatedMesh::IAnimatedMesh() // FUNCTION: SHH 0x1034b5d0 // FUNCTION: SHH360 0x824101d0
	: m_bTickSkelWhenOutOfFrustrum(true)
	, m_bTickSkelWhenOutOfDistance(true)
	, m_fAnimationLimitDistance(1e19f)
	, m_bForceCollisionToUpdate(false)
{
	mesh.m_file.SetPath("");
	managerFlags |= 0x800080;
	m_fTickDuringStreamedCinematic = true;
	m_myClass = PHYSICS_CLASS_KEYFRAMED;
	m_dSequenceList.Add("None");
	m_dSequenceList.Add("[Advance on trigger]");
}





IAnimatedMesh::~IAnimatedMesh() // FUNCTION: SHH 0x1034b710 // FUNCTION: SHH360 0x8240dac0
{
}


void IAnimatedMesh::RefreshSequenceList() // FUNCTION: SHH 0x1034b7a0 // FUNCTION: SHH360 0x82410f50
{
	m_dSequenceList.Clear();
	m_dSequenceList.Add("None");
	m_dSequenceList.Add("[Advance on trigger]");

	m_SequenceManager.GetSequenceNames(m_dSequenceList);
}


void IAnimatedMesh::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1034b850
{
	IMesh::SlayEd_QueryDrawInfo(dList);
	RefreshSequenceList();
}





void IAnimatedMesh::Prop_Serialize() // FUNCTION: SHH 0x1034b880 // FUNCTION: SHH360 0x82411520
{
	IMesh::Prop_Serialize();
	TScriptDef* pDef = GetScriptDef();
	TProperty* pProperty = NULL;

	pProperty = pDef->Prop_AddGrpList_("Hit Reactions", m_dHitReactions, 256, 0, __FILE__, __LINE__);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("List of hit reactions.");

	pProperty = pDef->Prop_AddGrp_("Sequence Manager", m_SequenceManager, 0, __FILE__, __LINE__);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("Specify sequences and the order they will play here.");

	pProperty = pDef->Prop_AddBool("Tick outside frustrum", m_bTickSkelWhenOutOfFrustrum, 0);
	pProperty->SetHelpText("Does this animated mesh tick the havok skeleton when outside the camera frustrum.");

	pProperty = pDef->Prop_AddBool("Tick outside distance", m_bTickSkelWhenOutOfDistance, 0);
	pProperty->SetHelpText("Does this animated mesh tick the havok skeleton when beyond a distance from the camera.");

	pProperty = pDef->Prop_AddFlt("Tick Distance", m_fAnimationLimitDistance, 0, 0.0f, 1e19f);
	pProperty->SetHelpText("distance from the camera beyond which this object stops ticking the havok skeleton.");

	pProperty = pDef->Prop_AddBool("Needs Ragdoll Physics", m_bForceCollisionToUpdate, 0);
	pProperty->SetHelpText("if this is set to true then the physics will update with the animation");
}





bool IAnimatedMesh::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x1034ba80 // FUNCTION: SHH360 0x8240cf90
{
	IObject::SerializePersistentData(aArchive);

	m_SequenceManager.SerializePersistentData(aArchive);

	return aArchive.errorMessage == 0;
}





void IAnimatedMesh::PreCache() // FUNCTION: SHH 0x1034bac0 // FUNCTION: SHH360 0x8240cfe0
{
	IMesh::PreCache();

	m_SequenceManager.PreCache();
}





bool IAnimatedMesh::Init() // FUNCTION: SHH 0x1034baf0 // FUNCTION: SHH360 0x8240f0f8
{
	Mem_PushCategory("AnimatedMesh", MEMORYGROUP_ENVIRONMENT_ART);

	if (!IMesh::Init())
	{
		Mem_PopCategory("AnimatedMesh");
		return false;
	}

	if (m_pMesh)
	{
		m_SequenceManager.Init(this, m_pMesh);

		if (m_pMesh->m_pModel.IsResourceValid())
			m_pMesh->m_pModel->VisualHint_SetDisableBlendShapeFade(true);
	}









	Mem_PopCategory("AnimatedMesh");

	return true;
}






void IAnimatedMesh::InitInLevel() // FUNCTION: SHH 0x1034bbc0 // FUNCTION: SHH360 0x8240b538
{
	IObject::InitInLevel();


#ifdef _XBOX
	m_fAnimationLimitDistance *= m_fAnimationLimitDistance;
#else
	m_fAnimationLimitDistance = (float)((double)m_fAnimationLimitDistance * (double)m_fAnimationLimitDistance);
#endif
}


float IAnimatedMesh::GetRadius() // FUNCTION: SHH 0x1034bc00 // STUB: SHH360 0x8240c070
{
	TBoundBox bound;
	Phys_GetAABB(bound);

	return bound.GetRadius();
}






void IAnimatedMesh::PostLoadMesh() // FUNCTION: SHH 0x1034bc50 // FUNCTION: SHH360 0x8240b570
{
	IMesh::PostLoadMesh();
}







void IAnimatedMesh::InitBounds() // FUNCTION: SHH 0x1034bc70 // FUNCTION: SHH360 0x8240b578
{
	if (m_pMesh->GetRagdollMgr() && m_pMesh->GetRagdollMgr()->HasRagdoll())
	{
		physics::InitPhysics(this);
		physics::sim::SetupRagdoll(this);
	}
	else
		IMesh::InitBounds();
}






void IAnimatedMesh::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1034bd00 // FUNCTION: SHH360 0x8240f1b0
{
	m_SequenceManager.Tick(params.elapsed);

	bool bOutsideFrustrum = false;
	if (!m_bTickSkelWhenOutOfFrustrum)
		bOutsideFrustrum = !TGO::InViewFrustum(Mtx_GetPosition(), GetRadius());

	bool bOutsideDistance = false;
	if (!m_bTickSkelWhenOutOfDistance)
		bOutsideDistance = (TGO::GetCamera()->Mtx_GetPosition() - Mtx_GetPosition()).LengthSquared() > m_fAnimationLimitDistance;

	TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
	if (pAnimMesh)
	{
		if (bOutsideDistance || bOutsideFrustrum)
			pAnimMesh->SetSkeletalUpdateSkip(true);
		else
			pAnimMesh->SetSkeletalUpdateSkip(false);
	}

	TQuat qRotation;
	TVector vTranslation;
	m_pMesh->ComputeAccumulatedMatrixDelta(qRotation, vTranslation, Mtx_GetWorld(), params.elapsed);
	vTranslation *= Render_GetScale();

	TMatrix4 m4Delta;
	qRotation.MakeMatrix(m4Delta);
	m4Delta.rl.Set(vTranslation);

	Mtx_SetWorld(m4Delta * Mtx_GetWorld(), true);


	IMesh::Tick(params);
}



void IAnimatedMesh::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1034bff0 // FUNCTION: SHH360 0x8240c6a0
{
	TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
	if (pAnimMesh)
		pAnimMesh->SetDirty();
	IMesh::Mtx_SetWorld(input, bUpdateRigidBodies);
}





void IAnimatedMesh::Trigger() // FUNCTION: SHH 0x1034c040 // FUNCTION: SHH360 0x8240dba8
{
	m_SequenceManager.StartAnimation();
}






void IAnimatedMesh::UnTrigger() // FUNCTION: SHH 0x1034c060 // FUNCTION: SHH360 0x8240c110
{
	m_SequenceManager.StopAnimation();
}






void IAnimatedMesh::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) // FUNCTION: SHH 0x1034c080 // FUNCTION: SHH360 0x8240b618
{
	IMesh::GetAsTarget(aProspect, pTriggerer, aTransform);
}       







TGameFacialAnimation* IAnimatedMesh::GetFA() // FUNCTION: SHH 0x1034c0b0 // FUNCTION: SHH360 0x8240c718
{
	if (m_pMesh)
	{
		TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
		if (pAnimMesh)
		{
			return &pAnimMesh->m_facialAnimation;
		}
	}

	return 0;
}





bool IAnimatedMesh::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1034c0f0 // FUNCTION: SHH360 0x824102d0
{
	IMesh::GetDebugWatchInfo(dList, mode, worldOrigin);



	if (m_SequenceManager.m_dSequences.Length())
	{
		const TMesh_Sequence& Seq = m_SequenceManager.GetCurrentSequence();
		for (int i = 0, Count = m_pMesh->GetNumAnimations(); i < Count; ++i)
		{
			TResource<HavokAnimationAPI::THavokAnimData> hAnim = m_pMesh->GetAnimation(i);
			dList.Add(TWatchText(TString("Animation: %s, [%.2f, %.2f], Speed %.2f",
				TAnimationAPI::Anim_GetName(hAnim),
				m_pMesh->GetAnimationTime(i) * TTickTime::m_tps,
				TAnimationAPI::Anim_GetLength(hAnim) * TTickTime::m_tps,
				Seq.m_Speed),
				TColor(255, 255, 255, 0)));
		}
	}
	else
	{
		dList.Add(TWatchText(TString("No anims in sequence manager"), TColor(255, 255, 255, 0)));
	}



	return true;
}





void IAnimatedMesh::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x1034c340 // FUNCTION: SHH360 0x8240dbf8
{
	static TIDString Message_StartAnimation = TIDStringLiteral("StartAnimation");
	if (Message_StartAnimation == pMessage->m_tag)
	{
		m_SequenceManager.StartAnimation();
	}
	else
	{
		static TIDString Message_StopAnimation = TIDStringLiteral("StopAnimation");
		if (Message_StopAnimation == pMessage->m_tag)
		{
			m_SequenceManager.StopAnimation();
		}
	}
}






void IAnimatedMesh::QueryMessages(TArray<TString>& dMessageList) // FUNCTION: SHH 0x1034c530 // FUNCTION: SHH360 0x824104e0
{
	dMessageList.Add("StartAnimation");
	dMessageList.Add("StopAnimation");
}


void IAnimatedMesh::PlaySequence(const TString& sequenceName) // FUNCTION: SHH 0x1034c5c0 // FUNCTION: SHH360 0x8240dd78
{
	for (int i = 0, listLength = m_SequenceManager.m_dSequences.Length(); i < listLength; ++i)
	{
		if (sequenceName == m_SequenceManager.m_dSequences[i].m_SequenceName)
		{
			m_SequenceManager.Trans(m_SequenceManager.m_dSequences[i].m_SequenceName, 0, 0, 0.0f, false);
		}
	}
}





void IAnimatedMesh::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1034c690 // FUNCTION: SHH360 0x8240f390
{
	IMesh::Event_TakeDamage(params);


	if (params.m_healthAfter->isDead == true)
		return;

	for (int i = 0, listLength = m_dHitReactions.Length(); i < listLength; ++i)
	{
		if (m_dHitReactions[i].m_ObjectName == params.m_pAttacker->GetName())
		{
			if (m_dHitReactions[i].m_CharacterSequence.Length())
			{
				IPickup* pPickup = rtti_cast<IPickup>(params.m_pAttacker);
				if (pPickup)
				{
					ICharacter* pCharacter = rtti_cast<ICharacter>(pPickup->Owner());
					if (pCharacter)
					{
						if (!pCharacter->IsInSequence(TIDString(m_dHitReactions[i].m_CharacterSequence)))
							continue;
					}
				}
			}

			PlaySequence(m_dHitReactions[i].m_SequenceName);

			if (m_dHitReactions[i].m_bRemoveWhenPlayed == true)
			{
				m_dHitReactions.Remove(i);
			}

			break;
		}
	}
}


void IAnimatedMesh::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x1034c890 // FUNCTION: SHH360 0x8240b620
{
}


void IAnimatedMesh::Event_CineStart(IStreamedCinematicManager* pStrmCinMgr) // FUNCTION: SHH 0x1034c8a0 // FUNCTION: SHH360 0x8240deb8
{
	RemoveHighlight();
	IMesh::Event_CineStart(pStrmCinMgr);
}


void IAnimatedMesh::Event_CineEnd() // FUNCTION: SHH 0x1034c8d0 // FUNCTION: SHH360 0x8240b628
{
	IMesh::Event_CineEnd();
}



void IAnimatedMesh::RemoveHighlight() // FUNCTION: SHH 0x1034c8f0 // FUNCTION: SHH360 0x8240d018
{
	unsigned short meshIDX = 0xFFFF;


	if (!Mesh() || Mesh()->m_pModel == NULL || !Mesh()->m_pModel.IsResourceValid())
		return;

	Mesh()->m_pModel->GetMesh(TIDStringLiteral("Glow"), meshIDX);

	if (meshIDX != 0xFFFF)
	{
		TRndRenderable* pMesh = NULL;

		pMesh = Mesh()->m_pModel->GetMesh(meshIDX);

		if (pMesh)
		{
			pMesh->SetGhostingStateFlag();
		}
	}
}




TMesh_Sequence::TMesh_Sequence() : m_Tween(3), m_Skip(0), m_LoopAmount(1), m_LoopCounter(0), m_AnimationIndex(-1), m_AnimationTime(0.0f), m_AnimationLength(0.0f), m_Speed(1.0f), m_pManager(NULL), m_pTriggerOnStart(NULL), m_pTriggerOnLoop(NULL), m_pTriggerOnStartOnce(NULL), m_pTriggerOnLoopOnce(NULL), m_RandomStartFrame(false) // FUNCTION: SHH 0x1034ca60 // FUNCTION: SHH360 0x8240c130
{
}




void TMesh_Sequence::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034cb90 // FUNCTION: SHH360 0x82410550
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddRes("Animation", "animation\\", "animation\\", ".hka", m_AnimationName, 0);
	pProp->nSlayEdPropType = 2;

	pProp = pScriptDef->Prop_AddStr("SequenceName", m_SequenceName, 0);
	pProp->SetHelpText("The name of the sequence for lookup purposes.");

	pProp = pScriptDef->Prop_AddDynDrpStr("Next Sequence Name", m_NextSequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("The name of the next sequence to play after this one.");

	pScriptDef->Prop_AddInt("Tween", m_Tween, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddInt("Skip", m_Skip, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("Speed", m_Speed, 0, -1.0e38f, 1.0e38f);

	pProp = pScriptDef->Prop_AddInt("Loop Amount", m_LoopAmount, 0, INT_MIN, INT_MAX);
	pProp->SetHelpText("The number of times the animation will loop. 0 means infinite.");

	pProp = pScriptDef->Prop_AddBool("Random Start Frame", m_RandomStartFrame, 0);
	pProp->SetHelpText("When TRUE a random start frame is chosen between the first and last frame of the animation.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Start", m_pTriggerOnStart, 0);

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Loop", m_pTriggerOnLoop, 0);
	pProp->SetHelpText("This trigger is sent each time the sequence loops or ends.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Start Once", m_pTriggerOnStartOnce, 0);

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Loop Once", m_pTriggerOnLoopOnce, 0);
	pProp->SetHelpText("This trigger is sent when the sequence loops or ends. It is sent only once.");
}





void TMesh_Sequence::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x1034cdc0 // FUNCTION: SHH360 0x8240b630
{
	archive << m_AnimationTime;
}





void TMesh_Sequence::OnStart() // FUNCTION: SHH 0x1034cdf0 // FUNCTION: SHH360 0x8240c758
{
	if (m_pTriggerOnStart)
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnStart, false);

	if (m_pTriggerOnStartOnce)
	{
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnStartOnce, false);
		m_pTriggerOnStartOnce = NULL;
	}
}




void TMesh_Sequence::OnLoop() // FUNCTION: SHH 0x1034ced0 // FUNCTION: SHH360 0x8240c800
{
	if (m_pTriggerOnLoop)
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnLoop, false);

	if (m_pTriggerOnLoopOnce)
	{
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnLoopOnce, false);
		m_pTriggerOnLoopOnce = NULL;
	}
}




void TMesh_Sequence::PreCache() // FUNCTION: SHH 0x1034cfb0 // FUNCTION: SHH360 0x8240b650
{
	IEngine()->Res()->PreCache(m_AnimationName, RESOURCETYPE_SKELETON_ANIM, 0);
}




void TMesh_Sequence::Init(TMesh_SequenceManager* pManager) // FUNCTION: SHH 0x1034d020 // FUNCTION: SHH360 0x8240c8a8
{
	IEngine()->Res()->GetResource(m_AnimationHandle, m_AnimationName, RESOURCETYPE_SKELETON_ANIM);
	IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, NULL);

	if (m_AnimationHandle.IsPtrValid())
		Warning(WARNING_LevelDesign, TString("Missing animation %s for Mesh Sequence %s", *m_AnimationName, *m_SequenceName));


	m_AnimationLength = TAnimationAPI::Anim_GetLength(m_AnimationHandle);
	m_pManager = pManager;
}
















TMesh_SequenceManager::TMesh_SequenceManager() : m_pOwner(0), m_pMesh(0), m_CurrentSequenceIndex(0), m_IsAnimating(false), m_StartAnimating(true) // FUNCTION: SHH 0x1034d240 // FUNCTION: SHH360 0x8240df00
{
}





void TMesh_SequenceManager::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034d2c0 // FUNCTION: SHH360 0x824113d8
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddBool("Start Animating", m_StartAnimating, 0);
	pProp->SetHelpText("If TRUE, the animation starts after load.");

	pProp = pScriptDef->Prop_AddDynDrpStr("First Sequence Name", m_FirstSequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("Used if 'Start Animating' is set to true.  The name of the first sequence to play.");

	pProp = pScriptDef->Prop_AddGrpList_("Sequences", m_dSequences, 0x100, 0, __FILE__, __LINE__);
	pProp->SetHelpText("List of sequences.");
}




void TMesh_SequenceManager::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x1034d380 // FUNCTION: SHH360 0x8240c9f0
{
	archive << m_CurrentSequenceIndex;
	archive << m_FirstSequenceName;
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		m_dSequences[i].SerializePersistentData(archive);
	}
}






void TMesh_SequenceManager::PreCache() // FUNCTION: SHH 0x1034d400 // FUNCTION: SHH360 0x8240cad8
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		m_dSequences[i].PreCache();
	}
}



void TMesh_SequenceManager::Init(IAnimatedMesh* pOwner, TGMMesh* pMesh) // FUNCTION: SHH 0x1034d450 // FUNCTION: SHH360 0x8240df70
{
	ASSERT(pOwner && pMesh);

	m_pOwner = pOwner;
	m_pMesh = pMesh;

	TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
	if (pAnimMesh)
	{
		pAnimMesh->RegisterBoneGroup(0x12, "mouth_blendshapes");
	}

	for (int i = 0, listLength = m_dSequences.Length(); i < listLength; ++i)
	{
		m_dSequences[i].Init(this);
	}

	if (m_CurrentSequenceIndex)
	{
		InitStartingPosition();
	}

	if (m_StartAnimating)
	{
		StartAnimation();
	}
}


void TMesh_SequenceManager::InitStartingPosition() // FUNCTION: SHH 0x1034d530 // FUNCTION: SHH360 0x8240cbb0
{
	TMesh_Sequence& LastSequence = m_dSequences[m_CurrentSequenceIndex - 1];

	if (LastSequence.m_NextSequenceName == TString("[Advance on trigger]"))
	{
		if (m_pMesh)
		{
			m_pMesh->TweenToAnimation(0, LastSequence.m_AnimationHandle, 1.0f, 0.0f, LastSequence.m_AnimationLength, LastSequence.m_AnimationLength, true, 1.0f);

			m_pOwner->SetManagerFlags(m_pOwner->managerFlags | MANAGERFLAG_UNK8);
		}
	}
}







void TMesh_SequenceManager::Tick(float elapsed) // FUNCTION: SHH 0x1034d620 // FUNCTION: SHH360 0x8240e118
{
	if (!m_IsAnimating)
		return;

	TMesh_Sequence& CurrentSequence = m_dSequences[m_CurrentSequenceIndex];

	float NextTime = CurrentSequence.m_AnimationTime + elapsed * CurrentSequence.m_Speed;

	const float& AnimLength = CurrentSequence.m_AnimationLength;

	if (NextTime >= AnimLength)
	{
		CurrentSequence.OnLoop();


		if (CurrentSequence.m_LoopAmount != 0)
		{
			CurrentSequence.m_LoopCounter--;

			if (CurrentSequence.m_LoopCounter <= 0)
			{
				if (CurrentSequence.m_NextSequenceName != TString("None"))
				{
					if (CurrentSequence.m_NextSequenceName == TString("[Advance on trigger]"))
					{
						m_CurrentSequenceIndex++;
						m_FirstSequenceName = m_dSequences[m_CurrentSequenceIndex].m_SequenceName;
						StopAnimation();
						return;
					}
					Trans(CurrentSequence.m_NextSequenceName, 0, 0, 0.0f, false);
				}
				return;
			}
		}

		while (NextTime >= AnimLength)
			NextTime -= AnimLength;
	}

	CurrentSequence.m_AnimationTime = NextTime;

	float TweenWeight = 1.0f;
	if (CurrentSequence.m_AnimationTween > 0.0f)
	{
		CurrentSequence.m_AnimationTween -= elapsed;
		TweenWeight = MClamp(1.0f - (CurrentSequence.m_AnimationTween / ((float)CurrentSequence.m_Tween * TTickTime::m_tickTime)), 0.0f, 1.0f);
	}

	if (m_pMesh)
		m_pMesh->UpdateSlotAnimTime(0, NextTime * (float)TTickTime::m_tps, TweenWeight != 1.0f, TweenWeight, elapsed);
}







void TMesh_SequenceManager::Trans(const TString& sequenceName, int tween, int skip, float tweenAnimSpeed, bool allowTransToSelf) // FUNCTION: SHH 0x1034d980 // FUNCTION: SHH360 0x8240d268
{
	int sequenceIndex = GetIndexOfSequence(sequenceName);

	if (sequenceIndex == -1)
	{
		StopAnimation();
		return;
	}

	m_CurrentSequenceIndex = sequenceIndex;

	TMesh_Sequence& Sequence = m_dSequences[sequenceIndex];

	m_IsAnimating = true;

	m_pOwner->SetManagerFlags(m_pOwner->managerFlags | MANAGERFLAG_UNK8);

	Sequence.m_LoopCounter = Sequence.m_LoopAmount;
	Sequence.m_AnimationTime = 0.0f;
	Sequence.m_AnimationTween = (float)Sequence.m_Tween * TTickTime::m_tickTime;

	float StartFrame = (float)Sequence.m_Skip;
	if (Sequence.m_RandomStartFrame)
		StartFrame = TGO::Rand(1.0f) * Sequence.m_AnimationLength * TTickTime::m_tickTime;

	Sequence.OnStart();

	int Slot = 0;

	bool IsLooping = (Sequence.m_LoopAmount == 0 || Sequence.m_LoopAmount > 1);

	if (m_pMesh)
		m_pMesh->TweenToAnimation(Slot, Sequence.m_AnimationHandle, (float)Sequence.m_Tween, StartFrame, 0.0f, Sequence.m_AnimationLength, IsLooping, Sequence.m_Speed);
}






void TMesh_SequenceManager::StartAnimation() // FUNCTION: SHH 0x1034db00 // FUNCTION: SHH360 0x8240d3e8
{
	if (m_IsAnimating)
		return;
	if (m_dSequences.IsEmpty())
		return;
	Trans(m_FirstSequenceName, 0, 0, 0.0f, false);
}







void TMesh_SequenceManager::StopAnimation() // FUNCTION: SHH 0x1034db50 // FUNCTION: SHH360 0x8240b6a0
{
	m_IsAnimating = false;
	m_pOwner->SetManagerFlags(m_pOwner->managerFlags & ~8);
}


void TMesh_SequenceManager::GetSequenceNames(TArray<TString>& dSequenceNameList) // FUNCTION: SHH 0x1034db80 // FUNCTION: SHH360 0x82410740
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		dSequenceNameList.Add(m_dSequences[i].m_SequenceName);
	}
}





int TMesh_SequenceManager::GetIndexOfSequence(const TString& sequenceName) // FUNCTION: SHH 0x1034dbd0 // FUNCTION: SHH360 0x8240cc70
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		if (sequenceName == m_dSequences[i].m_SequenceName)
			return i;
	}
	return -1;
}










TMesh_HitReaction::TMesh_HitReaction() // FUNCTION: SHH 0x1034dc70 // FUNCTION: SHH360 0x8240b6c0
{
	m_bRemoveWhenPlayed = false;
}

void TMesh_HitReaction::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034dce0 // FUNCTION: SHH360 0x8240b708
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddStr("Object Name", m_ObjectName, 0);
	pProp->SetHelpText("The name of the object hitting the mesh.");

	pProp = pScriptDef->Prop_AddDynDrpStr("Sequence Name", m_SequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("The name of the sequence to play when this reaction occurs.");

	pProp = pScriptDef->Prop_AddStr("Character Sequence Name", m_CharacterSequence, 0);
	pProp->SetHelpText("The name of the sequence the character needs to be in.");

	pProp = pScriptDef->Prop_AddBool("Remove When Played", m_bRemoveWhenPlayed, 0);
	pProp->SetHelpText("Should this reaction be removed from the list when played once.");
}

// FUNCTION: SHH 0x1034e7d0 ?GetTypeInfo@IAnimatedMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8240db38
// FUNCTION: SHH 0x1034e800 ?GetParentTypeInfo@IAnimatedMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8240db70
// FUNCTION: SHH 0x1034e830 ?GetTypeName@IAnimatedMesh@@UAEPBDXZ // FUNCTION: SHH360 0x8240db20
// FUNCTION: SHH 0x1034e850 ?IsEditorType@IAnimatedMesh@@UBE_NXZ // FUNCTION: SHH360 0x8240db30
// FUNCTION: SHH 0x1034e860 ??_EIAnimatedMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x8240f090
// FUNCTION: SHH 0x1034e8a0 ??1TMesh_SequenceManager@@QAE@XZ // FUNCTION: SHH360 0x8240da88

// FUNCTION: SHH 0x1034e910 ??0?$TArray@UTMesh_Sequence@@@@QAE@XZ // FUNCTION: SHH360 0x8240b960
// FUNCTION: SHH 0x1034e990 ??1?$TArray@UTMesh_Sequence@@@@UAE@XZ // FUNCTION: SHH360 0x8240d438
// FUNCTION: SHH 0x1034eab0 ?OnHeapSwitch@?$TArray@UTMesh_Sequence@@@@UAEXXZ // FUNCTION: SHH360 0x8240b9b8
// FUNCTION: SHH 0x1034eaf0 ?OnHeapReset@?$TArray@UTMesh_Sequence@@@@UAEXXZ // FUNCTION: SHH360 0x8240d4d8
// FUNCTION: SHH 0x1034ebe0 ??0?$TArray@UTMesh_HitReaction@@@@QAE@XZ // FUNCTION: SHH360 0x8240b9e0
// FUNCTION: SHH 0x1034ec60 ??1?$TArray@UTMesh_HitReaction@@@@UAE@XZ // FUNCTION: SHH360 0x8240d568
// FUNCTION: SHH 0x1034ed80 ?OnHeapSwitch@?$TArray@UTMesh_HitReaction@@@@UAEXXZ // FUNCTION: SHH360 0x8240ba38
// FUNCTION: SHH 0x1034edc0 ?OnHeapReset@?$TArray@UTMesh_HitReaction@@@@UAEXXZ // FUNCTION: SHH360 0x8240d608
// FUNCTION: SHH 0x1034eeb0 ?Remove@?$TArray@UTMesh_HitReaction@@@@QAE_NH@Z // FUNCTION: SHH360 0x8240e370
// FUNCTION: SHH 0x1034ef90 ??_E?$TArray@UTMesh_Sequence@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8240d698
// FUNCTION: SHH 0x1034efd0 ??_E?$TArray@UTMesh_HitReaction@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8240d6e8
// FUNCTION: SHH 0x1034f010 ?At@?$TArray@UTMesh_Sequence@@@@QAEAAUTMesh_Sequence@@H@Z // FUNCTION: SHH360 0x8240ba80
// FUNCTION: SHH 0x1034f100 ?At@?$TArray@UTMesh_Sequence@@@@QBEABUTMesh_Sequence@@H@Z // FUNCTION: SHH360 0x8240bb08
// FUNCTION: SHH 0x1034f1f0 ?At@?$TArray@UTMesh_HitReaction@@@@QAEAAUTMesh_HitReaction@@H@Z // FUNCTION: SHH360 0x8240bbb0
// FUNCTION: SHH 0x1034f2e0 ?Erase@?$TArray@UTMesh_HitReaction@@@@QAEXPAUTMesh_HitReaction@@0@Z // FUNCTION: SHH360 0x8240d738
// FUNCTION: SHH 0x103517e0 ?Remove@?$TArray@UTMesh_Sequence@@@@QAE_NH@Z // FUNCTION: SHH360 0x8240d820
// FUNCTION: SHH 0x10351850 ?SetLength@?$TArray@UTMesh_HitReaction@@@@QAEXHABUTMesh_HitReaction@@@Z // FUNCTION: SHH360 0x8240ff58
// FUNCTION: SHH 0x10351990 ?Add@?$TArray@UTMesh_HitReaction@@@@QAEHABUTMesh_HitReaction@@@Z // FUNCTION: SHH360 0x82410028
// FUNCTION: SHH 0x10351fd0 ?Erase@?$TArray@UTMesh_Sequence@@@@QAEXPAUTMesh_Sequence@@0@Z // FUNCTION: SHH360 0x8240cda8
// FUNCTION: SHH 0x103520f0 ?Expand@?$TArray@UTMesh_Sequence@@@@AAEXH@Z // FUNCTION: SHH360 0x82410128
// FUNCTION: SHH 0x10352210 ?Expand@?$TArray@UTMesh_HitReaction@@@@AAEXH@Z // FUNCTION: SHH360 0x8240eed0
// FUNCTION: SHH 0x103522b0 ?MoveToNewBuffer@?$TArray@UTMesh_HitReaction@@@@AAEXXZ // FUNCTION: SHH360 0x8240d880
// FUNCTION: SHH 0x10352330 ?SetAllocLength@?$TArray@UTMesh_Sequence@@@@QAEXH@Z // FUNCTION: SHH360 0x8240ef78
// FUNCTION: SHH 0x10352490 ?Allocate@?$TArray@UTMesh_Sequence@@@@CAPAUTMesh_Sequence@@H@Z // FUNCTION: SHH360 0x8240bf78
// FUNCTION: SHH 0x103525a0 ?SetAllocLength@?$TArray@UTMesh_HitReaction@@@@QAEXH@Z // FUNCTION: SHH360 0x8240d960
// FUNCTION: SHH 0x10352700 ?Allocate@?$TArray@UTMesh_HitReaction@@@@CAPAUTMesh_HitReaction@@H@Z // FUNCTION: SHH360 0x8240bfa0
// FUNCTION: SHH 0x103529b0 ?CreateInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8240b838
// FUNCTION: SHH 0x10352b30 ?GetTypeInfo@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8240c1d0
// FUNCTION: SHH 0x10352b60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824107f8

template TArray<TMesh_Sequence>::TArray();
template TArray<TMesh_Sequence>::~TArray();
template void TArray<TMesh_Sequence>::OnHeapSwitch();
template void TArray<TMesh_Sequence>::OnHeapReset();
template TArray<TMesh_HitReaction>::TArray();
template TArray<TMesh_HitReaction>::~TArray();
template void TArray<TMesh_HitReaction>::OnHeapSwitch();
template void TArray<TMesh_HitReaction>::OnHeapReset();
template bool TArray<TMesh_HitReaction>::Remove(int);
template TMesh_Sequence& TArray<TMesh_Sequence>::At(int);
template TMesh_Sequence const& TArray<TMesh_Sequence>::At(int)const ;
template TMesh_HitReaction& TArray<TMesh_HitReaction>::At(int);
template void TArray<TMesh_HitReaction>::Erase(TMesh_HitReaction*, TMesh_HitReaction*);
template bool TArray<TMesh_Sequence>::Remove(int);
template void TArray<TMesh_HitReaction>::SetLength(int, TMesh_HitReaction const&);
template int TArray<TMesh_HitReaction>::Add(TMesh_HitReaction const&);
template void TArray<TMesh_Sequence>::Erase(TMesh_Sequence*, TMesh_Sequence*);
template void TArray<TMesh_Sequence>::Expand(int);
template void TArray<TMesh_HitReaction>::Expand(int);
template void TArray<TMesh_HitReaction>::MoveToNewBuffer();
template void TArray<TMesh_Sequence>::SetAllocLength(int);
template TMesh_Sequence* TArray<TMesh_Sequence>::Allocate(int);
template void TArray<TMesh_HitReaction>::SetAllocLength(int);
template TMesh_HitReaction* TArray<TMesh_HitReaction>::Allocate(int);
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IAnimatedMesh>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateDefaultInstance();

// FUNCTION: SHH 0x1034fae0 ??1?$TProperty_GroupList@UTMesh_HitReaction@@@@UAE@XZ // FUNCTION: SHH360 0x8240f588
template TProperty_GroupList<TMesh_HitReaction>::~TProperty_GroupList();
// FUNCTION: SHH 0x1034fb70 ??1?$TProperty_GroupList@UTMesh_Sequence@@@@UAE@XZ // FUNCTION: SHH360 0x8240f5e0
template TProperty_GroupList<TMesh_Sequence>::~TProperty_GroupList();
// FUNCTION: SHH 0x1034fc00 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8240f8e8
template TTypeInfoPrim TProperty_GroupList<TMesh_HitReaction>::GetTypeInfo()const ;
// FUNCTION: SHH 0x1034fc30 ?IsTypeOf@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8240f920
template bool TProperty_GroupList<TMesh_HitReaction>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1034fcb0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8240f8b0
template TTypeInfoPrim TProperty_GroupList<TMesh_HitReaction>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1034fce0 ?GetTypeName@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEPBDXZ // FUNCTION: SHH360 0x8240f678
template char const* TProperty_GroupList<TMesh_HitReaction>::GetTypeName();
// FUNCTION: SHH 0x1034fd00 ?NewProperty@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x8240f9b0
template TProperty* TProperty_GroupList<TMesh_HitReaction>::NewProperty()const ;
// FUNCTION: SHH 0x1034fde0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x8240f688
template void* TProperty_GroupList<TMesh_HitReaction>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x1034fe10 ?GetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTMesh_HitReaction@@QAXF@Z // FUNCTION: SHH360 0x8240f698
template TMesh_HitReaction* TProperty_GroupList<TMesh_HitReaction>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x1034feb0 ?SetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEXPAXABQAUTMesh_HitReaction@@F@Z // FUNCTION: SHH360 0x8240f730
template void TProperty_GroupList<TMesh_HitReaction>::SetValue(void*, TMesh_HitReaction* const&, short);
// FUNCTION: SHH 0x1034ffc0 ?SerializeList@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82410b18
template void TProperty_GroupList<TMesh_HitReaction>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10350110 ?SerializeItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8240f7f8
template void TProperty_GroupList<TMesh_HitReaction>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350170 ?ConstrainItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x8240f868
template void TProperty_GroupList<TMesh_HitReaction>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103501b0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82410c30
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::NewProperty()const ;
// FUNCTION: SHH 0x10350260 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82410ca8
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10350340 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x8240e880
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10350380 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x8240e4c0
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103503c0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x8240e4f0
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10350420 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8240e550
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103504a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x8240e588
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::Constrain(void*, short);
// FUNCTION: SHH 0x10350550 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_HitReaction@@@@QAX@Z // FUNCTION: SHH360 0x8240e628
template TArray<TMesh_HitReaction>& TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103505b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_HitReaction@@QAXF@Z // FUNCTION: SHH360 0x8240e6a8
template TMesh_HitReaction& TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10350670 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x8240e7d0
template bool TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103506f0 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8240fc08
template TTypeInfoPrim TProperty_GroupList<TMesh_Sequence>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10350720 ?IsTypeOf@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8240fc40
template bool TProperty_GroupList<TMesh_Sequence>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103507a0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8240fbd0
template TTypeInfoPrim TProperty_GroupList<TMesh_Sequence>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103507d0 ?GetTypeName@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPBDXZ // FUNCTION: SHH360 0x8240fa60
template char const* TProperty_GroupList<TMesh_Sequence>::GetTypeName();
// FUNCTION: SHH 0x103507f0 ?NewProperty@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x8240fd68
template TProperty* TProperty_GroupList<TMesh_Sequence>::NewProperty()const ;
// FUNCTION: SHH 0x103508d0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x8240fa70
template void* TProperty_GroupList<TMesh_Sequence>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10350900 ?GetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTMesh_Sequence@@QAXF@Z // FUNCTION: SHH360 0x8240fa80
template TMesh_Sequence* TProperty_GroupList<TMesh_Sequence>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103509a0 ?SetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEXPAXABQAUTMesh_Sequence@@F@Z // FUNCTION: SHH360 0x8240fcd0
template void TProperty_GroupList<TMesh_Sequence>::SetValue(void*, TMesh_Sequence* const&, short);
// FUNCTION: SHH 0x10350ab0 ?SerializeList@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82411238
template void TProperty_GroupList<TMesh_Sequence>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10350c00 ?SerializeItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8240fb18
template void TProperty_GroupList<TMesh_Sequence>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350c60 ?ConstrainItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x8240fb88
template void TProperty_GroupList<TMesh_Sequence>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10350ca0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82410d50
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::NewProperty()const ;
// FUNCTION: SHH 0x10350d50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82411340
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10350e30 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x8240ece0
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10350e70 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x8240e920
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10350eb0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x8240e950
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10350f10 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8240e9b0
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350f90 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x8240e9e8
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::Constrain(void*, short);
// FUNCTION: SHH 0x10351040 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_Sequence@@@@QAX@Z // FUNCTION: SHH360 0x8240ea88
template TArray<TMesh_Sequence>& TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103510a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_Sequence@@QAXF@Z // FUNCTION: SHH360 0x8240eb08
template TMesh_Sequence& TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10351160 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x8240ec30
template bool TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10351b80 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_HitReaction@@@@@@YAPAU?$TProperty_GroupList@UTMesh_HitReaction@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8240e760
template TProperty_GroupList<TMesh_HitReaction>* rtti_cast<TProperty_GroupList<TMesh_HitReaction> >(TRTTI*);
// FUNCTION: SHH 0x10351bf0 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_Sequence@@@@@@YAPAU?$TProperty_GroupList@UTMesh_Sequence@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8240ebc0
template TProperty_GroupList<TMesh_Sequence>* rtti_cast<TProperty_GroupList<TMesh_Sequence> >(TRTTI*);
// FUNCTION: SHH 0x10351220 ??_E?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8240fe58

// FUNCTION: SHH 0x10351450 ?SetLength@?$TArray@UTMesh_Sequence@@@@QAEXHABUTMesh_Sequence@@@Z // FUNCTION: SHH360 0x82410dc8
template void TArray<TMesh_Sequence>::SetLength(int, TMesh_Sequence const&);
// FUNCTION: SHH 0x10351590 ?Add@?$TArray@UTMesh_Sequence@@@@QAEHABUTMesh_Sequence@@@Z // FUNCTION: SHH360 0x82410e70
template int TArray<TMesh_Sequence>::Add(TMesh_Sequence const&);
// FUNCTION: SHH 0x10352190 ?MoveToNewBuffer@?$TArray@UTMesh_Sequence@@@@AAEXXZ // FUNCTION: SHH360 0x8240ee40
template void TArray<TMesh_Sequence>::MoveToNewBuffer();

// FUNCTION: SHH 0x1034f3f0 ??$Prop_AddGrpList__@UTMesh_HitReaction@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMesh_HitReaction@@@@FG0H@Z // FUNCTION: SHH360 0x824108f0
template TProperty* TPropertySystem::Prop_AddGrpList__<TMesh_HitReaction, TScriptDef>(const char*, TArray<TMesh_HitReaction>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x1034f730 ??$Prop_AddGrpList__@UTMesh_Sequence@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMesh_Sequence@@@@FG0H@Z // FUNCTION: SHH360 0x82411028
template TProperty* TPropertySystem::Prop_AddGrpList__<TMesh_Sequence, TScriptDef>(const char*, TArray<TMesh_Sequence>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x103511e0 ??_G?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8240fdd8
// FUNCTION: SHH 0x1034ef20 ??$rtti_cast@UTGMAnimMesh@@@@YAPAUTGMAnimMesh@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8240c240
template TGMAnimMesh* rtti_cast<TGMAnimMesh>(TRTTI*);

// FUNCTION: SHH 0x1034fa80 ??4TMesh_HitReaction@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8240bc38
// FUNCTION: SHH 0x1034fb00 ??1TMesh_HitReaction@@QAE@XZ // FUNCTION: SHH360 0x8240bc98
// FUNCTION: SHH 0x1034fb90 ??1TMesh_Sequence@@QAE@XZ // FUNCTION: SHH360 0x8240bcd8
// FUNCTION: SHH 0x10351260 ??4TMesh_Sequence@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8240c308
// FUNCTION: SHH 0x10351c60 ??0TMesh_Sequence@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8240c4a0
// FUNCTION: SHH 0x10351e10 ??_GTMesh_Sequence@@QAEPAXI@Z // FUNCTION: SHH360 0x8240be28
// FUNCTION: SHH 0x10351ea0 ??0TMesh_HitReaction@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8240be90
// FUNCTION: SHH 0x10351f40 ??_GTMesh_HitReaction@@QAEPAXI@Z // FUNCTION: SHH360 0x8240bef0
// FUNCTION: SHH 0x103524e0 ??$UninitializedCopy@PAUTMesh_Sequence@@PAU1@@opt@@YAXPAUTMesh_Sequence@@00@Z // FUNCTION: SHH360 0x8240d910
// FUNCTION: SHH 0x10352750 ??$UninitializedCopy@PAUTMesh_HitReaction@@PAU1@@opt@@YAXPAUTMesh_HitReaction@@00@Z // FUNCTION: SHH360 0x8240ce78
// FUNCTION: SHH 0x10352810 ??$Move@PAUTMesh_Sequence@@PAU1@@opt@@YAXPAUTMesh_Sequence@@00@Z // FUNCTION: SHH360 0x8240da58
// FUNCTION: SHH 0x103528e0 ??$Move@PAUTMesh_HitReaction@@PAU1@@opt@@YAXPAUTMesh_HitReaction@@00@Z // FUNCTION: SHH360 0x8240cef8
// FUNCTION: SHH 0x103513d0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x8240ed40
// FUNCTION: SHH 0x10351410 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x8240edc0
// FUNCTION: SHH 0x10352d00 ??_E?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8240b910

// FUNCTION: SHH360 0x8240b300 ??GTVectorP@@QBA?AU0@ABU0@@Z
// FUNCTION: SHH360 0x8240b3a0 ?Render_GetScale@IObject@@QBAMXZ
// FUNCTION: SHH360 0x8240b3b0 ?GetRTTIName@TGMAnimMesh@@SAPBDXZ
// FUNCTION: SHH360 0x8240b3c0 ?SetSkeletalUpdateSkip@TGMAnimMesh@@QAAX_N@Z
// FUNCTION: SHH360 0x8240b3c8 ?SetDirty@TGMAnimMesh@@QAAXXZ
// FUNCTION: SHH360 0x8240b4c8 ??1?$TScriptDefTemplate@UIAnimatedMesh@@@@UAA@XZ
// FUNCTION: SHH360 0x8240b7d8 ??8?$TResource@UTRndModel@@@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x8240b7f0 ??0?$TScriptDefTemplate@UIAnimatedMesh@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x8240b9d8 ?Length@?$TArray@UTMesh_Sequence@@@@QBAHXZ
// FUNCTION: SHH360 0x8240ba58 ?Length@?$TArray@UTMesh_HitReaction@@@@QBAHXZ
// FUNCTION: SHH360 0x8240ba60 ?Begin@?$TArray@UTMesh_Sequence@@@@QAAPAUTMesh_Sequence@@XZ
// FUNCTION: SHH360 0x8240ba68 ?End@?$TArray@UTMesh_Sequence@@@@QAAPAUTMesh_Sequence@@XZ
// FUNCTION: SHH360 0x8240bb90 ?Begin@?$TArray@UTMesh_HitReaction@@@@QAAPAUTMesh_HitReaction@@XZ
// FUNCTION: SHH360 0x8240bb98 ?End@?$TArray@UTMesh_HitReaction@@@@QAAPAUTMesh_HitReaction@@XZ
// FUNCTION: SHH360 0x8240bf58 ?IsPtrType@?$type_utils@UTMesh_Sequence@@@@SA_NXZ
// FUNCTION: SHH360 0x8240bf60 ?IsInGlobalHeap@?$type_utils@UTMesh_Sequence@@@@SA_NABUTMesh_Sequence@@@Z
// FUNCTION: SHH360 0x8240bf68 ?IsPtrType@?$type_utils@UTMesh_HitReaction@@@@SA_NXZ
// FUNCTION: SHH360 0x8240bf70 ?IsInGlobalHeap@?$type_utils@UTMesh_HitReaction@@@@SA_NABUTMesh_HitReaction@@@Z
// FUNCTION: SHH360 0x8240bfc8 ??$placement_new@UTMesh_HitReaction@@U1@@@YAPAUTMesh_HitReaction@@PAXABU0@@Z
// FUNCTION: SHH360 0x8240c038 ?GetRTTI@TGMAnimMesh@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8240c208 ?IsEmpty@?$TArray@UTMesh_Sequence@@@@QBA_NXZ
// FUNCTION: SHH360 0x8240c228 ??A?$TArray@UTMesh_Sequence@@@@QAAAAUTMesh_Sequence@@H@Z
// FUNCTION: SHH360 0x8240c230 ??A?$TArray@UTMesh_Sequence@@@@QBAABUTMesh_Sequence@@H@Z
// FUNCTION: SHH360 0x8240c238 ??A?$TArray@UTMesh_HitReaction@@@@QAAAAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH360 0x8240c2b0 ??$GetResource@UTHavokAnimData@HavokAnimationAPI@@@TResourceManager@@QAAXAAU?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@ABUTFileName@@I@Z
// FUNCTION: SHH360 0x8240c3e0 ??$DestroyOpt@PAUTMesh_Sequence@@@detail@opt@@YAXPAUTMesh_Sequence@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8240c440 ??$DestroyOpt@PAUTMesh_HitReaction@@@detail@opt@@YAXPAUTMesh_HitReaction@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8240c578 ??$UninitializedCopyOpt@PAUTMesh_HitReaction@@PAU1@@detail@opt@@YAXPAUTMesh_HitReaction@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8240c5e8 ??$placement_new@UTMesh_Sequence@@U1@@@YAPAUTMesh_Sequence@@PAXABU0@@Z
// FUNCTION: SHH360 0x8240c600 ??$MoveOpt@PAUTMesh_HitReaction@@PAU1@@detail@opt@@YAXPAUTMesh_HitReaction@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8240c690 ?GetCurrentSequence@TMesh_SequenceManager@@QBAABUTMesh_Sequence@@XZ
// FUNCTION: SHH360 0x8240cd48 ??$Destroy@PAUTMesh_Sequence@@@opt@@YAXPAUTMesh_Sequence@@0@Z
// FUNCTION: SHH360 0x8240cd78 ??$Destroy@PAUTMesh_HitReaction@@@opt@@YAXPAUTMesh_HitReaction@@0@Z
// FUNCTION: SHH360 0x8240cea8 ??$UninitializedCopyOpt@PAUTMesh_Sequence@@PAU1@@detail@opt@@YAXPAUTMesh_Sequence@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8240cf28 ??$MoveOpt@PAUTMesh_Sequence@@PAU1@@detail@opt@@YAXPAUTMesh_Sequence@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8240e3d0 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x8240e428 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x8240e480 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x8240e698 ?GetRTTIName@?$TProperty_GroupList@UTMesh_HitReaction@@@@SAPBDXZ
// FUNCTION: SHH360 0x8240e728 ?GetRTTI@?$TProperty_GroupList@UTMesh_HitReaction@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8240e8e0 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x8240eaf8 ?GetRTTIName@?$TProperty_GroupList@UTMesh_Sequence@@@@SAPBDXZ
// FUNCTION: SHH360 0x8240eb88 ?GetRTTI@?$TProperty_GroupList@UTMesh_Sequence@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8240f638 ??0?$TProperty_GroupList@UTMesh_HitReaction@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x8240fa20 ??0?$TProperty_GroupList@UTMesh_Sequence@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x8240fed8 ??0?$TProperty_GroupList@UTMesh_HitReaction@@@@QAA@XZ
// FUNCTION: SHH360 0x8240ff18 ??0?$TProperty_GroupList@UTMesh_Sequence@@@@QAA@XZ
// FUNCTION: SHH360 0x82411020 ??$Prop_AddGrpList_@UTMesh_HitReaction@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTMesh_HitReaction@@@@FG0H@Z
// FUNCTION: SHH360 0x824113d0 ??$Prop_AddGrpList_@UTMesh_Sequence@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTMesh_Sequence@@@@FG0H@Z
// FUNCTION: SHH360 0x82411488 ??$Prop_AddGrp__@UTMesh_SequenceManager@@UTScriptDef@@@TPropertySystem@@IAAPAUTProperty@@PBDAAUTMesh_SequenceManager@@G0H@Z
// FUNCTION: SHH360 0x82411518 ??$Prop_AddGrp_@UTMesh_SequenceManager@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTMesh_SequenceManager@@G0H@Z
// FUNCTION: SHH360 0x82410fe8 ?SlayEd_QueryDrawInfo@IAnimatedMesh@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x8240b468 ?VisualHint_SetDisableBlendShapeFade@TRndRenderable@@QAAX_N@Z
// FUNCTION: SHH360 0x8318f4a8 static ??__E__s_IAnimatedMeshScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318f518 static ??__E?m_dSequenceList@IAnimatedMesh@@2U?$TArray@UTString@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832de690 static ??__FMessage_StopAnimation@?6??ReceiveMessage@IAnimatedMesh@@UAAXPAUTTriggerMessage@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de6a0 static ??__FMessage_StartAnimation@?1??ReceiveMessage@IAnimatedMesh@@UAAXPAUTTriggerMessage@@@Z@YAXXZ
// FUNCTION: SHH360 0x832de6b0 static ??__F__s_IAnimatedMeshScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de6c0 static ??__F?m_dSequenceList@IAnimatedMesh@@2U?$TArray@UTString@@@@A@@YAXXZ
