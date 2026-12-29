#include "AISensorLostTarget.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "AITarget.h"


























TAISensorLostTarget::TAISensorLostTarget() : m_bLostTarget(false) // FUNCTION: SHH 0x10691500 // FUNCTION: SHH360 0x82639cf8
{

}

TAISensorLostTarget::~TAISensorLostTarget() // FUNCTION: SHH 0x10691530 // FUNCTION: SHH360 0x82639d40
{

}










void TAISensorLostTarget::Load() // FUNCTION: SHH 0x10691550 // FUNCTION: SHH360 0x82639d50
{

}

void TAISensorLostTarget::Save() // FUNCTION: SHH 0x10691560 // FUNCTION: SHH360 0x82639d58
{

}










bool TAISensorLostTarget::UpdateSensor() // FUNCTION: SHH 0x10691570 // FUNCTION: SHH360 0x82639ed8
{


	if (!Parent::UpdateSensor())
	{
		return false;
	}

	// Only a character target can be lost.

	if (m_pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{

		UpdateTargetStatus(false);
		return false;
	}

	// A squad-tracked target is lost once nobody in the squad can see it.
	if ((m_pAI->GetBrain()->Get_TargetTrackFlags() & TGTTRACK_Squad) > 0)
	{
		if (!TAITools::CanMySquadSeeTarget(m_pAI, m_pAI->GetBrain()->Get_TargetType()))
		{
			UpdateTargetStatus(true);
			return false;
		}
		else
		{
			UpdateTargetStatus(false);
			return false;
		}
	}











	// Still seen or heard well enough.
	if (m_pAI->GetBrain()->Get_TargetVisibilityConfidence() > 0.5 || m_pAI->GetBrain()->Get_TargetAudibilityConfidence() > 0.5)
	{
		UpdateTargetStatus(false);
		return false;
	}


	if (m_bLostTarget)
		return false;
	UpdateTargetStatus(true);
	return true;
}










void TAISensorLostTarget::UpdateTargetStatus(bool bLost) // FUNCTION: SHH 0x106916c0 // FUNCTION: SHH360 0x82639dc0
{
	if (!bLost)
	{
		// Normal tracking resumes as soon as the target is found again.

		unsigned int dwTrackFlags = m_pAI->GetBrain()->Get_TargetTrackFlags();
		dwTrackFlags |= TGTTRACK_Normal;
		m_pAI->GetBrain()->Set_TargetTrackFlags(dwTrackFlags);
	}

	if (bLost == m_bLostTarget)
	{
		return;
	}







	m_bLostTarget = bLost;

	if (bLost)
	{
		TVector vLastKnownPos = m_pAI->GetBrain()->Get_TargetPosition();
		m_pAI->GetBrain()->Set_TargetLostPosition(vLastKnownPos);
		m_pAI->GetBrain()->Set_TargetLostTime(TAITools::GetElapsedTime());

		unsigned int dwTrackFlags = m_pAI->GetBrain()->Get_TargetTrackFlags();
		dwTrackFlags &= ~TGTTRACK_Normal;
		m_pAI->GetBrain()->Set_TargetTrackFlags(dwTrackFlags);
















		AI_DEBUG_MSG(32, m_pAI, "Senses", TString("I lost track of my target."));
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106919a0 ??_GTAISensorLostTarget@@UAEPAXI@Z // FUNCTION: SHH360 0x82639d60

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82639cc8 ?Set_TargetLostPosition@TAIBrain@@QAAXABUTVector@@@Z
// FUNCTION: SHH360 0x82639ce0 ?Set_TargetLostTime@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x82639ce8 ?Get_TargetVisibilityConfidence@TAIBrain@@QBAMXZ
// FUNCTION: SHH360 0x82639cf0 ?Get_TargetAudibilityConfidence@TAIBrain@@QBAMXZ
