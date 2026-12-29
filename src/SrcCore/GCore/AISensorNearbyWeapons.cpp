#include "AISensorNearbyWeapons.h"
#include "AIWorldState.h"
#include "StdDynArray.hpp"
#include "GObjects/AI.h"
#include "AIAttributes.h"
#include "AIWorkingMemory.h"
#include "GObjects/GO.h"
#include "GObjects/IWeapon.h"
#include "AITools.h"
#include "GObjects/IObject.h"



















TAISensorNearbyWeapons::TAISensorNearbyWeapons() // FUNCTION: SHH 0x10692050 // FUNCTION: SHH360 0x8263a3a0
{

}

TAISensorNearbyWeapons::~TAISensorNearbyWeapons() // FUNCTION: SHH 0x106920b0 // FUNCTION: SHH360 0x8263a3e0
{

}









bool TAISensorNearbyWeapons::UpdateSensor() // FUNCTION: SHH 0x10692110 // FUNCTION: SHH360 0x8263a878
{
#ifdef _XBOX
	static TArray<IObject*> dListTemp;
	dListTemp.Reserve(8);
#else
	m_dNearbyWeapons.Reserve(8);
#endif
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Knowledge, 1.0f);
	factQuery.SetKnowledgeType(KNOWLEDGE_WeaponItem, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
	TProximity sightProximity(m_pAI->GetPosition(), m_pAI->GetAttributes()->Get_SightRadius());
#ifdef _XBOX
	TGO::List_GetNearObject(dListTemp, sightProximity, IWeapon::GetClassScriptDef(), true, (unsigned int)-1, false);
	FilterWeapons(dListTemp);
	CreateWeaponMemoryFacts(dListTemp);
	dListTemp.Clear();
#else
	TGO::List_GetNearObject(m_dNearbyWeapons, sightProximity, IWeapon::GetClassScriptDef(), true, (unsigned int)-1, false);
	FilterWeapons(m_dNearbyWeapons);
	CreateWeaponMemoryFacts(m_dNearbyWeapons);
	m_dNearbyWeapons.Clear();
#endif
	return true;


}






void TAISensorNearbyWeapons::CreateWeaponMemoryFacts(const TArray<IObject *>& dList) // FUNCTION: SHH 0x106922c0 // FUNCTION: SHH360 0x8263a450
{
	IObject* pWeapon = 0;
	float fMaxDistSq = 0.0f;
	float fDistSq = 0.0f;
	unsigned int iWeapon;

	// The farthest weapon sets the scale for the confidence of the others.

	for (iWeapon = 0; iWeapon < dList.Length(); ++iWeapon)
	{
		pWeapon = dList.At(iWeapon);
		fDistSq = (pWeapon->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();
		if (fDistSq > fMaxDistSq)
		{
			fMaxDistSq = fDistSq;
		}
	}

	// Nearer weapons are remembered with more confidence.

	for (iWeapon = 0; iWeapon < dList.Length(); ++iWeapon)
	{
		pWeapon = dList.At(iWeapon);
		fDistSq = (pWeapon->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();

		TAIWMFact* pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Knowledge);
		if (pFact)
		{
			pFact->SetKnowledgeType(KNOWLEDGE_WeaponItem, 1.0f);
			pFact->SetTargetObject(pWeapon->GetID(), 1.0f);
			pFact->SetPos(pWeapon->Mtx_GetPosition(), (fMaxDistSq - fDistSq) / fMaxDistSq);
			pFact->SetUpdateTime(TAITools::GetElapsedTime());
		}
	}
}










void TAISensorNearbyWeapons::FilterWeapons(TArray<IObject *>& dList) // FUNCTION: SHH 0x106924a0 // FUNCTION: SHH360 0x8263a680
{
	IWeapon* pWeapon = 0;

	for (IObject** it = dList.Begin(); it != dList.End(); ++it)
	{


		pWeapon = static_cast<IWeapon*>(*it);

		float fSenseDistSq = m_pAI->GetAttributes()->Get_HintSenseDistance_Other();
		fSenseDistSq *= fSenseDistSq;

		if ((pWeapon->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared() > fSenseDistSq)
		{
			dList.Erase(it--);
			continue;
		}


		// Retail checks for a null weapon after the distance test.
		if (!pWeapon || pWeapon->GetOwnerID() != 0)
		{
			dList.Erase(it--);
			continue;
		}
		TVector vToGunActual = pWeapon->Mtx_GetPosition() - m_pAI->GetPosition();
		TVector vToGunProjected;
		m_pAI->GetOrientationPlane().ProjectVector(vToGunProjected, vToGunActual);
		if ((vToGunActual.Normal() ^ vToGunProjected.Normal()) < 0.8f)
			continue;

#ifdef _XBOX
		if (!TAITools::CanMoveTo(m_pAI, pWeapon->Mtx_GetPosition()))
#else
		if (!TAITools::CanMoveTo(m_pAI, pWeapon->Mtx_GetPosition(), 6.0f))
#endif
		{
			dList.Erase(it--);
			continue;
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106928c0 ??_ETAISensorNearbyWeapons@@UAEPAXI@Z // FUNCTION: SHH360 0x8263a3f0

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8263a678 ?Erase@?$TArray@PAUIObject@@@@QAAXPAPAUIObject@@@Z

// FUNCTION: SHH360 0x832df030 static ??__FdListTemp@?1??UpdateSensor@TAISensorNearbyWeapons@@UAA_NXZ@YAXXZ
