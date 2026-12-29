#include "AIStateBase.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIWorldState.h"
#include "AIHintDefines.h"
#include "IAIHint.h"
#include "AI.h"
#include "GO.h"
#include "StdAssert.h"



























TAIStateBase::TAIStateBase() // FUNCTION: SHH 0x106d5340 // FUNCTION: SHH360 0x826657a8
	: m_eStateStatus(STATESTATUS_NotReady), m_pAI(0), m_fActivationTime(0.0f), m_eStateType(STATE_INVALID) {

}









bool TAIStateBase::Initialize(TAI* pAI) // FUNCTION: SHH 0x106d53d0 // FUNCTION: SHH360 0x826658c8
{
	ASSERTMSG(pAI != 0, "TAIStateBase::Initialize(): Invalid AI ptr.");



	m_pAI = pAI;

	m_eStateStatus = STATESTATUS_Ready;

	pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Unset);
	m_fActivationTime = TAITools::GetElapsedTime();
	return true;
}









void TAIStateBase::Uninitialize() // FUNCTION: SHH 0x106d54a0 // FUNCTION: SHH360 0x82665958
{
	m_pAI = 0;
	m_eStateStatus = STATESTATUS_NotReady;
	m_fActivationTime = 0.0f;
}










void TAIStateBase::NotifyActionComplete() // FUNCTION: SHH 0x106d54d0 // FUNCTION: SHH360 0x82665978
{


	m_eStateStatus = STATESTATUS_Complete;
}









void TAIStateBase::NotifyHintOfDeparture() // FUNCTION: SHH 0x106d54f0 // FUNCTION: SHH360 0x82665998
{
	TAIWorldStateProperty* pProp = m_pAI->GetWorldState()->GetWSProp(WSK_UsingNode);
	if (!pProp || !pProp->m_hWSValue)

		pProp = m_pAI->GetWorldState()->GetWSProp(WSK_AtNode);


	if (pProp && pProp->m_hWSValue)
	{
		IAIHint* pHint = rtti_cast<IAIHint>(TGO::GetObject(pProp->m_hWSValue, false));
		if (pHint)

			pHint->HandleDeparture(m_pAI);
	}

}









void TAIStateBase::OnMapUnload() // FUNCTION: SHH 0x106d5590 // FUNCTION: SHH360 0x82665988
{
	m_eStateStatus = STATESTATUS_Complete;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106d5640 ??_ETAIStateBase@@UAEPAXI@Z // FUNCTION: SHH360 0x82665858

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x826657a0 ?Set_SequenceStatus@TAIBrain@@QAAXW4EAISeqStatus@@@Z
// FUNCTION: SHH360 0x82665810 ??1TAIStateBase@@UAA@XZ
