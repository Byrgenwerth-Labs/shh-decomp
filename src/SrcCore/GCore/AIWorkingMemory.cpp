// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#include <Slayer\standard\StdPool.h>
#else
#include "Slayer/standard/StdBitField.h"
#include "Slayer/standard/StdPool.h"
#endif
// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "StdAssert.h"
#include "StdMemory.h"
#include "GObjects/AI.h"
#include "GObjects/GO.h"
#include "AIDatabase.h"
#include <float.h>
#include "IAIHint.h"
#include "IContainmentRegion.h"
#include "AIBrain.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "GCoreReal.h"



























TAIWMFact::TAIWMFact() // FUNCTION: SHH 0x10619cd0 // FUNCTION: SHH360 0x825e3770
	: m_eFactType(FACT_INVALID), m_factFlags(0), m_hSourceObject(0), m_hTargetObject(0),
	  m_eNodeType(NODETYPE_INVALID), m_eHintType(HINTTYPE_INVALID), m_eDesireType(DESIRE_INVALID),
	  m_eTaskType(TASK_INVALID), m_eKnowledgeType(KNOWLEDGE_INVALID), m_index(-1),
	  m_bitsFactMask(), m_updateTime(0.0), m_isDeleted(false)
{
	m_factStimulus.m_eStimulusType = STIMTYPE_INVALID;
	m_factStimulus.m_stimulationDecreaseTime = 0.0f;
	m_factStimulus.m_stimulusID = (unsigned int)-1;
	m_factDamage.m_eDamageType = DAMAGETYPE_INVALID;
	m_factDamage.m_damageDir.Set(0.0f, 0.0f, 0.0f);
	m_factDamage.m_damageAmount = 0.0f;
	m_bitsFactMask.Clear();
}




TAIWMFact::~TAIWMFact() // FUNCTION: SHH 0x10619e50 // FUNCTION: SHH360 0x825e1eb8
{
}













void TAIWMFact::Save() // FUNCTION: SHH 0x10619e70 // FUNCTION: SHH360 0x825e1ec8
{
}

void TAIWMFact::Load() // FUNCTION: SHH 0x10619e80 // FUNCTION: SHH360 0x825e1ed0
{
}









void TAIWMFact::MarkForDeletion() // FUNCTION: SHH 0x10619e90 // FUNCTION: SHH360 0x825e1ed8
{
	m_isDeleted = true;
}










bool TAIWMFact::MatchesQuery(const TAIWMFact& factQuery) // FUNCTION: SHH 0x10619eb0 // FUNCTION: SHH360 0x825e3870
{


	if (m_isDeleted)
	{
		return false;
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_FactID))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_FactID)) || (m_factID != factQuery.GetFactID()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_FactType))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_FactType)) || (m_eFactType != factQuery.GetFactType()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_FactFlags))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_FactFlags)) || ((m_factFlags & factQuery.GetFactFlags()) != factQuery.GetFactFlags()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_SourceObject))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_SourceObject)) || (m_hSourceObject != factQuery.GetSourceObject()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_TargetObject))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_TargetObject)) || (m_hTargetObject != factQuery.GetTargetObject()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_HintType))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_HintType)) || (m_eHintType != factQuery.GetHintType()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_DesireType))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_DesireType)) || (m_eDesireType != factQuery.GetDesireType()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_TaskType))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_TaskType)) || (m_eTaskType != factQuery.GetTaskType()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_KnowledgeType))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_KnowledgeType)) || (m_eKnowledgeType != factQuery.GetKnowledgeType()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_DangerType))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_DangerType)) || (m_eDangerType != factQuery.GetDangerType()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_Stimulus))
	{
		if (!m_bitsFactMask.IsSet(FACTMASK_Stimulus))
		{
			return false;
		}

		EAIStimulusType eStimulusType;
		unsigned int stimulusID;

		factQuery.GetStimulus(&eStimulusType, &stimulusID);

		if ((eStimulusType != STIMTYPE_INVALID) && (eStimulusType != m_factStimulus.m_eStimulusType))
		{
			return false;
		}

		if ((stimulusID != (unsigned int)-1) && (stimulusID != m_factStimulus.m_stimulusID))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_Damage))
	{
		if (!m_bitsFactMask.IsSet(FACTMASK_Damage))
		{
			return false;
		}

		EAIDamageType eDamageType;
		float fDamageAmount;

		factQuery.GetDamage(&eDamageType, &fDamageAmount, 0);

		if (m_factDamage.m_eDamageType != eDamageType)
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_Index))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_Index)) || (m_index != factQuery.GetIndex()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_Position))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_Position)) || (m_pos != factQuery.GetPos()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_Direction))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_Direction)) || (m_dir != factQuery.GetDir()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_Radius))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_Radius)) || (m_radius != factQuery.GetRadius()))
		{
			return false;
		}
	}

	if (factQuery.m_bitsFactMask.IsSet(FACTMASK_Time))
	{
		if ((!m_bitsFactMask.IsSet(FACTMASK_Time)) || (m_time != factQuery.GetTime()))
		{
			return false;
		}
	}

	return true;
}



























































float TAIWMFact::GetConfidence(TAIWMFact::EAIFactMask eFactMask) const // FUNCTION: SHH 0x1061a3f0 // FUNCTION: SHH360 0x825e2508
{
	if (eFactMask < 0 || eFactMask >= FACTMASK_Count)
	{
		ASSERTMSG(0, "TAIWMFact::GetConfidence: Invalid FactMask!");
		return 0.0f;
	}

	ASSERTMSG(m_bitsFactMask.IsSet( eFactMask ), "TAIWMFact::GetConfidence: FactMask not set!");
	return m_confidences[eFactMask];
}









void TAIWMFact::SetConfidence(TAIWMFact::EAIFactMask eFactMask, float confidence) // FUNCTION: SHH 0x1061a530 // FUNCTION: SHH360 0x825e25f0
{
	if (eFactMask < 0 || eFactMask >= FACTMASK_Count)
	{
		ASSERTMSG(0, "TAIWMFact::GetConfidence: Invalid FactMask!");
		return;
	}

	ASSERTMSG(m_bitsFactMask.IsSet( eFactMask ), "TAIWMFact::GetConfidence: FactMask not set!");
	m_confidences[eFactMask] = confidence;
}










void TAIWMFact::SetFactType(EAIMemoryFactType eFactType, float confidence) // FUNCTION: SHH 0x1061a670 // FUNCTION: SHH360 0x825e26e0
{
	m_eFactType = eFactType;
	m_confidences[FACTMASK_FactType] = confidence;
	m_bitsFactMask.Set(FACTMASK_FactType);
}



void TAIWMFact::SetFactID(unsigned int eFactID, float confidence) // FUNCTION: SHH 0x1061a6b0 // FUNCTION: SHH360 0x825e26f8
{
	m_factID = eFactID;
	m_confidences[FACTMASK_FactID] = confidence;
	m_bitsFactMask.Set(FACTMASK_FactID);
}



void TAIWMFact::SetFactFlags(unsigned int factFlags, float confidence) // FUNCTION: SHH 0x1061a6f0 // FUNCTION: SHH360 0x825e2710
{
	m_factFlags = factFlags;
	m_confidences[FACTMASK_FactFlags] = confidence;
	m_bitsFactMask.Set(FACTMASK_FactFlags);
}



void TAIWMFact::SetSourceObject(unsigned int hSourceObject, float confidence) // FUNCTION: SHH 0x1061a730 // FUNCTION: SHH360 0x825e2728
{
	m_hSourceObject = hSourceObject;
	m_confidences[FACTMASK_SourceObject] = confidence;
	m_bitsFactMask.Set(FACTMASK_SourceObject);
}



void TAIWMFact::SetTargetObject(unsigned int hTargetObject, float confidence) // FUNCTION: SHH 0x1061a770 // FUNCTION: SHH360 0x825e2740
{
	m_hTargetObject = hTargetObject;
	m_confidences[FACTMASK_TargetObject] = confidence;
	m_bitsFactMask.Set(FACTMASK_TargetObject);
}



void TAIWMFact::SetHintType(EAIHintType eHintType, float confidence) // FUNCTION: SHH 0x1061a7b0 // FUNCTION: SHH360 0x825e2758
{
	m_eHintType = eHintType;
	m_confidences[FACTMASK_HintType] = confidence;
	m_bitsFactMask.Set(FACTMASK_HintType);
}



void TAIWMFact::SetNodeType(EAINodeType eNodeType, float confidence) // FUNCTION: SHH 0x1061a7f0 // FUNCTION: SHH360 0x825e2770
{
	m_eNodeType = eNodeType;
	m_confidences[FACTMASK_NodeType] = confidence;
	m_bitsFactMask.Set(FACTMASK_NodeType);
}



void TAIWMFact::SetDesireType(EAIMemoryFactDesire eDesireType, float confidence) // FUNCTION: SHH 0x1061a830 // FUNCTION: SHH360 0x825e2788
{
	m_eDesireType = eDesireType;
	m_confidences[FACTMASK_DesireType] = confidence;
	m_bitsFactMask.Set(FACTMASK_DesireType);
}



void TAIWMFact::SetTaskType(EAIMemoryFactTask eTaskType, float confidence) // FUNCTION: SHH 0x1061a870 // FUNCTION: SHH360 0x825e27a0
{
	m_eTaskType = eTaskType;
	m_confidences[FACTMASK_TaskType] = confidence;
	m_bitsFactMask.Set(FACTMASK_TaskType);
}



void TAIWMFact::SetKnowledgeType(EAIMemoryFactKnowledge eKnowledgeType, float confidence) // FUNCTION: SHH 0x1061a8b0 // FUNCTION: SHH360 0x825e27b8
{
	m_eKnowledgeType = eKnowledgeType;
	m_confidences[FACTMASK_KnowledgeType] = confidence;
	m_bitsFactMask.Set(FACTMASK_KnowledgeType);
}



void TAIWMFact::SetDangerType(EAIDangerType eDangerType, float confidence) // FUNCTION: SHH 0x1061a8f0 // FUNCTION: SHH360 0x825e27d0
{
	m_eDangerType = eDangerType;
	m_confidences[FACTMASK_DangerType] = confidence;
	m_bitsFactMask.Set(FACTMASK_DangerType);
}



void TAIWMFact::SetAmbushEventType(EAIAmbushEventType eAmbushType, float confidence) // FUNCTION: SHH 0x1061a930 // FUNCTION: SHH360 0x825e27e8
{
	m_eAmbushEventType = eAmbushType;
	m_confidences[FACTMASK_AmbushEventType] = confidence;
	m_bitsFactMask.Set(FACTMASK_AmbushEventType);
}



void TAIWMFact::SetStimulus(EAIStimulusType eStimulusType, unsigned int stimulusID, float confidence) // FUNCTION: SHH 0x1061a970 // FUNCTION: SHH360 0x825e2800
{
	m_factStimulus.m_eStimulusType = eStimulusType;
	m_factStimulus.m_stimulusID = stimulusID;
	m_confidences[FACTMASK_Stimulus] = confidence;
	m_bitsFactMask.Set(FACTMASK_Stimulus);
}




void TAIWMFact::SetDamage(EAIDamageType eDamageType, float fDamageAmount, const TVector& vDamageDir, float confidence) // FUNCTION: SHH 0x1061a9b0 // FUNCTION: SHH360 0x825e2820
{
	m_factDamage.m_eDamageType = eDamageType;
	m_factDamage.m_damageAmount = fDamageAmount;
	m_factDamage.m_damageDir = vDamageDir;
	m_confidences[FACTMASK_Damage] = confidence;
	m_bitsFactMask.Set(FACTMASK_Damage);
}




void TAIWMFact::SetIndex(int index, float confidence) // FUNCTION: SHH 0x1061aa20 // FUNCTION: SHH360 0x825e2850
{
	m_index = index;
	m_confidences[FACTMASK_Index] = confidence;
	m_bitsFactMask.Set(FACTMASK_Index);
}



void TAIWMFact::SetPos(const TVector& pos, float confidence) // FUNCTION: SHH 0x1061aa60 // FUNCTION: SHH360 0x825e2868
{
	m_pos = pos;
	m_confidences[FACTMASK_Position] = confidence;
	m_bitsFactMask.Set(FACTMASK_Position);
}



void TAIWMFact::SetDir(const TVector& dir, float confidence) // FUNCTION: SHH 0x1061aab0 // FUNCTION: SHH360 0x825e2890
{
	m_dir = dir;
	m_confidences[FACTMASK_Direction] = confidence;
	m_bitsFactMask.Set(FACTMASK_Direction);
}



void TAIWMFact::SetRadius(float radius, float confidence) // FUNCTION: SHH 0x1061ab00 // FUNCTION: SHH360 0x825e28b8
{
	m_radius = radius;
	m_confidences[FACTMASK_Radius] = confidence;
	m_bitsFactMask.Set(FACTMASK_Radius);
}



void TAIWMFact::SetTime(double time, float confidence) // FUNCTION: SHH 0x1061ab40 // FUNCTION: SHH360 0x825e28d0
{
	m_time = time;
	m_confidences[FACTMASK_Time] = confidence;
	m_bitsFactMask.Set(FACTMASK_Time);
}



void TAIWMFact::SetStimulationDecreaseTime(double time) // FUNCTION: SHH 0x1061ab80 // FUNCTION: SHH360 0x825e1ee8
{
	m_factStimulus.m_stimulationDecreaseTime = (float)time;
}










EAIMemoryFactType TAIWMFact::GetFactType() const // FUNCTION: SHH 0x1061aba0 // FUNCTION: SHH360 0x825e28e8
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_FactType ), "TAIWMFact::GetFactType: Type not set!");
	return m_eFactType;
}



unsigned int TAIWMFact::GetFactID() const // FUNCTION: SHH 0x1061ac50 // FUNCTION: SHH360 0x825e2978
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_FactID ), "TAIWMFact::GetFactID: ID not set!");
	return m_factID;
}



unsigned int TAIWMFact::GetFactFlags() const // FUNCTION: SHH 0x1061ad00 // FUNCTION: SHH360 0x825e2a08
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_FactFlags ), "TAIWMFact::GetFactFlags: FactFlags not set!");
	return m_factFlags;
}



unsigned int TAIWMFact::GetSourceObject() const // FUNCTION: SHH 0x1061adb0 // FUNCTION: SHH360 0x825e2a98
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_SourceObject ), "TAIWMFact::GetSourceObject: Source Object not set!");
	return m_hSourceObject;
}



unsigned int TAIWMFact::GetTargetObject() const // FUNCTION: SHH 0x1061ae60 // FUNCTION: SHH360 0x825e2b28
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_TargetObject ), "TAIWMFact::GetTargetObject: Target Object not set!");
	return m_hTargetObject;
}



EAIHintType TAIWMFact::GetHintType() const // FUNCTION: SHH 0x1061af10 // FUNCTION: SHH360 0x825e2bb8
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_HintType ), "TAIWMFact::GetHintType: HintType not set!");
	return m_eHintType;
}



EAINodeType TAIWMFact::GetNodeType() const // FUNCTION: SHH 0x1061afc0 // FUNCTION: SHH360 0x825e2c48
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_NodeType ), "TAIWMFact::GetNodeType: NodeType not set!");
	return m_eNodeType;
}



EAIMemoryFactDesire TAIWMFact::GetDesireType() const // FUNCTION: SHH 0x1061b070 // FUNCTION: SHH360 0x825e2cd8
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_DesireType ), "TAIWMFact::GetDesireType: DesireType not set!");
	return m_eDesireType;
}



EAIMemoryFactTask TAIWMFact::GetTaskType() const // FUNCTION: SHH 0x1061b120 // FUNCTION: SHH360 0x825e2d68
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_TaskType ), "TAIWMFact::GetTaskType: TaskType not set!");
	return m_eTaskType;
}



EAIMemoryFactKnowledge TAIWMFact::GetKnowledgeType() const // FUNCTION: SHH 0x1061b1d0 // FUNCTION: SHH360 0x825e2df8
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_KnowledgeType ), "TAIWMFact::GetKnowledgeType: KnowledgeType not set!");
	return m_eKnowledgeType;
}

EAIDangerType TAIWMFact::GetDangerType() const // FUNCTION: SHH 0x1061b280 // FUNCTION: SHH360 0x825e2e88
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_DangerType ), "TAIWMFact::GetDangerType: DangerType not set!");
	return m_eDangerType;
}

EAIAmbushEventType TAIWMFact::GetAmbushEventType() const // FUNCTION: SHH 0x1061b330 // FUNCTION: SHH360 0x825e2f18
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_AmbushEventType ), "TAIWMFact::GetAmbushEventType: AmbushEventType not set!");
	return m_eAmbushEventType;
}



void TAIWMFact::GetStimulus(EAIStimulusType* pStimulusType, unsigned int* pStimulusID) const // FUNCTION: SHH 0x1061b3e0 // FUNCTION: SHH360 0x825e2fa8
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Stimulus ), "TAIWMFact::GetStimulus: Stimulus not set!");
	if (pStimulusType)
	{
		*pStimulusType = m_factStimulus.m_eStimulusType;
	}
	if (pStimulusID)
	{
		*pStimulusID = m_factStimulus.m_stimulusID;
	}
}





void TAIWMFact::GetDamage(EAIDamageType* pDamageType, float* pDamageAmount, TVector* pDamageDir) const // FUNCTION: SHH 0x1061b4b0 // FUNCTION: SHH360 0x825e3048
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Damage ), "TAIWMFact::GetDamage: Damage not set!");
	if (pDamageType)
	{
		*pDamageType = m_factDamage.m_eDamageType;
	}
	if (pDamageAmount)
	{
		*pDamageAmount = m_factDamage.m_damageAmount;
	}
	if (pDamageDir)
	{
		*pDamageDir = m_factDamage.m_damageDir;
	}
}






int TAIWMFact::GetIndex() const // FUNCTION: SHH 0x1061b5b0 // FUNCTION: SHH360 0x825e3108
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Index ), "TAIWMFact::GetIndex: Index not set!");
	return m_index;
}



const TVector& TAIWMFact::GetPos() const // FUNCTION: SHH 0x1061b660 // FUNCTION: SHH360 0x825e3198
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Position ), "TAIWMFact::GetPos: Position not set!");
	return m_pos;
}



const TVector& TAIWMFact::GetDir() const // FUNCTION: SHH 0x1061b710 // FUNCTION: SHH360 0x825e3228
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Direction ), "TAIWMFact::GetDir: Direction not set!");
	return m_dir;
}



float TAIWMFact::GetRadius() const // FUNCTION: SHH 0x1061b7d0 // FUNCTION: SHH360 0x825e32b8
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Radius ), "TAIWMFact::GetRadius: Radius not set!");
	return m_radius;
}



double TAIWMFact::GetTime() const // FUNCTION: SHH 0x1061b890 // FUNCTION: SHH360 0x825e3348
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Time ), "TAIWMFact::GetTime: Time not set!");
	return m_time;
}



















TAIWorkingMemory::TAIWorkingMemory() // FUNCTION: SHH 0x1061b950 // FUNCTION: SHH360 0x825e4bf0
	: m_nextUnusedFactID(0), m_bGarbageExists(false), m_bCharFactsDirty(false)
{
	m_pdWMFacts = &m_dWMFacts;
}

TAIWorkingMemory::~TAIWorkingMemory() // FUNCTION: SHH 0x1061ba00 // FUNCTION: SHH360 0x825e4ed8
{
	ResetWorkingMemory();
}












void TAIWorkingMemory::ResetWorkingMemory() // FUNCTION: SHH 0x1061bac0 // FUNCTION: SHH360 0x825e4cf0
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		m_factPool.Free(pFact);
	}
	m_dWMFacts.Reset();
	m_bGarbageExists = false;
	m_dCachedEnemies.Reset();
	m_dCachedFriendlies.Reset();
	m_nextUnusedFactID = 0;
}












void TAIWorkingMemory::Save() // FUNCTION: SHH 0x1061bb50 // FUNCTION: SHH360 0x825e1ef8
{
}

void TAIWorkingMemory::Load() // FUNCTION: SHH 0x1061bb60 // FUNCTION: SHH360 0x825e1f00
{
}












TAIWMFact* TAIWorkingMemory::CreateWMFact(EAIMemoryFactType eFactType) // FUNCTION: SHH 0x1061bb70 // FUNCTION: SHH360 0x825e52d0
{
	Mem_PushCategory("AI_AI_MEMCAT_WORKINGMEMORY", MEMORYGROUP_PROGRAMMING);
	TAIWMFact* pFact = m_factPool.Alloc();
	if (pFact)
	{
		pFact->SetFactType(eFactType, 1.0f);
		pFact->SetFactID(m_nextUnusedFactID, 1.0f);
		++m_nextUnusedFactID;
		m_dWMFacts.Add(pFact);
		EventFactCreated(pFact);
	}
	Mem_PopCategory("AI_AI_MEMCAT_WORKINGMEMORY");
	return pFact;
}















void TAIWorkingMemory::ClearWMFact(const TAIWMFact& factQuery) // FUNCTION: SHH 0x1061bc10 // FUNCTION: SHH360 0x825e3cd8
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			EventFactDeleted(pFact);
			pFact->MarkForDeletion();
			m_bGarbageExists = true;
			break;
		}
	}
}












void TAIWorkingMemory::ClearWMFact(TAIWMFact* pFactRemove) // FUNCTION: SHH 0x1061bc90 // FUNCTION: SHH360 0x825e3d80
{
	EventFactDeleted(pFactRemove);
	pFactRemove->MarkForDeletion();
	m_bGarbageExists = true;
}









void TAIWorkingMemory::ClearWMFacts(const TAIWMFact& factQuery) // FUNCTION: SHH 0x1061bcc0 // FUNCTION: SHH360 0x825e3dc8
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			EventFactDeleted(pFact);
			pFact->MarkForDeletion();
			m_bGarbageExists = true;
		}
	}
}










void TAIWorkingMemory::CollectGarbage() // FUNCTION: SHH 0x1061bd40 // FUNCTION: SHH360 0x825e4f68
{
	if (!m_bGarbageExists)
	{
		return;
	}
	TAIWMFact* pFact;
	TAIWMFact** itFact = m_dWMFacts.Begin();
	while (itFact != m_dWMFacts.End())
	{
		pFact = *itFact;
		if (pFact->IsDeleted())
		{
			m_factPool.Free(pFact);
			m_dWMFacts.Erase(itFact, itFact + 1);
			itFact = m_dWMFacts.Begin();
		}
		else
		{
			++itFact;
		}
	}
	m_bGarbageExists = false;
}

















TAIWMFact* TAIWorkingMemory::FindWMFact(const TAIWMFact& factQuery) // FUNCTION: SHH 0x1061bdf0 // FUNCTION: SHH360 0x825e3e68
{
	TAIWMFact* pFact;
	for (TAIWMFact* const* itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			return pFact;
		}
	}
	return 0;
}














int TAIWorkingMemory::CountMatches(const TAIWMFact& factQuery) const // FUNCTION: SHH 0x1061be60 // FUNCTION: SHH360 0x825e3ee8
{
	TAIWMFact* pFact;
	int MatchCount = 0;
	for (TAIWMFact* const* itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->IsSet(TAIWMFact::FACTMASK_SourceObject) && pFact->GetSourceObject() != 0 && TAITools::ObjectIsDead(pFact->GetSourceObject()))
		{
			pFact->MarkForDeletion();
			continue;
		}
		if (pFact->IsSet(TAIWMFact::FACTMASK_TargetObject) && pFact->GetTargetObject() != 0 && TAITools::ObjectIsDead(pFact->GetTargetObject()))
		{
			pFact->MarkForDeletion();
			continue;
		}
		if (pFact->MatchesQuery(factQuery))
		{
			++MatchCount;
		}
	}
	return MatchCount;
}































// GLOBAL: SHH 0x11a9d5d0
TAI* ___pAI = 0;

int CompareHints(const TAIWMFact** ppHint1, const TAIWMFact** ppHint2) // FUNCTION: SHH 0x1061bf70 // FUNCTION: SHH360 0x825e33d8
{
	if (!ppHint1 || !ppHint2)
	{
		return 0;
	}
	if (!___pAI)
	{
		return 0;
	}
	if (!(*ppHint1)->IsSet(TAIWMFact::FACTMASK_TargetObject) || !(*ppHint2)->IsSet(TAIWMFact::FACTMASK_TargetObject))
	{
		return 0;
	}

	IAIHint* pHint1 = (IAIHint*)TGO::GetObject((*ppHint1)->GetTargetObject(), false);
	IAIHint* pHint2 = (IAIHint*)TGO::GetObject((*ppHint2)->GetTargetObject(), false);
	if (!pHint1 || !pHint2)
	{
		return 0;
	}

	float fDist1 = (pHint1->GetHintUsePosition(___pAI) - ___pAI->GetPosition()).LengthSquared();
	float fDist2 = (pHint2->GetHintUsePosition(___pAI) - ___pAI->GetPosition()).LengthSquared();

	if (fDist1 < fDist2)
	{
		return -1;
	}
	else if (fDist2 < fDist1)
	{
		return 1;
	}

	return 0;
}





TAIWMFact* TAIWorkingMemory::FindFactHintMax(TAI* pAI, EAIHintType eHintType, unsigned int hExclude, EAITacticsStrictnessLevel eStrictness, TAIHintFilterSpecifier* pHintFilter) // FUNCTION: SHH 0x1061c0e0 // FUNCTION: SHH360 0x825e5388
{
	TAIWMFact* pMaxFact = 0;
	TAIWMFact* pFact = 0;
	float fMaxConfidence = 0.0f;
	IAIHint* pHint = 0;

	TAIWMFact factRemoveQuery;
	factRemoveQuery.SetFactType(FACT_Hint, 1.0f);
	factRemoveQuery.SetTargetObject(0, 1.0f);
	ClearWMFacts(factRemoveQuery);

	static TArray<TAIWMFact*> m_dPossibleFacts;
	m_dPossibleFacts.Clear();

	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->IsDeleted())
			continue;

		if (pFact->GetFactType() != FACT_Hint)
			continue;

		if (eHintType != HINTTYPE_INVALID && !(pFact->GetHintType() & eHintType))
			continue;

		if (pFact->GetTargetObject() == hExclude)
			continue;

		if (pFact->GetConfidence(TAIWMFact::FACTMASK_Position) < fMaxConfidence)
			continue;

		m_dPossibleFacts.Add(pFact);
	}

	if (m_dPossibleFacts.Length() > 1)
	{
		___pAI = pAI;
		m_dPossibleFacts.Sort((int (*)(TAIWMFact* const*, TAIWMFact* const*))CompareHints);
	}

	float fConfidence = 0.0f;
	for (unsigned int iFact = 0; iFact < (unsigned int)m_dPossibleFacts.Length(); iFact++)
	{
		pFact = m_dPossibleFacts[iFact];
		pHint = static_cast<IAIHint*>(TAITools::GetObject(pFact->GetTargetObject()));
		if (!pHint || !pHint->ValidForCharacter(pAI->m_pCharacter))
			continue;

		if (!pHint->VariableConditionsMet(pAI))
			continue;

		if (eStrictness != TACTICS_None && pAI->GetBrain()->Get_TargetObject())
		{
			if (!pHint->IsTacticallyValid(pAI, 0, 0, eStrictness))
				continue;
		}
		IContainmentRegion* pRegion = pAI->GetBrain()->Get_ContainmentRegion();
		if (pRegion && !pRegion->PointInRegion(pFact->GetPos(), 6.0f))
			continue;
		const TVector& vHintPos = pHint->GetHintUsePosition(pAI);
		if (TAITools::DestinationTooRisky(pAI, vHintPos))
			continue;
#ifdef _XBOX
		if (!TAITools::CanMoveToHint(pAI, pHint))
#else
		if (!TAITools::CanMoveToHint(pAI, pHint, 6.0f))
#endif
			continue;
		fConfidence = pFact->GetConfidence(TAIWMFact::FACTMASK_Position);
		float fModifiedConfidence = fConfidence;
		if (pHintFilter && pHintFilter->m_pCallback)
		{
			if (!pHintFilter->m_pCallback(pAI, pHint, pHintFilter->m_pData, fConfidence, fModifiedConfidence))
			{
				continue;
			}
			else
			{
				fConfidence = fModifiedConfidence;
			}
		}

		if (pHint->SatisfiesVariables(pAI))
		{
			fConfidence += GCORE_REAL(1.0);
		}

		if (pHint->DisatisfiesVariables(pAI))
		{
			fConfidence *= 0.1f;
		}

		if (fConfidence > fMaxConfidence)
		{
			if (TAIMgr::GetPathFinder()->HasSafePath(pAI, vHintPos))
			{
				pMaxFact = pFact;
				fMaxConfidence = fConfidence;
			}
		}
	}

	return pMaxFact;
}































































TAIWMFact* TAIWorkingMemory::FindFactHintTask(TAI* pAI, unsigned int hHintSpecifier) // FUNCTION: SHH 0x1061c610 // FUNCTION: SHH360 0x825e3fe8
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_UseHint, 1.0f);

	if (hHintSpecifier)
	{
		factQuery.SetTargetObject(hHintSpecifier, 1.0f);
	}

	TAIWMFact* pFact = FindWMFact(factQuery);
	if (!pFact)
	{
		factQuery.SetTaskType(TASK_Cover, 1.0f);
		pFact = FindWMFact(factQuery);
	}

	return pFact;
}


TAIWMFact* TAIWorkingMemory::FindFactCharacterEnemy(TAI* pAI) // FUNCTION: SHH 0x1061c700 // FUNCTION: SHH360 0x825e40b0
{
	TAIWMFact factRemoveQuery;
	factRemoveQuery.SetFactType(FACT_Character, 1.0f);
	factRemoveQuery.SetTargetObject(0, 1.0f);
	ClearWMFacts(factRemoveQuery);

	unsigned int hEnemy = pAI->GetBrain()->Get_TargetObject();
	if (hEnemy)
	{
		TAIWMFact enemyFactQuery;
		enemyFactQuery.SetFactType(FACT_Character, 1.0f);
		enemyFactQuery.SetTargetObject(hEnemy, 1.0f);
		return FindWMFact(enemyFactQuery);
	}

	return 0;
}





void TAIWorkingMemory::FindWMFacts(const TAIWMFact& factQuery, TArray<TAIWMFact *>& dList) // FUNCTION: SHH 0x1061c860 // FUNCTION: SHH360 0x825e5940
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			dList.Add(pFact);
		}
	}
}











TAIWMFact* TAIWorkingMemory::FindFactCharacterMax(TAI* pAI, bool bEnemiesOnly, bool bFriendliesOnly) // FUNCTION: SHH 0x1061c8d0 // FUNCTION: SHH360 0x825e4170
{
	TAIWMFact* pMaxFact = 0;
	float fMaxConfidence = 0.0f;

	TAIWMFact factRemoveQuery;
	factRemoveQuery.SetFactType(FACT_Character, 1.0f);
	factRemoveQuery.SetTargetObject(0, 1.0f);
	ClearWMFacts(factRemoveQuery);

	for (TAIWMFact** itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		TAIWMFact* pFact = *itFact;
		if (pFact->IsDeleted())
		{
			continue;
		}

		if (pFact->GetFactType() != FACT_Character)
		{
			continue;
		}

		if (pFact->IsSet(TAIWMFact::FACTMASK_Stimulus) && (fMaxConfidence > pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus)))
		{
			continue;
		}

		if (bEnemiesOnly && !TAITools::ShouldAttack(pAI, pFact->GetTargetObject(), true))
		{
			continue;
		}

		if (bFriendliesOnly && TAITools::ShouldAttack(pAI, pFact->GetTargetObject(), true))
		{
			continue;
		}

		if (TAITools::ObjectIsDead(pFact->GetTargetObject()))
		{
			pFact->SetTargetObject(0, 1.0f);
			continue;
		}

		if (pFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{
			fMaxConfidence = pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
		}

		pMaxFact = pFact;
	}

	return pMaxFact;
}

































TAIWMFact* TAIWorkingMemory::FindFactCharacterNearest(TAI* pAI, const TVector& vPos, bool bEnemiesOnly, bool bFriendliesOnly) // FUNCTION: SHH 0x1061cb10 // FUNCTION: SHH360 0x825e4380
{
	float fBestDistSq = FLT_MAX;
	TAIWMFact* pBestFact = 0;

	for (TAIWMFact** itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		TAIWMFact* pFact = *itFact;
		if (pFact->IsDeleted())
		{
			continue;
		}

		if (pFact->GetFactType() != FACT_Character)
		{
			continue;
		}

		if (bEnemiesOnly && !TAITools::ShouldAttack(pAI, pFact->GetTargetObject(), true))
		{
			continue;
		}

		if (bFriendliesOnly && TAITools::ShouldAttack(pAI, pFact->GetTargetObject(), true))
		{
			continue;
		}

		if (TAITools::ObjectIsDead(pFact->GetTargetObject()))
		{
			pFact->SetTargetObject(0, 1.0f);
			continue;
		}

		float fDistSq = (pFact->GetPos() - vPos).LengthSquared();
		if (fDistSq < fBestDistSq)
		{
			fBestDistSq = fDistSq;
			pBestFact = pFact;
		}
	}

	TAIWMFact factRemoveQuery;
	factRemoveQuery.SetFactType(FACT_Character, 1.0f);
	factRemoveQuery.SetTargetObject(0, 1.0f);
	ClearWMFacts(factRemoveQuery);

	return pBestFact;
}


























TAIWMFact* TAIWorkingMemory::FindFactDisturbanceMax() // FUNCTION: SHH 0x1061ce70 // FUNCTION: SHH360 0x825e4540
{
	TAIWMFact factRemoveQuery;
	factRemoveQuery.SetFactType(FACT_Disturbance, 1.0f);
	factRemoveQuery.SetTargetObject(0, 1.0f);
	ClearWMFacts(factRemoveQuery);
	factRemoveQuery.SetSourceObject(0, 1.0f);
	ClearWMFacts(factRemoveQuery);

	int nMaxAlarmLevel = 0;
	float fMaxConfidence = 0.0f;
	unsigned int nMaxStimulusID = 0;
	TAIWMFact* pMaxFact = 0;

	for (TAIWMFact** itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		TAIWMFact* pFact = *itFact;
		if (pFact->IsDeleted())
		{
			continue;
		}

		if (pFact->GetFactType() != FACT_Disturbance)
		{
			continue;
		}

		if (pFact->IsSet(TAIWMFact::FACTMASK_TargetObject) && TAITools::ObjectIsDead(pFact->GetTargetObject()))
		{
			pFact->SetSourceObject(0, 1.0f);
			continue;
		}

		if (pFact->GetUpdateTime() > TAITools::GetElapsedTime())
		{
			continue;
		}

		EAIStimulusType eStimulusType = STIMTYPE_INVALID;
		unsigned int stimulusID = (unsigned int)-1;
		float fConfidence = 0.0f;

		if (pFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{
			pFact->GetStimulus(&eStimulusType, &stimulusID);
			TAIDB_StimulusRecord* pStimRecord = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(eStimulusType);

			if (pStimRecord)
			{
				if (nMaxAlarmLevel > pStimRecord->nAlarmLevel)
				{
					continue;
				}
#ifdef _XBOX
				if ((nMaxAlarmLevel == pStimRecord->nAlarmLevel) && (pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) < fMaxConfidence))
#else
				if ((nMaxAlarmLevel == pStimRecord->nAlarmLevel) && (fMaxConfidence > pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus)))
#endif
				{
					continue;
				}
				if ((nMaxAlarmLevel == pStimRecord->nAlarmLevel) && (pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) == fMaxConfidence) && (stimulusID < nMaxStimulusID))
				{
					continue;
				}
				nMaxAlarmLevel = pStimRecord->nAlarmLevel;
				fMaxConfidence = pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
				nMaxStimulusID = stimulusID;
			}
			else
			{
				if (nMaxAlarmLevel > 0)
				{
					continue;
				}
				else
				{
					fConfidence = pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
				}
			}
		}
		else
		{
			if (nMaxAlarmLevel > 0)
			{
				continue;
			}
		}

		if ((fConfidence == 0.0) && pFact->IsSet(TAIWMFact::FACTMASK_Position))
		{
			fConfidence = pFact->GetConfidence(TAIWMFact::FACTMASK_Position);
		}

		if (fConfidence < fMaxConfidence)
		{
			continue;
		}

		fMaxConfidence = fConfidence;
		pMaxFact = pFact;
	}

	return pMaxFact;
}

















































void TAIWorkingMemory::CollectFactsUnupdated(EAIMemoryFactType eFactType, TArray<TAIWMFact*>* pOutFactList, double fComparisonTime) // FUNCTION: SHH 0x1061d1f0 // FUNCTION: SHH360 0x825e59c0
{

	TAIWMFact* pFact;
	for (TAIWMFact** ppFact = m_dWMFacts.Begin(); ppFact != m_dWMFacts.End(); ++ppFact)
	{


		pFact = *ppFact;
		if (pFact->IsDeleted())
		{
			continue;
		}



		if (pFact->GetFactType() != eFactType)
		{
			continue;
		}



		if (pFact->GetUpdateTime() >= fComparisonTime)
		{
			continue;
		}



		if (pFact->GetStimulationDecreaseTime() >= fComparisonTime)
		{
			continue;
		}

		pOutFactList->Add(pFact);
	}
}

void TAIWorkingMemory::EventFactCreated(TAIWMFact* pFact) // FUNCTION: SHH 0x1061d2b0 // FUNCTION: SHH360 0x825e3548
{
	if (!pFact)
	{
		return;
	}
	switch (pFact->GetFactType())
	{
	case FACT_Character:
		m_bCharFactsDirty = true;
		break;
	}
}

void TAIWorkingMemory::EventFactDeleted(TAIWMFact* pFact) // FUNCTION: SHH 0x1061d2f0 // FUNCTION: SHH360 0x825e3590
{
	if (!pFact)
	{
		return;
	}
	switch (pFact->GetFactType())
	{
	case FACT_Character:
		m_bCharFactsDirty = true;
		break;
	}
}

const TArray<unsigned int>& TAIWorkingMemory::GetCachedEnemies(TAI* pAI) // FUNCTION: SHH 0x1061d330 // FUNCTION: SHH360 0x825e5a70
{
	m_bCharFactsDirty = true;
	if (m_bCharFactsDirty)
	{
		UpdateCachedCharacters(pAI);
	}
	return m_dCachedEnemies;
}

const TArray<unsigned int>& TAIWorkingMemory::GetCachedFriendlies(TAI* pAI) // FUNCTION: SHH 0x1061d370 // FUNCTION: SHH360 0x825e5aa8
{
	if (m_bCharFactsDirty)
	{
		UpdateCachedCharacters(pAI);
	}
	return m_dCachedFriendlies;
}

void TAIWorkingMemory::DirtyCachedCharacters() // FUNCTION: SHH 0x1061d3a0 // FUNCTION: SHH360 0x825e1f08
{
	m_bCharFactsDirty = true;
}


void TAIWorkingMemory::UpdateCachedCharacters(TAI* pAI) // FUNCTION: SHH 0x1061d3c0 // FUNCTION: SHH360 0x825e5000
{
	m_dCachedFriendlies.Clear();
	m_dCachedEnemies.Clear();

	TAIWMFact* pFact;
	TAIWMFact** itFact;

	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->IsDeleted())
		{
			continue;
		}

		if (pFact->GetFactType() != FACT_Character)
		{
			continue;
		}

		if (!TAITools::ObjectIsDead(pFact->GetTargetObject()))
		{
			if (TAITools::ShouldAttack(pAI, pFact->GetTargetObject(), true))
			{
				m_dCachedEnemies.Add(pFact->GetTargetObject());
			}
			else
			{
				m_dCachedFriendlies.Add(pFact->GetTargetObject());
			}
		}
	}

	m_bCharFactsDirty = false;
}

// FUNCTION: SHH 0x1061e2d0 ??_ETAIWMFact@@UAEPAXI@Z // FUNCTION: SHH360 0x825e3828
// FUNCTION: SHH 0x1061e310 ??_ETAIWorkingMemory@@UAEPAXI@Z // FUNCTION: SHH360 0x825e5280
// FUNCTION: SHH 0x1061e350 ?Set@?$TBitField@$0BD@@@QAEXI@Z // FUNCTION: SHH360 0x825e1f18

// FUNCTION: SHH 0x1061e3d0 ??0?$TArray@PAUTAIWMFact@@@@QAE@XZ // FUNCTION: SHH360 0x825e1f88
// FUNCTION: SHH 0x1061e450 ??1?$TArray@PAUTAIWMFact@@@@UAE@XZ // FUNCTION: SHH360 0x825e47a8
// FUNCTION: SHH 0x1061e540 ?Clear@?$TArray@PAUTAIWMFact@@@@QAEXXZ // FUNCTION: SHH360 0x825e4820
// FUNCTION: SHH 0x1061e5c0 ?Reset@?$TArray@PAUTAIWMFact@@@@QAEXXZ // FUNCTION: SHH360 0x825e4868
// FUNCTION: SHH 0x1061e670 ?OnHeapSwitch@?$TArray@PAUTAIWMFact@@@@UAEXXZ // FUNCTION: SHH360 0x825e1fe0
// FUNCTION: SHH 0x1061e6b0 ?OnHeapReset@?$TArray@PAUTAIWMFact@@@@UAEXXZ // FUNCTION: SHH360 0x825e48d0
// FUNCTION: SHH 0x1061e770 ?Add@?$TArray@PAUTAIWMFact@@@@QAEHABQAUTAIWMFact@@@Z // FUNCTION: SHH360 0x825e5128
// FUNCTION: SHH 0x1061e8d0 ?Sort@?$TArray@PAUTAIWMFact@@@@QAEXP6AHPBQAUTAIWMFact@@0@Z@Z // FUNCTION: SHH360 0x825e3618
// FUNCTION: SHH 0x1061ec80 ??_E?$TArray@PAUTAIWMFact@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825e4938
// FUNCTION: SHH 0x1061ed60 ?At@?$TArray@PAUTAIWMFact@@@@QAEAAPAUTAIWMFact@@H@Z // FUNCTION: SHH360 0x825e2140
// FUNCTION: SHH 0x1061ee50 ?Erase@?$TArray@PAUTAIWMFact@@@@QAEXPAPAUTAIWMFact@@0@Z // FUNCTION: SHH360 0x825e4988
// FUNCTION: SHH 0x1061ef30 ?Sort@?$TArray@PAUTAIWMFact@@@@QAEXHHP6AHPBQAUTAIWMFact@@0@Z@Z // FUNCTION: SHH360 0x825e21c8
// FUNCTION: SHH 0x1061f040 ?Expand@?$TArray@PAUTAIWMFact@@@@AAEXH@Z // FUNCTION: SHH360 0x825e4e18
// FUNCTION: SHH 0x1061f0e0 ?MoveToNewBuffer@?$TArray@PAUTAIWMFact@@@@AAEXXZ // FUNCTION: SHH360 0x825e4a30
// FUNCTION: SHH 0x1061f3f0 ?SetAllocLength@?$TArray@PAUTAIWMFact@@@@QAEXH@Z // FUNCTION: SHH360 0x825e4ac0
// FUNCTION: SHH 0x1061f5a0 ?Allocate@?$TArray@PAUTAIWMFact@@@@CAPAPAUTAIWMFact@@H@Z // FUNCTION: SHH360 0x825e2490

template TArray<TAIWMFact*>::TArray();
template TArray<TAIWMFact*>::~TArray();
template void TArray<TAIWMFact*>::Clear();
template void TArray<TAIWMFact*>::Reset();
template void TArray<TAIWMFact*>::OnHeapSwitch();
template void TArray<TAIWMFact*>::OnHeapReset();
template int TArray<TAIWMFact*>::Add(TAIWMFact* const&);
template void TArray<TAIWMFact*>::Sort(int (__cdecl*)(TAIWMFact* const*, TAIWMFact* const*));
template TAIWMFact*& TArray<TAIWMFact*>::At(int);
template void TArray<TAIWMFact*>::Erase(TAIWMFact**, TAIWMFact**);
template void TArray<TAIWMFact*>::Sort(int, int, int (__cdecl*)(TAIWMFact* const*, TAIWMFact* const*));
template void TArray<TAIWMFact*>::Expand(int);
template void TArray<TAIWMFact*>::MoveToNewBuffer();
template void TArray<TAIWMFact*>::SetAllocLength(int);
template TAIWMFact** TArray<TAIWMFact*>::Allocate(int);

// FUNCTION: SHH 0x1061e900 ?OnHeapSwitch@?$TSimplePool@UTAIWMFact@@@@UAEXXZ // FUNCTION: SHH360 0x825e2080
template void TSimplePool<TAIWMFact>::OnHeapSwitch();
// FUNCTION: SHH 0x1061e930 ?OnHeapReset@?$TSimplePool@UTAIWMFact@@@@UAEXXZ // FUNCTION: SHH360 0x825e3628
template void TSimplePool<TAIWMFact>::OnHeapReset();
// FUNCTION: SHH 0x1061e980 ??0?$TSimplePool@UTAIWMFact@@@@QAE@XZ // FUNCTION: SHH360 0x825e2020
template TSimplePool<TAIWMFact>::TSimplePool();
// FUNCTION: SHH 0x1061ea40 ??1?$TSimplePool@UTAIWMFact@@@@UAE@XZ // FUNCTION: SHH360 0x825e3668
template TSimplePool<TAIWMFact>::~TSimplePool();
// FUNCTION: SHH 0x1061eac0 ?Alloc@?$TSimplePool@UTAIWMFact@@@@QAEPAUTAIWMFact@@XZ // FUNCTION: SHH360 0x825e5208
template TAIWMFact* TSimplePool<TAIWMFact>::Alloc();
// FUNCTION: SHH 0x1061eb90 ?Free@?$TSimplePool@UTAIWMFact@@@@QAEXPAUTAIWMFact@@@Z // FUNCTION: SHH360 0x825e2098
template void TSimplePool<TAIWMFact>::Free(TAIWMFact*);
// FUNCTION: SHH 0x1061ecc0 ??_G?$TSimplePool@UTAIWMFact@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825e36b0
// FUNCTION: SHH 0x1061f190 ?GetMemory@?$TSimplePool@UTAIWMFact@@@@AAEPAUSimplePoolNode@1@XZ // FUNCTION: SHH360 0x825e2278
template TSimplePool<TAIWMFact>::SimplePoolNode* TSimplePool<TAIWMFact>::GetMemory();
// FUNCTION: SHH 0x1061f290 ?Reset@?$TSimplePool@UTAIWMFact@@@@QAEXXZ // FUNCTION: SHH360 0x825e2338
template void TSimplePool<TAIWMFact>::Reset();

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825e1ea0 ?GetStimulationDecreaseTime@TAIWMFact@@QBAMXZ
// FUNCTION: SHH360 0x825e1ea8 ?GetUpdateTime@TAIWMFact@@QBANXZ
// FUNCTION: SHH360 0x825e1eb0 ??0TAIWMFactData_Damage@@QAA@XZ
// FUNCTION: SHH360 0x825e1f78 ?Clear@?$TBitField@$0BD@@@QAAXXZ
// FUNCTION: SHH360 0x825e2000 ?Begin@?$TArray@PAUTAIWMFact@@@@QAAPAPAUTAIWMFact@@XZ
// FUNCTION: SHH360 0x825e2008 ?End@?$TArray@PAUTAIWMFact@@@@QAAPAPAUTAIWMFact@@XZ
// FUNCTION: SHH360 0x825e2130 ?IsPtrType@?$type_utils@PAUTAIWMFact@@@@SA_NXZ
// FUNCTION: SHH360 0x825e2138 ?IsInGlobalHeap@?$type_utils@PAUTAIWMFact@@@@SA_NPBUTAIWMFact@@@Z
// FUNCTION: SHH360 0x825e24b8 ??$DestroyOpt@PAPAUTAIWMFact@@@detail@opt@@YAXPAPAUTAIWMFact@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825e24c0 ??$UninitializedCopyOpt@PAPAUTAIWMFact@@PAPAU1@@detail@opt@@YAXPAPAUTAIWMFact@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825e24e8 ??$MoveOpt@PAUTAIWMFact@@@detail@opt@@YAXPAPAUTAIWMFact@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825e35d8 ??0?$TBitField@$0BD@@@QAA@XZ
// FUNCTION: SHH360 0x825e3610 ??A?$TArray@PAUTAIWMFact@@@@QAAAAPAUTAIWMFact@@H@Z
// FUNCTION: SHH360 0x825e3720 ??$Destroy@PAPAUTAIWMFact@@@opt@@YAXPAPAUTAIWMFact@@0@Z
// FUNCTION: SHH360 0x825e3728 ??$UninitializedCopy@PAPAUTAIWMFact@@PAPAU1@@opt@@YAXPAPAUTAIWMFact@@00@Z
// FUNCTION: SHH360 0x825e3750 ??$Move@PAPAUTAIWMFact@@PAPAU1@@opt@@YAXPAPAUTAIWMFact@@00@Z
// FUNCTION: SHH360 0x825e4ec0 ??$placement_new@UTAIWMFact@@@@YAPAUTAIWMFact@@PAX@Z

// FUNCTION: SHH360 0x832ded70 static ??__Fm_dPossibleFacts@?1??FindFactHintMax@TAIWorkingMemory@@QAAPAUTAIWMFact@@PAUTAI@@W4EAIHintType@@IW4EAITacticsStrictnessLevel@@PAUTAIHintFilterSpecifier@@@Z@YAXXZ
