#include "SHV_AISensorPartnerIsInCombat.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIGoalBase.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "GO.h"



























TAISensorPartnerIsInCombat::TAISensorPartnerIsInCombat() // FUNCTION: SHH 0x10dfedd0 // FUNCTION: SHH360 0x82b0d9b8
{
	m_nFleeDesireMemFactID = static_cast<unsigned int>(-1);
}









bool TAISensorPartnerIsInCombat::UpdateSensor() // FUNCTION: SHH 0x10dfee00 // FUNCTION: SHH360 0x82b0dbb8
{
	bool bIsInCombat = false;
	unsigned int hPartner = m_pAI->GetBrain()->Get_PrimaryPartner();
	if (!hPartner)
	{
		if (!TAITools::ShouldAttack(m_pAI, TGO::GetPlayer()->GetID(), true))
		{
			hPartner = TGO::GetPlayer()->GetID();
		}
	}

	if (hPartner)
	{
		ICharacter* pPartnerChar = TAITools::FastCharacterCast(hPartner);
		if (pPartnerChar)
		{
			static TIDString s_idsIsInCombat = TIDStringLiteral("IsInCombat");
			pPartnerChar->m_script->Script_ExecuteScript(s_idsIsInCombat, &bIsInCombat);
		}
	}

	if (bIsInCombat)
		CreateFleeDesire();
	else
		ClearFleeDesire();

	return false;



}









void TAISensorPartnerIsInCombat::CreateFleeDesire() // FUNCTION: SHH 0x10dfef40 // FUNCTION: SHH360 0x82b0da08
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Flee, 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFact)
	{
		pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
		pFact->SetDesireType(DESIRE_Flee, 1.0f);
		m_nFleeDesireMemFactID = pFact->GetFactID();
	}
}









void TAISensorPartnerIsInCombat::ClearFleeDesire() // FUNCTION: SHH 0x10dff040 // FUNCTION: SHH360 0x82b0dac0
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Desire, 1.0f);
	factQuery.SetDesireType(DESIRE_Flee, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFact(factQuery);

	m_nFleeDesireMemFactID = static_cast<unsigned int>(-1);

	if (m_pAI->GetBrain()->Get_CurrentGoal() &&
		m_pAI->GetBrain()->Get_CurrentGoal()->GetGoalType() == GOALTYPE_Flee)
	{
		m_pAI->GetBrain()->Set_SelectAction(true);
	}
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x10dff250 ??_ETAISensorPartnerIsInCombat@@UAEPAXI@Z // FUNCTION: SHH360 0x82b0db68

// FUNCTION: SHH360 0x82b0d9b0 ?Get_PrimaryPartner@TAIBrain@@QBAIXZ
// FUNCTION: SHH360 0x82b0da00 ??1TAISensorPartnerIsInCombat@@UAA@XZ

// FUNCTION: SHH360 0x832e0728 static ??__Fs_idsIsInCombat@?O@??UpdateSensor@TAISensorPartnerIsInCombat@@UAA_NXZ@YAXXZ
