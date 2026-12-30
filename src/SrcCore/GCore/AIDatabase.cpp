#include "AIDatabase.h"
#include "AIDebug.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TGCoreInterface.h"
#include "StdFileName.h"
#include "StdSimple.h"
#include "XMLDataLoader.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdMem_Helper.h"
// GLOBAL: SHH 0x11a9d670
bool TAIDatabaseMgr::m_bResourceCallbackCalled = false;

// GLOBAL: SHH 0x11a9d674
TAIDatabaseMgr* TAIDatabaseMgr::s_pDBMGR = 0;

// GLOBAL: SHH 0x11a9d678
TArray<TAIObjectBase*> TAIDatabaseMgr::s_dNotifyOnRefresh;
// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#endif
#include "AIMgr.h"
#include "GObjects/AI.h"
#include "AIAttributes.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
































void TAIDatabaseMgr::ResourceCallback(const char* pRootDir, const char* pDirectory, const char* pName, void* pAppData) // FUNCTION: SHH 0x1062a700 // FUNCTION: SHH360 0x8261ff90
{
	m_bResourceCallbackCalled = true;





	TAIDatabaseMgr* pDBMgr = static_cast<TAIDatabaseMgr*>(pAppData);
	if (!pRootDir || !pDirectory || !pName)
		return;


	if (!StrICmp(pRootDir, "ai\\constants"))
	{
		if (!pDBMgr->LoadConstantsData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: Failed to load constants from \"%s\".", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\sensors"))
	{
		if (!pDBMgr->LoadSensorData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The sensor record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\actionsets"))
	{
		if (!pDBMgr->LoadActionSetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The action set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\goalsets"))
	{
		if (!pDBMgr->LoadGoalSetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The goal set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\actions"))
	{
		if (!pDBMgr->LoadActionData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The action record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\goals"))
	{
		if (!pDBMgr->LoadGoalData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The goal record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\stimuli"))
	{
		if (!pDBMgr->LoadStimulusData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The stimulus record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\attributes"))
	{
		if (!pDBMgr->LoadAttributeSetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The attribute set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\activities"))
	{
		if (!pDBMgr->LoadActivityData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The activity record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\activitysets"))
	{
		if (!pDBMgr->LoadActivitySetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The activity set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (StrIStr(pName, "NavProps"))
	{
		if (!pDBMgr->LoadNavMeshFlagData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The nav mesh flag record \"%s\" could not be loaded.", pName));
		}
	}
}














TAIDatabaseMgr::TAIDatabaseMgr() // FUNCTION: SHH 0x1062adb0 // FUNCTION: SHH360 0x825f9270
	: m_bTablesInitialized(false), m_pConstantsRecord(0), m_pNavMeshFlagsRecord(0)
{
	s_pDBMGR = this;

}

TAIDatabaseMgr::~TAIDatabaseMgr() // FUNCTION: SHH 0x1062b0a0 // FUNCTION: SHH360 0x82609a88
{


	DeleteAllData();


	s_dNotifyOnRefresh.Clear();
	s_pDBMGR = 0;


}

bool TAIDatabaseMgr::LoadAIData() // FUNCTION: SHH 0x1062b370 // The shared PC static-parameter layout still places the binary XML flags at the X360 offsets. // FUNCTION: SHH360 0x826204f0
{

	bool bDebugLock = IEngine()->Res()->IsDebugLockEnabled();
	if (!bDebugLock)
		IEngine()->Res()->BeginDebugLock();



	DeleteAllData();

	enum { AI_DATABASE_HASH_DIVISOR = 101 };
	Mem_PushCategory("AIDatabaseHashes", MEMORYGROUP_PROGRAMMING);
	if (!m_dActionRecords.GetDivisor())
	{
		m_dActionRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dStimulusRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dSensorRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dActionSetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dGoalRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dGoalSetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dAttributeSetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dActivitySetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dActivityRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
	}
	Mem_PopCategory("AIDatabaseHashes");



	m_nNumActions = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfActions();
	m_nNumGoals = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfGoals();
	m_nNumSensors = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfSensors();
	m_nNumCharClasses = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfCharacterClasses();
	m_nNumActivities = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfActivities();


	if (IStandard->base.pIF->pStaticParams && (IStandard->base.pIF->pStaticParams->genBinaryXML || IStandard->base.pIF->pStaticParams->forceGenBinaryXML))
	{
		IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_XML, ResourceCallback, this);
	}
	else if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_BINARY_XML, ResourceCallback, this);
		if (!m_bResourceCallbackCalled)
			IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_XML, ResourceCallback, this);
	}
	else
	{
		IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_XML, ResourceCallback, this);
	}

	if (!bDebugLock)
		IEngine()->Res()->EndDebugLock();

	SendRefreshNotifications();








#ifdef _XBOX
	if (!GetNumActionRecords() || !GetNumStimulusRecords() || !GetNumSensorRecords() ||
		!GetNumActionSetRecords() || !GetNumGoalSetRecords() || !GetNumGoalRecords() ||
		!GetNumAttributeSetRecords() || !GetNumActivityRecords() || !GetNumActivitySetRecords() ||
#else
	// Retail repeats the sensor check for the action sets, goals and goal sets.
	if (!m_dActionRecords.Length() || !m_dStimulusRecords.Length() || !m_dSensorRecords.Length() ||
		!m_dSensorRecords.Length() || !m_dSensorRecords.Length() || !m_dSensorRecords.Length() ||
		!m_dAttributeSetRecords.Length() || !m_dActivityRecords.Length() || !m_dActivitySetRecords.Length() ||
#endif
		!m_pConstantsRecord || !m_pNavMeshFlagsRecord)
		return false;



	return true;
}

bool TAIDatabaseMgr::DeleteAllData() // FUNCTION: SHH 0x1062b7c0 // FUNCTION: SHH360 0x826052d8
{

	bool bSuccess = true;
	if (!DeleteAllActionData())
		bSuccess = false;

	if (!DeleteAllGoalData())
		bSuccess = false;

	if (!DeleteAllStimulusData())
		bSuccess = false;

	if (!DeleteAllSensorData())
		bSuccess = false;

	if (!DeleteAllActionSetData())
		bSuccess = false;

	if (!DeleteAllGoalSetData())
		bSuccess = false;

	if (!DeleteAllAttributeSetData())
		bSuccess = false;

	if (!DeleteAllActivityData())
		bSuccess = false;

	if (!DeleteAllActivitySetData())
		bSuccess = false;

	if (m_pConstantsRecord)
	{
		delete m_pConstantsRecord;
		m_pConstantsRecord = 0;
	}

	if (m_pNavMeshFlagsRecord)
	{
		delete m_pNavMeshFlagsRecord;
		m_pNavMeshFlagsRecord = 0;
	}

	return bSuccess;
}

bool TAIDatabaseMgr::DeleteAllActivitySetData() // FUNCTION: SHH 0x1062b980 // FUNCTION: SHH360 0x825feba0
{
	for (THash<TAIDB_ActivitySetRecord*>::iterator it = m_dActivitySetRecords.begin(); it != m_dActivitySetRecords.end(); it++)
	{


		TAIDB_ActivitySetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActivitySetRecords.Clear();

	return true;
}

bool TAIDatabaseMgr::DeleteAllActivityData() // FUNCTION: SHH 0x1062bab0 // FUNCTION: SHH360 0x826020c8
{
	for (THash<TAIDB_ActivityRecord*>::iterator it = m_dActivityRecords.begin(); it != m_dActivityRecords.end(); it++)
	{


		TAIDB_ActivityRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActivityRecords.Clear();

	return true;
}

bool TAIDatabaseMgr::DeleteAllActionData() // FUNCTION: SHH 0x1062bba0 // FUNCTION: SHH360 0x82602188
{
	for (THash<TAIDB_ActionRecord*>::iterator it = m_dActionRecords.begin(); it != m_dActionRecords.end(); it++)
	{


		TAIDB_ActionRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActionRecords.Clear();

	return true;
}

bool TAIDatabaseMgr::DeleteAllStimulusData() // FUNCTION: SHH 0x1062bc90 // FUNCTION: SHH360 0x82602260
{
	for (THash<TAIDB_StimulusRecord*>::iterator it = m_dStimulusRecords.begin(); it != m_dStimulusRecords.end(); it++)
	{


		TAIDB_StimulusRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dStimulusRecords.Clear();

	return true;
}

bool TAIDatabaseMgr::DeleteAllSensorData() // FUNCTION: SHH 0x1062bd70 // FUNCTION: SHH360 0x82602320
{
	for (THash<TAIDB_SensorRecord*>::iterator it = m_dSensorRecords.begin(); it != m_dSensorRecords.end(); it++)
	{


		TAIDB_SensorRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dSensorRecords.Clear();

	return true;
}

bool TAIDatabaseMgr::DeleteAllActionSetData() // FUNCTION: SHH 0x1062be60 // FUNCTION: SHH360 0x825fedb8
{
	for (THash<TAIDB_ActionSetRecord*>::iterator it = m_dActionSetRecords.begin(); it != m_dActionSetRecords.end(); it++)
	{


		TAIDB_ActionSetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActionSetRecords.Clear();

	return true;
}
bool TAIDatabaseMgr::DeleteAllGoalSetData() // FUNCTION: SHH 0x1062bf90 // FUNCTION: SHH360 0x825fee68
{
	for (THash<TAIDB_GoalSetRecord*>::iterator it = m_dGoalSetRecords.begin(); it != m_dGoalSetRecords.end(); it++)
	{


		TAIDB_GoalSetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dGoalSetRecords.Clear();

	return true;
}
bool TAIDatabaseMgr::DeleteAllGoalData() // FUNCTION: SHH 0x1062c0c0 // FUNCTION: SHH360 0x826023e8
{
	for (THash<TAIDB_GoalRecord*>::iterator it = m_dGoalRecords.begin(); it != m_dGoalRecords.end(); it++)
	{


		TAIDB_GoalRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dGoalRecords.Clear();

	return true;
}

bool TAIDatabaseMgr::DeleteAllAttributeSetData() // FUNCTION: SHH 0x1062c1b0 // FUNCTION: SHH360 0x826024c0
{
	for (THash<TAIDB_AttributeSetRecord*>::iterator it = m_dAttributeSetRecords.begin(); it != m_dAttributeSetRecords.end(); it++)
	{



		TAIDB_AttributeSetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}



	m_dAttributeSetRecords.Clear();

	return true;
}


bool TAIDatabaseMgr::LoadActivitySetData(const char* filename) // FUNCTION: SHH 0x1062c2a0 // FUNCTION: SHH360 0x8261f230
{
	TAIXMLActivitySetList activitySetList;
	bool bSuccess = DeserializeRecords(filename, "ai\\activitysets", "ActivitySetList", activitySetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int iActivitySet = 0; iActivitySet < activitySetList.dActivitySets.Length(); iActivitySet++)
		{
			TAIXMLActivitySet& activitySet = activitySetList.dActivitySets[iActivitySet];
			TAIDB_ActivitySetRecord* pExisting = GetActivitySetRecord(*activitySet.setName);








			ASSERTMSG(!pExisting, TString("TAIDatabaseMgr::LoadActivitySetData(): The activity set \"%s\" already exists.", *activitySet.setName));

			TAIDB_ActivitySetRecord* pNewRec = new TAIDB_ActivitySetRecord(activitySet);
			ASSERTMSG(pNewRec, "AI: The activity set record could not be allocated.");

			pNewRec->activitySetID = TAITools::GetStringHash(*pNewRec->activitySetName);
			TAIDB_ActivitySetRecord* pTmp;
			if (!m_dActivitySetRecords.Find(pTmp, pNewRec->activitySetID))
				m_dActivitySetRecords.Insert(pNewRec->activitySetID, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;












}


bool TAIDatabaseMgr::LoadActionSetData(const char* filename) // FUNCTION: SHH 0x1062c5c0 // FUNCTION: SHH360 0x8261f578
{
	TAIXMLActionSetList actionSetList;
	bool bSuccess = DeserializeRecords(filename, "ai\\actionsets", "ActionSetList", actionSetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int iActionSet = 0; iActionSet < actionSetList.dActionSets.Length(); iActionSet++)
		{
			TAIXMLActionSet& actionSet = actionSetList.dActionSets[iActionSet];
			unsigned int nHash = TAITools::GetStringHash(*actionSet.setName);
			TAIDB_ActionSetRecord* pExisting = GetActionSetRecord(nHash);










			ASSERTMSG(!pExisting, TString("TAIDatabaseMgr::LoadActionSetData(): The action set \"%s\" already exists.", *actionSet.setName));

			TAIDB_ActionSetRecord* pNewRec = new TAIDB_ActionSetRecord(actionSet);
			ASSERTMSG(pNewRec, "AI: The action set record could not be allocated.");

			pNewRec->actionSetID = nHash;
			TAIDB_ActionSetRecord* pTmp;
			if (!m_dActionSetRecords.Find(pTmp, pNewRec->actionSetID))
				m_dActionSetRecords.Insert(pNewRec->actionSetID, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;












}

bool TAIDatabaseMgr::LoadGoalSetData(const char* filename) // FUNCTION: SHH 0x1062c8f0 // FUNCTION: SHH360 0x8261f878
{
	TAIXMLGoalSetList goalSetList;
	bool bSuccess = DeserializeRecords(filename, "ai\\goalsets", "GoalSetList", goalSetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int iGoalSet = 0; iGoalSet < goalSetList.dGoalSets.Length(); iGoalSet++)
		{
			TAIXMLGoalSet& goalSet = goalSetList.dGoalSets[iGoalSet];






			TAIDB_GoalSetRecord* pNewRec = new TAIDB_GoalSetRecord(goalSet);
			ASSERTMSG(pNewRec, "AI: The goal set record could not be allocated.");

			pNewRec->goalSetID = TAITools::GetStringHash(*pNewRec->goalSetName);
			TAIDB_GoalSetRecord* pTmp;
			if (!m_dGoalSetRecords.Find(pTmp, pNewRec->goalSetID))
				m_dGoalSetRecords.Insert(pNewRec->goalSetID, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;













}


bool TAIDatabaseMgr::LoadActivityData(const char* filename) // FUNCTION: SHH 0x1062cb50 // FUNCTION: SHH360 0x8261e500
{



	TAIXMLActivityList activityList;
	bool bSuccess = DeserializeRecords(filename, "ai\\activities", "ActivityList", activityList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);

	if (bSuccess)
	{


		for (int i = 0; i < activityList.dActivities.Length(); i++)
		{
			TAIXMLActivity& xmlData = activityList.dActivities.At(i);
			TAIDB_ActivityRecord* pNewRec = new TAIDB_ActivityRecord(xmlData);

			ASSERTMSG(pNewRec, "AI: The activity record could not be allocated.");



			TAIDB_ActivityRecord* pOldRec;
			if (!m_dActivityRecords.Find(pOldRec, pNewRec->eActivity))

				m_dActivityRecords.Insert(pNewRec->eActivity, pNewRec);

			else



				delete pNewRec;

		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");

	return bSuccess;
}

bool TAIDatabaseMgr::LoadGoalData(const char* filename) // FUNCTION: SHH 0x1062cdc0 // FUNCTION: SHH360 0x8261fa90
{
	TAIXMLGoalList goalList;
	bool bSuccess = DeserializeRecords(filename, "ai\\goals", "GoalList", goalList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < goalList.dGoals.Length(); i++)
		{
			TAIXMLGoal& xmlRecord = goalList.dGoals.At(i);






			TAIDB_GoalRecord* pNewRec = new TAIDB_GoalRecord(xmlRecord);
			ASSERTMSG(pNewRec, "AI: The goal record could not be allocated.");

			TAIDB_GoalRecord* pOldRec;
			if (!m_dGoalRecords.Find(pOldRec, pNewRec->eGoalType))
				m_dGoalRecords.Insert(pNewRec->eGoalType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}

bool TAIDatabaseMgr::LoadConstantsData(const char* filename) // FUNCTION: SHH 0x1062d000 // FUNCTION: SHH360 0x82609c98
{


	ASSERTMSG(!m_pConstantsRecord, "TAIDatabase: The constants record has already been created.");

	m_pConstantsRecord = TGCoreInterface::GetGCoreInterface()->AI_AllocateConstantsRecord();
	ASSERTMSG(m_pConstantsRecord, "TAIDatabase: The constants record could not be allocated.");



	bool bSuccess = DeserializeRecords(filename, "ai\\constants", "Constants", *m_pConstantsRecord);

	return bSuccess;
}

bool TAIDatabaseMgr::LoadActionData(const char* filename) // FUNCTION: SHH 0x1062d160 // FUNCTION: SHH360 0x8261e7b8
{
	TAIXMLActionList actionList;
	bool bSuccess = DeserializeRecords(filename, "ai\\actions", "ActionList", actionList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < actionList.dActions.Length(); i++)
		{
			TAIXMLAction& xmlData = actionList.dActions.At(i);






			TAIDB_ActionRecord* pNewRec = new TAIDB_ActionRecord(xmlData);
			ASSERTMSG(pNewRec, "AI: The action record could not be allocated.");

			TAIDB_ActionRecord* pOldRec;
			if (!m_dActionRecords.Find(pOldRec, pNewRec->eActionType))
				m_dActionRecords.Insert(pNewRec->eActionType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}

bool TAIDatabaseMgr::LoadAttributeSetData(const char* filename) // FUNCTION: SHH 0x1062d390 // FUNCTION: SHH360 0x82609df8
{


	TAIXMLAttributeSetList* pAttribSetList = TGCoreInterface::GetGCoreInterface()->AI_AllocateAttributeXmlTemplate();
	if (!pAttribSetList)
	{
		ASSERTMSG(0, "TAIDatabaseMgr::LoadAttributeSetData(): Failed to allocate AttributeSet XML .");
		return false;
	}





	TAIXMLActionList actionList; // R36: unused local retained in retail frame
	bool bSuccess = DeserializeRecords(filename, "ai\\attributes", "AttributeSetList", *pAttribSetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);

	if (bSuccess)
	{


		for (int iAttribSet = 0; iAttribSet < pAttribSetList->GetNumAttribSets(); iAttribSet++)
		{
			TAIDB_AttributeSetRecord* pNewRec = TGCoreInterface::GetGCoreInterface()->AI_AllocateAttributeDBRecord();
			TAIDB_AttributeSetRecord* pRec = pAttribSetList->GetRecordByIndex(iAttribSet);
			if (pRec)
			{
				pNewRec->CopyFrom(*pRec);
			}


			pNewRec->attribSetID = TAITools::GetStringHash(pNewRec->attribSetName.GetBufPtr());
			ASSERTMSG(pNewRec, "AI: The attribute set record could not be allocated.");







			TAIDB_AttributeSetRecord* pTmp;
			if (!m_dAttributeSetRecords.Find(pTmp, pNewRec->attribSetID))
			{
				m_dAttributeSetRecords.Insert(pNewRec->attribSetID, pNewRec);
			}
			else
			{
				delete pNewRec;
			}
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	delete pAttribSetList;
	return bSuccess;
}

bool TAIDatabaseMgr::LoadStimulusData(const char* filename) // FUNCTION: SHH 0x1062d6a0 // FUNCTION: SHH360 0x8261e9e0
{
	TAIXMLStimulusList stimulusList;
	bool bSuccess = DeserializeRecords(filename, "ai\\stimuli", "StimulusList", stimulusList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < stimulusList.dStimuli.Length(); i++)
		{
			TAIXMLStimulusType& xmlData = stimulusList.dStimuli.At(i);






			TAIDB_StimulusRecord* pNewRec = new TAIDB_StimulusRecord(xmlData);
			ASSERTMSG(pNewRec, "AI: The stimulus record could not be allocated.");

			TAIDB_StimulusRecord* pOldRec;
			if (!m_dStimulusRecords.Find(pOldRec, pNewRec->eStimulusType))
				m_dStimulusRecords.Insert(pNewRec->eStimulusType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}

bool TAIDatabaseMgr::LoadSensorData(const char* filename) // FUNCTION: SHH 0x1062d8c0 // FUNCTION: SHH360 0x8261fd18
{
	TAIXMLSensorList sensorList;
	bool bSuccess = DeserializeRecords(filename, "ai\\sensors", "SensorList", sensorList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < sensorList.dSensors.Length(); i++)
		{
			TAIXMLSensor& xmlData = sensorList.dSensors.At(i);






			TAIDB_SensorRecord* pNewRec = new TAIDB_SensorRecord(xmlData);
			ASSERTMSG(pNewRec, "AI: The sensor record could not be allocated.");

			TAIDB_SensorRecord* pOldRec = 0;
			if (!m_dSensorRecords.Find(pOldRec, pNewRec->eSensorType))
				m_dSensorRecords.Insert(pNewRec->eSensorType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}

bool TAIDatabaseMgr::LoadNavMeshFlagData(const char* filename) // FUNCTION: SHH 0x1062db00 // FUNCTION: SHH360 0x82619ba0
{


	ASSERTMSG(!m_pNavMeshFlagsRecord, "TAIDatabase: The navmesh flags record has already been created.");
	m_pNavMeshFlagsRecord = new TAIDB_NavMeshFlagsRecord;
	ASSERTMSG(m_pNavMeshFlagsRecord, "TAIDatabase: The constants record could not be allocated.");




	bool bSuccess = false;
	if (TSurfaceEdgePropertyManager::GetInstance())
	{

		const TSurfaceEdgePropertyManager::TPropertyGroupList& groupList = TSurfaceEdgePropertyManager::GetInstance()->GetNavMeshProps();

		bSuccess = m_pNavMeshFlagsRecord->LoadFromGroupList(groupList);
	}
	else
	{
		bSuccess = DeserializeRecords(filename, "gameinfo", "NavPropList", *m_pNavMeshFlagsRecord);
	}

	return bSuccess;
}

bool TAIDB_NavMeshFlagsRecord::LoadFromGroupList(const TSurfaceEdgePropertyManager::TPropertyGroupList& groupList) // FUNCTION: SHH 0x1062dcc0 // FUNCTION: SHH360 0x82602568
{
	TXMLNavmeshFacePropGroup propGroupFaces;
	TXMLNavmeshFacePropGroup propGroupChars;
	TXMLNavmeshEdgePropGroup propGroupEdges;


	for (unsigned int iGrp = 0, n = groupList.m_dGroups.Length(); iGrp < n; ++iGrp)
	{
		if (!groupList.m_dGroups[iGrp])
			continue;

		const TBasePropertyGroup& group = *groupList.m_dGroups[iGrp];

		if (group.m_name == TIDStringLiteral("Nav Face Properties"))
		{
			for (unsigned int iProp = 0, nProp = group.m_properties.Length(); iProp < nProp; ++iProp)
			{
				TXMLNavmeshFacePropFlag& facePropFlag = propGroupFaces.dFaceFlags.AddAndGet(TXMLNavmeshFacePropFlag());
				facePropFlag.flagName = group.m_properties[iProp]->m_name;
			}
		}
		else if (group.m_name == TIDStringLiteral("Disallow Characters"))
		{
			for (unsigned int iProp = 0, nProp = group.m_properties.Length(); iProp < nProp; ++iProp)
			{
				TXMLNavmeshFacePropFlag& facePropFlag = propGroupChars.dFaceFlags.AddAndGet(TXMLNavmeshFacePropFlag());
				facePropFlag.flagName = group.m_properties[iProp]->m_name;
			}
		}
		else if (group.m_name == TIDStringLiteral("Nav Edge Properties"))
		{
			for (unsigned int iProp = 0, nProp = group.m_properties.Length(); iProp < nProp; ++iProp)
			{
				TXMLNavmeshEdgePropFlag& edgePropFlag = propGroupEdges.dEdgeFlags.AddAndGet(TXMLNavmeshEdgePropFlag());
				edgePropFlag.flagName = group.m_properties[iProp]->m_name;
			}
		}
	}



	for (unsigned int iFlag = 0; iFlag < (unsigned int)propGroupFaces.dFaceFlags.Length(); ++iFlag)
	{
		m_dFaceFlagNames.Add(propGroupFaces.dFaceFlags.At(iFlag).flagName);
	}

	for (unsigned int iFlag = 0; iFlag < (unsigned int)propGroupChars.dFaceFlags.Length(); ++iFlag)
	{
		for (unsigned int iTestClass = 0; iTestClass < (unsigned int)TAITools::GetNumCharacterClasses(); ++iTestClass)
		{
			TIDString idCharClass(TAITools::CharClassNameFromEnum((EAICharClass)iTestClass));
			if (idCharClass == propGroupChars.dFaceFlags[iFlag].flagName)
			{
				m_dDisallowCharacterBits.Set(iTestClass, 0);

				break;
			}
		}
	}

	for (unsigned int iFlag = 0; iFlag < (unsigned int)propGroupEdges.dEdgeFlags.Length(); ++iFlag)
	{
		m_dEdgeFlagNames.Add(propGroupEdges.dEdgeFlags.At(iFlag).flagName);
	}

	return true;
}

TAIDB_StimulusRecord* TAIDatabaseMgr::GetStimulusRecord(EAIStimulusType eStimType) // FUNCTION: SHH 0x1062e560 // FUNCTION: SHH360 0x825fc7d8
{


	TAIDB_StimulusRecord* pStimRec;
	if (m_dStimulusRecords.Find(pStimRec, eStimType))
	{
		return pStimRec;
	}



	return 0;
}

TAIDB_ActionRecord* TAIDatabaseMgr::GetActionRecord(EAIActionType eAction) // FUNCTION: SHH 0x1062e590 // FUNCTION: SHH360 0x825fc818
{


	TAIDB_ActionRecord* pActionRec;
	if (m_dActionRecords.Find(pActionRec, eAction))
	{
		return pActionRec;
	}



	return 0;
}


TAIDB_SensorRecord* TAIDatabaseMgr::GetSensorRecord(EAISensorType eSensorType) // FUNCTION: SHH 0x1062e5c0 // FUNCTION: SHH360 0x825fc858
{


	TAIDB_SensorRecord* pSensorRec;
	if (m_dSensorRecords.Find(pSensorRec, eSensorType))
	{
		return pSensorRec;
	}



	return 0;
}

TAIDB_ActionSetRecord* TAIDatabaseMgr::GetActionSetRecord(unsigned int actionSetID) // FUNCTION: SHH 0x1062e5f0 // FUNCTION: SHH360 0x825fc898
{


	TAIDB_ActionSetRecord* pActionSetRec;
	if (m_dActionSetRecords.Find(pActionSetRec, actionSetID))
	{
		return pActionSetRec;
	}



	return 0;
}

TAIDB_ActivitySetRecord* TAIDatabaseMgr::GetActivitySetRecord(unsigned int activitySetID) // FUNCTION: SHH 0x1062e620 // FUNCTION: SHH360 0x825fc8d8
{


	TAIDB_ActivitySetRecord* pActivitySetRec;
	if (m_dActivitySetRecords.Find(pActivitySetRec, activitySetID))
	{
		return pActivitySetRec;
	}



	return 0;
}


TAIDB_GoalRecord* TAIDatabaseMgr::GetGoalRecord(EAIGoalType eGoalType) // FUNCTION: SHH 0x1062e660 // FUNCTION: SHH360 0x825fc918
{


	TAIDB_GoalRecord* pGoalRec;
	if (m_dGoalRecords.Find(pGoalRec, eGoalType))
	{
		return pGoalRec;
	}



	return 0;
}

TAIDB_ActivityRecord* TAIDatabaseMgr::GetActivityRecord(EAIActivityType eActivityType) // FUNCTION: SHH 0x1062e6a0 // FUNCTION: SHH360 0x825fc958
{


	TAIDB_ActivityRecord* pActivityRec;
	if (m_dActivityRecords.Find(pActivityRec, eActivityType))
	{
		return pActivityRec;
	}



	return 0;
}


TAIDB_GoalSetRecord* TAIDatabaseMgr::GetGoalSetRecord(unsigned int goalSetID) // FUNCTION: SHH 0x1062e6e0 // FUNCTION: SHH360 0x825fc998
{


	TAIDB_GoalSetRecord* pRecord;
	if (m_dGoalSetRecords.Find(pRecord, goalSetID))
	{
		return pRecord;
	}



	return 0;
}

TAIDB_AttributeSetRecord* TAIDatabaseMgr::GetAttributeSetRecord(unsigned int attribSetID) // FUNCTION: SHH 0x1062e720 // FUNCTION: SHH360 0x825fc9d8
{


	TAIDB_AttributeSetRecord* pRecord;
	if (m_dAttributeSetRecords.Find(pRecord, attribSetID))
	{
		return pRecord;
	}



	return 0;
}

TAIDB_AttributeSetRecord* TAIDatabaseMgr::GetAttributeSetRecord(const char* attribSetName) // FUNCTION: SHH 0x1062e760 // FUNCTION: SHH360 0x825fca18
{
	return GetAttributeSetRecord(TAITools::GetStringHash(attribSetName));


}

TAIDB_ActionSetRecord* TAIDatabaseMgr::GetActionSetRecord(const char* actionSetName) // FUNCTION: SHH 0x1062e790 // FUNCTION: SHH360 0x825fca70
{
	return GetActionSetRecord(TAITools::GetStringHash(actionSetName));


}

TAIDB_GoalSetRecord* TAIDatabaseMgr::GetGoalSetRecord(const char* goalSetName) // FUNCTION: SHH 0x1062e7c0 // FUNCTION: SHH360 0x825fcac8
{
	return GetGoalSetRecord(TAITools::GetStringHash(goalSetName));


}

TAIDB_ActivitySetRecord* TAIDatabaseMgr::GetActivitySetRecord(const char* activitySetName) // FUNCTION: SHH 0x1062e7f0 // FUNCTION: SHH360 0x825fcb20
{
	return GetActivitySetRecord(TAITools::GetStringHash(activitySetName));


}

void TAIDatabaseMgr::RegisterNotifyOnRefresh(TAIObjectBase* pObjectBase) // FUNCTION: SHH 0x1062e820 // FUNCTION: SHH360 0x825ff008
{

	if (!s_dNotifyOnRefresh.Contains(pObjectBase))
	{
		s_dNotifyOnRefresh.Add(pObjectBase);
	}

}

void TAIDatabaseMgr::UnRegisterNotifyOnRefresh(TAIObjectBase* pObjectBase) // FUNCTION: SHH 0x1062e850 // FUNCTION: SHH360 0x825fcb78
{

	int iIndex;
	if (s_dNotifyOnRefresh.FindItem(pObjectBase, iIndex))
	{

		s_dNotifyOnRefresh.Erase(s_dNotifyOnRefresh.Begin() + iIndex);
	}
}

void TAIDatabaseMgr::SendRefreshNotifications() // FUNCTION: SHH 0x1062e8a0 // FUNCTION: SHH360 0x825fcbe0
{



	TArray<TAI*>* pdList = TAIMgr::GetRegisteredAIList();
	if (pdList)
	{
		for (unsigned int iAI = 0; iAI < (unsigned int)pdList->Length(); ++iAI)
		{
			TAI* pAI = pdList->At(iAI);


			TAIDB_AttributeSetRecord* pAttribsDB = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(pAI->GetAttributes()->Get_AttributeSetID());

			if (pAttribsDB)
			{
				pAI->GetAttributes()->SynchToAttribRecord(pAttribsDB);
			}
		}
	}




	for (unsigned int iNotify = 0; iNotify < (unsigned int)s_dNotifyOnRefresh.Length(); ++iNotify)
	{
		TAIObjectBase* pObject = s_dNotifyOnRefresh.At(iNotify);
		if (pObject)
		{
			pObject->NotifyDatabaseRefreshed();
		}
	}

}






template <class T>
bool TAIDatabaseMgr::DeserializeRecords(const char* szFilename, const char* szDirName, const char* szRootName, T& xmlData)
{
	TString path("%s\\%s", szDirName, szFilename);
	TFileName fullFilename(path, LOWERCASE);
	fullFilename.SetExt("xml");

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(fullFilename, RESOURCETYPE_BINARY_XML))
	{

		IStandard->base.pIF->pRes->PreCache(fullFilename, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(fullFilename, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fullFilename, RESOURCETYPE_XML, 0);
	}
	else
	{
		return false;
	}
	if (!TXMLDataLoader::XML_Deserialize(szRootName, xmlData, fullFilename, true))
		return false;
	return true;
}

// FUNCTION: SHH 0x10630ac0 ??0TXMLCustomFieldContainer@@QAE@XZ // Verify the implicit custom-field container constructor. // FUNCTION: SHH360 0x825fe0c8
// FUNCTION: SHH 0x10631350 ??Eiterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4bf0
// FUNCTION: SHH 0x106313c0 ??Eiterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4c40
// FUNCTION: SHH 0x10631430 ??Eiterator@?$THash@PAUTAIDB_ActionRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4c90
// FUNCTION: SHH 0x106314a0 ??Eiterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4ce0
// FUNCTION: SHH 0x10631510 ??Eiterator@?$THash@PAUTAIDB_SensorRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4d30
// FUNCTION: SHH 0x10631580 ??Eiterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4d80
// FUNCTION: SHH 0x106315f0 ??Eiterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4dd0
// FUNCTION: SHH 0x10631660 ??Eiterator@?$THash@PAUTAIDB_GoalRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4e20
// FUNCTION: SHH 0x106316d0 ??Eiterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x825f4e70
// FUNCTION: SHH 0x10631790 ??Eiterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825ef888
// FUNCTION: SHH 0x106318b0 ??Eiterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825ef938
// FUNCTION: SHH 0x106319d0 ??Eiterator@?$THash@PAUTAIDB_ActionRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825ef9e8
// FUNCTION: SHH 0x10631af0 ??Eiterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825efa98
// FUNCTION: SHH 0x10631c10 ??Eiterator@?$THash@PAUTAIDB_SensorRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825efb48
// FUNCTION: SHH 0x10631d30 ??Eiterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825efbf8
// FUNCTION: SHH 0x10631e50 ??Eiterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825efca8
// FUNCTION: SHH 0x10631f70 ??Eiterator@?$THash@PAUTAIDB_GoalRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825efd58
// FUNCTION: SHH 0x10632090 ??Eiterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x825efe08
// FUNCTION: SHH 0x10632160 ?Clear@?$TArray@PAUTAIObjectBase@@@@QAEXXZ // FUNCTION: SHH360 0x825f7470
// FUNCTION: SHH 0x106321e0 ?Add@?$TArray@PAUTAIObjectBase@@@@QAEHABQAUTAIObjectBase@@@Z // FUNCTION: SHH360 0x825fce48
// FUNCTION: SHH 0x10632340 ?Contains@?$TArray@PAUTAIObjectBase@@@@QBE_NABQAUTAIObjectBase@@@Z // FUNCTION: SHH360 0x825eff20
// FUNCTION: SHH 0x106323a0 ?FindItem@?$TArray@PAUTAIObjectBase@@@@QBE_NABQAUTAIObjectBase@@AAH@Z // FUNCTION: SHH360 0x825eff68
// FUNCTION: SHH 0x106385d0 ?At@?$TArray@PAUTAIObjectBase@@@@QAEAAPAUTAIObjectBase@@H@Z // FUNCTION: SHH360 0x825f1470
// FUNCTION: SHH 0x106386c0 ?Erase@?$TArray@PAUTAIObjectBase@@@@QAEXPAPAUTAIObjectBase@@0@Z // FUNCTION: SHH360 0x825f7a10
// FUNCTION: SHH 0x106387a0 ?Expand@?$TArray@PAUTAIObjectBase@@@@AAEXH@Z // FUNCTION: SHH360 0x825fa930
// FUNCTION: SHH 0x10638840 ?MoveToNewBuffer@?$TArray@PAUTAIObjectBase@@@@AAEXXZ // FUNCTION: SHH360 0x825f7ab8
// FUNCTION: SHH 0x1063a870 ?At@?$TArray@PAUTBaseProperty@@@@QBEABQAUTBaseProperty@@H@Z // FUNCTION: SHH360 0x825f2018
// FUNCTION: SHH 0x1063a960 ?At@?$TArray@PAUTBasePropertyGroup@@@@QBEABQAUTBasePropertyGroup@@H@Z // FUNCTION: SHH360 0x825f20a0
// FUNCTION: SHH 0x10645d00 ?SetAllocLength@?$TArray@PAUTAIObjectBase@@@@QAEXH@Z // FUNCTION: SHH360 0x825f81f0
// FUNCTION: SHH 0x10645eb0 ?Allocate@?$TArray@PAUTAIObjectBase@@@@CAPAPAUTAIObjectBase@@H@Z // FUNCTION: SHH360 0x825f2a48
// FUNCTION: SHH 0x1066d460 ??0?$TArray@PAUTAIObjectBase@@@@QAE@XZ // FUNCTION: SHH360 0x825efe98
// FUNCTION: SHH 0x1066d4e0 ?OnHeapSwitch@?$TArray@PAUTAIObjectBase@@@@UAEXXZ // FUNCTION: SHH360 0x825efef0
// FUNCTION: SHH 0x1066d520 ?OnHeapReset@?$TArray@PAUTAIObjectBase@@@@UAEXXZ // FUNCTION: SHH360 0x825f74b8
// FUNCTION: SHH 0x1066d5e0 ??_G?$TArray@PAUTAIObjectBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825f7920
// FUNCTION: SHH 0x1066d620 ??1?$TArray@PAUTAIObjectBase@@@@UAE@XZ // FUNCTION: SHH360 0x825f73f8

template THash<TAIDB_ActivitySetRecord*>::iterator THash<TAIDB_ActivitySetRecord*>::iterator::operator++(int);
template THash<TAIDB_ActivityRecord*>::iterator THash<TAIDB_ActivityRecord*>::iterator::operator++(int);
template THash<TAIDB_ActionRecord*>::iterator THash<TAIDB_ActionRecord*>::iterator::operator++(int);
template THash<TAIDB_StimulusRecord*>::iterator THash<TAIDB_StimulusRecord*>::iterator::operator++(int);
template THash<TAIDB_SensorRecord*>::iterator THash<TAIDB_SensorRecord*>::iterator::operator++(int);
template THash<TAIDB_ActionSetRecord*>::iterator THash<TAIDB_ActionSetRecord*>::iterator::operator++(int);
template THash<TAIDB_GoalSetRecord*>::iterator THash<TAIDB_GoalSetRecord*>::iterator::operator++(int);
template THash<TAIDB_GoalRecord*>::iterator THash<TAIDB_GoalRecord*>::iterator::operator++(int);
template THash<TAIDB_AttributeSetRecord*>::iterator THash<TAIDB_AttributeSetRecord*>::iterator::operator++(int);
template THash<TAIDB_ActivitySetRecord*>::iterator& THash<TAIDB_ActivitySetRecord*>::iterator::operator++();
template THash<TAIDB_ActivityRecord*>::iterator& THash<TAIDB_ActivityRecord*>::iterator::operator++();
template THash<TAIDB_ActionRecord*>::iterator& THash<TAIDB_ActionRecord*>::iterator::operator++();
template THash<TAIDB_StimulusRecord*>::iterator& THash<TAIDB_StimulusRecord*>::iterator::operator++();
template THash<TAIDB_SensorRecord*>::iterator& THash<TAIDB_SensorRecord*>::iterator::operator++();
template THash<TAIDB_ActionSetRecord*>::iterator& THash<TAIDB_ActionSetRecord*>::iterator::operator++();
template THash<TAIDB_GoalSetRecord*>::iterator& THash<TAIDB_GoalSetRecord*>::iterator::operator++();
template THash<TAIDB_GoalRecord*>::iterator& THash<TAIDB_GoalRecord*>::iterator::operator++();
template THash<TAIDB_AttributeSetRecord*>::iterator& THash<TAIDB_AttributeSetRecord*>::iterator::operator++();
template void TArray<TAIObjectBase*>::Clear();
template int TArray<TAIObjectBase*>::Add(TAIObjectBase* const&);
template bool TArray<TAIObjectBase*>::Contains(TAIObjectBase* const&)const ;
template bool TArray<TAIObjectBase*>::FindItem(TAIObjectBase* const&, int&)const ;
template TAIObjectBase*& TArray<TAIObjectBase*>::At(int);
template void TArray<TAIObjectBase*>::Erase(TAIObjectBase**, TAIObjectBase**);
template void TArray<TAIObjectBase*>::Expand(int);
template void TArray<TAIObjectBase*>::MoveToNewBuffer();
template TBaseProperty* const& TArray<TBaseProperty*>::At(int)const ;
template TBasePropertyGroup* const& TArray<TBasePropertyGroup*>::At(int)const ;
template void TArray<TAIObjectBase*>::SetAllocLength(int);
template TAIObjectBase** TArray<TAIObjectBase*>::Allocate(int);
template TArray<TAIObjectBase*>::TArray();
template void TArray<TAIObjectBase*>::OnHeapSwitch();
template void TArray<TAIObjectBase*>::OnHeapReset();
template TArray<TAIObjectBase*>::~TArray();

// FUNCTION: SHH 0x10631740 ??0iterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f4ec0
template THash<TAIDB_ActivitySetRecord*>::iterator::iterator(THash<TAIDB_ActivitySetRecord*> const*);
// FUNCTION: SHH 0x10631860 ??0iterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f4f08
template THash<TAIDB_ActivityRecord*>::iterator::iterator(THash<TAIDB_ActivityRecord*> const*);
// FUNCTION: SHH 0x10631980 ??0iterator@?$THash@PAUTAIDB_ActionRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f4f50
template THash<TAIDB_ActionRecord*>::iterator::iterator(THash<TAIDB_ActionRecord*> const*);
// FUNCTION: SHH 0x10631aa0 ??0iterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f4f98
template THash<TAIDB_StimulusRecord*>::iterator::iterator(THash<TAIDB_StimulusRecord*> const*);
// FUNCTION: SHH 0x10631bc0 ??0iterator@?$THash@PAUTAIDB_SensorRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f4fe0
template THash<TAIDB_SensorRecord*>::iterator::iterator(THash<TAIDB_SensorRecord*> const*);
// FUNCTION: SHH 0x10631ce0 ??0iterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f5028
template THash<TAIDB_ActionSetRecord*>::iterator::iterator(THash<TAIDB_ActionSetRecord*> const*);
// FUNCTION: SHH 0x10631e00 ??0iterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f5070
template THash<TAIDB_GoalSetRecord*>::iterator::iterator(THash<TAIDB_GoalSetRecord*> const*);
// FUNCTION: SHH 0x10631f20 ??0iterator@?$THash@PAUTAIDB_GoalRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f50b8
template THash<TAIDB_GoalRecord*>::iterator::iterator(THash<TAIDB_GoalRecord*> const*);
// FUNCTION: SHH 0x10632410 ??0?$TArray@UTXMLNavmeshFacePropFlag@@@@QAE@XZ // FUNCTION: SHH360 0x825effc0
template TArray<TXMLNavmeshFacePropFlag>::TArray();
// FUNCTION: SHH 0x10632490 ??1?$TArray@UTXMLNavmeshFacePropFlag@@@@UAE@XZ // FUNCTION: SHH360 0x825f94a0
template TArray<TXMLNavmeshFacePropFlag>::~TArray();
// FUNCTION: SHH 0x10632590 ?OnHeapSwitch@?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEXXZ // FUNCTION: SHH360 0x825f0018
template void TArray<TXMLNavmeshFacePropFlag>::OnHeapSwitch();
// FUNCTION: SHH 0x106325d0 ?OnHeapReset@?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEXXZ // FUNCTION: SHH360 0x825f9548
template void TArray<TXMLNavmeshFacePropFlag>::OnHeapReset();
// FUNCTION: SHH 0x106326a0 ??0?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAE@XZ // FUNCTION: SHH360 0x825f0040
template TArray<TXMLNavmeshEdgePropFlag>::TArray();
// FUNCTION: SHH 0x10632720 ??1?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAE@XZ // FUNCTION: SHH360 0x825f95e0
template TArray<TXMLNavmeshEdgePropFlag>::~TArray();
// FUNCTION: SHH 0x10632820 ?OnHeapSwitch@?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEXXZ // FUNCTION: SHH360 0x825f0098
template void TArray<TXMLNavmeshEdgePropFlag>::OnHeapSwitch();
// FUNCTION: SHH 0x10632860 ?OnHeapReset@?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEXXZ // FUNCTION: SHH360 0x825f9688
template void TArray<TXMLNavmeshEdgePropFlag>::OnHeapReset();
// FUNCTION: SHH 0x10632930 ??1?$TArray@UTAIXMLStimulusType@@@@UAE@XZ // FUNCTION: SHH360 0x82605530
template TArray<TAIXMLStimulusType>::~TArray();
// FUNCTION: SHH 0x10632a30 ?OnHeapSwitch@?$TArray@UTAIXMLStimulusType@@@@UAEXXZ // FUNCTION: SHH360 0x825f0118
template void TArray<TAIXMLStimulusType>::OnHeapSwitch();
// FUNCTION: SHH 0x10632a70 ?OnHeapReset@?$TArray@UTAIXMLStimulusType@@@@UAEXXZ // FUNCTION: SHH360 0x826055d8
template void TArray<TAIXMLStimulusType>::OnHeapReset();
// FUNCTION: SHH 0x10632b40 ??1?$TArray@UTAIXMLAttributeSetStanceData@@@@UAE@XZ // FUNCTION: SHH360 0x825f9720
template TArray<TAIXMLAttributeSetStanceData>::~TArray();
// FUNCTION: SHH 0x10632c40 ?OnHeapSwitch@?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEXXZ // FUNCTION: SHH360 0x825f97c0
template void TArray<TAIXMLAttributeSetStanceData>::OnHeapSwitch();
// FUNCTION: SHH 0x10632c80 ?OnHeapReset@?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEXXZ // FUNCTION: SHH360 0x825f97e0
template void TArray<TAIXMLAttributeSetStanceData>::OnHeapReset();
// FUNCTION: SHH 0x10632d50 ??1?$TArray@UTAIXMLActionSet@@@@UAE@XZ // FUNCTION: SHH360 0x82602cc8
template TArray<TAIXMLActionSet>::~TArray();
// FUNCTION: SHH 0x10632e50 ?OnHeapSwitch@?$TArray@UTAIXMLActionSet@@@@UAEXXZ // FUNCTION: SHH360 0x825f0220
template void TArray<TAIXMLActionSet>::OnHeapSwitch();
// FUNCTION: SHH 0x10632e90 ?OnHeapReset@?$TArray@UTAIXMLActionSet@@@@UAEXXZ // FUNCTION: SHH360 0x82602d70
template void TArray<TAIXMLActionSet>::OnHeapReset();
// FUNCTION: SHH 0x10632f60 ??1?$TArray@UTAIXMLGoalSet@@@@UAE@XZ // FUNCTION: SHH360 0x82602e08
template TArray<TAIXMLGoalSet>::~TArray();
// FUNCTION: SHH 0x10633060 ?OnHeapSwitch@?$TArray@UTAIXMLGoalSet@@@@UAEXXZ // FUNCTION: SHH360 0x825f0320
template void TArray<TAIXMLGoalSet>::OnHeapSwitch();
// FUNCTION: SHH 0x106330a0 ?OnHeapReset@?$TArray@UTAIXMLGoalSet@@@@UAEXXZ // FUNCTION: SHH360 0x82602eb0
template void TArray<TAIXMLGoalSet>::OnHeapReset();
// FUNCTION: SHH 0x10633170 ??1?$TArray@UTAIXMLAction@@@@UAE@XZ // FUNCTION: SHH360 0x82605670
template TArray<TAIXMLAction>::~TArray();
// FUNCTION: SHH 0x10633270 ?OnHeapSwitch@?$TArray@UTAIXMLAction@@@@UAEXXZ // FUNCTION: SHH360 0x825f03a0
template void TArray<TAIXMLAction>::OnHeapSwitch();
// FUNCTION: SHH 0x106332b0 ?OnHeapReset@?$TArray@UTAIXMLAction@@@@UAEXXZ // FUNCTION: SHH360 0x82605718
template void TArray<TAIXMLAction>::OnHeapReset();
// FUNCTION: SHH 0x10633380 ??1?$TArray@UTAIXMLUseSensor@@@@UAE@XZ // FUNCTION: SHH360 0x825f9ad0
template TArray<TAIXMLUseSensor>::~TArray();
// FUNCTION: SHH 0x10633480 ?OnHeapSwitch@?$TArray@UTAIXMLUseSensor@@@@UAEXXZ // FUNCTION: SHH360 0x825f0420
template void TArray<TAIXMLUseSensor>::OnHeapSwitch();
// FUNCTION: SHH 0x106334c0 ?OnHeapReset@?$TArray@UTAIXMLUseSensor@@@@UAEXXZ // FUNCTION: SHH360 0x825f9b70
template void TArray<TAIXMLUseSensor>::OnHeapReset();
// FUNCTION: SHH 0x10633590 ??1?$TArray@UTAIXMLGoal@@@@UAE@XZ // FUNCTION: SHH360 0x826057b0
template TArray<TAIXMLGoal>::~TArray();
// FUNCTION: SHH 0x10633690 ?OnHeapSwitch@?$TArray@UTAIXMLGoal@@@@UAEXXZ // FUNCTION: SHH360 0x825f04a0
template void TArray<TAIXMLGoal>::OnHeapSwitch();
// FUNCTION: SHH 0x106336d0 ?OnHeapReset@?$TArray@UTAIXMLGoal@@@@UAEXXZ // FUNCTION: SHH360 0x82605850
template void TArray<TAIXMLGoal>::OnHeapReset();
// FUNCTION: SHH 0x106337a0 ??1?$TArray@UTAIXMLSensor@@@@UAE@XZ // FUNCTION: SHH360 0x826058e0
template TArray<TAIXMLSensor>::~TArray();
// FUNCTION: SHH 0x106338a0 ?OnHeapSwitch@?$TArray@UTAIXMLSensor@@@@UAEXXZ // FUNCTION: SHH360 0x825f05a0
template void TArray<TAIXMLSensor>::OnHeapSwitch();
// FUNCTION: SHH 0x106338e0 ?OnHeapReset@?$TArray@UTAIXMLSensor@@@@UAEXXZ // FUNCTION: SHH360 0x82605980
template void TArray<TAIXMLSensor>::OnHeapReset();
// FUNCTION: SHH 0x106339b0 ??0?$TArray@UTAIXMLActivitySet@@@@QAE@XZ // FUNCTION: SHH360 0x825f0648
template TArray<TAIXMLActivitySet>::TArray();
// FUNCTION: SHH 0x10633a30 ??1?$TArray@UTAIXMLActivitySet@@@@UAE@XZ // FUNCTION: SHH360 0x82602f48
template TArray<TAIXMLActivitySet>::~TArray();
// FUNCTION: SHH 0x10633b30 ?OnHeapSwitch@?$TArray@UTAIXMLActivitySet@@@@UAEXXZ // FUNCTION: SHH360 0x825f06a0
template void TArray<TAIXMLActivitySet>::OnHeapSwitch();
// FUNCTION: SHH 0x10633b70 ?OnHeapReset@?$TArray@UTAIXMLActivitySet@@@@UAEXXZ // FUNCTION: SHH360 0x82602ff0
template void TArray<TAIXMLActivitySet>::OnHeapReset();
// FUNCTION: SHH 0x10633c40 ??1?$TArray@UTAIXMLActivity@@@@UAE@XZ // FUNCTION: SHH360 0x82605a10
template TArray<TAIXMLActivity>::~TArray();
// FUNCTION: SHH 0x10633d40 ?OnHeapSwitch@?$TArray@UTAIXMLActivity@@@@UAEXXZ // FUNCTION: SHH360 0x825f0720
template void TArray<TAIXMLActivity>::OnHeapSwitch();
// FUNCTION: SHH 0x10633d80 ?OnHeapReset@?$TArray@UTAIXMLActivity@@@@UAEXXZ // FUNCTION: SHH360 0x82605ab0
template void TArray<TAIXMLActivity>::OnHeapReset();
// FUNCTION: SHH 0x10634a70 ??1?$THash@PAUTAIDB_ActionRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f76e0
template THash<TAIDB_ActionRecord*>::~THash();
// FUNCTION: SHH 0x10634ac0 ?SetDivisor@?$THash@PAUTAIDB_ActionRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f0880
template void THash<TAIDB_ActionRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10634ca0 ?Insert@?$THash@PAUTAIDB_ActionRecord@@@@QAE_NIPAUTAIDB_ActionRecord@@@Z // FUNCTION: SHH360 0x825f5270
template bool THash<TAIDB_ActionRecord*>::Insert(unsigned int, TAIDB_ActionRecord*);
// FUNCTION: SHH 0x10634dc0 ?Clear@?$THash@PAUTAIDB_ActionRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5320
template void THash<TAIDB_ActionRecord*>::Clear();
// FUNCTION: SHH 0x10634e60 ??1?$THash@PAUTAIDB_StimulusRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f7720
template THash<TAIDB_StimulusRecord*>::~THash();
// FUNCTION: SHH 0x10634eb0 ?SetDivisor@?$THash@PAUTAIDB_StimulusRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f09d0
template void THash<TAIDB_StimulusRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635090 ?Insert@?$THash@PAUTAIDB_StimulusRecord@@@@QAE_NIPAUTAIDB_StimulusRecord@@@Z // FUNCTION: SHH360 0x825f53e8
template bool THash<TAIDB_StimulusRecord*>::Insert(unsigned int, TAIDB_StimulusRecord*);
// FUNCTION: SHH 0x106351b0 ?Clear@?$THash@PAUTAIDB_StimulusRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5498
template void THash<TAIDB_StimulusRecord*>::Clear();
// FUNCTION: SHH 0x10635250 ??1?$THash@PAUTAIDB_SensorRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f7760
template THash<TAIDB_SensorRecord*>::~THash();
// FUNCTION: SHH 0x106352a0 ?SetDivisor@?$THash@PAUTAIDB_SensorRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f0b20
template void THash<TAIDB_SensorRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635480 ?Insert@?$THash@PAUTAIDB_SensorRecord@@@@QAE_NIPAUTAIDB_SensorRecord@@@Z // FUNCTION: SHH360 0x825f5560
template bool THash<TAIDB_SensorRecord*>::Insert(unsigned int, TAIDB_SensorRecord*);
// FUNCTION: SHH 0x106355a0 ?Clear@?$THash@PAUTAIDB_SensorRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5610
template void THash<TAIDB_SensorRecord*>::Clear();
// FUNCTION: SHH 0x10635640 ??1?$THash@PAUTAIDB_ActionSetRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f77a0
template THash<TAIDB_ActionSetRecord*>::~THash();
// FUNCTION: SHH 0x10635690 ?SetDivisor@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f0c70
template void THash<TAIDB_ActionSetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635870 ?Insert@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE_NIPAUTAIDB_ActionSetRecord@@@Z // FUNCTION: SHH360 0x825f56d8
template bool THash<TAIDB_ActionSetRecord*>::Insert(unsigned int, TAIDB_ActionSetRecord*);
// FUNCTION: SHH 0x10635990 ?Clear@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5788
template void THash<TAIDB_ActionSetRecord*>::Clear();
// FUNCTION: SHH 0x10635a30 ??1?$THash@PAUTAIDB_GoalRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f77e0
template THash<TAIDB_GoalRecord*>::~THash();
// FUNCTION: SHH 0x10635a80 ?SetDivisor@?$THash@PAUTAIDB_GoalRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f0dc0
template void THash<TAIDB_GoalRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635c60 ?Insert@?$THash@PAUTAIDB_GoalRecord@@@@QAE_NIPAUTAIDB_GoalRecord@@@Z // FUNCTION: SHH360 0x825f5850
template bool THash<TAIDB_GoalRecord*>::Insert(unsigned int, TAIDB_GoalRecord*);
// FUNCTION: SHH 0x10635d80 ?Clear@?$THash@PAUTAIDB_GoalRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5900
template void THash<TAIDB_GoalRecord*>::Clear();
// FUNCTION: SHH 0x10635e20 ??1?$THash@PAUTAIDB_GoalSetRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f7820
template THash<TAIDB_GoalSetRecord*>::~THash();
// FUNCTION: SHH 0x10635e70 ?SetDivisor@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f0f10
template void THash<TAIDB_GoalSetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636050 ?Insert@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE_NIPAUTAIDB_GoalSetRecord@@@Z // FUNCTION: SHH360 0x825f59c8
template bool THash<TAIDB_GoalSetRecord*>::Insert(unsigned int, TAIDB_GoalSetRecord*);
// FUNCTION: SHH 0x10636170 ?Clear@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5a78
template void THash<TAIDB_GoalSetRecord*>::Clear();
// FUNCTION: SHH 0x10636600 ??1?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f78a0
template THash<TAIDB_ActivitySetRecord*>::~THash();
// FUNCTION: SHH 0x10636650 ?SetDivisor@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f11b0
template void THash<TAIDB_ActivitySetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636830 ?Insert@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE_NIPAUTAIDB_ActivitySetRecord@@@Z // FUNCTION: SHH360 0x825f5cb8
template bool THash<TAIDB_ActivitySetRecord*>::Insert(unsigned int, TAIDB_ActivitySetRecord*);
// FUNCTION: SHH 0x10636950 ?Clear@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5d68
template void THash<TAIDB_ActivitySetRecord*>::Clear();
// FUNCTION: SHH 0x106369f0 ??1?$THash@PAUTAIDB_ActivityRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f78e0
template THash<TAIDB_ActivityRecord*>::~THash();
// FUNCTION: SHH 0x10636a40 ?SetDivisor@?$THash@PAUTAIDB_ActivityRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f1300
template void THash<TAIDB_ActivityRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636c20 ?Insert@?$THash@PAUTAIDB_ActivityRecord@@@@QAE_NIPAUTAIDB_ActivityRecord@@@Z // FUNCTION: SHH360 0x825f5e30
template bool THash<TAIDB_ActivityRecord*>::Insert(unsigned int, TAIDB_ActivityRecord*);
// FUNCTION: SHH 0x10636d40 ?Clear@?$THash@PAUTAIDB_ActivityRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5ee0
template void THash<TAIDB_ActivityRecord*>::Clear();
// FUNCTION: SHH 0x106388f0 ?At@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEAAUTXMLNavmeshFacePropFlag@@H@Z // FUNCTION: SHH360 0x825f15a8
template TXMLNavmeshFacePropFlag& TArray<TXMLNavmeshFacePropFlag>::At(int);
// FUNCTION: SHH 0x106389e0 ?Add@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEHABUTXMLNavmeshFacePropFlag@@@Z // FUNCTION: SHH360 0x825ff1f8
template int TArray<TXMLNavmeshFacePropFlag>::Add(TXMLNavmeshFacePropFlag const&);
// FUNCTION: SHH 0x10638b90 ??$Destroy@PAUTXMLNavmeshFacePropFlag@@@opt@@YAXPAUTXMLNavmeshFacePropFlag@@0@Z // FUNCTION: SHH360 0x825f7b48
template void opt::Destroy<TXMLNavmeshFacePropFlag*>(TXMLNavmeshFacePropFlag*, TXMLNavmeshFacePropFlag*);
// FUNCTION: SHH 0x10638bf0 ?At@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEAAUTXMLNavmeshEdgePropFlag@@H@Z // FUNCTION: SHH360 0x825f1660
template TXMLNavmeshEdgePropFlag& TArray<TXMLNavmeshEdgePropFlag>::At(int);
// FUNCTION: SHH 0x10638ce0 ?Add@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEHABUTXMLNavmeshEdgePropFlag@@@Z // FUNCTION: SHH360 0x825ff300
template int TArray<TXMLNavmeshEdgePropFlag>::Add(TXMLNavmeshEdgePropFlag const&);
// FUNCTION: SHH 0x10638e90 ??$Destroy@PAUTXMLNavmeshEdgePropFlag@@@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@0@Z // FUNCTION: SHH360 0x825f7b78
template void opt::Destroy<TXMLNavmeshEdgePropFlag*>(TXMLNavmeshEdgePropFlag*, TXMLNavmeshEdgePropFlag*);
// FUNCTION: SHH 0x10638ef0 ?At@?$TArray@UTAIXMLStimulusType@@@@QAEAAUTAIXMLStimulusType@@H@Z // FUNCTION: SHH360 0x825f1748
template TAIXMLStimulusType& TArray<TAIXMLStimulusType>::At(int);
// FUNCTION: SHH 0x10638ff0 ??$Destroy@PAUTAIXMLStimulusType@@@opt@@YAXPAUTAIXMLStimulusType@@0@Z // FUNCTION: SHH360 0x82603178
template void opt::Destroy<TAIXMLStimulusType*>(TAIXMLStimulusType*, TAIXMLStimulusType*);
// FUNCTION: SHH 0x10639050 ??$Destroy@PAUTAIXMLAttributeSetStanceData@@@opt@@YAXPAUTAIXMLAttributeSetStanceData@@0@Z // FUNCTION: SHH360 0x825f7ba8
template void opt::Destroy<TAIXMLAttributeSetStanceData*>(TAIXMLAttributeSetStanceData*, TAIXMLAttributeSetStanceData*);
// FUNCTION: SHH 0x10639100 ?At@?$TArray@UTAIXMLActionSetEntry@@@@QAEAAUTAIXMLActionSetEntry@@H@Z // FUNCTION: SHH360 0x825f1818
template TAIXMLActionSetEntry& TArray<TAIXMLActionSetEntry>::At(int);
// FUNCTION: SHH 0x106391f0 ?At@?$TArray@UTAIXMLActionSet@@@@QAEAAUTAIXMLActionSet@@H@Z // FUNCTION: SHH360 0x825f18c8
template TAIXMLActionSet& TArray<TAIXMLActionSet>::At(int);
// FUNCTION: SHH 0x106392e0 ??$Destroy@PAUTAIXMLActionSet@@@opt@@YAXPAUTAIXMLActionSet@@0@Z // FUNCTION: SHH360 0x82600df8
template void opt::Destroy<TAIXMLActionSet*>(TAIXMLActionSet*, TAIXMLActionSet*);
// FUNCTION: SHH 0x10639390 ??1?$TArray@UTAIXMLActionSetEntry@@@@UAE@XZ // FUNCTION: SHH360 0x825f9870
template TArray<TAIXMLActionSetEntry>::~TArray();
// FUNCTION: SHH 0x10639490 ?OnHeapSwitch@?$TArray@UTAIXMLActionSetEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825f01a0
template void TArray<TAIXMLActionSetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x106394d0 ?OnHeapReset@?$TArray@UTAIXMLActionSetEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825f9910
template void TArray<TAIXMLActionSetEntry>::OnHeapReset();
// FUNCTION: SHH 0x106395e0 ??$Destroy@PAUTAIXMLActionSetEntry@@@opt@@YAXPAUTAIXMLActionSetEntry@@0@Z // FUNCTION: SHH360 0x825f7bd8
template void opt::Destroy<TAIXMLActionSetEntry*>(TAIXMLActionSetEntry*, TAIXMLActionSetEntry*);
// FUNCTION: SHH 0x10639640 ?At@?$TArray@UTAIXMLGoalSetEntry@@@@QAEAAUTAIXMLGoalSetEntry@@H@Z // FUNCTION: SHH360 0x825f1978
template TAIXMLGoalSetEntry& TArray<TAIXMLGoalSetEntry>::At(int);
// FUNCTION: SHH 0x10639730 ?At@?$TArray@UTAIXMLGoalSet@@@@QAEAAUTAIXMLGoalSet@@H@Z // FUNCTION: SHH360 0x825f1a28
template TAIXMLGoalSet& TArray<TAIXMLGoalSet>::At(int);
// FUNCTION: SHH 0x10639820 ??$Destroy@PAUTAIXMLGoalSet@@@opt@@YAXPAUTAIXMLGoalSet@@0@Z // FUNCTION: SHH360 0x82600e28
template void opt::Destroy<TAIXMLGoalSet*>(TAIXMLGoalSet*, TAIXMLGoalSet*);
// FUNCTION: SHH 0x106398d0 ??1?$TArray@UTAIXMLGoalSetEntry@@@@UAE@XZ // FUNCTION: SHH360 0x825f99a0
template TArray<TAIXMLGoalSetEntry>::~TArray();
// FUNCTION: SHH 0x106399d0 ?OnHeapSwitch@?$TArray@UTAIXMLGoalSetEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825f02a0
template void TArray<TAIXMLGoalSetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10639a10 ?OnHeapReset@?$TArray@UTAIXMLGoalSetEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825f9a40
template void TArray<TAIXMLGoalSetEntry>::OnHeapReset();
// FUNCTION: SHH 0x10639b20 ??$Destroy@PAUTAIXMLGoalSetEntry@@@opt@@YAXPAUTAIXMLGoalSetEntry@@0@Z // FUNCTION: SHH360 0x825f7c08
template void opt::Destroy<TAIXMLGoalSetEntry*>(TAIXMLGoalSetEntry*, TAIXMLGoalSetEntry*);
// FUNCTION: SHH 0x10639b80 ?At@?$TArray@UTAIXMLAction@@@@QAEAAUTAIXMLAction@@H@Z // FUNCTION: SHH360 0x825f1ae0
template TAIXMLAction& TArray<TAIXMLAction>::At(int);
// FUNCTION: SHH 0x10639c80 ??$Destroy@PAUTAIXMLAction@@@opt@@YAXPAUTAIXMLAction@@0@Z // FUNCTION: SHH360 0x826031a8
template void opt::Destroy<TAIXMLAction*>(TAIXMLAction*, TAIXMLAction*);
// FUNCTION: SHH 0x10639ce0 ?At@?$TArray@UTAIXMLUseSensor@@@@QAEAAUTAIXMLUseSensor@@H@Z // FUNCTION: SHH360 0x825f1b90
template TAIXMLUseSensor& TArray<TAIXMLUseSensor>::At(int);
// FUNCTION: SHH 0x10639dd0 ??$Destroy@PAUTAIXMLUseSensor@@@opt@@YAXPAUTAIXMLUseSensor@@0@Z // FUNCTION: SHH360 0x825f7c38
template void opt::Destroy<TAIXMLUseSensor*>(TAIXMLUseSensor*, TAIXMLUseSensor*);
// FUNCTION: SHH 0x10639e30 ?At@?$TArray@UTAIXMLGoal@@@@QAEAAUTAIXMLGoal@@H@Z // FUNCTION: SHH360 0x825f1c38
template TAIXMLGoal& TArray<TAIXMLGoal>::At(int);
// FUNCTION: SHH 0x10639f30 ??$Destroy@PAUTAIXMLGoal@@@opt@@YAXPAUTAIXMLGoal@@0@Z // FUNCTION: SHH360 0x826031d8
template void opt::Destroy<TAIXMLGoal*>(TAIXMLGoal*, TAIXMLGoal*);
// FUNCTION: SHH 0x10639f90 ?At@?$TArray@UTAIXMLSensorStimulusType@@@@QAEAAUTAIXMLSensorStimulusType@@H@Z // FUNCTION: SHH360 0x825f1ce0
template TAIXMLSensorStimulusType& TArray<TAIXMLSensorStimulusType>::At(int);
// FUNCTION: SHH 0x1063a080 ?At@?$TArray@UTAIXMLSensor@@@@QAEAAUTAIXMLSensor@@H@Z // FUNCTION: SHH360 0x825f1d88
template TAIXMLSensor& TArray<TAIXMLSensor>::At(int);
// FUNCTION: SHH 0x1063a180 ??$Destroy@PAUTAIXMLSensor@@@opt@@YAXPAUTAIXMLSensor@@0@Z // FUNCTION: SHH360 0x82603208
template void opt::Destroy<TAIXMLSensor*>(TAIXMLSensor*, TAIXMLSensor*);
// FUNCTION: SHH 0x1063a1e0 ?At@?$TArray@UTAIXMLActivitySetEntry@@@@QAEAAUTAIXMLActivitySetEntry@@H@Z // FUNCTION: SHH360 0x825f1e30
template TAIXMLActivitySetEntry& TArray<TAIXMLActivitySetEntry>::At(int);
// FUNCTION: SHH 0x1063a2d0 ?At@?$TArray@UTAIXMLActivitySet@@@@QAEAAUTAIXMLActivitySet@@H@Z // FUNCTION: SHH360 0x825f1ee0
template TAIXMLActivitySet& TArray<TAIXMLActivitySet>::At(int);
// FUNCTION: SHH 0x1063a3c0 ??$Destroy@PAUTAIXMLActivitySet@@@opt@@YAXPAUTAIXMLActivitySet@@0@Z // FUNCTION: SHH360 0x82600e58
template void opt::Destroy<TAIXMLActivitySet*>(TAIXMLActivitySet*, TAIXMLActivitySet*);
// FUNCTION: SHH 0x1063a470 ??1?$TArray@UTAIXMLActivitySetEntry@@@@UAE@XZ // FUNCTION: SHH360 0x825f9d30
template TArray<TAIXMLActivitySetEntry>::~TArray();
// FUNCTION: SHH 0x1063a570 ?OnHeapSwitch@?$TArray@UTAIXMLActivitySetEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825f0620
template void TArray<TAIXMLActivitySetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x1063a5b0 ?OnHeapReset@?$TArray@UTAIXMLActivitySetEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825f9dd0
template void TArray<TAIXMLActivitySetEntry>::OnHeapReset();
// FUNCTION: SHH 0x1063a6c0 ??$Destroy@PAUTAIXMLActivitySetEntry@@@opt@@YAXPAUTAIXMLActivitySetEntry@@0@Z // FUNCTION: SHH360 0x825f7c98
template void opt::Destroy<TAIXMLActivitySetEntry*>(TAIXMLActivitySetEntry*, TAIXMLActivitySetEntry*);
// FUNCTION: SHH 0x1063a720 ?At@?$TArray@UTAIXMLActivity@@@@QAEAAUTAIXMLActivity@@H@Z // FUNCTION: SHH360 0x825f1f90
template TAIXMLActivity& TArray<TAIXMLActivity>::At(int);
// FUNCTION: SHH 0x1063a810 ??$Destroy@PAUTAIXMLActivity@@@opt@@YAXPAUTAIXMLActivity@@0@Z // FUNCTION: SHH360 0x82603238
template void opt::Destroy<TAIXMLActivity*>(TAIXMLActivity*, TAIXMLActivity*);
// FUNCTION: SHH 0x1063af50 ?FreeNode@?$THash@PAUTAIDB_ActionRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f21c0
template void THash<TAIDB_ActionRecord*>::FreeNode(THash<TAIDB_ActionRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b120 ?FreeNode@?$THash@PAUTAIDB_StimulusRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f2290
template void THash<TAIDB_StimulusRecord*>::FreeNode(THash<TAIDB_StimulusRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b2f0 ?FreeNode@?$THash@PAUTAIDB_SensorRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f2360
template void THash<TAIDB_SensorRecord*>::FreeNode(THash<TAIDB_SensorRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b4c0 ?FreeNode@?$THash@PAUTAIDB_ActionSetRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f2430
template void THash<TAIDB_ActionSetRecord*>::FreeNode(THash<TAIDB_ActionSetRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b690 ?FreeNode@?$THash@PAUTAIDB_GoalRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f2500
template void THash<TAIDB_GoalRecord*>::FreeNode(THash<TAIDB_GoalRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b860 ?FreeNode@?$THash@PAUTAIDB_GoalSetRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f25d0
template void THash<TAIDB_GoalSetRecord*>::FreeNode(THash<TAIDB_GoalSetRecord*>::THashNode*);
// FUNCTION: SHH 0x1063bc00 ?FreeNode@?$THash@PAUTAIDB_ActivitySetRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f2770
template void THash<TAIDB_ActivitySetRecord*>::FreeNode(THash<TAIDB_ActivitySetRecord*>::THashNode*);
// FUNCTION: SHH 0x1063bdd0 ?FreeNode@?$THash@PAUTAIDB_ActivityRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f2840
template void THash<TAIDB_ActivityRecord*>::FreeNode(THash<TAIDB_ActivityRecord*>::THashNode*);
// FUNCTION: SHH 0x10645990 ??1?$TArray@UTAIXMLSensorStimulusType@@@@UAE@XZ // FUNCTION: SHH360 0x825f9c00
template TArray<TAIXMLSensorStimulusType>::~TArray();
// FUNCTION: SHH 0x10645a90 ?OnHeapSwitch@?$TArray@UTAIXMLSensorStimulusType@@@@UAEXXZ // FUNCTION: SHH360 0x825f0520
template void TArray<TAIXMLSensorStimulusType>::OnHeapSwitch();
// FUNCTION: SHH 0x10645ad0 ?OnHeapReset@?$TArray@UTAIXMLSensorStimulusType@@@@UAEXXZ // FUNCTION: SHH360 0x825f9ca0
template void TArray<TAIXMLSensorStimulusType>::OnHeapReset();
// FUNCTION: SHH 0x10645be0 ??$Destroy@PAUTAIXMLSensorStimulusType@@@opt@@YAXPAUTAIXMLSensorStimulusType@@0@Z // FUNCTION: SHH360 0x825f7c68
template void opt::Destroy<TAIXMLSensorStimulusType*>(TAIXMLSensorStimulusType*, TAIXMLSensorStimulusType*);
// FUNCTION: SHH 0x10645f00 ?Expand@?$TArray@UTXMLNavmeshFacePropFlag@@@@AAEXH@Z // FUNCTION: SHH360 0x825fd240
template void TArray<TXMLNavmeshFacePropFlag>::Expand(int);
// FUNCTION: SHH 0x10645fa0 ?MoveToNewBuffer@?$TArray@UTXMLNavmeshFacePropFlag@@@@AAEXXZ // FUNCTION: SHH360 0x825fae58
template void TArray<TXMLNavmeshFacePropFlag>::MoveToNewBuffer();
// FUNCTION: SHH 0x10646080 ?Expand@?$TArray@UTXMLNavmeshEdgePropFlag@@@@AAEXH@Z // FUNCTION: SHH360 0x825fd300
template void TArray<TXMLNavmeshEdgePropFlag>::Expand(int);
// FUNCTION: SHH 0x10646120 ?MoveToNewBuffer@?$TArray@UTXMLNavmeshEdgePropFlag@@@@AAEXXZ // FUNCTION: SHH360 0x825faf10
template void TArray<TXMLNavmeshEdgePropFlag>::MoveToNewBuffer();
// FUNCTION: SHH 0x1064db00 ??4?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLNavmeshFacePropFlag>& TArray<TXMLNavmeshFacePropFlag>::operator=(TArray<TXMLNavmeshFacePropFlag> const&);
// FUNCTION: SHH 0x1064dbe0 ?Erase@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXPAUTXMLNavmeshFacePropFlag@@0@Z // FUNCTION: SHH360 0x825f83b8
template void TArray<TXMLNavmeshFacePropFlag>::Erase(TXMLNavmeshFacePropFlag*, TXMLNavmeshFacePropFlag*);
// FUNCTION: SHH 0x1064dcd0 ?SetAllocLength@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXH@Z // FUNCTION: SHH360 0x825fb238
template void TArray<TXMLNavmeshFacePropFlag>::SetAllocLength(int);
// FUNCTION: SHH 0x1064dea0 ?Allocate@?$TArray@UTXMLNavmeshFacePropFlag@@@@CAPAUTXMLNavmeshFacePropFlag@@H@Z // FUNCTION: SHH360 0x825f3e80
template TXMLNavmeshFacePropFlag* TArray<TXMLNavmeshFacePropFlag>::Allocate(int);
// FUNCTION: SHH 0x1064def0 ??4?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLNavmeshEdgePropFlag>& TArray<TXMLNavmeshEdgePropFlag>::operator=(TArray<TXMLNavmeshEdgePropFlag> const&);
// FUNCTION: SHH 0x1064dfd0 ?Erase@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXPAUTXMLNavmeshEdgePropFlag@@0@Z // FUNCTION: SHH360 0x825f84e8
template void TArray<TXMLNavmeshEdgePropFlag>::Erase(TXMLNavmeshEdgePropFlag*, TXMLNavmeshEdgePropFlag*);
// FUNCTION: SHH 0x1064e0c0 ?SetAllocLength@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXH@Z // FUNCTION: SHH360 0x825fb390
template void TArray<TXMLNavmeshEdgePropFlag>::SetAllocLength(int);
// FUNCTION: SHH 0x1064e290 ?Allocate@?$TArray@UTXMLNavmeshEdgePropFlag@@@@CAPAUTXMLNavmeshEdgePropFlag@@H@Z // FUNCTION: SHH360 0x825f3eb0
template TXMLNavmeshEdgePropFlag* TArray<TXMLNavmeshEdgePropFlag>::Allocate(int);
// FUNCTION: SHH 0x1064e2e0 ??4?$TArray@UTAIXMLStimulusType@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLStimulusType>& TArray<TAIXMLStimulusType>::operator=(TArray<TAIXMLStimulusType> const&);
// FUNCTION: SHH 0x1064e3c0 ?Add@?$TArray@UTAIXMLStimulusType@@@@QAEHABUTAIXMLStimulusType@@@Z // FUNCTION: SHH360 0x8260dcf0
template int TArray<TAIXMLStimulusType>::Add(TAIXMLStimulusType const&);
// FUNCTION: SHH 0x1064e820 ?Erase@?$TArray@UTAIXMLStimulusType@@@@QAEXPAUTAIXMLStimulusType@@0@Z // FUNCTION: SHH360 0x82608fb8
template void TArray<TAIXMLStimulusType>::Erase(TAIXMLStimulusType*, TAIXMLStimulusType*);
// FUNCTION: SHH 0x1064e920 ?Expand@?$TArray@UTAIXMLStimulusType@@@@AAEXH@Z // FUNCTION: SHH360 0x8260bc48
template void TArray<TAIXMLStimulusType>::Expand(int);
// FUNCTION: SHH 0x1064e9c0 ?SetAllocLength@?$TArray@UTAIXMLStimulusType@@@@QAEXH@Z // FUNCTION: SHH360 0x8260bb08
template void TArray<TAIXMLStimulusType>::SetAllocLength(int);
// FUNCTION: SHH 0x1064eb80 ??4?$TArray@UTAIXMLActionSet@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActionSet>& TArray<TAIXMLActionSet>::operator=(TArray<TAIXMLActionSet> const&);
// FUNCTION: SHH 0x1064ec60 ?Add@?$TArray@UTAIXMLActionSet@@@@QAEHABUTAIXMLActionSet@@@Z // FUNCTION: SHH360 0x8260f998
template int TArray<TAIXMLActionSet>::Add(TAIXMLActionSet const&);
// FUNCTION: SHH 0x1064ef50 ??0?$TArray@UTAIXMLActionSetEntry@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82601888
template TArray<TAIXMLActionSetEntry>::TArray(TArray<TAIXMLActionSetEntry> const&);
// FUNCTION: SHH 0x1064f020 ?Erase@?$TArray@UTAIXMLActionSet@@@@QAEXPAUTAIXMLActionSet@@0@Z // FUNCTION: SHH360 0x8260a660
template void TArray<TAIXMLActionSet>::Erase(TAIXMLActionSet*, TAIXMLActionSet*);
// FUNCTION: SHH 0x1064f120 ?Expand@?$TArray@UTAIXMLActionSet@@@@AAEXH@Z // FUNCTION: SHH360 0x8260def0
template void TArray<TAIXMLActionSet>::Expand(int);
// FUNCTION: SHH 0x1064f1c0 ?SetAllocLength@?$TArray@UTAIXMLActionSet@@@@QAEXH@Z // FUNCTION: SHH360 0x8260ddd0
template void TArray<TAIXMLActionSet>::SetAllocLength(int);
// FUNCTION: SHH 0x1064f330 ??4?$TArray@UTAIXMLGoalSet@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLGoalSet>& TArray<TAIXMLGoalSet>::operator=(TArray<TAIXMLGoalSet> const&);
// FUNCTION: SHH 0x1064f410 ?Add@?$TArray@UTAIXMLGoalSet@@@@QAEHABUTAIXMLGoalSet@@@Z // FUNCTION: SHH360 0x8260fa80
template int TArray<TAIXMLGoalSet>::Add(TAIXMLGoalSet const&);
// FUNCTION: SHH 0x1064f700 ??0?$TArray@UTAIXMLGoalSetEntry@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x826018f8
template TArray<TAIXMLGoalSetEntry>::TArray(TArray<TAIXMLGoalSetEntry> const&);
// FUNCTION: SHH 0x1064f7d0 ?Erase@?$TArray@UTAIXMLGoalSet@@@@QAEXPAUTAIXMLGoalSet@@0@Z // FUNCTION: SHH360 0x8260a750
template void TArray<TAIXMLGoalSet>::Erase(TAIXMLGoalSet*, TAIXMLGoalSet*);
// FUNCTION: SHH 0x1064f8d0 ?Expand@?$TArray@UTAIXMLGoalSet@@@@AAEXH@Z // FUNCTION: SHH360 0x8260e0b8
template void TArray<TAIXMLGoalSet>::Expand(int);
// FUNCTION: SHH 0x1064f970 ?SetAllocLength@?$TArray@UTAIXMLGoalSet@@@@QAEXH@Z // FUNCTION: SHH360 0x8260df98
template void TArray<TAIXMLGoalSet>::SetAllocLength(int);
// FUNCTION: SHH 0x1064fae0 ??4?$TArray@UTAIXMLAction@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLAction>& TArray<TAIXMLAction>::operator=(TArray<TAIXMLAction> const&);
// FUNCTION: SHH 0x1064fbc0 ?Add@?$TArray@UTAIXMLAction@@@@QAEHABUTAIXMLAction@@@Z // FUNCTION: SHH360 0x8260e160
template int TArray<TAIXMLAction>::Add(TAIXMLAction const&);
// FUNCTION: SHH 0x10650000 ?Erase@?$TArray@UTAIXMLAction@@@@QAEXPAUTAIXMLAction@@0@Z // FUNCTION: SHH360 0x826090a0
template void TArray<TAIXMLAction>::Erase(TAIXMLAction*, TAIXMLAction*);
// FUNCTION: SHH 0x10650100 ?Expand@?$TArray@UTAIXMLAction@@@@AAEXH@Z // FUNCTION: SHH360 0x8260be30
template void TArray<TAIXMLAction>::Expand(int);
// FUNCTION: SHH 0x106501a0 ?SetAllocLength@?$TArray@UTAIXMLAction@@@@QAEXH@Z // FUNCTION: SHH360 0x8260bcf0
template void TArray<TAIXMLAction>::SetAllocLength(int);
// FUNCTION: SHH 0x10650320 ??4?$TArray@UTAIXMLGoal@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLGoal>& TArray<TAIXMLGoal>::operator=(TArray<TAIXMLGoal> const&);
// FUNCTION: SHH 0x10650400 ?Add@?$TArray@UTAIXMLGoal@@@@QAEHABUTAIXMLGoal@@@Z // FUNCTION: SHH360 0x8260fb68
template int TArray<TAIXMLGoal>::Add(TAIXMLGoal const&);
// FUNCTION: SHH 0x10650890 ??0?$TArray@UTAIXMLUseSensor@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82601968
template TArray<TAIXMLUseSensor>::TArray(TArray<TAIXMLUseSensor> const&);
// FUNCTION: SHH 0x10650960 ?Erase@?$TArray@UTAIXMLGoal@@@@QAEXPAUTAIXMLGoal@@0@Z // FUNCTION: SHH360 0x8260a840
template void TArray<TAIXMLGoal>::Erase(TAIXMLGoal*, TAIXMLGoal*);
// FUNCTION: SHH 0x10650a60 ?Expand@?$TArray@UTAIXMLGoal@@@@AAEXH@Z // FUNCTION: SHH360 0x8260e358
template void TArray<TAIXMLGoal>::Expand(int);
// FUNCTION: SHH 0x10650b00 ?SetAllocLength@?$TArray@UTAIXMLGoal@@@@QAEXH@Z // FUNCTION: SHH360 0x8260e240
template void TArray<TAIXMLGoal>::SetAllocLength(int);
// FUNCTION: SHH 0x10650c80 ??4?$TArray@UTAIXMLSensor@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLSensor>& TArray<TAIXMLSensor>::operator=(TArray<TAIXMLSensor> const&);
// FUNCTION: SHH 0x10650d60 ?Add@?$TArray@UTAIXMLSensor@@@@QAEHABUTAIXMLSensor@@@Z // FUNCTION: SHH360 0x8260fc38
template int TArray<TAIXMLSensor>::Add(TAIXMLSensor const&);
// FUNCTION: SHH 0x106510f0 ??0?$TArray@UTAIXMLSensorStimulusType@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x826019d8
template TArray<TAIXMLSensorStimulusType>::TArray(TArray<TAIXMLSensorStimulusType> const&);
// FUNCTION: SHH 0x106511c0 ?Erase@?$TArray@UTAIXMLSensor@@@@QAEXPAUTAIXMLSensor@@0@Z // FUNCTION: SHH360 0x8260a910
template void TArray<TAIXMLSensor>::Erase(TAIXMLSensor*, TAIXMLSensor*);
// FUNCTION: SHH 0x106512c0 ?Expand@?$TArray@UTAIXMLSensor@@@@AAEXH@Z // FUNCTION: SHH360 0x8260e518
template void TArray<TAIXMLSensor>::Expand(int);
// FUNCTION: SHH 0x10651360 ?SetAllocLength@?$TArray@UTAIXMLSensor@@@@QAEXH@Z // FUNCTION: SHH360 0x8260e400
template void TArray<TAIXMLSensor>::SetAllocLength(int);
// FUNCTION: SHH 0x106514e0 ??4?$TArray@UTAIXMLActivitySet@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActivitySet>& TArray<TAIXMLActivitySet>::operator=(TArray<TAIXMLActivitySet> const&);
// FUNCTION: SHH 0x106515c0 ?Add@?$TArray@UTAIXMLActivitySet@@@@QAEHABUTAIXMLActivitySet@@@Z // FUNCTION: SHH360 0x8260fd08
template int TArray<TAIXMLActivitySet>::Add(TAIXMLActivitySet const&);
// FUNCTION: SHH 0x106518b0 ??0?$TArray@UTAIXMLActivitySetEntry@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82601a48
template TArray<TAIXMLActivitySetEntry>::TArray(TArray<TAIXMLActivitySetEntry> const&);
// FUNCTION: SHH 0x10651980 ?Erase@?$TArray@UTAIXMLActivitySet@@@@QAEXPAUTAIXMLActivitySet@@0@Z // FUNCTION: SHH360 0x8260a9e0
template void TArray<TAIXMLActivitySet>::Erase(TAIXMLActivitySet*, TAIXMLActivitySet*);
// FUNCTION: SHH 0x10651a80 ?Expand@?$TArray@UTAIXMLActivitySet@@@@AAEXH@Z // FUNCTION: SHH360 0x8260e6e0
template void TArray<TAIXMLActivitySet>::Expand(int);
// FUNCTION: SHH 0x10651b20 ?SetAllocLength@?$TArray@UTAIXMLActivitySet@@@@QAEXH@Z // FUNCTION: SHH360 0x8260e5c0
template void TArray<TAIXMLActivitySet>::SetAllocLength(int);
// FUNCTION: SHH 0x10651c90 ??4?$TArray@UTAIXMLActivity@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActivity>& TArray<TAIXMLActivity>::operator=(TArray<TAIXMLActivity> const&);
// FUNCTION: SHH 0x10651d70 ?Add@?$TArray@UTAIXMLActivity@@@@QAEHABUTAIXMLActivity@@@Z // FUNCTION: SHH360 0x8260e788
template int TArray<TAIXMLActivity>::Add(TAIXMLActivity const&);
// FUNCTION: SHH 0x106529d0 ?At@?$TArray@UTXMLCustomField@@@@QAEAAUTXMLCustomField@@H@Z // FUNCTION: SHH360 0x825f14f8
template TXMLCustomField& TArray<TXMLCustomField>::At(int);
// FUNCTION: SHH 0x10652ac0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z // FUNCTION: SHH360 0x82605f50
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLCustomField>(TXMLPropertyFormatter&, char const*, TArray<TXMLCustomField>&, int);
// FUNCTION: SHH 0x10652ca0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z // FUNCTION: SHH360 0x826060b8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLCustomField>(TXMLPropertyFormatter&, char const*, TArray<TXMLCustomField>&, int);
// FUNCTION: SHH 0x10652e10 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z // FUNCTION: SHH360 0x826061f0
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLCustomField>(TXMLPropertyFormatter&, char const*, TArray<TXMLCustomField>&, int);
// FUNCTION: SHH 0x10653170 ?SetLength@?$TArray@UTXMLCustomField@@@@QAEXHABUTXMLCustomField@@@Z // FUNCTION: SHH360 0x825ff660
template void TArray<TXMLCustomField>::SetLength(int, TXMLCustomField const&);
// FUNCTION: SHH 0x106533d0 ?Erase@?$TArray@UTAIXMLActivity@@@@QAEXPAUTAIXMLActivity@@0@Z // FUNCTION: SHH360 0x82609188
template void TArray<TAIXMLActivity>::Erase(TAIXMLActivity*, TAIXMLActivity*);
// FUNCTION: SHH 0x106534e0 ?Expand@?$TArray@UTAIXMLActivity@@@@AAEXH@Z // FUNCTION: SHH360 0x8260bfd0
template void TArray<TAIXMLActivity>::Expand(int);
// FUNCTION: SHH 0x10653580 ?SetAllocLength@?$TArray@UTAIXMLActivity@@@@QAEXH@Z // FUNCTION: SHH360 0x8260bed8
template void TArray<TAIXMLActivity>::SetAllocLength(int);
// FUNCTION: SHH 0x10657e10 ?Reset@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXXZ
template void TArray<TXMLNavmeshFacePropFlag>::Reset();
// FUNCTION: SHH 0x10657ed0 ?Add@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXABU1@@Z
template void TArray<TXMLNavmeshFacePropFlag>::Add(TArray<TXMLNavmeshFacePropFlag> const&);
// FUNCTION: SHH 0x10658010 ?Reset@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXXZ
template void TArray<TXMLNavmeshEdgePropFlag>::Reset();
// FUNCTION: SHH 0x106580d0 ?Add@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXABU1@@Z
template void TArray<TXMLNavmeshEdgePropFlag>::Add(TArray<TXMLNavmeshEdgePropFlag> const&);
// FUNCTION: SHH 0x10658210 ?Reset@?$TArray@UTAIXMLStimulusType@@@@QAEXXZ
template void TArray<TAIXMLStimulusType>::Reset();
// FUNCTION: SHH 0x106582d0 ?Add@?$TArray@UTAIXMLStimulusType@@@@QAEXABU1@@Z
template void TArray<TAIXMLStimulusType>::Add(TArray<TAIXMLStimulusType> const&);
// FUNCTION: SHH 0x10658370 ?Allocate@?$TArray@UTAIXMLStimulusType@@@@CAPAUTAIXMLStimulusType@@H@Z // FUNCTION: SHH360 0x825f41f0
template TAIXMLStimulusType* TArray<TAIXMLStimulusType>::Allocate(int);
// FUNCTION: SHH 0x106583c0 ?MoveToNewBuffer@?$TArray@UTAIXMLStimulusType@@@@AAEXXZ // FUNCTION: SHH360 0x8260c078
template void TArray<TAIXMLStimulusType>::MoveToNewBuffer();
// FUNCTION: SHH 0x10658510 ??4?$TArray@UTAIXMLActionSetEntry@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82601ab8
template TArray<TAIXMLActionSetEntry>& TArray<TAIXMLActionSetEntry>::operator=(TArray<TAIXMLActionSetEntry> const&);
// FUNCTION: SHH 0x106585f0 ?Add@?$TArray@UTAIXMLActionSetEntry@@@@QAEHABUTAIXMLActionSetEntry@@@Z // FUNCTION: SHH360 0x825fd888
template int TArray<TAIXMLActionSetEntry>::Add(TAIXMLActionSetEntry const&);
// FUNCTION: SHH 0x106587e0 ?Erase@?$TArray@UTAIXMLActionSetEntry@@@@QAEXPAUTAIXMLActionSetEntry@@0@Z // FUNCTION: SHH360 0x825f8618
template void TArray<TAIXMLActionSetEntry>::Erase(TAIXMLActionSetEntry*, TAIXMLActionSetEntry*);
// FUNCTION: SHH 0x106588c0 ?Expand@?$TArray@UTAIXMLActionSetEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x825fb600
template void TArray<TAIXMLActionSetEntry>::Expand(int);
// FUNCTION: SHH 0x10658960 ?SetAllocLength@?$TArray@UTAIXMLActionSetEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x825fb4e8
template void TArray<TAIXMLActionSetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10658ad0 ?Add@?$TArray@UTAIXMLActionSetEntry@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82600400
template void TArray<TAIXMLActionSetEntry>::Add(TArray<TAIXMLActionSetEntry> const&);
// FUNCTION: SHH 0x10658b60 ?Allocate@?$TArray@UTAIXMLActionSetEntry@@@@CAPAUTAIXMLActionSetEntry@@H@Z // FUNCTION: SHH360 0x825f4220
template TAIXMLActionSetEntry* TArray<TAIXMLActionSetEntry>::Allocate(int);
// FUNCTION: SHH 0x10658bb0 ?MoveToNewBuffer@?$TArray@UTAIXMLActionSetEntry@@@@AAEXXZ // FUNCTION: SHH360 0x825fbda8
template void TArray<TAIXMLActionSetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10658cf0 ?Reset@?$TArray@UTAIXMLActionSet@@@@QAEXXZ
template void TArray<TAIXMLActionSet>::Reset();
// FUNCTION: SHH 0x10658db0 ?Add@?$TArray@UTAIXMLActionSet@@@@QAEXABU1@@Z
template void TArray<TAIXMLActionSet>::Add(TArray<TAIXMLActionSet> const&);
// FUNCTION: SHH 0x10658e40 ?Allocate@?$TArray@UTAIXMLActionSet@@@@CAPAUTAIXMLActionSet@@H@Z // FUNCTION: SHH360 0x825f4248
template TAIXMLActionSet* TArray<TAIXMLActionSet>::Allocate(int);
// FUNCTION: SHH 0x10658e90 ?MoveToNewBuffer@?$TArray@UTAIXMLActionSet@@@@AAEXXZ // FUNCTION: SHH360 0x8260e858
template void TArray<TAIXMLActionSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x10658fc0 ??4?$TArray@UTAIXMLGoalSetEntry@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82601b48
template TArray<TAIXMLGoalSetEntry>& TArray<TAIXMLGoalSetEntry>::operator=(TArray<TAIXMLGoalSetEntry> const&);
// FUNCTION: SHH 0x106590a0 ?Add@?$TArray@UTAIXMLGoalSetEntry@@@@QAEHABUTAIXMLGoalSetEntry@@@Z // FUNCTION: SHH360 0x825fd958
template int TArray<TAIXMLGoalSetEntry>::Add(TAIXMLGoalSetEntry const&);
// FUNCTION: SHH 0x10659290 ?Erase@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXPAUTAIXMLGoalSetEntry@@0@Z // FUNCTION: SHH360 0x825f86e0
template void TArray<TAIXMLGoalSetEntry>::Erase(TAIXMLGoalSetEntry*, TAIXMLGoalSetEntry*);
// FUNCTION: SHH 0x10659370 ?Expand@?$TArray@UTAIXMLGoalSetEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x825fb7c0
template void TArray<TAIXMLGoalSetEntry>::Expand(int);
// FUNCTION: SHH 0x10659410 ?SetAllocLength@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x825fb6a8
template void TArray<TAIXMLGoalSetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10659580 ?Add@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82600468
template void TArray<TAIXMLGoalSetEntry>::Add(TArray<TAIXMLGoalSetEntry> const&);
// FUNCTION: SHH 0x10659610 ?Allocate@?$TArray@UTAIXMLGoalSetEntry@@@@CAPAUTAIXMLGoalSetEntry@@H@Z // FUNCTION: SHH360 0x825f4278
template TAIXMLGoalSetEntry* TArray<TAIXMLGoalSetEntry>::Allocate(int);
// FUNCTION: SHH 0x10659660 ?MoveToNewBuffer@?$TArray@UTAIXMLGoalSetEntry@@@@AAEXXZ // FUNCTION: SHH360 0x825fbe38
template void TArray<TAIXMLGoalSetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x106597a0 ?Reset@?$TArray@UTAIXMLGoalSet@@@@QAEXXZ
template void TArray<TAIXMLGoalSet>::Reset();
// FUNCTION: SHH 0x10659860 ?Add@?$TArray@UTAIXMLGoalSet@@@@QAEXABU1@@Z
template void TArray<TAIXMLGoalSet>::Add(TArray<TAIXMLGoalSet> const&);
// FUNCTION: SHH 0x106598f0 ?Allocate@?$TArray@UTAIXMLGoalSet@@@@CAPAUTAIXMLGoalSet@@H@Z // FUNCTION: SHH360 0x825f42a0
template TAIXMLGoalSet* TArray<TAIXMLGoalSet>::Allocate(int);
// FUNCTION: SHH 0x10659940 ?MoveToNewBuffer@?$TArray@UTAIXMLGoalSet@@@@AAEXXZ // FUNCTION: SHH360 0x8260e8f8
template void TArray<TAIXMLGoalSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x10659a70 ?Reset@?$TArray@UTAIXMLAction@@@@QAEXXZ
template void TArray<TAIXMLAction>::Reset();
// FUNCTION: SHH 0x10659b30 ?Add@?$TArray@UTAIXMLAction@@@@QAEXABU1@@Z
template void TArray<TAIXMLAction>::Add(TArray<TAIXMLAction> const&);
// FUNCTION: SHH 0x10659bd0 ?Allocate@?$TArray@UTAIXMLAction@@@@CAPAUTAIXMLAction@@H@Z // FUNCTION: SHH360 0x825f42d0
template TAIXMLAction* TArray<TAIXMLAction>::Allocate(int);
// FUNCTION: SHH 0x10659c20 ?MoveToNewBuffer@?$TArray@UTAIXMLAction@@@@AAEXXZ // FUNCTION: SHH360 0x8260c1d8
template void TArray<TAIXMLAction>::MoveToNewBuffer();
// FUNCTION: SHH 0x10659d70 ??4?$TArray@UTAIXMLUseSensor@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82601bd8
template TArray<TAIXMLUseSensor>& TArray<TAIXMLUseSensor>::operator=(TArray<TAIXMLUseSensor> const&);
// FUNCTION: SHH 0x10659e50 ?Add@?$TArray@UTAIXMLUseSensor@@@@QAEHABUTAIXMLUseSensor@@@Z // FUNCTION: SHH360 0x825fda28
template int TArray<TAIXMLUseSensor>::Add(TAIXMLUseSensor const&);
// FUNCTION: SHH 0x1065a040 ?Erase@?$TArray@UTAIXMLUseSensor@@@@QAEXPAUTAIXMLUseSensor@@0@Z // FUNCTION: SHH360 0x825f87a8
template void TArray<TAIXMLUseSensor>::Erase(TAIXMLUseSensor*, TAIXMLUseSensor*);
// FUNCTION: SHH 0x1065a120 ?Expand@?$TArray@UTAIXMLUseSensor@@@@AAEXH@Z // FUNCTION: SHH360 0x825fb980
template void TArray<TAIXMLUseSensor>::Expand(int);
// FUNCTION: SHH 0x1065a1c0 ?SetAllocLength@?$TArray@UTAIXMLUseSensor@@@@QAEXH@Z // FUNCTION: SHH360 0x825fb868
template void TArray<TAIXMLUseSensor>::SetAllocLength(int);
// FUNCTION: SHH 0x1065a330 ?Add@?$TArray@UTAIXMLUseSensor@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826004d0
template void TArray<TAIXMLUseSensor>::Add(TArray<TAIXMLUseSensor> const&);
// FUNCTION: SHH 0x1065a3c0 ?Allocate@?$TArray@UTAIXMLUseSensor@@@@CAPAUTAIXMLUseSensor@@H@Z // FUNCTION: SHH360 0x825f4300
template TAIXMLUseSensor* TArray<TAIXMLUseSensor>::Allocate(int);
// FUNCTION: SHH 0x1065a410 ?MoveToNewBuffer@?$TArray@UTAIXMLUseSensor@@@@AAEXXZ // FUNCTION: SHH360 0x825fbec8
template void TArray<TAIXMLUseSensor>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065a550 ?Reset@?$TArray@UTAIXMLGoal@@@@QAEXXZ
template void TArray<TAIXMLGoal>::Reset();
// FUNCTION: SHH 0x1065a610 ?Add@?$TArray@UTAIXMLGoal@@@@QAEXABU1@@Z
template void TArray<TAIXMLGoal>::Add(TArray<TAIXMLGoal> const&);
// FUNCTION: SHH 0x1065a6b0 ?Allocate@?$TArray@UTAIXMLGoal@@@@CAPAUTAIXMLGoal@@H@Z // FUNCTION: SHH360 0x825f4328
template TAIXMLGoal* TArray<TAIXMLGoal>::Allocate(int);
// FUNCTION: SHH 0x1065a700 ?MoveToNewBuffer@?$TArray@UTAIXMLGoal@@@@AAEXXZ // FUNCTION: SHH360 0x8260e998
template void TArray<TAIXMLGoal>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065a850 ??4?$TArray@UTAIXMLSensorStimulusType@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82601c68
template TArray<TAIXMLSensorStimulusType>& TArray<TAIXMLSensorStimulusType>::operator=(TArray<TAIXMLSensorStimulusType> const&);
// FUNCTION: SHH 0x1065a930 ?Add@?$TArray@UTAIXMLSensorStimulusType@@@@QAEHABUTAIXMLSensorStimulusType@@@Z // FUNCTION: SHH360 0x825fdaf8
template int TArray<TAIXMLSensorStimulusType>::Add(TAIXMLSensorStimulusType const&);
// FUNCTION: SHH 0x1065ab20 ?Erase@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXPAUTAIXMLSensorStimulusType@@0@Z // FUNCTION: SHH360 0x825f8870
template void TArray<TAIXMLSensorStimulusType>::Erase(TAIXMLSensorStimulusType*, TAIXMLSensorStimulusType*);
// FUNCTION: SHH 0x1065ac00 ?Expand@?$TArray@UTAIXMLSensorStimulusType@@@@AAEXH@Z // FUNCTION: SHH360 0x825fbb40
template void TArray<TAIXMLSensorStimulusType>::Expand(int);
// FUNCTION: SHH 0x1065aca0 ?SetAllocLength@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXH@Z // FUNCTION: SHH360 0x825fba28
template void TArray<TAIXMLSensorStimulusType>::SetAllocLength(int);
// FUNCTION: SHH 0x1065ae10 ?Add@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82600538
template void TArray<TAIXMLSensorStimulusType>::Add(TArray<TAIXMLSensorStimulusType> const&);
// FUNCTION: SHH 0x1065aea0 ?Allocate@?$TArray@UTAIXMLSensorStimulusType@@@@CAPAUTAIXMLSensorStimulusType@@H@Z // FUNCTION: SHH360 0x825f4350
template TAIXMLSensorStimulusType* TArray<TAIXMLSensorStimulusType>::Allocate(int);
// FUNCTION: SHH 0x1065aef0 ?MoveToNewBuffer@?$TArray@UTAIXMLSensorStimulusType@@@@AAEXXZ // FUNCTION: SHH360 0x825fbf58
template void TArray<TAIXMLSensorStimulusType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065b030 ?Reset@?$TArray@UTAIXMLSensor@@@@QAEXXZ
template void TArray<TAIXMLSensor>::Reset();
// FUNCTION: SHH 0x1065b0f0 ?Add@?$TArray@UTAIXMLSensor@@@@QAEXABU1@@Z
template void TArray<TAIXMLSensor>::Add(TArray<TAIXMLSensor> const&);
// FUNCTION: SHH 0x1065b190 ?Allocate@?$TArray@UTAIXMLSensor@@@@CAPAUTAIXMLSensor@@H@Z // FUNCTION: SHH360 0x825f4378
template TAIXMLSensor* TArray<TAIXMLSensor>::Allocate(int);
// FUNCTION: SHH 0x1065b1e0 ?MoveToNewBuffer@?$TArray@UTAIXMLSensor@@@@AAEXXZ // FUNCTION: SHH360 0x8260ea28
template void TArray<TAIXMLSensor>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065b330 ??4?$TArray@UTAIXMLActivitySetEntry@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82601cf8
template TArray<TAIXMLActivitySetEntry>& TArray<TAIXMLActivitySetEntry>::operator=(TArray<TAIXMLActivitySetEntry> const&);
// FUNCTION: SHH 0x1065b410 ?Add@?$TArray@UTAIXMLActivitySetEntry@@@@QAEHABUTAIXMLActivitySetEntry@@@Z // FUNCTION: SHH360 0x825fdbc8
template int TArray<TAIXMLActivitySetEntry>::Add(TAIXMLActivitySetEntry const&);
// FUNCTION: SHH 0x1065b600 ?Erase@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXPAUTAIXMLActivitySetEntry@@0@Z // FUNCTION: SHH360 0x825f8938
template void TArray<TAIXMLActivitySetEntry>::Erase(TAIXMLActivitySetEntry*, TAIXMLActivitySetEntry*);
// FUNCTION: SHH 0x1065b6e0 ?Expand@?$TArray@UTAIXMLActivitySetEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x825fbd00
template void TArray<TAIXMLActivitySetEntry>::Expand(int);
// FUNCTION: SHH 0x1065b780 ?SetAllocLength@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x825fbbe8
template void TArray<TAIXMLActivitySetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x1065b8f0 ?Add@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826005a0
template void TArray<TAIXMLActivitySetEntry>::Add(TArray<TAIXMLActivitySetEntry> const&);
// FUNCTION: SHH 0x1065b980 ?Allocate@?$TArray@UTAIXMLActivitySetEntry@@@@CAPAUTAIXMLActivitySetEntry@@H@Z // FUNCTION: SHH360 0x825f43a0
template TAIXMLActivitySetEntry* TArray<TAIXMLActivitySetEntry>::Allocate(int);
// FUNCTION: SHH 0x1065b9d0 ?MoveToNewBuffer@?$TArray@UTAIXMLActivitySetEntry@@@@AAEXXZ // FUNCTION: SHH360 0x825fbfe8
template void TArray<TAIXMLActivitySetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065bb10 ?Reset@?$TArray@UTAIXMLActivitySet@@@@QAEXXZ
template void TArray<TAIXMLActivitySet>::Reset();
// FUNCTION: SHH 0x1065bbd0 ?Add@?$TArray@UTAIXMLActivitySet@@@@QAEXABU1@@Z
template void TArray<TAIXMLActivitySet>::Add(TArray<TAIXMLActivitySet> const&);
// FUNCTION: SHH 0x1065bc60 ?Allocate@?$TArray@UTAIXMLActivitySet@@@@CAPAUTAIXMLActivitySet@@H@Z // FUNCTION: SHH360 0x825f43c8
template TAIXMLActivitySet* TArray<TAIXMLActivitySet>::Allocate(int);
// FUNCTION: SHH 0x1065bcb0 ?MoveToNewBuffer@?$TArray@UTAIXMLActivitySet@@@@AAEXXZ // FUNCTION: SHH360 0x8260eab8
template void TArray<TAIXMLActivitySet>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065bde0 ?Reset@?$TArray@UTAIXMLActivity@@@@QAEXXZ
template void TArray<TAIXMLActivity>::Reset();
// FUNCTION: SHH 0x1065bea0 ?Add@?$TArray@UTAIXMLActivity@@@@QAEXABU1@@Z
template void TArray<TAIXMLActivity>::Add(TArray<TAIXMLActivity> const&);
// FUNCTION: SHH 0x1065bf30 ?Allocate@?$TArray@UTAIXMLActivity@@@@CAPAUTAIXMLActivity@@H@Z // FUNCTION: SHH360 0x825f43f8
template TAIXMLActivity* TArray<TAIXMLActivity>::Allocate(int);
// FUNCTION: SHH 0x1065bf80 ?MoveToNewBuffer@?$TArray@UTAIXMLActivity@@@@AAEXXZ // FUNCTION: SHH360 0x8260c3d8
template void TArray<TAIXMLActivity>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065cab0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82612768
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065cd00 ??0?$TArray@UTAIXMLActivitySetEntry@@@@QAE@XZ // FUNCTION: SHH360 0x825f05c8
template TArray<TAIXMLActivitySetEntry>::TArray();
// FUNCTION: SHH 0x1065d080 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82608748
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d240 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x826088b0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d390 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // FUNCTION: SHH360 0x826089e0
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d560 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82608bd8
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d8d0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z // FUNCTION: SHH360 0x82612938
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065da90 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z // FUNCTION: SHH360 0x82612a98
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065dcb0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z // FUNCTION: SHH360 0x82612c50
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065dd70 ?SetLength@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXHABUTAIXMLActivitySetEntry@@@Z // FUNCTION: SHH360 0x825fd6a8
template void TArray<TAIXMLActivitySetEntry>::SetLength(int, TAIXMLActivitySetEntry const&);
// FUNCTION: SHH 0x1065dec0 ?SetLength@?$TArray@UTAIXMLActivitySet@@@@QAEXHABUTAIXMLActivitySet@@@Z // FUNCTION: SHH360 0x8260f838
template void TArray<TAIXMLActivitySet>::SetLength(int, TAIXMLActivitySet const&);
// FUNCTION: SHH 0x1065e3f0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82611010
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065e640 ??0?$TArray@UTAIXMLActionSetEntry@@@@QAE@XZ // FUNCTION: SHH360 0x825f0148
template TArray<TAIXMLActionSetEntry>::TArray();
// FUNCTION: SHH 0x1065e9c0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x826071a8
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065eb80 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82607310
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065ecd0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // FUNCTION: SHH360 0x82607440
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065eea0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82607638
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065f210 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z // FUNCTION: SHH360 0x826111e0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f3d0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z // FUNCTION: SHH360 0x82611340
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f5f0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z // FUNCTION: SHH360 0x826114f8
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f6b0 ?SetLength@?$TArray@UTAIXMLActionSetEntry@@@@QAEXHABUTAIXMLActionSetEntry@@@Z // FUNCTION: SHH360 0x825fd3a8
template void TArray<TAIXMLActionSetEntry>::SetLength(int, TAIXMLActionSetEntry const&);
// FUNCTION: SHH 0x1065f800 ?SetLength@?$TArray@UTAIXMLActionSet@@@@QAEXHABUTAIXMLActionSet@@@Z // FUNCTION: SHH360 0x8260f438
template void TArray<TAIXMLActionSet>::SetLength(int, TAIXMLActionSet const&);
// FUNCTION: SHH 0x1065fd30 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82611608
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x1065ff80 ??0?$TArray@UTAIXMLGoalSetEntry@@@@QAE@XZ // FUNCTION: SHH360 0x825f0248
template TArray<TAIXMLGoalSetEntry>::TArray();
// FUNCTION: SHH 0x10660300 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82607720
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x106604c0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82607888
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x10660610 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // FUNCTION: SHH360 0x826079b8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x106607e0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82607bb0
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x10660b50 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z // FUNCTION: SHH360 0x826117d8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660d10 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z // FUNCTION: SHH360 0x82611938
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660f30 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z // FUNCTION: SHH360 0x82611af0
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660ff0 ?SetLength@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXHABUTAIXMLGoalSetEntry@@@Z // FUNCTION: SHH360 0x825fd468
template void TArray<TAIXMLGoalSetEntry>::SetLength(int, TAIXMLGoalSetEntry const&);
// FUNCTION: SHH 0x10661140 ?SetLength@?$TArray@UTAIXMLGoalSet@@@@QAEXHABUTAIXMLGoalSet@@@Z // FUNCTION: SHH360 0x8260f558
template void TArray<TAIXMLGoalSet>::SetLength(int, TAIXMLGoalSet const&);
// FUNCTION: SHH 0x10661670 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z // FUNCTION: SHH360 0x826107f8
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661940 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z // FUNCTION: SHH360 0x8260f2c0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661aa0 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z // FUNCTION: SHH360 0x825fab38
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661c70 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z // FUNCTION: SHH360 0x825f5fd0
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661d00 ?SetLength@?$TArray@UTAIXMLActivity@@@@QAEXHABUTAIXMLActivity@@@Z // FUNCTION: SHH360 0x8260dc30
template void TArray<TAIXMLActivity>::SetLength(int, TAIXMLActivity const&);
// FUNCTION: SHH 0x10662770 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82607c98
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662910 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82607df0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662a40 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // FUNCTION: SHH360 0x82607f10
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662c10 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82608108
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662f80 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z // FUNCTION: SHH360 0x82611c00
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x10663320 ??0?$TArray@UTAIXMLUseSensor@@@@QAE@XZ // FUNCTION: SHH360 0x825f03c8
template TArray<TAIXMLUseSensor>::TArray();
// FUNCTION: SHH 0x106633a0 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z // FUNCTION: SHH360 0x82611de8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x10663500 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z // FUNCTION: SHH360 0x82611f00
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x106636d0 ?SetLength@?$TArray@UTAIXMLUseSensor@@@@QAEXHABUTAIXMLUseSensor@@@Z // FUNCTION: SHH360 0x825fd528
template void TArray<TAIXMLUseSensor>::SetLength(int, TAIXMLUseSensor const&);
// FUNCTION: SHH 0x10663820 ?SetLength@?$TArray@UTAIXMLGoal@@@@QAEXHABUTAIXMLGoal@@@Z // FUNCTION: SHH360 0x8260f6b8
template void TArray<TAIXMLGoal>::SetLength(int, TAIXMLGoal const&);
// FUNCTION: SHH 0x10664170 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z // FUNCTION: SHH360 0x82610618
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x106644d0 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z // FUNCTION: SHH360 0x8260f1a0
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x10664630 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z // FUNCTION: SHH360 0x8260cb90
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x10664800 ?SetLength@?$TArray@UTAIXMLAction@@@@QAEXHABUTAIXMLAction@@@Z // FUNCTION: SHH360 0x8260db58
template void TArray<TAIXMLAction>::SetLength(int, TAIXMLAction const&);
// FUNCTION: SHH 0x106659c0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z // FUNCTION: SHH360 0x82610450
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10665dc0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z // FUNCTION: SHH360 0x8260f058
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10665f20 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z // FUNCTION: SHH360 0x8260c468
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10666210 ?SetLength@?$TArray@UTAIXMLStimulusType@@@@QAEXHABUTAIXMLStimulusType@@@Z // FUNCTION: SHH360 0x8260da80
template void TArray<TAIXMLStimulusType>::SetLength(int, TAIXMLStimulusType const&);
// FUNCTION: SHH 0x10666b70 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x826081f0
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10666d10 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82608348
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10666e40 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // FUNCTION: SHH360 0x82608468
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10667010 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82608660
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10667380 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z // FUNCTION: SHH360 0x826121c0
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667650 ??0?$TArray@UTAIXMLSensorStimulusType@@@@QAE@XZ // FUNCTION: SHH360 0x825f04c8
template TArray<TAIXMLSensorStimulusType>::TArray();
// FUNCTION: SHH 0x106676d0 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z // FUNCTION: SHH360 0x82612390
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667830 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z // FUNCTION: SHH360 0x826124a8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667a00 ?SetLength@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXHABUTAIXMLSensorStimulusType@@@Z // FUNCTION: SHH360 0x825fd5e8
template void TArray<TAIXMLSensorStimulusType>::SetLength(int, TAIXMLSensorStimulusType const&);
// FUNCTION: SHH 0x10667b50 ?SetLength@?$TArray@UTAIXMLSensor@@@@QAEXHABUTAIXMLSensor@@@Z // FUNCTION: SHH360 0x8260f778
template void TArray<TAIXMLSensor>::SetLength(int, TAIXMLSensor const&);
// FUNCTION: SHH 0x106687f0 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // FUNCTION: SHH360 0x826064b0
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668980 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82606610
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668ab0 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // FUNCTION: SHH360 0x82606738
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668c80 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x826068c8
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668d20 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // FUNCTION: SHH360 0x826069b0
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10668eb0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82606b10
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10668fe0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // FUNCTION: SHH360 0x82606c38
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x106691b0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently. // FUNCTION: SHH360 0x82606dc8
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10669810 ?SetLength@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXHABUTXMLNavmeshFacePropFlag@@@Z // FUNCTION: SHH360 0x825ff748
template void TArray<TXMLNavmeshFacePropFlag>::SetLength(int, TXMLNavmeshFacePropFlag const&);
// FUNCTION: SHH 0x10669920 ?SetLength@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXHABUTXMLNavmeshEdgePropFlag@@@Z // FUNCTION: SHH360 0x825ff818
template void TArray<TXMLNavmeshEdgePropFlag>::SetLength(int, TXMLNavmeshEdgePropFlag const&);
// FUNCTION: SHH 0x10669b20 ??$Add@PBUTXMLNavmeshFacePropFlag@@@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXPBUTXMLNavmeshFacePropFlag@@0@Z
template void TArray<TXMLNavmeshFacePropFlag>::Add<TXMLNavmeshFacePropFlag const*>(TXMLNavmeshFacePropFlag const*, TXMLNavmeshFacePropFlag const*);
// FUNCTION: SHH 0x10669b60 ??$Add@PBUTXMLNavmeshEdgePropFlag@@@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXPBUTXMLNavmeshEdgePropFlag@@0@Z
template void TArray<TXMLNavmeshEdgePropFlag>::Add<TXMLNavmeshEdgePropFlag const*>(TXMLNavmeshEdgePropFlag const*, TXMLNavmeshEdgePropFlag const*);
// FUNCTION: SHH 0x10669ba0 ??$Add@PBUTAIXMLStimulusType@@@?$TArray@UTAIXMLStimulusType@@@@QAEXPBUTAIXMLStimulusType@@0@Z
template void TArray<TAIXMLStimulusType>::Add<TAIXMLStimulusType const*>(TAIXMLStimulusType const*, TAIXMLStimulusType const*);
// FUNCTION: SHH 0x10669cb0 ?Reset@?$TArray@UTAIXMLActionSetEntry@@@@QAEXXZ // FUNCTION: SHH360 0x825f8d40
template void TArray<TAIXMLActionSetEntry>::Reset();
// FUNCTION: SHH 0x10669d70 ??$Add@PBUTAIXMLActionSetEntry@@@?$TArray@UTAIXMLActionSetEntry@@@@QAEXPBUTAIXMLActionSetEntry@@0@Z // FUNCTION: SHH360 0x825fdf88
template void TArray<TAIXMLActionSetEntry>::Add<TAIXMLActionSetEntry const*>(TAIXMLActionSetEntry const*, TAIXMLActionSetEntry const*);
// FUNCTION: SHH 0x10669e80 ??$Add@PBUTAIXMLActionSet@@@?$TArray@UTAIXMLActionSet@@@@QAEXPBUTAIXMLActionSet@@0@Z
template void TArray<TAIXMLActionSet>::Add<TAIXMLActionSet const*>(TAIXMLActionSet const*, TAIXMLActionSet const*);
// FUNCTION: SHH 0x10669f80 ?Reset@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXXZ // FUNCTION: SHH360 0x825f8dd0
template void TArray<TAIXMLGoalSetEntry>::Reset();
// FUNCTION: SHH 0x1066a040 ??$Add@PBUTAIXMLGoalSetEntry@@@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXPBUTAIXMLGoalSetEntry@@0@Z // FUNCTION: SHH360 0x825fdfc8
template void TArray<TAIXMLGoalSetEntry>::Add<TAIXMLGoalSetEntry const*>(TAIXMLGoalSetEntry const*, TAIXMLGoalSetEntry const*);
// FUNCTION: SHH 0x1066a150 ??$Add@PBUTAIXMLGoalSet@@@?$TArray@UTAIXMLGoalSet@@@@QAEXPBUTAIXMLGoalSet@@0@Z
template void TArray<TAIXMLGoalSet>::Add<TAIXMLGoalSet const*>(TAIXMLGoalSet const*, TAIXMLGoalSet const*);
// FUNCTION: SHH 0x1066a250 ??$Add@PBUTAIXMLAction@@@?$TArray@UTAIXMLAction@@@@QAEXPBUTAIXMLAction@@0@Z
template void TArray<TAIXMLAction>::Add<TAIXMLAction const*>(TAIXMLAction const*, TAIXMLAction const*);
// FUNCTION: SHH 0x1066a360 ?Reset@?$TArray@UTAIXMLUseSensor@@@@QAEXXZ // FUNCTION: SHH360 0x825f8e60
template void TArray<TAIXMLUseSensor>::Reset();
// FUNCTION: SHH 0x1066a420 ??$Add@PBUTAIXMLUseSensor@@@?$TArray@UTAIXMLUseSensor@@@@QAEXPBUTAIXMLUseSensor@@0@Z // FUNCTION: SHH360 0x825fe008
template void TArray<TAIXMLUseSensor>::Add<TAIXMLUseSensor const*>(TAIXMLUseSensor const*, TAIXMLUseSensor const*);
// FUNCTION: SHH 0x1066a530 ??$Add@PBUTAIXMLGoal@@@?$TArray@UTAIXMLGoal@@@@QAEXPBUTAIXMLGoal@@0@Z
template void TArray<TAIXMLGoal>::Add<TAIXMLGoal const*>(TAIXMLGoal const*, TAIXMLGoal const*);
// FUNCTION: SHH 0x1066a640 ?Reset@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXXZ // FUNCTION: SHH360 0x825f8ef0
template void TArray<TAIXMLSensorStimulusType>::Reset();
// FUNCTION: SHH 0x1066a700 ??$Add@PBUTAIXMLSensorStimulusType@@@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXPBUTAIXMLSensorStimulusType@@0@Z // FUNCTION: SHH360 0x825fe048
template void TArray<TAIXMLSensorStimulusType>::Add<TAIXMLSensorStimulusType const*>(TAIXMLSensorStimulusType const*, TAIXMLSensorStimulusType const*);
// FUNCTION: SHH 0x1066a810 ??$Add@PBUTAIXMLSensor@@@?$TArray@UTAIXMLSensor@@@@QAEXPBUTAIXMLSensor@@0@Z
template void TArray<TAIXMLSensor>::Add<TAIXMLSensor const*>(TAIXMLSensor const*, TAIXMLSensor const*);
// FUNCTION: SHH 0x1066a930 ?Reset@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXXZ // FUNCTION: SHH360 0x825f8f80
template void TArray<TAIXMLActivitySetEntry>::Reset();
// FUNCTION: SHH 0x1066a9f0 ??$Add@PBUTAIXMLActivitySetEntry@@@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXPBUTAIXMLActivitySetEntry@@0@Z // FUNCTION: SHH360 0x825fe088
template void TArray<TAIXMLActivitySetEntry>::Add<TAIXMLActivitySetEntry const*>(TAIXMLActivitySetEntry const*, TAIXMLActivitySetEntry const*);
// FUNCTION: SHH 0x1066ab00 ??$Add@PBUTAIXMLActivitySet@@@?$TArray@UTAIXMLActivitySet@@@@QAEXPBUTAIXMLActivitySet@@0@Z
template void TArray<TAIXMLActivitySet>::Add<TAIXMLActivitySet const*>(TAIXMLActivitySet const*, TAIXMLActivitySet const*);
// FUNCTION: SHH 0x1066ac00 ??$Add@PBUTAIXMLActivity@@@?$TArray@UTAIXMLActivity@@@@QAEXPBUTAIXMLActivity@@0@Z
template void TArray<TAIXMLActivity>::Add<TAIXMLActivity const*>(TAIXMLActivity const*, TAIXMLActivity const*);
// FUNCTION: SHH 0x106381d0 ??_E?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa610
// FUNCTION: SHH 0x10638210 ??_G?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa660
// FUNCTION: SHH 0x10638250 ??_G?$TArray@UTAIXMLStimulusType@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82605dc0
// FUNCTION: SHH 0x10638290 ??_G?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa6b0
// FUNCTION: SHH 0x106382d0 ??_E?$TArray@UTAIXMLActionSet@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82603088
// FUNCTION: SHH 0x10638310 ??_G?$TArray@UTAIXMLGoalSet@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826030d8
// FUNCTION: SHH 0x10638350 ??_G?$TArray@UTAIXMLAction@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82605e10
// FUNCTION: SHH 0x10638390 ??_E?$TArray@UTAIXMLUseSensor@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa7a0
// FUNCTION: SHH 0x106383d0 ??_E?$TArray@UTAIXMLGoal@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82605e60
// FUNCTION: SHH 0x10638410 ??_E?$TArray@UTAIXMLSensor@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82605eb0
// FUNCTION: SHH 0x10638450 ??_G?$TArray@UTAIXMLActivitySet@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82603128
// FUNCTION: SHH 0x10638490 ??_G?$TArray@UTAIXMLActivity@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82605f00
// FUNCTION: SHH 0x106395a0 ??_G?$TArray@UTAIXMLActionSetEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa700
// FUNCTION: SHH 0x10639ae0 ??_G?$TArray@UTAIXMLGoalSetEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa750
// FUNCTION: SHH 0x1063a680 ??_G?$TArray@UTAIXMLActivitySetEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa840
// FUNCTION: SHH 0x10645ba0 ??_G?$TArray@UTAIXMLSensorStimulusType@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa7f0

// FUNCTION: SHH 0x1062fba0 ??1TAIDB_ConstantsRecord@@QAE@XZ // FUNCTION: SHH360 0x825fea90
// FUNCTION: SHH 0x1062fce0 ??1TAIDB_NavMeshFlagsRecord@@QAE@XZ // FUNCTION: SHH360 0x825feb10
// FUNCTION: SHH 0x1062fe50 ??1TXMLNavmeshFacePropGroup@@QAE@XZ // FUNCTION: SHH360 0x825fc620
// FUNCTION: SHH 0x1062feb0 ??1TAIDB_ActivityRecord@@QAE@XZ // FUNCTION: SHH360 0x825fec50
// FUNCTION: SHH 0x1062ff50 ??1TAIDB_ActionRecord@@QAE@XZ // FUNCTION: SHH360 0x825feca8
// FUNCTION: SHH 0x10630020 ??_GTAIDB_StimulusRecord@@QAEPAXI@Z // FUNCTION: SHH360 0x82600bd0
// FUNCTION: SHH 0x106300c0 ??1TAIDB_SensorRecord@@QAE@XZ // FUNCTION: SHH360 0x825fed60
// FUNCTION: SHH 0x10630160 ??1TAIDB_GoalRecord@@QAE@XZ // FUNCTION: SHH360 0x825fef18
// FUNCTION: SHH 0x10630230 ??1TAIDB_AttributeSetRecord@@QAE@XZ // FUNCTION: SHH360 0x825fef80
// FUNCTION: SHH 0x10630390 ??1TAIXMLUseSensorsList@@QAE@XZ // FUNCTION: SHH360 0x825fc4e0
// FUNCTION: SHH 0x106303b0 ??1TAIXMLAttributeSetStanceList@@QAE@XZ // FUNCTION: SHH360 0x825fc5a8
// FUNCTION: SHH 0x10630510 ??1TAIXMLActivitySetList@@QAE@XZ // FUNCTION: SHH360 0x82605468
// FUNCTION: SHH 0x10630630 ??1TAIXMLActionSetList@@QAE@XZ // FUNCTION: SHH360 0x826054c8
// FUNCTION: SHH 0x10630750 ??1TAIXMLGoalSetList@@QAE@XZ // FUNCTION: SHH360 0x82605528
// FUNCTION: SHH 0x106307e0 ??1TAIXMLActivityList@@QAE@XZ // FUNCTION: SHH360 0x82609c30
// FUNCTION: SHH 0x10630b50 ??1TAIXMLGoalList@@QAE@XZ // FUNCTION: SHH360 0x82609c90
// FUNCTION: SHH 0x10630d80 ??1TAIXMLActionList@@QAE@XZ // FUNCTION: SHH360 0x82609df0
// FUNCTION: SHH 0x10630f80 ??1TAIXMLStimulusList@@QAE@XZ // FUNCTION: SHH360 0x8260a048
// FUNCTION: SHH 0x10631140 ??1TAIXMLSensorList@@QAE@XZ // FUNCTION: SHH360 0x8260a0a8
// FUNCTION: SHH 0x10631280 ??1TXMLNavmeshEdgePropGroup@@QAE@XZ // FUNCTION: SHH360 0x825fc6b0
// FUNCTION: SHH 0x106312a0 ??1TXMLNavmeshFacePropFlag@@QAE@XZ // FUNCTION: SHH360 0x825ef4c0
// FUNCTION: SHH 0x106312c0 ??1TXMLNavmeshEdgePropFlag@@QAE@XZ // FUNCTION: SHH360 0x825ef4f8
// FUNCTION: SHH 0x106312e0 ??0?$TMap@IUTXMLCustomField@@@@QAE@XZ // FUNCTION: SHH360 0x825fcdd0
// FUNCTION: SHH 0x106455a0 ??1TAIXMLStimulusType@@QAE@XZ // FUNCTION: SHH360 0x825ff408
// FUNCTION: SHH 0x10645660 ??1TAIXMLAction@@QAE@XZ // FUNCTION: SHH360 0x825ff470
// FUNCTION: SHH 0x10645760 ??1TAIXMLGoal@@QAE@XZ // FUNCTION: SHH360 0x825ff4f0
// FUNCTION: SHH 0x106458a0 ??1TAIXMLSensor@@QAE@XZ // FUNCTION: SHH360 0x825ff580
// FUNCTION: SHH 0x10645c40 ??1TAIXMLActivity@@QAE@XZ // FUNCTION: SHH360 0x825ff5f8
// FUNCTION: SHH 0x1064d810 ??4TAIDB_ConstantsRecord@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1064d990 ??4TAIDB_NavMeshFlagsRecord@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1064e630 ??0TAIXMLStimulusType@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82604328
// FUNCTION: SHH 0x1064eee0 ??1TAIXMLActionSet@@QAE@XZ // FUNCTION: SHH360 0x825fd180
// FUNCTION: SHH 0x1064f690 ??1TAIXMLGoalSet@@QAE@XZ // FUNCTION: SHH360 0x825fd1b8
// FUNCTION: SHH 0x1064fe30 ??0TAIXMLAction@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82604408
// FUNCTION: SHH 0x10650670 ??0TAIXMLGoal@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82608d90
// FUNCTION: SHH 0x10650fd0 ??0TAIXMLSensor@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82608eb0
// FUNCTION: SHH 0x10651840 ??1TAIXMLActivitySet@@QAE@XZ // FUNCTION: SHH360 0x825fd1f0
// FUNCTION: SHH 0x10651fd0 ??0TAIXMLActivity@@QAE@ABU0@@Z // FUNCTION: SHH360 0x826044f8
// FUNCTION: SHH 0x106539f0 ??1TDBInterestPointType@TAIDB_ConstantsRecord@@QAE@XZ // FUNCTION: SHH360 0x825f2988
// FUNCTION: SHH 0x10654000 ??1TDBAggressionLevel@TAIDB_ConstantsRecord@@QAE@XZ // FUNCTION: SHH360 0x825f2990
// FUNCTION: SHH 0x106577b0 ??4TAIXMLStimulusType@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826047b0
// FUNCTION: SHH 0x10657960 ??4TAIXMLAction@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826048c8
// FUNCTION: SHH 0x10657ad0 ??4TAIXMLGoal@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826092e8
// FUNCTION: SHH 0x10657c80 ??4TAIXMLSensor@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826093f8
// FUNCTION: SHH 0x10657d50 ??4TAIXMLActivity@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826049c0
// FUNCTION: SHH 0x106587c0 ??1TAIXMLActionSetEntry@@QAE@XZ // FUNCTION: SHH360 0x825f2900
// FUNCTION: SHH 0x10659270 ??1TAIXMLGoalSetEntry@@QAE@XZ // FUNCTION: SHH360 0x825f2908
// FUNCTION: SHH 0x1065a020 ??1TAIXMLUseSensor@@QAE@XZ // FUNCTION: SHH360 0x825f2940
// FUNCTION: SHH 0x1065ab00 ??1TAIXMLSensorStimulusType@@QAE@XZ // FUNCTION: SHH360 0x825f2978
// FUNCTION: SHH 0x1065b5e0 ??1TAIXMLActivitySetEntry@@QAE@XZ // FUNCTION: SHH360 0x825f2980
// FUNCTION: SHH 0x1065cce0 ??1TAIXMLActivitySetActivityList@@QAE@XZ // FUNCTION: SHH360 0x825fc5a0
// FUNCTION: SHH 0x1065e620 ??1TAIXMLActionSetActionList@@QAE@XZ // FUNCTION: SHH360 0x825fc420
// FUNCTION: SHH 0x1065ff60 ??1TAIXMLGoalSetGoalList@@QAE@XZ // FUNCTION: SHH360 0x825fc480

// FUNCTION: SHH 0x10632040 ??0iterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x825f5100
// FUNCTION: SHH 0x106342f0 ??1?$TArray@W4EAIGoalType@@@@UAE@XZ // FUNCTION: SHH360 0x825f7520
// FUNCTION: SHH 0x10634400 ?OnHeapSwitch@?$TArray@W4EAIGoalType@@@@UAEXXZ // FUNCTION: SHH360 0x825f07c0
// FUNCTION: SHH 0x10634440 ?OnHeapReset@?$TArray@W4EAIGoalType@@@@UAEXXZ // FUNCTION: SHH360 0x825f7598
// FUNCTION: SHH 0x106346f0 ??1?$TArray@W4EAIActivityType@@@@UAE@XZ // FUNCTION: SHH360 0x825f7600
// FUNCTION: SHH 0x10634800 ?OnHeapSwitch@?$TArray@W4EAIActivityType@@@@UAEXXZ // FUNCTION: SHH360 0x825f0838
// FUNCTION: SHH 0x10634840 ?OnHeapReset@?$TArray@W4EAIActivityType@@@@UAEXXZ // FUNCTION: SHH360 0x825f7678
// FUNCTION: SHH 0x10634d30 ?Find@?$THash@PAUTAIDB_ActionRecord@@@@QAE_NAAPAUTAIDB_ActionRecord@@I@Z // FUNCTION: SHH360 0x825fa100
// FUNCTION: SHH 0x10635120 ?Find@?$THash@PAUTAIDB_StimulusRecord@@@@QAE_NAAPAUTAIDB_StimulusRecord@@I@Z // FUNCTION: SHH360 0x825fa190
// FUNCTION: SHH 0x10635510 ?Find@?$THash@PAUTAIDB_SensorRecord@@@@QAE_NAAPAUTAIDB_SensorRecord@@I@Z // FUNCTION: SHH360 0x825fa220
// FUNCTION: SHH 0x10635900 ?Find@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE_NAAPAUTAIDB_ActionSetRecord@@I@Z // FUNCTION: SHH360 0x825fa2b0
// FUNCTION: SHH 0x10635cf0 ?Find@?$THash@PAUTAIDB_GoalRecord@@@@QAE_NAAPAUTAIDB_GoalRecord@@I@Z // FUNCTION: SHH360 0x825fa340
// FUNCTION: SHH 0x106360e0 ?Find@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE_NAAPAUTAIDB_GoalSetRecord@@I@Z // FUNCTION: SHH360 0x825fa3d0
// FUNCTION: SHH 0x10636210 ??1?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE@XZ // FUNCTION: SHH360 0x825f7860
// FUNCTION: SHH 0x106364d0 ?Find@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE_NAAPAUTAIDB_AttributeSetRecord@@I@Z // FUNCTION: SHH360 0x825fa460
// FUNCTION: SHH 0x10636560 ?Clear@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEXXZ // FUNCTION: SHH360 0x825f5bf0
// FUNCTION: SHH 0x106368c0 ?Find@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE_NAAPAUTAIDB_ActivitySetRecord@@I@Z // FUNCTION: SHH360 0x825fa4f0
// FUNCTION: SHH 0x10636cb0 ?Find@?$THash@PAUTAIDB_ActivityRecord@@@@QAE_NAAPAUTAIDB_ActivityRecord@@I@Z // FUNCTION: SHH360 0x825fa580
// FUNCTION: SHH 0x10638550 ??_G?$TArray@W4EAIGoalType@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825f7970
// FUNCTION: SHH 0x10638590 ??_G?$TArray@W4EAIActivityType@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825f79c0
// FUNCTION: SHH 0x1063ae10 ?FindItem@?$THash@PAUTAIDB_ActionRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f7d28
// FUNCTION: SHH 0x1063aed0 ?AllocNode@?$THash@PAUTAIDB_ActionRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f2178
// FUNCTION: SHH 0x1063afe0 ?FindItem@?$THash@PAUTAIDB_StimulusRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f7db0
// FUNCTION: SHH 0x1063b0a0 ?AllocNode@?$THash@PAUTAIDB_StimulusRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f2248
// FUNCTION: SHH 0x1063b1b0 ?FindItem@?$THash@PAUTAIDB_SensorRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f7e38
// FUNCTION: SHH 0x1063b270 ?AllocNode@?$THash@PAUTAIDB_SensorRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f2318
// FUNCTION: SHH 0x1063b380 ?FindItem@?$THash@PAUTAIDB_ActionSetRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f7ec0
// FUNCTION: SHH 0x1063b440 ?AllocNode@?$THash@PAUTAIDB_ActionSetRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f23e8
// FUNCTION: SHH 0x1063b550 ?FindItem@?$THash@PAUTAIDB_GoalRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f7f48
// FUNCTION: SHH 0x1063b610 ?AllocNode@?$THash@PAUTAIDB_GoalRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f24b8
// FUNCTION: SHH 0x1063b720 ?FindItem@?$THash@PAUTAIDB_GoalSetRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f7fd0
// FUNCTION: SHH 0x1063b7e0 ?AllocNode@?$THash@PAUTAIDB_GoalSetRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f2588
// FUNCTION: SHH 0x1063b8f0 ?FindItem@?$THash@PAUTAIDB_AttributeSetRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f8058
// FUNCTION: SHH 0x1063ba30 ?FreeNode@?$THash@PAUTAIDB_AttributeSetRecord@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x825f26a0
// FUNCTION: SHH 0x1063b9b0 ?AllocNode@?$THash@PAUTAIDB_AttributeSetRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f2658
// FUNCTION: SHH 0x1063bac0 ?FindItem@?$THash@PAUTAIDB_ActivitySetRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f80e0
// FUNCTION: SHH 0x1063bb80 ?AllocNode@?$THash@PAUTAIDB_ActivitySetRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f2728
// FUNCTION: SHH 0x1063bc90 ?FindItem@?$THash@PAUTAIDB_ActivityRecord@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x825f8168
// FUNCTION: SHH 0x1063bd50 ?AllocNode@?$THash@PAUTAIDB_ActivityRecord@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x825f27f8
// FUNCTION: SHH 0x106522f0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLCustomField@@@@H@Z // FUNCTION: SHH360 0x8260a0b0
// FUNCTION: SHH 0x10657f60 ??$Move@PAUTXMLNavmeshFacePropFlag@@PAU1@@opt@@YAXPAUTXMLNavmeshFacePropFlag@@00@Z // FUNCTION: SHH360 0x825f8a60
// FUNCTION: SHH 0x10658160 ??$Move@PAUTXMLNavmeshEdgePropFlag@@PAU1@@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@00@Z // FUNCTION: SHH360 0x825f8a90
// FUNCTION: SHH 0x10658440 ??$UninitializedCopy@PAUTAIXMLStimulusType@@PAU1@@opt@@YAXPAUTAIXMLStimulusType@@00@Z // FUNCTION: SHH360 0x8260aad0
// FUNCTION: SHH 0x10658c30 ??$UninitializedCopy@PAUTAIXMLActionSetEntry@@PAU1@@opt@@YAXPAUTAIXMLActionSetEntry@@00@Z // FUNCTION: SHH360 0x825f8ac0
// FUNCTION: SHH 0x10658f50 ??$UninitializedCopy@PAUTAIXMLActionSet@@PAU1@@opt@@YAXPAUTAIXMLActionSet@@00@Z // FUNCTION: SHH360 0x8260c118
// FUNCTION: SHH 0x106596e0 ??$UninitializedCopy@PAUTAIXMLGoalSetEntry@@PAU1@@opt@@YAXPAUTAIXMLGoalSetEntry@@00@Z // FUNCTION: SHH360 0x825f8b40
// FUNCTION: SHH 0x10659a00 ??$UninitializedCopy@PAUTAIXMLGoalSet@@PAU1@@opt@@YAXPAUTAIXMLGoalSet@@00@Z // FUNCTION: SHH360 0x8260c178
// FUNCTION: SHH 0x10659ca0 ??$UninitializedCopy@PAUTAIXMLAction@@PAU1@@opt@@YAXPAUTAIXMLAction@@00@Z // FUNCTION: SHH360 0x8260ab50
// FUNCTION: SHH 0x1065a490 ??$UninitializedCopy@PAUTAIXMLUseSensor@@PAU1@@opt@@YAXPAUTAIXMLUseSensor@@00@Z // FUNCTION: SHH360 0x825f8bc0
// FUNCTION: SHH 0x1065a780 ??$UninitializedCopy@PAUTAIXMLGoal@@PAU1@@opt@@YAXPAUTAIXMLGoal@@00@Z // FUNCTION: SHH360 0x8260c278
// FUNCTION: SHH 0x1065af70 ??$UninitializedCopy@PAUTAIXMLSensorStimulusType@@PAU1@@opt@@YAXPAUTAIXMLSensorStimulusType@@00@Z // FUNCTION: SHH360 0x825f8c40
// FUNCTION: SHH 0x1065b260 ??$UninitializedCopy@PAUTAIXMLSensor@@PAU1@@opt@@YAXPAUTAIXMLSensor@@00@Z // FUNCTION: SHH360 0x8260c2f8
// FUNCTION: SHH 0x1065ba50 ??$UninitializedCopy@PAUTAIXMLActivitySetEntry@@PAU1@@opt@@YAXPAUTAIXMLActivitySetEntry@@00@Z // FUNCTION: SHH360 0x825f8cc0
// FUNCTION: SHH 0x1065bd70 ??$UninitializedCopy@PAUTAIXMLActivitySet@@PAU1@@opt@@YAXPAUTAIXMLActivitySet@@00@Z // FUNCTION: SHH360 0x8260c378
// FUNCTION: SHH 0x1065c000 ??$UninitializedCopy@PAUTAIXMLActivity@@PAU1@@opt@@YAXPAUTAIXMLActivity@@00@Z // FUNCTION: SHH360 0x8260abd0
// FUNCTION: SHH 0x1065c2e0 ??$UninitializedCopy@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@00@Z // Verify the interest-point record copy.
// FUNCTION: SHH 0x1065c380 ??$Move@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@00@Z // Verify the interest-point record move.
// FUNCTION: SHH 0x1065c670 ??$UninitializedCopy@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@00@Z // Verify the aggression-level record copy.
// FUNCTION: SHH 0x1065c710 ??$Move@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@00@Z // Verify the aggression-level record move.
// FUNCTION: SHH 0x1065cd80 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLActivitySetActivityList@@00@Z // FUNCTION: SHH360 0x8260edf8
// FUNCTION: SHH 0x1065cf20 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x8260a5c0
// FUNCTION: SHH 0x1065d600 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetActivityList@@11@Z // FUNCTION: SHH360 0x8260d340
// FUNCTION: SHH 0x1065e6c0 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLActionSetActionList@@00@Z // FUNCTION: SHH360 0x8260eb58
// FUNCTION: SHH 0x1065e860 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x8260a340
// FUNCTION: SHH 0x1065ef40 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetActionList@@11@Z // FUNCTION: SHH360 0x8260c748
// FUNCTION: SHH 0x10660000 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLGoalSetGoalList@@00@Z // FUNCTION: SHH360 0x8260ec00
// FUNCTION: SHH 0x106601a0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x8260a3e0
// FUNCTION: SHH 0x10660880 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetGoalList@@11@Z // FUNCTION: SHH360 0x8260c9b0
// FUNCTION: SHH 0x10662470 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLUseSensorsList@@00@Z // FUNCTION: SHH360 0x8260eca8
// FUNCTION: SHH 0x10662610 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x8260a480
// FUNCTION: SHH 0x10662cb0 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLUseSensorsList@@11@Z // FUNCTION: SHH360 0x8260ce70
// FUNCTION: SHH 0x10665340 ??$GetIntValue@E@@YAXAAEABUTString@@@Z // FUNCTION: SHH360 0x825f5150
template void GetIntValue<unsigned char>(unsigned char&, const TString&);
// FUNCTION: SHH 0x106653c0 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLVector2@@00@Z // FUNCTION: SHH360 0x8260a290
// FUNCTION: SHH 0x10665700 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLVector2@@11@Z // FUNCTION: SHH360 0x82606f80
// FUNCTION: SHH 0x10666870 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLSensorStimulusTypeList@@00@Z // FUNCTION: SHH360 0x8260ed50
// FUNCTION: SHH 0x10666a10 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x8260a520
// FUNCTION: SHH 0x106670b0 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorStimulusTypeList@@11@Z // FUNCTION: SHH360 0x8260d0d8
// FUNCTION: SHH 0x10669be0 ??$MoveOpt@PAUTAIXMLStimulusType@@PAU1@@detail@opt@@YAXPAUTAIXMLStimulusType@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82609548
// FUNCTION: SHH 0x10669db0 ??$MoveOpt@PAUTAIXMLActionSetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLActionSetEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825f6b08
// FUNCTION: SHH 0x10669ec0 ??$MoveOpt@PAUTAIXMLActionSet@@PAU1@@detail@opt@@YAXPAUTAIXMLActionSet@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8260ad08
// FUNCTION: SHH 0x1066a080 ??$MoveOpt@PAUTAIXMLGoalSetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLGoalSetEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825f6bb0
// FUNCTION: SHH 0x1066a190 ??$MoveOpt@PAUTAIXMLGoalSet@@PAU1@@detail@opt@@YAXPAUTAIXMLGoalSet@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8260aec8
// FUNCTION: SHH 0x1066a290 ??$MoveOpt@PAUTAIXMLAction@@PAU1@@detail@opt@@YAXPAUTAIXMLAction@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82609670
// FUNCTION: SHH 0x1066a460 ??$MoveOpt@PAUTAIXMLUseSensor@@PAU1@@detail@opt@@YAXPAUTAIXMLUseSensor@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825f6c58
// FUNCTION: SHH 0x1066a570 ??$MoveOpt@PAUTAIXMLGoal@@PAU1@@detail@opt@@YAXPAUTAIXMLGoal@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8260b000
// FUNCTION: SHH 0x1066a740 ??$MoveOpt@PAUTAIXMLSensorStimulusType@@PAU1@@detail@opt@@YAXPAUTAIXMLSensorStimulusType@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825f6d00
// FUNCTION: SHH 0x1066a850 ??$MoveOpt@PAUTAIXMLSensor@@PAU1@@detail@opt@@YAXPAUTAIXMLSensor@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8260b150
// FUNCTION: SHH 0x1066aa30 ??$MoveOpt@PAUTAIXMLActivitySetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLActivitySetEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825f6da8
// FUNCTION: SHH 0x1066ab40 ??$MoveOpt@PAUTAIXMLActivitySet@@PAU1@@detail@opt@@YAXPAUTAIXMLActivitySet@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8260b310
// FUNCTION: SHH 0x1066ac40 ??$MoveOpt@PAUTAIXMLActivity@@PAU1@@detail@opt@@YAXPAUTAIXMLActivity@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82609878
// FUNCTION: SHH 0x1066d250 ??$placement_new@UTAIXMLActionSet@@U1@@@YAPAUTAIXMLActionSet@@PAXABU0@@Z // FUNCTION: SHH360 0x82609a10
// FUNCTION: SHH 0x1066d300 ??$placement_new@UTAIXMLGoalSet@@U1@@@YAPAUTAIXMLGoalSet@@PAXABU0@@Z // FUNCTION: SHH360 0x82609a28
// FUNCTION: SHH 0x1066d3b0 ??$placement_new@UTAIXMLActivitySet@@U1@@@YAPAUTAIXMLActivitySet@@PAXABU0@@Z // FUNCTION: SHH360 0x82609a70
// FUNCTION: SHH 0x10633e50 ??1?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAE@XZ // FUNCTION: SHH360 0x825f9e60
template TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::~TArray();
// FUNCTION: SHH 0x10633f50 ?OnHeapSwitch@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEXXZ // FUNCTION: SHH360 0x825f9f00
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::OnHeapSwitch();
// FUNCTION: SHH 0x10633f90 ?OnHeapReset@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEXXZ // FUNCTION: SHH360 0x825f9f20
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::OnHeapReset();
// FUNCTION: SHH 0x10634060 ??1?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAE@XZ // FUNCTION: SHH360 0x825f9fb0
template TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::~TArray();
// FUNCTION: SHH 0x10634160 ?OnHeapSwitch@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEXXZ // FUNCTION: SHH360 0x825fa050
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::OnHeapSwitch();
// FUNCTION: SHH 0x106341a0 ?OnHeapReset@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEXXZ // FUNCTION: SHH360 0x825fa070
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::OnHeapReset();
// FUNCTION: SHH 0x10634270 ??0?$TArray@W4EAIGoalType@@@@QAE@XZ // FUNCTION: SHH360 0x825f0768
template TArray<EAIGoalType>::TArray();
// FUNCTION: SHH 0x10634520 ?Add@?$TArray@W4EAIGoalType@@@@QAEHABW4EAIGoalType@@@Z // FUNCTION: SHH360 0x825ff088
template int TArray<EAIGoalType>::Add(EAIGoalType const&);
// FUNCTION: SHH 0x10634670 ??0?$TArray@W4EAIActivityType@@@@QAE@XZ // FUNCTION: SHH360 0x825f07e0
template TArray<EAIActivityType>::TArray();
// FUNCTION: SHH 0x10634920 ?Add@?$TArray@W4EAIActivityType@@@@QAEHABW4EAIActivityType@@@Z // FUNCTION: SHH360 0x825ff140
template int TArray<EAIActivityType>::Add(EAIActivityType const&);
// FUNCTION: SHH 0x10636260 ?SetDivisor@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEXI@Z // FUNCTION: SHH360 0x825f1060
template void THash<TAIDB_AttributeSetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636440 ?Insert@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE_NIPAUTAIDB_AttributeSetRecord@@@Z // FUNCTION: SHH360 0x825f5b40
template bool THash<TAIDB_AttributeSetRecord*>::Insert(unsigned int, TAIDB_AttributeSetRecord*);
// FUNCTION: SHH 0x106384d0 ??_E?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa890
// FUNCTION: SHH 0x10638510 ??_E?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825fa8e0
// FUNCTION: SHH 0x1063aa50 ??$Destroy@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z // FUNCTION: SHH360 0x825f7cc8
template void opt::Destroy<TAIDB_ConstantsRecord::TDBInterestPointType*>(TAIDB_ConstantsRecord::TDBInterestPointType*, TAIDB_ConstantsRecord::TDBInterestPointType*);
// FUNCTION: SHH 0x1063aac0 ??$Destroy@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z // FUNCTION: SHH360 0x825f7cf8
template void opt::Destroy<TAIDB_ConstantsRecord::TDBAggressionLevel*>(TAIDB_ConstantsRecord::TDBAggressionLevel*, TAIDB_ConstantsRecord::TDBAggressionLevel*);
// FUNCTION: SHH 0x1063ab30 ?Expand@?$TArray@W4EAIGoalType@@@@AAEXH@Z // FUNCTION: SHH360 0x825fd030
template void TArray<EAIGoalType>::Expand(int);
// FUNCTION: SHH 0x1063abd0 ?MoveToNewBuffer@?$TArray@W4EAIGoalType@@@@AAEXXZ // FUNCTION: SHH360 0x825fad28
template void TArray<EAIGoalType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1063aca0 ?Expand@?$TArray@W4EAIActivityType@@@@AAEXH@Z // FUNCTION: SHH360 0x825fd0d8
template void TArray<EAIActivityType>::Expand(int);
// FUNCTION: SHH 0x1063ad40 ?MoveToNewBuffer@?$TArray@W4EAIActivityType@@@@AAEXXZ // FUNCTION: SHH360 0x825fadc0
template void TArray<EAIActivityType>::MoveToNewBuffer();
template void THash<TAIDB_AttributeSetRecord*>::FreeNode(THash<TAIDB_AttributeSetRecord*>::THashNode*);
// FUNCTION: SHH 0x10646200 ?SetAllocLength@?$TArray@W4EAIGoalType@@@@QAEXH@Z // FUNCTION: SHH360 0x825fafc8
template void TArray<EAIGoalType>::SetAllocLength(int);
// FUNCTION: SHH 0x10646420 ?Allocate@?$TArray@W4EAIGoalType@@@@CAPAW4EAIGoalType@@H@Z // FUNCTION: SHH360 0x825f2a90
template EAIGoalType* TArray<EAIGoalType>::Allocate(int);
// FUNCTION: SHH 0x10646470 ?SetAllocLength@?$TArray@W4EAIActivityType@@@@QAEXH@Z // FUNCTION: SHH360 0x825fb100
template void TArray<EAIActivityType>::SetAllocLength(int);
// FUNCTION: SHH 0x10646690 ?Allocate@?$TArray@W4EAIActivityType@@@@CAPAW4EAIActivityType@@H@Z // FUNCTION: SHH360 0x825f2ac8
template EAIActivityType* TArray<EAIActivityType>::Allocate(int);
// FUNCTION: SHH 0x106536f0 ??4?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEAAU0@ABU0@@Z
template TArray<TAIDB_ConstantsRecord::TDBInterestPointType>& TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::operator=(TArray<TAIDB_ConstantsRecord::TDBInterestPointType> const&);
// FUNCTION: SHH 0x106537d0 ?Add@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEHABUTDBInterestPointType@TAIDB_ConstantsRecord@@@Z
template int TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Add(TAIDB_ConstantsRecord::TDBInterestPointType const&);
// FUNCTION: SHH 0x10653a10 ?Erase@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Erase(TAIDB_ConstantsRecord::TDBInterestPointType*, TAIDB_ConstantsRecord::TDBInterestPointType*);
// FUNCTION: SHH 0x10653b00 ?Expand@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@AAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Expand(int);
// FUNCTION: SHH 0x10653ba0 ?SetAllocLength@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::SetAllocLength(int);
// FUNCTION: SHH 0x10653d00 ??4?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEAAU0@ABU0@@Z
template TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>& TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::operator=(TArray<TAIDB_ConstantsRecord::TDBAggressionLevel> const&);
// FUNCTION: SHH 0x10653de0 ?Add@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEHABUTDBAggressionLevel@TAIDB_ConstantsRecord@@@Z
template int TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Add(TAIDB_ConstantsRecord::TDBAggressionLevel const&);
// FUNCTION: SHH 0x10654020 ?Erase@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Erase(TAIDB_ConstantsRecord::TDBAggressionLevel*, TAIDB_ConstantsRecord::TDBAggressionLevel*);
// FUNCTION: SHH 0x10654110 ?Expand@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@AAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Expand(int);
// FUNCTION: SHH 0x106541b0 ?SetAllocLength@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::SetAllocLength(int);
// FUNCTION: SHH 0x10654310 ?Erase@?$TArray@W4EAIGoalType@@@@QAEXPAW4EAIGoalType@@0@Z // FUNCTION: SHH360 0x825f6768
template void TArray<EAIGoalType>::Erase(EAIGoalType*, EAIGoalType*);
// FUNCTION: SHH 0x10654410 ?Erase@?$TArray@W4EAIActivityType@@@@QAEXPAW4EAIActivityType@@0@Z // FUNCTION: SHH360 0x825f6840
template void TArray<EAIActivityType>::Erase(EAIActivityType*, EAIActivityType*);
// FUNCTION: SHH 0x1065c0c0 ?Reset@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Reset();
// FUNCTION: SHH 0x1065c180 ?Add@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXABU1@@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Add(TArray<TAIDB_ConstantsRecord::TDBInterestPointType> const&);
// FUNCTION: SHH 0x1065c210 ?Allocate@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@CAPAUTDBInterestPointType@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBInterestPointType* TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Allocate(int);
// FUNCTION: SHH 0x1065c260 ?MoveToNewBuffer@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@AAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065c450 ?Reset@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Reset();
// FUNCTION: SHH 0x1065c510 ?Add@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXABU1@@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Add(TArray<TAIDB_ConstantsRecord::TDBAggressionLevel> const&);
// FUNCTION: SHH 0x1065c5a0 ?Allocate@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@CAPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBAggressionLevel* TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Allocate(int);
// FUNCTION: SHH 0x1065c5f0 ?MoveToNewBuffer@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@AAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::MoveToNewBuffer();
// FUNCTION: SHH 0x1066ad00 ??$Add@PBUTDBInterestPointType@TAIDB_ConstantsRecord@@@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXPBUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Add<TAIDB_ConstantsRecord::TDBInterestPointType const*>(TAIDB_ConstantsRecord::TDBInterestPointType const*, TAIDB_ConstantsRecord::TDBInterestPointType const*);
// FUNCTION: SHH 0x1066ad40 ??$Add@PBUTDBAggressionLevel@TAIDB_ConstantsRecord@@@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXPBUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Add<TAIDB_ConstantsRecord::TDBAggressionLevel const*>(TAIDB_ConstantsRecord::TDBAggressionLevel const*, TAIDB_ConstantsRecord::TDBAggressionLevel const*);

// FUNCTION: SHH 0x10636de0 ??$DeserializeRecords@UTAIXMLActivitySetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActivitySetList@@@Z // FUNCTION: SHH360 0x8261ebf0
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActivitySetList>(const char*, const char*, const char*, TAIXMLActivitySetList&);
// FUNCTION: SHH 0x10636fb0 ??$DeserializeRecords@UTAIXMLActionSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActionSetList@@@Z // FUNCTION: SHH360 0x8261ed30
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActionSetList>(const char*, const char*, const char*, TAIXMLActionSetList&);
// FUNCTION: SHH 0x10637180 ??$DeserializeRecords@UTAIXMLGoalSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLGoalSetList@@@Z // FUNCTION: SHH360 0x8261ee70
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLGoalSetList>(const char*, const char*, const char*, TAIXMLGoalSetList&);
// FUNCTION: SHH 0x10637350 ??$DeserializeRecords@UTAIXMLActivityList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActivityList@@@Z // FUNCTION: SHH360 0x8261ba08
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActivityList>(const char*, const char*, const char*, TAIXMLActivityList&);
// FUNCTION: SHH 0x10637520 ??$DeserializeRecords@UTAIXMLGoalList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLGoalList@@@Z // FUNCTION: SHH360 0x8261efb0
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLGoalList>(const char*, const char*, const char*, TAIXMLGoalList&);
// FUNCTION: SHH 0x106376f0 ??$DeserializeRecords@UTAIDB_ConstantsRecord@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIDB_ConstantsRecord@@@Z // FUNCTION: SHH360 0x82605b40
template bool TAIDatabaseMgr::DeserializeRecords<TAIDB_ConstantsRecord>(const char*, const char*, const char*, TAIDB_ConstantsRecord&);
// FUNCTION: SHH 0x106378c0 ??$DeserializeRecords@UTAIXMLActionList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActionList@@@Z // FUNCTION: SHH360 0x8261bb48
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActionList>(const char*, const char*, const char*, TAIXMLActionList&);
// FUNCTION: SHH 0x10637a90 ??$DeserializeRecords@UTAIXMLAttributeSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLAttributeSetList@@@Z // FUNCTION: SHH360 0x82605c80
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLAttributeSetList>(const char*, const char*, const char*, TAIXMLAttributeSetList&);
// FUNCTION: SHH 0x10637c60 ??$DeserializeRecords@UTAIXMLStimulusList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLStimulusList@@@Z // FUNCTION: SHH360 0x8261bc88
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLStimulusList>(const char*, const char*, const char*, TAIXMLStimulusList&);
// FUNCTION: SHH 0x10637e30 ??$DeserializeRecords@UTAIXMLSensorList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLSensorList@@@Z // FUNCTION: SHH360 0x8261f0f0
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLSensorList>(const char*, const char*, const char*, TAIXMLSensorList&);
// FUNCTION: SHH 0x10638000 ??$DeserializeRecords@UTAIDB_NavMeshFlagsRecord@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIDB_NavMeshFlagsRecord@@@Z // FUNCTION: SHH360 0x826183c8
template bool TAIDatabaseMgr::DeserializeRecords<TAIDB_NavMeshFlagsRecord>(const char*, const char*, const char*, TAIDB_NavMeshFlagsRecord&);


// FUNCTION: SHH 0x1066ad80 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x82614140
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActivitySetList>(TXMLPropertyFormatter&, char const*, TAIXMLActivitySetList&, TArchive&);
// FUNCTION: SHH 0x1066b0e0 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x82614268
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActionSetList>(TXMLPropertyFormatter&, char const*, TAIXMLActionSetList&, TArchive&);
// FUNCTION: SHH 0x1066b440 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x82614390
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLGoalSetList>(TXMLPropertyFormatter&, char const*, TAIXMLGoalSetList&, TArchive&);
// FUNCTION: SHH 0x1066b7a0 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x826135f0
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActivityList>(TXMLPropertyFormatter&, char const*, TAIXMLActivityList&, TArchive&);
// FUNCTION: SHH 0x1066bb00 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x826145e8
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLGoalList>(TXMLPropertyFormatter&, char const*, TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x1066be60 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z // FUNCTION: SHH360 0x825fc1f8
template void TXMLPropertyTextStreamWriter::Serialize<TAIDB_ConstantsRecord>(TXMLPropertyFormatter&, char const*, TAIDB_ConstantsRecord&, TArchive&);
// FUNCTION: SHH 0x1066c1a0 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x82613718
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActionList>(TXMLPropertyFormatter&, char const*, TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x1066c500 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x825fc2e0
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLAttributeSetList>(TXMLPropertyFormatter&, char const*, TAIXMLAttributeSetList&, TArchive&);
// FUNCTION: SHH 0x1066c840 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x82613840
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLStimulusList>(TXMLPropertyFormatter&, char const*, TAIXMLStimulusList&, TArchive&);
// FUNCTION: SHH 0x1066cba0 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x82614970
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLSensorList>(TXMLPropertyFormatter&, char const*, TAIXMLSensorList&, TArchive&);
// FUNCTION: SHH 0x1066cf00 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The declined navmesh serializer leaves four extra bytes in the text-writer frame. // FUNCTION: SHH360 0x82610ce8
template void TXMLPropertyTextStreamWriter::Serialize<TAIDB_NavMeshFlagsRecord>(TXMLPropertyFormatter&, char const*, TAIDB_NavMeshFlagsRecord&, TArchive&);

// FUNCTION: SHH 0x1065c940 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z // FUNCTION: SHH360 0x82613208
// FUNCTION: SHH 0x1065e280 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z // FUNCTION: SHH360 0x82612f88
// FUNCTION: SHH 0x1065fbc0 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z // FUNCTION: SHH360 0x82613028
// FUNCTION: SHH 0x10661500 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivity@@@@H@Z // FUNCTION: SHH360 0x82610f70
// FUNCTION: SHH 0x10662090 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoal@@@@H@Z // FUNCTION: SHH360 0x826130c8
// FUNCTION: SHH 0x10663dd0 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLAction@@@@H@Z // FUNCTION: SHH360 0x82610ed0
// FUNCTION: SHH 0x10664db0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z // The formatter dispatch reserves 20 more stack bytes than retail. // FUNCTION: SHH360 0x82610e30
// FUNCTION: SHH 0x106665b0 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLSensor@@@@H@Z // FUNCTION: SHH360 0x82613168
// FUNCTION: SHH 0x106466e0 ??$Res_DeserializeBinary@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82618508
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActivitySetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10646c00 ??$Res_DeserializeText@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8261b468
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActivitySetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10647130 ??$Res_DeserializeBinary@UTAIXMLActionSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82618818
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActionSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10647650 ??$Res_DeserializeText@UTAIXMLActionSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8261b588
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActionSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10647b80 ??$Res_DeserializeBinary@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82618b28
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLGoalSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x106480a0 ??$Res_DeserializeText@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8261b6a8
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLGoalSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x106485d0 ??$Res_DeserializeBinary@UTAIXMLActivityList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82616878
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActivityList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10648af0 ??$Res_DeserializeText@UTAIXMLActivityList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82618e38
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActivityList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649020 ??$Res_DeserializeBinary@UTAIXMLGoalList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82618f58
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLGoalList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649540 ??$Res_DeserializeText@UTAIXMLGoalList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8261b7c8
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLGoalList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649a70 ??$Res_DeserializeBinary@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82601268
template void* TXMLDataLoader::Res_DeserializeBinary<TAIDB_ConstantsRecord>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649f80 ??$Res_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x825ffb30
template void* TXMLDataLoader::Res_DeserializeText<TAIDB_ConstantsRecord>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064a4b0 ??$Res_DeserializeBinary@UTAIXMLActionList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82616b88
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActionList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064a9d0 ??$Res_DeserializeText@UTAIXMLActionList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82619268
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActionList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064af00 ??$Res_DeserializeBinary@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82601578
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLAttributeSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064b400 ??$Res_DeserializeText@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x825ffc50
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLAttributeSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064b930 ??$Res_DeserializeBinary@UTAIXMLStimulusList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82616e98
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLStimulusList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064be50 ??$Res_DeserializeText@UTAIXMLStimulusList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82619388
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLStimulusList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064c380 ??$Res_DeserializeBinary@UTAIXMLSensorList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x826194a8
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLSensorList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064c8a0 ??$Res_DeserializeText@UTAIXMLSensorList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8261b8e8
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLSensorList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064cdd0 ??$Res_DeserializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82613b50
template void* TXMLDataLoader::Res_DeserializeBinary<TAIDB_NavMeshFlagsRecord>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064d2e0 ??$Res_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82614cd0
template void* TXMLDataLoader::Res_DeserializeText<TAIDB_NavMeshFlagsRecord>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1063be60 ??$XML_Deserialize@UTAIXMLActivitySetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivitySetList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8261bdc8
// FUNCTION: SHH 0x1063cc20 ??$XML_Deserialize@UTAIXMLActionSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionSetList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8261c5a0
// FUNCTION: SHH 0x1063d9e0 ??$XML_Deserialize@UTAIXMLGoalSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalSetList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8261cd78
// FUNCTION: SHH 0x1063e7a0 ??$XML_Deserialize@UTAIXMLActivityList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivityList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82619ce0
// FUNCTION: SHH 0x1063f560 ??$XML_Deserialize@UTAIXMLGoalList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8261d550
// FUNCTION: SHH 0x10640320 ??$XML_Deserialize@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_ConstantsRecord@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82603268
// FUNCTION: SHH 0x106410e0 ??$XML_Deserialize@UTAIXMLActionList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8261a4b8
// FUNCTION: SHH 0x10641ea0 ??$XML_Deserialize@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLAttributeSetList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82603a40
// FUNCTION: SHH 0x10642c60 ??$XML_Deserialize@UTAIXMLStimulusList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLStimulusList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8261ac90
// FUNCTION: SHH 0x10643a20 ??$XML_Deserialize@UTAIXMLSensorList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLSensorList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8261dd28
// FUNCTION: SHH 0x106447e0 ??$XML_Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_NavMeshFlagsRecord@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x826160a0
// FUNCTION: SHH 0x10646880 ??$XML_DeserializeDelegate@UTAIXMLActivitySetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivitySetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f2af8
// FUNCTION: SHH 0x10646dc0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAXAAUTAIXMLActivitySetList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82618608
// FUNCTION: SHH 0x106472d0 ??$XML_DeserializeDelegate@UTAIXMLActionSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionSetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f2c58
// FUNCTION: SHH 0x10647810 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActionSetList@@@TXMLDataLoader@@SAXAAUTAIXMLActionSetList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82618918
// FUNCTION: SHH 0x10647d20 ??$XML_DeserializeDelegate@UTAIXMLGoalSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalSetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f2db8
// FUNCTION: SHH 0x10648260 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAXAAUTAIXMLGoalSetList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82618c28
// FUNCTION: SHH 0x10648770 ??$XML_DeserializeDelegate@UTAIXMLActivityList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivityList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f2f18
// FUNCTION: SHH 0x10648cb0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActivityList@@@TXMLDataLoader@@SAXAAUTAIXMLActivityList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82616978
// FUNCTION: SHH 0x106491c0 ??$XML_DeserializeDelegate@UTAIXMLGoalList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f3078
// FUNCTION: SHH 0x10649700 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLGoalList@@@TXMLDataLoader@@SAXAAUTAIXMLGoalList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82619058
// FUNCTION: SHH 0x10649c10 ??$XML_DeserializeDelegate@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_ConstantsRecord@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f31d8
// FUNCTION: SHH 0x1064a140 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAXAAUTAIDB_ConstantsRecord@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82601368
// FUNCTION: SHH 0x1064a650 ??$XML_DeserializeDelegate@UTAIXMLActionList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f3338
// FUNCTION: SHH 0x1064ab90 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActionList@@@TXMLDataLoader@@SAXAAUTAIXMLActionList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82616c88
// FUNCTION: SHH 0x1064b0a0 ??$XML_DeserializeDelegate@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLAttributeSetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f3498
// FUNCTION: SHH 0x1064b5c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAXAAUTAIXMLAttributeSetList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82601678
// FUNCTION: SHH 0x1064bad0 ??$XML_DeserializeDelegate@UTAIXMLStimulusList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLStimulusList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f35f8
// FUNCTION: SHH 0x1064c010 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLStimulusList@@@TXMLDataLoader@@SAXAAUTAIXMLStimulusList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82616f98
// FUNCTION: SHH 0x1064c520 ??$XML_DeserializeDelegate@UTAIXMLSensorList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLSensorList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f3758
// FUNCTION: SHH 0x1064ca60 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLSensorList@@@TXMLDataLoader@@SAXAAUTAIXMLSensorList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x826195a8
// FUNCTION: SHH 0x1064cf70 ??$XML_DeserializeDelegate@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_NavMeshFlagsRecord@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x825f38b8
// FUNCTION: SHH 0x1064d4a0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAXAAUTAIDB_NavMeshFlagsRecord@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82613c50
// FUNCTION: SHH 0x10652840 ??$XML_ChildValue@H@TXMLPropertyFormatter@@QAEXPBDAAH@Z // FUNCTION: SHH360 0x825fe830
template void TXMLPropertyFormatter::XML_ChildValue<int>(char const*, int&);
// FUNCTION: SHH 0x10652fe0 ??$XML_ChildValue@H@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAH@Z // FUNCTION: SHH360 0x825fe728
template void TXMLPropertyTextStreamWriter::XML_ChildValue<int>(TXMLPropertyFormatter&, char const*, int&);
// FUNCTION: SHH 0x10654510 ??$XML_DeserializeBinary@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivitySetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826171a8
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActivitySetList>(TAIXMLActivitySetList&, TArchive&);
// FUNCTION: SHH 0x10654770 ??$XML_DeserializeText@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivitySetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x826197b8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x106548a0 ??$XML_SerializeBinary@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivitySetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617330
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActivitySetList>(TAIXMLActivitySetList&, TArchive&);
// FUNCTION: SHH 0x106549b0 ??$XML_DeserializeBinary@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617410
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActionSetList>(TAIXMLActionSetList&, TArchive&);
// FUNCTION: SHH 0x10654c10 ??$XML_DeserializeText@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82619880
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10654d40 ??$XML_SerializeBinary@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617598
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActionSetList>(TAIXMLActionSetList&, TArchive&);
// FUNCTION: SHH 0x10654e50 ??$XML_DeserializeBinary@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617678
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLGoalSetList>(TAIXMLGoalSetList&, TArchive&);
// FUNCTION: SHH 0x106550b0 ??$XML_DeserializeText@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82619948
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x106551e0 ??$XML_SerializeBinary@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617800
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLGoalSetList>(TAIXMLGoalSetList&, TArchive&);
// FUNCTION: SHH 0x106552f0 ??$XML_DeserializeBinary@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivityList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82614df0
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActivityList>(TAIXMLActivityList&, TArchive&);
// FUNCTION: SHH 0x10655550 ??$XML_DeserializeText@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivityList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x826178e0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10655680 ??$XML_SerializeBinary@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivityList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82614f78
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActivityList>(TAIXMLActivityList&, TArchive&);
// FUNCTION: SHH 0x10655790 ??$XML_DeserializeBinary@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826179a8
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLGoalList>(TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x106559f0 ??$XML_DeserializeText@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82619a10
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10655b20 ??$XML_SerializeBinary@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617b30
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLGoalList>(TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x10655c30 ??$XML_DeserializeBinary@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z // FUNCTION: SHH360 0x825fff30
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIDB_ConstantsRecord>(TAIDB_ConstantsRecord&, TArchive&);
// FUNCTION: SHH 0x10655e80 ??$XML_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x825fdc98
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10655fb0 ??$XML_SerializeBinary@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826000b8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIDB_ConstantsRecord>(TAIDB_ConstantsRecord&, TArchive&);
// FUNCTION: SHH 0x106560b0 ??$XML_DeserializeBinary@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82615058
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActionList>(TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x10656310 ??$XML_DeserializeText@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82617c10
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionList>(char const*, TAIXMLActionList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10656440 ??$XML_SerializeBinary@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826151e0
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActionList>(TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x10656550 ??$XML_DeserializeBinary@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82600198
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLAttributeSetList>(TAIXMLAttributeSetList&, TArchive&);
// FUNCTION: SHH 0x106567a0 ??$XML_DeserializeText@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLAttributeSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x825fdd60
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x106568d0 ??$XML_SerializeBinary@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82600320
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLAttributeSetList>(TAIXMLAttributeSetList&, TArchive&);
// FUNCTION: SHH 0x106569d0 ??$XML_DeserializeBinary@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLStimulusList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826152c0
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLStimulusList>(TAIXMLStimulusList&, TArchive&);
// FUNCTION: SHH 0x10656c30 ??$XML_DeserializeText@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLStimulusList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82617cd8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10656d60 ??$XML_SerializeBinary@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLStimulusList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82615448
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLStimulusList>(TAIXMLStimulusList&, TArchive&);
// FUNCTION: SHH 0x10656e70 ??$XML_DeserializeBinary@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLSensorList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617da0
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLSensorList>(TAIXMLSensorList&, TArchive&);
// FUNCTION: SHH 0x106570d0 ??$XML_DeserializeText@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLSensorList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82619ad8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10657200 ??$XML_SerializeBinary@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLSensorList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82617f28
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLSensorList>(TAIXMLSensorList&, TArchive&);
// FUNCTION: SHH 0x10657310 ??$XML_DeserializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The binary-read path reserves four more stack bytes than retail. // FUNCTION: SHH360 0x826132a8
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIDB_NavMeshFlagsRecord>(TAIDB_NavMeshFlagsRecord&, TArchive&);
// FUNCTION: SHH 0x10657570 ??$XML_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82613e60
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x106576a0 ??$XML_SerializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The binary-write path reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x82613430
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIDB_NavMeshFlagsRecord>(TAIDB_NavMeshFlagsRecord&, TArchive&);
// FUNCTION: SHH 0x1065c7e0 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82615528
template void TXMLPropertyFormatter::Serialize<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TArchive&);
// FUNCTION: SHH 0x1065e030 ??$XML_DeserializeText@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivitySetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82618008
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1065e120 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826155d0
template void TXMLPropertyFormatter::Serialize<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TArchive&);
// FUNCTION: SHH 0x1065f970 ??$XML_DeserializeText@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x826180c8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1065fa60 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82615678
template void TXMLPropertyFormatter::Serialize<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TArchive&);
// FUNCTION: SHH 0x106612b0 ??$XML_DeserializeText@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82618188
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x106613a0 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivityList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82613f28
template void TXMLPropertyFormatter::Serialize<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TArchive&);
// FUNCTION: SHH 0x10661e40 ??$XML_DeserializeText@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivityList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82615720
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10661f30 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826157e0
template void TXMLPropertyFormatter::Serialize<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x10663970 ??$XML_DeserializeText@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82618248
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10663a60 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z // FUNCTION: SHH360 0x825fde28
template void TXMLPropertyFormatter::Serialize<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TArchive&);
// FUNCTION: SHH 0x10663b80 ??$XML_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_ConstantsRecord@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x825fc078
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10663c70 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82613fd0
template void TXMLPropertyFormatter::Serialize<TAIXMLActionList>(char const*, TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x10664950 ??$XML_DeserializeText@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82615888
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionList>(char const*, TAIXMLActionList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10664a40 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x825fded8
template void TXMLPropertyFormatter::Serialize<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TArchive&);
// FUNCTION: SHH 0x10664b60 ??$XML_DeserializeText@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLAttributeSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x825fc138
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10664c50 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82614078
template void TXMLPropertyFormatter::Serialize<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TArchive&);
// FUNCTION: SHH 0x106651b0 ??$XML_ChildValue@E@TXMLPropertyFormatter@@QAEXPBDAAE@Z // FUNCTION: SHH360 0x825fcf28
template void TXMLPropertyFormatter::XML_ChildValue<unsigned char>(char const*, unsigned char&);
// FUNCTION: SHH 0x10665570 ??$XML_ChildValue@E@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAE@Z // FUNCTION: SHH360 0x825faa30
template void TXMLPropertyTextStreamWriter::XML_ChildValue<unsigned char>(TXMLPropertyFormatter&, char const*, unsigned char&);
// FUNCTION: SHH 0x10666360 ??$XML_DeserializeText@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLStimulusList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82615948
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10666450 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLSensorList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82615a08
template void TXMLPropertyFormatter::Serialize<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TArchive&);
// FUNCTION: SHH 0x10667ca0 ??$XML_DeserializeText@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLSensorList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82618308
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10667d90 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82612d60
template void TXMLPropertyFormatter::Serialize<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TArchive&);
// FUNCTION: SHH 0x106681d0 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLNavmeshFacePropGroup@@00@Z // FUNCTION: SHH360 0x8260eea0
template void TXMLPropertyFormatter::XML_Element<TXMLNavmeshFacePropGroup>(char const*, TXMLNavmeshFacePropGroup&, char const*, char const*);
// FUNCTION: SHH 0x10668390 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x8260a150
template void TXMLPropertyFormatter::XML_ElementList<TXMLNavmeshFacePropFlag>(char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x106684f0 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLNavmeshEdgePropGroup@@00@Z // FUNCTION: SHH360 0x8260efb0
template void TXMLPropertyFormatter::XML_Element<TXMLNavmeshEdgePropGroup>(char const*, TXMLNavmeshEdgePropGroup&, char const*, char const*);
// FUNCTION: SHH 0x10668690 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail. // FUNCTION: SHH360 0x8260a1f0
template void TXMLPropertyFormatter::XML_ElementList<TXMLNavmeshEdgePropFlag>(char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10669250 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshFacePropGroup@@11@Z // FUNCTION: SHH360 0x8260d5e0
template void TXMLPropertyTextStreamWriter::XML_Element<TXMLNavmeshFacePropGroup>(TXMLPropertyFormatter&, char const*, TXMLNavmeshFacePropGroup&, char const*, char const*);
// FUNCTION: SHH 0x10669540 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshEdgePropGroup@@11@Z // FUNCTION: SHH360 0x8260d8a0
template void TXMLPropertyTextStreamWriter::XML_Element<TXMLNavmeshEdgePropGroup>(TXMLPropertyFormatter&, char const*, TXMLNavmeshEdgePropGroup&, char const*, char const*);
// FUNCTION: SHH 0x10669a30 ??$XML_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82613510
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1066af00 ??$Deserialize@UTAIXMLActivitySetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivitySetList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82615ab0
template void TXMLPropertyFormatter::Deserialize<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066b260 ??$Deserialize@UTAIXMLActionSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionSetList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82615be0
template void TXMLPropertyFormatter::Deserialize<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066b5c0 ??$Deserialize@UTAIXMLGoalSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalSetList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82615d10
template void TXMLPropertyFormatter::Deserialize<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066b920 ??$Deserialize@UTAIXMLActivityList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivityList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82614498
template void TXMLPropertyFormatter::Deserialize<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066bc80 ??$Deserialize@UTAIXMLGoalList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82615e40
template void TXMLPropertyFormatter::Deserialize<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066bfc0 ??$Deserialize@UTAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_ConstantsRecord@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x825f9010
template void TXMLPropertyFormatter::Deserialize<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066c320 ??$Deserialize@UTAIXMLActionList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x826146f0
template void TXMLPropertyFormatter::Deserialize<TAIXMLActionList>(char const*, TAIXMLActionList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066c660 ??$Deserialize@UTAIXMLAttributeSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLAttributeSetList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x825f9140
template void TXMLPropertyFormatter::Deserialize<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066c9c0 ??$Deserialize@UTAIXMLStimulusList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLStimulusList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82614820
template void TXMLPropertyFormatter::Deserialize<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066cd20 ??$Deserialize@UTAIXMLSensorList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLSensorList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82615f70
template void TXMLPropertyFormatter::Deserialize<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066d070 ??$Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_NavMeshFlagsRecord@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82612df8
template void TXMLPropertyFormatter::Deserialize<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x106532b0 ??$SerializeValue@H@TXMLPropNodeLink@@QAEXABH@Z // FUNCTION: SHH360 0x825fe5c0
template void TXMLPropNodeLink::SerializeValue<int>(int const&);
// FUNCTION: SHH 0x106660f0 ??$SerializeValue@E@TXMLPropNodeLink@@QAEXABE@Z // FUNCTION: SHH360 0x825f6400
template void TXMLPropNodeLink::SerializeValue<unsigned char>(unsigned char const&);

inline void TAIXMLActivity::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x106520e0 // FUNCTION: SHH360 0x8260b920
{
	TXMLCustomFieldContainer::XML_Serialize(f);
	f.XML_Attr("Type", activityTypeName);
	if (f.XML_IsReading())
		eActivity = TAITools::ActivityNameToEnum(*activityTypeName);
	f.XML_ChildValue("Priority", nPriority);
	f.XML_ChildValue("UpdateRate", fUpdateRate);
	f.XML_ChildValue("Timeout", fTimeout);
}

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825ef380 ?XML_SerializationDelegate@@YAXAAUTString@@E@Z
// FUNCTION: SHH360 0x825ef398 ??0TAIXMLVector2@@QAA@XZ
// FUNCTION: SHH360 0x825ef3b0 ??0TAIXMLActionSetEntry@@QAA@XZ
// FUNCTION: SHH360 0x825ef3f0 ??0TAIXMLGoalSetEntry@@QAA@XZ
// FUNCTION: SHH360 0x825ef430 ??0TAIXMLActivitySetEntry@@QAA@XZ
// FUNCTION: SHH360 0x825ef470 ?Get_AttributeSetID@TAIAttributes@@QAAHXZ
// FUNCTION: SHH360 0x825ef478 ?GetNavMeshProps@TSurfaceEdgePropertyManager@@QBAABUTPropertyGroupList@1@XZ
// FUNCTION: SHH360 0x825ef480 ?GetRegisteredAIList@TAIMgr@@SAPAU?$TArray@PAUTAI@@@@XZ
// FUNCTION: SHH360 0x825ef490 ??0TXMLNavmeshFacePropFlag@@QAA@XZ
// FUNCTION: SHH360 0x825ef4c8 ??0TXMLNavmeshEdgePropFlag@@QAA@XZ
// FUNCTION: SHH360 0x825ef500 ?Set@?$TBitField@$0EA@@@QAAXII@Z
// FUNCTION: SHH360 0x825ef5a0 ?GetDivisor@?$THash@PAUTAIDB_ActionRecord@@@@QBAIXZ
// FUNCTION: SHH360 0x825ef5a8 ?Length@?$THash@PAUTAIDB_ActionRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825ef5b0 ?Length@?$THash@PAUTAIDB_StimulusRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825ef5b8 ?Length@?$THash@PAUTAIDB_SensorRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825ef5c0 ?Length@?$THash@PAUTAIDB_AttributeSetRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825ef5c8 ?Length@?$THash@PAUTAIDB_ActivitySetRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825ef5d0 ?Length@?$THash@PAUTAIDB_ActivityRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825ef5d8 ?second@iterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QBAAAPAUTAIDB_ActivitySetRecord@@XZ
// FUNCTION: SHH360 0x825ef5e8 ??9iterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef618 ?second@iterator@?$THash@PAUTAIDB_ActivityRecord@@@@QBAAAPAUTAIDB_ActivityRecord@@XZ
// FUNCTION: SHH360 0x825ef628 ??9iterator@?$THash@PAUTAIDB_ActivityRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef658 ?second@iterator@?$THash@PAUTAIDB_ActionRecord@@@@QBAAAPAUTAIDB_ActionRecord@@XZ
// FUNCTION: SHH360 0x825ef668 ??9iterator@?$THash@PAUTAIDB_ActionRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef698 ?second@iterator@?$THash@PAUTAIDB_StimulusRecord@@@@QBAAAPAUTAIDB_StimulusRecord@@XZ
// FUNCTION: SHH360 0x825ef6a8 ??9iterator@?$THash@PAUTAIDB_StimulusRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef6d8 ?second@iterator@?$THash@PAUTAIDB_SensorRecord@@@@QBAAAPAUTAIDB_SensorRecord@@XZ
// FUNCTION: SHH360 0x825ef6e8 ??9iterator@?$THash@PAUTAIDB_SensorRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef718 ?second@iterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QBAAAPAUTAIDB_ActionSetRecord@@XZ
// FUNCTION: SHH360 0x825ef728 ??9iterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef758 ?second@iterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QBAAAPAUTAIDB_GoalSetRecord@@XZ
// FUNCTION: SHH360 0x825ef768 ??9iterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef798 ?second@iterator@?$THash@PAUTAIDB_GoalRecord@@@@QBAAAPAUTAIDB_GoalRecord@@XZ
// FUNCTION: SHH360 0x825ef7a8 ??9iterator@?$THash@PAUTAIDB_GoalRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef7d8 ?second@iterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QBAAAPAUTAIDB_AttributeSetRecord@@XZ
// FUNCTION: SHH360 0x825ef7e8 ??9iterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x825ef818 ??0TXMLCustomField@@QAA@XZ
// FUNCTION: SHH360 0x825ef868 ??0iterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825ef918 ??0iterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825ef9c8 ??0iterator@?$THash@PAUTAIDB_ActionRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825efa78 ??0iterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825efb28 ??0iterator@?$THash@PAUTAIDB_SensorRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825efbd8 ??0iterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825efc88 ??0iterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825efd38 ??0iterator@?$THash@PAUTAIDB_GoalRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825efde8 ??0iterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x825eff10 ?Length@?$TArray@PAUTAIObjectBase@@@@QBAHXZ
// FUNCTION: SHH360 0x825eff18 ?Begin@?$TArray@PAUTAIObjectBase@@@@QAAPAPAUTAIObjectBase@@XZ
// FUNCTION: SHH360 0x825f0038 ?Length@?$TArray@UTXMLNavmeshFacePropFlag@@@@QBAHXZ
// FUNCTION: SHH360 0x825f00b8 ?Length@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QBAHXZ
// FUNCTION: SHH360 0x825f00c0 ??0?$TArray@UTAIXMLStimulusType@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0138 ?Length@?$TArray@UTAIXMLStimulusType@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0140 ?Length@?$TArray@UTAIXMLAttributeSetStanceData@@@@QBAHXZ
// FUNCTION: SHH360 0x825f01c0 ?Length@?$TArray@UTAIXMLActionSetEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x825f01c8 ??0?$TArray@UTAIXMLActionSet@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0240 ?Length@?$TArray@UTAIXMLActionSet@@@@QBAHXZ
// FUNCTION: SHH360 0x825f02c0 ?Length@?$TArray@UTAIXMLGoalSetEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x825f02c8 ??0?$TArray@UTAIXMLGoalSet@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0340 ?Length@?$TArray@UTAIXMLGoalSet@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0348 ??0?$TArray@UTAIXMLAction@@@@QAA@XZ
// FUNCTION: SHH360 0x825f03c0 ?Length@?$TArray@UTAIXMLAction@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0440 ?Length@?$TArray@UTAIXMLUseSensor@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0448 ??0?$TArray@UTAIXMLGoal@@@@QAA@XZ
// FUNCTION: SHH360 0x825f04c0 ?Length@?$TArray@UTAIXMLGoal@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0540 ?Length@?$TArray@UTAIXMLSensorStimulusType@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0548 ??0?$TArray@UTAIXMLSensor@@@@QAA@XZ
// FUNCTION: SHH360 0x825f05c0 ?Length@?$TArray@UTAIXMLSensor@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0640 ?Length@?$TArray@UTAIXMLActivitySetEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x825f06c0 ?Length@?$TArray@UTAIXMLActivitySet@@@@QBAHXZ
// FUNCTION: SHH360 0x825f06c8 ??0?$TArray@UTAIXMLActivity@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0740 ?Length@?$TArray@UTAIXMLActivity@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0748 ?Length@?$TArray@PAUTBaseProperty@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0750 ?Length@?$TArray@PAUTBasePropertyGroup@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0758 ?Length@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0760 ?Length@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QBAHXZ
// FUNCTION: SHH360 0x825f0858 ??0?$THash@PAUTAIDB_ActionRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f09a8 ??0?$THash@PAUTAIDB_StimulusRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0af8 ??0?$THash@PAUTAIDB_SensorRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0c48 ??0?$THash@PAUTAIDB_ActionSetRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0d98 ??0?$THash@PAUTAIDB_GoalRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f0ee8 ??0?$THash@PAUTAIDB_GoalSetRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f1038 ??0?$THash@PAUTAIDB_AttributeSetRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f1188 ??0?$THash@PAUTAIDB_ActivitySetRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f12d8 ??0?$THash@PAUTAIDB_ActivityRecord@@@@QAA@XZ
// FUNCTION: SHH360 0x825f1428 ?IsPtrType@?$type_utils@PAUTAIObjectBase@@@@SA_NXZ
// FUNCTION: SHH360 0x825f1430 ?IsInGlobalHeap@?$type_utils@PAUTAIObjectBase@@@@SA_NPBUTAIObjectBase@@@Z
// FUNCTION: SHH360 0x825f1438 ?IsPtrType@?$type_utils@W4EAIGoalType@@@@SA_NXZ
// FUNCTION: SHH360 0x825f1440 ?IsInGlobalHeap@?$type_utils@W4EAIGoalType@@@@SA_NABW4EAIGoalType@@@Z
// FUNCTION: SHH360 0x825f1448 ?IsPtrType@?$type_utils@W4EAIActivityType@@@@SA_NXZ
// FUNCTION: SHH360 0x825f1450 ?IsInGlobalHeap@?$type_utils@W4EAIActivityType@@@@SA_NABW4EAIActivityType@@@Z
// FUNCTION: SHH360 0x825f1458 ?End@?$TArray@PAUTAIObjectBase@@@@QAAPAPAUTAIObjectBase@@XZ
// FUNCTION: SHH360 0x825f1580 ?Begin@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAAPAUTXMLNavmeshFacePropFlag@@XZ
// FUNCTION: SHH360 0x825f1588 ?End@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAAPAUTXMLNavmeshFacePropFlag@@XZ
// FUNCTION: SHH360 0x825f1638 ?Begin@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAAPAUTXMLNavmeshEdgePropFlag@@XZ
// FUNCTION: SHH360 0x825f1640 ?End@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAAPAUTXMLNavmeshEdgePropFlag@@XZ
// FUNCTION: SHH360 0x825f16f0 ??$XML_ChildValue@E@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAE@Z
// FUNCTION: SHH360 0x825f1708 ??$XML_ChildValue@E@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAE@Z
// FUNCTION: SHH360 0x825f1720 ?Begin@?$TArray@UTAIXMLStimulusType@@@@QAAPAUTAIXMLStimulusType@@XZ
// FUNCTION: SHH360 0x825f1728 ?End@?$TArray@UTAIXMLStimulusType@@@@QAAPAUTAIXMLStimulusType@@XZ
// FUNCTION: SHH360 0x825f17d8 ?Begin@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAAPAUTAIXMLAttributeSetStanceData@@XZ
// FUNCTION: SHH360 0x825f17e0 ?End@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAAPAUTAIXMLAttributeSetStanceData@@XZ
// FUNCTION: SHH360 0x825f17f8 ?Begin@?$TArray@UTAIXMLActionSetEntry@@@@QAAPAUTAIXMLActionSetEntry@@XZ
// FUNCTION: SHH360 0x825f1800 ?End@?$TArray@UTAIXMLActionSetEntry@@@@QAAPAUTAIXMLActionSetEntry@@XZ
// FUNCTION: SHH360 0x825f18a0 ?Begin@?$TArray@UTAIXMLActionSet@@@@QAAPAUTAIXMLActionSet@@XZ
// FUNCTION: SHH360 0x825f18a8 ?End@?$TArray@UTAIXMLActionSet@@@@QAAPAUTAIXMLActionSet@@XZ
// FUNCTION: SHH360 0x825f1958 ?Begin@?$TArray@UTAIXMLGoalSetEntry@@@@QAAPAUTAIXMLGoalSetEntry@@XZ
// FUNCTION: SHH360 0x825f1960 ?End@?$TArray@UTAIXMLGoalSetEntry@@@@QAAPAUTAIXMLGoalSetEntry@@XZ
// FUNCTION: SHH360 0x825f1a00 ?Begin@?$TArray@UTAIXMLGoalSet@@@@QAAPAUTAIXMLGoalSet@@XZ
// FUNCTION: SHH360 0x825f1a08 ?End@?$TArray@UTAIXMLGoalSet@@@@QAAPAUTAIXMLGoalSet@@XZ
// FUNCTION: SHH360 0x825f1ab8 ?Begin@?$TArray@UTAIXMLAction@@@@QAAPAUTAIXMLAction@@XZ
// FUNCTION: SHH360 0x825f1ac0 ?End@?$TArray@UTAIXMLAction@@@@QAAPAUTAIXMLAction@@XZ
// FUNCTION: SHH360 0x825f1b70 ?Begin@?$TArray@UTAIXMLUseSensor@@@@QAAPAUTAIXMLUseSensor@@XZ
// FUNCTION: SHH360 0x825f1b78 ?End@?$TArray@UTAIXMLUseSensor@@@@QAAPAUTAIXMLUseSensor@@XZ
// FUNCTION: SHH360 0x825f1c18 ?Begin@?$TArray@UTAIXMLGoal@@@@QAAPAUTAIXMLGoal@@XZ
// FUNCTION: SHH360 0x825f1c20 ?End@?$TArray@UTAIXMLGoal@@@@QAAPAUTAIXMLGoal@@XZ
// FUNCTION: SHH360 0x825f1cc0 ?Begin@?$TArray@UTAIXMLSensorStimulusType@@@@QAAPAUTAIXMLSensorStimulusType@@XZ
// FUNCTION: SHH360 0x825f1cc8 ?End@?$TArray@UTAIXMLSensorStimulusType@@@@QAAPAUTAIXMLSensorStimulusType@@XZ
// FUNCTION: SHH360 0x825f1d68 ?Begin@?$TArray@UTAIXMLSensor@@@@QAAPAUTAIXMLSensor@@XZ
// FUNCTION: SHH360 0x825f1d70 ?End@?$TArray@UTAIXMLSensor@@@@QAAPAUTAIXMLSensor@@XZ
// FUNCTION: SHH360 0x825f1e10 ?Begin@?$TArray@UTAIXMLActivitySetEntry@@@@QAAPAUTAIXMLActivitySetEntry@@XZ
// FUNCTION: SHH360 0x825f1e18 ?End@?$TArray@UTAIXMLActivitySetEntry@@@@QAAPAUTAIXMLActivitySetEntry@@XZ
// FUNCTION: SHH360 0x825f1eb8 ?Begin@?$TArray@UTAIXMLActivitySet@@@@QAAPAUTAIXMLActivitySet@@XZ
// FUNCTION: SHH360 0x825f1ec0 ?End@?$TArray@UTAIXMLActivitySet@@@@QAAPAUTAIXMLActivitySet@@XZ
// FUNCTION: SHH360 0x825f1f70 ?Begin@?$TArray@UTAIXMLActivity@@@@QAAPAUTAIXMLActivity@@XZ
// FUNCTION: SHH360 0x825f1f78 ?End@?$TArray@UTAIXMLActivity@@@@QAAPAUTAIXMLActivity@@XZ
// FUNCTION: SHH360 0x825f2128 ?Begin@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAAPAUTDBInterestPointType@TAIDB_ConstantsRecord@@XZ
// FUNCTION: SHH360 0x825f2130 ?End@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAAPAUTDBInterestPointType@TAIDB_ConstantsRecord@@XZ
// FUNCTION: SHH360 0x825f2148 ?Begin@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAAPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@XZ
// FUNCTION: SHH360 0x825f2150 ?End@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAAPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@XZ
// FUNCTION: SHH360 0x825f2168 ?Begin@?$TArray@W4EAIGoalType@@@@QAAPAW4EAIGoalType@@XZ
// FUNCTION: SHH360 0x825f2170 ?Begin@?$TArray@W4EAIActivityType@@@@QAAPAW4EAIActivityType@@XZ
// FUNCTION: SHH360 0x825f28c8 ??1TAIXMLAttributeSetStanceData@@QAA@XZ
// FUNCTION: SHH360 0x825f2910 ??0TAIXMLUseSensor@@QAA@XZ
// FUNCTION: SHH360 0x825f2948 ??0TAIXMLSensorStimulusType@@QAA@XZ
// FUNCTION: SHH360 0x825f2998 ??0iterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f29a8 ??0iterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f29b8 ??0iterator@?$THash@PAUTAIDB_ActionRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f29c8 ??0iterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f29d8 ??0iterator@?$THash@PAUTAIDB_SensorRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f29e8 ??0iterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f29f8 ??0iterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f2a08 ??0iterator@?$THash@PAUTAIDB_GoalRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f2a18 ??0iterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x825f2a28 ?IsPtrType@?$type_utils@UTXMLNavmeshFacePropFlag@@@@SA_NXZ
// FUNCTION: SHH360 0x825f2a30 ?IsInGlobalHeap@?$type_utils@UTXMLNavmeshFacePropFlag@@@@SA_NABUTXMLNavmeshFacePropFlag@@@Z
// FUNCTION: SHH360 0x825f2a38 ?IsPtrType@?$type_utils@UTXMLNavmeshEdgePropFlag@@@@SA_NXZ
// FUNCTION: SHH360 0x825f2a40 ?IsInGlobalHeap@?$type_utils@UTXMLNavmeshEdgePropFlag@@@@SA_NABUTXMLNavmeshEdgePropFlag@@@Z
// FUNCTION: SHH360 0x825f2a70 ??$DestroyOpt@PAPAUTAIObjectBase@@@detail@opt@@YAXPAPAUTAIObjectBase@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825f2a78 ??$XML_SerializationDelegate@UTAIXMLActivity@@@@YAXAAUTAIXMLActivity@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x825f2a88 ?Length@?$TArray@W4EAIGoalType@@@@QBAHXZ
// FUNCTION: SHH360 0x825f2ab8 ??$DestroyOpt@PAW4EAIGoalType@@@detail@opt@@YAXPAW4EAIGoalType@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f2ac0 ?Length@?$TArray@W4EAIActivityType@@@@QBAHXZ
// FUNCTION: SHH360 0x825f2af0 ??$DestroyOpt@PAW4EAIActivityType@@@detail@opt@@YAXPAW4EAIActivityType@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f3a18 ??_GTXMLNavmeshFacePropFlag@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3a68 ??_GTXMLNavmeshEdgePropFlag@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3ab8 ??_GTAIXMLAttributeSetStanceData@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3b18 ??0TAIXMLActionSetEntry@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825f3b48 ??_GTAIXMLActionSetEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3b98 ??0TAIXMLGoalSetEntry@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825f3bc8 ??_GTAIXMLGoalSetEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3c18 ??0TAIXMLUseSensor@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825f3c48 ??_GTAIXMLUseSensor@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3c98 ??0TAIXMLSensorStimulusType@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825f3cc8 ??_GTAIXMLSensorStimulusType@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3d18 ??0TAIXMLActivitySetEntry@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825f3d48 ??_GTAIXMLActivitySetEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3d98 ??_GTDBInterestPointType@TAIDB_ConstantsRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3df0 ??_GTDBAggressionLevel@TAIDB_ConstantsRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x825f3e48 ??$UninitializedCopyOpt@PAPAUTAIObjectBase@@PAPAU1@@detail@opt@@YAXPAPAUTAIObjectBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825f3e70 ?Back@?$TArray@UTXMLCustomField@@@@QAAAAUTXMLCustomField@@XZ
// FUNCTION: SHH360 0x825f3ee0 ?Back@?$TArray@UTAIXMLStimulusType@@@@QAAAAUTAIXMLStimulusType@@XZ
// FUNCTION: SHH360 0x825f3ef0 ?Back@?$TArray@UTAIXMLActionSetEntry@@@@QAAAAUTAIXMLActionSetEntry@@XZ
// FUNCTION: SHH360 0x825f3f00 ?Back@?$TArray@UTAIXMLActionSet@@@@QAAAAUTAIXMLActionSet@@XZ
// FUNCTION: SHH360 0x825f3f10 ?Back@?$TArray@UTAIXMLGoalSetEntry@@@@QAAAAUTAIXMLGoalSetEntry@@XZ
// FUNCTION: SHH360 0x825f3f20 ?Back@?$TArray@UTAIXMLGoalSet@@@@QAAAAUTAIXMLGoalSet@@XZ
// FUNCTION: SHH360 0x825f3f30 ?Back@?$TArray@UTAIXMLAction@@@@QAAAAUTAIXMLAction@@XZ
// FUNCTION: SHH360 0x825f3f40 ?Back@?$TArray@UTAIXMLUseSensor@@@@QAAAAUTAIXMLUseSensor@@XZ
// FUNCTION: SHH360 0x825f3f50 ?Back@?$TArray@UTAIXMLGoal@@@@QAAAAUTAIXMLGoal@@XZ
// FUNCTION: SHH360 0x825f3f60 ?Back@?$TArray@UTAIXMLSensorStimulusType@@@@QAAAAUTAIXMLSensorStimulusType@@XZ
// FUNCTION: SHH360 0x825f3f70 ?Back@?$TArray@UTAIXMLSensor@@@@QAAAAUTAIXMLSensor@@XZ
// FUNCTION: SHH360 0x825f3f80 ?Back@?$TArray@UTAIXMLActivitySetEntry@@@@QAAAAUTAIXMLActivitySetEntry@@XZ
// FUNCTION: SHH360 0x825f3f90 ?Back@?$TArray@UTAIXMLActivitySet@@@@QAAAAUTAIXMLActivitySet@@XZ
// FUNCTION: SHH360 0x825f3fa0 ?Back@?$TArray@UTAIXMLActivity@@@@QAAAAUTAIXMLActivity@@XZ
// FUNCTION: SHH360 0x825f3fb0 ??4TXMLNavmeshFacePropFlag@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825f3fe0 ??4TXMLNavmeshEdgePropFlag@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825f4010 ??4TAIXMLActionSetEntry@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825f4040 ??4TAIXMLGoalSetEntry@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825f4070 ??4TAIXMLUseSensor@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825f40a0 ??4TAIXMLSensorStimulusType@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825f40d0 ??4TAIXMLActivitySetEntry@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825f4100 ?IsPtrType@?$type_utils@UTAIXMLStimulusType@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4108 ?IsInGlobalHeap@?$type_utils@UTAIXMLStimulusType@@@@SA_NABUTAIXMLStimulusType@@@Z
// FUNCTION: SHH360 0x825f4110 ?IsPtrType@?$type_utils@UTAIXMLActionSetEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4118 ?IsInGlobalHeap@?$type_utils@UTAIXMLActionSetEntry@@@@SA_NABUTAIXMLActionSetEntry@@@Z
// FUNCTION: SHH360 0x825f4120 ?IsPtrType@?$type_utils@UTAIXMLActionSet@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4128 ?IsInGlobalHeap@?$type_utils@UTAIXMLActionSet@@@@SA_NABUTAIXMLActionSet@@@Z
// FUNCTION: SHH360 0x825f4130 ?IsPtrType@?$type_utils@UTAIXMLGoalSetEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4138 ?IsInGlobalHeap@?$type_utils@UTAIXMLGoalSetEntry@@@@SA_NABUTAIXMLGoalSetEntry@@@Z
// FUNCTION: SHH360 0x825f4140 ?IsPtrType@?$type_utils@UTAIXMLGoalSet@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4148 ?IsInGlobalHeap@?$type_utils@UTAIXMLGoalSet@@@@SA_NABUTAIXMLGoalSet@@@Z
// FUNCTION: SHH360 0x825f4150 ?IsPtrType@?$type_utils@UTAIXMLAction@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4158 ?IsInGlobalHeap@?$type_utils@UTAIXMLAction@@@@SA_NABUTAIXMLAction@@@Z
// FUNCTION: SHH360 0x825f4160 ?IsPtrType@?$type_utils@UTAIXMLUseSensor@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4168 ?IsInGlobalHeap@?$type_utils@UTAIXMLUseSensor@@@@SA_NABUTAIXMLUseSensor@@@Z
// FUNCTION: SHH360 0x825f4170 ?IsPtrType@?$type_utils@UTAIXMLGoal@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4178 ?IsInGlobalHeap@?$type_utils@UTAIXMLGoal@@@@SA_NABUTAIXMLGoal@@@Z
// FUNCTION: SHH360 0x825f4180 ?IsPtrType@?$type_utils@UTAIXMLSensorStimulusType@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4188 ?IsInGlobalHeap@?$type_utils@UTAIXMLSensorStimulusType@@@@SA_NABUTAIXMLSensorStimulusType@@@Z
// FUNCTION: SHH360 0x825f4190 ?IsPtrType@?$type_utils@UTAIXMLSensor@@@@SA_NXZ
// FUNCTION: SHH360 0x825f4198 ?IsInGlobalHeap@?$type_utils@UTAIXMLSensor@@@@SA_NABUTAIXMLSensor@@@Z
// FUNCTION: SHH360 0x825f41a0 ?IsPtrType@?$type_utils@UTAIXMLActivitySetEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x825f41a8 ?IsInGlobalHeap@?$type_utils@UTAIXMLActivitySetEntry@@@@SA_NABUTAIXMLActivitySetEntry@@@Z
// FUNCTION: SHH360 0x825f41b0 ?IsPtrType@?$type_utils@UTAIXMLActivitySet@@@@SA_NXZ
// FUNCTION: SHH360 0x825f41b8 ?IsInGlobalHeap@?$type_utils@UTAIXMLActivitySet@@@@SA_NABUTAIXMLActivitySet@@@Z
// FUNCTION: SHH360 0x825f41c0 ?IsPtrType@?$type_utils@UTAIXMLActivity@@@@SA_NXZ
// FUNCTION: SHH360 0x825f41c8 ?IsInGlobalHeap@?$type_utils@UTAIXMLActivity@@@@SA_NABUTAIXMLActivity@@@Z
// FUNCTION: SHH360 0x825f41d0 ??$MoveOpt@PAUTAIObjectBase@@@detail@opt@@YAXPAPAUTAIObjectBase@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825f4420 ??$placement_new@W4EAIGoalType@@W41@@@YAPAW4EAIGoalType@@PAXABW40@@Z
// FUNCTION: SHH360 0x825f4440 ??$placement_new@W4EAIActivityType@@W41@@@YAPAW4EAIActivityType@@PAXABW40@@Z
// FUNCTION: SHH360 0x825f4460 ??$placement_new@UTXMLNavmeshFacePropFlag@@U1@@@YAPAUTXMLNavmeshFacePropFlag@@PAXABU0@@Z
// FUNCTION: SHH360 0x825f4490 ??$placement_new@UTXMLNavmeshEdgePropFlag@@U1@@@YAPAUTXMLNavmeshEdgePropFlag@@PAXABU0@@Z
// FUNCTION: SHH360 0x825f44c0 ?Begin@?$TArray@UTAIXMLActionSetEntry@@@@QBAPBUTAIXMLActionSetEntry@@XZ
// FUNCTION: SHH360 0x825f44c8 ?End@?$TArray@UTAIXMLActionSetEntry@@@@QBAPBUTAIXMLActionSetEntry@@XZ
// FUNCTION: SHH360 0x825f44e0 ?Begin@?$TArray@UTAIXMLGoalSetEntry@@@@QBAPBUTAIXMLGoalSetEntry@@XZ
// FUNCTION: SHH360 0x825f44e8 ?End@?$TArray@UTAIXMLGoalSetEntry@@@@QBAPBUTAIXMLGoalSetEntry@@XZ
// FUNCTION: SHH360 0x825f4500 ?Begin@?$TArray@UTAIXMLUseSensor@@@@QBAPBUTAIXMLUseSensor@@XZ
// FUNCTION: SHH360 0x825f4508 ?End@?$TArray@UTAIXMLUseSensor@@@@QBAPBUTAIXMLUseSensor@@XZ
// FUNCTION: SHH360 0x825f4520 ?Begin@?$TArray@UTAIXMLSensorStimulusType@@@@QBAPBUTAIXMLSensorStimulusType@@XZ
// FUNCTION: SHH360 0x825f4528 ?End@?$TArray@UTAIXMLSensorStimulusType@@@@QBAPBUTAIXMLSensorStimulusType@@XZ
// FUNCTION: SHH360 0x825f4540 ?Begin@?$TArray@UTAIXMLActivitySetEntry@@@@QBAPBUTAIXMLActivitySetEntry@@XZ
// FUNCTION: SHH360 0x825f4548 ?End@?$TArray@UTAIXMLActivitySetEntry@@@@QBAPBUTAIXMLActivitySetEntry@@XZ
// FUNCTION: SHH360 0x825f4560 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4578 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4590 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f45a8 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f45c0 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f45d8 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f45f0 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4608 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4620 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4638 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4650 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4668 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4680 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f4698 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f46b0 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825f46c8 ??$placement_new@UTAIXMLActionSetEntry@@U1@@@YAPAUTAIXMLActionSetEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x825f4718 ??$placement_new@UTAIXMLGoalSetEntry@@U1@@@YAPAUTAIXMLGoalSetEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x825f4768 ??$placement_new@UTAIXMLUseSensor@@U1@@@YAPAUTAIXMLUseSensor@@PAXABU0@@Z
// FUNCTION: SHH360 0x825f47b8 ??$placement_new@UTAIXMLSensorStimulusType@@U1@@@YAPAUTAIXMLSensorStimulusType@@PAXABU0@@Z
// FUNCTION: SHH360 0x825f4808 ??$placement_new@UTAIXMLActivitySetEntry@@U1@@@YAPAUTAIXMLActivitySetEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x825f4858 ??$Deserialize@UTAIXMLActivitySetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4870 ??$Deserialize@UTAIXMLActivitySetList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4888 ??$Deserialize@UTAIXMLActivitySetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f48a0 ??$Deserialize@UTAIXMLActionSetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f48b8 ??$Deserialize@UTAIXMLActionSetList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f48d0 ??$Deserialize@UTAIXMLActionSetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f48e8 ??$Deserialize@UTAIXMLGoalSetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4900 ??$Deserialize@UTAIXMLGoalSetList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4918 ??$Deserialize@UTAIXMLGoalSetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4930 ??$Deserialize@UTAIXMLActivityList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4948 ??$Deserialize@UTAIXMLActivityList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4960 ??$Deserialize@UTAIXMLActivityList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4978 ??$Deserialize@UTAIXMLGoalList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4990 ??$Deserialize@UTAIXMLGoalList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f49a8 ??$Deserialize@UTAIXMLGoalList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f49c0 ??$Deserialize@UTAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f49d8 ??$Deserialize@UTAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f49f0 ??$Deserialize@UTAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4a08 ??$Deserialize@UTAIXMLActionList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4a20 ??$Deserialize@UTAIXMLActionList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4a38 ??$Deserialize@UTAIXMLActionList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4a50 ??$Deserialize@UTAIXMLAttributeSetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4a68 ??$Deserialize@UTAIXMLAttributeSetList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4a80 ??$Deserialize@UTAIXMLAttributeSetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4a98 ??$Deserialize@UTAIXMLStimulusList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4ab0 ??$Deserialize@UTAIXMLStimulusList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4ac8 ??$Deserialize@UTAIXMLStimulusList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4ae0 ??$Deserialize@UTAIXMLSensorList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4af8 ??$Deserialize@UTAIXMLSensorList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4b10 ??$Deserialize@UTAIXMLSensorList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4b28 ??$Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4b40 ??$Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4b58 ??$Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f4bb8 ??0?$TBitField@$0EA@@@QAA@XZ
// FUNCTION: SHH360 0x825f51e0 ??A?$TArray@UTXMLCustomField@@@@QAAAAUTXMLCustomField@@H@Z
// FUNCTION: SHH360 0x825f51e8 ??A?$TArray@UTXMLNavmeshFacePropFlag@@@@QAAAAUTXMLNavmeshFacePropFlag@@H@Z
// FUNCTION: SHH360 0x825f51f0 ??A?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAAAAUTXMLNavmeshEdgePropFlag@@H@Z
// FUNCTION: SHH360 0x825f51f8 ??A?$TArray@UTAIXMLStimulusType@@@@QAAAAUTAIXMLStimulusType@@H@Z
// FUNCTION: SHH360 0x825f5200 ??A?$TArray@UTAIXMLActionSetEntry@@@@QAAAAUTAIXMLActionSetEntry@@H@Z
// FUNCTION: SHH360 0x825f5208 ??A?$TArray@UTAIXMLActionSet@@@@QAAAAUTAIXMLActionSet@@H@Z
// FUNCTION: SHH360 0x825f5210 ??A?$TArray@UTAIXMLGoalSetEntry@@@@QAAAAUTAIXMLGoalSetEntry@@H@Z
// FUNCTION: SHH360 0x825f5218 ??A?$TArray@UTAIXMLGoalSet@@@@QAAAAUTAIXMLGoalSet@@H@Z
// FUNCTION: SHH360 0x825f5220 ??A?$TArray@UTAIXMLAction@@@@QAAAAUTAIXMLAction@@H@Z
// FUNCTION: SHH360 0x825f5228 ??A?$TArray@UTAIXMLUseSensor@@@@QAAAAUTAIXMLUseSensor@@H@Z
// FUNCTION: SHH360 0x825f5230 ??A?$TArray@UTAIXMLGoal@@@@QAAAAUTAIXMLGoal@@H@Z
// FUNCTION: SHH360 0x825f5238 ??A?$TArray@UTAIXMLSensorStimulusType@@@@QAAAAUTAIXMLSensorStimulusType@@H@Z
// FUNCTION: SHH360 0x825f5240 ??A?$TArray@UTAIXMLSensor@@@@QAAAAUTAIXMLSensor@@H@Z
// FUNCTION: SHH360 0x825f5248 ??A?$TArray@UTAIXMLActivitySetEntry@@@@QAAAAUTAIXMLActivitySetEntry@@H@Z
// FUNCTION: SHH360 0x825f5250 ??A?$TArray@UTAIXMLActivitySet@@@@QAAAAUTAIXMLActivitySet@@H@Z
// FUNCTION: SHH360 0x825f5258 ??A?$TArray@UTAIXMLActivity@@@@QAAAAUTAIXMLActivity@@H@Z
// FUNCTION: SHH360 0x825f5260 ??A?$TArray@PAUTBaseProperty@@@@QBAABQAUTBaseProperty@@H@Z
// FUNCTION: SHH360 0x825f5268 ??A?$TArray@PAUTBasePropertyGroup@@@@QBAABQAUTBasePropertyGroup@@H@Z
// FUNCTION: SHH360 0x825f5fa8 ??$Destroy@PAPAUTAIObjectBase@@@opt@@YAXPAPAUTAIObjectBase@@0@Z
// FUNCTION: SHH360 0x825f5fb0 ?Back@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAAAAUTXMLNavmeshFacePropFlag@@XZ
// FUNCTION: SHH360 0x825f5fc0 ?Back@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAAAAUTXMLNavmeshEdgePropFlag@@XZ
// FUNCTION: SHH360 0x825f60b8 ?End@?$TArray@W4EAIGoalType@@@@QAAPAW4EAIGoalType@@XZ
// FUNCTION: SHH360 0x825f60d0 ??$Destroy@PAW4EAIGoalType@@@opt@@YAXPAW4EAIGoalType@@0@Z
// FUNCTION: SHH360 0x825f60d8 ?End@?$TArray@W4EAIActivityType@@@@QAAPAW4EAIActivityType@@XZ
// FUNCTION: SHH360 0x825f60f0 ??$Destroy@PAW4EAIActivityType@@@opt@@YAXPAW4EAIActivityType@@0@Z
// FUNCTION: SHH360 0x825f60f8 ?Purge@?$THash@PAUTAIDB_ActionRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f6138 ?Purge@?$THash@PAUTAIDB_StimulusRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f6178 ?Purge@?$THash@PAUTAIDB_SensorRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f61b8 ?Purge@?$THash@PAUTAIDB_ActionSetRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f61f8 ?Purge@?$THash@PAUTAIDB_GoalRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f6238 ?Purge@?$THash@PAUTAIDB_GoalSetRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f6278 ?Purge@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f62b8 ?Purge@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f62f8 ?Purge@?$THash@PAUTAIDB_ActivityRecord@@@@QAAXXZ
// FUNCTION: SHH360 0x825f6338 ??$UninitializedCopy@PAPAUTAIObjectBase@@PAPAU1@@opt@@YAXPAPAUTAIObjectBase@@00@Z
// FUNCTION: SHH360 0x825f6360 ??$DestroyOpt@PAUTXMLNavmeshFacePropFlag@@@detail@opt@@YAXPAUTXMLNavmeshFacePropFlag@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f63b0 ??$DestroyOpt@PAUTXMLNavmeshEdgePropFlag@@@detail@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f64c0 ??$DestroyOpt@PAUTAIXMLAttributeSetStanceData@@@detail@opt@@YAXPAUTAIXMLAttributeSetStanceData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6518 ??$DestroyOpt@PAUTAIXMLActionSetEntry@@@detail@opt@@YAXPAUTAIXMLActionSetEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6568 ??$DestroyOpt@PAUTAIXMLGoalSetEntry@@@detail@opt@@YAXPAUTAIXMLGoalSetEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f65b8 ??$DestroyOpt@PAUTAIXMLUseSensor@@@detail@opt@@YAXPAUTAIXMLUseSensor@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6608 ??$DestroyOpt@PAUTAIXMLSensorStimulusType@@@detail@opt@@YAXPAUTAIXMLSensorStimulusType@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6658 ??$DestroyOpt@PAUTAIXMLActivitySetEntry@@@detail@opt@@YAXPAUTAIXMLActivitySetEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f66a8 ??$DestroyOpt@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@@detail@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f66f8 ??$DestroyOpt@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@@detail@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6748 ??$Move@PAPAUTAIObjectBase@@PAPAU1@@opt@@YAXPAPAUTAIObjectBase@@00@Z
// FUNCTION: SHH360 0x825f6810 ??$UninitializedCopyOpt@PAW4EAIGoalType@@PAW41@@detail@opt@@YAXPAW4EAIGoalType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f68e8 ??$UninitializedCopyOpt@PAW4EAIActivityType@@PAW41@@detail@opt@@YAXPAW4EAIActivityType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6918 ??$UninitializedCopyOpt@PAUTXMLNavmeshFacePropFlag@@PAU1@@detail@opt@@YAXPAUTXMLNavmeshFacePropFlag@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6958 ??$UninitializedCopyOpt@PAUTXMLNavmeshEdgePropFlag@@PAU1@@detail@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6998 ??$MoveOpt@PAW4EAIGoalType@@PAW41@@detail@opt@@YAXPAW4EAIGoalType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f69c8 ??$MoveOpt@PAW4EAIActivityType@@PAW41@@detail@opt@@YAXPAW4EAIActivityType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f69f8 ??$MoveOpt@PAUTXMLNavmeshFacePropFlag@@PAU1@@detail@opt@@YAXPAUTXMLNavmeshFacePropFlag@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6a58 ??$MoveOpt@PAUTXMLNavmeshEdgePropFlag@@PAU1@@detail@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6ab8 ??$UninitializedCopyOpt@PAUTAIXMLActionSetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLActionSetEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6b60 ??$UninitializedCopyOpt@PAUTAIXMLGoalSetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLGoalSetEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6c08 ??$UninitializedCopyOpt@PAUTAIXMLUseSensor@@PAU1@@detail@opt@@YAXPAUTAIXMLUseSensor@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6cb0 ??$UninitializedCopyOpt@PAUTAIXMLSensorStimulusType@@PAU1@@detail@opt@@YAXPAUTAIXMLSensorStimulusType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6d58 ??$UninitializedCopyOpt@PAUTAIXMLActivitySetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLActivitySetEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825f6e00 ??$Deserialize@UTAIDB_ConstantsRecord@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f6e70 ??$Deserialize@UTAIXMLAttributeSetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825f6ee0 ?XML_DeserializationDelegate@@YAXAAEABUTString@@@Z
// FUNCTION: SHH360 0x825f6ee8 ?begin@?$THash@PAUTAIDB_ActionRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f6f30 ?end@?$THash@PAUTAIDB_ActionRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f6f78 ?begin@?$THash@PAUTAIDB_StimulusRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f6fc0 ?end@?$THash@PAUTAIDB_StimulusRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7008 ?begin@?$THash@PAUTAIDB_SensorRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7050 ?end@?$THash@PAUTAIDB_SensorRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7098 ?begin@?$THash@PAUTAIDB_ActionSetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f70e0 ?end@?$THash@PAUTAIDB_ActionSetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7128 ?begin@?$THash@PAUTAIDB_GoalRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7170 ?end@?$THash@PAUTAIDB_GoalRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f71b8 ?begin@?$THash@PAUTAIDB_GoalSetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7200 ?end@?$THash@PAUTAIDB_GoalSetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7248 ?begin@?$THash@PAUTAIDB_AttributeSetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7290 ?end@?$THash@PAUTAIDB_AttributeSetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f72d8 ?begin@?$THash@PAUTAIDB_ActivitySetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7320 ?end@?$THash@PAUTAIDB_ActivitySetRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f7368 ?begin@?$THash@PAUTAIDB_ActivityRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f73b0 ?end@?$THash@PAUTAIDB_ActivityRecord@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x825f8308 ??$DeserializeValue@E@TXMLPropNodeLink@@QBA_NAAE@Z
// FUNCTION: SHH360 0x825f8358 ??$UninitializedCopy@PAW4EAIGoalType@@PAW41@@opt@@YAXPAW4EAIGoalType@@00@Z
// FUNCTION: SHH360 0x825f8388 ??$UninitializedCopy@PAW4EAIActivityType@@PAW41@@opt@@YAXPAW4EAIActivityType@@00@Z
// FUNCTION: SHH360 0x825f84a0 ??$UninitializedCopy@PAUTXMLNavmeshFacePropFlag@@PAU1@@opt@@YAXPAUTXMLNavmeshFacePropFlag@@00@Z
// FUNCTION: SHH360 0x825f85d0 ??$UninitializedCopy@PAUTXMLNavmeshEdgePropFlag@@PAU1@@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@00@Z
// FUNCTION: SHH360 0x825f8a00 ??$Move@PAW4EAIGoalType@@PAW41@@opt@@YAXPAW4EAIGoalType@@00@Z
// FUNCTION: SHH360 0x825f8a30 ??$Move@PAW4EAIActivityType@@PAW41@@opt@@YAXPAW4EAIActivityType@@00@Z
// FUNCTION: SHH360 0x825f8b10 ??$Move@PAUTAIXMLActionSetEntry@@PAU1@@opt@@YAXPAUTAIXMLActionSetEntry@@00@Z
// FUNCTION: SHH360 0x825f8b90 ??$Move@PAUTAIXMLGoalSetEntry@@PAU1@@opt@@YAXPAUTAIXMLGoalSetEntry@@00@Z
// FUNCTION: SHH360 0x825f8c10 ??$Move@PAUTAIXMLUseSensor@@PAU1@@opt@@YAXPAUTAIXMLUseSensor@@00@Z
// FUNCTION: SHH360 0x825f8c90 ??$Move@PAUTAIXMLSensorStimulusType@@PAU1@@opt@@YAXPAUTAIXMLSensorStimulusType@@00@Z
// FUNCTION: SHH360 0x825f8d10 ??$Move@PAUTAIXMLActivitySetEntry@@PAU1@@opt@@YAXPAUTAIXMLActivitySetEntry@@00@Z
// FUNCTION: SHH360 0x825f93f0 ??1TAIDB_ActivitySetRecord@@QAA@XZ
// FUNCTION: SHH360 0x825f9428 ??1TAIDB_ActionSetRecord@@QAA@XZ
// FUNCTION: SHH360 0x825f9460 ??1TAIDB_GoalSetRecord@@QAA@XZ
// FUNCTION: SHH360 0x825f9498 ?Erase@?$TArray@PAUTAIObjectBase@@@@QAAXPAPAUTAIObjectBase@@@Z
// FUNCTION: SHH360 0x825fa9d8 ??$XML_ChildValue@E@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAE@Z
// FUNCTION: SHH360 0x825fc3c8 ??0TAIXMLActionSetActionList@@QAA@XZ
// FUNCTION: SHH360 0x825fc428 ??0TAIXMLGoalSetGoalList@@QAA@XZ
// FUNCTION: SHH360 0x825fc488 ??0TAIXMLUseSensorsList@@QAA@XZ
// FUNCTION: SHH360 0x825fc4e8 ??0TAIXMLSensorStimulusTypeList@@QAA@XZ
// FUNCTION: SHH360 0x825fc540 ??1TAIXMLSensorStimulusTypeList@@QAA@XZ
// FUNCTION: SHH360 0x825fc548 ??0TAIXMLActivitySetActivityList@@QAA@XZ
// FUNCTION: SHH360 0x825fc5b0 ??0TXMLNavmeshFacePropGroup@@QAA@XZ
// FUNCTION: SHH360 0x825fc658 ??0TXMLNavmeshEdgePropGroup@@QAA@XZ
// FUNCTION: SHH360 0x825fc6b8 ??_GTAIDB_ActivitySetRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x825fc718 ??_GTAIDB_ActionSetRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x825fc778 ??_GTAIDB_GoalSetRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x825fd228 ?Reserve@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAAXH@Z
// FUNCTION: SHH360 0x825fd2e8 ?Reserve@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAAXH@Z
// FUNCTION: SHH360 0x825fd450 ?Reserve@?$TArray@UTAIXMLActionSetEntry@@@@QAAXH@Z
// FUNCTION: SHH360 0x825fd510 ?Reserve@?$TArray@UTAIXMLGoalSetEntry@@@@QAAXH@Z
// FUNCTION: SHH360 0x825fd5d0 ?Reserve@?$TArray@UTAIXMLUseSensor@@@@QAAXH@Z
// FUNCTION: SHH360 0x825fd690 ?Reserve@?$TArray@UTAIXMLSensorStimulusType@@@@QAAXH@Z
// FUNCTION: SHH360 0x825fd750 ?Reserve@?$TArray@UTAIXMLActivitySetEntry@@@@QAAXH@Z
// FUNCTION: SHH360 0x825fd768 ??_GTAIXMLActionSet@@QAAPAXI@Z
// FUNCTION: SHH360 0x825fd7c8 ??_GTAIXMLGoalSet@@QAAPAXI@Z
// FUNCTION: SHH360 0x825fd828 ??_GTAIXMLActivitySet@@QAAPAXI@Z
// FUNCTION: SHH360 0x825fe128 ??0TAIXMLActionSet@@QAA@XZ
// FUNCTION: SHH360 0x825fe1a8 ??0TAIXMLGoalSet@@QAA@XZ
// FUNCTION: SHH360 0x825fe488 ??0TAIXMLActivitySet@@QAA@XZ
// FUNCTION: SHH360 0x825fe590 ??$XML_ChildValue@H@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAH@Z
// FUNCTION: SHH360 0x825fe5a8 ??$XML_ChildValue@H@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAH@Z
// FUNCTION: SHH360 0x825fe680 ??$DeserializeValue@H@TXMLPropNodeLink@@QBA_NAAH@Z
// FUNCTION: SHH360 0x825fe6d0 ??$XML_ChildValue@H@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAH@Z
// FUNCTION: SHH360 0x825fed10 ??1TAIDB_StimulusRecord@@QAA@XZ
// FUNCTION: SHH360 0x825ff708 ?AddAndGet@?$TArray@UTXMLCustomField@@@@QAAAAUTXMLCustomField@@ABU2@@Z
// FUNCTION: SHH360 0x825ff8e8 ?AddAndGet@?$TArray@UTAIXMLActionSetEntry@@@@QAAAAUTAIXMLActionSetEntry@@ABU2@@Z
// FUNCTION: SHH360 0x825ff928 ??$DestroyOpt@PAUTAIXMLActionSet@@@detail@opt@@YAXPAUTAIXMLActionSet@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ff980 ?AddAndGet@?$TArray@UTAIXMLGoalSetEntry@@@@QAAAAUTAIXMLGoalSetEntry@@ABU2@@Z
// FUNCTION: SHH360 0x825ff9c0 ??$DestroyOpt@PAUTAIXMLGoalSet@@@detail@opt@@YAXPAUTAIXMLGoalSet@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ffa18 ?AddAndGet@?$TArray@UTAIXMLUseSensor@@@@QAAAAUTAIXMLUseSensor@@ABU2@@Z
// FUNCTION: SHH360 0x825ffa58 ?AddAndGet@?$TArray@UTAIXMLSensorStimulusType@@@@QAAAAUTAIXMLSensorStimulusType@@ABU2@@Z
// FUNCTION: SHH360 0x825ffa98 ?AddAndGet@?$TArray@UTAIXMLActivitySetEntry@@@@QAAAAUTAIXMLActivitySetEntry@@ABU2@@Z
// FUNCTION: SHH360 0x825ffad8 ??$DestroyOpt@PAUTAIXMLActivitySet@@@detail@opt@@YAXPAUTAIXMLActivitySet@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825ffd70 ??_GTAIXMLStimulusType@@QAAPAXI@Z
// FUNCTION: SHH360 0x825ffdd8 ??_GTAIXMLAction@@QAAPAXI@Z
// FUNCTION: SHH360 0x825ffe28 ??_GTAIXMLGoal@@QAAPAXI@Z
// FUNCTION: SHH360 0x825ffe78 ??_GTAIXMLSensor@@QAAPAXI@Z
// FUNCTION: SHH360 0x825ffec8 ??_GTAIXMLActivity@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600a68 ??_GTAIDB_ConstantsRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600ab8 ??_GTAIDB_NavMeshFlagsRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600b08 ??_GTAIDB_ActivityRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600b68 ??_GTAIDB_ActionRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600c20 ??_GTAIDB_SensorRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600c78 ??_GTAIDB_GoalRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600ce0 ??_GTAIDB_AttributeSetRecord@@QAAPAXI@Z
// FUNCTION: SHH360 0x82600d30 ?Add@?$TMap@IUTXMLCustomField@@@@QAAXABIABUTXMLCustomField@@@Z
// FUNCTION: SHH360 0x82600d78 ?AddAndGet@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAAAAUTXMLNavmeshFacePropFlag@@ABU2@@Z
// FUNCTION: SHH360 0x82600db8 ?AddAndGet@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAAAAUTXMLNavmeshEdgePropFlag@@ABU2@@Z
// FUNCTION: SHH360 0x82600e88 ??$DestroyOpt@PAUTAIXMLStimulusType@@@detail@opt@@YAXPAUTAIXMLStimulusType@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82600f40 ??$DestroyOpt@PAUTAIXMLAction@@@detail@opt@@YAXPAUTAIXMLAction@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82601010 ??$DestroyOpt@PAUTAIXMLGoal@@@detail@opt@@YAXPAUTAIXMLGoal@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826010f0 ??$DestroyOpt@PAUTAIXMLSensor@@@detail@opt@@YAXPAUTAIXMLSensor@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826011b8 ??$DestroyOpt@PAUTAIXMLActivity@@@detail@opt@@YAXPAUTAIXMLActivity@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82601fc0 ?XML_Serialize@TXMLNavmeshFacePropFlag@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82601fd8 ?XML_Serialize@TXMLNavmeshEdgePropFlag@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82601ff0 ?XML_Serialize@TAIXMLVector2@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82602050 ?XML_Serialize@TAIXMLActionSetEntry@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82602068 ?XML_Serialize@TAIXMLGoalSetEntry@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82602080 ?XML_Serialize@TAIXMLUseSensor@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82602098 ?XML_Serialize@TAIXMLSensorStimulusType@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x826020b0 ?XML_Serialize@TAIXMLActivitySetEntry@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82604218 ??$XML_SerializationDelegate@UTXMLCustomField@@@@YAXAAUTXMLCustomField@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82604220 ??$XML_SerializationDelegate@UTXMLNavmeshFacePropFlag@@@@YAXAAUTXMLNavmeshFacePropFlag@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82604238 ??$XML_SerializationDelegate@UTXMLNavmeshEdgePropFlag@@@@YAXAAUTXMLNavmeshEdgePropFlag@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82604250 ??$XML_SerializationDelegate@UTAIXMLVector2@@@@YAXAAUTAIXMLVector2@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x826042b0 ??$XML_SerializationDelegate@UTAIXMLActionSetEntry@@@@YAXAAUTAIXMLActionSetEntry@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x826042c8 ??$XML_SerializationDelegate@UTAIXMLGoalSetEntry@@@@YAXAAUTAIXMLGoalSetEntry@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x826042e0 ??$XML_SerializationDelegate@UTAIXMLUseSensor@@@@YAXAAUTAIXMLUseSensor@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x826042f8 ??$XML_SerializationDelegate@UTAIXMLSensorStimulusType@@@@YAXAAUTAIXMLSensorStimulusType@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82604310 ??$XML_SerializationDelegate@UTAIXMLActivitySetEntry@@@@YAXAAUTAIXMLActivitySetEntry@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82604580 ??0TAIXMLActionSetActionList@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x826045f0 ??0TAIXMLGoalSetGoalList@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82604660 ??0TAIXMLUseSensorsList@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x826046d0 ??0TAIXMLSensorStimulusTypeList@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82604740 ??0TAIXMLActivitySetActivityList@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82604a78 ??4TAIXMLActionSetActionList@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82604aa8 ??4TAIXMLGoalSetGoalList@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82604ad8 ??4TAIXMLUseSensorsList@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82604b08 ??4TAIXMLSensorStimulusTypeList@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82604b38 ??4TAIXMLActivitySetActivityList@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82604b68 ??$placement_new@UTAIXMLStimulusType@@U1@@@YAPAUTAIXMLStimulusType@@PAXABU0@@Z
// FUNCTION: SHH360 0x82604b80 ??$placement_new@UTAIXMLAction@@U1@@@YAPAUTAIXMLAction@@PAXABU0@@Z
// FUNCTION: SHH360 0x82604b98 ??$placement_new@UTAIXMLActivity@@U1@@@YAPAUTAIXMLActivity@@PAXABU0@@Z
// FUNCTION: SHH360 0x82605260 ??0TAIDB_ActivityRecord@@QAA@AAUTAIXMLActivity@@@Z
// FUNCTION: SHH360 0x82605410 ??0TAIXMLActivitySetList@@QAA@XZ
// FUNCTION: SHH360 0x82605470 ??0TAIXMLActionSetList@@QAA@XZ
// FUNCTION: SHH360 0x826054d0 ??0TAIXMLGoalSetList@@QAA@XZ
// FUNCTION: SHH360 0x826063d8 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z
// FUNCTION: SHH360 0x82606eb0 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLVector2@@11@Z
// FUNCTION: SHH360 0x82606f20 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLVector2@@11@Z
// FUNCTION: SHH360 0x82607148 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLVector2@@11@Z
// FUNCTION: SHH360 0x82608cc0 ??0TAIXMLActionSet@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82608d28 ??0TAIXMLGoalSet@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82608f50 ??0TAIXMLActivitySet@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82609258 ??4TAIXMLActionSet@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826092a0 ??4TAIXMLGoalSet@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826094b0 ??4TAIXMLActivitySet@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x826094f8 ??$UninitializedCopyOpt@PAUTAIXMLStimulusType@@PAU1@@detail@opt@@YAXPAUTAIXMLStimulusType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82609620 ??$UninitializedCopyOpt@PAUTAIXMLAction@@PAU1@@detail@opt@@YAXPAUTAIXMLAction@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82609760 ??$UninitializedCopyOpt@PAUTAIXMLActivity@@PAU1@@detail@opt@@YAXPAUTAIXMLActivity@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82609a40 ??$placement_new@UTAIXMLGoal@@U1@@@YAPAUTAIXMLGoal@@PAXABU0@@Z
// FUNCTION: SHH360 0x82609a58 ??$placement_new@UTAIXMLSensor@@U1@@@YAPAUTAIXMLSensor@@PAXABU0@@Z
// FUNCTION: SHH360 0x82609bd8 ??0TAIXMLActivityList@@QAA@XZ
// FUNCTION: SHH360 0x82609c38 ??0TAIXMLGoalList@@QAA@XZ
// FUNCTION: SHH360 0x82609d98 ??0TAIXMLActionList@@QAA@XZ
// FUNCTION: SHH360 0x82609ff0 ??0TAIXMLStimulusList@@QAA@XZ
// FUNCTION: SHH360 0x8260a050 ??0TAIXMLSensorList@@QAA@XZ
// FUNCTION: SHH360 0x8260ab20 ??$Move@PAUTAIXMLStimulusType@@PAU1@@opt@@YAXPAUTAIXMLStimulusType@@00@Z
// FUNCTION: SHH360 0x8260aba0 ??$Move@PAUTAIXMLAction@@PAU1@@opt@@YAXPAUTAIXMLAction@@00@Z
// FUNCTION: SHH360 0x8260ac00 ??$Move@PAUTAIXMLActivity@@PAU1@@opt@@YAXPAUTAIXMLActivity@@00@Z
// FUNCTION: SHH360 0x8260ac30 ??$UninitializedCopyOpt@PAUTAIXMLActionSet@@PAU1@@detail@opt@@YAXPAUTAIXMLActionSet@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8260adf0 ??$UninitializedCopyOpt@PAUTAIXMLGoalSet@@PAU1@@detail@opt@@YAXPAUTAIXMLGoalSet@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8260afb0 ??$UninitializedCopyOpt@PAUTAIXMLGoal@@PAU1@@detail@opt@@YAXPAUTAIXMLGoal@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8260b100 ??$UninitializedCopyOpt@PAUTAIXMLSensor@@PAU1@@detail@opt@@YAXPAUTAIXMLSensor@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8260b238 ??$UninitializedCopyOpt@PAUTAIXMLActivitySet@@PAU1@@detail@opt@@YAXPAUTAIXMLActivitySet@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8260b510 ?XML_Serialize@TXMLNavmeshFacePropGroup@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b578 ?XML_Serialize@TXMLNavmeshEdgePropGroup@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b730 ?XML_Serialize@TAIXMLActionSetActionList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b750 ?XML_Serialize@TAIXMLGoalSetGoalList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b8c0 ?XML_Serialize@TAIXMLUseSensorsList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b8e0 ?XML_Serialize@TAIXMLSensorStimulusTypeList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b900 ?XML_Serialize@TAIXMLActivitySetActivityList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b9d0 ??$XML_SerializationDelegate@UTAIXMLStimulusType@@@@YAXAAUTAIXMLStimulusType@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b9d8 ??$XML_SerializationDelegate@UTAIXMLActionSetActionList@@@@YAXAAUTAIXMLActionSetActionList@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260b9f8 ??$XML_SerializationDelegate@UTAIXMLGoalSetGoalList@@@@YAXAAUTAIXMLGoalSetGoalList@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260ba18 ??$XML_SerializationDelegate@UTAIXMLAction@@@@YAXAAUTAIXMLAction@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260ba20 ??$XML_SerializationDelegate@UTAIXMLUseSensorsList@@@@YAXAAUTAIXMLUseSensorsList@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260ba40 ??$XML_SerializationDelegate@UTAIXMLSensorStimulusTypeList@@@@YAXAAUTAIXMLSensorStimulusTypeList@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260ba60 ??$XML_SerializationDelegate@UTAIXMLActivitySetActivityList@@@@YAXAAUTAIXMLActivitySetActivityList@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260ba80 ??$XML_SerializationDelegate@UTXMLNavmeshFacePropGroup@@@@YAXAAUTXMLNavmeshFacePropGroup@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260bae8 ??$XML_SerializationDelegate@UTXMLNavmeshEdgePropGroup@@@@YAXAAUTXMLNavmeshEdgePropGroup@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260c148 ??$Move@PAUTAIXMLActionSet@@PAU1@@opt@@YAXPAUTAIXMLActionSet@@00@Z
// FUNCTION: SHH360 0x8260c1a8 ??$Move@PAUTAIXMLGoalSet@@PAU1@@opt@@YAXPAUTAIXMLGoalSet@@00@Z
// FUNCTION: SHH360 0x8260c2c8 ??$Move@PAUTAIXMLGoal@@PAU1@@opt@@YAXPAUTAIXMLGoal@@00@Z
// FUNCTION: SHH360 0x8260c348 ??$Move@PAUTAIXMLSensor@@PAU1@@opt@@YAXPAUTAIXMLSensor@@00@Z
// FUNCTION: SHH360 0x8260c3a8 ??$Move@PAUTAIXMLActivitySet@@PAU1@@opt@@YAXPAUTAIXMLActivitySet@@00@Z
// FUNCTION: SHH360 0x8260c5e8 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z
// FUNCTION: SHH360 0x8260c6c0 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetActionList@@11@Z
// FUNCTION: SHH360 0x8260c728 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetActionList@@11@Z
// FUNCTION: SHH360 0x8260c908 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetActionList@@11@Z
// FUNCTION: SHH360 0x8260c928 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetGoalList@@11@Z
// FUNCTION: SHH360 0x8260c990 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetGoalList@@11@Z
// FUNCTION: SHH360 0x8260cb70 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetGoalList@@11@Z
// FUNCTION: SHH360 0x8260cd10 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z
// FUNCTION: SHH360 0x8260cde8 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLUseSensorsList@@11@Z
// FUNCTION: SHH360 0x8260ce50 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLUseSensorsList@@11@Z
// FUNCTION: SHH360 0x8260d030 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLUseSensorsList@@11@Z
// FUNCTION: SHH360 0x8260d050 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorStimulusTypeList@@11@Z
// FUNCTION: SHH360 0x8260d0b8 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorStimulusTypeList@@11@Z
// FUNCTION: SHH360 0x8260d298 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorStimulusTypeList@@11@Z
// FUNCTION: SHH360 0x8260d2b8 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetActivityList@@11@Z
// FUNCTION: SHH360 0x8260d320 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetActivityList@@11@Z
// FUNCTION: SHH360 0x8260d500 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetActivityList@@11@Z
// FUNCTION: SHH360 0x8260d520 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshFacePropGroup@@11@Z
// FUNCTION: SHH360 0x8260d578 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshFacePropGroup@@11@Z
// FUNCTION: SHH360 0x8260d7b0 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshFacePropGroup@@11@Z
// FUNCTION: SHH360 0x8260d818 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshEdgePropGroup@@11@Z
// FUNCTION: SHH360 0x8260d880 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshEdgePropGroup@@11@Z
// FUNCTION: SHH360 0x8260da60 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshEdgePropGroup@@11@Z
// FUNCTION: SHH360 0x8260db40 ?Reserve@?$TArray@UTAIXMLStimulusType@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260dc18 ?Reserve@?$TArray@UTAIXMLAction@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260dcd8 ?Reserve@?$TArray@UTAIXMLActivity@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260f3f8 ?AddAndGet@?$TArray@UTAIXMLStimulusType@@@@QAAAAUTAIXMLStimulusType@@ABU2@@Z
// FUNCTION: SHH360 0x8260f540 ?Reserve@?$TArray@UTAIXMLActionSet@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260f660 ?Reserve@?$TArray@UTAIXMLGoalSet@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260f678 ?AddAndGet@?$TArray@UTAIXMLAction@@@@QAAAAUTAIXMLAction@@ABU2@@Z
// FUNCTION: SHH360 0x8260f760 ?Reserve@?$TArray@UTAIXMLGoal@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260f820 ?Reserve@?$TArray@UTAIXMLSensor@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260f940 ?Reserve@?$TArray@UTAIXMLActivitySet@@@@QAAXH@Z
// FUNCTION: SHH360 0x8260f958 ?AddAndGet@?$TArray@UTAIXMLActivity@@@@QAAAAUTAIXMLActivity@@ABU2@@Z
// FUNCTION: SHH360 0x8260fdf0 ?XML_Serialize@TAIXMLActionSet@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8260fe58 ?XML_Serialize@TAIXMLGoalSet@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82610108 ?XML_Serialize@TAIXMLActivitySet@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82610a58 ?AddAndGet@?$TArray@UTAIXMLActionSet@@@@QAAAAUTAIXMLActionSet@@ABU2@@Z
// FUNCTION: SHH360 0x82610a98 ??$XML_SerializationDelegate@UTAIXMLActionSet@@@@YAXAAUTAIXMLActionSet@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82610b00 ?AddAndGet@?$TArray@UTAIXMLGoalSet@@@@QAAAAUTAIXMLGoalSet@@ABU2@@Z
// FUNCTION: SHH360 0x82610b40 ??$XML_SerializationDelegate@UTAIXMLGoalSet@@@@YAXAAUTAIXMLGoalSet@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82610ba8 ?AddAndGet@?$TArray@UTAIXMLGoal@@@@QAAAAUTAIXMLGoal@@ABU2@@Z
// FUNCTION: SHH360 0x82610be8 ??$XML_SerializationDelegate@UTAIXMLGoal@@@@YAXAAUTAIXMLGoal@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82610bf0 ?AddAndGet@?$TArray@UTAIXMLSensor@@@@QAAAAUTAIXMLSensor@@ABU2@@Z
// FUNCTION: SHH360 0x82610c30 ??$XML_SerializationDelegate@UTAIXMLSensor@@@@YAXAAUTAIXMLSensor@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82610c38 ?AddAndGet@?$TArray@UTAIXMLActivitySet@@@@QAAAAUTAIXMLActivitySet@@ABU2@@Z
// FUNCTION: SHH360 0x82610c78 ??$XML_SerializationDelegate@UTAIXMLActivitySet@@@@YAXAAUTAIXMLActivitySet@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82610ce0 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82610dc0 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82610dc8 ??$Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x826120e8 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
// FUNCTION: SHH360 0x82612690 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
// FUNCTION: SHH360 0x82612f28 ?XML_Serialize@TAIXMLStimulusList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82612f48 ?XML_Serialize@TAIXMLActionList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82612f68 ?XML_Serialize@TAIXMLActivityList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x826135d0 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x826136d8 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x826136f8 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82613800 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82613820 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82613928 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82613948 ??$Deserialize@UTAIXMLActivityList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x826139c0 ??$Deserialize@UTAIXMLActionList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82613a38 ??$Deserialize@UTAIXMLStimulusList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82613ab0 ?XML_Serialize@TAIXMLActionSetList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82613ad0 ?XML_Serialize@TAIXMLGoalSetList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82613af0 ?XML_Serialize@TAIXMLGoalList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82613b10 ?XML_Serialize@TAIXMLSensorList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82613b30 ?XML_Serialize@TAIXMLActivitySetList@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82614120 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614228 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614248 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614350 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614370 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614478 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x826145c8 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x826146d0 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614950 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614a58 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82614a78 ??$Deserialize@UTAIXMLActivitySetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82614af0 ??$Deserialize@UTAIXMLActionSetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82614b68 ??$Deserialize@UTAIXMLGoalSetList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82614be0 ??$Deserialize@UTAIXMLGoalList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82614c58 ??$Deserialize@UTAIXMLSensorList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x825ef2b0 static ValidateName

// FUNCTION: SHH360 0x83191530 static ??__E?s_dNotifyOnRefresh@TAIDatabaseMgr@@1U?$TArray@PAUTAIObjectBase@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832ded80 static ??__F?s_dNotifyOnRefresh@TAIDatabaseMgr@@1U?$TArray@PAUTAIObjectBase@@@@A@@YAXXZ
// FUNCTION: SHH360 0x825f4b70 ?GetNumActionRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4b78 ?GetNumStimulusRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4b80 ?GetNumSensorRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4b88 ?GetNumActionSetRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4b90 ?GetNumGoalSetRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4b98 ?GetNumGoalRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4ba0 ?GetNumAttributeSetRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4ba8 ?GetNumActivitySetRecords@TAIDatabaseMgr@@QAAIXZ
// FUNCTION: SHH360 0x825f4bb0 ?GetNumActivityRecords@TAIDatabaseMgr@@QAAIXZ
