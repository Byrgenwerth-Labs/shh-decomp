#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "AISensorBaseStimulatable.h"
#include "AIWorkingMemory.h"
#include "AIDatabase.h"
#include "AIMgr.h"
#include "AITools.h"
#include "GObjects/AI.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "StdString.h"
#include "IContainmentRegion.h"
#include "AIBrain.h"
#include "GObjects/ICharacter.h"
#include "GO.h"
#ifdef _XBOX
#include "StdBitField.h"
#endif





















TAISensorBaseStimulatable::TAISensorBaseStimulatable() // FUNCTION: SHH 0x1068cc60 // FUNCTION: SHH360 0x82637570
	: m_fLastSensorUpdate(0.0f), m_fStimulationThreshold(1.0f), m_fStimulationMax(1.0f)
{

}

TAISensorBaseStimulatable::~TAISensorBaseStimulatable() // FUNCTION: SHH 0x1068cd00 // FUNCTION: SHH360 0x82637630
{

}









void TAISensorBaseStimulatable::Save() // FUNCTION: SHH 0x1068cd70 // FUNCTION: SHH360 0x82636c38
{

}

void TAISensorBaseStimulatable::Load() // FUNCTION: SHH 0x1068cd80 // FUNCTION: SHH360 0x82636c40
{

}











bool TAISensorBaseStimulatable::UpdateSensor() // FUNCTION: SHH 0x1068cd90 // FUNCTION: SHH360 0x82637790
{


	if (!Parent::UpdateSensor())
	{
		return false;
	}

	m_fLastSensorUpdate = TAITools::GetElapsedTime();




	if (m_dReactionDelays.Length() == 0 && m_dStimuli.Length() == 0)
	{
		return false;
	}

	float fTime = TAITools::GetElapsedTime();

	TAIWMFact* pFact = 0;
	TAIWMFact** itFact = m_dReactionDelays.Begin();
	while (itFact != m_dReactionDelays.End())
	{
		pFact = *itFact;
#ifdef _XBOX
		if (pFact->GetUpdateTime() <= fTime)
#else
		if (fTime >= pFact->GetUpdateTime())
#endif
		{
			m_dReactionDelays.Erase(itFact, itFact + 1);
			itFact = m_dReactionDelays.Begin();
			m_pAI->GetBrain()->Set_SelectAction(true);
			m_pAI->GetBrain()->Set_SelectTarget(true);
		}
		else
		{
			++itFact;
		}
	}




	TAIStimulusRecordCreateStruct* pStimulus;

	for (TAIStimulusRecordCreateStruct* itStim = m_dStimuli.Begin(); itStim != m_dStimuli.End(); ++itStim)
	{
		pStimulus = itStim;
		TAIMgr::GetStimulusMgr()->RegisterStimulus(*pStimulus);
	}

	m_dStimuli.Clear();

	return true;
}









bool TAISensorBaseStimulatable::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1068cf00 // FUNCTION: SHH360 0x82637cc8
{
	if (!m_pAI)
	{
		return false;
	}

	if (!m_pSensorRecord)
	{
		return false;
	}

	if (!pStimulusRecord)
	{
		return false;
	}

	if (!(m_pSensorRecord->dwStimulusTypes & pStimulusRecord->m_eStimulusType))
	{
		return false;
	}
	float fDistSq = (pStimulusRecord->m_vStimulusPos - m_pAI->GetPosition()).LengthSquared();
	if (fDistSq > GetSenseDistSq(pStimulusRecord->m_fDistance))
	{
		return false;
	}
	IContainmentRegion* pRegion = m_pAI->GetBrain()->Get_ContainmentRegion();
	if (pRegion && pRegion->ContainsSenses())
	{
#ifdef _XBOX
		if (!pRegion->PointInRegion(pStimulusRecord->m_vStimulusPos, m_pAI->m_pCharacter->GetPrimaryBoundHeight() * 0.5f))
#else
		if (!pRegion->PointInRegion(pStimulusRecord->m_vStimulusPos, m_pAI->m_pCharacter->GetPrimaryBoundHeight() * 0.5))
#endif
		{
			return false;
		}
	}
	float fRateModifier = 1.0f;
	if (!DoComplexCheck(pStimulusRecord, fRateModifier))
	{
		return false;
	}
	TAIWMFact* pFact = CreateWorkingMemoryFact(pStimulusRecord);
	if (!pFact)
	{
		return false;
	}

	TAIDB_StimulusRecord* pStimulusDB = GetStimulusDBRecord(pStimulusRecord);

	pFact->SetFactFlags(0, 1.0f);

	SetFactTargetObject(pFact, pStimulusRecord);

	{
		float fConfidence = 0.0f;
		if (pFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{
			fConfidence = pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
		}
		fConfidence = IncreaseStimulation(fConfidence, fRateModifier, pStimulusRecord, pStimulusDB);
		if (fConfidence > 1.0)
		{
			fConfidence = 1.0f;
		}
		SetFactStimulus(pFact, pStimulusRecord, fConfidence);
		SetFactStimulusPos(pFact, pStimulusRecord, fConfidence);
	}

	pFact->SetDir(pStimulusRecord->m_vStimulusDir, 1.0f);
	pFact->SetRadius(pStimulusRecord->m_fDistance, 1.0f);

	if (pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) >= m_fStimulationThreshold)
	{
		m_pAI->GetBrain()->Set_AlarmLevel(pStimulusRecord->m_nStimulusAlarmLevel);
	}

	if (pStimulusRecord->m_pAIDB_Stimulus->v2ReactionDelay.y > 0.0)
	{
		float fUpdateTime = TGO::RandInRange(pStimulusRecord->m_pAIDB_Stimulus->v2ReactionDelay.x, pStimulusRecord->m_pAIDB_Stimulus->v2ReactionDelay.y) + pStimulusRecord->m_fTimeStamp;
		pFact->SetUpdateTime(fUpdateTime);
		m_dReactionDelays.Add(pFact);
		if (ReactionDelayexists(pFact))
		{
			return true;
		}
	}

	pFact->SetUpdateTime(pStimulusRecord->m_fTimeStamp);
	return true;
}


















































bool TAISensorBaseStimulatable::ReactionDelayexists(TAIWMFact* pFact) // FUNCTION: SHH 0x1068d2c0 // FUNCTION: SHH360 0x82637168
{


	if (!pFact)
	{
		return false;
	}






	TAIWMFact* pCurFact = 0;
	for (TAIWMFact** itFact = m_dReactionDelays.Begin(); itFact != m_dReactionDelays.End(); ++itFact)
	{
		pCurFact = *itFact;
		if (pCurFact == pFact)
		{
			return true;
		}
	}

	return false;
}









void TAISensorBaseStimulatable::DispatchStimulus(const TAIStimulusRecordCreateStruct& createStruct) // FUNCTION: SHH 0x1068d330 // FUNCTION: SHH360 0x82638148
{
	m_dStimuli.Add(createStruct);
}










void TAISensorBaseStimulatable::SetFactStimulus(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord, float fConfidence) // FUNCTION: SHH 0x1068d350 // FUNCTION: SHH360 0x82636c48
{


	if (!pFact || !pStimRecord)
		return;

	pFact->SetStimulus(pStimRecord->m_eStimulusType, pStimRecord->m_stimulusID, fConfidence);


}










void TAISensorBaseStimulatable::SetFactStimulusPos(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord, float fConfidence) // FUNCTION: SHH 0x1068d390 // FUNCTION: SHH360 0x82636c70
{


	if (!pFact || !pStimRecord)
		return;

	pFact->SetPos(pStimRecord->m_vStimulusPos, fConfidence);

}










void TAISensorBaseStimulatable::SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x1068d3d0 // FUNCTION: SHH360 0x82636c90
{


	if (!pFact || !pStimRecord)
		return;

	pFact->SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);

}










void TAISensorBaseStimulatable::DestimulateSensor() // FUNCTION: SHH 0x1068d400 // FUNCTION: SHH360 0x826378f8
{




	if (!m_pAI)
	{
		ASSERTMSG(0, "TAISensorBaseStimulatable::DestimulateSensor(): Invalid AI ptr.");
		return;
	}







	EAIStimulusType eStimType;
	TAIDB_StimulusRecord* pStimulus = 0;
	static TArray<TAIWMFact*> s_UnstimulatedFacts;
	s_UnstimulatedFacts.Clear();

	FindUnstimulatedWorkingMemoryFacts(&s_UnstimulatedFacts);






	TAIWMFact* pFact = 0;
	for (TAIWMFact** itFact = s_UnstimulatedFacts.Begin(); itFact != s_UnstimulatedFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{

			pFact->GetStimulus(&eStimType, 0);
			pStimulus = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(eStimType);
			float fStimulation = DecreaseStimulation(pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus), pStimulus);


			if (fStimulation > 0.0f)
			{
				pFact->SetConfidence(TAIWMFact::FACTMASK_Stimulus, fStimulation);
				pFact->SetConfidence(TAIWMFact::FACTMASK_Position, fStimulation);
				pFact->SetStimulationDecreaseTime(TAITools::GetElapsedTime());
			}
			else
			{
				m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
			}
		}
	}
}









TAIDB_StimulusRecord* TAISensorBaseStimulatable::GetStimulusDBRecord(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1068d620 // FUNCTION: SHH360 0x82636cb8
{



	if (!pStimulusRecord)
	{
		return 0;
	}
	return pStimulusRecord->m_pAIDB_Stimulus;

}












float TAISensorBaseStimulatable::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x1068d640 // FUNCTION: SHH360 0x82636cd0
{
	if (!pStimulus)
	{
		return 0.0f;
	}





	float fRate = 0.0f;
	EAIAwareness eAwareness = m_pAI->GetBrain()->Get_Awareness();
	if (eAwareness == AWARE_Alert)
		fRate = pStimulus->fStimulationIncreaseRateAlert;
	else if (eAwareness == AWARE_Suspicious)
		fRate = pStimulus->fStimulationIncreaseRateSuspicious;
	else
		fRate = pStimulus->fStimulationIncreaseRateUnalert;









	float fTimeDelta = TAITools::GetElapsedTime() - m_fLastSensorUpdate;
	fCurrentStim = (MathMin(m_fStimulationMax, fCurrentStim + MathMax(fTimeDelta, m_pAI->GetSenseUpdateRate()) * fRate * fRateModifier));








	AI_DEBUG_MSG(32, m_pAI, "Senses", TString("%s + to %.2f in \"%s\", src=%d, tgt=%d.", TAITools::StimulusNameFromEnum(pStimulus->eStimulusType), fCurrentStim, TAITools::SensorTypeNameFromEnum(m_eSensorType), pStimRecord->m_hStimulusSource, pStimRecord->m_hStimulusTarget));

	m_pAI->GetBrain()->Set_SelectTarget(true);

	return fCurrentStim;

}









float TAISensorBaseStimulatable::DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x1068d850 // FUNCTION: SHH360 0x82636e48
{


	if (!pStimulus)
	{
		return 0.0f;
	}





	float fRate = 0.0f;
	EAIAwareness eAwareness = m_pAI->GetBrain()->Get_Awareness();
	if (eAwareness == AWARE_Alert)
		fRate = pStimulus->fStimulationDecreaseRateAlert;
	else if (eAwareness == AWARE_Suspicious)
		fRate = pStimulus->fStimulationDecreaseRateSuspicious;
	else
		fRate = pStimulus->fStimulationDecreaseRateUnalert;









	if (fRate > 0.0f && fCurrentStim > 0.0f)
	{
		float fTimeDelta = TAITools::GetElapsedTime() - m_fLastSensorUpdate;
		fCurrentStim = MMax(0.0f, fCurrentStim - MMax(fTimeDelta, m_pAI->GetSenseUpdateRate()) * fRate);






		AI_DEBUG_MSG(32, m_pAI, "Senses", TString("Stim- to %.2f for \"%s\" (stim:%s).", fCurrentStim, TAITools::SensorTypeNameFromEnum(m_eSensorType), TAITools::StimulusNameFromEnum(pStimulus->eStimulusType)));
	}
	return fCurrentStim;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1068ddf0 ??_GTAISensorBaseStimulatable@@UAEPAXI@Z // FUNCTION: SHH360 0x82637720
// FUNCTION: SHH 0x1068e410 ??0TAIStimulusRecordCreateStruct@@QAE@ABU0@@Z // FUNCTION: SHH360 0x826371c8
// FUNCTION: SHH 0x1068eb80 ??4TAIStimulusRecordCreateStruct@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82637098

// FUNCTION: SHH 0x1068de30 ??0?$TArray@UTAIStimulusRecordCreateStruct@@@@QAE@XZ // FUNCTION: SHH360 0x82636fa8
template TArray<TAIStimulusRecordCreateStruct>::TArray();
// FUNCTION: SHH 0x1068deb0 ??1?$TArray@UTAIStimulusRecordCreateStruct@@@@UAE@XZ // FUNCTION: SHH360 0x82637358
template TArray<TAIStimulusRecordCreateStruct>::~TArray();
// FUNCTION: SHH 0x1068dfc0 ?Clear@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEXXZ // FUNCTION: SHH360 0x826373d0
template void TArray<TAIStimulusRecordCreateStruct>::Clear();
// FUNCTION: SHH 0x1068e060 ?OnHeapSwitch@?$TArray@UTAIStimulusRecordCreateStruct@@@@UAEXXZ // FUNCTION: SHH360 0x82637000
template void TArray<TAIStimulusRecordCreateStruct>::OnHeapSwitch();
// FUNCTION: SHH 0x1068e0a0 ?OnHeapReset@?$TArray@UTAIStimulusRecordCreateStruct@@@@UAEXXZ // FUNCTION: SHH360 0x82637418
template void TArray<TAIStimulusRecordCreateStruct>::OnHeapReset();
// FUNCTION: SHH 0x1068e180 ?Add@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEHABUTAIStimulusRecordCreateStruct@@@Z // FUNCTION: SHH360 0x82638078
template int TArray<TAIStimulusRecordCreateStruct>::Add(TAIStimulusRecordCreateStruct const&);
// FUNCTION: SHH 0x1068e5f0 ?Expand@?$TArray@UTAIStimulusRecordCreateStruct@@@@AAEXH@Z // FUNCTION: SHH360 0x82637fd0
template void TArray<TAIStimulusRecordCreateStruct>::Expand(int);
// FUNCTION: SHH 0x1068e690 ?MoveToNewBuffer@?$TArray@UTAIStimulusRecordCreateStruct@@@@AAEXXZ // FUNCTION: SHH360 0x82637ad0
template void TArray<TAIStimulusRecordCreateStruct>::MoveToNewBuffer();
// FUNCTION: SHH 0x1068e710 ?SetAllocLength@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEXH@Z // FUNCTION: SHH360 0x82637b70
template void TArray<TAIStimulusRecordCreateStruct>::SetAllocLength(int);
// FUNCTION: SHH 0x1068e880 ?Allocate@?$TArray@UTAIStimulusRecordCreateStruct@@@@CAPAUTAIStimulusRecordCreateStruct@@H@Z // FUNCTION: SHH360 0x82637060
template TAIStimulusRecordCreateStruct* TArray<TAIStimulusRecordCreateStruct>::Allocate(int);
// FUNCTION: SHH 0x1068e8d0 ??$UninitializedCopy@PAUTAIStimulusRecordCreateStruct@@PAU1@@opt@@YAXPAUTAIStimulusRecordCreateStruct@@00@Z // FUNCTION: SHH360 0x82637680
template void opt::UninitializedCopy<TAIStimulusRecordCreateStruct*, TAIStimulusRecordCreateStruct*>(TAIStimulusRecordCreateStruct*, TAIStimulusRecordCreateStruct*, TAIStimulusRecordCreateStruct*);
// FUNCTION: SHH 0x1068e9a0 ?Erase@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEXPAUTAIStimulusRecordCreateStruct@@0@Z // FUNCTION: SHH360 0x82637298
template void TArray<TAIStimulusRecordCreateStruct>::Erase(TAIStimulusRecordCreateStruct*, TAIStimulusRecordCreateStruct*);
// FUNCTION: SHH 0x1068eab0 ??$Move@PAUTAIStimulusRecordCreateStruct@@PAU1@@opt@@YAXPAUTAIStimulusRecordCreateStruct@@00@Z // FUNCTION: SHH360 0x826376d0
template void opt::Move<TAIStimulusRecordCreateStruct*, TAIStimulusRecordCreateStruct*>(TAIStimulusRecordCreateStruct*, TAIStimulusRecordCreateStruct*, TAIStimulusRecordCreateStruct*);
// FUNCTION: SHH 0x1068e3d0 ??_G?$TArray@UTAIStimulusRecordCreateStruct@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82637480

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82636c20 ?Set_AlarmLevel@TAIBrain@@QAAXI@Z
// FUNCTION: SHH360 0x82636c28 ?SetUpdateTime@TAIWMFact@@QAAXN@Z
// FUNCTION: SHH360 0x82636c30 ?ContainsSenses@IContainmentRegion@@QBA_NXZ
// FUNCTION: SHH360 0x82637020 ?Length@?$TArray@UTAIStimulusRecordCreateStruct@@@@QBAHXZ
// FUNCTION: SHH360 0x82637028 ?Begin@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAAPAUTAIStimulusRecordCreateStruct@@XZ
// FUNCTION: SHH360 0x82637030 ?End@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAAPAUTAIStimulusRecordCreateStruct@@XZ
// FUNCTION: SHH360 0x82637050 ?IsPtrType@?$type_utils@UTAIStimulusRecordCreateStruct@@@@SA_NXZ
// FUNCTION: SHH360 0x82637058 ?IsInGlobalHeap@?$type_utils@UTAIStimulusRecordCreateStruct@@@@SA_NABUTAIStimulusRecordCreateStruct@@@Z
// FUNCTION: SHH360 0x82637090 ??$DestroyOpt@PAUTAIStimulusRecordCreateStruct@@@detail@opt@@YAXPAUTAIStimulusRecordCreateStruct@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82637290 ??$Destroy@PAUTAIStimulusRecordCreateStruct@@@opt@@YAXPAUTAIStimulusRecordCreateStruct@@0@Z
// FUNCTION: SHH360 0x82637340 ??$placement_new@UTAIStimulusRecordCreateStruct@@U1@@@YAPAUTAIStimulusRecordCreateStruct@@PAXABU0@@Z
// FUNCTION: SHH360 0x826374d0 ??$UninitializedCopyOpt@PAUTAIStimulusRecordCreateStruct@@PAU1@@detail@opt@@YAXPAUTAIStimulusRecordCreateStruct@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82637520 ??$MoveOpt@PAUTAIStimulusRecordCreateStruct@@PAU1@@detail@opt@@YAXPAUTAIStimulusRecordCreateStruct@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH360 0x832df010 static ??__Fs_UnstimulatedFacts@?7??DestimulateSensor@TAISensorBaseStimulatable@@MAAXXZ@YAXXZ
