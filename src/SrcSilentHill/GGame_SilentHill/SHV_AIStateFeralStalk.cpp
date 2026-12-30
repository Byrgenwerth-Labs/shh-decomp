#include "SHV_AIStateFeralStalk.h"
#include "AI.h"
#include "GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "StdMem_Track.h"
#include "StdColor.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"




























TAIStateFeralStalk::TAIStateFeralStalk() // FUNCTION: SHH 0x10df7540 // FUNCTION: SHH360 0x82b09bd0
	: m_state(STALKSTATE_Advancing), m_fMoveOuterRadius(0.0f), m_fMoveInnerRadius(0.0f), m_fMinStalkRadius(130.0f) {
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

TAIStateFeralStalk::~TAIStateFeralStalk() // FUNCTION: SHH 0x10df75e0 // FUNCTION: SHH360 0x82b09c40
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}









bool TAIStateFeralStalk::Initialize(TAI* pAI) // FUNCTION: SHH 0x10df7640 // FUNCTION: SHH360 0x82b0a868
{
	if (!Parent::Initialize(pAI))
	{
		return false;
	}

	RefreshCustomData();

	return true;
}











void TAIStateFeralStalk::RefreshCustomData() // FUNCTION: SHH 0x10df7670 // FUNCTION: SHH360 0x82b0a7c0
{
	if (!m_pAI)
		return;



	m_bRetreatEnabled = true;




	TAIDB_AttributeSetRecord* pFeralAttribDB = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(m_pAI->GetAttributes()->Get_AttributeSetID());

	if (pFeralAttribDB)
	{
		const TXMLCustomField* pFieldInnerRadius = pFeralAttribDB->GetCustomField(TIDStringLiteral("InnerStalkRadius"));
		if (pFieldInnerRadius)
		{
			m_fMinStalkRadius = pFieldInnerRadius->GetAsFloat();
		}
	}
}









void TAIStateFeralStalk::Uninitialize() // FUNCTION: SHH 0x10df7780 // FUNCTION: SHH360 0x82b09c88
{
	Parent::Uninitialize();
}










void TAIStateFeralStalk::Update() // FUNCTION: SHH 0x10df77a0 // FUNCTION: SHH360 0x82b0a3b8
{
	ASSERT(m_fInnerRadius < m_fOuterRadius);

	if (m_eStateStatus != STATESTATUS_Complete)
	{
		DetermineStalkState();
		StalkEnemy();
	}
}

void TAIStateFeralStalk::DetermineStalkState() // FUNCTION: SHH 0x10df7800 // FUNCTION: SHH360 0x82b09c90
{


	float fDistanceToEnemy = m_pAI->GetBrain()->Get_DistanceToEnemy();

	switch (m_state)
	{
	case STALKSTATE_Stalking:
		m_fMoveOuterRadius = m_fOuterRadius;
		m_fMoveInnerRadius = m_fMinStalkRadius;
		if (fDistanceToEnemy > m_fMoveOuterRadius)
			m_state = STALKSTATE_Advancing;
		else if (IsRetreatEnabled() && fDistanceToEnemy < m_fMoveInnerRadius)
			m_state = STALKSTATE_Retreating;
		break;








	case STALKSTATE_Advancing:
		m_fMoveInnerRadius = m_fInnerRadius;
		m_fMoveOuterRadius = m_fOuterRadius - (m_fOuterRadius - m_fMoveInnerRadius) * 0.5f;
		if (fDistanceToEnemy < m_fMoveInnerRadius)
		{
			if (IsRetreatEnabled())
				m_state = STALKSTATE_Retreating;
			else
				m_state = STALKSTATE_Stalking;
		}
		else if (fDistanceToEnemy < m_fMoveOuterRadius)
			m_state = STALKSTATE_Stalking;
		break;









	case STALKSTATE_Retreating:
		m_fMoveOuterRadius = m_fOuterRadius;
		m_fMoveInnerRadius = m_fInnerRadius;
		if (!IsRetreatEnabled() || fDistanceToEnemy > m_fMoveInnerRadius)
			m_state = STALKSTATE_Stalking;
		else if (fDistanceToEnemy > m_fMoveOuterRadius)
			m_state = STALKSTATE_Advancing;
		break;


	default:

		ASSERTMSG(0, "State out of range!");
	}
}

void TAIStateFeralStalk::UpdateMotionChangeTime() // FUNCTION: SHH 0x10df7a50 // FUNCTION: SHH360 0x82b09df8
{
	float fMinTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMin();
	float fMaxTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMax();

	m_fNextMotionChangeTime = TAITools::GetElapsedTime() + TGO::RandInRange(fMinTime, fMaxTime);
}

void TAIStateFeralStalk::StalkEnemy() // FUNCTION: SHH 0x10df7ac0 // FUNCTION: SHH360 0x82b09f20
{
	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();

	if (m_pAI->GetBrain()->Get_DistanceToEnemy() < m_fMoveInnerRadius && IsRetreatEnabled())
	{
		if (eStalkMode != STALK_Retreat)
		{
			TVector vRetreatDir = GetStalkModeDirection(STALK_Retreat);
			static const float aAngles[4] = { 0.0f, -1.57079637f, -1.047f, -0.785398185f };
			for (unsigned int iAngle = 0; iAngle < 4; ++iAngle)
			{
				TVector vRetreatDirMod(vRetreatDir);
				vRetreatDirMod.RotateAroundVector(TVector::UNITY, aAngles[iAngle]);
				if (IsStalkDirectionValid(m_pAI->GetPosition(), vRetreatDirMod, 18.0f, 120.0f))
				{
					m_vRetreatDir = vRetreatDirMod;
					eStalkMode = STALK_Retreat;
					m_pAI->GetBrain()->Set_StalkMode(eStalkMode);
					return;
				}
			}

			vRetreatDir = GetStalkModeDirection(STALK_Approach);
			for (unsigned int iAngle = 1; iAngle < 4; ++iAngle)
			{
				TVector vRetreatDirMod(vRetreatDir);
				vRetreatDirMod.RotateAroundVector(TVector::UNITY, aAngles[iAngle]);
				if (IsStalkDirectionValid(m_pAI->GetPosition(), vRetreatDirMod, 18.0f, 240.0f))
				{
					m_vRetreatDir = vRetreatDirMod;
					eStalkMode = STALK_Retreat;
					m_pAI->GetBrain()->Set_StalkMode(eStalkMode);
					return;
				}
			}
		}
		else
		{
			bool bGoodAngle = true;
			const TVector& vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();
			if (vTargetPos.IsNonZero())
			{
				if ((m_vRetreatDir ^ (vTargetPos - m_pAI->GetPosition()).Normal()) > 0.7f)
					bGoodAngle = false;
			}
			if (bGoodAngle && IsStalkDirectionValid(m_pAI->GetPosition(), m_vRetreatDir, 18.0f, 72.0f))
				return;
		}
	}

	if (m_pAI->GetBrain()->Get_DistanceToEnemy() > m_fMoveOuterRadius)
	{
		eStalkMode = STALK_Approach;
	}
	else if (eStalkMode != STALK_Retreat || m_pAI->GetBrain()->Get_DistanceToEnemy() > m_fMoveInnerRadius)
	{
		if (m_pAI->GetBrain()->Get_PreferredStalkDirection() != STALK_None)
		{
			eStalkMode = m_pAI->GetBrain()->Get_PreferredStalkDirection();
			m_pAI->GetBrain()->Set_PreferredStalkDirection(STALK_None);
			UpdateMotionChangeTime();
		}
		else if (eStalkMode != STALK_Right && eStalkMode != STALK_Left)
		{
			eStalkMode = TGO::RandInt(2) ? STALK_Right : STALK_Left;
			UpdateMotionChangeTime();
		}
#ifdef _XBOX
		else if (m_fNextMotionChangeTime <= TAITools::GetElapsedTime())
#else
		else if (TAITools::GetElapsedTime() >= m_fNextMotionChangeTime)
#endif
		{
			eStalkMode = (eStalkMode == STALK_Right) ? STALK_Left : STALK_Right;
			UpdateMotionChangeTime();
		}
	}

	if (eStalkMode != STALK_Retreat)
		StalkAttemptMove(eStalkMode, 40.0f, 18.0f);
	else
		m_pAI->GetBrain()->Set_StalkMode(STALK_Idle);

	if (m_pAI->GetBrain()->Get_StalkMode() != eStalkMode)
		UpdateMotionChangeTime();
}





































































bool TAIStateFeralStalk::IsStalkDirectionValid(const TVector& origin, const TVector& dir, float height, float length) // FUNCTION: SHH 0x10df8160 // FUNCTION: SHH360 0x82b0a428
{
	if (!Parent::IsStalkDirectionValid(origin, dir, height, length))
	{
		return false;
	}



	const TArray<unsigned int>& dFriendlies = m_pAI->GetWorkingMemory()->GetCachedFriendlies(m_pAI);
	for (unsigned int i = 0; i < dFriendlies.Length(); ++i)
	{
		unsigned int hFriendly = dFriendlies.At(i);
		ICharacter* pFriendly = TAITools::FastCharacterCast(hFriendly);
		if (pFriendly)
		{
			TVector vToFriendly = pFriendly->Mtx_GetPosition() - m_pAI->GetPosition();
			TVector vToFriendlyDir = vToFriendly.Normal();
			if ((vToFriendlyDir ^ dir) > 0.8f)
			{
				float fMinDistance = m_pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f + length;
				fMinDistance *= fMinDistance;
				if (vToFriendly.LengthSquared() < fMinDistance)
				{
					return false;
				}
			}
		}
	}


	return true;
}









TAIStateBase* TAIStateFeralStalk::Clone() // FUNCTION: SHH 0x10df82e0 // FUNCTION: SHH360 0x82b09e50
{
	TAIStateFeralStalk* pState = new TAIStateFeralStalk;


	return pState;
}








void TAIStateFeralStalk::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10df8360 // FUNCTION: SHH360 0x82b0a8c8
{
	switch (m_state)
	{
	case STALKSTATE_Advancing:
		debugText.Add("State: Advancing");
		break;
	case STALKSTATE_Retreating:
		debugText.Add("State: Retreating");
		break;
	case STALKSTATE_Stalking:
		debugText.Add("State: Stalking");
		break;
	}

	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();
	switch (eStalkMode)
	{
	case STALK_Left:
		debugText.Add("Stalk: Left");
		break;
	case STALK_Right:
		debugText.Add("Stalk: Right");
		break;
	case STALK_Approach:
		debugText.Add("Stalk: Approach");
		break;
	case STALK_Retreat:
		debugText.Add("Stalk: Retreat");
		break;
	case STALK_Idle:
		debugText.Add("Stalk: Idle");
		break;
	}

	TRnd3DPrim::Line(m_pAI->GetPosition(), m_pAI->GetPosition() + m_vRetreatDir * 72.0f, 1.0f, TRGB(1.0f, 0.0f, 0.0f), false, -1);
}




// FUNCTION: SHH 0x10df8ca0 ??_GTAIStateFeralStalk@@UAEPAXI@Z // FUNCTION: SHH360 0x82b09eb0
// FUNCTION: SHH 0x10df8ce0 ?GetCustomField@TXMLCustomFieldContainer@@QAEPBUTXMLCustomField@@ABUTIDString@@@Z // FUNCTION: SHH360 0x82b0a748
// FUNCTION: SHH 0x10df8da0 ?GetAsRef@?$TMap@IUTXMLCustomField@@@@QAEAAUTXMLCustomField@@ABI@Z // FUNCTION: SHH360 0x82b0a5e8
// FUNCTION: SHH 0x115d65a0 ??__Fs_default@?1??GetAsRef@?$TMap@IUTXMLCustomField@@@@QAEAAUTXMLCustomField@@ABI@Z@YAXXZ // FUNCTION: SHH360 0x832e06d0

// FUNCTION: SHH360 0x82b09b68 ?GetAsFloat@TXMLCustomField@@QBAMXZ
// FUNCTION: SHH360 0x82b09bb8 ?Get_PreferredStalkDirection@TAIBrain@@QBA?AW4EAIStalkMode@@XZ
// FUNCTION: SHH360 0x82b09bc0 ?Set_PreferredStalkDirection@TAIBrain@@QAAXW4EAIStalkMode@@@Z
// FUNCTION: SHH360 0x82b0a388 ?Contains@?$TMap@IUTXMLCustomField@@@@QBA_NABI@Z

#ifdef _XBOX
// FUNCTION: SHH360 0x82b09ea8 ?Data@?$TArray@I@@QAAPAIXZ
template unsigned int* TArray<unsigned int>::Data();
#endif
