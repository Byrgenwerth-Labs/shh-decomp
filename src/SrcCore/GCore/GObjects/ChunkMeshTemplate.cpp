// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include "ChunkMeshTemplate.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "Chunk.h"
#include "GO.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "ChunkSystem.h"
#include "StdMem_Track.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
enum { CHUNK_RANDOM_ORIENTATION = 2 };



ChunkSystem::TEmittedMeshSettings::TEmittedMeshSettings() // FUNCTION: SHH 0x10502a80 // FUNCTION: SHH360 0x82524720
{
	m_aMeshSpec.m_file.SetPath("");

	m_nSpawnPriority = 100;
	m_fEffectProbability = 0.0f;
	m_addBlendMode = false;

	m_fLifespan = 10.0f;
	m_fLifespanDeviation = 3.0f;
	m_fSpeed = 0.0f;
	m_fSpeedDeviation = 0.0f;
	m_bRandomizeOrientation = true;

	m_fFadeTime = 3.0f;
	m_fFadeTimeDeviation = 1.0f;
}

void ChunkSystem::TEmittedMeshSettings::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10502b80 // FUNCTION: SHH360 0x82523e90
{


	pScriptDef->Prop_AddMesh("Mesh File", m_aMeshSpec.m_file.GetPath(), m_aMeshSpec, 0);
	pScriptDef->Prop_AddInt("Spawn Priority", m_nSpawnPriority, 0, 0, 100)->SetHelpText("The relative likelyhood that when a mesh gets spawned it will be from this file, rather than from others in this list.");


	pScriptDef->Prop_AddBool("Add Blend Mode", m_addBlendMode, 0);
	pScriptDef->Prop_AddFlt("Effect Probability", m_fEffectProbability, 0, 0.0f, 1.0f)->SetHelpText("The probability that the effect will be applied to a given chunk.  1.0 is always, 0.0 is never.");


	pScriptDef->Prop_AddFlt("Lifespan", m_fLifespan, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Lifespan Deviation", m_fLifespanDeviation, 0, 0.0f, 1.0e38f);

	pScriptDef->Prop_AddFlt("Speed", m_fSpeed, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Speed Deviation", m_fSpeedDeviation, 0, 0.0f, 1.0e38f);

	pScriptDef->Prop_AddBool("Randomize Orientation", m_bRandomizeOrientation, 0)->SetHelpText("If true, the object will be spawned with a random orientation.  If false, it will appear as it did in the file.");


	pScriptDef->Prop_AddFlt("Fade Time", m_fFadeTime, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Fade Time Deviation", m_fFadeTimeDeviation, 0, 0.0f, 1.0e38f);
}

ChunkSystem::TChunkMeshTemplate::TChunkMeshTemplate() // FUNCTION: SHH 0x10502d70 // FUNCTION: SHH360 0x82524800
{
	m_pMesh = 0;
	m_meshSpec.m_file.SetPath("");
	m_chunkMultiple = 1.0f;
	m_iSegment = -1;
	m_overrideMeshTemplate = false;

}

void ChunkSystem::TChunkMeshTemplate::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10502e20 // FUNCTION: SHH360 0x825240a8
{
	pScriptDef->Prop_AddMesh("Mesh File", m_meshSpec.m_file.GetPath(), m_meshSpec, 0);
	pScriptDef->Prop_AddFlt("Chunk Multiple", m_chunkMultiple, 0, 0.0f, 1.0e38f);
	m_chunkProps.Prop_Serialize(pScriptDef);
}

void ChunkSystem::TChunkMeshTemplate::PreCache() // FUNCTION: SHH 0x10502ea0 // FUNCTION: SHH360 0x82524138
{
	TEInterface* pIF = IStandard->base.pIF; pIF->Res()->PreCache(m_meshSpec.m_file, RESOURCETYPE_MODEL, 0);
	m_chunkProps.PreCache();
}

void ChunkSystem::TChunkMeshTemplate::Cleanup() // FUNCTION: SHH 0x10502ef0 // FUNCTION: SHH360 0x82524db0
{
	for (int i = m_chunkMeshes.Length() - 1; i >= 0; --i)
	{
		if (m_chunkMeshes[i] < 0)
			continue;

		const TCachedChunkMesh* pMesh = static_cast<IChunkSystemManager*>(IChunkSystemManager::GetSingleton())->GetChunkMesh(m_chunkMeshes[i]);
		if (pMesh && !Mem_DataIsInGlobalHeap(pMesh))
		{
			static_cast<IChunkSystemManager*>(IChunkSystemManager::GetSingleton())->ReleaseChunkMesh(m_chunkMeshes[i]);
			m_chunkMeshes.Remove(i);
		}
	}

	if (!Mem_DataIsInGlobalHeap(m_pMesh))
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
}

bool ChunkSystem::TChunkMeshTemplate::Init() // FUNCTION: SHH 0x10503040 // FUNCTION: SHH360 0x825253b0
{
	if (!StrLen(m_meshSpec.m_file.GetFile(REMOVE_EXT)))
		return false;

	if (m_pMesh)
		return true;

	IStandard->base.pIF->pRes->Push_DepartmentWarningCategory(WARNING_EnvironmentalArt);
	TGMMesh* pMesh = new TGMMesh();
	bool loaded = pMesh->Load(m_meshSpec);
	IStandard->base.pIF->pRes->Pop_DepartmentWarningCategory();

	if (!loaded)
	{
		delete pMesh;
		return false;
	}

	if (pMesh->m_pModel.CanBeStreamed())
	{
		TResource<TRndModel> pTemplate;
		TFileName fileName;
		m_meshSpec.GetResourceLockName(fileName);
		IStandard->base.pIF->pRes->GetResource(pTemplate, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);
		if (pTemplate.CanBeStreamed())
		{
			IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pTemplate.m_pResBase, this, 0, IChunkSystemManager::StreamingCallbackLoad, IChunkSystemManager::StreamingCallbackActivate, IChunkSystemManager::StreamingCallbackDeactivate, IChunkSystemManager::StreamingCallbackUnload);
		}
	}

	if (pMesh->m_pModel.IsPtrValid())
	{
		TArray<TRndMeshEntry> entries;
		pMesh->m_pModel->GetMeshEntries(entries);
		TGMMeshSpec chunkSpec = m_meshSpec;
		int nEntries = entries.Length();
		for (int i = 0; i < nEntries; ++i)
		{
			TRndMeshEntry& entry = entries[i];
			int meshIdx = i; // NOTE: Original dead store recorded on PDB line 158 (R36).
			chunkSpec.m_baseMeshName = entry.name;
			int handle = static_cast<IChunkSystemManager*>(IChunkSystemManager::GetSingleton())->CacheChunkMesh(m_pMesh, chunkSpec, m_iSegment, false);
			if (handle != -1)
				m_chunkMeshes.Add(handle);
		}
	}

	m_pMesh = pMesh;
	return true;
}












void ChunkSystem::TChunkMeshTemplate::SetupChunk(ChunkSystem::TChunk* chunk, IObject* source) const // FUNCTION: SHH 0x105034a0 // FUNCTION: SHH360 0x825248b8
{
	SetupChunk(chunk, TGO::RandInt(m_chunkMeshes.Length()), source);
}

void ChunkSystem::TChunkMeshTemplate::SetupChunk(ChunkSystem::TChunk* chunk, int meshIndex, IObject* source) const // FUNCTION: SHH 0x105034e0 // FUNCTION: SHH360 0x82524548
{
	int meshHandle = m_chunkMeshes[meshIndex];
	if (meshHandle == -1)
		return;
	chunk->AssignMesh(meshHandle);
	m_chunkProps.SetupChunk(chunk, source);
}

ChunkSystem::TChunkMeshTemplate::TChunkMeshTemplate(const ChunkSystem::TEmittedMeshSettings& meshSettings) // FUNCTION: SHH 0x10503530 // FUNCTION: SHH360 0x82524910
{
	m_pMesh = 0;
	m_meshSpec.m_file.SetPath("");
	m_chunkMultiple = 1.0f;
	m_meshSpec = meshSettings.m_aMeshSpec;
	m_chunkProps.m_lifespan = meshSettings.m_fLifespan;
	m_chunkProps.m_lifespanDeviation = meshSettings.m_fLifespanDeviation;
	m_chunkProps.m_speed = meshSettings.m_fSpeed;
	m_chunkProps.m_speedDeviation = meshSettings.m_fSpeedDeviation;
	m_chunkProps.m_fadeTime = meshSettings.m_fFadeTime;
	m_chunkProps.m_fadeDeviation = meshSettings.m_fFadeTimeDeviation;
	m_chunkProps.m_chunkFlags |= meshSettings.m_bRandomizeOrientation ? CHUNK_RANDOM_ORIENTATION : 0;
}

void ChunkSystem::TChunkMeshTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10503670 // FUNCTION: SHH360 0x82525bb0
{
	f.XML_Attr("ChunkMultiple", m_chunkMultiple);
	f.XML_Element("mesh:MeshSpec", m_meshSpec, 0, "id");
	f.XML_Element("chunk:ChunkSetupProperties", m_chunkProps, 0, "id");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10503c90 ??1TRndMeshEntry@@QAE@XZ // FUNCTION: SHH360 0x82523e88
// FUNCTION: SHH 0x105044a0 ??_E?$TArray@UTRndMeshEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82524b78
// FUNCTION: SHH 0x10503b70 ?GetMeshEntries@TRndModel@@QBEXAAU?$TArray@UTRndMeshEntry@@@@@Z // FUNCTION: SHH360 0x82525318
// FUNCTION: SHH 0x10503cb0 ??0?$TArray@UTRndMeshEntry@@@@QAE@XZ // FUNCTION: SHH360 0x82524198
template TArray<TRndMeshEntry>::TArray();
// FUNCTION: SHH 0x10503d30 ??1?$TArray@UTRndMeshEntry@@@@UAE@XZ // FUNCTION: SHH360 0x82524a48
template TArray<TRndMeshEntry>::~TArray();
// FUNCTION: SHH 0x10503e30 ?OnHeapSwitch@?$TArray@UTRndMeshEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825241f0
template void TArray<TRndMeshEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10503e70 ?OnHeapReset@?$TArray@UTRndMeshEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82524ae8
template void TArray<TRndMeshEntry>::OnHeapReset();
// FUNCTION: SHH 0x10503f40 ?Add@?$TArray@UTRndMeshEntry@@@@QAEHABUTRndMeshEntry@@@Z // FUNCTION: SHH360 0x82525050
template int TArray<TRndMeshEntry>::Add(const TRndMeshEntry&);
// FUNCTION: SHH 0x10504100 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyFormatter@@QAEXPBDAAUTGMMeshSpec@@00@Z // FUNCTION: SHH360 0x82525ad0

// FUNCTION: SHH 0x10504360 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTChunkSetupProperties@ChunkSystem@@00@Z // FUNCTION: SHH360 0x82525708
// FUNCTION: SHH 0x105044e0 ?At@?$TArray@UTRndMeshEntry@@@@QAEAAUTRndMeshEntry@@H@Z // FUNCTION: SHH360 0x82524248
template TRndMeshEntry& TArray<TRndMeshEntry>::At(int);
// FUNCTION: SHH 0x105045d0 ?Expand@?$TArray@UTRndMeshEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x82524fa8
template void TArray<TRndMeshEntry>::Expand(int);
// FUNCTION: SHH 0x10504670 ?MoveToNewBuffer@?$TArray@UTRndMeshEntry@@@@AAEXXZ // FUNCTION: SHH360 0x82524bc8
template void TArray<TRndMeshEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10504760 ??$Destroy@PAUTRndMeshEntry@@@opt@@YAXPAUTRndMeshEntry@@0@Z // FUNCTION: SHH360 0x82524598
// FUNCTION: SHH 0x105047c0 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTGMMeshSpec@@11@Z // FUNCTION: SHH360 0x82525918
// FUNCTION: SHH 0x10504a60 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTChunkSetupProperties@ChunkSystem@@11@Z // FUNCTION: SHH360 0x82525168
// FUNCTION: SHH 0x10504d00 ?SetAllocLength@?$TArray@UTRndMeshEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x82524c78
template void TArray<TRndMeshEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10504ee0 ?Allocate@?$TArray@UTRndMeshEntry@@@@CAPAUTRndMeshEntry@@H@Z // FUNCTION: SHH360 0x825242d0
template TRndMeshEntry* TArray<TRndMeshEntry>::Allocate(int);
// FUNCTION: SHH 0x10504f30 ?Erase@?$TArray@UTRndMeshEntry@@@@QAEXPAUTRndMeshEntry@@0@Z // FUNCTION: SHH360 0x82524618
template void TArray<TRndMeshEntry>::Erase(TRndMeshEntry*, TRndMeshEntry*);
// FUNCTION: SHH 0x10505030 ??$Move@PAUTRndMeshEntry@@PAU1@@opt@@YAXPAUTRndMeshEntry@@00@Z // FUNCTION: SHH360 0x825246f0

inline void TGMMeshSpec::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10504240 // FUNCTION: SHH360 0x825257e8
{
	if (f.XML_IsReading())
	{
		TString strMeshName;
		f.XML_Attr("MeshName", strMeshName);
		m_file.SetFile(strMeshName);
		m_file.SetPath(strMeshName);
	}
	else
	{
		TString strMeshName(m_file.GetFile(REMOVE_EXT));
		f.XML_Attr("MeshName", strMeshName);
	}
}

// FUNCTION: SHH360 0x82523e58 ??0TRndMeshEntry@@QAA@XZ
// FUNCTION: SHH360 0x82524210 ?Length@?$TArray@UTRndMeshEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x82524218 ?IsPtrType@?$type_utils@UTRndMeshEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x82524220 ?IsInGlobalHeap@?$type_utils@UTRndMeshEntry@@@@SA_NABUTRndMeshEntry@@@Z
// FUNCTION: SHH360 0x82524228 ?Begin@?$TArray@UTRndMeshEntry@@@@QAAPAUTRndMeshEntry@@XZ
// FUNCTION: SHH360 0x82524230 ?End@?$TArray@UTRndMeshEntry@@@@QAAPAUTRndMeshEntry@@XZ
// FUNCTION: SHH360 0x825242f8 ??$XML_SerializationDelegate@UTChunkSetupProperties@ChunkSystem@@@@YAXAAUTChunkSetupProperties@ChunkSystem@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82524300 ??_GTRndMeshEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x82524350 ??4TRndMeshEntry@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825243a0 ??$placement_new@UTRndMeshEntry@@U1@@@YAPAUTRndMeshEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x825243d8 ??A?$TArray@UTRndMeshEntry@@@@QAAAAUTRndMeshEntry@@H@Z
// FUNCTION: SHH360 0x825243e0 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTChunkSetupProperties@ChunkSystem@@11@Z
// FUNCTION: SHH360 0x82524438 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTChunkSetupProperties@ChunkSystem@@11@Z
// FUNCTION: SHH360 0x82524440 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTChunkSetupProperties@ChunkSystem@@11@Z
// FUNCTION: SHH360 0x82524448 ??$DestroyOpt@PAUTRndMeshEntry@@@detail@opt@@YAXPAUTRndMeshEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82524498 ??$UninitializedCopyOpt@PAUTRndMeshEntry@@PAU1@@detail@opt@@YAXPAUTRndMeshEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825244e0 ??$MoveOpt@PAUTRndMeshEntry@@PAU1@@detail@opt@@YAXPAUTRndMeshEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825245c8 ??$UninitializedCopy@PAUTRndMeshEntry@@PAU1@@opt@@YAXPAUTRndMeshEntry@@00@Z
// FUNCTION: SHH360 0x825258b0 ??$XML_SerializationDelegate@UTGMMeshSpec@@@@YAXAAUTGMMeshSpec@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x825258b8 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGMMeshSpec@@11@Z
// FUNCTION: SHH360 0x82525910 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGMMeshSpec@@11@Z
// FUNCTION: SHH360 0x82525ac8 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTGMMeshSpec@@11@Z
// FUNCTION: SHH360 0x82523d88 static ValidateName
