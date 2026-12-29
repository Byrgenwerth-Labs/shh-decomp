// include: c:\slayer\PC
#include "AIStateSequence.h"
#include "StdDynArray.hpp"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "GObjects/GameCharState.h"
#include "GObjects/CharScriptImplement.h"
#include "../GScriptCore/ScriptCharacter.h"
#include "../GScriptCore/Scripting.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#ifdef _XBOX
#include "StdBitField.h"
#endif






























TAIStateSequence::TAIStateSequence() // FUNCTION: SHH 0x106d6ed0 // FUNCTION: SHH360 0x82666f98
	: m_iCurrentTask(-1), m_bModeLegacy(false)
{
	// The retail constructor enables legacy mode after member initialization.
	m_bModeLegacy = true;
}
TAIStateSequence::~TAIStateSequence() // FUNCTION: SHH 0x106d6f40 // FUNCTION: SHH360 0x82667020
{
}
// FUNCTION: SHH 0x106d79e0 ??_GTAIStateSequence@@UAEPAXI@Z // FUNCTION: SHH360 0x82667448








bool TAIStateSequence::Initialize(TAI* pAI) // FUNCTION: SHH 0x106d6fc0 // FUNCTION: SHH360 0x82666878
{
	if (!Parent::Initialize(pAI))
	{
		return false;
	}





	return true;
}








void TAIStateSequence::Uninitialize() // FUNCTION: SHH 0x106d6ff0 // FUNCTION: SHH360 0x826668a8
{
	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Unset);

	Parent::Uninitialize();
}































void TAIStateSequence::Update() // FUNCTION: SHH 0x106d7020 // STUB: SHH360 0x82667080
{

	TStateSequenceTask currentTask;




	// Retail initializes these sequence parameters even though this update path leaves them unused.
	short seqIndex = -1;
	float fTweenTime = 0.0f;
	int nSkipTicks = 0;

	if (m_eStateStatus != STATESTATUS_Complete)
	{


		if (m_eStateStatus != STATESTATUS_Ready)
		{
			return;
		}

		switch (m_pAI->GetBrain()->Get_SequenceStatus())
		{


		case SEQSTATUS_Set:













































			if (!m_bModeLegacy)
			{
				m_eStateStatus = STATESTATUS_Complete;
				return;
			}
			else
			{





				if (m_dTasks.Length() == 0)
				{
					return;
				}



				currentTask = m_dTasks[m_iCurrentTask];





				if (currentTask.m_bAutoDetect)
				{
					scripting::TSequence* pSeq = m_pAI->m_pCharacter->pState->GetCurrentSequence();
					if (pSeq && pSeq->GetSeqIndex() != currentTask.m_seqIndex)
					{
						if (!StartSequenceTask(m_iCurrentTask + 1))
						{



							m_eStateStatus = STATESTATUS_Complete;

							return;
						}
					}


					return;
				}
				else
				{


					return;
				}
			}

			break;





		case SEQSTATUS_Unset:
			if (!m_bModeLegacy)
			{
				m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);

			}






			else if (m_dTasks.Length() == 0)
			{
				m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);
			}



			// Retail repeats the empty-list test after the branch above.
			else if (m_dTasks.Length() == 0)
			{
				m_eStateStatus = STATESTATUS_Complete;
			}


			else
			{
				StartSequenceTask(0);
			}
			break;
		}
	}

}














TAIStateBase* TAIStateSequence::Clone() // FUNCTION: SHH 0x106d71f0 // FUNCTION: SHH360 0x826671d8
{
	TAIStateSequence* pState = new TAIStateSequence;


	return pState;
}
void TAIStateSequence::InsureSequenceRunning(short seqIndex, float fTweenTime, unsigned int nSkip) // FUNCTION: SHH 0x106d7270 // FUNCTION: SHH360 0x82666be8
{
	const scripting::TSequenceMapping& seqMap = m_pAI->m_pCharacter->m_script->GetMySequence(seqIndex);

	if (!seqMap.IsValid())
	{



		ASSERTMSG(0, "TAIStateSequence::Update(): The sequence could not be found.");
		m_eStateStatus = STATESTATUS_Failed;
		return;
	}

	if (m_currentSeqIndex != seqIndex)
	{
		if (m_pAI->m_pCharacter->pState->GetCurrentSequence() != seqMap.GetSequence())
		{


			m_pAI->m_pCharacter->TriggerToSequence(seqMap.GetSequence(), fTweenTime, nSkip, false, 1.0f);

			m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);
			m_currentSeqIndex = seqIndex;
		}
	}
}




bool TAIStateSequence::StartSequenceTask(unsigned int iTask) // FUNCTION: SHH 0x106d73f0 // FUNCTION: SHH360 0x82666cd8
{
	if (iTask >= (unsigned int)m_dTasks.Length())
		return false;



	TStateSequenceTask& task = m_dTasks.At(iTask);


	const scripting::TSequenceMapping& seqMap = m_pAI->m_pCharacter->m_script->GetMySequence(task.m_seqIndex);

	if (!seqMap.IsValid())
	{
		ASSERTMSG(0, "TAIStateSequence::Update(): The sequence could not be found.");
		m_eStateStatus = STATESTATUS_Failed;
		return false;
	}



	m_pAI->m_pCharacter->TriggerToSequence(seqMap.GetSequence(), task.m_fTweenTime, task.m_nSkip, false, 1.0f);



	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Set);



	m_iCurrentTask = iTask;
	return true;
}









void TAIStateSequence::AddSequenceTask(const char* sequenceName, float fTweenTime, unsigned int nSkip, bool bDetectComplete) // FUNCTION: SHH 0x106d7570 // FUNCTION: SHH360 0x826676e8
{


	short seqIndex = (short)m_pAI->m_pCharacter->m_script->FindSequenceIndex(sequenceName);
	if (seqIndex < 0)
	{

		ASSERTMSG(0, TString("TAIStateSequence::SetSequenceInfo: %s is not a valid sequence for this character.", sequenceName));
		m_eStateStatus = STATESTATUS_Failed;
		return;
	}

	AddSequenceTask(seqIndex, fTweenTime, nSkip, bDetectComplete);
}


void TAIStateSequence::AddSequenceTask(short seqIndex, float fTweenTime, unsigned int nSkip, bool bDetectComplete) // FUNCTION: SHH 0x106d76a0 // FUNCTION: SHH360 0x82667680
{
	TStateSequenceTask newTask;

	newTask.m_seqIndex = seqIndex;
	newTask.m_fTweenTime = fTweenTime;
	newTask.m_nSkip = nSkip;
	newTask.m_bAutoDetect = bDetectComplete;


	m_dTasks.Add(newTask);


	m_eStateStatus = STATESTATUS_Ready;

	m_pAI->GetBrain()->Set_SequenceStatus(SEQSTATUS_Unset);
}









bool TAIStateSequence::IsCommitted() // FUNCTION: SHH 0x106d7710 // FUNCTION: SHH360 0x82666a60
{
	return m_pAI->m_pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted);
}

// FUNCTION: SHH 0x106d7970 ??1TAIStateBase@@UAE@XZ

// FUNCTION: SHH 0x106d7a20 ??0?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAE@XZ // FUNCTION: SHH360 0x826668c0
template TArray<TAIStateSequence::TStateSequenceTask>::TArray();
// FUNCTION: SHH 0x106d7aa0 ??1?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAE@XZ // FUNCTION: SHH360 0x82666dc8
template TArray<TAIStateSequence::TStateSequenceTask>::~TArray();
// FUNCTION: SHH 0x106d7bb0 ?OnHeapSwitch@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEXXZ // FUNCTION: SHH360 0x82666918
template void TArray<TAIStateSequence::TStateSequenceTask>::OnHeapSwitch();
// FUNCTION: SHH 0x106d7bf0 ?OnHeapReset@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEXXZ // FUNCTION: SHH360 0x82666e40
template void TArray<TAIStateSequence::TStateSequenceTask>::OnHeapReset();
// FUNCTION: SHH 0x106d7cd0 ?Add@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEHABUTStateSequenceTask@TAIStateSequence@@@Z // FUNCTION: SHH360 0x82667570
template int TArray<TAIStateSequence::TStateSequenceTask>::Add(TAIStateSequence::TStateSequenceTask const&);
// FUNCTION: SHH 0x106d7e90 ?At@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEAAUTStateSequenceTask@TAIStateSequence@@H@Z // FUNCTION: SHH360 0x82666970
template TAIStateSequence::TStateSequenceTask& TArray<TAIStateSequence::TStateSequenceTask>::At(int);
// FUNCTION: SHH 0x106d7f80 ?Expand@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@AAEXH@Z // FUNCTION: SHH360 0x826674c8
template void TArray<TAIStateSequence::TStateSequenceTask>::Expand(int);
// FUNCTION: SHH 0x106d8020 ?MoveToNewBuffer@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@AAEXXZ // FUNCTION: SHH360 0x82667230
template void TArray<TAIStateSequence::TStateSequenceTask>::MoveToNewBuffer();
// FUNCTION: SHH 0x106d8110 ?SetAllocLength@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEXH@Z // FUNCTION: SHH360 0x826672e0
template void TArray<TAIStateSequence::TStateSequenceTask>::SetAllocLength(int);
// FUNCTION: SHH 0x106d8360 ?Allocate@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@CAPAUTStateSequenceTask@TAIStateSequence@@H@Z // FUNCTION: SHH360 0x826669f8
template TAIStateSequence::TStateSequenceTask* TArray<TAIStateSequence::TStateSequenceTask>::Allocate(int);
// FUNCTION: SHH 0x106d83b0 ?Erase@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAEXPAUTStateSequenceTask@TAIStateSequence@@0@Z // FUNCTION: SHH360 0x82666a90
template void TArray<TAIStateSequence::TStateSequenceTask>::Erase(TAIStateSequence::TStateSequenceTask*, TAIStateSequence::TStateSequenceTask*);
// FUNCTION: SHH 0x106d7e50 ??_G?$TArray@UTStateSequenceTask@TAIStateSequence@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82666ea8

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82666848 ?Get_SequenceStatus@TAIBrain@@QBA?AW4EAISeqStatus@@XZ
// FUNCTION: SHH360 0x82666850 ??0TStateSequenceTask@TAIStateSequence@@QAA@XZ
// FUNCTION: SHH360 0x82666860 ?IsValid@TSequenceMapping@scripting@@QBA_NXZ
// FUNCTION: SHH360 0x82666938 ?Length@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QBAHXZ
// FUNCTION: SHH360 0x82666940 ?IsPtrType@?$type_utils@UTStateSequenceTask@TAIStateSequence@@@@SA_NXZ
// FUNCTION: SHH360 0x82666948 ?IsInGlobalHeap@?$type_utils@UTStateSequenceTask@TAIStateSequence@@@@SA_NABUTStateSequenceTask@TAIStateSequence@@@Z
// FUNCTION: SHH360 0x82666950 ?Begin@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAAPAUTStateSequenceTask@TAIStateSequence@@XZ
// FUNCTION: SHH360 0x82666958 ?End@?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAAPAUTStateSequenceTask@TAIStateSequence@@XZ
// FUNCTION: SHH360 0x82666a20 ??$DestroyOpt@PAUTStateSequenceTask@TAIStateSequence@@@detail@opt@@YAXPAUTStateSequenceTask@TAIStateSequence@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82666a28 ??$placement_new@UTStateSequenceTask@TAIStateSequence@@U12@@@YAPAUTStateSequenceTask@TAIStateSequence@@PAXABU01@@Z
// FUNCTION: SHH360 0x82666a80 ??A?$TArray@UTStateSequenceTask@TAIStateSequence@@@@QAAAAUTStateSequenceTask@TAIStateSequence@@H@Z
// FUNCTION: SHH360 0x82666a88 ??$Destroy@PAUTStateSequenceTask@TAIStateSequence@@@opt@@YAXPAUTStateSequenceTask@TAIStateSequence@@0@Z
// FUNCTION: SHH360 0x82666b58 ??$UninitializedCopyOpt@PAUTStateSequenceTask@TAIStateSequence@@PAU12@@detail@opt@@YAXPAUTStateSequenceTask@TAIStateSequence@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82666ba0 ??$MoveOpt@PAUTStateSequenceTask@TAIStateSequence@@PAU12@@detail@opt@@YAXPAUTStateSequenceTask@TAIStateSequence@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82666ef8 ??$UninitializedCopy@PAUTStateSequenceTask@TAIStateSequence@@PAU12@@opt@@YAXPAUTStateSequenceTask@TAIStateSequence@@00@Z
// FUNCTION: SHH360 0x82666f48 ??$Move@PAUTStateSequenceTask@TAIStateSequence@@PAU12@@opt@@YAXPAUTStateSequenceTask@TAIStateSequence@@00@Z
