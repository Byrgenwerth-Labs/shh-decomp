#include "SHV_AISensorEnemyVisiblePosition.h"
#include "AI.h"
#include "GO.h"
#include "SHV_AIDatabaseSHV.h"
#include "../../SrcCore/GCore/AIWeaponTools.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "StdCollision.h"
#undef GetObject
#include "GCoreReal.h"

















TAISensorEnemyVisiblePosition::TAISensorEnemyVisiblePosition() // FUNCTION: SHH 0x10df9e20 // FUNCTION: SHH360 0x82b0b410
{

}

TAISensorEnemyVisiblePosition::~TAISensorEnemyVisiblePosition() // FUNCTION: SHH 0x10df9e40 // FUNCTION: SHH360 0x82b0b450
{

}

void TAISensorEnemyVisiblePosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10df9e60 // FUNCTION: SHH360 0x82b0b460
{
	Parent::InitSensor(eSensorType, pAI);
}

void TAISensorEnemyVisiblePosition::ResetPosition() // FUNCTION: SHH 0x10df9e80 // FUNCTION: SHH360 0x82b0b468
{
	m_bVisiblePositionValid = false;
}

bool TAISensorEnemyVisiblePosition::UpdateSensor() // FUNCTION: SHH 0x10df9ea0 // FUNCTION: SHH360 0x82b0b4d8
{


	if (!TAIWeaponTools::CanShoot(m_pAI))
	{
		m_bVisiblePositionValid = false;
		return false;
	}



	if (!m_pAI->GetBrain()->Get_TargetObject())
	{
		m_bVisiblePositionValid = false;
		return false;
	}



	if (!m_pAI->GetBrain()->Get_TargetVisibleRecently())
	{
		m_bVisiblePositionValid = false;
		return false;
	}

	IObject* pTarget = TGO::GetObject(m_pAI->GetBrain()->Get_TargetObject(), false);


	if (!pTarget)
	{
		m_pAI->GetBrain()->Set_TargetObject(0);
		m_bVisiblePositionValid = false;
		return false;
	}



	if (m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
	{
		m_vEnemyVisibleFrom = m_pAI->GetPosition();
		m_bVisiblePositionValid = true;
		return false;
	}



	float fSightDist = m_pAI->GetSightRange();
	if (m_pAI->GetBrain()->Get_DistanceToEnemy() > fSightDist * fSightDist)
	{
		m_bVisiblePositionValid = false;
		return false;
	}





	unsigned int nIterations = static_cast<TAIDB_ConstantsRecordSHV*>(TAIDatabaseMgr::GetInstance()->GetConstantsRecord())->m_nIterationsForEnemyVisiblePosition;

	const TVector& vPos = m_pAI->GetPosition();

	const TVector& vRight = m_pAI->m_pCharacter->Mtx_GetWorld().rz % TVector::UNITY;
	TCollision coll;
	TVector vFrom;
	IObject* pHitObject = 0;
	TArray<IObject*> dummyIgnoreList;

	for (unsigned int iIteration = 1; iIteration <= nIterations; ++iIteration)
	{

		float fDist = float(iIteration * GCORE_REAL(36.0) + GCORE_REAL(48.0));

		for (unsigned int iSide = 0; iSide < 2; ++iSide)
		{
			vFrom = vPos + (vRight * fDist) * (iSide == 0 ? 1.0f : -1.0f);
#ifdef _XBOX
			if (TAITools::CanMoveTo(m_pAI, vFrom))
#else
			if (TAITools::CanMoveTo(m_pAI, vFrom, 6.0f))
#endif
			{
				if (TAITools::TargetVisibleFrom(m_pAI, &vFrom, 0, 0, 0))
				{
					if (m_pAI->IsWalkable(vFrom, 0, true, 0.0f))
					{
						m_vEnemyVisibleFrom = vFrom;
						m_bVisiblePositionValid = true;
						return true;
					}
				}
			}
		}
	}


	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dfa6c0 ??_GTAISensorEnemyVisiblePosition@@UAEPAXI@Z // FUNCTION: SHH360 0x82b0b478
