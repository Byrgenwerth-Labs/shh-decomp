// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "GameMapManager.h"
#include "StdDynArray.hpp"
#include "IObject.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "ILevelProperties.h"
#include "StdFileName.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
// include: c:\slayer\PC
#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "XMLDataLoader.hpp"
#include "StdSimple.h"
#include <limits.h>
#include "../GMesh/GMMeshSpec.h"
#include "IFXHandleManager.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "IBreakable.h"
#include "StdRTTI.h"
#include "gameexec.h"
#include "Manager_Object.h"
#include "TGCoreInterface.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}
static inline TResourceManager* IRes() { return IStandard->base.pIF->pRes; }
#include "GameConsoleDebugDisplays.h"
#include "GameLoadLog.h"
#include "DialogueEngine.h"
#include "TWeaponManager.h"
#include "GOPhysics.h"
#include "Footsteps.h"
#include "../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"
#include "StdTimer.h"
#include "ICharacter.h"
#include "ICameraControl.h"
#include "GObjects/ICharacterProfile.h"
static const TStdFileHandle** s_ppReportFileHandle = NULL;
static void ReportMemoryCallback(const char* pText, bool, bool) // FUNCTION: SHH 0x101ed910 static ReportMemoryCallback // FUNCTION: SHH360 0x822fc2b0 static ReportMemoryCallback // Xbox symbol L_ReportFileOut.
{
	if (s_ppReportFileHandle)
		StdFile::Serialize(*s_ppReportFileHandle, StrLen(pText), (void*)pText);
	else
		IStandard->base.pLog(pText);
}
#include "IUIManager.h"
void MainSummarizeMemory(const char* pFileName);
static inline TResourceManager* IResource() { return IEngine()->pRes; }
#include "ISectorInfo.h"
#include "IStreamGroup.h"
#include "IStreamBucket.h"
#include "IInteractiveMesh.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "../GScriptCore/ScriptBind.h"
#include "../GScriptCore/Scripting.h"
#include "StdMem_util.h"
#include "IAudio.h"
#include "InstanceManager.h"





























void MainReportMemory(const char* pFilename) // FUNCTION: SHH 0x101ed650 // FUNCTION: SHH360 0x823030a0
{
	if (!pFilename)
	{
		s_ppReportFileHandle = NULL;
		TConsoleDebugDisplayMemory::Report(ReportMemoryCallback, -1);
		return;
	}
	TString displayName = IStandard->base.pIF->pStaticParams->levelName;
	TArray<TString> dDisplay;
	TGCoreInterface::GetGCoreInterface()->GetOnscreenDebugText(dDisplay);
	TFileName filename(pFilename, LOWERCASE);
	if (dDisplay.Length())
	{
		const char* pEnd = (*dDisplay[0]) + dDisplay[0].Length();
		while (pEnd > *dDisplay[0] && *pEnd != ' ')
			--pEnd;
		if (*pEnd == ' ')
			++pEnd;
		displayName.Set(pEnd);
	}
	const TStdFileHandle* fileHandle;
	if (IStandard->base.pIF->pStaticParams->preserveLogFile)
		fileHandle = StdFile::Open(CreateAccess, filename.GetFilePath(KEEP_EXT), false);
	else
		fileHandle = StdFile::Open(WriteAccess, filename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(fileHandle))
	{
		TString text("\n==================================");
		StdFile::Serialize(fileHandle, text.Length(), (void*)*text);
		text.Set("Writing data for map '%s'", *displayName);
		StdFile::Serialize(fileHandle, text.Length(), (void*)*text);
		text.Set("==================================");
		StdFile::Serialize(fileHandle, text.Length(), (void*)*text);
		TConsoleDebugDisplayMemory::Report(ReportMemoryCallback, -1);
		StdFile::Close(fileHandle);
	}
	s_ppReportFileHandle = &fileHandle;
}

void MainSummarizeMemory(const char* pFilename) // FUNCTION: SHH 0x101ed960 // FUNCTION: SHH360 0x82301a58
{
	static bool alreadyLogged = false;
	if (alreadyLogged)
		return;
	alreadyLogged = true;

	TString displayName(IStandard->base.pIF->pStaticParams->levelName);
	TFileName filename(pFilename, LOWERCASE);
	bool create = false;
	const TStdFileHandle* fileHandle = StdFile::Open(WriteAccess, filename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(fileHandle))
	{
		fileHandle = StdFile::Open(CreateAccess, filename.GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle))
			return;
		create = true;
	}
	s_ppReportFileHandle = &fileHandle;
	float pBudget[11];
	TGCoreInterface::GetGCoreInterface()->QueryMemoryBudgets(pBudget, false, false);
	pBudget[0] = IStandard->base.pIF->pStaticParams->streamingGlobalBudget;
	float totalBudget = 0.0f;
	int iMaxSegment = -1;
	float totalPerCategory[11];
	for (int i = 0; i < 11; i++)
		totalPerCategory[i] = 0.0f;
	float totalSeg[64];
	MemSet(totalSeg, 0, sizeof(totalSeg));
	if (pBudget)
	{
		for (int i = 0; i < 11; i++)
			totalBudget += pBudget[i];
	}
	if (create)
	{
		const char* pHeading[29] =
		{
			"Mission",
			"OVER",
			"SegsOver",
			"Total",
			"Heap",
			"Nonvisible",
			"Actors",
			"Levels[Global]",
			"Levels[Streaming]",
			"HUD/FX",
			"System",
			"Audio",
			"[-Seg 0-]",
			"[-Seg 1-]",
			"[-Seg 2-]",
			"[-Seg 3-]",
			"[-Seg 4-]",
			"[-Seg 5-]",
			"[-Seg 6-]",
			"[-Seg 7-]",
			"[-Seg 8-]",
			"[-Seg 9-]",
			"[-Seg 10-]",
			"[-Seg 11-]",
			"[-Seg 12-]",
			"[-Seg 13-]",
			"[-Seg 14-]",
			"[-Seg 15-]",
			NULL
		};
		TString heading1;
		TString heading2;
		for (int i = 0; pHeading[i]; i++)
		{
			if (i)
			{
				heading1.Append(TString(",%s", pHeading[i]));
				heading2.Append(TString(",=========="));
			}
			else
			{
				heading1.Append(TString("%s", pHeading[i]));
				heading2.Append(TString("=========="));
			}
		}
		TString budget(",,,%6.3f", totalBudget);
		for (int i = 0; i < 11; i++)
		{
			if (i == 0)
				budget.Append(TString(",%6s", ""));
			else
				budget.Append(TString(",%6.3f", pBudget ? pBudget[i] : 0.0f));
		}
		StdFile::Serialize(fileHandle, heading2.Length(), (void*)heading2.GetBufPtr());
		StdFile::Serialize(fileHandle, heading1.Length(), (void*)heading1.GetBufPtr());
		StdFile::Serialize(fileHandle, heading2.Length(), (void*)heading2.GetBufPtr());
		StdFile::Serialize(fileHandle, budget.Length(), (void*)budget.GetBufPtr());
		StdFile::Serialize(fileHandle, heading2.Length(), (void*)heading2.GetBufPtr());
	}
	int debugBytes;
	const TMemoryCategory* pMemory = Mem_QueryCategory(debugBytes);
	while (pMemory)
	{
#ifdef _XBOX
		totalPerCategory[pMemory->group] += pMemory->current * (1.0f / (1024.0f * 1024.0f));
#else
		totalPerCategory[pMemory->group] += pMemory->current * (1.0 / (1024.0 * 1024.0));
#endif
		pMemory = pMemory->pNext;
	}
	int nSegmentsOverBudget = 0;
	float budgetGlobalLevels = pBudget ? pBudget[0] : 0.0f;
	float budgetPerSegment = 0.0f;
	TArray<IStreamGroup*> dStreamGroup;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dStreamGroup), TProximity(), IStreamGroup::GetClassScriptDef(), true, 0xffffffff, false);
	float budgetSpecificSegment[32];
	for (int i = 0; i < 32; i++)
		budgetSpecificSegment[i] = budgetPerSegment;
	for (int i = 0; i <= iMaxSegment; i++)
	{
		if (totalSeg[i] >= budgetPerSegment)
			nSegmentsOverBudget++;
	}
	float sumAllCategories = 0.0f;
	for (int i = 0; i < 11; i++)
		sumAllCategories += totalPerCategory[i];
	TString output("%s", displayName.Length() ? displayName.GetBufPtr() : "[Front End]");
#ifdef _XBOX
	output.Append(TString(",%6.3f", sumAllCategories > totalBudget ? sumAllCategories - totalBudget : 0.0f));
#else
	output.Append(TString(",%6.3f", sumAllCategories > totalBudget ? sumAllCategories - totalBudget : 0.0));
#endif
	output.Append(TString(",%d", nSegmentsOverBudget));
	output.Append(TString(",%6.3f", sumAllCategories));
	for (int i = 0; i < 11; i++)
	{
		if (i == 0)
			output.Append(TString(",%5.2f / %5.2f", totalPerCategory[i], budgetGlobalLevels));
		else
			output.Append(TString(",%6.3f", totalPerCategory[i]));
	}
	for (int i = 0; i <= iMaxSegment; i++)
	{
		output.Append(TString(",%5.2f / %5.2f", totalSeg[i], budgetSpecificSegment[i]));
	}
	StdFile::Serialize(fileHandle, output.Length(), (void*)output.GetBufPtr());
	StdFile::Close(fileHandle);
}












































TPerformanceTracker::TPerformanceTracker() // FUNCTION: SHH 0x101ee720 // FUNCTION: SHH360 0x82302218
{
	enabled = IStandard->base.pIF->pStaticParams->logFramerate;
	alreadyLogged = false;
	nFrameTime = 0;
	accumulateElapsed = timeUnderTarget = timeAboveTarget = 0.0f;
	m_frameNumber = 0;
	m_bCameraOutputReady = false;
	m_randomID = 0;
	m_firstLog = true;
	m_timeSinceLastNode = 0.0f;
	m_cameraControled = false;

}





void TPerformanceTracker::Frame(float elapsed) // FUNCTION: SHH 0x101ee7f0 // STUB: SHH360 0x82304638
{


	if (!enabled)
		return;

	accumulateElapsed += elapsed;
	m_timeSinceLastNode += elapsed;
	if (nFrameTime < 256)
		dFrameTime[nFrameTime++] = elapsed;

	if (elapsed < 0.034f)
		timeUnderTarget += elapsed;
	else
		timeAboveTarget += elapsed;

	if (accumulateElapsed >= 0.2f)
	{
		accumulateElapsed -= 0.2f;


		if (!m_bCameraOutputReady)
			SetCameraOutput();
		IObject* camera = TGO::GetCamera();
		if (camera && m_bCameraOutputReady)
		{


			TMatrix4 camMatrix(camera->Mtx_GetWorld());
			StdFile::Serialize(m_cameraFileHandle, sizeof(m_frameNumber), &m_frameNumber);
			StdFile::Serialize(m_cameraFileHandle, sizeof(camMatrix), &camMatrix);
		}
		float sum_elapsed = 0.0f;
		for (int i = 0; i < nFrameTime; i++)
		{
			sum_elapsed += dFrameTime[i];
		}


		TNode node;
		node.m_frameNumber = m_frameNumber;
		node.m_elapsedTime = m_timeSinceLastNode;
		m_frameNumber++;

		const TArray<TCharacterProfile*>& dCharacters = static_cast<IActiveCharacterProfileManager*>(IActiveCharacterProfileManager::GetSingleton())->GetActiveProfilers();
		node.m_charCount = (unsigned short)dCharacters.Length();

		node.m_averageFPS = 0;
		if (sum_elapsed != 0.0f)
		{
#ifdef _XBOX
			node.m_averageFPS = (unsigned short)(((float)nFrameTime / sum_elapsed) + 0.5f);
#else
			node.m_averageFPS = (unsigned short)(((float)nFrameTime / sum_elapsed) + 0.5);
#endif
		}

		TTimerManagerContext* pTimer = TTimerManager::GetTimerContext();

		for (int i = 0; i < TTimerManagerContext::TIMER_GROUP_COUNT; i++)
		{
			TTimer& thisTimerGroup = pTimer->dGroup[i];
			node.m_timerTimes[i] = thisTimerGroup.results.aveTime;
		}


		static TIDString idPolysNoShadow("Normal Rendering - Total Num Primitives");
		static TIDString idDynamicGeometriesNoShadow("Normal Rendering - Geometries Dynamic");
		static TIDString idStaticGeometriesNoShadow("Normal Rendering - Geometries Static");
		static TIDString idPolysWithShadow("Shadowmap Rendering - Total Num Primitives");
		static TIDString idDynamicGeometriesWithShadow("Shadowmap Rendering - Geometries Dynamic");
		static TIDString idStaticGeometriesWithShadow("Shadowmap Rendering - Geometries Static");
		for (const TStatisticsManager::TStatisticsNode* pScan = TStatisticsManager::Query(ESTATCATEGORY_RENDER_GEOMETRY); pScan != NULL; pScan = pScan->pNext)
		{


			if (pScan->category == ESTATCATEGORY_RENDER_GEOMETRY)
			{
				TIDString stringID = pScan->name;
				unsigned int value = (unsigned int)pScan->value / (unsigned int)nFrameTime;


				if (idPolysNoShadow == stringID)
				{
					node.m_numPolysNoShadow = value;
				}
				else if (idDynamicGeometriesNoShadow == stringID)
				{
					node.m_numDynamicGeometriesNoShadow = value;
				}
				else if (idStaticGeometriesNoShadow == stringID)
				{
					node.m_numStaticGeometriesNoShadow = value;
				}


				else if (idPolysWithShadow == stringID)
				{
					node.m_numPolysWithShadow = value;
				}
				else if (idDynamicGeometriesWithShadow == stringID)
				{
					node.m_numDynamicGeometriesWithShadow = value;
				}
				else if (idStaticGeometriesWithShadow == stringID)
				{
					node.m_numStaticGeometriesWithShadow = value;
				}
			}
		}


		node.m_numLights = 0;
		for (const TStatisticsManager::TStatisticsNode* pScan = TStatisticsManager::Query(ESTATCATEGORY_RENDER_LIGHTING); pScan != NULL; pScan = pScan->pNext)
		{


			if (pScan->category == ESTATCATEGORY_RENDER_LIGHTING)
			{
				unsigned int value = (unsigned int)pScan->value / (unsigned int)nFrameTime;
				node.m_numLights += value;
			}
		}


		TStatisticsManager::ResetCategory(ESTATCATEGORY_RENDER_GEOMETRY);
		TStatisticsManager::ResetCategory(ESTATCATEGORY_RENDER_LIGHTING);


		dNode.Add(node);

		nFrameTime = 0;
	}
}

void TPerformanceTracker::LogOutput() // FUNCTION: SHH 0x101ef2c0 // FUNCTION: SHH360 0x822ff0d0 // Xbox timer context needs 17 groups.
{
	if (!enabled)
		return;
	if (alreadyLogged)
		return;
	if (!dNode.Length())
		return;
	alreadyLogged = true;
	m_firstLog = true;
	TString displayName = IStandard->base.pIF->pStaticParams->levelName;
#ifdef _XBOX
	TString fname("xbox_perf_%s.csv", *displayName);
#else
	TString fname("pc_perf_%s.csv", *displayName);
#endif
	const TStdFileHandle* file = StdFile::Open(CreateAccess, *fname, false);
	if (StdFile::GetError(file))
		return;
	TString text = "";
#ifdef _XBOX
	int percentAboveOrAtTargetFPS = static_cast<int>((timeAboveTarget * 100.0f) / (timeAboveTarget + timeUnderTarget));
#else
	int percentAboveOrAtTargetFPS = static_cast<int>((timeAboveTarget * 100.0) / (timeAboveTarget + timeUnderTarget));
#endif
	text.Set("Percent CPU time >= target FPS,ID,Time,FPS,CharCount");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	TTimerManagerContext* pTimer = TTimerManager::GetTimerContext();
	for (unsigned int i = 0; i < TTimerManagerContext::TIMER_GROUP_COUNT; i++)
	{
		text.Set(",");
		StdFile::Serialize(file, text.Length(), (void*)*text);
		text.Set("%s", pTimer->dGroup[i].desc);
		StdFile::Serialize(file, text.Length(), (void*)*text);
	}
	text.Set(",Total");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set(",Num Lights");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set(",Num Polys No Shadow");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set(",Num Static Geometries No Shadow");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set(",Num Dynamic Geometries No Shadow");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set(",Num Polys With Shadow");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set(",Num Static Geometries With Shadow");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set(",Num Dynamic Geometries With Shadow");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	text.Set("\n");
	StdFile::Serialize(file, text.Length(), (void*)*text);
	TString msg;
	float curTime = 0.034f;
	for (int i = 0; i < dNode.Length(); i++)
	{
		if (m_firstLog)
		{
			msg.Set("%d,%d,%.3f,%d,%d", m_randomID, dNode[i].m_frameNumber, dNode[i].m_elapsedTime, dNode[i].m_averageFPS, dNode[i].m_charCount);
			m_firstLog = false;
		}
		else
		{
			msg.Set("%d,%d,%.3f,%d,%d", percentAboveOrAtTargetFPS, dNode[i].m_frameNumber, dNode[i].m_elapsedTime, dNode[i].m_averageFPS, dNode[i].m_charCount);
		}
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		curTime += (double)0.034f;
		float total = 0.0f;
		for (unsigned int j = 0; j < TTimerManagerContext::TIMER_GROUP_COUNT; j++)
		{
			total += dNode[i].m_timerTimes[j];
			msg.Set(",%.3f", dNode[i].m_timerTimes[j]);
			StdFile::Serialize(file, msg.Length(), (void*)*msg);
		}
		msg.Set(",%.3f", total);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set(",%d", dNode[i].m_numLights);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set(",%d", dNode[i].m_numPolysNoShadow);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set(",%d", dNode[i].m_numStaticGeometriesNoShadow);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set(",%d", dNode[i].m_numDynamicGeometriesNoShadow);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set(",%d", dNode[i].m_numPolysWithShadow);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set(",%d", dNode[i].m_numStaticGeometriesWithShadow);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set(",%d", dNode[i].m_numDynamicGeometriesWithShadow);
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
		msg.Set("\n");
		StdFile::Serialize(file, msg.Length(), (void*)*msg);
	}
	StdFile::Close(file);
	m_bCameraOutputReady = false;
	StdFile::Close(m_cameraFileHandle);
}






































void TPerformanceTracker::SetCameraOutput() // FUNCTION: SHH 0x101efce0 // FUNCTION: SHH360 0x822fc320
{

	TString displayName(IStandard->base.pIF->pStaticParams->levelName);


#ifdef _XBOX
	TString fname("xbox_camlog_%s.%s", displayName.GetBufPtr(), "cam");
#else
	TString fname("pc_camlog_%s.%s", displayName.GetBufPtr(), "cam");
#endif




	m_cameraFileHandle = StdFile::Open(CreateAccess, fname.GetBufPtr(), false);
	if (StdFile::GetError(m_cameraFileHandle))
	{
		TString text("Cannot open file %s", fname.GetBufPtr());
		IStandard->base.pIF->lpConsole->printf(*text);
		return;
	}

	m_bCameraOutputReady = true;
	m_randomID = TGO::RandInt(INT_MAX);
	StdFile::Serialize(m_cameraFileHandle, sizeof(m_randomID), &m_randomID);
}
void TPerformanceTracker::SetCameraFrame(int newFrameNumber) // FUNCTION: SHH 0x101efe50 // FUNCTION: SHH360 0x822fc428
{
	if (enabled)
	{
		IStandard->base.pIF->lpConsole->printf("Performance tracking has to be disabled when setting the camera frame");
		return;
	}
	if (newFrameNumber < 0)
	{
		m_cameraControled = false;
		ICameraControlManager* pCam = TGO::Interface_MasterCamera();
		pCam->Debug_SetCameraMode(0);
		pCam->Mtx_SetWorld(m_oldCameraMatrix, true);
		return;
	}
	TString displayName = IStandard->base.pIF->pStaticParams->levelName;
#ifdef _XBOX
	TString fname("xbox_camlog_%s.%s", *displayName, "cam");
#else
	TString fname("pc_camlog_%s.%s", *displayName, "cam");
#endif
	if (!StdFile::Exists(*fname, false))
	{
		IStandard->base.pIF->lpConsole->printf("Camera data file not found");
		return;
	}
	StdFile::SetReadOnly(*fname, true);
	const TStdFileHandle* pCamFile = StdFile::Open(ReadAccess, *fname, false);
	if (StdFile::GetError(pCamFile))
	{
		TString text("Cannot open file %s", *fname);
		IStandard->base.pIF->lpConsole->printf(text.GetBufPtr());
		return;
	}
	int fileID;
	StdFile::Serialize(pCamFile, 4, &fileID);
#ifdef _XBOX
	TString f2name("xbox_perf_%s.csv", *displayName);
#else
	TString f2name("pc_perf_%s.csv", *displayName);
#endif
	if (!StdFile::Exists(*f2name, false))
	{
		IStandard->base.pIF->lpConsole->printf("Associated .csv file not found");
	}
	else
	{
		StdFile::SetReadOnly(*f2name, true);
		const TStdFileHandle* pCsvFile = StdFile::Open(ReadAccess, *f2name, false);
		if (StdFile::GetError(pCsvFile))
		{
			TString text("Cannot open file %s", *f2name);
			IStandard->base.pIF->lpConsole->printf(text.GetBufPtr());
		}
		else
		{
			char buffer[16];
			StdFile::Serialize(pCsvFile, 1, buffer);
			while (buffer[0] != '\n' && !StdFile::Eof(pCsvFile))
			{
				StdFile::Serialize(pCsvFile, 1, buffer);
			}
			if (!StdFile::Eof(pCsvFile))
			{
				StdFile::Serialize(pCsvFile, 15, buffer);
				int i = 0;
				for (; i < 15 && buffer[i] != ','; i++)
				{
				}
				buffer[i] = 0;
				int csvID = TString(buffer).ToInt();
				if (csvID != fileID)
				{
					IStandard->base.pIF->lpConsole->printf("Associated csv file has incorrect ID number");
				}
			}
			else
			{
				TString text("%s is an invalid csv file", *f2name);
				IStandard->base.pIF->lpConsole->printf(text.GetBufPtr());
			}
		}
		StdFile::Close(pCsvFile);
		StdFile::SetReadOnly(*f2name, false);
	}
	int frameNumber = -1;
	TMatrix4 inMatrix;
	while (!StdFile::Eof(pCamFile) && frameNumber != newFrameNumber)
	{
		StdFile::Serialize(pCamFile, 4, &frameNumber);
		StdFile::Serialize(pCamFile, sizeof(TMatrix4), &inMatrix);
	}
	if (StdFile::Eof(pCamFile))
	{
		TString text("%d is not a valid frame number", newFrameNumber);
		IStandard->base.pIF->lpConsole->printf(text.GetBufPtr());
		StdFile::SetReadOnly(*fname, false);
		StdFile::Close(pCamFile);
		return;
	}
	ICameraControlManager* pCam = TGO::Interface_MasterCamera();
	if (!m_cameraControled)
	{
		m_oldCameraMatrix = pCam->Mtx_GetWorld();
	}
	pCam->Debug_SetCameraMode(1);
	pCam->Mtx_SetWorld(inMatrix, true);
	m_cameraControled = true;
	StdFile::SetReadOnly(*fname, false);
	StdFile::Close(pCamFile);
}










// TGameMapManager::TGameMapManager
TGameMapManager::TGameMapManager() // FUNCTION: SHH 0x101f0600 // FUNCTION: SHH360 0x823033c8
	: m_fJustLoadedMap(false)
{
	m_isValid = false;
	m_bReinitializing = false;
	m_pLevelProperties = 0;
	m_queueMapChange = false;
	m_queueMainMenu = false;
	m_debugNextmap = false;
	m_sameMap = false;



}
TGameMapManager::~TGameMapManager() // FUNCTION: SHH 0x101f0700 // FUNCTION: SHH360 0x823022d8
{
}



void TGameMapManager::ManageMap_SetInstances(TArray<IInstance *>& dInstance) // FUNCTION: SHH 0x101f07b0 // FUNCTION: SHH360 0x82307ce0
{
	int i = dInstance.Length();
	while (i--)
	{
		if (!dInstance[i])
		{
			dInstance.Remove(i);
			continue;
		}
		ILevelProperties* pLevelProp = rtti_cast<ILevelProperties>(dInstance[i]);
		if (pLevelProp)
			m_pLevelProperties = pLevelProp;
		if (!rtti_cast<IObject>(dInstance[i]))
		{
			dInstance.Remove(i);
			continue;
		}
		gGame->m_pManagerObject->Add_Static(static_cast<IObject*>(dInstance[i]));
	}
	int j = dInstance.Length();
	while (j--)
	{
		IInstance* pInst = dInstance[j];
		ISectorInfo* pSectorInfo = rtti_cast<ISectorInfo>(pInst);
		if (pSectorInfo)
		{
			if (pSectorInfo->m_tieToStreamGroup)
			{
				IStandard->base.pIF->pStreamMgr->RegisterStreamSector(*pSectorInfo->descOfSector, pSectorInfo->m_tieToStreamGroup->m_instanceName);
			}
		}
		else if (IStreamGroup* pStreamGroup = rtti_cast<IStreamGroup>(pInst))
		{
			if (pStreamGroup->m_pStreamBucket)
			{
				IStandard->base.pIF->pStreamMgr->RegisterStreamGroup(pStreamGroup->m_instanceName, pStreamGroup->m_pStreamBucket->m_instanceName, pStreamGroup->ShouldLoadAtLevelLoad() ? 1 : 0);
			}
		}
		else if (IStreamBucket* pStreamBucket = rtti_cast<IStreamBucket>(pInst))
		{
			IStandard->base.pIF->pStreamMgr->RegisterStreamBucket(pStreamBucket->m_instanceName, pStreamBucket->m_bucketSize, MEMORYGROUP_ENVIRONMENT_ART);
		}
	}
	scripting::TSequenceTable::Init();
	if (TScriptBindInstanceCounter* pCounter = TScriptBindSystem::GetSingleton()->GetInstanceCounter())
	{
		if (TStandardPersistent::Get(false) && TStandardPersistent::Get(false)->pCharacter && TStandardPersistent::Get(false)->pCharacter->pBaseInformation)
			pCounter->m_CharacterNames.AddName(TStandardPersistent::Get(false)->pCharacter->pBaseInformation->m_ScriptName);
	}

#ifndef _XBOX
	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
		TScriptBindSystem::GetSingleton()->FlagScriptBoundResources();
#endif
	TScriptBindSystem::GetSingleton()->LevelInit();
	TArray<IInteractiveMeshTrigger*> dList;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dList), TProximity(), IInteractiveMeshTrigger::GetClassScriptDef(), true, -1, false);
	for (unsigned int k = 0, n = dList.Length(); k < n; k++)
	{
		dList[k]->ScriptBind();
	}
	TScriptBindSystem::GetSingleton()->ExcludeSequences(0);
	if (!IStandard->base.pIF->pRes->IsPackMode() && IncludePreCacheStep())
	{
		for (j = dInstance.Length() - 1; j >= 0; j--)
		{
			IObject* pObj = rtti_cast<IObject>(dInstance[j]);
			int streamGroup = IObject::GetStreamGroupIndexForObject(pObj);
			IStandard->base.pIF->pRes->BeginStreamGroup(streamGroup);
			dInstance[j]->PreCache();
			IStandard->base.pIF->pRes->EndStreamGroup();
		}
	}
	m_tempInstances = dInstance;
	if (!m_pLevelProperties)
	{
		m_pLevelProperties = ILevelProperties::GetGlobalInstance();
		if (!m_pLevelProperties)
		{
			m_pLevelProperties = new ILevelProperties();
			ILevelProperties::SetGlobalInstance(m_pLevelProperties);
		}
	}
}




























void TGameMapManager::ManageMap_Initialize(const TFileName& mapName) // FUNCTION: SHH 0x101f0ed0 // FUNCTION: SHH360 0x82304c48
{
	m_dSectorInfo.Clear();
	for (int i = 0; i < m_tempInstances.Length(); i++)
	{
		IInstance* pInstance = m_tempInstances[i];
		if (ISectorInfo* pSect = rtti_cast<ISectorInfo>(pInstance))
		{
			if (pSect->indexSector != -1)
			{
				int oldLength = m_dSectorInfo.Length();
				if (pSect->indexSector >= oldLength)
				{
					m_dSectorInfo.SetLength(pSect->indexSector + 1, NULL);
					for (int j = oldLength; j < m_dSectorInfo.Length(); j++)
					{
						if (j == pSect->indexSector)
							m_dSectorInfo[j] = pSect;
						else
							m_dSectorInfo[j] = NULL;
					}
				}
				else
				{
					m_dSectorInfo[pSect->indexSector] = pSect;
				}
			}
		}
		else if (IStreamGroup* pGroup = rtti_cast<IStreamGroup>(pInstance))
		{
			if (pGroup->m_pStreamBucket.GetPtr())
			{
				IStandard->base.pIF->pStreamMgr->RegisterStreamGroup(pGroup->m_instanceName, pGroup->m_pStreamBucket.GetPtr()->m_instanceName, pGroup->ShouldLoadAtLevelLoad() ? 1 : 0);
			}
		}
	}

// Local names for the dialog load shared across platforms and the timing shared by characters and meshes.
#define LOAD_DIALOG_DATABASE() \
	TGameLoadLog::Message("Mounting dialog files", false, true); \
	TString capsName(mapName.GetFile(REMOVE_EXT)); \
	capsName.ToUpper(); \
	IStandard->base.pIF->pRes->Push_DepartmentWarningCategory(WARNING_Design); \
	gGame->m_pDialogueEngine->LoadDialogueDatabase(capsName); \
	IStandard->base.pIF->pRes->Pop_DepartmentWarningCategory()

#define START_LOAD_TIMER(object) \
	{ \
		TLoadTimer timer; \
		timer.pObject = object; \
		m_dLoadTimeMesh.Add(timer); \
		pTimer = &m_dLoadTimeMesh.At(m_dLoadTimeMesh.Length() - 1); \
		clocks = TTimerManager::GetClocks(); \
	}

	m_pLevelProperties->Init();

	TTimerManager::SetTimer("PreInitInstances");

	Mem_PushCategory("Dialog database", MEMORYGROUP_AUDIO);


#ifdef _XBOX
	TTimerManager::XboxPushTimer(__FILE__, __LINE__, "DialogLoad");
	LOAD_DIALOG_DATABASE();
#else



	TTimerManager::PushTimer(__FILE__, __LINE__, "DialogLoad");
#endif
#ifdef _XBOX
	TTimerManager::XboxPopTimer(__FILE__, __LINE__);
#else
	LOAD_DIALOG_DATABASE();



	TTimerManager::PopTimer(__FILE__, __LINE__);
#endif
#undef LOAD_DIALOG_DATABASE

	Mem_PopCategory("Dialog database");


	Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);

	TArray<IObject*> dList[3];
	dList[0].SetAllocLength(m_tempInstances.Length());
	dList[1].SetAllocLength(m_tempInstances.Length());
	dList[2].SetAllocLength(m_tempInstances.Length());
	for (int i = 0; i < m_tempInstances.Length(); i++)
	{
		IObject* pObj = static_cast<IObject*>(m_tempInstances.At(i));
		if (rtti_cast<ICharacter>(pObj))
			dList[2].Add(pObj);
		else
			dList[1].Add(pObj);
	}

	TTimerManager::SetTimer("InitInstances");

	unsigned __int64 clocks = TTimerManager::GetClocks();
	for (int pass = 0; pass < 3; pass++)
	{
		TArray<IObject*>& m_tempInstances = dList[pass];

		for (int i = 0; i < m_tempInstances.Length(); i++)
		{
			IObject* pObject = m_tempInstances.At(i);

			unsigned __int64 clocks_mark = TTimerManager::GetClocks();
			if (i == m_tempInstances.Length() - 1 || TTimerManager::ConvertClocksToSec(clocks_mark - clocks) > 0.3f)
			{
				clocks = clocks_mark;
				TGameLoadLog::Message(*TString("%d of %d: (id 0x%08X) %s", i + 1, m_tempInstances.Length(), pObject->GetID(), pObject->GetName()), true, true);
			}


			bool changed = true;

			TLoadTimer* pTimer = NULL;
			unsigned __int64 clocks = 0;
			TGMMeshSpec* spec;
			TGMMesh* mesh;
#ifdef _XBOX
			if (rtti_cast<ICharacter>(pObject))
			{
				TTimerManager::XboxPushTimer(__FILE__, __LINE__, "InitChar");
#else


			if (rtti_cast<ICharacter>(pObject))
			{
				TTimerManager::PushTimer(__FILE__, __LINE__, "InitChar");
#endif
				if (IStandard->base.pIF->pStaticParams->logLoad)
					START_LOAD_TIMER(pObject)
			}
			else if (rtti_cast<IBreakable>(pObject))
#ifdef _XBOX
				TTimerManager::XboxPushTimer(__FILE__, __LINE__, "InitBreakables");
			else if (pObject->Mesh_Get(spec, mesh))
			{

				TTimerManager::XboxPushTimer(__FILE__, __LINE__, "InitMeshes");
#else
				TTimerManager::PushTimer(__FILE__, __LINE__, "InitBreakables");
			else if (pObject->Mesh_Get(spec, mesh))
			{

				TTimerManager::PushTimer(__FILE__, __LINE__, "InitMeshes");
#endif
				if (IStandard->base.pIF->pStaticParams->logLoad)
					START_LOAD_TIMER(pObject)
			}
#ifdef _XBOX
			else if (rtti_cast<IAudio>(pObject))
				TTimerManager::XboxPushTimer(__FILE__, __LINE__, "InitSound");
#else


			else if (rtti_cast<IAudio>(pObject))

				TTimerManager::PushTimer(__FILE__, __LINE__, "InitSound");
#endif
			else
			{
				changed = false;
			}
			bool reject = false;
			IStandard->base.pIF->SetCrashInfo(CRASH_INIT, pObject->GetScriptName(), pObject->id);
			pObject->GetScriptName();
			if (!pObject->WaitingForDeletion())
			{
				IEngine()->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, TRACK_BEFORE_INIT);
				pObject->GetScriptDef()->Begin_Init();
				gGame->m_pManagerObject->Push_Initializing(pObject);
				int streamGroupIndex = IObject::GetStreamGroupIndexForObject(pObject);
				IStandard->base.pIF->pRes->BeginStreamGroup(streamGroupIndex);
				bool bInitSuccess = pObject->InitRequest();
				IStandard->base.pIF->pRes->EndStreamGroup();
				gGame->m_pManagerObject->Pop_Initializing();
				pObject->GetScriptDef()->EndTime_Init();
				IEngine()->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, bInitSuccess ? TRACK_AFTER_INIT : TRACK_ABORTED);
				if (reject || !bInitSuccess)
				{
					gGame->m_pManagerObject->ReportInitFail(pObject);
					gGame->m_pManagerObject->Delete(pObject);
					pObject->SetDisabled(1);
				}
			}

#undef START_LOAD_TIMER

			if (changed)
			{
				if (pTimer)
				{
					clocks = TTimerManager::GetClocks() - clocks;
					pTimer->elapsed = TTimerManager::ConvertClocksToMs(clocks) * 0.001f;
				}
#ifdef _XBOX
				TTimerManager::XboxPopTimer(__FILE__, __LINE__);
#else




				TTimerManager::PopTimer(__FILE__, __LINE__);
#endif
			}
		}
	}
	gGame->m_pManagerObject->m_allinitCalled = true;
	Mem_PopCategory("Game Objects: Initialized");
	IEngine()->SetCrashInfo(CRASH_UNDEFINED, "", 0);
	m_fJustLoadedMap = true;
	m_tempInstances.Clear();
}
void TGameMapManager::ManageMap_ReInitialize() // FUNCTION: SHH 0x101f1b80 // FUNCTION: SHH360 0x823057c8
{
	if (!m_pLevelProperties)
		m_pLevelProperties = ILevelProperties::GetGlobalInstance();

	ManageMap_Initialize(m_name);
}























void TGameMapManager::ManageMap_ResetPersistentObject(IObject* pPersistent) // FUNCTION: SHH 0x101f1c00 // FUNCTION: SHH360 0x822fc980
{
	if (pPersistent)
	{
		pPersistent->id = -1;
		pPersistent->m_pObjectPrev = 0;
		pPersistent->m_pObjectNext = 0;
		pPersistent->m_lPrioritized_Tick.inList = 0;
	}
	TGO::Object_UpdateManagerFlags(pPersistent, true);
}





void TGameMapManager::ManageMap_Free() // FUNCTION: SHH 0x101f1c50 // FUNCTION: SHH360 0x822fc9b0
{
	if (!m_isValid)
		return;









	gGame->m_pManagerObject->Physics_GlobalEnable(false);




	ILevelProperties::SetGlobalInstance(NULL);


	TGCoreInterface::GetGCoreInterface()->UncacheCharacters();

	m_isValid = true;

	if (gGame->m_relaunch)

		gGame->m_relaunch = false;
	else
		m_name = "";


	delete m_pLevelProperties;
	m_pLevelProperties = NULL;
}
bool TGameMapManager::Queue_MapChange(const TString& _name, bool persistItems, bool persistHealth, const TString& message, bool ignoreSequencer) // FUNCTION: SHH 0x101f1d30 // FUNCTION: SHH360 0x822ffa68
{
	m_loadMessage = message;

	TString name(_name);

	TMapSequencer* pSequencer = IEngine()->pMapSequencer;
	if (pSequencer && !ignoreSequencer)
	{
		TString base(m_name);
		base.Path_GetName();

		int nextMapIndex = pSequencer->IndexNext(m_debugNextmap);
		if (nextMapIndex == -1 || (IStandard->base.pIF->pStaticParams->toShellWhenDone && !IStandard->base.pIF->pStaticParams->nextmap))
			m_queueMainMenu = true;
		else
		{
			TMapSequencer::TEntry& entry = pSequencer->dEntry[nextMapIndex];
			name = entry.mapName;
			IStandard->base.pIF->pStaticParams->spawnIndex = entry.spawnIndex;
			IStandard->base.pIF->pStaticParams->playerMesh = entry.meshIndex;
			IStandard->base.pIF->pStaticParams->checkpoint = -1;
			m_debugNextmap = false;
		}
	}







	TString curMapName;
	TGO::Map_QueryName(curMapName);
	if (name != curMapName)

		IStandard->base.pIF->pStaticParams->checkpoint = -1;

	if (!name.Length() || m_queueMainMenu)
	{

		gGame->m_status.mapCompleted = false;
		return false;
	}

	TFileName fullPath;
	if (!TManager_Base::ConvertMapName(name, fullPath))
	{
		gGame->m_status.mapCompleted = false;
		return false;
	}
	m_queueMapChange = true;
	m_queueMapChangeName = name;
	TGCoreInterface::GetGCoreInterface()->PlayOutroMovie();
	return true;
}
bool TGameMapManager::Queue_MainMenu() // FUNCTION: SHH 0x101f2030 // Verify the queued menu flag and spawn-index reset. // FUNCTION: SHH360 0x822fca68
{
	m_queueMainMenu = true;
	IStandard->base.pIF->pStaticParams->spawnIndex = -1;
	return true;
}
void TGameMapManager::Frame_Finalize(TGame* pGame) // FUNCTION: SHH 0x101f2060 // FUNCTION: SHH360 0x823034b8
{
	static bool firstRun = true;
	if (m_queueMainMenu || m_queueMapChange || firstRun)
	{
		firstRun = false;
		if (IStandard->base.pIF->pStaticParams->logMemory)
		{
#ifdef _XBOX
			MainReportMemory("T:\\Memory.log");
			MainSummarizeMemory("T:\\MemorySummary.csv");
#else
			MainReportMemory("Memory.log");
			MainSummarizeMemory("MemorySummary.csv");
#endif
		}
		m_performanceTracker.LogOutput();
	}
	if (m_queueMainMenu)
	{
		m_queueMainMenu = false;
		Console_Save();
		TArray<TString> dParam;
		TArray<TString> dRemoveParam;
		TGCoreInterface::GetGCoreInterface()->GetRelaunchParameters(dParam, dRemoveParam, "");
		if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->rebootBetweenLevels)
		{
			gGame->Map_QueueChange(*m_queueMapChangeName);
		}
		else
		{
			if (IStandard->base.pRelaunch)
			{
				TString Params;
				for (int i = 0, num = dParam.Length(); i < num; i++)
				{
					Params.Append(TString(" %s", *dParam[i]));
				}
				_UI::ILoadingScreenManager::LoadingScreen_Shutdown();
				IStandard->base.pRelaunch(Params);
			}
			gGame->m_relaunch = true;
		}
	}
	if (m_queueMapChange)
	{
		m_queueMapChange = false;
		TString error;
		if (!IStandard->base.pIF->pStaticParams->sessionName.IsEmpty() && !IStandard->base.pIF->pStaticParams->nextmap && gGame->m_status.mapCompleted)
		{
			for (int i = 0; i < gGame->m_dManager.Length(); i++)
			{
				gGame->m_dManager[i]->Map_Completed();
			}
		}
		for (int i = 0; i < gGame->m_dManager.Length(); i++)
		{
			gGame->m_dManager[i]->Map_Ended();
		}
		if (m_queueMapChangeName.Length())
		{
			Console_Save();
			if (m_sameMap)
				IStandard->base.pIF->pStaticParams->resurrected++;
			else
				IStandard->base.pIF->pStaticParams->resurrected = 0;
			TArray<TString> dParam;
			TArray<TString> dRemoveParam;
			TGCoreInterface::GetGCoreInterface()->GetRelaunchParameters(dParam, dRemoveParam, m_queueMapChangeName);
			if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->rebootBetweenLevels)
			{
				gGame->Map_QueueChange(*m_queueMapChangeName);
			}
			else
			{
				if (IStandard->base.pRelaunch)
				{
					TString Params;
					for (int i = 0, num = dParam.Length(); i < num; i++)
					{
						Params.Append(TString(" %s", *dParam[i]));
					}
					_UI::ILoadingScreenManager::LoadingScreen_Shutdown();
					IStandard->base.pRelaunch(Params);
				}
				gGame->m_relaunch = true;
			}
			m_queueMapChangeName = "";
		}
	}
}
































void TGameMapManager::Console_Save() // FUNCTION: SHH 0x101f2700 // FUNCTION: SHH360 0x822fca98
{
	IStandard->base.pIF->lpConsole->SavePreferences();
	IStandard->base.pIF->lpConsole->SaveVariables();
}
// TGameMapManager::SortTimer
int TGameMapManager::SortTimer(const TGameMapManager::TLoadTimer* p1, const TGameMapManager::TLoadTimer* p2) // FUNCTION: SHH 0x101f2750 // FUNCTION: SHH360 0x822fcaf8
{
	if (p1->elapsed > p2->elapsed)
		return -1;
	if (p1->elapsed < p2->elapsed)
		return 1;
	return 0;
}

void TGameMapManager::LogLoad() // FUNCTION: SHH 0x101f2790 // Verify the PC assertion and load-time log referents. // FUNCTION: SHH360 0x822ffc88
{
	m_dLoadTimeMesh.Sort(SortTimer);

	float accumulatedTime = 0.0f;
	float totalTime = accumulatedTime;
	for (int i = 0; i < m_dLoadTimeMesh.Length(); ++i)
		totalTime += m_dLoadTimeMesh[i].elapsed;

	Log(TString("\n====== LOGGING MESHES (%.2f seconds)", totalTime));
	Log(TString("Prct LTime    ID      Name"));
	Log(TString("---- -----  --------  --------------"));

	int i;
	for (i = 0; i < m_dLoadTimeMesh.Length(); ++i)
	{
		TLoadTimer& timer = m_dLoadTimeMesh[i];
		TGMMesh* pMesh;
		TGMMeshSpec* pSpec;
		bool status = timer.pObject->Mesh_Get(pSpec, pMesh);
#ifdef _XBOX
		ASSERT(status);
#else




		ASSERT(status);
#endif
		Log(TString("%1.2f %5.3f  %7d   %s", timer.elapsed / totalTime, timer.elapsed, timer.pObject->id, pSpec->m_file.GetFullFilePath()));
		accumulatedTime += timer.elapsed;
		if (accumulatedTime >= totalTime * 0.95f)
			break;
	}
	// The count includes the row that crossed the reporting threshold.
	Log(TString("     %5.3f  [%d additional objects]", totalTime - accumulatedTime, m_dLoadTimeMesh.Length() - i));
}

// TGameDecalsXMLPreCacher::TSurface::XML_GetInstName
const char* TGameDecalsXMLPreCacher::TSurface::XML_GetInstName() const // FUNCTION: SHH 0x10203990 // FUNCTION: SHH360 0x822fcb38
{
	return XML_GetName();
}
inline void TGameDecalsXMLPreCacher::TSurface::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102039b0 // FUNCTION: SHH360 0x82305898
{
	TArray<TString> list;
	f.XML_ChildValueList("Material", list);
	for (int i = 0; i < list.Length(); ++i)
		IStandard->base.pIF->pRes->PreCache(list[i], RESOURCETYPE_MATERIAL, 0);
	list.Clear();
	f.XML_ChildValueList("ImpactParticleFXID", list);
	for (int i = 0; i < list.Length(); ++i)
		IStandard->base.pIF->pRes->PreCache(IFXHandleManager::GetStringTable()->GetGroupFilePath(TIDString(list[i])), RESOURCETYPE_PARTICLE_GROUP, 0);
	list.Clear();
}
inline TGameDecalsXMLPreCacher::TSurface* TGameDecalsXMLPreCacher::TSurfaceController::operator()(TXMLPropertyFormatter& f, const char* name) const
{
	if (StrICmp(name, TSurface::XML_GetName()) == 0 || StrICmp(name, "Defaults") == 0)
	{
		TSurface temp;
		temp.XML_Serialize(f);
	}
	return 0;
}
// TGameDecalsXMLPreCacher::TGenericDecalTemplate::XML_GetInstName
const char* TGameDecalsXMLPreCacher::TGenericDecalTemplate::XML_GetInstName() const // FUNCTION: SHH 0x101f6a70 // FUNCTION: SHH360 0x823023b0
{
	return XML_GetName();
}
inline void TGameDecalsXMLPreCacher::TGenericDecalTemplate::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementInstanceList(TSurfaceController(), tempArray, INT_MAX);
}
// TGameDecalsXMLPreCacher::TGenericDecalTemplate::~TGenericDecalTemplate
inline TGameDecalsXMLPreCacher::TGenericDecalTemplate::~TGenericDecalTemplate() // FUNCTION: SHH 0x102035d0 // Inlined by ClearAndDelete; the standalone copy needs its retail caller. // FUNCTION: SHH360 0x823039f0
{
	ClearAndDelete(tempArray);
}




inline TGameDecalsXMLPreCacher::TGenericDecalTemplate* TGameDecalsXMLPreCacher::TGenericDecalTemplateController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10203500 // FUNCTION: SHH360 0x82306dd0
{
	if (StrICmp(name, TGenericDecalTemplate::XML_GetName()) == 0)
	{
		TGenericDecalTemplate decalTemplate;
		decalTemplate.XML_Serialize(f);
	}
	return 0;
}
inline void TGameDecalsXMLPreCacher::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementInstanceList(TGenericDecalTemplateController(), tempProjTemplates, INT_MAX);
}



// TGameDecalsXMLPreCacher::~TGameDecalsXMLPreCacher
inline TGameDecalsXMLPreCacher::~TGameDecalsXMLPreCacher() // FUNCTION: SHH 0x101f50c0 // FUNCTION: SHH360 0x82305828
{
	ClearAndDelete(tempProjTemplates);
}






inline void TProjectilePreCacher::TPrimaryBlast::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10201f70 // FUNCTION: SHH360 0x82305cd0
{
	TString explosionFX;
	f.XML_Attr("ExplosionFX", explosionFX);
	if (!explosionFX.IsEmpty())
		IStandard->base.pIF->pRes->PreCache(IFXHandleManager::GetStringTable()->GetGroupFilePath(TIDString(explosionFX)), RESOURCETYPE_PARTICLE_GROUP, 0);
}
inline void TProjectilePreCacher::TExplosiveInfo::XML_Serialize(TXMLPropertyFormatter& f)
{
	TPrimaryBlast primaryBlast;
	f.XML_Element("PrimaryBlast", primaryBlast, 0, "id");
}
inline void TProjectilePreCacher::TRoundInformation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10201860 // FUNCTION: SHH360 0x823091f0
{
	TExplosiveInfo explosiveInfo;
	TString string;
	f.XML_Attr("Mesh", string);
	if (!string.IsEmpty())
		IStandard->base.pIF->pRes->PreCache(string, RESOURCETYPE_MODEL, 0);
	string.Empty();
	f.XML_Attr("TrailFX", string);
	if (!string.IsEmpty())
		IStandard->base.pIF->pRes->PreCache(IFXHandleManager::GetStringTable()->GetGroupFilePath(TIDString(string)), RESOURCETYPE_PARTICLE_GROUP, 0);
	f.XML_Element("ExplosiveInfo", explosiveInfo, 0, "id");
	string.Empty();
	f.XML_Attr("TracerTexture", string);
	if (!string.IsEmpty())
		IStandard->base.pIF->pRes->PreCache(string, RESOURCETYPE_TEXTURE, 0);
}




// TProjectilePreCacher::TWPTemplate::XML_GetInstName
const char* TProjectilePreCacher::TWPTemplate::XML_GetInstName() const // FUNCTION: SHH 0x102016d0 // FUNCTION: SHH360 0x822fcb58
{
	return XML_GetName();
}
inline void TProjectilePreCacher::TWPTemplate::XML_Serialize(TXMLPropertyFormatter& f)
{
	TRoundInformation roundInfo;
	f.XML_Element("RoundInformation", roundInfo, 0, "id");
}
inline TProjectilePreCacher::TWPTemplate* TProjectilePreCacher::TWPTemplateController::operator()(TXMLPropertyFormatter& f, const char* name) const
{
	if (StrICmp(name, TWPTemplate::XML_GetName()) == 0)
	{
		TWPTemplate temp;
		XML_SerializationDelegate(temp, f);
	}
	return 0;
}
inline void TProjectilePreCacher::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementInstanceList(TWPTemplateController(), tempProjTemplates, INT_MAX);
}







// TProjectilePreCacher::~TProjectilePreCacher
inline TProjectilePreCacher::~TProjectilePreCacher() // FUNCTION: SHH 0x101f5130 // FUNCTION: SHH360 0x82303a38
{
	ClearAndDelete(tempProjTemplates);
}




// TSurfacePropsPreCacher::TBasePropertyGroupPreCache::XML_GetInstName
const char* TSurfacePropsPreCacher::TBasePropertyGroupPreCache::XML_GetInstName() const // FUNCTION: SHH 0x101f7360 // FUNCTION: SHH360 0x82302438
{
	return XML_GetName();
}
const char* TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache::XML_GetInstName() const // FUNCTION: SHH 0x10200240 // FUNCTION: SHH360 0x822fcb98
{
	return XML_GetName();
}
inline void TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10200260 // FUNCTION: SHH360 0x82305da0
{
	TIDString m_idsBulletImpactVFX;
	TIDString m_idsShotgunImpactVFX;
	TIDString m_idsRifleImpactVFX;
	TIDString m_idsLaserImpactVFX;
	f.XML_Attr("bulletImpactVFX", m_idsBulletImpactVFX);
	f.XML_Attr("shotgunImpactVFX", m_idsShotgunImpactVFX);
	f.XML_Attr("rifleImpactVFX", m_idsRifleImpactVFX);
	f.XML_Attr("laserImpactVFX", m_idsLaserImpactVFX);
	if (f.XML_IsReading())
	{
		if (!m_idsBulletImpactVFX.IsEmpty())
			IFXHandleManager::PreCacheEffect(TIDString(m_idsBulletImpactVFX));
		if (!m_idsShotgunImpactVFX.IsEmpty())
			IFXHandleManager::PreCacheEffect(TIDString(m_idsShotgunImpactVFX));
		if (!m_idsRifleImpactVFX.IsEmpty())
			IFXHandleManager::PreCacheEffect(TIDString(m_idsRifleImpactVFX));
		if (!m_idsLaserImpactVFX.IsEmpty())
			IFXHandleManager::PreCacheEffect(TIDString(m_idsLaserImpactVFX));
	}
}











inline TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache* TSurfacePropsPreCacher::TBasePropertyGroupPreCache::TBasePropertyControllerPreCache::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x102001b0 // FUNCTION: SHH360 0x82305fb0
{
	if (StrICmp(name, THavokFacePropertyPreCache::XML_GetName()) == 0)
	{
		THavokFacePropertyPreCache* pProperty = new THavokFacePropertyPreCache;
		pProperty->XML_Serialize(f);
		return pProperty;
	}
	return 0;
}
inline void TSurfacePropsPreCacher::TBasePropertyGroupPreCache::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementInstanceList(TBasePropertyControllerPreCache(), tempArray, INT_MAX);
}
inline TSurfacePropsPreCacher::TBasePropertyGroupPreCache* TSurfacePropsPreCacher::TPropertyGroupControllerPreCache::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x101ffdb0 // FUNCTION: SHH360 0x82306ea8
{
	if (StrICmp(name, TBasePropertyGroupPreCache::XML_GetName()) == 0)
	{
		TBasePropertyGroupPreCache* pGroup = new TBasePropertyGroupPreCache;
		pGroup->XML_Serialize(f);
		return pGroup;
	}
	return 0;
}
inline void TSurfacePropsPreCacher::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementInstanceList(TPropertyGroupControllerPreCache(), tempArray, INT_MAX);
}




// TSurfacePropsPreCacher::~TSurfacePropsPreCacher
inline TSurfacePropsPreCacher::TBasePropertyGroupPreCache::~TBasePropertyGroupPreCache()
{
	ClearAndDelete(tempArray);
}

inline TSurfacePropsPreCacher::~TSurfacePropsPreCacher() // FUNCTION: SHH 0x101f51a0 // FUNCTION: SHH360 0x82305860
{
	ClearAndDelete(tempArray);
}

bool TGameMapManager::IncludePreCacheStep() // FUNCTION: SHH 0x101f2c60 // FUNCTION: SHH360 0x822fcba8
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->bDisablePrecache)
		return false;

	return true;
}

















void TGameMapManager::PreCacheLevelSpecialCases(TString mapName) // FUNCTION: SHH 0x101f2c90 // FUNCTION: SHH360 0x822fe2a0
{
	if (IStandard->base.pIF->pRes->IsPackMode())
		return;
	ILevelProperties* pProps = ILevelProperties::GetGlobalInstance();
	TString renderableSceneName = mapName;
	if (pProps && pProps->m_strMYSFile.Length())
	{
		renderableSceneName = pProps->m_strMYSFile;
		renderableSceneName.Path_GetName();
	}
	if (IncludePreCacheStep())
	{
		TFileName unusedFileName;
		TGameLoadLog::Message("\t\tPreCaching SFX", true, true);
		ILevelProperties::GetGlobalInstance()->PreCache();
		TString capsName = mapName;
		capsName.ToUpper();
		if (gGame && gGame->m_pDialogueEngine)
			gGame->m_pDialogueEngine->PreCache(capsName);
		TGameLoadLog::Message("\t\tPreCaching Level Audio", true, true);
		gGame->PreCacheLevelSound();
		TGameLoadLog::Message("\t\tPreCaching Level FX", true, true);
		gGame->PreCacheSpecialFX();
		TGameLoadLog::Message("\t\tPreCaching Weapons", true, true);
		TWeaponManager::GetInstance()->PreCache();
		{
			TString navMeshFilename = mapName;
			if (pProps && pProps->m_strMYSFile.Length())
			{
				navMeshFilename = pProps->m_strMYSFile;
				navMeshFilename.Path_GetName();
			}
			navMeshFilename.Append(".nvm");
			if (IStandard->base.pIF->pRes->QueryResourceExists(navMeshFilename, RESOURCETYPE_NAVMESH_DATA))
				IStandard->base.pIF->pRes->PreCache(navMeshFilename, RESOURCETYPE_NAVMESH_DATA, 0);
		}
		TGameLoadLog::Message("\t\tPreCaching Physics", true, true);
		physics::world::PreCache(renderableSceneName);
	}
	TGameLoadLog::Message("\t\tPreCaching Render Scene", true, true);
	IRes()->PreCache(renderableSceneName, RESOURCETYPE_RENDERSCENE, 0);
}

























void TGameMapManager::PreCacheGlobalSpecialCases() // FUNCTION: SHH 0x101f3150 // FUNCTION: SHH360 0x8230d170
{
	if (IStandard->base.pIF->pRes->IsPackMode())
		return;
	if (!IncludePreCacheStep())
		return;
	TGameLoadLog::Message("\t\tPrecaching Audio", true, true);
	gGame->PreCacheGlobalSound();
	TGameLoadLog::Message("\t\tPrecaching Persistent", true, true);
	if (TStandardPersistent* pPersist = TStandardPersistent::Get(false))
	{
		if (pPersist->pCharacter)
		{
			pPersist->pCharacter->PreCache();
			if (pPersist->m_pCameraManager)
				pPersist->m_pCameraManager->PreCache();
		}
	}
	TXMLTextReaderParams params;
	TFileName path;
	TGameLoadLog::Message("\t\tPrecaching Surface Props", true, true);
	if (IResource()->QueryPath("SurfaceProps", RESOURCETYPE_XML, path))
	{
		IResource()->PreCache(path, RESOURCETYPE_XML, 0);
		TSurfacePropsPreCacher preCacher;
		TXMLDataLoader::XML_Deserialize("SurfacePropList", preCacher, path, false);
	}
	TGameLoadLog::Message("\t\tPrecaching Projectiles", true, true);
	if (IResource()->QueryPath("Projectiles", RESOURCETYPE_XML, path))
	{
		IResource()->PreCache(path, RESOURCETYPE_XML, 0);
		TProjectilePreCacher projectilePreCacher;
		TXMLDataLoader::XML_Deserialize("Projectiles", projectilePreCacher, path, false);
	}
	TGameLoadLog::Message("\t\tPrecaching Decals", true, true);
	if (IResource()->QueryPath("GameDecals", RESOURCETYPE_XML, path))
	{
		IStandard->base.pIF->pRes->PreCache(path, RESOURCETYPE_XML, 0);
		TGameDecalsXMLPreCacher gameDecalsPreCacher;
		TXMLDataLoader::XML_Deserialize("GameDecalDefinitions", gameDecalsPreCacher, path, false);
	}
	TFootstepManager::PreCache();
	TGameLoadLog::Message("\t\tPrecaching Weather", true, true);
























#ifdef _XBOX
	TTimerManager::XboxPushTimer(__FILE__, __LINE__, "Weather_System_Precache");
	g_pRndWeatherMgr->PreCache();
	TTimerManager::XboxPopTimer(__FILE__, __LINE__);
#else


	TTimerManager::PushTimer(__FILE__, __LINE__, "Weather_System_Precache");
	g_pRndWeatherMgr->PreCache();
	TTimerManager::PopTimer(__FILE__, __LINE__);
#endif
}
// FUNCTION: SHH 0x101f36f0 static ValidateName // FUNCTION: SHH360 0x822fc128 static ValidateName
#include "ISectorInfo.h"
#include "StdRTTI.h"
#include "IStreamGroup.h"
#include "IStreamBucket.h"
struct ISectorInfo;
struct IInstance;
struct IStreamGroup;
struct TRTTI;
struct IInteractiveMeshTrigger;

// FUNCTION: SHH 0x101f5620 ??0?$TArray@PAUISectorInfo@@@@QAE@XZ // FUNCTION: SHH360 0x822fcc58
// FUNCTION: SHH 0x101f56a0 ??1?$TArray@PAUISectorInfo@@@@UAE@XZ // FUNCTION: SHH360 0x82300238
// FUNCTION: SHH 0x101f5790 ?Clear@?$TArray@PAUISectorInfo@@@@QAEXXZ // FUNCTION: SHH360 0x823002b0
// FUNCTION: SHH 0x101f5810 ?OnHeapSwitch@?$TArray@PAUISectorInfo@@@@UAEXXZ // FUNCTION: SHH360 0x822fccb0
// FUNCTION: SHH 0x101f5850 ?OnHeapReset@?$TArray@PAUISectorInfo@@@@UAEXXZ // FUNCTION: SHH360 0x823002f8
// FUNCTION: SHH 0x101f5910 ?SetLength@?$TArray@PAUISectorInfo@@@@QAEXHABQAUISectorInfo@@@Z // FUNCTION: SHH360 0x82303ab8
// FUNCTION: SHH 0x101f5e50 ?Clear@?$TArray@PAUIInstance@@@@QAEXXZ // FUNCTION: SHH360 0x82300440
// FUNCTION: SHH 0x101f5ed0 ?Remove@?$TArray@PAUIInstance@@@@QAE_NH@Z // FUNCTION: SHH360 0x82302550
// FUNCTION: SHH 0x101f5f40 ??0?$TArray@PAUIStreamGroup@@@@QAE@XZ // FUNCTION: SHH360 0x822fcd50
// FUNCTION: SHH 0x101f5fc0 ??1?$TArray@PAUIStreamGroup@@@@UAE@XZ // FUNCTION: SHH360 0x82300488
// FUNCTION: SHH 0x101f60b0 ?OnHeapSwitch@?$TArray@PAUIStreamGroup@@@@UAEXXZ // FUNCTION: SHH360 0x822fcda8
// FUNCTION: SHH 0x101f60f0 ?OnHeapReset@?$TArray@PAUIStreamGroup@@@@UAEXXZ // FUNCTION: SHH360 0x82300500
// FUNCTION: SHH 0x101f6220 ??$rtti_cast@UISectorInfo@@@@YAPAUISectorInfo@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x822fe6b8
// FUNCTION: SHH 0x101f6290 ??$rtti_cast@UIStreamGroup@@@@YAPAUIStreamGroup@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x822fe728
// FUNCTION: SHH 0x101f6300 ??$rtti_cast@UIStreamBucket@@@@YAPAUIStreamBucket@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x822fe798
// FUNCTION: SHH 0x101f6370 ??0?$TArray@PAUIInteractiveMeshTrigger@@@@QAE@XZ // FUNCTION: SHH360 0x822fcdc8
// FUNCTION: SHH 0x101f63f0 ??1?$TArray@PAUIInteractiveMeshTrigger@@@@UAE@XZ // FUNCTION: SHH360 0x82300568
// FUNCTION: SHH 0x101f64e0 ?OnHeapSwitch@?$TArray@PAUIInteractiveMeshTrigger@@@@UAEXXZ // FUNCTION: SHH360 0x822fce20
// FUNCTION: SHH 0x101f6520 ?OnHeapReset@?$TArray@PAUIInteractiveMeshTrigger@@@@UAEXXZ // FUNCTION: SHH360 0x823005e0
// FUNCTION: SHH 0x101f9f90 ??_G?$TArray@PAUISectorInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300af8
// FUNCTION: SHH 0x101fa010 ??_E?$TArray@PAUIStreamGroup@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300b98
// FUNCTION: SHH 0x101fa050 ??_E?$TArray@PAUIInteractiveMeshTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300be8
// FUNCTION: SHH 0x101fa440 ?At@?$TArray@PAUISectorInfo@@@@QAEAAPAUISectorInfo@@H@Z // FUNCTION: SHH360 0x822fd168
// FUNCTION: SHH 0x101fa530 ?Erase@?$TArray@PAUISectorInfo@@@@QAEXPAPAUISectorInfo@@0@Z // FUNCTION: SHH360 0x82300dc8
// FUNCTION: SHH 0x101fa610 ?Expand@?$TArray@PAUISectorInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x823029d8
// FUNCTION: SHH 0x101faa30 ?At@?$TArray@PAUIInstance@@@@QAEAAPAUIInstance@@H@Z // FUNCTION: SHH360 0x822fd348
// FUNCTION: SHH 0x101fab20 ?At@?$TArray@PAUIInteractiveMeshTrigger@@@@QAEAAPAUIInteractiveMeshTrigger@@H@Z // FUNCTION: SHH360 0x822fd408
// FUNCTION: SHH 0x101fcfd0 ?SetAllocLength@?$TArray@PAUISectorInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82301028
// FUNCTION: SHH 0x101fee30 ?Allocate@?$TArray@PAUISectorInfo@@@@CAPAPAUISectorInfo@@H@Z // FUNCTION: SHH360 0x822fdd10

template TArray<ISectorInfo*>::TArray();
template TArray<ISectorInfo*>::~TArray();
template void TArray<ISectorInfo*>::Clear();
template void TArray<ISectorInfo*>::OnHeapSwitch();
template void TArray<ISectorInfo*>::OnHeapReset();
template void TArray<ISectorInfo*>::SetLength(int, ISectorInfo* const&);
template void TArray<IInstance*>::Clear();
template bool TArray<IInstance*>::Remove(int);
template TArray<IStreamGroup*>::TArray();
template TArray<IStreamGroup*>::~TArray();
template void TArray<IStreamGroup*>::OnHeapSwitch();
template void TArray<IStreamGroup*>::OnHeapReset();
template ISectorInfo* rtti_cast<ISectorInfo>(TRTTI*);
template IStreamGroup* rtti_cast<IStreamGroup>(TRTTI*);
template IStreamBucket* rtti_cast<IStreamBucket>(TRTTI*);
template TArray<IInteractiveMeshTrigger*>::TArray();
template TArray<IInteractiveMeshTrigger*>::~TArray();
template void TArray<IInteractiveMeshTrigger*>::OnHeapSwitch();
template void TArray<IInteractiveMeshTrigger*>::OnHeapReset();
template ISectorInfo*& TArray<ISectorInfo*>::At(int);
template void TArray<ISectorInfo*>::Erase(ISectorInfo**, ISectorInfo**);
template void TArray<ISectorInfo*>::Expand(int);
template IInstance*& TArray<IInstance*>::At(int);
template IInteractiveMeshTrigger*& TArray<IInteractiveMeshTrigger*>::At(int);
template void TArray<ISectorInfo*>::SetAllocLength(int);
template ISectorInfo** TArray<ISectorInfo*>::Allocate(int);


// FUNCTION: SHH 0x101f5090 ??1TPerformanceTracker@@QAE@XZ // Verify the implicit destructor emitted by TGameMapManager. // FUNCTION: SHH360 0x823022d0
// FUNCTION: SHH 0x101f5210 ??0?$TArray@UTNode@TPerformanceTracker@@@@QAE@XZ // FUNCTION: SHH360 0x822fcbd8
template TArray<TPerformanceTracker::TNode>::TArray();
// FUNCTION: SHH 0x101f5290 ??1?$TArray@UTNode@TPerformanceTracker@@@@UAE@XZ // FUNCTION: SHH360 0x82300158
template TArray<TPerformanceTracker::TNode>::~TArray();
// FUNCTION: SHH 0x101f53a0 ?OnHeapSwitch@?$TArray@UTNode@TPerformanceTracker@@@@UAEXXZ // FUNCTION: SHH360 0x822fcc30
template void TArray<TPerformanceTracker::TNode>::OnHeapSwitch();
// FUNCTION: SHH 0x101f53e0 ?OnHeapReset@?$TArray@UTNode@TPerformanceTracker@@@@UAEXXZ // FUNCTION: SHH360 0x823001d0
template void TArray<TPerformanceTracker::TNode>::OnHeapReset();
// FUNCTION: SHH 0x101f54c0 ?Add@?$TArray@UTNode@TPerformanceTracker@@@@QAEHABUTNode@TPerformanceTracker@@@Z // FUNCTION: SHH360 0x823041f0
template int TArray<TPerformanceTracker::TNode>::Add(TPerformanceTracker::TNode const&);
// FUNCTION: SHH 0x101f5a10 ??0?$TArray@UTLoadTimer@TGameMapManager@@@@QAE@XZ // FUNCTION: SHH360 0x822fccd0
template TArray<TGameMapManager::TLoadTimer>::TArray();
// FUNCTION: SHH 0x101f5a90 ??1?$TArray@UTLoadTimer@TGameMapManager@@@@UAE@XZ // FUNCTION: SHH360 0x82300360
template TArray<TGameMapManager::TLoadTimer>::~TArray();
// FUNCTION: SHH 0x101f5ba0 ?OnHeapSwitch@?$TArray@UTLoadTimer@TGameMapManager@@@@UAEXXZ // FUNCTION: SHH360 0x822fcd28
template void TArray<TGameMapManager::TLoadTimer>::OnHeapSwitch();
// FUNCTION: SHH 0x101f5be0 ?OnHeapReset@?$TArray@UTLoadTimer@TGameMapManager@@@@UAEXXZ // FUNCTION: SHH360 0x823003d8
template void TArray<TGameMapManager::TLoadTimer>::OnHeapReset();
// FUNCTION: SHH 0x101f5cc0 ?Add@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEHABUTLoadTimer@TGameMapManager@@@Z // FUNCTION: SHH360 0x823042b8
template int TArray<TGameMapManager::TLoadTimer>::Add(TGameMapManager::TLoadTimer const&);
// FUNCTION: SHH 0x101f5e20 ?Sort@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXP6AHPBUTLoadTimer@TGameMapManager@@0@Z@Z // FUNCTION: SHH360 0x822fe610
template void TArray<TGameMapManager::TLoadTimer>::Sort(int (__cdecl*)(TGameMapManager::TLoadTimer const*, TGameMapManager::TLoadTimer const*));
// FUNCTION: SHH 0x101f9f50 ??_E?$TArray@UTNode@TPerformanceTracker@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300aa8
// FUNCTION: SHH 0x101f9fd0 ??_G?$TArray@UTLoadTimer@TGameMapManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300b48
// FUNCTION: SHH 0x101fa1d0 ?At@?$TArray@UTNode@TPerformanceTracker@@@@QAEAAUTNode@TPerformanceTracker@@H@Z // FUNCTION: SHH360 0x822fd0e0
template TPerformanceTracker::TNode& TArray<TPerformanceTracker::TNode>::At(int);
// FUNCTION: SHH 0x101fa2c0 ?Expand@?$TArray@UTNode@TPerformanceTracker@@@@AAEXH@Z // FUNCTION: SHH360 0x82303c10
template void TArray<TPerformanceTracker::TNode>::Expand(int);
// FUNCTION: SHH 0x101fa360 ?MoveToNewBuffer@?$TArray@UTNode@TPerformanceTracker@@@@AAEXXZ // FUNCTION: SHH360 0x82302958
template void TArray<TPerformanceTracker::TNode>::MoveToNewBuffer();
// FUNCTION: SHH 0x101fa6b0 ?At@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEAAUTLoadTimer@TGameMapManager@@H@Z // Verify emission from the reconstructed LogLoad caller. // FUNCTION: SHH360 0x822fd210
// FUNCTION: SHH 0x101fa7a0 ?Sort@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXHHP6AHPBUTLoadTimer@TGameMapManager@@0@Z@Z // FUNCTION: SHH360 0x822fd298
template void TArray<TGameMapManager::TLoadTimer>::Sort(int, int, int (__cdecl*)(TGameMapManager::TLoadTimer const*, TGameMapManager::TLoadTimer const*));
// FUNCTION: SHH 0x101fa8b0 ?Expand@?$TArray@UTLoadTimer@TGameMapManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82303cb8
template void TArray<TGameMapManager::TLoadTimer>::Expand(int);
// FUNCTION: SHH 0x101fa950 ?MoveToNewBuffer@?$TArray@UTLoadTimer@TGameMapManager@@@@AAEXXZ // FUNCTION: SHH360 0x82302a80
template void TArray<TGameMapManager::TLoadTimer>::MoveToNewBuffer();
// FUNCTION: SHH 0x101fcd50 ?SetAllocLength@?$TArray@UTNode@TPerformanceTracker@@@@QAEXH@Z // FUNCTION: SHH360 0x82302b20
template void TArray<TPerformanceTracker::TNode>::SetAllocLength(int);
// FUNCTION: SHH 0x101fcf80 ?Allocate@?$TArray@UTNode@TPerformanceTracker@@@@CAPAUTNode@TPerformanceTracker@@H@Z // FUNCTION: SHH360 0x822fd978
template TPerformanceTracker::TNode* TArray<TPerformanceTracker::TNode>::Allocate(int);
// FUNCTION: SHH 0x101fd180 ?SetAllocLength@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82302c10
template void TArray<TGameMapManager::TLoadTimer>::SetAllocLength(int);
// FUNCTION: SHH 0x101fd3b0 ?Allocate@?$TArray@UTLoadTimer@TGameMapManager@@@@CAPAUTLoadTimer@TGameMapManager@@H@Z // FUNCTION: SHH360 0x822fd9a8
// FUNCTION: SHH 0x101fed20 ?Erase@?$TArray@UTNode@TPerformanceTracker@@@@QAEXPAUTNode@TPerformanceTracker@@0@Z // FUNCTION: SHH360 0x822fe978
template void TArray<TPerformanceTracker::TNode>::Erase(TPerformanceTracker::TNode*, TPerformanceTracker::TNode*);
// FUNCTION: SHH 0x101fee80 ?Erase@?$TArray@UTLoadTimer@TGameMapManager@@@@QAEXPAUTLoadTimer@TGameMapManager@@0@Z // FUNCTION: SHH360 0x822feab0
template void TArray<TGameMapManager::TLoadTimer>::Erase(TGameMapManager::TLoadTimer*, TGameMapManager::TLoadTimer*);

// FUNCTION: SHH 0x101f66c0 ??0?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAE@XZ // FUNCTION: SHH360 0x822fcec0
template TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::TArray();
// FUNCTION: SHH 0x101f6740 ??1?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAE@XZ // FUNCTION: SHH360 0x82300728
template TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::~TArray();
// FUNCTION: SHH 0x101f6830 ?OnHeapSwitch@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x822fcf18
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f6870 ?OnHeapReset@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x823007a0
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::OnHeapReset();
// FUNCTION: SHH 0x101f6930 ??$ClearAndDelete@U?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@@@YAXAAU?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@@Z // FUNCTION: SHH360 0x82304378
template void ClearAndDelete<TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*> >(TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>&);
// FUNCTION: SHH 0x101f6a90 ??1?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAE@XZ // FUNCTION: SHH360 0x82300648
template TArray<TGameDecalsXMLPreCacher::TSurface*>::~TArray();
// FUNCTION: SHH 0x101f6b80 ?OnHeapSwitch@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x822fcea0
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f6bc0 ?OnHeapReset@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x823006c0
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::OnHeapReset();
// FUNCTION: SHH 0x101f6c80 ??$ClearAndDelete@U?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@@@YAXAAU?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@@Z // FUNCTION: SHH360 0x823025b0
template void ClearAndDelete<TArray<TGameDecalsXMLPreCacher::TSurface*> >(TArray<TGameDecalsXMLPreCacher::TSurface*>&);
// FUNCTION: SHH 0x101f6d20 ??1?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAE@XZ // FUNCTION: SHH360 0x82300808
template TArray<TProjectilePreCacher::TWPTemplate*>::~TArray();
// FUNCTION: SHH 0x101f6e10 ?OnHeapSwitch@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x822fcf90
template void TArray<TProjectilePreCacher::TWPTemplate*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f6e50 ?OnHeapReset@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x82300880
template void TArray<TProjectilePreCacher::TWPTemplate*>::OnHeapReset();
// FUNCTION: SHH 0x101f6f10 ??$ClearAndDelete@U?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@@@YAXAAU?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@@Z // FUNCTION: SHH360 0x823026e8
template void ClearAndDelete<TArray<TProjectilePreCacher::TWPTemplate*> >(TArray<TProjectilePreCacher::TWPTemplate*>&);
// FUNCTION: SHH 0x101f6fb0 ??0?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAE@XZ // FUNCTION: SHH360 0x822fd028
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::TArray();
// FUNCTION: SHH 0x101f7030 ??1?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAE@XZ // FUNCTION: SHH360 0x823009c8
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::~TArray();
// FUNCTION: SHH 0x101f7120 ?OnHeapSwitch@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x822fd080
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f7160 ?OnHeapReset@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x82300a40
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::OnHeapReset();
// FUNCTION: SHH 0x101f7220 ??$ClearAndDelete@U?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@@YAXAAU?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@Z // FUNCTION: SHH360 0x823044d8
template void ClearAndDelete<TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*> >(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>&);
// FUNCTION: SHH 0x101f7380 ??1?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAE@XZ // FUNCTION: SHH360 0x823008e8
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::~TArray();
// FUNCTION: SHH 0x101f7470 ?OnHeapSwitch@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x822fd008
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::OnHeapSwitch();
// FUNCTION: SHH 0x101f74b0 ?OnHeapReset@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEXXZ // FUNCTION: SHH360 0x82300960
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::OnHeapReset();
// FUNCTION: SHH 0x101f7570 ??$ClearAndDelete@U?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@@YAXAAU?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@@Z // FUNCTION: SHH360 0x82302820
template void ClearAndDelete<TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*> >(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>&);
// FUNCTION: SHH 0x101fa090 ??_G?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300c38
// FUNCTION: SHH 0x101fa0d0 ??_E?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300c88
// FUNCTION: SHH 0x101fa110 ??_E?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300cd8
// FUNCTION: SHH 0x101fa150 ??_E?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300d28
// FUNCTION: SHH 0x101fa190 ??_G?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82300d78
// FUNCTION: SHH 0x101fac10 ?Clear@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEXXZ // FUNCTION: SHH360 0x82300e70
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::Clear();
// FUNCTION: SHH 0x101fac90 ?Clear@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXXZ // FUNCTION: SHH360 0x82300eb8
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Clear();
// FUNCTION: SHH 0x101fad10 ?Clear@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXXZ // FUNCTION: SHH360 0x82300f00
template void TArray<TProjectilePreCacher::TWPTemplate*>::Clear();
// FUNCTION: SHH 0x101fad90 ?Clear@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXXZ // FUNCTION: SHH360 0x82300f48
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Clear();
// FUNCTION: SHH 0x101fae10 ?Clear@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXXZ // FUNCTION: SHH360 0x82300f90
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Clear();
// FUNCTION: SHH 0x101fd400 ?At@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEAAPAUTSurface@TGameDecalsXMLPreCacher@@H@Z // FUNCTION: SHH360 0x822fd9f0
template TGameDecalsXMLPreCacher::TSurface*& TArray<TGameDecalsXMLPreCacher::TSurface*>::At(int);
// FUNCTION: SHH 0x101fd4f0 ??4?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>& TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::operator=(TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*> const&);
// FUNCTION: SHH 0x101fd5d0 ?At@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEAAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@H@Z // FUNCTION: SHH360 0x822fda80
template TGameDecalsXMLPreCacher::TGenericDecalTemplate*& TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::At(int);
// FUNCTION: SHH 0x101fd6c0 ?Add@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEHABQAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@Z // FUNCTION: SHH360 0x82303e40
template int TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Add(TGameDecalsXMLPreCacher::TGenericDecalTemplate* const&);
// FUNCTION: SHH 0x101fd820 ??4?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TProjectilePreCacher::TWPTemplate*>& TArray<TProjectilePreCacher::TWPTemplate*>::operator=(TArray<TProjectilePreCacher::TWPTemplate*> const&);
// FUNCTION: SHH 0x101fd900 ?At@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEAAPAUTWPTemplate@TProjectilePreCacher@@H@Z // FUNCTION: SHH360 0x822fdb10
template TProjectilePreCacher::TWPTemplate*& TArray<TProjectilePreCacher::TWPTemplate*>::At(int);
// FUNCTION: SHH 0x101fd9f0 ?Add@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEHABQAUTWPTemplate@TProjectilePreCacher@@@Z // FUNCTION: SHH360 0x82303f20
template int TArray<TProjectilePreCacher::TWPTemplate*>::Add(TProjectilePreCacher::TWPTemplate* const&);
// FUNCTION: SHH 0x101fdb50 ?At@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEAAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z // FUNCTION: SHH360 0x822fdba0
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*& TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::At(int);
// FUNCTION: SHH 0x101fdc40 ??4?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>& TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::operator=(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*> const&);
// FUNCTION: SHH 0x101fdd20 ?At@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEAAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z // FUNCTION: SHH360 0x822fdc30
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache*& TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::At(int);
// FUNCTION: SHH 0x101fde10 ?Add@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEHABQAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@Z // FUNCTION: SHH360 0x823040e0
template int TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Add(TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const&);
// FUNCTION: SHH 0x101fef80 ?Reset@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXXZ
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Reset();
// FUNCTION: SHH 0x101ff030 ?Add@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXABU1@@Z
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Add(TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*> const&);
// FUNCTION: SHH 0x101ff0c0 ?Erase@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@0@Z // FUNCTION: SHH360 0x822fedb0
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Erase(TGameDecalsXMLPreCacher::TGenericDecalTemplate**, TGameDecalsXMLPreCacher::TGenericDecalTemplate**);
// FUNCTION: SHH 0x101ff1a0 ?Expand@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@AAEXH@Z // FUNCTION: SHH360 0x82302e00
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Expand(int);
// FUNCTION: SHH 0x101ff240 ?MoveToNewBuffer@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@AAEXXZ // FUNCTION: SHH360 0x823012a0
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101ff2f0 ?Reset@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXXZ
template void TArray<TProjectilePreCacher::TWPTemplate*>::Reset();
// FUNCTION: SHH 0x101ff3a0 ?Add@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXABU1@@Z
template void TArray<TProjectilePreCacher::TWPTemplate*>::Add(TArray<TProjectilePreCacher::TWPTemplate*> const&);
// FUNCTION: SHH 0x101ff430 ?Erase@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXPAPAUTWPTemplate@TProjectilePreCacher@@0@Z // FUNCTION: SHH360 0x822fee78
template void TArray<TProjectilePreCacher::TWPTemplate*>::Erase(TProjectilePreCacher::TWPTemplate**, TProjectilePreCacher::TWPTemplate**);
// FUNCTION: SHH 0x101ff510 ?Expand@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@AAEXH@Z // FUNCTION: SHH360 0x82302ea8
template void TArray<TProjectilePreCacher::TWPTemplate*>::Expand(int);
// FUNCTION: SHH 0x101ff5b0 ?MoveToNewBuffer@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@AAEXXZ // FUNCTION: SHH360 0x82301330
template void TArray<TProjectilePreCacher::TWPTemplate*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101ff660 ?Reset@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXXZ
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Reset();
// FUNCTION: SHH 0x101ff710 ?Add@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXABU1@@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Add(TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*> const&);
// FUNCTION: SHH 0x101ff7a0 ?Erase@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z // FUNCTION: SHH360 0x822ff008
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Erase(TSurfacePropsPreCacher::TBasePropertyGroupPreCache**, TSurfacePropsPreCacher::TBasePropertyGroupPreCache**);
// FUNCTION: SHH 0x101ff880 ?Expand@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXH@Z // FUNCTION: SHH360 0x82302ff8
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Expand(int);
// FUNCTION: SHH 0x101ff920 ?MoveToNewBuffer@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXXZ // FUNCTION: SHH360 0x82301450
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101ffec0 ??0?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAE@XZ // FUNCTION: SHH360 0x822fcfb0
template TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::TArray();
// FUNCTION: SHH 0x10200f10 ?Add@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEHABQAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@Z // FUNCTION: SHH360 0x82304000
template int TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Add(TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache* const&);
// FUNCTION: SHH 0x10201070 ?Expand@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXH@Z // FUNCTION: SHH360 0x82302f50
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Expand(int);
// FUNCTION: SHH 0x10201110 ?MoveToNewBuffer@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@AAEXXZ // FUNCTION: SHH360 0x823013c0
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10203650 ??0?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAE@XZ // FUNCTION: SHH360 0x822fce48
template TArray<TGameDecalsXMLPreCacher::TSurface*>::TArray();
// FUNCTION: SHH 0x10204570 ?Add@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEHABQAUTSurface@TGameDecalsXMLPreCacher@@@Z // FUNCTION: SHH360 0x82303d60
template int TArray<TGameDecalsXMLPreCacher::TSurface*>::Add(TGameDecalsXMLPreCacher::TSurface* const&);
// FUNCTION: SHH 0x102046d0 ?Expand@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@AAEXH@Z // FUNCTION: SHH360 0x82302d58
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::Expand(int);
// FUNCTION: SHH 0x10204770 ?MoveToNewBuffer@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@AAEXXZ // FUNCTION: SHH360 0x82301210
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10204910 ?SetAllocLength@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEXH@Z // FUNCTION: SHH360 0x823014e0
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::SetAllocLength(int);
// FUNCTION: SHH 0x10204ac0 ?Allocate@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@CAPAPAUTSurface@TGameDecalsXMLPreCacher@@H@Z // FUNCTION: SHH360 0x822fde00
template TGameDecalsXMLPreCacher::TSurface** TArray<TGameDecalsXMLPreCacher::TSurface*>::Allocate(int);
// FUNCTION: SHH 0x10204b10 ?SetAllocLength@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXH@Z // FUNCTION: SHH360 0x823015f8
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::SetAllocLength(int);
// FUNCTION: SHH 0x10204cc0 ?Allocate@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@CAPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@H@Z // FUNCTION: SHH360 0x822fde28
template TGameDecalsXMLPreCacher::TGenericDecalTemplate** TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Allocate(int);
// FUNCTION: SHH 0x10204d10 ??$Add@PBQAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAEXPBQAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@0@Z
template void TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate*>::Add<TGameDecalsXMLPreCacher::TGenericDecalTemplate* const*>(TGameDecalsXMLPreCacher::TGenericDecalTemplate* const*, TGameDecalsXMLPreCacher::TGenericDecalTemplate* const*);
// FUNCTION: SHH 0x10204d50 ?SetAllocLength@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXH@Z // FUNCTION: SHH360 0x82301710
template void TArray<TProjectilePreCacher::TWPTemplate*>::SetAllocLength(int);
// FUNCTION: SHH 0x10204f00 ?Allocate@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@CAPAPAUTWPTemplate@TProjectilePreCacher@@H@Z // FUNCTION: SHH360 0x822fde50
template TProjectilePreCacher::TWPTemplate** TArray<TProjectilePreCacher::TWPTemplate*>::Allocate(int);
// FUNCTION: SHH 0x10204f50 ??$Add@PBQAUTWPTemplate@TProjectilePreCacher@@@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAEXPBQAUTWPTemplate@TProjectilePreCacher@@0@Z
template void TArray<TProjectilePreCacher::TWPTemplate*>::Add<TProjectilePreCacher::TWPTemplate* const*>(TProjectilePreCacher::TWPTemplate* const*, TProjectilePreCacher::TWPTemplate* const*);
// FUNCTION: SHH 0x10204f90 ?SetAllocLength@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXH@Z // FUNCTION: SHH360 0x82301828
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::SetAllocLength(int);
// FUNCTION: SHH 0x10205140 ?Allocate@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@CAPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z // FUNCTION: SHH360 0x822fde78
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache** TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Allocate(int);
// FUNCTION: SHH 0x10205190 ?SetAllocLength@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXH@Z // FUNCTION: SHH360 0x82301940
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::SetAllocLength(int);
// FUNCTION: SHH 0x10205340 ?Allocate@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@CAPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z // FUNCTION: SHH360 0x822fdea0
template TSurfacePropsPreCacher::TBasePropertyGroupPreCache** TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Allocate(int);
// FUNCTION: SHH 0x10205390 ??$Add@PBQAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXPBQAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache*>::Add<TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const*>(TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const*, TSurfacePropsPreCacher::TBasePropertyGroupPreCache* const*);
// FUNCTION: SHH 0x10205e20 ?Erase@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAEXPAPAUTSurface@TGameDecalsXMLPreCacher@@0@Z // FUNCTION: SHH360 0x822fece8
template void TArray<TGameDecalsXMLPreCacher::TSurface*>::Erase(TGameDecalsXMLPreCacher::TSurface**, TGameDecalsXMLPreCacher::TSurface**);
// FUNCTION: SHH 0x10205f00 ?Erase@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAEXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z // FUNCTION: SHH360 0x822fef40
template void TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache*>::Erase(TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache**, TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache**);

// FUNCTION: SHH 0x101f61b0 ??$rtti_cast@UILevelProperties@@@@YAPAUILevelProperties@@PAUTRTTI@@@Z // Verify the emitted RTTI cast. // FUNCTION: SHH360 0x822fe648
template ILevelProperties* rtti_cast<ILevelProperties>(TRTTI*);

// XML serialization template instances owned by GameMapManager.obj:
// FUNCTION: SHH 0x101fae90 ??$Res_DeserializeBinary@UTSurfacePropsPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82309c30
template void* TXMLDataLoader::Res_DeserializeBinary<TSurfacePropsPreCacher>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x101fb8d0 ??$Res_DeserializeBinary@UTProjectilePreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8230c4a0
template void* TXMLDataLoader::Res_DeserializeBinary<TProjectilePreCacher>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x101fc310 ??$Res_DeserializeBinary@UTGameDecalsXMLPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82309f40
template void* TXMLDataLoader::Res_DeserializeBinary<TGameDecalsXMLPreCacher>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x101fdf70 ??$XML_DeserializeBinary@UTSurfacePropsPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSurfacePropsPreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823093c8
// FUNCTION: SHH 0x101fe300 ??$XML_SerializeBinary@UTSurfacePropsPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSurfacePropsPreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82309550
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSurfacePropsPreCacher>(TSurfacePropsPreCacher&, TArchive&);
// FUNCTION: SHH 0x101fe400 ??$XML_DeserializeBinary@UTProjectilePreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTProjectilePreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8230c178
// FUNCTION: SHH 0x101fe790 ??$XML_SerializeBinary@UTProjectilePreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTProjectilePreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8230c300
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TProjectilePreCacher>(TProjectilePreCacher&, TArchive&);
// FUNCTION: SHH 0x101fe890 ??$XML_DeserializeBinary@UTGameDecalsXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTGameDecalsXMLPreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82309630
// FUNCTION: SHH 0x101fec20 ??$XML_SerializeBinary@UTGameDecalsXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTGameDecalsXMLPreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823097b8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TGameDecalsXMLPreCacher>(TGameDecalsXMLPreCacher&, TArchive&);
// FUNCTION: SHH 0x101ff9d0 ??$Serialize@UTSurfacePropsPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTSurfacePropsPreCacher@@AAUTArchive@@@Z // The formatter reserves four more stack bytes than retail for the declined stream calls. // FUNCTION: SHH360 0x82308d70
// FUNCTION: SHH 0x101ffb30 ??$XML_ElementInstanceList@UTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTPropertyGroupControllerPreCache@2@@TXMLPropertyFormatter@@QAEXABUTPropertyGroupControllerPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x82307c00
// FUNCTION: SHH 0x101ffc90 ??$XML_ElementInstanceList@UTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTPropertyGroupControllerPreCache@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupControllerPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x82307620
// FUNCTION: SHH 0x101fff40 ??$XML_ElementInstanceList@UTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTBasePropertyControllerPreCache@23@@TXMLPropertyFormatter@@QAEXABUTBasePropertyControllerPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x82306ad0
// FUNCTION: SHH 0x102000a0 ??$XML_ElementInstanceList@UTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTBasePropertyControllerPreCache@23@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyControllerPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x82306560
// FUNCTION: SHH 0x10200590 ??$XML_ElementInstanceList@UTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTBasePropertyControllerPreCache@23@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyControllerPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x82306610
// FUNCTION: SHH 0x102006c0 ??$XML_ElementInstanceList@UTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTBasePropertyControllerPreCache@23@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyControllerPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x823066c8
// FUNCTION: SHH 0x102008e0 ??$XML_ElementInstanceList@UTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTBasePropertyControllerPreCache@23@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyControllerPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x823068c8
// FUNCTION: SHH 0x10200a20 ??$XML_ElementInstanceList@UTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTPropertyGroupControllerPreCache@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupControllerPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x823076d0
// FUNCTION: SHH 0x10200b60 ??$XML_ElementInstanceList@UTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTPropertyGroupControllerPreCache@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupControllerPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // The writer calls the same array accessors as retail but reserves twelve more stack bytes. // FUNCTION: SHH360 0x82307788
// FUNCTION: SHH 0x10200da0 ??$XML_ElementInstanceList@UTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@UTPropertyGroupControllerPreCache@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupControllerPreCache@TSurfacePropsPreCacher@@AAU?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@H@Z // FUNCTION: SHH360 0x823079a0
// FUNCTION: SHH 0x102011c0 ??$XML_DeserializeText@UTSurfacePropsPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSurfacePropsPreCacher@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82309898
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSurfacePropsPreCacher>(const char*, TSurfacePropsPreCacher&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x102012b0 ??$Serialize@UTProjectilePreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTProjectilePreCacher@@AAUTArchive@@@Z // The formatter reserves four more stack bytes than retail for the declined stream calls. // FUNCTION: SHH360 0x8230bf38
// FUNCTION: SHH 0x10201410 ??$XML_ElementInstanceList@UTWPTemplate@TProjectilePreCacher@@UTWPTemplateController@2@@TXMLPropertyFormatter@@QAEXABUTWPTemplateController@TProjectilePreCacher@@AAU?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@H@Z // FUNCTION: SHH360 0x8230bc68
// FUNCTION: SHH 0x10201570 ??$XML_ElementInstanceList@UTWPTemplate@TProjectilePreCacher@@UTWPTemplateController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTWPTemplateController@TProjectilePreCacher@@AAU?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@H@Z // FUNCTION: SHH360 0x8230b758
// FUNCTION: SHH 0x102016f0 ??$XML_Element@UTRoundInformation@TProjectilePreCacher@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundInformation@TProjectilePreCacher@@00@Z // FUNCTION: SHH360 0x8230a3e0
// FUNCTION: SHH 0x10201b10 ??$XML_Attr@UTString@@@TXMLPropertyFormatter@@QAE_NPBDAAUTString@@@Z
// FUNCTION: SHH 0x10201c70 ??$XML_Element@UTExplosiveInfo@TProjectilePreCacher@@@TXMLPropertyFormatter@@QAEXPBDAAUTExplosiveInfo@TProjectilePreCacher@@00@Z // FUNCTION: SHH360 0x82308c88
// FUNCTION: SHH 0x10201df0 ??$XML_Element@UTPrimaryBlast@TProjectilePreCacher@@@TXMLPropertyFormatter@@QAEXPBDAAUTPrimaryBlast@TProjectilePreCacher@@00@Z // FUNCTION: SHH360 0x82306f50
// FUNCTION: SHH 0x10202090 ??$XML_Attr@UTString@@@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH 0x10202130 ??$XML_Element@UTPrimaryBlast@TProjectilePreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryBlast@TProjectilePreCacher@@11@Z // FUNCTION: SHH360 0x82306bd0
// FUNCTION: SHH 0x10202400 ??$XML_Element@UTExplosiveInfo@TProjectilePreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTExplosiveInfo@TProjectilePreCacher@@11@Z // FUNCTION: SHH360 0x823086a8
// FUNCTION: SHH 0x102026e0 ??$XML_Element@UTRoundInformation@TProjectilePreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundInformation@TProjectilePreCacher@@11@Z // FUNCTION: SHH360 0x82309a78
// FUNCTION: SHH 0x102029b0 ??$XML_ElementInstanceList@UTWPTemplate@TProjectilePreCacher@@UTWPTemplateController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTWPTemplateController@TProjectilePreCacher@@AAU?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@H@Z // FUNCTION: SHH360 0x8230b810
// FUNCTION: SHH 0x10202b20 ??$XML_ElementInstanceList@UTWPTemplate@TProjectilePreCacher@@UTWPTemplateController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTWPTemplateController@TProjectilePreCacher@@AAU?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@H@Z // FUNCTION: SHH360 0x8230b8e0
// FUNCTION: SHH 0x10202d60 ??$XML_ElementInstanceList@UTWPTemplate@TProjectilePreCacher@@UTWPTemplateController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTWPTemplateController@TProjectilePreCacher@@AAU?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@H@Z // FUNCTION: SHH360 0x8230baf0
// FUNCTION: SHH 0x10202ec0 ??$SerializeAttribute@UTString@@@TXMLPropNodeLink@@QAEXPBDABUTString@@@Z
// FUNCTION: SHH 0x10203050 ??$XML_DeserializeText@UTProjectilePreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTProjectilePreCacher@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8230c3e0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TProjectilePreCacher>(const char*, TProjectilePreCacher&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10203140 ??$Serialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTGameDecalsXMLPreCacher@@AAUTArchive@@@Z // The formatter reserves four more stack bytes than retail for the declined stream calls. // FUNCTION: SHH360 0x82308e80
// FUNCTION: SHH 0x102032a0 ??$XML_ElementInstanceList@UTGenericDecalTemplate@TGameDecalsXMLPreCacher@@UTGenericDecalTemplateController@2@@TXMLPropertyFormatter@@QAEXABUTGenericDecalTemplateController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@H@Z // FUNCTION: SHH360 0x82307b60
// FUNCTION: SHH 0x10203410 ??$XML_ElementInstanceList@UTGenericDecalTemplate@TGameDecalsXMLPreCacher@@UTGenericDecalTemplateController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTGenericDecalTemplateController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@H@Z // FUNCTION: SHH360 0x82307030
// FUNCTION: SHH 0x102036d0 ??$XML_ElementInstanceList@UTSurface@TGameDecalsXMLPreCacher@@UTSurfaceController@2@@TXMLPropertyFormatter@@QAEXABUTSurfaceController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@H@Z // FUNCTION: SHH360 0x82306a30
// FUNCTION: SHH 0x10203830 ??$XML_ElementInstanceList@UTSurface@TGameDecalsXMLPreCacher@@UTSurfaceController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTSurfaceController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@H@Z // STUB: SHH360 0x82306058
// FUNCTION: SHH 0x10203bd0 ??$XML_ElementInstanceList@UTSurface@TGameDecalsXMLPreCacher@@UTSurfaceController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTSurfaceController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@H@Z // STUB: SHH360 0x82306120
// FUNCTION: SHH 0x10203d40 ??$XML_ElementInstanceList@UTSurface@TGameDecalsXMLPreCacher@@UTSurfaceController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTSurfaceController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@H@Z // FUNCTION: SHH360 0x82306200
// FUNCTION: SHH 0x10203f60 ??$XML_ElementInstanceList@UTSurface@TGameDecalsXMLPreCacher@@UTSurfaceController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTSurfaceController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@H@Z // FUNCTION: SHH360 0x82306400
// FUNCTION: SHH 0x102040a0 ??$XML_ElementInstanceList@UTGenericDecalTemplate@TGameDecalsXMLPreCacher@@UTGenericDecalTemplateController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTGenericDecalTemplateController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@H@Z // FUNCTION: SHH360 0x82307130
// FUNCTION: SHH 0x102041c0 ??$XML_ElementInstanceList@UTGenericDecalTemplate@TGameDecalsXMLPreCacher@@UTGenericDecalTemplateController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTGenericDecalTemplateController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@H@Z // The writer calls the same array accessors as retail but reserves twelve more stack bytes. // FUNCTION: SHH360 0x82307288
// FUNCTION: SHH 0x10204400 ??$XML_ElementInstanceList@UTGenericDecalTemplate@TGameDecalsXMLPreCacher@@UTGenericDecalTemplateController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTGenericDecalTemplateController@TGameDecalsXMLPreCacher@@AAU?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@H@Z // FUNCTION: SHH360 0x823074a0
// FUNCTION: SHH 0x10204820 ??$XML_DeserializeText@UTGameDecalsXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTGameDecalsXMLPreCacher@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82309958
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TGameDecalsXMLPreCacher>(const char*, TGameDecalsXMLPreCacher&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x102053d0 ??$Serialize@UTSurfacePropsPreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823088e8
// FUNCTION: SHH 0x10205560 ??$Deserialize@UTSurfacePropsPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTSurfacePropsPreCacher@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82308f90
// FUNCTION: SHH 0x10205740 ??$Serialize@UTProjectilePreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8230bd88
// FUNCTION: SHH 0x102058d0 ??$Deserialize@UTProjectilePreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTProjectilePreCacher@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x8230c048
// FUNCTION: SHH 0x10205ab0 ??$Serialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82308a58
// FUNCTION: SHH 0x10205c40 ??$Deserialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTGameDecalsXMLPreCacher@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x823090c0
// FUNCTION: SHH 0x101f65e0 ??$rtti_cast@UIBreakable@@@@YAPAUIBreakable@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x822fe810
template IBreakable* rtti_cast<IBreakable>(TRTTI*);
// FUNCTION: SHH 0x101fb3b0 ??$Res_DeserializeText@UTSurfacePropsPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8230a4c0
template void* TXMLDataLoader::Res_DeserializeText<TSurfacePropsPreCacher>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x101fbdf0 ??$Res_DeserializeText@UTProjectilePreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8230c878
template void* TXMLDataLoader::Res_DeserializeText<TProjectilePreCacher>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x101fc830 ??$Res_DeserializeText@UTGameDecalsXMLPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8230a5e0
template void* TXMLDataLoader::Res_DeserializeText<TGameDecalsXMLPreCacher>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x101fe1d0 ??$XML_DeserializeText@UTSurfacePropsPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSurfacePropsPreCacher@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8230a250
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSurfacePropsPreCacher>(char const*, TSurfacePropsPreCacher&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x101fe660 ??$XML_DeserializeText@UTProjectilePreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTProjectilePreCacher@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8230c7b0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TProjectilePreCacher>(char const*, TProjectilePreCacher&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x101feaf0 ??$XML_DeserializeText@UTGameDecalsXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTGameDecalsXMLPreCacher@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8230a318
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TGameDecalsXMLPreCacher>(char const*, TGameDecalsXMLPreCacher&, TArchive&, int, TSaxParserInterface*);
#include "IAudio.h"
// FUNCTION: SHH 0x101f6650 ??$rtti_cast@UIAudio@@@@YAPAUIAudio@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x822fe880
template IAudio* rtti_cast<IAudio>(TRTTI*);
// FUNCTION: SHH 0x101f7610 ??$XML_Deserialize@UTSurfacePropsPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTSurfacePropsPreCacher@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8230a7a8
template bool TXMLDataLoader::XML_Deserialize<TSurfacePropsPreCacher>(const char*, TSurfacePropsPreCacher&, const TFileName&, bool);
// FUNCTION: SHH 0x101f83d0 ??$XML_Deserialize@UTProjectilePreCacher@@@TXMLDataLoader@@SA_NPBDAAUTProjectilePreCacher@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8230c998
template bool TXMLDataLoader::XML_Deserialize<TProjectilePreCacher>(const char*, TProjectilePreCacher&, const TFileName&, bool);
// FUNCTION: SHH 0x101f9190 ??$XML_Deserialize@UTGameDecalsXMLPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTGameDecalsXMLPreCacher@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8230af80
template bool TXMLDataLoader::XML_Deserialize<TGameDecalsXMLPreCacher>(const char*, TGameDecalsXMLPreCacher&, const TFileName&, bool);
// FUNCTION: SHH 0x101fb030 ??$XML_DeserializeDelegate@UTSurfacePropsPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTSurfacePropsPreCacher@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x822fd558
// FUNCTION: SHH 0x101fba70 ??$XML_DeserializeDelegate@UTProjectilePreCacher@@@TXMLDataLoader@@SA_NPBDAAUTProjectilePreCacher@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x822fd6b8
// FUNCTION: SHH 0x101fc4b0 ??$XML_DeserializeDelegate@UTGameDecalsXMLPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTGameDecalsXMLPreCacher@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x822fd818



// FUNCTION: SHH 0x101fb570 ??$XML_SerializeBinaryOnlyIfNeeded@UTSurfacePropsPreCacher@@@TXMLDataLoader@@SAXAAUTSurfacePropsPreCacher@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82309d30
// FUNCTION: SHH 0x101fbfb0 ??$XML_SerializeBinaryOnlyIfNeeded@UTProjectilePreCacher@@@TXMLDataLoader@@SAXAAUTProjectilePreCacher@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x8230c5a0
// FUNCTION: SHH 0x101fc9f0 ??$XML_SerializeBinaryOnlyIfNeeded@UTGameDecalsXMLPreCacher@@@TXMLDataLoader@@SAXAAUTGameDecalsXMLPreCacher@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x8230a040

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x822fc1f8 ?XML_IsReading@TXMLPropertyFormatter@@QBA_NXZ
// FUNCTION: SHH360 0x822fc250 ?GetRTTIName@ILevelProperties@@SAPBDXZ
// FUNCTION: SHH360 0x822fc260 ?GetRTTIName@ISectorInfo@@SAPBDXZ
// FUNCTION: SHH360 0x822fc270 ?GetRTTIName@IAudio@@SAPBDXZ
// FUNCTION: SHH360 0x822fc280 ?GetRTTIName@IStreamGroup@@SAPBDXZ
// FUNCTION: SHH360 0x822fc290 ?GetRTTIName@IStreamBucket@@SAPBDXZ
// FUNCTION: SHH360 0x822fc2a0 ?GetRTTIName@IBreakable@@SAPBDXZ
// FUNCTION: SHH360 0x822fcb28 ??0TSurface@TGameDecalsXMLPreCacher@@QAA@XZ
// FUNCTION: SHH360 0x822fcb48 ??0TWPTemplate@TProjectilePreCacher@@QAA@XZ
// FUNCTION: SHH360 0x822fcb68 ?XML_GetName@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@SAPBDXZ
// FUNCTION: SHH360 0x822fcb78 ?XML_GetName@THavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@SAPBDXZ
// FUNCTION: SHH360 0x822fcb88 ??0THavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@QAA@XZ
// FUNCTION: SHH360 0x822fcc50 ?Length@?$TArray@UTNode@TPerformanceTracker@@@@QBAHXZ
// FUNCTION: SHH360 0x822fcd48 ?Length@?$TArray@UTLoadTimer@TGameMapManager@@@@QBAHXZ
// FUNCTION: SHH360 0x822fce40 ?Length@?$TArray@PAUIInteractiveMeshTrigger@@@@QBAHXZ
// FUNCTION: SHH360 0x822fcf38 ??0?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAA@XZ
// FUNCTION: SHH360 0x822fd0a0 ?IsPtrType@?$type_utils@UTNode@TPerformanceTracker@@@@SA_NXZ
// FUNCTION: SHH360 0x822fd0a8 ?IsInGlobalHeap@?$type_utils@UTNode@TPerformanceTracker@@@@SA_NABUTNode@TPerformanceTracker@@@Z
// FUNCTION: SHH360 0x822fd0b0 ?IsPtrType@?$type_utils@UTLoadTimer@TGameMapManager@@@@SA_NXZ
// FUNCTION: SHH360 0x822fd0b8 ?IsInGlobalHeap@?$type_utils@UTLoadTimer@TGameMapManager@@@@SA_NABUTLoadTimer@TGameMapManager@@@Z
// FUNCTION: SHH360 0x822fd0c0 ?Begin@?$TArray@UTNode@TPerformanceTracker@@@@QAAPAUTNode@TPerformanceTracker@@XZ
// FUNCTION: SHH360 0x822fd0c8 ?End@?$TArray@UTNode@TPerformanceTracker@@@@QAAPAUTNode@TPerformanceTracker@@XZ
// FUNCTION: SHH360 0x822fd1f0 ?Begin@?$TArray@UTLoadTimer@TGameMapManager@@@@QAAPAUTLoadTimer@TGameMapManager@@XZ
// FUNCTION: SHH360 0x822fd1f8 ?End@?$TArray@UTLoadTimer@TGameMapManager@@@@QAAPAUTLoadTimer@TGameMapManager@@XZ
// FUNCTION: SHH360 0x822fd3d0 ?GetPtr@?$IInstancePtr@UIStreamGroup@@@@QBAPAUIStreamGroup@@XZ
// FUNCTION: SHH360 0x822fd3d8 ?GetPtr@?$IInstancePtr@UIStreamBucket@@@@QBAPAUIStreamBucket@@XZ
// FUNCTION: SHH360 0x822fd3e0 ?Begin@?$TArray@PAUIStreamGroup@@@@QAAPAPAUIStreamGroup@@XZ
// FUNCTION: SHH360 0x822fd3e8 ?Begin@?$TArray@PAUIInteractiveMeshTrigger@@@@QAAPAPAUIInteractiveMeshTrigger@@XZ
// FUNCTION: SHH360 0x822fd3f0 ?End@?$TArray@PAUIInteractiveMeshTrigger@@@@QAAPAPAUIInteractiveMeshTrigger@@XZ
// FUNCTION: SHH360 0x822fd490 ?Length@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QBAHXZ
// FUNCTION: SHH360 0x822fd498 ?Begin@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAAPAPAUTSurface@TGameDecalsXMLPreCacher@@XZ
// FUNCTION: SHH360 0x822fd4a0 ?End@?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAAPAPAUTSurface@TGameDecalsXMLPreCacher@@XZ
// FUNCTION: SHH360 0x822fd4b8 ?Length@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QBAHXZ
// FUNCTION: SHH360 0x822fd4c0 ?Begin@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAAPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@XZ
// FUNCTION: SHH360 0x822fd4c8 ?End@?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAAPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@XZ
// FUNCTION: SHH360 0x822fd4e0 ?Length@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QBAHXZ
// FUNCTION: SHH360 0x822fd4e8 ?Begin@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAAPAPAUTWPTemplate@TProjectilePreCacher@@XZ
// FUNCTION: SHH360 0x822fd4f0 ?End@?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAAPAPAUTWPTemplate@TProjectilePreCacher@@XZ
// FUNCTION: SHH360 0x822fd508 ?Length@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QBAHXZ
// FUNCTION: SHH360 0x822fd510 ?Begin@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAAPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@XZ
// FUNCTION: SHH360 0x822fd518 ?End@?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAAPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@XZ
// FUNCTION: SHH360 0x822fd530 ?Length@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QBAHXZ
// FUNCTION: SHH360 0x822fd538 ?Begin@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAAPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@XZ
// FUNCTION: SHH360 0x822fd540 ?End@?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAAPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@XZ
// FUNCTION: SHH360 0x822fd9a0 ??$DestroyOpt@PAUTNode@TPerformanceTracker@@@detail@opt@@YAXPAUTNode@TPerformanceTracker@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822fd9d0 ??$DestroyOpt@PAUTLoadTimer@TGameMapManager@@@detail@opt@@YAXPAUTLoadTimer@TGameMapManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822fd9d8 ?Length@?$TArray@PAUIStreamGroup@@@@QBAHXZ
// FUNCTION: SHH360 0x822fd9e0 ??$DestroyOpt@PAPAUIStreamGroup@@@detail@opt@@YAXPAPAUIStreamGroup@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fd9e8 ??$DestroyOpt@PAPAUIInteractiveMeshTrigger@@@detail@opt@@YAXPAPAUIInteractiveMeshTrigger@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fda78 ??$DestroyOpt@PAPAUTSurface@TGameDecalsXMLPreCacher@@@detail@opt@@YAXPAPAUTSurface@TGameDecalsXMLPreCacher@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdb08 ??$DestroyOpt@PAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@detail@opt@@YAXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdb98 ??$DestroyOpt@PAPAUTWPTemplate@TProjectilePreCacher@@@detail@opt@@YAXPAPAUTWPTemplate@TProjectilePreCacher@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdc28 ??$DestroyOpt@PAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@detail@opt@@YAXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdcb8 ??$DestroyOpt@PAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@detail@opt@@YAXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdcc0 ?IsPtrType@?$type_utils@PAUTSurface@TGameDecalsXMLPreCacher@@@@SA_NXZ
// FUNCTION: SHH360 0x822fdcc8 ?IsInGlobalHeap@?$type_utils@PAUTSurface@TGameDecalsXMLPreCacher@@@@SA_NPBUTSurface@TGameDecalsXMLPreCacher@@@Z
// FUNCTION: SHH360 0x822fdcd0 ?IsPtrType@?$type_utils@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@SA_NXZ
// FUNCTION: SHH360 0x822fdcd8 ?IsInGlobalHeap@?$type_utils@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@SA_NPBUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@Z
// FUNCTION: SHH360 0x822fdce0 ?IsPtrType@?$type_utils@PAUTWPTemplate@TProjectilePreCacher@@@@SA_NXZ
// FUNCTION: SHH360 0x822fdce8 ?IsInGlobalHeap@?$type_utils@PAUTWPTemplate@TProjectilePreCacher@@@@SA_NPBUTWPTemplate@TProjectilePreCacher@@@Z
// FUNCTION: SHH360 0x822fdcf0 ?IsPtrType@?$type_utils@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@SA_NXZ
// FUNCTION: SHH360 0x822fdcf8 ?IsInGlobalHeap@?$type_utils@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@SA_NPBUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@Z
// FUNCTION: SHH360 0x822fdd00 ?IsPtrType@?$type_utils@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@SA_NXZ
// FUNCTION: SHH360 0x822fdd08 ?IsInGlobalHeap@?$type_utils@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@SA_NPBUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@Z
// FUNCTION: SHH360 0x822fdd38 ??$placement_new@UTNode@TPerformanceTracker@@U12@@@YAPAUTNode@TPerformanceTracker@@PAXABU01@@Z
// FUNCTION: SHH360 0x822fdd90 ??$UninitializedCopyOpt@PAPAUISectorInfo@@PAPAU1@@detail@opt@@YAXPAPAUISectorInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fddb8 ??$MoveOpt@PAUISectorInfo@@@detail@opt@@YAXPAPAUISectorInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fddd8 ??$placement_new@UTLoadTimer@TGameMapManager@@U12@@@YAPAUTLoadTimer@TGameMapManager@@PAXABU01@@Z
// FUNCTION: SHH360 0x822fdec8 ??$Serialize@UTSurfacePropsPreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x822fdee0 ??$Serialize@UTProjectilePreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x822fdef8 ??$Serialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x822fdf10 ??$UninitializedCopyOpt@PAPAUTSurface@TGameDecalsXMLPreCacher@@PAPAU12@@detail@opt@@YAXPAPAUTSurface@TGameDecalsXMLPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdf38 ??$UninitializedCopyOpt@PAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@PAPAU12@@detail@opt@@YAXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdf60 ??$UninitializedCopyOpt@PAPAUTWPTemplate@TProjectilePreCacher@@PAPAU12@@detail@opt@@YAXPAPAUTWPTemplate@TProjectilePreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdf88 ??$UninitializedCopyOpt@PAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@PAPAU123@@detail@opt@@YAXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdfb0 ??$UninitializedCopyOpt@PAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@PAPAU12@@detail@opt@@YAXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fdfd8 ??$Deserialize@UTSurfacePropsPreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fdff0 ??$Deserialize@UTSurfacePropsPreCacher@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe008 ??$Deserialize@UTSurfacePropsPreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe020 ??$Deserialize@UTProjectilePreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe038 ??$Deserialize@UTProjectilePreCacher@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe050 ??$Deserialize@UTProjectilePreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe068 ??$Deserialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe080 ??$Deserialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe098 ??$Deserialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x822fe0b0 ??$MoveOpt@PAUTSurface@TGameDecalsXMLPreCacher@@@detail@opt@@YAXPAPAUTSurface@TGameDecalsXMLPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fe0d0 ??$MoveOpt@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@detail@opt@@YAXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fe0f0 ??$MoveOpt@PAUTWPTemplate@TProjectilePreCacher@@@detail@opt@@YAXPAPAUTWPTemplate@TProjectilePreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fe110 ??$MoveOpt@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@detail@opt@@YAXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fe130 ??$MoveOpt@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@detail@opt@@YAXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822fe150 ?GetRTTI@ILevelProperties@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822fe188 ?GetRTTI@ISectorInfo@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822fe1c0 ?GetRTTI@IAudio@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822fe1f8 ?GetRTTI@IStreamGroup@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822fe230 ?GetRTTI@IStreamBucket@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822fe268 ?GetRTTI@IBreakable@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822fe5f8 ??A?$TArray@UTNode@TPerformanceTracker@@@@QAAAAUTNode@TPerformanceTracker@@H@Z
// FUNCTION: SHH360 0x822fe600 ??A?$TArray@PAUISectorInfo@@@@QAAAAPAUISectorInfo@@H@Z
// FUNCTION: SHH360 0x822fe608 ??A?$TArray@UTLoadTimer@TGameMapManager@@@@QAAAAUTLoadTimer@TGameMapManager@@H@Z
// FUNCTION: SHH360 0x822fe620 ??A?$TArray@PAUIInstance@@@@QAAAAPAUIInstance@@H@Z
// FUNCTION: SHH360 0x822fe628 ??B?$IInstancePtr@UIStreamGroup@@@@QBAPAUIStreamGroup@@XZ
// FUNCTION: SHH360 0x822fe630 ??C?$IInstancePtr@UIStreamGroup@@@@QBAPAUIStreamGroup@@XZ
// FUNCTION: SHH360 0x822fe638 ??B?$IInstancePtr@UIStreamBucket@@@@QBAPAUIStreamBucket@@XZ
// FUNCTION: SHH360 0x822fe640 ??C?$IInstancePtr@UIStreamBucket@@@@QBAPAUIStreamBucket@@XZ
// FUNCTION: SHH360 0x822fe808 ??A?$TArray@PAUIInteractiveMeshTrigger@@@@QAAAAPAUIInteractiveMeshTrigger@@H@Z
// FUNCTION: SHH360 0x822fe8f0 ??$Destroy@PAUTNode@TPerformanceTracker@@@opt@@YAXPAUTNode@TPerformanceTracker@@0@Z
// FUNCTION: SHH360 0x822fe8f8 ??$Destroy@PAUTLoadTimer@TGameMapManager@@@opt@@YAXPAUTLoadTimer@TGameMapManager@@0@Z
// FUNCTION: SHH360 0x822fe900 ?End@?$TArray@PAUIStreamGroup@@@@QAAPAPAUIStreamGroup@@XZ
// FUNCTION: SHH360 0x822fe918 ??$Destroy@PAPAUIStreamGroup@@@opt@@YAXPAPAUIStreamGroup@@0@Z
// FUNCTION: SHH360 0x822fe920 ??$Destroy@PAPAUIInteractiveMeshTrigger@@@opt@@YAXPAPAUIInteractiveMeshTrigger@@0@Z
// FUNCTION: SHH360 0x822fe928 ??A?$TArray@PAUTSurface@TGameDecalsXMLPreCacher@@@@QAAAAPAUTSurface@TGameDecalsXMLPreCacher@@H@Z
// FUNCTION: SHH360 0x822fe930 ??$Destroy@PAPAUTSurface@TGameDecalsXMLPreCacher@@@opt@@YAXPAPAUTSurface@TGameDecalsXMLPreCacher@@0@Z
// FUNCTION: SHH360 0x822fe938 ??A?$TArray@PAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@@QAAAAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@H@Z
// FUNCTION: SHH360 0x822fe940 ??$Destroy@PAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@@opt@@YAXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@0@Z
// FUNCTION: SHH360 0x822fe948 ??A?$TArray@PAUTWPTemplate@TProjectilePreCacher@@@@QAAAAPAUTWPTemplate@TProjectilePreCacher@@H@Z
// FUNCTION: SHH360 0x822fe950 ??$Destroy@PAPAUTWPTemplate@TProjectilePreCacher@@@opt@@YAXPAPAUTWPTemplate@TProjectilePreCacher@@0@Z
// FUNCTION: SHH360 0x822fe958 ??A?$TArray@PAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAAAAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z
// FUNCTION: SHH360 0x822fe960 ??$Destroy@PAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@opt@@YAXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z
// FUNCTION: SHH360 0x822fe968 ??A?$TArray@PAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@@QAAAAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@H@Z
// FUNCTION: SHH360 0x822fe970 ??$Destroy@PAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@@opt@@YAXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@0@Z
// FUNCTION: SHH360 0x822fea18 ??$UninitializedCopyOpt@PAUTNode@TPerformanceTracker@@PAU12@@detail@opt@@YAXPAUTNode@TPerformanceTracker@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822fea68 ??$UninitializedCopy@PAPAUISectorInfo@@PAPAU1@@opt@@YAXPAPAUISectorInfo@@00@Z
// FUNCTION: SHH360 0x822fea90 ??$Move@PAPAUISectorInfo@@PAPAU1@@opt@@YAXPAPAUISectorInfo@@00@Z
// FUNCTION: SHH360 0x822feb60 ??$UninitializedCopyOpt@PAUTLoadTimer@TGameMapManager@@PAU12@@detail@opt@@YAXPAUTLoadTimer@TGameMapManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822feb98 ??$MoveOpt@PAUTNode@TPerformanceTracker@@PAU12@@detail@opt@@YAXPAUTNode@TPerformanceTracker@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822febe8 ??$MoveOpt@PAUTLoadTimer@TGameMapManager@@PAU12@@detail@opt@@YAXPAUTLoadTimer@TGameMapManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822fec20 ??$UninitializedCopy@PAPAUTSurface@TGameDecalsXMLPreCacher@@PAPAU12@@opt@@YAXPAPAUTSurface@TGameDecalsXMLPreCacher@@00@Z
// FUNCTION: SHH360 0x822fec48 ??$UninitializedCopy@PAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@PAPAU12@@opt@@YAXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@00@Z
// FUNCTION: SHH360 0x822fec70 ??$UninitializedCopy@PAPAUTWPTemplate@TProjectilePreCacher@@PAPAU12@@opt@@YAXPAPAUTWPTemplate@TProjectilePreCacher@@00@Z
// FUNCTION: SHH360 0x822fec98 ??$UninitializedCopy@PAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@PAPAU123@@opt@@YAXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00@Z
// FUNCTION: SHH360 0x822fecc0 ??$UninitializedCopy@PAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@PAPAU12@@opt@@YAXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00@Z
// FUNCTION: SHH360 0x822fed90 ??$Move@PAPAUTSurface@TGameDecalsXMLPreCacher@@PAPAU12@@opt@@YAXPAPAUTSurface@TGameDecalsXMLPreCacher@@00@Z
// FUNCTION: SHH360 0x822fee58 ??$Move@PAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@PAPAU12@@opt@@YAXPAPAUTGenericDecalTemplate@TGameDecalsXMLPreCacher@@00@Z
// FUNCTION: SHH360 0x822fef20 ??$Move@PAPAUTWPTemplate@TProjectilePreCacher@@PAPAU12@@opt@@YAXPAPAUTWPTemplate@TProjectilePreCacher@@00@Z
// FUNCTION: SHH360 0x822fefe8 ??$Move@PAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@PAPAU123@@opt@@YAXPAPAUTHavokFacePropertyPreCache@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00@Z
// FUNCTION: SHH360 0x822ff0b0 ??$Move@PAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@PAPAU12@@opt@@YAXPAPAUTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@00@Z
// FUNCTION: SHH360 0x82300fd8 ??$UninitializedCopy@PAUTNode@TPerformanceTracker@@PAU12@@opt@@YAXPAUTNode@TPerformanceTracker@@00@Z
// FUNCTION: SHH360 0x82301140 ??$UninitializedCopy@PAUTLoadTimer@TGameMapManager@@PAU12@@opt@@YAXPAUTLoadTimer@TGameMapManager@@00@Z
// FUNCTION: SHH360 0x82301180 ??$Move@PAUTNode@TPerformanceTracker@@PAU12@@opt@@YAXPAUTNode@TPerformanceTracker@@00@Z
// FUNCTION: SHH360 0x823011d0 ??$Move@PAUTLoadTimer@TGameMapManager@@PAU12@@opt@@YAXPAUTLoadTimer@TGameMapManager@@00@Z
// FUNCTION: SHH360 0x82302338 ??0TGenericDecalTemplate@TGameDecalsXMLPreCacher@@QAA@XZ
// FUNCTION: SHH360 0x823023c0 ??0TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@QAA@XZ
// FUNCTION: SHH360 0x82302448 ??0TSurfacePropsPreCacher@@QAA@XZ
// FUNCTION: SHH360 0x823024a0 ??0TProjectilePreCacher@@QAA@XZ
// FUNCTION: SHH360 0x823024f8 ??0TGameDecalsXMLPreCacher@@QAA@XZ
// FUNCTION: SHH360 0x82303a70 ??1TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@QAA@XZ
// FUNCTION: SHH360 0x82303b60 ??_GTGenericDecalTemplate@TGameDecalsXMLPreCacher@@QAAPAXI@Z
// FUNCTION: SHH360 0x82303bb8 ??_GTBasePropertyGroupPreCache@TSurfacePropsPreCacher@@QAAPAXI@Z
// FUNCTION: SHH360 0x823041c0 ?AddAttr@TXMLPropNodeLink@@QAAXPAUTXMLPropAttrLink@@@Z
// FUNCTION: SHH360 0x82305c50 ??RTSurfaceController@TGameDecalsXMLPreCacher@@QBAPAUTSurface@1@AAUTXMLPropertyFormatter@@PBD@Z
// FUNCTION: SHH360 0x82306a28 ??$XML_SerializationDelegate@UTPrimaryBlast@TProjectilePreCacher@@@@YAXAAUTPrimaryBlast@TProjectilePreCacher@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82306b70 ??$XML_Element@UTPrimaryBlast@TProjectilePreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryBlast@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x82306bc8 ??$XML_Element@UTPrimaryBlast@TProjectilePreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryBlast@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x82306d80 ??$XML_Element@UTPrimaryBlast@TProjectilePreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTPrimaryBlast@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x82306d88 ?XML_Serialize@TGenericDecalTemplate@TGameDecalsXMLPreCacher@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82306e60 ?XML_Serialize@TBasePropertyGroupPreCache@TSurfacePropsPreCacher@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82307b20 ?XML_Serialize@TExplosiveInfo@TProjectilePreCacher@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82307ca0 ??$XML_SerializationDelegate@UTExplosiveInfo@TProjectilePreCacher@@@@YAXAAUTExplosiveInfo@TProjectilePreCacher@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82308588 ?XML_Serialize@TGameDecalsXMLPreCacher@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823085c8 ?XML_Serialize@TSurfacePropsPreCacher@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82308608 ??$XML_Element@UTExplosiveInfo@TProjectilePreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTExplosiveInfo@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x82308668 ??$XML_Element@UTExplosiveInfo@TProjectilePreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTExplosiveInfo@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x82308868 ??$XML_Element@UTExplosiveInfo@TProjectilePreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTExplosiveInfo@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x823088a8 ??$Serialize@UTSurfacePropsPreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823089d8 ??$Serialize@UTSurfacePropsPreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82308a18 ??$Serialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82308b48 ??$Serialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82308b88 ??$Deserialize@UTSurfacePropsPreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSurfacePropsPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82308c08 ??$Deserialize@UTGameDecalsXMLPreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGameDecalsXMLPreCacher@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x823093c0 ??$XML_SerializationDelegate@UTRoundInformation@TProjectilePreCacher@@@@YAXAAUTRoundInformation@TProjectilePreCacher@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82309a18 ??$XML_Element@UTRoundInformation@TProjectilePreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundInformation@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x82309a70 ??$XML_Element@UTRoundInformation@TProjectilePreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundInformation@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x82309c28 ??$XML_Element@UTRoundInformation@TProjectilePreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRoundInformation@TProjectilePreCacher@@11@Z
// FUNCTION: SHH360 0x8230a700 ?XML_Serialize@TWPTemplate@TProjectilePreCacher@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8230a740 ??RTWPTemplateController@TProjectilePreCacher@@QBAPAUTWPTemplate@1@AAUTXMLPropertyFormatter@@PBD@Z
// FUNCTION: SHH360 0x8230bd08 ?XML_Serialize@TProjectilePreCacher@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8230bd48 ??$Serialize@UTProjectilePreCacher@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8230be78 ??$Serialize@UTProjectilePreCacher@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8230beb8 ??$Deserialize@UTProjectilePreCacher@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTProjectilePreCacher@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x832dde08 static ??__FidStaticGeometriesWithShadow@?BI@??Frame@TPerformanceTracker@@QAAXM@Z@YAXXZ
// FUNCTION: SHH360 0x832dde18 static ??__FidDynamicGeometriesWithShadow@?BI@??Frame@TPerformanceTracker@@QAAXM@Z@YAXXZ
// FUNCTION: SHH360 0x832dde28 static ??__FidPolysWithShadow@?BI@??Frame@TPerformanceTracker@@QAAXM@Z@YAXXZ
// FUNCTION: SHH360 0x832dde38 static ??__FidStaticGeometriesNoShadow@?BI@??Frame@TPerformanceTracker@@QAAXM@Z@YAXXZ
// FUNCTION: SHH360 0x832dde48 static ??__FidDynamicGeometriesNoShadow@?BI@??Frame@TPerformanceTracker@@QAAXM@Z@YAXXZ
// FUNCTION: SHH360 0x832dde58 static ??__FidPolysNoShadow@?BI@??Frame@TPerformanceTracker@@QAAXM@Z@YAXXZ
