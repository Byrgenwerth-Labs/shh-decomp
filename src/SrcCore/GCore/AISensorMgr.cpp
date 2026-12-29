#include "AISensorMgr.h"
#include "StdDynArray.hpp"
struct TAISensorBase;
#include "AITools.h"
// FUNCTION: SHH 0x1060b520 ??0?$TArray@PAUTAISensorBase@@@@QAE@XZ // FUNCTION: SHH360 0x825d8c68
// FUNCTION: SHH 0x1060b5a0 ??1?$TArray@PAUTAISensorBase@@@@UAE@XZ // FUNCTION: SHH360 0x825d9050
// FUNCTION: SHH 0x1060b690 ?Clear@?$TArray@PAUTAISensorBase@@@@QAEXXZ // FUNCTION: SHH360 0x825d90c8
// FUNCTION: SHH 0x1060b710 ?OnHeapSwitch@?$TArray@PAUTAISensorBase@@@@UAEXXZ // FUNCTION: SHH360 0x825d8cc0
// FUNCTION: SHH 0x1060b750 ?OnHeapReset@?$TArray@PAUTAISensorBase@@@@UAEXXZ // FUNCTION: SHH360 0x825d9110
// FUNCTION: SHH 0x1060b810 ?Add@?$TArray@PAUTAISensorBase@@@@QAEHABQAUTAISensorBase@@@Z // FUNCTION: SHH360 0x825d9a48
// FUNCTION: SHH 0x1060b970 ??_E?$TArray@PAUTAISensorBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825d9178
// FUNCTION: SHH 0x1060b9b0 ?At@?$TArray@PAUTAISensorBase@@@@QAEAAPAUTAISensorBase@@H@Z // FUNCTION: SHH360 0x825d8d18
// FUNCTION: SHH 0x1060baa0 ?Erase@?$TArray@PAUTAISensorBase@@@@QAEXPAPAUTAISensorBase@@0@Z // FUNCTION: SHH360 0x825d91c8
// FUNCTION: SHH 0x1060bb80 ?Expand@?$TArray@PAUTAISensorBase@@@@AAEXH@Z // FUNCTION: SHH360 0x825d9618
// FUNCTION: SHH 0x1060bc20 ?MoveToNewBuffer@?$TArray@PAUTAISensorBase@@@@AAEXXZ // FUNCTION: SHH360 0x825d9270
// FUNCTION: SHH 0x1060bcd0 ?SetAllocLength@?$TArray@PAUTAISensorBase@@@@QAEXH@Z // FUNCTION: SHH360 0x825d9300
// FUNCTION: SHH 0x1060be80 ?Allocate@?$TArray@PAUTAISensorBase@@@@CAPAPAUTAISensorBase@@H@Z // FUNCTION: SHH360 0x825d8da0
#include "AIDatabase.h"
template TArray<TAISensorBase*>::TArray();
template TArray<TAISensorBase*>::~TArray();
template void TArray<TAISensorBase*>::Clear();
template void TArray<TAISensorBase*>::OnHeapSwitch();
template void TArray<TAISensorBase*>::OnHeapReset();
template int TArray<TAISensorBase*>::Add(TAISensorBase* const&);
template TAISensorBase*& TArray<TAISensorBase*>::At(int);
template void TArray<TAISensorBase*>::Erase(TAISensorBase**, TAISensorBase**);
template void TArray<TAISensorBase*>::Expand(int);
template void TArray<TAISensorBase*>::MoveToNewBuffer();
template void TArray<TAISensorBase*>::SetAllocLength(int);
template TAISensorBase** TArray<TAISensorBase*>::Allocate(int);
#include "TGCoreInterface.h"
#include "AISensorBase.h"
#include "AIStimulusMgr.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIMgr.h"
TAISensorMgr::TAISensorMgr() // FUNCTION: SHH 0x1060a8e0 // FUNCTION: SHH360 0x825d9418
	: m_pAI(0), m_iSensorToUpdate(0), m_bSensorDeleted(false), m_fStimulusListNewIterationTime(0.0), m_bDoneProcessingStimuli(true), m_nRayCastCount(0)
{
}

TAISensorMgr::~TAISensorMgr() // FUNCTION: SHH 0x1060a990 // FUNCTION: SHH360 0x825d96c0
{
	Terminate();
}










void TAISensorMgr::Load() // FUNCTION: SHH 0x1060aa10 // FUNCTION: SHH360 0x825d8b78
{

}

void TAISensorMgr::Save() // FUNCTION: SHH 0x1060aa20 // FUNCTION: SHH360 0x825d8b80
{

}









void TAISensorMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x1060aa30 // FUNCTION: SHH360 0x825d8b88
{
	m_pAI = pAI;
}









void TAISensorMgr::Terminate() // FUNCTION: SHH 0x1060aa50 // FUNCTION: SHH360 0x825d94c8
{
	for (TAISensorBase** it = m_dAISensors.Begin(); it != m_dAISensors.End(); ++it)
	{
		TAISensorBase* pSensor = *it;
		delete pSensor;
	}

	m_dAISensors.Clear();
}













TAISensorBase* TAISensorMgr::AddAISensor(EAISensorType eSensorType) // FUNCTION: SHH 0x1060aae0 // FUNCTION: SHH360 0x825d9ba0
{


	TAISensorBase* pSensor = FindSensor(eSensorType);
	if (pSensor)
	{
		pSensor->IncrementSensorRefCount();
		return pSensor;
	}




	TAIDB_SensorRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetSensorRecord(eSensorType);


	if (!pRecord)
		Warning(WARNING_Programming, TString("Record for sensor \"%s\" could not be found in the database.  Please ensure you have the latest Engine/AI folder.", TAITools::SensorTypeNameFromEnum(eSensorType)).GetBufPtr());
	if (pRecord && pRecord->eSensorClass != SENSORTYPE_INVALID)
	{
		pSensor = AllocateSensor(pRecord->eSensorClass);
		if (pSensor)
		{
			m_dAISensors.Add(pSensor);
			pSensor->InitSensor(eSensorType, m_pAI);
		}
	}

	return pSensor;
}









void TAISensorMgr::RemoveAISensor(EAISensorType eSensorType) // FUNCTION: SHH 0x1060ac50 // FUNCTION: SHH360 0x825d9570
{
	TAISensorBase* pSensor = FindSensor(eSensorType);
	if (pSensor)
	{
		pSensor->DecrementSensorRefCount();
		if (pSensor->GetSensorRefCount() <= 0)
			m_bSensorDeleted = true;
	}
}













bool TAISensorMgr::DeleteAISensor(EAISensorType eSensorType) // FUNCTION: SHH 0x1060aca0 // FUNCTION: SHH360 0x825d9718
{
	for (TAISensorBase** it = m_dAISensors.Begin(); it != m_dAISensors.End(); ++it)
	{
		TAISensorBase* pSensor = *it;
		if (pSensor->GetSensorType() == eSensorType)
		{
			delete pSensor;
			m_dAISensors.Erase(it, it + 1);
			return true;
		}
	}

	return false;
}













TAISensorBase* TAISensorMgr::FindSensor(EAISensorType eSensorType) // FUNCTION: SHH 0x1060ad50 // FUNCTION: SHH360 0x825d8f88
{
	TAISensorBase* pSensor;
	for (int i = 0; i < m_dAISensors.Length(); ++i)
	{
		pSensor = m_dAISensors[i];
		if (pSensor && pSensor->GetSensorType() == eSensorType)
			return pSensor;
	}

	return 0;
}














TAISensorBase* TAISensorMgr::AllocateSensor(EAISensorType eSensorType) // FUNCTION: SHH 0x1060adc0 // FUNCTION: SHH360 0x825d8b90
{
	TAISensorBase* pSensor = TGCoreInterface::GetGCoreInterface()->AI_AllocateSensor(eSensorType);
	if (!pSensor)
	{
		ASSERTMSG(0, TString("TAISensorMgr::AllocateSensor(): Failed to allocate sensor \"%s\".  Update TGCoreInterface::AllocateAISensor().", TAITools::SensorTypeNameFromEnum(eSensorType)));
	}
	return pSensor;
}













bool TAISensorMgr::UpdateSensors(bool bUpdateDistributedSensors) // FUNCTION: SHH 0x1060aed0 // FUNCTION: SHH360 0x825d97c0
{
	TAISensorBase* pSensor;
	float fUpdateRate;


	if (m_bSensorDeleted)
	{







		// The loop ends at Begin(), not End(), so no sensor is ever visited; retail compiles it this way.


		for (TAISensorBase** it = m_dAISensors.Begin(); it != m_dAISensors.Begin(); ++it)
		{



			pSensor = *it;


			if (pSensor && pSensor->GetSensorRefCount() <= 0)
				DeleteAISensor(pSensor->GetSensorType());
		}

		m_bSensorDeleted = false;
	}



	float fCurTime = TAITools::GetElapsedTime();
	int nSensors = m_dAISensors.Length();


	if (nSensors == 0)
		return false;







	int iFirstSensor = m_iSensorToUpdate;
	if (iFirstSensor >= nSensors)
	{
		m_iSensorToUpdate = 0;
		iFirstSensor = 0;
	}

	bool bUpdatedDistributedSensor = false;
	int iSensor = iFirstSensor;





	while (bUpdateDistributedSensors)
	{
		pSensor = m_dAISensors[iSensor];
		iSensor = (iSensor + 1) % nSensors;

		fUpdateRate = pSensor->GetSensorUpdateRate();
		if (fUpdateRate == 0.0f)
		{
			pSensor->UpdateSensor();
		}
#ifdef _XBOX
		else if (!bUpdatedDistributedSensor && pSensor->GetNextSensorUpdateTime() <= fCurTime)
#else
		else if (!bUpdatedDistributedSensor && fCurTime >= pSensor->GetNextSensorUpdateTime())
#endif
		{
			bUpdatedDistributedSensor = pSensor->UpdateSensor();
			pSensor->SetNextSensorUpdateTime(fCurTime + fUpdateRate);
			if (bUpdatedDistributedSensor)
				m_iSensorToUpdate = iSensor;
		}



		if (iSensor == iFirstSensor)
			break;
	}






	m_pAI->GetBrain()->Set_LastSensorUpdateTime(TAIMgr::GetElapsedTime());


	return bUpdatedDistributedSensor;
}









bool TAISensorMgr::StimulateSensors(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1060b080 // FUNCTION: SHH360 0x825d8e18
{
	TAISensorBase** it;
	bool bStimulated = false;
	for (it = m_dAISensors.Begin(); it != m_dAISensors.End(); ++it)
	{
		TAISensorBase* pSensor = *it;
		if (pSensor && pSensor->StimulateSensor(pStimulusRecord))
			bStimulated = true;
	}

	return bStimulated;
}















void TAISensorMgr::HandlesSense(unsigned int nCycle) // FUNCTION: SHH 0x1060b100 // FUNCTION: SHH360 0x825d8ea8
{
	for (TAISensorBase** it = m_dAISensors.Begin(); it != m_dAISensors.End(); ++it)
	{
		TAISensorBase* pSensor = *it;
		if (pSensor)
			pSensor->DestimulateSensor();
	}
}











void TAISensorMgr::ClearProcessedStimuli() // FUNCTION: SHH 0x1060b170 // FUNCTION: SHH360 0x825d95c0
{
	m_dProcessedStimuli.Clear();
	m_fStimulusListNewIterationTime = TAITools::GetElapsedTime();
}










bool TAISensorMgr::ProcessStimulus(TAIStimulusRecord* pRecord) // FUNCTION: SHH 0x1060b1a0 // FUNCTION: SHH360 0x825d99b8
{
	// A stimulus is processed once per iteration of the stimulus list.
	for (unsigned int* it = m_dProcessedStimuli.Begin(); it != m_dProcessedStimuli.End(); ++it)
	{
		unsigned int stimulusID = *it;
		if (stimulusID == pRecord->m_stimulusID)
			return false;
	}

	m_dProcessedStimuli.Add(pRecord->m_stimulusID);
	return true;
}












int TAISensorMgr::GetRayCastCount() const // FUNCTION: SHH 0x1060b220 // FUNCTION: SHH360 0x825d8c40
{
	return m_nRayCastCount;
}

void TAISensorMgr::ClearRayCastCount() // FUNCTION: SHH 0x1060b240 // FUNCTION: SHH360 0x825d8c48
{
	m_nRayCastCount = 0;
}

void TAISensorMgr::IncrementRayCastCount() // FUNCTION: SHH 0x1060b260 // FUNCTION: SHH360 0x825d8c58
{
	m_nRayCastCount++;
}





// FUNCTION: SHH 0x1060b4e0 ??_ETAISensorMgr@@UAEPAXI@Z // FUNCTION: SHH360 0x825d9b28

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825d8b30 ?GetNextSensorUpdateTime@TAISensorBase@@QBANXZ
// FUNCTION: SHH360 0x825d8b38 ?SetNextSensorUpdateTime@TAISensorBase@@QAAXN@Z
// FUNCTION: SHH360 0x825d8b40 ?IncrementSensorRefCount@TAISensorBase@@QAAXXZ
// FUNCTION: SHH360 0x825d8b50 ?DecrementSensorRefCount@TAISensorBase@@QAAXXZ
// FUNCTION: SHH360 0x825d8b60 ?GetSensorRefCount@TAISensorBase@@QAAHXZ
// FUNCTION: SHH360 0x825d8b68 ?GetSensorType@TAISensorBase@@QBA?AW4EAISensorType@@XZ
// FUNCTION: SHH360 0x825d8b70 ?Set_LastSensorUpdateTime@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x825d8ce0 ?Length@?$TArray@PAUTAISensorBase@@@@QBAHXZ
// FUNCTION: SHH360 0x825d8ce8 ?Begin@?$TArray@PAUTAISensorBase@@@@QAAPAPAUTAISensorBase@@XZ
// FUNCTION: SHH360 0x825d8cf0 ?End@?$TArray@PAUTAISensorBase@@@@QAAPAPAUTAISensorBase@@XZ
// FUNCTION: SHH360 0x825d8d08 ?IsPtrType@?$type_utils@PAUTAISensorBase@@@@SA_NXZ
// FUNCTION: SHH360 0x825d8d10 ?IsInGlobalHeap@?$type_utils@PAUTAISensorBase@@@@SA_NPBUTAISensorBase@@@Z
// FUNCTION: SHH360 0x825d8dc8 ??$DestroyOpt@PAPAUTAISensorBase@@@detail@opt@@YAXPAPAUTAISensorBase@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825d8dd0 ??$UninitializedCopyOpt@PAPAUTAISensorBase@@PAPAU1@@detail@opt@@YAXPAPAUTAISensorBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825d8df8 ??$MoveOpt@PAUTAISensorBase@@@detail@opt@@YAXPAPAUTAISensorBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825d8f30 ??A?$TArray@PAUTAISensorBase@@@@QAAAAPAUTAISensorBase@@H@Z
// FUNCTION: SHH360 0x825d8f38 ??$Destroy@PAPAUTAISensorBase@@@opt@@YAXPAPAUTAISensorBase@@0@Z
// FUNCTION: SHH360 0x825d8f40 ??$UninitializedCopy@PAPAUTAISensorBase@@PAPAU1@@opt@@YAXPAPAUTAISensorBase@@00@Z
// FUNCTION: SHH360 0x825d8f68 ??$Move@PAPAUTAISensorBase@@PAPAU1@@opt@@YAXPAPAUTAISensorBase@@00@Z
