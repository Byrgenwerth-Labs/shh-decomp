#include "AISquadMgr.h"
#include "StdDynArray.hpp"
#include "AISquad.h"
#include "AITools.h"
#include "GCoreTimers.h"
#include "AIDatabase.h"
#include "AIAttributes.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"



























TAISquadMgr::TAISquadMgr() // FUNCTION: SHH 0x106e3a80 // FUNCTION: SHH360 0x82670040
{
	m_nNumSquads = 0;
	m_iNextSquadToUpdate = 0;
	m_fSquadRegenRate = 1.0f;
	m_fNextSquadRegenTime = 0.0f;
}

TAISquadMgr::~TAISquadMgr() // FUNCTION: SHH 0x106e3b10 // FUNCTION: SHH360 0x82670240
{
	DeleteSquads();
}

void TAISquadMgr::DeleteSquads() // FUNCTION: SHH 0x106e3b80 // FUNCTION: SHH360 0x826700d8
{
	for (TAISquad** unk1 = m_dSquads.Begin(); unk1 != m_dSquads.End(); unk1++)
	{
		TAISquad* unk2 = *unk1;
		if (unk2)
		{
			delete unk2;
		}
	}
	m_dSquads.Clear();
	m_nNumSquads = 0;
	m_fNextSquadRegenTime = 0.0f;
	m_fSquadRegenRate = 1.0f;
	m_iNextSquadToUpdate = 0;
}


void TAISquadMgr::Initialize() // FUNCTION: SHH 0x106e3c40 // FUNCTION: SHH360 0x82670190
{
	DeleteSquads();
}

void TAISquadMgr::Update() // FUNCTION: SHH 0x106e3c60 // FUNCTION: SHH360 0x82670990
{
	unsigned int iSquad;
	TAISquad* pSquad;























	for (iSquad = m_iNextSquadToUpdate; iSquad < m_nNumSquads; ++iSquad)
	{
		pSquad = m_dSquads[m_iNextSquadToUpdate++];

		if (m_iNextSquadToUpdate >= m_nNumSquads)
		{
			m_iNextSquadToUpdate = 0;
		}

		if (pSquad && pSquad->Update())
		{
			break;
		}
	}

	if (m_iNextSquadToUpdate >= m_nNumSquads)
	{
		m_iNextSquadToUpdate = 0;
	}

#ifdef _XBOX
	if (m_fNextSquadRegenTime < TAITools::GetElapsedTime())
#else
	if (TAITools::GetElapsedTime() > m_fNextSquadRegenTime)
#endif
	{
		for (iSquad = 0; iSquad < m_nNumSquads; ++iSquad)
		{
			pSquad = m_dSquads.At(iSquad);
			if (pSquad->IsSquadEngaged() || !pSquad->SquadCompletedUpdate())
			{
				return;
			}
		}




		GCORE_PUSH_TIMER("_RegenSquads");
		GenerateSquads();
		GCORE_POP_TIMER();
		m_fNextSquadRegenTime = TAITools::GetElapsedTime() + m_fSquadRegenRate;
	}

}

TAISquad* TAISquadMgr::FindSquad(unsigned int squadID) // FUNCTION: SHH 0x106e3db0 // FUNCTION: SHH360 0x8266fb50
{
	TAISquad* unk2;
	unsigned int unk1;
	for (unk1 = 0; unk1 < m_nNumSquads; unk1++)
	{
		unk2 = m_dSquads.At(unk1);
		if (unk2)
		{
			if (unk2->GetSquadID() == squadID)
			{
				return unk2;
			}
		}
	}
	return 0;
}
















void TAISquadMgr::GenerateSquads() // FUNCTION: SHH 0x106e3e10 // FUNCTION: SHH360 0x826703e0
{
	float fSquadBoundWidth = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fSquadBoundWidth;
	float fSquadBoundHeight = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fSquadBoundHeight;
	TBoundBox aiSquadBound(
#ifdef _XBOX
		TVector(-fSquadBoundWidth * 0.5f, 0.0f, -fSquadBoundWidth * 0.5f),
		TVector(fSquadBoundWidth * 0.5f, fSquadBoundHeight, fSquadBoundWidth * 0.5f)
#else
		TVector(-fSquadBoundWidth * 0.5, 0.0f, -fSquadBoundWidth * 0.5),
		TVector(fSquadBoundWidth * 0.5, fSquadBoundHeight, fSquadBoundWidth * 0.5)
#endif
	);

	TArray<IObject*> dCharacters;
	IObject::Object_QueryList(dCharacters, ICharacter::GetClassScriptDef(), true);

	ICharacter* pCharacter;
	TAI* pAI;

	m_nNumSquads = 0;

	for (unsigned int iChar = 0; iChar < (unsigned int)dCharacters.Length(); iChar++)
	{
		pCharacter = static_cast<ICharacter*>(dCharacters[iChar]);
		if (pCharacter->Ghosted() || pCharacter->WaitingForDeletion() || TAITools::CharacterIsDead(pCharacter))
		{
			continue;
		}

		if (!pCharacter->IsAIControlled())
		{
			continue;
		}

		pAI = pCharacter->GetAI();
		if (!pAI)
		{
			continue;
		}

		if (!pAI->GetAttributes()->Get_CanJoinSquads())
		{
			continue;
		}

		if (IStandard->base.pIF->pDynamicParams->armageddon)
		{
			continue;
		}

		if (!pAI->GetBrain()->Get_SensesOn())
		{
			continue;
		}

		if (pAI->GetBrain()->Get_ActivitySetID() == -1)
		{
			continue;
		}

		if (pAI->GetAttributes()->HasNoActivities())
		{
			continue;
		}

		aiSquadBound.m_vMin += pAI->GetPosition();
		aiSquadBound.m_vMax += pAI->GetPosition();

		unsigned int squadID = -1;

		for (unsigned int iSquad = 0; iSquad < m_nNumSquads; iSquad++)
		{
			TAISquad* pSquad = m_dSquads[iSquad];
			if (!pSquad || pSquad->GetSquadID() == -1)
			{
				continue;
			}

			if (pSquad->GetCharClass() == CHARCLASS_INVALID)
			{
				continue;
			}

			if (pAI->GetAttributes()->Get_CharacterStance(pSquad->GetCharClass()) != STANCE_Like)
			{
				continue;
			}

			if (pSquad->GetNumSquadMembers() > 0)
			{
				bool bBadStance = false;
				const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();
				for (unsigned int iMember = 0; iMember < (unsigned int)dSquadMembers.Length(); iMember++)
				{
					if (dSquadMembers[iMember]->GetAttributes()->Get_CharacterStance(pAI->GetAttributes()->Get_CharClass()) != STANCE_Like)
					{
						bBadStance = true;
						break;
					}
				}
				if (bBadStance)
				{
					continue;
				}
			}

			if (pSquad->OverlapsSquad(aiSquadBound))
			{
				if (squadID == -1)
				{
					pSquad->AddSquadMember(pAI, aiSquadBound);
					squadID = pSquad->GetSquadID();
				}
				else
				{
					TAISquad* pMergeIntoSquad = FindSquad(squadID);
					if (pMergeIntoSquad)
					{
						pMergeIntoSquad->MergeSquad(pSquad);
					}
				}
			}
		}

		if (squadID == -1)
		{
			if ((unsigned int)m_dSquads.Length() == m_nNumSquads)
			{
				m_dSquads.Add(TAISquad::AllocateSquad());
			}

			TAISquad* pNewSquad = m_dSquads[m_nNumSquads];
			pNewSquad->Initialize(m_nNumSquads, pAI->GetAttributes()->Get_CharClass());
			pNewSquad->AddSquadMember(pAI, aiSquadBound);
			m_nNumSquads++;
		}

		aiSquadBound.m_vMin -= pAI->GetPosition();
		aiSquadBound.m_vMax -= pAI->GetPosition();
	}

	for (unsigned int iSquad = 0; iSquad < m_nNumSquads; iSquad++)
	{
		TAISquad* pSquad = m_dSquads[iSquad];
		if (pSquad)
		{
			pSquad->InitActivities();
		}
	}
}














































































































































































unsigned int TAISquadMgr::GetSquadID(TAI* pAI) const // FUNCTION: SHH 0x106e47f0 // FUNCTION: SHH360 0x8266fc18
{
	for (int i = 0; i < m_dSquads.Length(); i++)
	{
		TAISquad* pSquad = m_dSquads.At(i);
		if (pSquad->IsSquadMember(pAI))
		{
			return pSquad->GetSquadID();
		}
	}
	return -1;
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x106e4be0 ??_ETAISquadMgr@@UAEPAXI@Z // FUNCTION: SHH360 0x82670370

// FUNCTION: SHH 0x106e4ce0 ??0?$TArray@PAUTAISquad@@@@QAE@XZ // FUNCTION: SHH360 0x8266f7d0
template TArray<TAISquad*>::TArray();
// FUNCTION: SHH 0x106e4d60 ??1?$TArray@PAUTAISquad@@@@UAE@XZ // FUNCTION: SHH360 0x8266fd20
template TArray<TAISquad*>::~TArray();
// FUNCTION: SHH 0x106e4e50 ?Clear@?$TArray@PAUTAISquad@@@@QAEXXZ // FUNCTION: SHH360 0x8266fd98
template void TArray<TAISquad*>::Clear();
// FUNCTION: SHH 0x106e4ed0 ?OnHeapSwitch@?$TArray@PAUTAISquad@@@@UAEXXZ // FUNCTION: SHH360 0x8266f828
template void TArray<TAISquad*>::OnHeapSwitch();
// FUNCTION: SHH 0x106e4f10 ?OnHeapReset@?$TArray@PAUTAISquad@@@@UAEXXZ // FUNCTION: SHH360 0x8266fde0
template void TArray<TAISquad*>::OnHeapReset();
// FUNCTION: SHH 0x106e4fd0 ?Add@?$TArray@PAUTAISquad@@@@QAEHABQAUTAISquad@@@Z // FUNCTION: SHH360 0x82670290
template int TArray<TAISquad*>::Add(TAISquad* const&);
// FUNCTION: SHH 0x106e5130 ??_G?$TArray@PAUTAISquad@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8266fe48
// FUNCTION: SHH 0x106e5170 ?At@?$TArray@PAUTAISquad@@@@QAEAAPAUTAISquad@@H@Z // FUNCTION: SHH360 0x8266f880
template TAISquad*& TArray<TAISquad*>::At(int);
// FUNCTION: SHH 0x106e5260 ?At@?$TArray@PAUTAISquad@@@@QBEABQAUTAISquad@@H@Z // FUNCTION: SHH360 0x8266f908
template TAISquad* const& TArray<TAISquad*>::At(int)const ;
// FUNCTION: SHH 0x106e5350 ?Expand@?$TArray@PAUTAISquad@@@@AAEXH@Z // FUNCTION: SHH360 0x82670198
template void TArray<TAISquad*>::Expand(int);
// FUNCTION: SHH 0x106e53f0 ?MoveToNewBuffer@?$TArray@PAUTAISquad@@@@AAEXXZ // FUNCTION: SHH360 0x8266fe98
template void TArray<TAISquad*>::MoveToNewBuffer();
// FUNCTION: SHH 0x106e54a0 ?SetAllocLength@?$TArray@PAUTAISquad@@@@QAEXH@Z // FUNCTION: SHH360 0x8266ff28
template void TArray<TAISquad*>::SetAllocLength(int);
// FUNCTION: SHH 0x106e5650 ?Allocate@?$TArray@PAUTAISquad@@@@CAPAPAUTAISquad@@H@Z // FUNCTION: SHH360 0x8266f990
template TAISquad** TArray<TAISquad*>::Allocate(int);
// FUNCTION: SHH 0x106e56a0 ?Erase@?$TArray@PAUTAISquad@@@@QAEXPAPAUTAISquad@@0@Z // FUNCTION: SHH360 0x8266fa88
template void TArray<TAISquad*>::Erase(TAISquad**, TAISquad**);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8266f728 ?Get_CanJoinSquads@TAIAttributes@@QAA_NXZ
// FUNCTION: SHH360 0x8266f730 ?GetCharClass@TAISquad@@QBA?AW4EAICharClass@@XZ
// FUNCTION: SHH360 0x8266f738 ?SquadCompletedUpdate@TAISquad@@QBA_NXZ
// FUNCTION: SHH360 0x8266f7c0 ?Get_ActivitySetID@TAIBrain@@QBAIXZ
// FUNCTION: SHH360 0x8266f7c8 ?Get_SensesOn@TAIBrain@@QBA_NXZ
// FUNCTION: SHH360 0x8266f848 ?Length@?$TArray@PAUTAISquad@@@@QBAHXZ
// FUNCTION: SHH360 0x8266f850 ?Begin@?$TArray@PAUTAISquad@@@@QAAPAPAUTAISquad@@XZ
// FUNCTION: SHH360 0x8266f858 ?End@?$TArray@PAUTAISquad@@@@QAAPAPAUTAISquad@@XZ
// FUNCTION: SHH360 0x8266f870 ?IsPtrType@?$type_utils@PAUTAISquad@@@@SA_NXZ
// FUNCTION: SHH360 0x8266f878 ?IsInGlobalHeap@?$type_utils@PAUTAISquad@@@@SA_NPBUTAISquad@@@Z
// FUNCTION: SHH360 0x8266f9b8 ??$DestroyOpt@PAPAUTAISquad@@@detail@opt@@YAXPAPAUTAISquad@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8266f9c0 ??$UninitializedCopyOpt@PAPAUTAISquad@@PAPAU1@@detail@opt@@YAXPAPAUTAISquad@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8266f9e8 ??$MoveOpt@PAUTAISquad@@@detail@opt@@YAXPAPAUTAISquad@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8266fa08 ?IsSquadMember@TAISquad@@QAA_NPAUTAI@@@Z
// FUNCTION: SHH360 0x8266fa48 ??A?$TArray@PAUTAISquad@@@@QAAAAPAUTAISquad@@H@Z
// FUNCTION: SHH360 0x8266fa58 ??$Destroy@PAPAUTAISquad@@@opt@@YAXPAPAUTAISquad@@0@Z
// FUNCTION: SHH360 0x8266fa60 ??$UninitializedCopy@PAPAUTAISquad@@PAPAU1@@opt@@YAXPAPAUTAISquad@@00@Z
// FUNCTION: SHH360 0x8266fb30 ??$Move@PAPAUTAISquad@@PAPAU1@@opt@@YAXPAPAUTAISquad@@00@Z
