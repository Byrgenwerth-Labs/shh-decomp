// include: c:\slayer\PC
#ifdef _XBOX
#include <Slayer\Standard\StdHash.h>
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82beecc0 static ValidateName
#endif
#include "../TSoundAPI.h"
#include "TSoundTypes.h"
#include "../../StdAudioConfiguration.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioHierarchy.h"
#include "../../StdAudioFilter.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioEffect.h"
#include "../../Lib/Common/StdAudioSpeaker.h"
#include "../../Lib/Common/StdAudioMemory.h"
#include "../../Lib/Common/StdAudioLockAuto.h"
#include "../../Lib/Common/StdAudioReverbFree.h"
#include "../../Lib/360/StdAudioHeart.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/crc32.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdFile.h"
#include "../../../Standard/XMLDataLoader.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../../../StdOS/StdThreading.h"
#ifdef _XBOX
#include <xaudio.h>
#include <xmp.h>
#endif
using namespace StdAudio;
TSoundAPI::TSoundAPI() // FUNCTION: SHH 0x10c7f3c0 // __DATE__ and __TIME__ compare by shape: config/stamp-masks.tsv. // STUB: SHH360 0x82bf3630
{
	m_pGlobalConfiguration = NULL;
	m_fSavedMusicTrimmer = -1.0f;
	m_fSavedSFXTrimmer = -1.0f;
	m_fSavedAmbientTrimmer = -1.0f;


	STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("[StdAudio] Release mode, built on %s %s", __DATE__, __TIME__));)
	STD_XBOX_ONLY(StdAudioMemory::Initialize();)
	STD_PC_ONLY(STDAUDIO_DEBUG(*TString("[StdAudio] Release mode, built on %s %s", __DATE__, __TIME__));)
	STD_PC_ONLY(StdAudioMemory::Initialize();)

	memory::TScopeMemTracker track("ConfigCue Name Hash", MEMORYGROUP_AUDIO);
	m_ConfigCueNameHash.SetDivisor(1024);
	mpListener = new TSoundListener;
	m_pGlobalHierarchy = new StdAudioHierarchy;
	m_nCurrentReverbPreset = -1;
	m_pContext = NULL;
	m_pSpeaker = NULL;
	m_bIsInDuck = false;
	m_bIsInFermata = false;
	m_nLowLevelAudioDeviceReferenceCount = 0;








}


TSoundAPI::~TSoundAPI() // FUNCTION: SHH 0x10c7f670 // FUNCTION: SHH360 0x82bf32e0
{







#ifndef _XBOX
	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams &&
		!IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
		return;
#endif

	delete mpListener;
	delete m_pGlobalHierarchy;
	if (m_pContext)
	{
		delete m_pContext;
		m_pContext = NULL;
	}
	StdAudioMemory::Shutdown();
}
#ifdef _XBOX
bool TSoundAPI::InitializeLowLevelAudio() // FUNCTION: SHH360 0x82beee48
{
	if (!m_nLowLevelAudioDeviceReferenceCount++)
	{

		XAUDIOENGINEINIT EngineInit = {0};

		EngineInit.pEffectTable = &XAudioDefaultEffectTable;



		EngineInit.ThreadUsage = XAUDIOTHREADUSAGE_THREAD5;

		if (FAILED(XAudioInitialize(&EngineInit)))
		{
			STDAUDIO_DEBUG("Failed to initialize XAudio!");
			return false;
		}
	}

	return true;
}


bool TSoundAPI::ShutdownLowLevelAudio() // FUNCTION: SHH360 0x82beef00
{
	// The prototype tests the count without decrementing it.
	if (m_nLowLevelAudioDeviceReferenceCount < 0)
	{










		ASSERTMSG(0, "Too many decrements on XAudio shutdown!");
		return false;
	}
	return true;
}
#endif




// Name inferred from the last preset shared by reset and preset selection.
static int s_nLastReverbPreset = -1;
static StdAudioContext* s_pLoadingContext;
static StdAudioTrimmer* s_pTrimmer;
static const double s_UnknownTime = -1.0;



























bool TSoundAPI::ResetEngine() // FUNCTION: SHH 0x10c7f8b0 // FUNCTION: SHH360 0x82beef78
{
#ifndef _XBOX
	s_nLastReverbPreset = -1;
#endif
	if (m_pContext)
	{
		delete m_pContext;
		StdAudioMemory::ResetHeap();
		m_pContext = new StdAudioContext;
		m_pContext->SetName(SA_NAME_DEFAULT_CONTEXT);
	}
	return true;
}




TSoundAPI* TSoundAPI::GetSingleton() // FUNCTION: SHH 0x10c7f990 // FUNCTION: SHH360 0x82bf3858
{
	static TSoundAPI gTSoundAPI;
	return &gTSoundAPI;
}

StdAudio::StdAudioContext* TSoundAPI::GetContext() // FUNCTION: SHH 0x10c7fa00 // FUNCTION: SHH360 0x82bef008
{
	return m_pContext;
}


void TSoundAPI::DescribeEngine(TString& tsDesc) // FUNCTION: SHH 0x10c7fa20 // __DATE__ and __TIME__ compare by shape: config/stamp-masks.tsv. // STUB: SHH360 0x82bef010
{
	tsDesc = TString("[StdAudio] Release mode, built on %s %s", __DATE__, __TIME__);





}


bool TSoundAPI::SetPreCaching(bool bIsPreCaching) // FUNCTION: SHH 0x10c7faa0 // FUNCTION: SHH360 0x82bef070
{
	SA_ERROR eResult;
	if (m_pContext)
		eResult = m_pContext->SetPreCaching(bIsPreCaching);

	// The original leaves eResult unset when there is no context.
	return !IsError(eResult);
}

bool TSoundAPI::InitializeEngine() // FUNCTION: SHH 0x10c7fae0 // FUNCTION: SHH360 0x82bf0318
{ STD_XBOX_ONLY(STDAUDIO_DEBUG("InitializeEngine");)
	// PC retail logs InitializeEngine at line 231 (X360 at line 228).
#ifndef _XBOX
	STDAUDIO_DEBUG("InitializeEngine");
#endif
	if (!m_pContext)
	{
		m_pContext = new StdAudioContext;
		m_pContext->SetName(SA_NAME_DEFAULT_CONTEXT);
		int id = m_pContext->Find("Default Output");
		m_pSpeaker = m_pContext->LockTurn<StdAudioSpeaker>(id);
		if (!IsError(m_pSpeaker))
		{
			m_pSpeaker->Unlock();
			mbSoundEnabled = true;
		}
		else
		{
			delete m_pContext;
			m_pContext = NULL;
			m_pSpeaker = NULL;
			mbSoundEnabled = false;
		}
	}
	ResetGlobalConfiguration();
	return m_pContext != NULL;
}


bool TSoundAPI::PlayLoadingMusic() // FUNCTION: SHH 0x10c7fcc0 // FUNCTION: SHH360 0x82bf04d0
{
	if (s_pLoadingContext)
		return false;

	s_pLoadingContext = new StdAudioContext;
	s_pLoadingContext->SetName(SA_NAME_LOADING_CONTEXT);

	StdAudioSamplePlayer* pPlayer = new StdAudioSamplePlayer;
	pPlayer->SetFileName("Audio\\Ogg\\Streams\\StreamedSFX\\level_load_lp.ogg");
	pPlayer->SetLoopCount(-1);
	SA_ERROR eResult = pPlayer->Attach();
	if (IsError(eResult))
	{








		STD_PC_ONLY(STDAUDIO_DEBUG("Cannot attach loading theme");)
		STD_PC_ONLY(return false;)
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Cannot attach loading theme");)
		STD_XBOX_ONLY(return false;)
	}
	pPlayer->Detach();

	StdAudioGain* pGain = new StdAudioGain;
	pGain->CreatePossessions();
	int idGainInputPlugs = pGain->m_InputPlugs;
	StdAudioGroup* pGainInputPlugs = s_pLoadingContext->LockTurn<StdAudioGroup>(idGainInputPlugs);
	pGainInputPlugs->Unlock();

	int idGainVolume = pGainInputPlugs->Find("Volume");
	if (IsError(idGainVolume))
	{



		STD_PC_ONLY(STDAUDIO_DEBUG("Cannot find volume input plug on gain");)
		STD_PC_ONLY(return false;)
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Cannot find volume input plug on gain");)
		STD_XBOX_ONLY(return false;)
	}
	StdAudioPlug* ppInputGainVolume = s_pLoadingContext->LockTurn<StdAudioPlug>(idGainVolume);
	if (IsError(ppInputGainVolume))
	{
		STD_PC_ONLY(STDAUDIO_DEBUG("Cannot lock volume plug");)
		STD_PC_ONLY(return false;)
		STD_XBOX_ONLY(STDAUDIO_DEBUG("Cannot lock volume plug");)
		STD_XBOX_ONLY(return false;)
	}
	ppInputGainVolume->Unlock();

	s_pTrimmer = new StdAudioTrimmer;
	s_pTrimmer->CreatePossessions();
	StdAudioPlug* ppOutputTrimmer = s_pTrimmer->GetOutputPlug();
	ppOutputTrimmer->Unlock();
	s_pTrimmer->m_fValue = -20.0f;
	s_pTrimmer->SetVelocity(0.003f);
	s_pTrimmer->Set(0.0f);
	ppOutputTrimmer->ConnectTo(ppInputGainVolume);

	pPlayer->AttachTo(pGain->m_Id);
	pGain->Play();
	s_pTrimmer->Play();
	pPlayer->Play();

	if (m_pContext)
		m_pContext->SetAsDefaultContext();
	return true;












}

bool TSoundAPI::StopLoadingMusic() // FUNCTION: SHH 0x10c80170 // FUNCTION: SHH360 0x82bef0b8
{
	if (s_pLoadingContext)
	{
		if (s_pTrimmer)
		{
			s_pTrimmer->LockTurn();
			s_pTrimmer->SetVelocity(0.1f);
			s_pTrimmer->Set(-96.0f);
			s_pTrimmer->Unlock();

			while (s_pTrimmer->Get() > -30.0)
				Threading_Sleep(10.0f, false);
			s_pTrimmer = NULL;
		}

		delete s_pLoadingContext;
		s_pLoadingContext = NULL;
		return true;
	}
	return false;


}




bool TSoundAPI::LoadGlobalHierarchy(const TString& filename) // FUNCTION: SHH 0x10c80270 // FUNCTION: SHH360 0x82bf6898
{
	m_pGlobalHierarchy->m_Children.Clear();

	TFileName path(filename, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryPath(filename.GetBufPtr(), RESOURCETYPE_BINARY_XML, path))
	{
		IStandard->base.pIF->pRes->PreCache(path, RESOURCETYPE_BINARY_XML, 0);
		memory::TScopeMemTracker track("Debug_Hierarchy", MEMORYGROUP_AUDIO);
		return TXMLDataLoader::XML_Deserialize("StdAudioHierarchy", *m_pGlobalHierarchy, path, true);
	}
	else if (IStandard->base.pIF->pRes->QueryPath(filename.GetBufPtr(), RESOURCETYPE_XML, path))
	{
		IStandard->base.pIF->pRes->PreCache(path, RESOURCETYPE_XML, 0);
		memory::TScopeMemTracker track("Debug_Hierarchy", MEMORYGROUP_AUDIO);
		return TXMLDataLoader::XML_Deserialize("StdAudioHierarchy", *m_pGlobalHierarchy, path, true);
	}

	Warning(WARNING_Audio, TString("Missing global audio hierarchy (%s%s)!", filename.GetBufPtr(),
		IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_XML)));
	return false;
}


bool TSoundAPI::PreCacheConfiguration(const TString& filename) // FUNCTION: SHH 0x10c80530 // FUNCTION: SHH360 0x82bef1e8
{
	return IStandard->base.pIF->pRes->PreCache(TFileName(filename, LOWERCASE), RESOURCETYPE_AUDIO_CONFIGURATION, 0) != NULL;
}



bool TSoundAPI::LoadConfiguration(const TString& filename) // FUNCTION: SHH 0x10c805b0 // FUNCTION: SHH360 0x82bf38d0
{
	TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(TIDString(filename), RESOURCETYPE_AUDIO_CONFIGURATION, 0);
	if (pResource)
	{
		IStandard->base.pIF->pRes->Lock(pResource, NULL);
		m_ConfigResources.Add(pResource);
		return true;
	}
	return false;

}




void TSoundAPI::UnloadConfigurations() // FUNCTION: SHH 0x10c80660 // FUNCTION: SHH360 0x82bf2968
{
	int nConfigs = m_ConfigResources.Length();
	for (int i = 0; i < nConfigs; ++i)
	{
		TResource_Base* pResource = m_ConfigResources[i];
		IStandard->base.pIF->pRes->Unlock(pResource, false, false);
	}
	m_ConfigResources.Clear();
}


void TSoundAPI::AddConfiguration(StdAudio::StdAudioConfiguration* pConfig) // FUNCTION: SHH 0x10c806e0 // MATCH-PENDING: R17, six code-free statements (lines 440-441) at X360 _d lines 443-449 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82bf3960
{
	if (Mem_DataIsInGlobalHeap(pConfig))
	{
		STD_PC_ONLY(if (m_pGlobalConfiguration) STDAUDIO_DEBUG("Already registered another audio configuration as global!");)
		STD_PC_ONLY(else m_pGlobalConfiguration = pConfig;)
		STD_XBOX_ONLY(if (m_pGlobalConfiguration) STDAUDIO_DEBUG("Already registered another audio configuration as global!");)
		STD_XBOX_ONLY(else m_pGlobalConfiguration = pConfig;)
	}
#ifndef _XBOX
	if (0) {} if (0) {} if (0) {}
	if (0) {} if (0) {} if (0) {}
#endif
	int nConfig;
	if (m_Configurations.FindItem(NULL, nConfig))
		m_Configurations[nConfig] = pConfig;
	else
		nConfig = m_Configurations.Add(pConfig);
	{
		StdAudioArray<TString> nameList;
		pConfig->GetCueNames(nameList);
		for (int i = 0, nCues = nameList.Length(); i < nCues; ++i)
		{
			TString temp = nameList[i];
			unsigned int crc = stricrc32(temp.GetBufPtr());
			if (!m_ConfigCueNameHash.Contains(crc))
			{
				ConfigCueInfo info;
				info.nCfgIndex = static_cast<unsigned short>(nConfig);
				info.nCueIndex = static_cast<unsigned short>(i);
				m_ConfigCueNameHash.Insert(crc, info);
			}
		}
	}
	if (m_pContext)
	{
		int nNextId = pConfig->GetNextId();
		if (m_pContext->m_NextAvailableId < nNextId)
		{
#ifndef _XBOX
			StdAudioLockAuto lock(m_pContext->m_IdLock);
#endif
			m_pContext->m_NextAvailableId = nNextId;
		}
		pConfig->Init();
	}

	StdAudioConfigReverbPresets* pPresets = pConfig->GetReverbPresets();
	if (!m_pReverbPresets && pPresets && pPresets->m_nNumPresets > 0)
	{
		m_pReverbPresets = pPresets;
		int nPresets = pPresets->m_nNumPresets;
		m_ReverbPresetIDStrings.Clear();
		m_ReverbPresetIDStrings.Reserve(nPresets);
		for (int i = 0; i < nPresets; ++i)
			m_ReverbPresetIDStrings.Add(TIDString(pPresets->m_ppszPresetNames[i]));
	}













}



void TSoundAPI::RemoveConfiguration(StdAudio::StdAudioConfiguration* pConfig) // FUNCTION: SHH 0x10c80a50 // FUNCTION: SHH360 0x82bf3be8
{
	int nConfigIndex;
	if (m_Configurations.FindItem(pConfig, nConfigIndex))
	{
		StdAudioArray<TString> nameList;
		pConfig->GetCueNames(nameList);
		for (int nCue = 0, nCues = nameList.Length(); nCue < nCues; ++nCue)
		{
			TString temp = nameList[nCue];
			unsigned int crc = stricrc32(temp.GetBufPtr());
			ConfigCueInfo info;
			if (m_ConfigCueNameHash.Find(info, crc) && info.nCfgIndex == nConfigIndex)
				m_ConfigCueNameHash.Remove(crc);
		}

		if (m_pReverbPresets && m_pReverbPresets == pConfig->GetReverbPresets())
		{
			m_pReverbPresets = NULL;
			m_ReverbPresetIDStrings.Clear();
			m_nCurrentReverbPreset = -1;
		}
		m_Configurations[nConfigIndex] = NULL;
	}
	if (m_pContext)
		pConfig->Shutdown();













}

void TSoundAPI::ResetGlobalConfiguration() // FUNCTION: SHH 0x10c80c20 // FUNCTION: SHH360 0x82bef240
{
	if (m_pContext && m_pGlobalConfiguration)
	{
		int nNextId = m_pGlobalConfiguration->GetNextId();
		if (m_pContext->m_NextAvailableId < nNextId) {
#ifndef _XBOX
			StdAudioLockAuto lock(m_pContext->m_IdLock);
#endif
			m_pContext->m_NextAvailableId = nNextId;
		}
#ifndef _XBOX
		s_nLastReverbPreset = -1;
#endif
		m_pGlobalConfiguration->CreateGlobalItems();
	}
}
void TSoundAPI::DisplayMemoryUsage() // FUNCTION: SHH 0x10c80cd0 // FUNCTION: SHH360 0x82bef288
{ StdAudioMemory::DisplayMemoryUsage(); }




bool TSoundAPI::IsValidCueName(const TString& szCueName) // FUNCTION: SHH 0x10c80ce0 // FUNCTION: SHH360 0x82bf3d90
{
	unsigned int crc = stricrc32(szCueName.GetBufPtr());
	ConfigCueInfo info;
	return m_ConfigCueNameHash.Find(info, crc);
}




StdAudio::StdAudioCue* TSoundAPI::InstanceCue(const TString& szCueName) // FUNCTION: SHH 0x10c80d20 // FUNCTION: SHH360 0x82bf3dd0
{
	unsigned int crc = stricrc32(szCueName.GetBufPtr());
	ConfigCueInfo info;
	if (m_ConfigCueNameHash.Find(info, crc))
	{
		int nConfigIndex = info.nCfgIndex;
		unsigned long nCueIndex = info.nCueIndex;
		StdAudioCue* pCue = m_Configurations[nConfigIndex]->CreateCueInstance(nCueIndex);
		if (!pCue)
			return NULL;
		pCue->SetCompletionCallback(reinterpret_cast<SA_ERROR (*)(StdAudioTimeline*)>(CueCompletionCallback));
		return pCue;
	}
	return NULL;





}






unsigned int TSoundAPI::CueCompletionCallback(StdAudio::StdAudioCue* pCompletedCue) // FUNCTION: SHH 0x10c80dc0 // FUNCTION: SHH360 0x82bef290
{
	if (!IsError(pCompletedCue))
		pCompletedCue->Destroy();
	return 0;

}


#ifdef _XBOX
void TSoundAPI::DeleteCue(unsigned int handle) { ASSERT(m_pContext != NULL); // FUNCTION: SHH360 0x82bf08a8
	if (m_pContext) { StdAudioCue* pCue = m_pContext->LockTurn<StdAudioCue>(handle);
		if (!IsError(pCue)) { pCue->Detach(); pCue->DeleteDependents(); delete pCue; } } }
#else
void TSoundAPI::DeleteCue(unsigned int handle) // FUNCTION: SHH 0x10c80df0
{
	ASSERT(m_pContext != NULL);

	if (m_pContext)
	{
		StdAudioCue* pCue = m_pContext->LockTurn<StdAudioCue>(handle);
		if (!IsError(pCue))
		{
			pCue->Detach();
			pCue->DeleteDependents();
			delete pCue;
		}
	}
}
#endif



void TSoundAPI::Debug_QueryConfigurations(TArray<TString>& dList) // FUNCTION: SHH 0x10c80ed0 // FUNCTION: SHH360 0x82bf3e78
{
	for (int i = 0, nConfigs = m_Configurations.Length(); i < nConfigs; ++i)
	{
		StdAudioConfiguration* pConfig = m_Configurations[i];
		if (pConfig)
		{
			const char* pName = pConfig->GetName();
			if (pName)
				dList.Add(pName);
		}
	}
}




void TSoundAPI::UpdateCueProperty(const TString& szCueName, const TString& szPropertyName, float fPropertyValue) // FUNCTION: SHH 0x10c80fa0 // FUNCTION: SHH360 0x82bf3f60
{
	if (!m_pContext)
		return;

	unsigned int crc = stricrc32(szCueName.GetBufPtr());
	ConfigCueInfo info;
	if (m_ConfigCueNameHash.Find(info, crc))
	{
		StdAudioArray<int> idList;
		if (!IsError(m_pContext->FindAll(szCueName.GetBufPtr(), idList)))
		{
			for (int i = 0, nCount = idList.Length(); i < nCount; ++i)
			{
				StdAudioProcess* pProcess = m_pContext->LockTurn<StdAudioProcess>(idList[i]);
				if (!IsError(pProcess))
				{
					if (pProcess->m_Type == SA_ITEM_CUE)
					{
						int idPitchGain = static_cast<StdAudioCue*>(pProcess)->GetPitchGain();
						StdAudioPitchGainStripped* pPitchGain = m_pContext->LockTurn<StdAudioPitchGainStripped>(idPitchGain);
						if (!IsError(pPitchGain))
						{
							pPitchGain->SetPlugControlVariable(szPropertyName.GetBufPtr(), fPropertyValue);
							pPitchGain->Unlock();
						}
					}
					pProcess->Unlock();
				}
			}
		}

		StdAudioConfiguration* pConfig = m_Configurations[info.nCfgIndex];
		if (pConfig)
		{
			StdAudioConfigCueParams params;
			pConfig->GetCueParams(info.nCueIndex, params);
			if (StrICmp(szPropertyName.GetBufPtr(), "Pitch") == 0)
				params.pitchgainParams.fPitch = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "PitchVarMin") == 0)
				params.pitchgainParams.fPitchMin = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "PitchVarMax") == 0)
				params.pitchgainParams.fPitchMax = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "Volume") == 0)
				params.pitchgainParams.fVolume = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "VolVarMin") == 0)
				params.pitchgainParams.fVolumeMin = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "VolVarMax") == 0)
				params.pitchgainParams.fVolumeMax = fPropertyValue;
			pConfig->SetCueParams(info.nCueIndex, params);
		}
	}





}



void TSoundAPI::UpdateGlobalProperty(const TString& szName, const TString& szPropertyName, float fPropertyValue) // FUNCTION: SHH 0x10c81390 // FUNCTION: SHH360 0x82bf0988
{
	if (!m_pContext)
		return;

	StdAudioArray<int> ids;
	if (!IsError(m_pContext->FindAll(szName.GetBufPtr(), ids)))
	{
		for (int index = 0, length = ids.Length(); index < length; ++index)
		{
			StdAudioProcess* pProcess = m_pContext->LockTurn<StdAudioProcess>(ids[index]);
			if (!IsError(pProcess))
			{
				if (pProcess->m_bIsProcess)
					pProcess->SetPlugControlVariable(szPropertyName.GetBufPtr(), fPropertyValue);
				pProcess->Unlock();
			}
		}
	}

}






void* TSoundAPI::Resource_LoadConfiguration(TArchive& archive, int archiveLength, const TFileName& filename, void* pvExtendedData) // FUNCTION: SHH 0x10c81530 // FUNCTION: SHH360 0x82bf4248
{
	STD_XBOX_ONLY(const char* pFilename = filename.GetFile(REMOVE_EXT); TString errorString; StdAudioConfigFile* pFile;)
	STD_XBOX_ONLY(memory::TScopeMemTracker track("StdAudioConfiguration", MEMORYGROUP_AUDIO);)
	STD_XBOX_ONLY(pFile = static_cast<StdAudioConfigFile*>(__Mem_Allocate(archiveLength, 16, __FILE__, __LINE__));)
#ifndef _XBOX
	const char* pFilename = filename.GetFile(REMOVE_EXT);
	TString errorString;
	StdAudioConfigFile* pFile;
	memory::TScopeMemTracker track("StdAudioConfiguration", MEMORYGROUP_AUDIO);
	pFile = static_cast<StdAudioConfigFile*>(__Mem_Allocate(archiveLength, 16, __FILE__, __LINE__));
#endif
	if (pFile)
	{
		archive.Serialize(pFile, archiveLength);
		if (pFile->m_nFileID == StdAudioConfigFile::FILEID)
		{
			if (pFile->m_nFileVersion == StdAudioConfigFile::CURRENT_VERSION)
			{
				StdAudioConfiguration* pConfig = new StdAudioConfiguration(pFile);
				GetSingleton()->AddConfiguration(pConfig);
				return pConfig;
			}
			if (pFile->m_nFileVersion < StdAudioConfigFile::CURRENT_VERSION)
				errorString.Set("Trying to load a StdAudioConfiguration file (%s%s) with a version LESS than the current version!", pFilename, IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_AUDIO_CONFIGURATION));
			else
				errorString.Set("Trying to load a StdAudioConfiguration file (%s%s) with a version GREATER than the current version!", pFilename, IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_AUDIO_CONFIGURATION));
		}
		else
			errorString.Set("Invalid StdAudioConfiguration file (%s%s)!", pFilename, IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_AUDIO_CONFIGURATION));
	}
	Warning(WARNING_Audio, errorString);
	Mem_Free(pFile);
	return NULL;
}

void TSoundAPI::Resource_UnloadConfiguration(void* pvData) // FUNCTION: SHH 0x10c817a0 // FUNCTION: SHH360 0x82bf4420
{
	if (pvData)
	{
		StdAudioConfiguration* pConfig = static_cast<StdAudioConfiguration*>(pvData);
		GetSingleton()->RemoveConfiguration(pConfig);
		delete pConfig;
	}
}



void TSoundAPI::Resource_GetConfigurationDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x10c81810 // FUNCTION: SHH360 0x82bf4db0
{
	StdAudioConfigFile header;
	archive.Serialize(&header, sizeof(header));
	if (header.m_nFileID == StdAudioConfigFile::FILEID &&
		header.m_nFileVersion == StdAudioConfigFile::CURRENT_VERSION && header.m_nNumDataFiles > 0)
	{
		archive.SeekPosition(reinterpret_cast<int>(header.m_pDataFiles));
		char* pData = new char[header.m_nDataFileDataSize];
		archive.Serialize(pData, header.m_nDataFileDataSize);

		StdAudioConfigDataFile* pDataFile = reinterpret_cast<StdAudioConfigDataFile*>(pData);
		for (int i = 0, nDataFiles = header.m_nNumDataFiles; i < nDataFiles; ++i, ++pDataFile)
		{
			if (!pDataFile->m_IsStreamed)
			{
				const char* pName = pData + reinterpret_cast<unsigned long>(pDataFile->m_pFileName);
				if (IStandard->base.pIF->pRes &&
					!IStandard->base.pIF->pRes->QueryResourceExists(pName, RESOURCETYPE_OGG_VORBIS))
				{
					Warning(WARNING_Audio, TErrorString("MISSING resource %s during pack creation. This will cause a crash when running in FINAL!", pName));
					continue;
				}

				TFileDependency& fileDep = fileDependencies.AddAndGet(TFileDependency());
				fileDep.m_strFileName = TIDString(pName);
				fileDep.m_iFileType = RESOURCETYPE_OGG_VORBIS;
				fileDep.m_iStreamGroup = IStandard->base.pIF->pRes->QueryStreamingGroup();
			}
		}
		delete[] pData;
	}









}




bool TSoundAPI::IsSoundEnabled() const // FUNCTION: SHH 0x10c81b10 // FUNCTION: SHH360 0x82bef330
{
	return true;
}



void TSoundAPI::Debug_QueryActiveSounds(TArray<TString>& dList) // FUNCTION: SHH 0x10c81b20 // FUNCTION: SHH360 0x82bf4470
{
	if (!m_pContext)
		return;
	StdAudioArray<StdAudioCue*> cueArray;
	m_pContext->GetPlayingCues(cueArray);
	TArray<StdAudioCue*> cueList;
	cueArray.ToTArray(cueList);
	int nNumCues = cueList.Length();
	if (nNumCues > 0)
	{
		dList.Reserve(nNumCues);
		for (int i = 0; i < nNumCues; ++i)
		{
			StdAudioCue* pCue = cueList.At(i);
			dList.Add(TString(*pCue->GetName()));
		}
	}


}



void TSoundAPI::UpdateStatus(const TMatrix4* const pCamera, const float elapsed) // FUNCTION: SHH 0x10c81c70 // FUNCTION: SHH360 0x82bef338
{  }



void TSoundAPI::PauseAllSounds(const bool On) // FUNCTION: SHH 0x10c81c80 // FUNCTION: SHH360 0x82bef340
{

}



bool TSoundAPI::AllSoundsPaused() const // FUNCTION: SHH 0x10c81c90 // FUNCTION: SHH360 0x82bef348
{
	return false;
}



void TSoundAPI::StopAllSounds() // FUNCTION: SHH 0x10c81ca0 // FUNCTION: SHH360 0x82bef350
{

}

#ifdef _XBOX
bool TSoundAPI::ShutdownEngine() { // FUNCTION: SHH360 0x82bf0ae8
	STDAUDIO_DEBUG(*TString("Shutting down audio engine"));
	if (m_pContext) { delete m_pContext; m_pContext = NULL; StdAudioMemory::ResetHeap(); }
	return true; }
#else
bool TSoundAPI::ShutdownEngine() // FUNCTION: SHH 0x10c81cb0
{
	STDAUDIO_DEBUG(*TString("Shutting down audio engine"));
	if (m_pContext) {
		delete m_pContext;
		m_pContext = NULL;
		StdAudioMemory::ResetHeap();
	}
	return true;
}
#endif
void TSoundAPI::SetListenerMatrix(const TMatrix4& camera) // FUNCTION: SHH 0x10c81da0 // FUNCTION: SHH360 0x82bef358
{
	if (mpListener && m_pSpeaker)
		m_pSpeaker->SetListenerMatrix(camera);
}





void TSoundAPI::SetListenerVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c81de0 // FUNCTION: SHH360 0x82bef388
{



}



unsigned int TSoundAPI::PrepareSound(const TString& szSoundBankName, const TString& szCueName, bool bIs3D) // FUNCTION: SHH 0x10c81df0 // FUNCTION: SHH360 0x82bef390
{
	return 1;



}


void TSoundAPI::Set3D(const unsigned int handle, bool bIs3D) // FUNCTION: SHH 0x10c81e10 // FUNCTION: SHH360 0x82bef398
{
}


void TSoundAPI::SetLowHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c81e20 // FUNCTION: SHH360 0x82bef3a0
{ StdAudioConfiguration::SetLowHungerChoke(lpvData); }


void TSoundAPI::SetHighHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c81e40 // FUNCTION: SHH360 0x82bef3a8
{ StdAudioConfiguration::SetHighHungerChoke(lpvData); }



bool TSoundAPI::StartDuck() // FUNCTION: SHH 0x10c81e60 // FUNCTION: SHH360 0x82bf1958
{
	if (m_bIsInDuck || m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");
	TString sDuckRatio("Duck Ratio");

	m_fSavedMusicTrimmer = GetGlobalRPC(sMusicVolume);
	m_fSavedSFXTrimmer = GetGlobalRPC(sSFXVolume);
	m_fSavedAmbientTrimmer = GetGlobalRPC(sAmbientVolume);
	float fDuckRatio = GetGlobalRPC(sDuckRatio);
	if (fDuckRatio == 0.0)
		fDuckRatio = 0.35f;

	SetGlobalRPC(sMusicVolume, m_fSavedMusicTrimmer * fDuckRatio);
	SetGlobalRPC(sSFXVolume, m_fSavedSFXTrimmer * fDuckRatio);
	SetGlobalRPC(sAmbientVolume, m_fSavedAmbientTrimmer * fDuckRatio);

	m_bIsInDuck = true;
	return true;
}

bool TSoundAPI::StopDuck() // FUNCTION: SHH 0x10c82010 // FUNCTION: SHH360 0x82bf1aa8
{
	if (!m_bIsInDuck || m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");

	SetGlobalRPC(sMusicVolume, m_fSavedMusicTrimmer);
	SetGlobalRPC(sSFXVolume, m_fSavedSFXTrimmer);
	// Retail restores the ambient volume from the saved SFX value.
	SetGlobalRPC(sAmbientVolume, m_fSavedSFXTrimmer);
	m_fSavedSFXTrimmer = -1.0f;
	m_fSavedMusicTrimmer = -1.0f;
	m_fSavedAmbientTrimmer = -1.0f;

	m_bIsInDuck = false;
	return true;
}

bool TSoundAPI::StartFermata(float fVelocity) // FUNCTION: SHH 0x10c82140 // FUNCTION: SHH360 0x82bf1b98
{
	if (m_bIsInDuck || m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");

	m_fSavedMusicTrimmer = GetGlobalRPC(sMusicVolume);
	m_fSavedSFXTrimmer = GetGlobalRPC(sSFXVolume);
	m_fSavedAmbientTrimmer = GetGlobalRPC(sAmbientVolume);

	m_fSavedMusicTrimmerVelocity = GetTrimmerVelocity(sMusicVolume);
	m_fSavedSFXTrimmerVelocity = GetTrimmerVelocity(sSFXVolume);
	m_fSavedAmbientTrimmerVelocity = GetTrimmerVelocity(sAmbientVolume);

	SetTrimmerVelocity(sMusicVolume, fVelocity);
	SetTrimmerVelocity(sSFXVolume, fVelocity);
	SetTrimmerVelocity(sAmbientVolume, fVelocity);

	SetGlobalRPC(sMusicVolume, 0.0f);
	SetGlobalRPC(sSFXVolume, 0.0f);
	SetGlobalRPC(sAmbientVolume, 0.0f);

	m_bIsInFermata = true;
	return true;
}


bool TSoundAPI::StopFermata() // FUNCTION: SHH 0x10c822e0 // FUNCTION: SHH360 0x82bf1d08
{
	if (m_bIsInDuck || !m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");

	SetTrimmerVelocity(sMusicVolume, m_fSavedMusicTrimmerVelocity);
	SetTrimmerVelocity(sSFXVolume, m_fSavedSFXTrimmerVelocity);
	SetTrimmerVelocity(sAmbientVolume, m_fSavedAmbientTrimmerVelocity);

	SetGlobalRPC(sMusicVolume, m_fSavedMusicTrimmer);
	SetGlobalRPC(sSFXVolume, m_fSavedSFXTrimmer);
	SetGlobalRPC(sAmbientVolume, m_fSavedAmbientTrimmer);
	m_fSavedSFXTrimmer = -1.0f;
	m_fSavedMusicTrimmer = -1.0f;
	m_fSavedAmbientTrimmer = -1.0f;

	m_bIsInFermata = false;
	return true;
}


bool TSoundAPI::DeprecatedPlay(const unsigned int handle, int lTimeOffsetMS, bool bFireAndForget) // FUNCTION: SHH 0x10c82450 // FUNCTION: SHH360 0x82bef3b0
{
	if (!m_pContext)
		return false;
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;


}



bool TSoundAPI::Play(unsigned int& handle, const TString& szSoundBankName, const TString& szCueName, int lTimeOffsetMS, bool bIs3D) // FUNCTION: SHH 0x10c824a0 // FUNCTION: SHH360 0x82bf45b8
{
	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;


}



bool TSoundAPI::Play(unsigned int& handle, const TString& szCueName, float fVolume) // FUNCTION: SHH 0x10c82520 // FUNCTION: SHH360 0x82bf4650
{
	if (fVolume > 1.0)
		fVolume = 1.0f;
	if (fVolume < 0.0)
		fVolume = 0.0f;

	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundVolume(handle, fVolume);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;




}


bool TSoundAPI::Restart(unsigned int& handle, const TString& szCueName, float fVolume) // FUNCTION: SHH 0x10c825f0 // FUNCTION: SHH360 0x82bf4728
{
	if (!m_pContext)
		return false;

	bool bPlaying = false;
	StdAudioCue* pCue = m_pContext->LockTurn<StdAudioCue>(handle);
	if (!IsError(pCue))
	{
		bPlaying = pCue->IsPlaying();
		if (bPlaying)
		{
			int idPitchGain = pCue->GetPitchGain();
			StdAudioPitchGain* pPitchGain = m_pContext->LockTurn<StdAudioPitchGain>(idPitchGain);
			if (!IsError(pPitchGain))
			{
				if (fVolume < 0.0)
					fVolume = 0.0f;
				if (fVolume > 1.0)
					fVolume = 1.0f;
				pPitchGain->SetVolumeScalar(fVolume);
				pPitchGain->Unlock();
			}
			pCue->Play();
			pCue->Unlock();
			return true;
		}
		pCue->Unlock();
	}

	pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundVolume(handle, fVolume);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;











}




bool TSoundAPI::Play(unsigned int& handle, const TString& szSoundBankName, const TString& szCueName, const TMatrix4* pPositionMatrix) // FUNCTION: SHH 0x10c827d0 // FUNCTION: SHH360 0x82bf4920
{
	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	if (pPositionMatrix)
		SetSoundEmitterPosition(handle, *pPositionMatrix);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;




}





bool TSoundAPI::Play(unsigned int& handle, const TString& szCueName, const TMatrix4* pPositionMatrix, float fVolume) // FUNCTION: SHH 0x10c82870 // FUNCTION: SHH360 0x82bf49c0
{
	if (fVolume > 1.0)
		fVolume = 1.0f;
	if (fVolume < 0.0)
		fVolume = 0.0f;

	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundVolume(handle, fVolume);
	if (pPositionMatrix)
		SetSoundEmitterPosition(handle, *pPositionMatrix);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;






}




bool TSoundAPI::PlayAndForget(const TString& szBankName, const TString& szCueName, int lTimeOffsetMS, const TMatrix4* pPositionMatrix, const TSoundEmitterParams* pEmitterParams) // FUNCTION: SHH 0x10c82960 // FUNCTION: SHH360 0x82bf4aa8
{
	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	unsigned int handle;
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundEmitterPosition(handle, *pPositionMatrix);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;





}



float TSoundAPI::GetPlayOffset(unsigned int handle) // FUNCTION: SHH 0x10c829f0 // FUNCTION: SHH360 0x82bf0b90
{
	if (!m_pContext)
		return 0.0f;

	StdAudioTimeline* pTimeline = m_pContext->LockTurn<StdAudioTimeline>(handle);
	if (IsError(pTimeline))
		return 0.0f;

	if (!pTimeline->DoesProduceSound())
	{
		pTimeline->Unlock();
		return 0.0f;
	}

	double fOffset = pTimeline->GetOffset();
	if (fOffset == s_UnknownTime)
		fOffset = 0.0;
	pTimeline->Unlock();
	return static_cast<float>(fOffset);



}


void TSoundAPI::FreezeAudio() // FUNCTION: SHH 0x10c82ac0 // FUNCTION: SHH360 0x82bef410
{ StdAudioHeart::FreezeHeartbeat(); }



void TSoundAPI::ThawAudio() // FUNCTION: SHH 0x10c82ad0 // FUNCTION: SHH360 0x82bef418
{ StdAudioHeart::ThawHeartbeat(); }




bool TSoundAPI::StopSound(const unsigned int handle, const unsigned int flag) // FUNCTION: SHH 0x10c82ae0 // FUNCTION: SHH360 0x82bef420
{
	if (!m_pContext)
		return false;
	if (!IsError(m_pContext->Stop(handle)))
		return true;
	else
		return false;


}



bool TSoundAPI::IsSoundPaused(const unsigned int handle) const // FUNCTION: SHH 0x10c82b30 // FUNCTION: SHH360 0x82bef480
{
	return false;
}



bool TSoundAPI::PauseSound(const unsigned int handle, const bool bPause) // FUNCTION: SHH 0x10c82b40 // FUNCTION: SHH360 0x82bef488
{
	return false;
}


bool TSoundAPI::SetSoundEmitterPosition(const unsigned int handle, const TMatrix4& position) // FUNCTION: SHH 0x10c82b50 // FUNCTION: SHH360 0x82bf0c80
{
	if (!m_pContext)
		return false;

#ifdef _XBOX
	StdAudioCue* pCue = m_pContext->LockTry<StdAudioCue>(handle);
#else
	enum { MAX_LOCK_RETRIES = 0x4000 };
	StdAudioCue* pCue = m_pContext->LockTurn<StdAudioCue>(handle, MAX_LOCK_RETRIES);
#endif
	if (IsError(pCue))
		return false;
#ifdef _XBOX
	if (pCue->m_Type != SA_ITEM_CUE) { pCue->Unlock(); STDAUDIO_DEBUG(*TString("SetSoundEmitterPosition() item %d not a cue", handle)); return false; }
	pCue->SetPosition(position.GetTranslation()); pCue->Unlock(); return false;
#else
	if (pCue->m_Type != SA_ITEM_CUE)
	{
		pCue->Unlock();
		STDAUDIO_DEBUG(*TString("SetSoundEmitterPosition() item %d not a cue", handle));
		return false;
	}
	pCue->SetPosition(position.GetTranslation());
	pCue->Unlock();
	return false; // The compatibility API returns false even after repositioning the cue.
#endif
}
bool TSoundAPI::SetSoundEmitterParams(const unsigned int handle, const TSoundEmitterParams& params) // FUNCTION: SHH 0x10c82cb0 // FUNCTION: SHH360 0x82bef490
{
	return false;
}


bool TSoundAPI::SetSoundEmitterVelocity(const unsigned int handle, TVector& velocity) // FUNCTION: SHH 0x10c82cc0 // FUNCTION: SHH360 0x82bef498
{
	return false;
}













#ifdef _XBOX
void* TSoundAPI::Resource_LoadOggVorbis(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) { Mem_PushCategory("Ogg Vorbis in-memory", MEMORYGROUP_AUDIO); // FUNCTION: SHH360 0x82bef4a0
	int* pData = static_cast<int*>(__Mem_Allocate(archiveLength + sizeof(*pData), 16, __FILE__, __LINE__)); Mem_PopCategory("Ogg Vorbis in-memory");
	if (pData) { *pData = archiveLength; archive.Serialize(pData + 1, archiveLength); return pData; }
	Warning(WARNING_Audio, TString("Unable to create Ogg Vorbis in memory sample (%s)!", filename.GetFile(REMOVE_EXT))); return NULL; }
#else
void* TSoundAPI::Resource_LoadOggVorbis(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10c82cd0
{ Mem_PushCategory("Ogg Vorbis in-memory", MEMORYGROUP_AUDIO);
	int* pData = static_cast<int*>(__Mem_Allocate(archiveLength + sizeof(*pData), 16, __FILE__, __LINE__));
	Mem_PopCategory("Ogg Vorbis in-memory");
	if (pData)
	{
		*pData = archiveLength; // The resource stores a length before the compressed bytes.
		archive.Serialize(pData + 1, archiveLength);
		return pData;
	}

	Warning(WARNING_Audio, TString("Unable to create Ogg Vorbis in memory sample (%s)!", filename.GetFile(REMOVE_EXT)));
	return NULL;
}
#endif
void TSoundAPI::Resource_UnloadOggVorbis(void* pvData) // FUNCTION: SHH 0x10c82e10 // FUNCTION: SHH360 0x82bef5b8
{
	if (pvData)
		Mem_Free(pvData);
}


bool TSoundAPI::IsSoundPlaying(unsigned int handle) // FUNCTION: SHH 0x10c82e30 // FUNCTION: SHH360 0x82bf1e28
{
	if (!m_pContext)
		return false;
	if (handle == static_cast<unsigned int>(-1) || handle == 1 || handle == 0)
		return false;

	StdAudioTimeline* pTimeline = m_pContext->Lock<StdAudioTimeline>(handle);
	if (pTimeline == reinterpret_cast<StdAudioTimeline*>(SA_ERROR_CANNOT_LOCK))
		return true;
	if (IsError(pTimeline))
		return false;

	bool bResult = pTimeline->IsPlaying();
	pTimeline->Unlock();
	return bResult;



}


bool TSoundAPI::IsSoundPreparing(unsigned int handle) // FUNCTION: SHH 0x10c82ec0 // FUNCTION: SHH360 0x82bf1ed8
{
	if (!m_pContext)
		return false;
	if (handle == static_cast<unsigned int>(-1) || handle == 1 || handle == 0)
		return false;

	StdAudioTimeline* pTimeline = m_pContext->Lock<StdAudioTimeline>(handle);
	if (pTimeline == reinterpret_cast<StdAudioTimeline*>(SA_ERROR_CANNOT_LOCK))
		return false;
	if (IsError(pTimeline))
		return false;

	bool bResult = pTimeline->IsPrerolling();
	pTimeline->Unlock();
	return bResult;






}



bool TSoundAPI::IsSoundStopped(unsigned int handle) // FUNCTION: SHH 0x10c82f50 // FUNCTION: SHH360 0x82bf1f80
{
	if (!m_pContext)
		return false;
	if (handle == static_cast<unsigned int>(-1) || handle == 1 || handle == 0)
		return false;

	StdAudioTimeline* pTimeline = m_pContext->Lock<StdAudioTimeline>(handle);
	if (pTimeline == reinterpret_cast<StdAudioTimeline*>(SA_ERROR_CANNOT_LOCK))
		return false;
	if (IsError(pTimeline))
		return false;

	bool bResult = pTimeline->IsStopped();
	pTimeline->Unlock();
	return bResult;



}



void TSoundAPI::SetMasterVolume(const float volume) // FUNCTION: SHH 0x10c82fe0 // FUNCTION: SHH360 0x82bf2028
{
	SetGlobalRPC(TString("Master Volume"), volume);
}


void TSoundAPI::SetMusicVolume(const float volume) // FUNCTION: SHH 0x10c83050 // FUNCTION: SHH360 0x82bf2088
{
	SetGlobalRPC(TString("Music Volume"), volume);
#ifdef _XBOX
	XMPSetVolume(volume, NULL);
#endif
}



void TSoundAPI::SetSFXVolume(const float volume) // FUNCTION: SHH 0x10c830c0 // FUNCTION: SHH360 0x82bf20f0
{
	SetGlobalRPC(TString("SFX Volume"), volume);
	SetGlobalRPC(TString("Ambient Volume"), volume);
	SetGlobalRPC(TString("HUD Volume"), volume);
}


void TSoundAPI::SetDialogueVolume(const float volume) // FUNCTION: SHH 0x10c831b0 // FUNCTION: SHH360 0x82bf21a0
{
	SetGlobalRPC(TString("Dialog Volume"), volume);
}


void TSoundAPI::StopCategory(const char* szCatName) // FUNCTION: SHH 0x10c83220 // FUNCTION: SHH360 0x82bef5c8
{

}



void TSoundAPI::PauseCategory(const char* szCatName, const bool On) // FUNCTION: SHH 0x10c83230 // FUNCTION: SHH360 0x82bf0d50
{
	if (!m_pContext)
		return;

	int nId = m_pContext->Find(szCatName);
	if (IsError(nId))
		return;

	StdAudioProcess* pProcess = m_pContext->LockTurn<StdAudioProcess>(nId);
	if (pProcess)
	{
		if (On)
			pProcess->Pause();
		else
			pProcess->Resume();
		pProcess->Unlock();
	}
}


void TSoundAPI::SetCategoryVolume(const char* szCatName, const float fVolume) // FUNCTION: SHH 0x10c83330 // FUNCTION: SHH360 0x82bef5d0
{
}



const TMatrix4& TSoundAPI::GetListenerMatrix() const // FUNCTION: SHH 0x10c83340 // FUNCTION: SHH360 0x82bef5d8
{
	if (!m_pSpeaker)
		return TMatrix4::IDENTITY;
	return m_pSpeaker->GetListenerMatrix();
}




bool TSoundAPI::BankContainsCue(const TString& szBankName, const TString& szCueName) // FUNCTION: SHH 0x10c83370 // FUNCTION: SHH360 0x82bef5f8
{
	return true;


}










void TSoundAPI::SetSoundVolume(unsigned int handle, float fVolume) // FUNCTION: SHH 0x10c83380 // FUNCTION: SHH360 0x82bf0e30
{
#ifdef _XBOX
	// R36: Without a context the prototype tests an uninitialized cue pointer.
	StdAudioCue* pCue;
#else
	StdAudioCue* pCue = NULL;
#endif
	if (fVolume > 1.0)
		fVolume = 1.0f;
	if (fVolume < 0.0)
		fVolume = 0.0f;


	if (m_pContext)
		pCue = m_pContext->LockTurn<StdAudioCue>(handle);

	if (IsError(pCue))
		return;
	if (pCue->m_Type != SA_ITEM_CUE)
	{
#ifndef _XBOX
		pCue->Unlock();
#endif
		return;
	}

	StdAudioPitchGain* pPitchGain = m_pContext->LockTurn<StdAudioPitchGain>(pCue->GetPitchGain());
	pCue->Unlock();
	if (IsError(pPitchGain))
		return;

	pPitchGain->SetVolumeScalar(fVolume);
	pPitchGain->Unlock();






}



void TSoundAPI::SetSoundRPC(unsigned int handle, const TString& rpcName, float fValue) // FUNCTION: SHH 0x10c834c0 // FUNCTION: SHH360 0x82bf0f78
{
	if (!m_pContext)
		return;

	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
#ifdef _XBOX
	// The prototype unlocks only when the type also matches.
	if (!IsError(pTrimmer) && pTrimmer->m_Type == SA_ITEM_TRIMMER)
	{
		pTrimmer->Set(fValue);
#else
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			pTrimmer->Set(fValue);
#endif
		pTrimmer->Unlock();
	}

}


void TSoundAPI::SetGlobalRPC(const TString& rpcName, float fValue) // FUNCTION: SHH 0x10c835b0 // FUNCTION: SHH360 0x82bf1058
{
	if (!m_pContext)
		return;

	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
#ifdef _XBOX
	// The prototype unlocks only when the type also matches.
	if (!IsError(pTrimmer) && pTrimmer->m_Type == SA_ITEM_TRIMMER)
	{
		pTrimmer->Set(fValue);
#else
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			pTrimmer->Set(fValue);
#endif
		pTrimmer->Unlock();
	}

}



float TSoundAPI::GetGlobalRPC(const TString& rpcName) // FUNCTION: SHH 0x10c836a0 // FUNCTION: SHH360 0x82bf1138
{
	if (!m_pContext)
		return 0.0f;

	float fValue = 0.0f;
	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
#ifdef _XBOX
	// The prototype unlocks only when the type also matches.
	if (!IsError(pTrimmer) && pTrimmer->m_Type == SA_ITEM_TRIMMER)
	{
		fValue = pTrimmer->Get();
#else
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			fValue = pTrimmer->Get();
#endif
		pTrimmer->Unlock();
	}
	return fValue;


}


float TSoundAPI::GetTrimmerVelocity(const TString& rpcName) // FUNCTION: SHH 0x10c837a0 // FUNCTION: SHH360 0x82bf1230
{
	if (!m_pContext)
		return 0.0f;

	float fValue = 0.0f;
	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
#ifdef _XBOX
	// The prototype unlocks only when the type also matches.
	if (!IsError(pTrimmer) && pTrimmer->m_Type == SA_ITEM_TRIMMER)
	{
		fValue = pTrimmer->GetVelocity();
#else
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			fValue = pTrimmer->GetVelocity();
#endif
		pTrimmer->Unlock();
	}
	return fValue;


}


void TSoundAPI::SetTrimmerVelocity(const TString& rpcName, float fValue) // FUNCTION: SHH 0x10c838a0 // FUNCTION: SHH360 0x82bf1328
{
	if (!m_pContext)
		return;

	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
#ifdef _XBOX
	// The prototype unlocks only when the type also matches.
	if (!IsError(pTrimmer) && pTrimmer->m_Type == SA_ITEM_TRIMMER)
	{
		pTrimmer->SetVelocity(fValue);
#else
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			pTrimmer->SetVelocity(fValue);
#endif
		pTrimmer->Unlock();
	}

}



void TSoundAPI::ReleaseHandle(unsigned int handle) // FUNCTION: SHH 0x10c83990 // FUNCTION: SHH360 0x82bef600
{

}


void TSoundAPI::ReleaseHandleWhenDone(unsigned int handle) // FUNCTION: SHH 0x10c839a0 // FUNCTION: SHH360 0x82bef608
{


}



unsigned int TSoundAPI::Acquire() // FUNCTION: SHH 0x10c839b0 // FUNCTION: SHH360 0x82bef610
{
	return SA_ERROR_NOT_FOUND;
}


void TSoundAPI::Release(unsigned int handle) // FUNCTION: SHH 0x10c839c0 // FUNCTION: SHH360 0x82bef620
{

}

bool TSoundAPI::IsValidSoundHandle(const unsigned int handle) const // FUNCTION: SHH 0x10c839d0 // FUNCTION: SHH360 0x82bef628
{
	return handle > 0 && handle < static_cast<unsigned int>(SA_INFORMATION_PATCH_FULL);
}


int TSoundAPI::GetReverbPreset() const // FUNCTION: SHH 0x10c83a10 // FUNCTION: SHH360 0x82bef648
{
	return m_nCurrentReverbPreset;
}

void TSoundAPI::SetReverbPreset(int nPreset) // FUNCTION: SHH 0x10c83a30 // FUNCTION: SHH360 0x82bf2a50
{
	SetReverbPreset(nPreset, "Global Reverb");
	m_nCurrentReverbPreset = nPreset;
}

void TSoundAPI::SetReverbPreset(const TIDString& presetNameId) // FUNCTION: SHH 0x10c83a60 // FUNCTION: SHH360 0x82bf2a98
{
	int nPreset = FindReverbPreset(presetNameId);
	SetReverbPreset(nPreset, "Global Reverb");
	m_nCurrentReverbPreset = nPreset;
}

void TSoundAPI::SetReverbPreset(const TIDString& presetNameId, const char* lpszReverbName) // FUNCTION: SHH 0x10c83aa0 // FUNCTION: SHH360 0x82bf2b00
{
	int nPreset = FindReverbPreset(presetNameId);
	SetReverbPreset(nPreset, lpszReverbName);
}



void TSoundAPI::SetReverbPreset(int nPreset, const char* lpszReverbName) // FUNCTION: SHH 0x10c83ad0 // FUNCTION: SHH360 0x82bf2200
{
	if (m_pReverbPresets && nPreset >= 0 && nPreset < m_pReverbPresets->m_nNumPresets && nPreset != s_nLastReverbPreset)
	{
		SetReverbPreset(m_pReverbPresets->m_pParams[nPreset], lpszReverbName);
		s_nLastReverbPreset = nPreset;
	}


}


void TSoundAPI::SetReverbPreset(const StdAudio::StdAudioReverbParams& params, const char* lpszReverbName) // FUNCTION: SHH 0x10c83b40 // FUNCTION: SHH360 0x82bf1408
{
	if (!m_pContext)
		return;

	StdAudioReverbFree* pReverb = m_pContext->LockTurn<StdAudioReverbFree>(m_pContext->Find(lpszReverbName));
#ifdef _XBOX
	// The prototype unlocks only when the type also matches.
	if (!IsError(pReverb) && pReverb->m_Type == SA_ITEM_REVERB_FREE)
	{
		pReverb->SetProperties(reinterpret_cast<const char*>(&params));
#else
	if (!IsError(pReverb))
	{
		if (pReverb->m_Type == SA_ITEM_REVERB_FREE)
			pReverb->SetProperties(reinterpret_cast<const char*>(&params));
#endif
		pReverb->Unlock();
	}
}
const char* TSoundAPI::GetReverbPresetName(int nPreset) const // FUNCTION: SHH 0x10c83c20 // FUNCTION: SHH360 0x82bef650
{
	if (m_pReverbPresets && nPreset >= 0 && nPreset < m_pReverbPresets->m_nNumPresets)
		return m_pReverbPresets->m_ppszPresetNames[nPreset];
	return NULL;
}


int TSoundAPI::FindReverbPreset(const TIDString& presetNameId) const // FUNCTION: SHH 0x10c83c70 // FUNCTION: SHH360 0x82bf14e0
{
	int nPreset;
	if (m_ReverbPresetIDStrings.FindItem(presetNameId, nPreset))
		return nPreset;
	return -1;
}


const char** TSoundAPI::GetReverbPresetNameStrings() const // FUNCTION: SHH 0x10c83cb0 // FUNCTION: SHH360 0x82bef688
{
	if (m_pReverbPresets)
		return m_pReverbPresets->m_ppszPresetNames;
	return NULL;
}


const TArray<TIDString>& TSoundAPI::GetReverbPresetNameStringIds() const // FUNCTION: SHH 0x10c83ce0 // FUNCTION: SHH360 0x82bef6a8
{
	return m_ReverbPresetIDStrings;
}

void TSoundAPI::ChangeReverbPreset(int nPreset, const StdAudio::StdAudioReverbParams& params) // FUNCTION: SHH 0x10c83d00 // FUNCTION: SHH360 0x82bef6b0
{
	if (m_pReverbPresets && nPreset >= 0 && nPreset < m_pReverbPresets->m_nNumPresets)
		m_pReverbPresets->m_pParams[nPreset] = params;
}



// Template instances and compiler-generated functions owned by this object.
// FUNCTION: SHH 0x10c85150 ??1TFileDependency@@QAE@XZ
// FUNCTION: SHH 0x10c85170 ??1?$StdAudioArray@H@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c85190 ??1?$StdAudioArray@UTString@@@StdAudio@@QAE@XZ // FUNCTION: SHH360 0x82bef720
// FUNCTION: SHH 0x10c851b0 ??1?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@QAE@XZ // FUNCTION: SHH360 0x82bef740
// FUNCTION: SHH 0x10c851d0 ??0?$TArray@UStdAudioHierarchy@StdAudio@@@@QAE@XZ // FUNCTION: SHH360 0x82bef748
// FUNCTION: SHH 0x10c85250 ??1?$TArray@UStdAudioHierarchy@StdAudio@@@@UAE@XZ // STUB: SHH360 0x82bf2b60
// FUNCTION: SHH 0x10c85350 ?Clear@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXXZ // FUNCTION: SHH360 0x82bf2c00
// FUNCTION: SHH 0x10c853e0 ?OnHeapSwitch@?$TArray@UStdAudioHierarchy@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82bef7a0
// FUNCTION: SHH 0x10c85420 ?OnHeapReset@?$TArray@UStdAudioHierarchy@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82bf2c88
// FUNCTION: SHH 0x10c854f0 ??0?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAE@XZ // FUNCTION: SHH360 0x82bef7c0
// FUNCTION: SHH 0x10c85570 ??1?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAE@XZ // FUNCTION: SHH360 0x82bf2280
// FUNCTION: SHH 0x10c85660 ?OnHeapSwitch@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82bef818
// FUNCTION: SHH 0x10c856a0 ?OnHeapReset@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82bf22f8
// FUNCTION: SHH 0x10c85760 ?Add@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEHABQAUStdAudioConfiguration@StdAudio@@@Z // FUNCTION: SHH360 0x82bf33a0
// FUNCTION: SHH 0x10c858c0 ?FindItem@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QBE_NABQAUStdAudioConfiguration@StdAudio@@AAH@Z // FUNCTION: SHH360 0x82bef840
// FUNCTION: SHH 0x10c85930 ?Add@?$TArray@PAUTResource_Base@@@@QAEHABQAUTResource_Base@@@Z
// FUNCTION: SHH 0x10c85a90 ??1?$THash@UConfigCueInfo@TSoundAPI@@@@QAE@XZ // FUNCTION: SHH360 0x82bf2360
// FUNCTION: SHH 0x10c85ae0 ?SetDivisor@?$THash@UConfigCueInfo@TSoundAPI@@@@QAEXI@Z // FUNCTION: SHH360 0x82bef8c0
// FUNCTION: SHH 0x10c85cc0 ?Insert@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NIUConfigCueInfo@TSoundAPI@@@Z // FUNCTION: SHH360 0x82bf1528
// FUNCTION: SHH 0x10c85d50 ?Contains@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NI@Z // FUNCTION: SHH360 0x82bf3480
// FUNCTION: SHH 0x10c85dd0 ?Find@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NAAUConfigCueInfo@TSoundAPI@@I@Z // FUNCTION: SHH360 0x82bf3500
// FUNCTION: SHH 0x10c85e60 ?Remove@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NI@Z // FUNCTION: SHH360 0x82bf15d8
// FUNCTION: SHH 0x10c85f20 ??$XML_Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SA_NPBDAAUStdAudioHierarchy@StdAudio@@ABUTFileName@@_N@Z // Hierarchy XML resource selection and archive dispatch are unresolved. // FUNCTION: SHH360 0x82bf60c0
// FUNCTION: SHH 0x10c86ce0 ??0?$TArray@PAUStdAudioCue@StdAudio@@@@QAE@XZ // FUNCTION: SHH360 0x82befa30
// FUNCTION: SHH 0x10c86d60 ??1?$TArray@PAUStdAudioCue@StdAudio@@@@UAE@XZ // FUNCTION: SHH360 0x82bf23a0
// FUNCTION: SHH 0x10c86e50 ?OnHeapSwitch@?$TArray@PAUStdAudioCue@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82befa88
// FUNCTION: SHH 0x10c86e90 ?OnHeapReset@?$TArray@PAUStdAudioCue@StdAudio@@@@UAEXXZ // FUNCTION: SHH360 0x82bf2418
// FUNCTION: SHH 0x10c86f50 ??_G?$TArray@UStdAudioHierarchy@StdAudio@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82bf2d18
// FUNCTION: SHH 0x10c86f90 ??_G?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82bf2480
// FUNCTION: SHH 0x10c86fd0 ??_G?$TArray@PAUStdAudioCue@StdAudio@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82bf24d0
// FUNCTION: SHH 0x10c87010 ??0iterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x82bf2520
// FUNCTION: SHH 0x10c87060 ??Eiterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x82bf1698
// FUNCTION: SHH 0x10c870d0 ??Eiterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x82befbb8
// FUNCTION: SHH 0x10c871a0 ??$Destroy@PAUStdAudioHierarchy@StdAudio@@@opt@@YAXPAUStdAudioHierarchy@StdAudio@@0@Z // FUNCTION: SHH360 0x82bf2568
// FUNCTION: SHH 0x10c87250 ?At@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEAAPAUStdAudioConfiguration@StdAudio@@H@Z // FUNCTION: SHH360 0x82befc70
// FUNCTION: SHH 0x10c87340 ?Expand@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@AAEXH@Z // FUNCTION: SHH360 0x82bf2f98
// FUNCTION: SHH 0x10c873e0 ?MoveToNewBuffer@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@AAEXXZ // FUNCTION: SHH360 0x82bf2670
// FUNCTION: SHH 0x10c87490 ?Expand@?$TArray@PAUTResource_Base@@@@AAEXH@Z
// FUNCTION: SHH 0x10c87530 ?MoveToNewBuffer@?$TArray@PAUTResource_Base@@@@AAEXXZ
// FUNCTION: SHH 0x10c875e0 ?FindItem@?$THash@UConfigCueInfo@TSoundAPI@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x82bf3040
// FUNCTION: SHH 0x10c876a0 ?AllocNode@?$THash@UConfigCueInfo@TSoundAPI@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x82befcf8
// FUNCTION: SHH 0x10c87720 ?FreeNode@?$THash@UConfigCueInfo@TSoundAPI@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x82befd40
// FUNCTION: SHH 0x10c877b0 ??$Res_DeserializeBinary@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82bf5bc8
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<StdAudio::StdAudioHierarchy>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10c87950 ??$XML_DeserializeDelegate@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SA_NPBDAAUStdAudioHierarchy@StdAudio@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // Hierarchy resource lookup and binary fallback are unresolved. // FUNCTION: SHH360 0x82befdc8
// FUNCTION: SHH 0x10c87cc0 ??$Res_DeserializeText@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The hierarchy text resource callback needs the archive reader. // FUNCTION: SHH360 0x82bf5fa0
template void* TXMLDataLoader::Res_DeserializeText<StdAudio::StdAudioHierarchy>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10c87e80 ??$XML_SerializeBinaryOnlyIfNeeded@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SAXAAUStdAudioHierarchy@StdAudio@@ABUTFileName@@I@Z // Hierarchy binary cache validation and writing are unresolved. // FUNCTION: SHH360 0x82bf5cc8
// FUNCTION: SHH 0x10c881f0 ?Add@?$TArray@UTFileDependency@@@@QAEHABUTFileDependency@@@Z
// FUNCTION: SHH 0x10c883b0 ??4StdAudioHierarchy@StdAudio@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82bf35d8
// FUNCTION: SHH 0x10c88410 ??4?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82bf31a0
template TArray<StdAudioHierarchy>& TArray<StdAudioHierarchy>::operator=(const TArray<StdAudioHierarchy>&);
// FUNCTION: SHH 0x10c884f0 ?SetAllocLength@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEXH@Z // FUNCTION: SHH360 0x82bf2700
// FUNCTION: SHH 0x10c886a0 ?Allocate@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@CAPAPAUStdAudioConfiguration@StdAudio@@H@Z // FUNCTION: SHH360 0x82beff40
// FUNCTION: SHH 0x10c886f0 ?SetAllocLength@?$TArray@PAUTResource_Base@@@@QAEXH@Z
// FUNCTION: SHH 0x10c888a0 ?Allocate@?$TArray@PAUTResource_Base@@@@CAPAPAUTResource_Base@@H@Z
// FUNCTION: SHH 0x10c888f0 ?Clear@?$THash@UConfigCueInfo@TSoundAPI@@@@QAEXXZ // FUNCTION: SHH360 0x82beff70
// FUNCTION: SHH 0x10c88990 ??$XML_DeserializeBinary@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82bf58a0
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<StdAudio::StdAudioHierarchy>(StdAudio::StdAudioHierarchy&, TArchive&);
// FUNCTION: SHH 0x10c88be0 ??$XML_DeserializeText@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // The text-archive overload needs SAX parser and stream setup. // FUNCTION: SHH360 0x82bf5ed8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<StdAudio::StdAudioHierarchy>(char const*, StdAudio::StdAudioHierarchy&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10c88d10 ??$XML_SerializeBinary@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82bf5a28
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<StdAudio::StdAudioHierarchy>(StdAudio::StdAudioHierarchy&, TArchive&);
// FUNCTION: SHH 0x10c88e10 ?Expand@?$TArray@UTFileDependency@@@@AAEXH@Z
// FUNCTION: SHH 0x10c88eb0 ?MoveToNewBuffer@?$TArray@UTFileDependency@@@@AAEXXZ
// FUNCTION: SHH 0x10c88fa0 ?Reset@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXXZ // FUNCTION: SHH360 0x82bf28d8
template void TArray<StdAudioHierarchy>::Reset();
// FUNCTION: SHH 0x10c89060 ?Add@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82bf4d48
template void TArray<StdAudioHierarchy>::Add(const TArray<StdAudioHierarchy>&);
// FUNCTION: SHH 0x10c890f0 ?Add@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEHABUStdAudioHierarchy@StdAudio@@@Z // FUNCTION: SHH360 0x82bf30c8
template int TArray<StdAudioHierarchy>::Add(const StdAudioHierarchy&);
// FUNCTION: SHH 0x10c892d0 ??1StdAudioHierarchy@StdAudio@@QAE@XZ // FUNCTION: SHH360 0x82beee10
// FUNCTION: SHH 0x10c89330 ??0StdAudioHierarchy@StdAudio@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82bf51d0
// FUNCTION: SHH 0x10c893c0 ??0?$TArray@UStdAudioHierarchy@StdAudio@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82bf5160
template TArray<StdAudioHierarchy>::TArray(const TArray<StdAudioHierarchy>&);
// FUNCTION: SHH 0x10c89490 ?Erase@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXPAUStdAudioHierarchy@StdAudio@@0@Z // FUNCTION: SHH360 0x82bf4b30
template void TArray<StdAudioHierarchy>::Erase(StdAudioHierarchy*, StdAudioHierarchy*);
// FUNCTION: SHH 0x10c89580 ?SetAllocLength@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXH@Z // FUNCTION: SHH360 0x82bf4c18
template void TArray<StdAudioHierarchy>::SetAllocLength(int);
// FUNCTION: SHH 0x10c896f0 ?Expand@?$TArray@UStdAudioHierarchy@StdAudio@@@@AAEXH@Z // FUNCTION: SHH360 0x82bf00c0
template void TArray<StdAudioHierarchy>::Expand(int);
// FUNCTION: SHH 0x10c89790 ?Erase@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEXPAPAUStdAudioConfiguration@StdAudio@@0@Z // FUNCTION: SHH360 0x82bf17e0
// FUNCTION: SHH 0x10c89870 ?Erase@?$TArray@PAUTResource_Base@@@@QAEXPAPAUTResource_Base@@0@Z
// FUNCTION: SHH 0x10c89950 ??$Serialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyFormatter@@AAEXPBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82bf56d8
template void TXMLPropertyFormatter::Serialize<StdAudio::StdAudioHierarchy>(char const*, StdAudio::StdAudioHierarchy&, TArchive&);

// FUNCTION: SHH 0x10c89af0 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bf5458
template void TXMLPropertyFormatter::XML_ElementList<StdAudio::StdAudioHierarchy>(char const*, TArray<StdAudio::StdAudioHierarchy>&, int);
// FUNCTION: SHH 0x10c89cf0 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z // STUB: SHH360 0x82bf4fe0
template void TXMLPropertyTextStreamReader::XML_ElementList<StdAudio::StdAudioHierarchy>(TXMLPropertyFormatter&, char const*, TArray<StdAudio::StdAudioHierarchy>&, int);
// FUNCTION: SHH 0x10c89ec0 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z // FUNCTION: SHH360 0x82bf5308
template void TXMLPropertyBinaryStreamReader::XML_ElementList<StdAudio::StdAudioHierarchy>(TXMLPropertyFormatter&, char const*, TArray<StdAudio::StdAudioHierarchy>&, int);
// FUNCTION: SHH 0x10c8a010 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z // Text writing of recursive hierarchy children still needs exact list helpers. // FUNCTION: SHH360 0x82bf2db0
template void TXMLPropertyTextStreamWriter::XML_ElementList<StdAudio::StdAudioHierarchy>(TXMLPropertyFormatter&, char const*, TArray<StdAudio::StdAudioHierarchy>&, int);
// FUNCTION: SHH 0x10c8a1e0 ?SetLength@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXHABUStdAudioHierarchy@StdAudio@@@Z // FUNCTION: SHH360 0x82bf5260
template void TArray<StdAudioHierarchy>::SetLength(int, const StdAudioHierarchy&);
// FUNCTION: SHH 0x10c8a320 ?At@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEAAUStdAudioHierarchy@StdAudio@@H@Z // FUNCTION: SHH360 0x82bf0038
template StdAudioHierarchy& TArray<StdAudioHierarchy>::At(int);
// FUNCTION: SHH 0x10c8a410 ??$XML_DeserializeText@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUStdAudioHierarchy@StdAudio@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // The text reader overload needs SAX parser node and archive setup. // FUNCTION: SHH360 0x82bf5b08
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<StdAudio::StdAudioHierarchy>(char const*, StdAudio::StdAudioHierarchy&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10c8a500 ?SetAllocLength@?$TArray@UTFileDependency@@@@QAEXH@Z
// FUNCTION: SHH 0x10c8a6e0 ?Allocate@?$TArray@UTFileDependency@@@@CAPAUTFileDependency@@H@Z
// FUNCTION: SHH 0x10c8a730 ?Allocate@?$TArray@UStdAudioHierarchy@StdAudio@@@@CAPAUStdAudioHierarchy@StdAudio@@H@Z // FUNCTION: SHH360 0x82bf01a0
template StdAudioHierarchy* TArray<StdAudioHierarchy>::Allocate(int);
// FUNCTION: SHH 0x10c8a780 ?MoveToNewBuffer@?$TArray@UStdAudioHierarchy@StdAudio@@@@AAEXXZ // FUNCTION: SHH360 0x82bf2818
template void TArray<StdAudioHierarchy>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c8a800 ??$Add@PBUStdAudioHierarchy@StdAudio@@@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXPBUStdAudioHierarchy@StdAudio@@0@Z // FUNCTION: SHH360 0x82bf3230
template void TArray<StdAudioHierarchy>::Add<const StdAudioHierarchy*>(const StdAudioHierarchy*, const StdAudioHierarchy*);
// FUNCTION: SHH 0x10c8a840 ??$UninitializedCopy@PAUStdAudioHierarchy@StdAudio@@PAU12@@opt@@YAXPAUStdAudioHierarchy@StdAudio@@00@Z // FUNCTION: SHH360 0x82bf18a8
template void opt::UninitializedCopy<StdAudioHierarchy*, StdAudioHierarchy*>(StdAudioHierarchy*, StdAudioHierarchy*, StdAudioHierarchy*);
// FUNCTION: SHH 0x10c8a900 ??$Serialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82bf5590
template void TXMLPropertyTextStreamWriter::Serialize<StdAudio::StdAudioHierarchy>(TXMLPropertyFormatter&, char const*, StdAudio::StdAudioHierarchy&, TArchive&);
// FUNCTION: SHH 0x10c8aa80 ??$Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyFormatter@@AAEXPBDAAUStdAudioHierarchy@StdAudio@@PBUTXMLPropNodeLink@@@Z // The formatter still needs hierarchy node-link deserialization. // FUNCTION: SHH360 0x82bf5770
template void TXMLPropertyFormatter::Deserialize<StdAudio::StdAudioHierarchy>(char const*, StdAudio::StdAudioHierarchy&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10c8ac60 ?Erase@?$TArray@UTFileDependency@@@@QAEXPAUTFileDependency@@0@Z
// FUNCTION: SHH 0x10c8ad60 ??$Move@PAUTFileDependency@@PAU1@@opt@@YAXPAUTFileDependency@@00@Z
// FUNCTION: SHH 0x10c8ae20 ??$MoveOpt@PAUStdAudioHierarchy@StdAudio@@PAU12@@detail@opt@@YAXPAUStdAudioHierarchy@StdAudio@@00U?$IsPODTag@$0A@@01@@Z // STUB: SHH360 0x82bf18f8

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82beed90 ?GetName@StdAudioConfiguration@StdAudio@@QBAPBDXZ
// FUNCTION: SHH360 0x82beeda8 ?GetNextId@StdAudioConfiguration@StdAudio@@QBAHXZ
// FUNCTION: SHH360 0x82beedc0 ??_GTSoundListener@@QAAPAXI@Z
// FUNCTION: SHH360 0x82bef2e0 ??_GStdAudioConfiguration@StdAudio@@QAAPAXI@Z
// FUNCTION: SHH360 0x82bef708 ??0?$StdAudioArray@UTString@@@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bef728 ??0?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bef838 ?Length@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QBAHXZ
// FUNCTION: SHH360 0x82bef898 ??0?$THash@UConfigCueInfo@TSoundAPI@@@@QAA@XZ
// FUNCTION: SHH360 0x82bef9e8 ??$LockTurn@UStdAudioCue@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioCue@1@H@Z
// FUNCTION: SHH360 0x82befaa8 ??$LockTurn@UStdAudioPitchGain@StdAudio@@@StdAudioItem@StdAudio@@QAAPAUStdAudioPitchGain@1@H@Z
// FUNCTION: SHH360 0x82befb48 ?IsPtrType@?$type_utils@PAUStdAudioConfiguration@StdAudio@@@@SA_NXZ
// FUNCTION: SHH360 0x82befb50 ?IsInGlobalHeap@?$type_utils@PAUStdAudioConfiguration@StdAudio@@@@SA_NPBUStdAudioConfiguration@StdAudio@@@Z
// FUNCTION: SHH360 0x82befb58 ?second@iterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QBAAAUConfigCueInfo@TSoundAPI@@XZ
// FUNCTION: SHH360 0x82befb68 ??9iterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x82befb98 ??0iterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82befc48 ?Begin@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAAPAUStdAudioHierarchy@StdAudio@@XZ
// FUNCTION: SHH360 0x82befc50 ?Begin@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAAPAPAUStdAudioConfiguration@StdAudio@@XZ
// FUNCTION: SHH360 0x82befc58 ?End@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAAPAPAUStdAudioConfiguration@StdAudio@@XZ
// FUNCTION: SHH360 0x82beff28 ??0iterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x82beff38 ??$XML_SerializationDelegate@UStdAudioHierarchy@StdAudio@@@@YAXAAUStdAudioHierarchy@StdAudio@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82beff68 ??$DestroyOpt@PAPAUStdAudioConfiguration@StdAudio@@@detail@opt@@YAXPAPAUStdAudioConfiguration@StdAudio@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bf0168 ??$UninitializedCopyOpt@PAPAUStdAudioConfiguration@StdAudio@@PAPAU12@@detail@opt@@YAXPAPAUStdAudioConfiguration@StdAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bf0190 ?IsPtrType@?$type_utils@UStdAudioHierarchy@StdAudio@@@@SA_NXZ
// FUNCTION: SHH360 0x82bf0198 ?IsInGlobalHeap@?$type_utils@UStdAudioHierarchy@StdAudio@@@@SA_NABUStdAudioHierarchy@StdAudio@@@Z
// FUNCTION: SHH360 0x82bf01c8 ??$MoveOpt@PAUStdAudioConfiguration@StdAudio@@@detail@opt@@YAXPAPAUStdAudioConfiguration@StdAudio@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82bf01e8 ??$Serialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82bf0200 ?Begin@?$TArray@UStdAudioHierarchy@StdAudio@@@@QBAPBUStdAudioHierarchy@StdAudio@@XZ
// FUNCTION: SHH360 0x82bf0208 ?End@?$TArray@UStdAudioHierarchy@StdAudio@@@@QBAPBUStdAudioHierarchy@StdAudio@@XZ
// FUNCTION: SHH360 0x82bf0220 ??$UninitializedCopyOpt@PAUStdAudioHierarchy@StdAudio@@PAU12@@detail@opt@@YAXPAUStdAudioHierarchy@StdAudio@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82bf0270 ??$Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82bf0288 ??$Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82bf02a0 ??$Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82bf02b8 ??_GStdAudioHierarchy@StdAudio@@QAAPAXI@Z
// FUNCTION: SHH360 0x82bf1520 ??A?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAAAAPAUStdAudioConfiguration@StdAudio@@H@Z
// FUNCTION: SHH360 0x82bf16e8 ?End@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAAPAUStdAudioHierarchy@StdAudio@@XZ
// FUNCTION: SHH360 0x82bf1700 ??$Destroy@PAPAUStdAudioConfiguration@StdAudio@@@opt@@YAXPAPAUStdAudioConfiguration@StdAudio@@0@Z
// FUNCTION: SHH360 0x82bf1708 ?Purge@?$THash@UConfigCueInfo@TSoundAPI@@@@QAAXXZ
// FUNCTION: SHH360 0x82bf1748 ??A?$TArray@UStdAudioHierarchy@StdAudio@@@@QAAAAUStdAudioHierarchy@StdAudio@@H@Z
// FUNCTION: SHH360 0x82bf17a8 ??$UninitializedCopy@PAPAUStdAudioConfiguration@StdAudio@@PAPAU12@@opt@@YAXPAPAUStdAudioConfiguration@StdAudio@@00@Z
// FUNCTION: SHH360 0x82bf1888 ??$Move@PAPAUStdAudioConfiguration@StdAudio@@PAPAU12@@opt@@YAXPAPAUStdAudioConfiguration@StdAudio@@00@Z
// FUNCTION: SHH360 0x82bf2598 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z
// FUNCTION: SHH360 0x82bf28a8 ??$Move@PAUStdAudioHierarchy@StdAudio@@PAU12@@opt@@YAXPAUStdAudioHierarchy@StdAudio@@00@Z
// FUNCTION: SHH360 0x82bf2d68 ?end@?$THash@UConfigCueInfo@TSoundAPI@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82bf3270 ??0StdAudioHierarchy@StdAudio@@QAA@XZ
// FUNCTION: SHH360 0x82bf3598 ?AddAndGet@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAAAAUStdAudioHierarchy@StdAudio@@ABU23@@Z
// FUNCTION: SHH360 0x82bf4d30 ?Reserve@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAAXH@Z
// FUNCTION: SHH360 0x82bf5248 ??$placement_new@UStdAudioHierarchy@StdAudio@@U12@@@YAPAUStdAudioHierarchy@StdAudio@@PAXABU01@@Z
// FUNCTION: SHH360 0x82bf5588 ??$Serialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82bf5668 ??$Serialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82bf5670 ??$Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82bf17d0 ?Back@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAAAAUStdAudioHierarchy@StdAudio@@XZ

// FUNCTION: SHH360 0x8319f508 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f548 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f588 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f5c8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f608 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b38 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b48 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b58 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b68 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b78 static ??__FgTSoundAPI@?1??GetSingleton@TSoundAPI@@SAPAU1@XZ@YAXXZ
