#include "SHV_AIMovementControllerFormationBase.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "../../SrcCore/GCore/AISquad.h"
#include "../../SrcCore/GCore/AIMovement.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/IAIHint.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#ifdef _XBOX
#include "PC/StdMathMatrix_pc.hpp"
#endif
#include "GCoreReal.h"
// GLOBAL: SHH 0x11debf00
TAIMovementControllerFormationBase::TSortRef_DotToAlignment TAIMovementControllerFormationBase::s_sortRef_DotToAlignment;
// GLOBAL: SHH 0x11debf10
TAIMovementControllerFormationBase::TSortRef_NearestToPoint TAIMovementControllerFormationBase::s_sortRef_NearestToPoint;





























TAIMovementControllerFormationBase::TAIMovementControllerFormationBase() // FUNCTION: SHH 0x10e06fb0 // FUNCTION: SHH360 0x82b14b10
	: m_bIsActive(false), m_hFormationLeader(0), m_bPausingForStragglers(false),
	  m_fPausingForStragglersTime(0.0f), m_bWaitForStragglers(true)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
	s_sortRef_DotToAlignment.pFormationInstance = this;
	s_sortRef_DotToAlignment.pFormationInstance = this; // The original repeats this assignment.
}
TAIMovementControllerFormationBase::~TAIMovementControllerFormationBase() // FUNCTION: SHH 0x10e070d0 // FUNCTION: SHH360 0x82b14c40
{
}








bool TAIMovementControllerFormationBase::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x10e07190 // FUNCTION: SHH360 0x82b154a0
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;




	DefineFormation();
	if (m_dFormationSectors.Length() == 0)
		return false;




	m_dSortedSectorIndices.Clear();
	for (unsigned short iSector = 0; iSector < m_dFormationSectors.Length(); ++iSector)
		m_dSortedSectorIndices.Add(iSector);


	m_dSortedSectorIndices.Sort(FormationSectorSort_DotToAlignment);

	Reset();

	const TXMLCustomField* pFieldCondition = m_xmlData.GetCustomField(TIDStringLiteral("ConditionScript"));
	const TXMLCustomField* pFieldConditionArg = m_xmlData.GetCustomField(TIDStringLiteral("ConditionScriptArg"));
	if (pFieldCondition)
	{
		m_conditionScript = TIDString(pFieldCondition->GetAsString());
		if (pFieldConditionArg)
			m_conditionScriptArg = TIDString(pFieldConditionArg->GetAsString());
	}

	return true;
}











void TAIMovementControllerFormationBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10e07440 // FUNCTION: SHH360 0x82b13670
{
}

bool TAIMovementControllerFormationBase::IsValidParticipant(TAI* pAI, const TVector& vLeaderDest) // FUNCTION: SHH 0x10e07450 // FUNCTION: SHH360 0x82b14478
{
	if (!pAI->GetCharacter()->GetNearestFace().IsValid())
		return false;
	if (!pAI->GetMovement()->IsMoving())
		return false;
	TAIStateBase* pState = pAI->GetActiveState(static_cast<EAIState>(0));
	if (!pState || pState->GetStatus() != 0)
		return false;
	if (!TAITools::DistanceWithinThreshold(pAI, pAI->GetBrain()->Get_DestPos(), vLeaderDest, 48.0f))
		return false;
	IAIHint* pHint = pAI->GetBrain()->Get_DestinationHint();
	if (pHint && !pHint->AllowFormationsDuringTask())
		return false;
	return true;
}



























































bool TAIMovementControllerFormationBase::GetOccupiedSector(unsigned int hAI, short& iSector) const // FUNCTION: SHH 0x10e07590 // FUNCTION: SHH360 0x82b139e8
{


	TArray<TFormationSector>::const_iterator it;
	int iIndex = -1;
	for (it = m_dFormationSectors.Begin(); it != m_dFormationSectors.End(); ++it)
	{
		++iIndex;
		const TFormationSector& sector = *it;
		if (sector.m_hOccupant == hAI)
		{
			iSector = static_cast<short>(iIndex);
			return true;
		}
	}

	return false;
}

unsigned int TAIMovementControllerFormationBase::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x10e07610 // FUNCTION: SHH360 0x82b165b0
{
	TAISquad* pCurrentSquad = m_pAI->GetCurrentSquad();
	if (!pCurrentSquad || pCurrentSquad->GetNumSquadMembers() <= 1)
	{
		Reset();
		return 1;
	}

	TAIMovementControllerFormationBase* pLeader = GetActiveControllerForSquad(m_eController, pCurrentSquad, NULL);
	TAIMovementControllerFormationBase* pFormController = pLeader ? pLeader : this;
	if (m_conditionScript.ToUlong() != 0)
	{
		TScriptData_FormationAllowQuery query;
		query.m_allow = true;
		query.m_formationName = pFormController->m_conditionScriptArg;
		if (m_pAI->GetCharacter()->m_script->Script_ExecuteScript(pFormController->m_conditionScript, &query) && !query.m_allow)
		{
			if (m_bIsActive)
				Reset();
			return 1;
		}
	}

	if (pLeader && pLeader != this)
		return EvaluateAsFollower(pCurrentSquad, pLeader);
	return EvaluateAsLeader(pCurrentSquad);
}






unsigned int TAIMovementControllerFormationBase::EvaluateAsFollower(TAISquad* pSquad, TAIMovementControllerFormationBase* pController) // FUNCTION: SHH 0x10e077d0 // FUNCTION: SHH360 0x82b156c8
{



	unsigned int hLeader = pController->GetFormationLeader();

	TArray<TFormationSector>& dSectors = pController->GetConfiguration();
	for (int iSector = 0; iSector < dSectors.Length(); ++iSector)
	{
		TFormationSector& sector = dSectors.At(iSector);
		if (sector.m_hOccupant == m_pAI->GetHOBJECT())
		{





			if (sector.IsSet(0x40) && SectorIsBehindMember(hLeader, iSector, m_pAI))
			{
				if (sector.IsSet(0x80))
				{
					m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
					return CONTROLLERFLAG_BypassAll;
				}
				else
					return CONTROLLERFLAG_Pass;
			}






			TVector vSectorCenter = pController->GetSectorWorldPosition(hLeader, iSector, Center);
			TVector vSectorTop = pController->GetSectorWorldPosition(hLeader, iSector, Center_Top);



			const TVector& vMyPos = m_pAI->GetPosition();
			m_pAI->GetOrientationPlane().ProjectPoint(vSectorCenter);
			m_pAI->GetOrientationPlane().ProjectPoint(vSectorTop);

			TVector vToSectorCenter = vSectorCenter - vMyPos;
			float fDistToCenterSq = vToSectorCenter.LengthSquared();

			TVector vToSectorTop = vSectorTop - vMyPos;
			float fDistToTopSq = vToSectorTop.LengthSquared();

			float fArrivalThresholdSq = sector.m_fSectorLength * GCORE_REAL(0.5);
			fArrivalThresholdSq *= fArrivalThresholdSq;

			if (fDistToCenterSq > fArrivalThresholdSq)
			{
				m_pAI->GetMovement()->SetMovementDest(vSectorCenter, false);
				return CONTROLLERFLAG_BypassControllers | CONTROLLERFLAG_DestinationOverriden;
			}
			else if (fDistToTopSq > fArrivalThresholdSq)
			{
				m_pAI->GetMovement()->SetMovementDest(vSectorTop, false);
				return CONTROLLERFLAG_BypassControllers | CONTROLLERFLAG_DestinationOverriden;
			}
			else
			{
				m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
				return CONTROLLERFLAG_BypassAll;
			}
		}
	}

	return CONTROLLERFLAG_Pass;
}



#include "../../SrcCore/GCore/AIMovementControllerAvoidCharacters.h"
#include "../../SrcCore/GCore/AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include <float.h>



unsigned int TAIMovementControllerFormationBase::EvaluateAsLeader(TAISquad* pSquad) // FUNCTION: SHH 0x10e07b30 // FUNCTION: SHH360 0x82b15980
{
	const TVector& vLeaderDest = m_pAI->GetBrain()->Get_DestPos();
	const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();
	bool bWasActive = m_bIsActive;
	if (!m_bIsActive)
	{
		if (m_pAI->GetMovement()->IsMoving() && m_pAI->GetBrain()->Get_DistanceToDest() < 240.0)
			return CONTROLLERFLAG_Pass;
		if (VerifyBestLeader(m_pAI))
			m_bIsActive = true;
	}

	if (m_bIsActive)
	{
		UpdateFormationMatrix(m_hFormationLeader, true);

		bool bInvalidParticipant = false;
		for (unsigned int i = 0; i < m_dCharactersInFormation.Length(); ++i)
		{
			ICharacter* pMember = TAITools::FastCharacterCast(m_dCharactersInFormation[i]);
			if (!pMember || !IsValidParticipant(pMember->GetAI(), vLeaderDest))
			{
				bInvalidParticipant = true;
				break;
			}
		}

		if (!bWasActive || bInvalidParticipant || (m_bPausingForStragglers && m_fPausingForStragglersTime > 2.0))
		{
			ICharacter* pLeader = TAITools::FastCharacterCast(m_hFormationLeader);
			const TVector& vLeaderPos = pLeader->Mtx_GetPosition();
#ifdef _XBOX
			unsigned int nValidParticipants = 0;
#else
			int nValidParticipants = 0;
#endif

			ResetConfiguration();
			m_dCharactersInFormation.Clear();
			UpdateFormationMatrix(m_hFormationLeader, false);

			static TArray<TAI*> dParticipants;
			dParticipants.Reserve(8);
			dParticipants.Clear();

			TVector vNearest(0.0f, 0.0f, 0.0f);
			float fNearestDistSq = FLT_MAX;
			TArray<TAI*>::const_iterator it;
			for (it = dSquadMembers.Begin(); it != dSquadMembers.End(); ++it)
			{
				TAI* pParticipant = *it;
#ifdef _XBOX
				if (TAITools::GetAIObjectID(pParticipant) == m_hFormationLeader)
#else
				if (pParticipant->GetHOBJECT() == m_hFormationLeader)
#endif
					continue;
				if (!IsValidParticipant(pParticipant, vLeaderDest))
					continue;

				float fDistSq = (vLeaderPos - pParticipant->GetPosition()).LengthSquared();
				if (fDistSq < fNearestDistSq)
				{
					fNearestDistSq = fDistSq;
					vNearest = pParticipant->GetPosition();
				}
				dParticipants.Add(pParticipant);
			}

			if (dParticipants.Length() < 1)
			{
				Reset();
				return CONTROLLERFLAG_Pass;
			}

			TVector vShiftDelta = vLeaderPos - vNearest;
			s_sortRef_NearestToPoint.vPointWorld = vLeaderPos;
			s_sortRef_NearestToPoint.vShiftDelta = vShiftDelta;
			dParticipants.Sort(ParticipantSort_NearestToPoint);

			for (it = dParticipants.Begin(); it != dParticipants.End(); ++it)
			{
				TAI* pParticipant = *it;
				unsigned int hParticipant = TAITools::GetAIObjectID(pParticipant);
				TVector vShiftPeg = pParticipant->GetPosition() + vShiftDelta;

				short iOccupiedSector;
#ifdef _XBOX
				if (GetOccupiedSector(TAITools::GetAIObjectID(pParticipant), iOccupiedSector))
#else
				if (GetOccupiedSector(pParticipant, iOccupiedSector))
#endif
					continue;

				TVector vPegToLeader = vLeaderPos - vShiftPeg;
				float fBestDistSq = FLT_MAX;
				float fBestDot = -1.0f;
				int iBestSector = -1;
				for (unsigned short iSectorIdx = 0; iSectorIdx < m_dSortedSectorIndices.Length(); ++iSectorIdx)
				{
					unsigned int iSector = m_dSortedSectorIndices[iSectorIdx];
					TFormationSector& sector = m_dFormationSectors.At(iSector);
					if (sector.m_hOccupant)
						continue;
					if (sector.IsSet(1) && iSector >= dParticipants.Length())
						continue;

					TVector vSectorPosition = GetSectorWorldPosition(m_hFormationLeader, iSector, Center);

					float fDot = FLT_MAX;
					if (sector.IsSet(2))
					{
						TVector vSectorToLeader = vLeaderPos - vSectorPosition;
						fDot = vSectorToLeader.Normal() ^ vPegToLeader.Normal();
						if (fDot < fBestDot)
							continue;
					}

					float fDistSq = FLT_MAX;
					if (sector.IsSet(4))
					{
						fDistSq = (vSectorPosition - pParticipant->GetPosition()).LengthSquared();
						if (fDistSq >= fBestDistSq)
							continue;
					}

					if (!TAIMgr::GetPathFinder()->StraightPathExists(pParticipant, vSectorPosition, NULL, NULL))
						continue;

					iBestSector = iSector;
					if (sector.IsSet(2))
						fBestDot = fDot;
					if (sector.IsSet(4))
						fBestDistSq = fDistSq;

					if (sector.IsSet(0x10))
					{
						float fDistToSectorSq = (vSectorPosition - pParticipant->GetPosition()).LengthSquared();
						float fSectorRadiusSq = MMax(sector.m_fSectorLength, sector.m_fSectorWidth);
						fSectorRadiusSq *= fSectorRadiusSq;
						if (fDistToSectorSq < fSectorRadiusSq)
							break;
					}
					if (sector.IsSet(8))
						break;
				}

				if (iBestSector >= 0)
				{
					++nValidParticipants;
					m_dCharactersInFormation.Add(hParticipant);
					m_dFormationSectors.At(iBestSector).m_hOccupant = hParticipant;
				}
			}

			if (nValidParticipants == 0)
			{
				Reset();
				return CONTROLLERFLAG_Pass;
			}
		}

		if (m_bWaitForStragglers)
		{
			m_bPausingForStragglers = false;
			m_dStragglers.Clear();
			for (short iSector = 0; iSector < m_dFormationSectors.Length(); ++iSector)
			{
				TFormationSector& sector = m_dFormationSectors.At(iSector);
				ICharacter* pMember = TAITools::FastCharacterCast(sector.m_hOccupant);
				if (pMember)
				{
					TVector vSectorWorldPosition = GetSectorWorldPosition(m_hFormationLeader, iSector, Center);
					TAIMovementControllerAvoidCharacters* pAvoidController = static_cast<TAIMovementControllerAvoidCharacters*>(pMember->GetAI()->GetMovement()->GetMovementController(MOVEMENTCONTROLLER_AvoidCharacters));
					if (pAvoidController && pAvoidController->IsQueueing())
						continue;
					if (sector.IsSet(0x40) && SectorIsBehindMember(m_hFormationLeader, iSector, pMember->GetAI()))
						continue;

					float fHalfLength = sector.m_fSectorLength * GCORE_REAL(0.5);
					const TVector& vMemberPos = pMember->Mtx_GetPosition(); // R36: unused, the distance below reads the position again
					pMember->GetAI()->GetOrientationPlane().ProjectPoint(vSectorWorldPosition);
					float fDistSq = (vSectorWorldPosition - pMember->Mtx_GetPosition()).LengthSquared();
					if (fDistSq > fHalfLength * fHalfLength)
					{
						m_bPausingForStragglers = true;
						m_dStragglers.Add(pMember->GetID());
						if (!TAIMgr::GetPathFinder()->StraightPathExists(pMember->GetAI(), vSectorWorldPosition, NULL, NULL))
						{
							m_fPausingForStragglersTime = FLT_MAX;
							return CONTROLLERFLAG_BypassControllers;
						}
					}
				}
			}
		}

		if (m_bPausingForStragglers)
		{
			m_fPausingForStragglersTime += TAITools::GetLastDelta();
			m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
			return CONTROLLERFLAG_BypassAll;
		}
		else
		{
			m_fPausingForStragglersTime = 0.0f;
			return CONTROLLERFLAG_BypassControllers;
		}
	}

	return CONTROLLERFLAG_Pass;
}




























































































































































bool TAIMovementControllerFormationBase::SectorIsBehindMember(unsigned int hLeader, short iSectorIndex, TAI* pAI) // FUNCTION: SHH 0x10e08dd0 // FUNCTION: SHH360 0x82b152e8
{
	TFormationSector& sector = m_dFormationSectors.At(iSectorIndex);
	TVector vSectorCenter = GetSectorWorldPosition(hLeader, iSectorIndex, Center_Top);
	ICharacter* pLeader = TAITools::FastCharacterCast(m_hFormationLeader);
	if (!pLeader)
		return false;
	const TVector& vLeaderPos = pLeader->Mtx_GetPosition();
	TVector vFormationToAI = m_formationMtx.rl - pAI->GetPosition();
	vFormationToAI.Normalize();
	TVector vSectorToAI = vSectorCenter - pAI->GetPosition();
	vSectorToAI.Normalize();
	if ((vFormationToAI ^ vSectorToAI) < 0.0f)
		return true;
	return false;
}
void TAIMovementControllerFormationBase::NotifyBypassed() // FUNCTION: SHH 0x10e08eb0 // FUNCTION: SHH360 0x82b165a8
{
	Reset();
}




void TAIMovementControllerFormationBase::UpdateFormationMatrix(unsigned int hRelativeTo, bool bInterp) // FUNCTION: SHH 0x10e08ed0 // FUNCTION: SHH360 0x82b13a48
{


	ICharacter* pChar = TAITools::FastCharacterCast(hRelativeTo);
	ASSERT(pChar);
	TVector vDest;
	if (pChar->GetAI()->GetMovement()->IsMoving())
		vDest = pChar->GetAI()->GetMovement()->GetMovementDest();
	else
		vDest = pChar->GetAI()->GetBrain()->Get_TargetPosition();

#ifdef _XBOX
	pChar->GetAI()->GetOrientationPlane().PointOnPlane(vDest, vDest);
#else
	pChar->GetAI()->GetOrientationPlane().ProjectPoint(vDest);
#endif
	TVector vTargetPos = (vDest - pChar->Mtx_GetPosition()).Normal();
	TMatrix4 mNewMtx;
	mNewMtx.rz = vTargetPos;
	mNewMtx.rx = TVector::UNITY % mNewMtx.rz;
	mNewMtx.ry = mNewMtx.rz % mNewMtx.rx;
	mNewMtx.rl = pChar->Mtx_GetPosition();

	if (!bInterp || (m_formationMtx.rl.x == 0.0 && m_formationMtx.rl.y == 0.0 && m_formationMtx.rl.z == 0.0))
	{
		m_formationMtx = mNewMtx;
	}
	else if ((m_formationMtx.rz ^ mNewMtx.rz) < 0.9f)
	{
		TRotator prevRotation(m_formationMtx);
		TRotator nextRotation(mNewMtx);
		TRotator adjusted = prevRotation.Interpolate(nextRotation, 0.1f);
		m_formationMtx.Set(adjusted.ToMatrix4(1, 2, 3));
		m_formationMtx.rl = mNewMtx.rl;
	}
	else
	{
		m_formationMtx = mNewMtx;
	}
}

























































bool TAIMovementControllerFormationBase::VerifyBestLeader(TAI* pAI) // FUNCTION: SHH 0x10e09390 // FUNCTION: SHH360 0x82b14588
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (!pSquad)
	{
		return false;
	}
	const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();
	const TVector& vDest = pAI->GetBrain()->Get_DestPos();
	float fBestDist = FLT_MAX;
	TAI* pBestLeader = NULL;
	TAI* const* ppMember;
	for (ppMember = dSquadMembers.Begin(); ppMember != dSquadMembers.End(); ++ppMember)
	{
		TAI* pMember = *ppMember;
		if (!pMember->GetCharacter()->m_hackInitialized)
			return false;
		if (!IsValidParticipant(pMember, vDest))
			continue;
		if (m_dFormationSectors.At(0).IsSet(0x20) && pMember != pSquad->GetSquadLeader()) // NOTE: the flag name is not recorded.
			continue;
		float fDist = pMember->GetBrain()->Get_DistanceToDest();
		if (fDist < fBestDist)
		{
			fBestDist = fDist;
			pBestLeader = pMember;
		}
	}
	if (pBestLeader != pAI)
		return false;
	m_hFormationLeader = TAITools::GetAIObjectID(pAI);
	return true;
}
TVector TAIMovementControllerFormationBase::FormationLocalToWorld(unsigned int hRelativeTo, const TVector& vLocal) const // FUNCTION: SHH 0x10e09510 // FUNCTION: SHH360 0x82b13dd8
{
	const TMatrix4& mtx = GetFormationAlignmentMatrix(hRelativeTo);
	TVector vWorld = mtx * vLocal;
	return vWorld;
}
TVector TAIMovementControllerFormationBase::GetSectorWorldPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const // FUNCTION: SHH 0x10e095a0 // FUNCTION: SHH360 0x82b14cb0
{
	ASSERT(hRelativeTo);



	return FormationLocalToWorld(hRelativeTo, GetSectorLocalPosition(hRelativeTo, iSector, ePos));
}


TVector TAIMovementControllerFormationBase::GetSectorLocalPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const // FUNCTION: SHH 0x10e09620 // FUNCTION: SHH360 0x82b14708
{




	TFormationSector sector = m_dFormationSectors.At(iSector);
	const TVector& vCenter = sector.m_vCenter;
	float fWidth = sector.m_fSectorWidth;
	float fLength = sector.m_fSectorLength;
	float fXOffset;
	float fZOffset;
	switch (ePos)
	{
	case Corner_TopLeft:
		fXOffset = vCenter.x - fWidth * 0.5f;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Corner_TopRight:
		fXOffset = vCenter.x + fWidth * 0.5f;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Corner_BottomLeft:
		fXOffset = vCenter.x - fWidth * 0.5f;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	case Corner_BottomRight:
		fXOffset = vCenter.x + fWidth * 0.5f;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	case Center:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z;
		break;
	case Center_Top:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Center_Bottom:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	}

	return TVector(fXOffset, 0.0f, fZOffset);
}










TAIMovementControllerFormationBase* TAIMovementControllerFormationBase::GetActiveControllerForSquad(EAIMovementController eController, TAISquad* pSquad, TAI* pIgnoreAI) // FUNCTION: SHH 0x10e098a0 // FUNCTION: SHH360 0x82b13eb0
{
	if (!pSquad)
	{
		return NULL;
	}

	const TArray<TAI*>& dMembers = pSquad->GetSquadMembers();


	for (TAI* const* ppMember = dMembers.Begin(); ppMember != dMembers.End(); ++ppMember)
	{
		TAI* pMember = *ppMember;
		if (pMember && pMember != pIgnoreAI)
		{




			TAIMovementControllerFormationBase* pController = static_cast<TAIMovementControllerFormationBase*>(pMember->GetMovement()->GetMovementController(eController));


			if (pController && pController->IsActive())
				return pController;
		}
	}



	return NULL;
}










bool TAIMovementControllerFormationBase::IsInFormation(TAI* pAI, EAIMovementController eController) // FUNCTION: SHH 0x10e09940 // FUNCTION: SHH360 0x82b13f48
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (pSquad)
	{
		TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(eController, pSquad, NULL);

		if (pController && pController->m_dCharactersInFormation.Contains(TAITools::GetAIObjectID(pAI)))
		{
			return true;
		}
	}

	return false;
}










void TAIMovementControllerFormationBase::Reset() // FUNCTION: SHH 0x10e099b0 // FUNCTION: SHH360 0x82b15428
{
	ResetConfiguration();
	m_bIsActive = false;
	m_formationMtx.Identity();
}








void TAIMovementControllerFormationBase::ResetConfiguration() // FUNCTION: SHH 0x10e099e0 // FUNCTION: SHH360 0x82b14d98
{


	for (unsigned short i = 0; i < m_dFormationSectors.Length(); ++i)
#ifdef _XBOX
		m_dFormationSectors[i].m_hOccupant = 0;
#else
		m_dFormationSectors.At(i).m_hOccupant = 0;
#endif

	for (short j = 0; j < m_dCharactersInFormation.Length(); ++j)
	{
		unsigned int hAI = m_dCharactersInFormation.At(j);
		if (hAI)
		{
			ICharacter* pCharacter = TAITools::FastCharacterCast(hAI);
			if (pCharacter && pCharacter->IsAIControlled())

				pCharacter->GetAI()->GetBrain()->Set_InvalidatePath(true);
		}
	}


	m_dCharactersInFormation.Clear();
}
















void TAIMovementControllerFormationBase::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x10e09ad0 // FUNCTION: SHH360 0x82b14f18
{
	if (m_bIsActive)
	{
		unsigned int hPrimary = m_hFormationLeader;
		ICharacter* pPrimaryChar = TAITools::FastCharacterCast(hPrimary);
		if (!pPrimaryChar)
			return;
		TAI* pPrimary = pPrimaryChar->GetAI();
		if (!pPrimary)
			return;
		const TMatrix4& mChar = m_formationMtx;
		for (short iSector = 0; iSector < m_dFormationSectors.Length(); ++iSector)
		{
			const TFormationSector& sector = m_dFormationSectors.At(iSector);
			const TVector& vCenter = sector.m_vCenter;
			float fXOffset = vCenter.x;
			float fZOffset = vCenter.z;
			TVector vSectorPosLocal(fXOffset, 0.0f, fZOffset);
			TMatrix4 mBox;
			mBox.Identity();
			mBox.rl = vSectorPosLocal;
			mBox = mBox * mChar;
			TRnd3DPrim::Box(mBox, sector.m_fSectorWidth, 6.0f, sector.m_fSectorLength, TRGBA(0.2f, 0.0f, 0.0f, 0.8f), false, false, -1);
			if (sector.m_hOccupant)
			{
				TVector vPos;
				if (TAITools::GetObjectPosition(sector.m_hOccupant, vPos))
					TRnd3DPrim::Line(vPos, GetSectorWorldPosition(hPrimary, iSector, Center), 0.5f, TRGBA(0.3f, 0.0f, 1.0f, 0.0f), false, -1);
			}
		}
	}
	else
	{
		TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(m_eController, pAI->GetCurrentSquad(), NULL);
		if (pController)
		{
			pController->RenderDebug(pAI);
			TArray<TFormationSector>& dSectors = pController->GetConfiguration();
			for (int iSector = 0; iSector < dSectors.Length(); ++iSector)
			{
				if (dSectors[iSector].m_hOccupant == pAI->GetHOBJECT())
				{
					TMatrix4 mBoxPos(true);
					mBoxPos.rl = dSectors[iSector].m_vOccupantSelPos;
					TRnd3DPrim::Box(mBoxPos, 6.0f, 6.0f, 6.0f, TRGBA(TRGB(1.0f, 0.0f, 0.0f)), true, false, -1);
				}
			}
		}
	}
}










































int TAIMovementControllerFormationBase::FormationSectorSort_DotToAlignment(const unsigned short* pSectorIdx1, const unsigned short* pSectorIdx2) // FUNCTION: SHH 0x10e0a180 // FUNCTION: SHH360 0x82b14828
{ ASSERT(pSectorIdx1 && pSectorIdx2);

	static TVector vPinDir(0.0f, 0.0f, -1.0f);
	static TVector vPinOrigin(0.0f, 0.0f, 1000.0f);

	TArray<TFormationSector>& dSectors = s_sortRef_DotToAlignment.pFormationInstance->GetConfiguration();
	TFormationSector& sector1 = dSectors[*pSectorIdx1];
	TFormationSector& sector2 = dSectors[*pSectorIdx2];

	const TVector& vSector1Center = sector1.m_vCenter;
	const TVector& vSector2Center = sector2.m_vCenter;
	TVector vSector1TestDir = (vSector1Center - vPinOrigin).Normal();
	TVector vSector2TestDir = (vSector2Center - vPinOrigin).Normal();
	float fDot1 = vPinDir ^ vSector1TestDir;
	float fDot2 = vPinDir ^ vSector2TestDir;

	float fSign1 = vPinDir.x * vSector1Center.z - vPinDir.z * vSector1Center.x; // QUIRK: Unused in original.
	float fSign2 = vPinDir.x * vSector2Center.z - vPinDir.z * vSector2Center.x; // QUIRK: Unused in original.

	if (fDot1 < fDot2)
		return 1;

	return -1;
}










int TAIMovementControllerFormationBase::ParticipantSort_DotToAlignment(TAI* const* ppParticipant1, TAI* const* ppParticipant2) // FUNCTION: SHH 0x10e0a510 // FUNCTION: SHH360 0x82b14000
{ ASSERT(ppParticipant1 && ppParticipant2);
	const TVector& vPosition1 = (*ppParticipant1)->GetPosition();
	const TVector& vPosition2 = (*ppParticipant2)->GetPosition();
	static const TMatrix4& mAlignment = s_sortRef_DotToAlignment.pFormationInstance->GetFormationAlignmentMatrix(s_sortRef_DotToAlignment.pFormationInstance->GetFormationLeader());
	static TMatrix4 mAlignmentInv(true);
	if (mAlignmentInv.rl.x == 0.0 && mAlignmentInv.rl.y == 0.0 && mAlignmentInv.rl.z == 0.0)
		Matrix4Inverse(&mAlignmentInv, &mAlignment);
	static TVector vPinDir(0.0f, 0.0f, -1.0f);
	static TVector vPinOrigin(0.0f, 0.0f, 1000.0f);
	TVector vPosition1Rel = mAlignmentInv * vPosition1;
	TVector vPosition2Rel = mAlignmentInv * vPosition2;
	TVector vPosition1TestDir = (vPosition1Rel - vPinOrigin).Normal();
	TVector vPosition2TestDir = (vPosition2Rel - vPinOrigin).Normal();
	float fDot1 = vPinDir ^ vPosition1TestDir;
	float fDot2 = vPinDir ^ vPosition2TestDir;
	float fSign1 = vPinDir.x * vPosition1TestDir.z - vPinDir.z * vPosition1TestDir.x; // QUIRK: Unused in original.
	float fSign2 = vPinDir.x * vPosition2TestDir.z - vPinDir.z * vPosition2TestDir.x; // QUIRK: Unused in original.
	if (fDot1 < fDot2) return 1; return -1; }



inline bool TAIMovementControllerFormationBase::GetOccupiedSector(TAI* pAI, short& iSector) const { unsigned int hAI = TAITools::GetAIObjectID(pAI); return GetOccupiedSector(hAI, iSector); }
void TAIMovementControllerFormationBase::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x10e0a000 // FUNCTION: SHH360 0x82b166f8
{
	short iSector;
	TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(m_eController, pAI->GetCurrentSquad(), NULL);
	if (pController)
	{
		if (pController->GetOccupiedSector(pAI, iSector))
		{
			text.Add(TString("Leader: %d", pController->GetFormationLeader()));
			text.Add(TString("Assigned to Sector: %d", iSector));
			if (pController->IsPausingForStragglers())
			{
				text.Add(TString("Pausing for Stragglers..."));
			}
		}
	}
}
int TAIMovementControllerFormationBase::ParticipantSort_NearestToPoint(TAI* const* ppParticipant1, TAI* const* ppParticipant2) // FUNCTION: SHH 0x10e0aa20 // FUNCTION: SHH360 0x82b14328
{
	ASSERT(ppParticipant1 && ppParticipant2);

	TVector vPos1 = (*ppParticipant1)->GetPosition();
	TVector vPos2 = (*ppParticipant2)->GetPosition();



	vPos1 += s_sortRef_NearestToPoint.vShiftDelta;
	vPos2 += s_sortRef_NearestToPoint.vShiftDelta;



	float fDistSq1 = (s_sortRef_NearestToPoint.vPointWorld - vPos1).LengthSquared();
	float fDistSq2 = (s_sortRef_NearestToPoint.vPointWorld - vPos2).LengthSquared();

	if (fDistSq1 < fDistSq2)
		return -1;
	else
		return 1;
}

// FUNCTION: SHH 0x10e0ba40 ??_ETAIMovementControllerFormationBase@@UAEPAXI@Z // FUNCTION: SHH360 0x82b15258
// FUNCTION: SHH 0x10e0ba80 ??1TScriptData_FormationAllowQuery@@QAE@XZ // FUNCTION: SHH360 0x82b136a8

// FUNCTION: SHH 0x10e0bc80 ?Sort@?$TArray@PAUTAI@@@@QAEXP6AHPBQAUTAI@@0@Z@Z // FUNCTION: SHH360 0x82b14440
// FUNCTION: SHH 0x10e0bf60 ?Sort@?$TArray@G@@QAEXP6AHPBG0@Z@Z // FUNCTION: SHH360 0x82b14460
// FUNCTION: SHH 0x10e0bfd0 ?Sort@?$TArray@PAUTAI@@@@QAEXHHP6AHPBQAUTAI@@0@Z@Z // FUNCTION: SHH360 0x82b13750
// FUNCTION: SHH 0x10e0c2c0 ?Sort@?$TArray@G@@QAEXHHP6AHPBG0@Z@Z // FUNCTION: SHH360 0x82b13930

template void TArray<TAI*>::Sort(int (__cdecl*)(TAI* const*, TAI* const*));
template void TArray<unsigned short>::Sort(int (__cdecl*)(unsigned short const*, unsigned short const*));
template void TArray<TAI*>::Sort(int, int, int (__cdecl*)(TAI* const*, TAI* const*));
template void TArray<unsigned short>::Sort(int, int, int (__cdecl*)(unsigned short const*, unsigned short const*));

// FUNCTION: SHH 0x10e0bcb0 ??0?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAE@XZ // FUNCTION: SHH360 0x82b136b0
template TArray<TAIMovementControllerFormationBase::TFormationSector>::TArray();
// FUNCTION: SHH 0x10e0bd30 ??1?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAE@XZ // FUNCTION: SHH360 0x82b149e0
template TArray<TAIMovementControllerFormationBase::TFormationSector>::~TArray();
// FUNCTION: SHH 0x10e0be40 ?OnHeapSwitch@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEXXZ // FUNCTION: SHH360 0x82b13708
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::OnHeapSwitch();
// FUNCTION: SHH 0x10e0be80 ?OnHeapReset@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEXXZ // FUNCTION: SHH360 0x82b14a58
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::OnHeapReset();
// FUNCTION: SHH 0x10e0c0e0 ?At@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAEAAUTFormationSector@TAIMovementControllerFormationBase@@H@Z // FUNCTION: SHH360 0x82b13820
template TAIMovementControllerFormationBase::TFormationSector& TArray<TAIMovementControllerFormationBase::TFormationSector>::At(int);
// FUNCTION: SHH 0x10e0c1d0 ?At@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QBEABUTFormationSector@TAIMovementControllerFormationBase@@H@Z // FUNCTION: SHH360 0x82b138a8
template TAIMovementControllerFormationBase::TFormationSector const& TArray<TAIMovementControllerFormationBase::TFormationSector>::At(int)const ;
// FUNCTION: SHH 0x10e0bf90 ??_E?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b14ac0
// FUNCTION: SHH 0x10e0bba0 ??0TFormationSector@TAIMovementControllerFormationBase@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82b13e58

// FUNCTION: SHH360 0x82b135d8 ?IsSet@TFormationSector@TAIMovementControllerFormationBase@@QAA_NI@Z
// FUNCTION: SHH360 0x82b135f0 ?IsActive@TAIMovementControllerFormationBase@@QAA_NXZ
// FUNCTION: SHH360 0x82b135f8 ?GetFormationLeader@TAIMovementControllerFormationBase@@QBAIXZ
// FUNCTION: SHH360 0x82b13600 ?IsPausingForStragglers@TAIMovementControllerFormationBase@@QBA_NXZ
// FUNCTION: SHH360 0x82b13630 ?GetConfiguration@TAIMovementControllerFormationBase@@QAAAAU?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@XZ
// FUNCTION: SHH360 0x82b13648 ?GetFormationAlignmentMatrix@TAIMovementControllerFormationBase@@IBAABUTMatrix4@@I@Z
// FUNCTION: SHH360 0x82b13650 ?AllowFormationsDuringTask@IAIHint@@QBA_NXZ
// FUNCTION: SHH360 0x82b13660 ?IsQueueing@TAIMovementControllerAvoidCharacters@@QAA_NXZ
// FUNCTION: SHH360 0x82b13668 ??0TSortRef_NearestToPoint@TAIMovementControllerFormationBase@@QAA@XZ
// FUNCTION: SHH360 0x82b13678 ??0TScriptData_FormationAllowQuery@@QAA@XZ
// FUNCTION: SHH360 0x82b13728 ?Length@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QBAHXZ
// FUNCTION: SHH360 0x82b13730 ?Begin@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QBAPBUTFormationSector@TAIMovementControllerFormationBase@@XZ
// FUNCTION: SHH360 0x82b13738 ?End@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QBAPBUTFormationSector@TAIMovementControllerFormationBase@@XZ
// FUNCTION: SHH360 0x82b13800 ?Begin@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAAPAUTFormationSector@TAIMovementControllerFormationBase@@XZ
// FUNCTION: SHH360 0x82b13808 ?End@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAAPAUTFormationSector@TAIMovementControllerFormationBase@@XZ
// FUNCTION: SHH360 0x82b139e0 ??$DestroyOpt@PAUTFormationSector@TAIMovementControllerFormationBase@@@detail@opt@@YAXPAUTFormationSector@TAIMovementControllerFormationBase@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b14450 ??A?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAAAAUTFormationSector@TAIMovementControllerFormationBase@@H@Z
// FUNCTION: SHH360 0x82b14470 ??$Destroy@PAUTFormationSector@TAIMovementControllerFormationBase@@@opt@@YAXPAUTFormationSector@TAIMovementControllerFormationBase@@0@Z
// FUNCTION: SHH360 0x82b15240 ?Reserve@?$TArray@PAUTAI@@@@QAAXH@Z

// FUNCTION: SHH360 0x832e0748 static ??__FdParticipants@?BE@??EvaluateAsLeader@TAIMovementControllerFormationBase@@IAAIPAUTAISquad@@@Z@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x82b14458 ??A?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QBAABUTFormationSector@TAIMovementControllerFormationBase@@H@Z
template TAIMovementControllerFormationBase::TFormationSector const& TArray<TAIMovementControllerFormationBase::TFormationSector>::operator[](int)const ;
#endif
