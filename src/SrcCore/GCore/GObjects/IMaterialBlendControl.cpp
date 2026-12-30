// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include <Slayer\standard\TPropertySystem.h>
#include "IMesh.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "IMaterialBlendControl.h"
#include "StdSequenceOptimizers.hpp"
#include "InstanceManager.h"
#include "StdRTTI.h"
#include "GO.h"
// include: c:\slayer\PC
#include "../../GMesh/GMMesh.h"
#include "TInstRenderData.h"
#include "StdTimer.h"
#include "../../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "StdMathInclude.h"
#include "StdAssert.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Lerp.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
INSTANCE_IMPLEMENT(IMaterialBlendControl, IEntity) // FUNCTION: SHH 0x102aa430 // FUNCTION: SHH 0x102aa440 // FUNCTION: SHH 0x102aa450 // FUNCTION: SHH 0x102aa460 // FUNCTION: SHH 0x102aa470 // FUNCTION: SHH360 0x8238b480 // FUNCTION: SHH360 0x8238b490 // FUNCTION: SHH360 0x8238b4a0 // FUNCTION: SHH360 0x8238b4a8 // FUNCTION: SHH360 0x8238b4b8
IMaterialBlendControl::IMaterialBlendControl() // FUNCTION: SHH 0x102aa4b0 // FUNCTION: SHH360 0x8238e5d0
{
}
// flags: /D RND_EXTERNAL



IMaterialBlendControl::~IMaterialBlendControl() // FUNCTION: SHH 0x102aa510 // FUNCTION: SHH360 0x8238e760
{
	ForgetMeshes();
}





const char* IMaterialBlendControl::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x102aa580
{
	return "mat_blender";
}





void IMaterialBlendControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102aa590 // FUNCTION: SHH360 0x8238b4f8
{
#ifndef _XBOX
	IEntity::SlayEd_QueryDrawInfo(dList);

	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		bool bNoMesh = true;
		TMaterialBlendMesh& blendMesh = m_dMaterialBlendMesh[i];

		if (blendMesh.m_pMesh)
		{
			dList.Add(new TInstRenderDataLink(this, blendMesh.m_pMesh, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
			dList.Add(new TInstRenderDataLink(this, blendMesh.m_pTriggerWhenDone, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));

			TRndModel* pModel = (TRndModel*)IEngine()->Res()->Lock(blendMesh.m_pMesh->mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
			if (pModel && pModel->GetNumMeshes())
			{
				blendMesh.m_dMeshNameList.Clear();
				for (int j = 0, CountJ = pModel->GetNumMeshes(); j < CountJ; ++j)
				{
					TRndMeshStatic* pMesh = pModel->GetMesh(j);
					bNoMesh = false;
					blendMesh.m_dMeshNameList.Add(pMesh->GetName());
				}
			}
		}
		if (bNoMesh)
		{
			blendMesh.m_dMeshNameList.Clear();
			blendMesh.m_dMeshNameList.Add("None");
		}
	}
#endif
}











void IMaterialBlendControl::Prop_Serialize() // FUNCTION: SHH 0x102aaa60 // FUNCTION: SHH360 0x8238f6c0
{
	IObject::Prop_Serialize();

	TProperty* pProp = GetScriptDef()->Prop_AddGrpList_("Meshes", m_dMaterialBlendMesh, 256, 0, __FILE__, __LINE__);
}






void IMaterialBlendControl::InitInLevel() // FUNCTION: SHH 0x102aaad0 // FUNCTION: SHH360 0x8238bc70
{
	IObject::InitInLevel();

	TResource<TRndWorld>& World = TRndWorld::GetWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &(*World);

	const TArray<TString>& dSectorNames = pWorld->GetSectorFileNames();

#define SECTOR_NAME_LENGTH 256
	char SectorName[SECTOR_NAME_LENGTH];
	TIDString SectorString;

	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		TMaterialBlendMesh& Mesh = m_dMaterialBlendMesh[i];

		if (!Mesh.m_SceneMeshName.IsEmpty())
		{
			const char* pMeshName = StrChr(*Mesh.m_SceneMeshName, ':');
			if (!pMeshName)
			{
				Warning(WARNING_LevelDesign, TString("IMaterialBlendControl %s is trying to use a mesh that is named incorrectly. Mesh name: \"%s\".", *m_instanceName.ToString(), *Mesh.m_SceneMeshName));
				continue;
			}

			int SectorNameLength = pMeshName - *Mesh.m_SceneMeshName;
			ASSERT(SectorNameLength < SECTOR_NAME_LENGTH);
			StrNCpy(SectorName, *Mesh.m_SceneMeshName, SectorNameLength);
			SectorName[SectorNameLength] = 0;
			SectorString = TIDString(SectorName);

			for (unsigned int j = 0; j < pWorld->GetNumOfSectors(); ++j)
			{
				if (SectorString == TIDString(*dSectorNames[j]))
				{
					Mesh.m_SceneMeshNameId = TIDString(pMeshName + 1);
					Mesh.m_SectorIndex = j;
					break;
				}
			}
		}
	}
}




void IMaterialBlendControl::FindMeshes() // FUNCTION: SHH 0x102ab000 // FUNCTION: SHH360 0x8238d490
{
	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		TMaterialBlendMesh& Mesh = m_dMaterialBlendMesh[i];
		if (Mesh.m_pMesh && Mesh.m_pMesh->m_pMesh)
		{
			TResource<TRndModel>& pRndModel = Mesh.m_pMesh->m_pMesh->m_pModel;
			if (pRndModel.IsPtrValid() && pRndModel->GetNumMeshes() != 0)
			{
				if (!Mesh.m_dSubMeshList.IsEmpty())
				{
					int ReserveAmount = Mesh.m_dSubMeshList.Length();
					if (!Mesh.m_SceneMeshNameId.IsEmpty())
						++ReserveAmount;

					Mesh.m_dSubMesh.SetLength(ReserveAmount, 0);
					for (int x = 0, CountX = Mesh.m_dSubMesh.Length(); x < CountX; ++x)
						Mesh.m_dSubMesh[x] = 0;
				}

				for (int x = 0, CountX = Mesh.m_dSubMeshList.Length(); x < CountX; ++x)
				{
					TString& MeshString = Mesh.m_dSubMeshList[x];
					for (int j = 0, CountJ = pRndModel->GetNumMeshes(); j < CountJ; ++j)
					{
						TRndMeshStatic* pMesh = pRndModel->GetMesh(j);
						if (StrICmp(pMesh->GetName(), *MeshString) == 0)
						{
							Mesh.m_dSubMesh[x] = pMesh;
							break;
						}
					}
				}
			}
		}

		if (!Mesh.m_SceneMeshNameId.IsEmpty() && Mesh.m_SectorIndex != -1)
		{
			TResource<TRndWorld>& World = TRndWorld::GetWorld();
			if (World.IsPtrValid())
			{
				TRndWorld* pWorld = &(*World);
				TResource<TRndSector> Sector = pWorld->GetSector(Mesh.m_SectorIndex, false);
				if (Sector.IsPtrValid())
				{
					TRndSector* pSector = Sector.GetPtr();
					for (int j = 0, CountJ = pSector->GetModelCount(); j < CountJ; ++j)
					{
						TResource<TRndModel>& Model = pSector->GetModel(j);
						if (!Model.IsPtrValid())
							continue;

						TRndModel* pModel = &(*Model);
						unsigned short MeshIndex;
						if (!pModel->GetMesh(Mesh.m_SceneMeshNameId, MeshIndex))
							continue;

						if (Mesh.m_dSubMesh.IsEmpty())
						{
							Mesh.m_dSubMesh.SetLength(1, 0);
							Mesh.m_dSubMesh[0] = 0;
						}

						Mesh.m_dSubMesh[Mesh.m_dSubMesh.Length() - 1] = pModel->GetMesh(MeshIndex);
						break;
					}
				}
			}
		}
	}
}




















void IMaterialBlendControl::ForgetMeshes() // FUNCTION: SHH 0x102ab540 // FUNCTION: SHH360 0x8238c5e0
{
	for (int i = 0, nMeshes = m_dMaterialBlendMesh.Length(); i < nMeshes; ++i)
	{
		TMaterialBlendMesh& mesh = m_dMaterialBlendMesh[i];

		mesh.m_dSubMesh.Clear();
	}
}





void IMaterialBlendControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102ab5a0 // FUNCTION: SHH360 0x8238c6a8
{
	TScopeTimer st_IMaterialBlendControl_Tick(__FILE__, __LINE__, "IMaterialBlendControl_Tick");

	bool IsFinished = true;

	TResource<TRndWorld>& World = TRndWorld::GetWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &(*World);

	for (int i = 0, Count = m_dMaterialBlendMesh.Length(); i < Count; ++i)
	{
		TMaterialBlendMesh& Mesh = m_dMaterialBlendMesh[i];

		if (!Mesh.m_IsBlending)
			continue;

		if (Mesh.m_pMesh && Mesh.m_pMesh->m_pMesh && Mesh.m_pMesh->m_pMesh->m_pModel.CanBeStreamed() && !Mesh.m_pMesh->m_pMesh->m_pModel.IsResourceValid())
		{
			Mesh.m_IsBlending = false;
			continue;
		}

		if (!Mesh.m_pMesh && Mesh.m_dSubMesh.IsEmpty())
		{
			Mesh.m_IsBlending = false;
			continue;
		}

		if (!Mesh.m_SceneMeshName.IsEmpty())
		{
			if (Mesh.m_SectorIndex == -1)
			{
				Mesh.m_IsBlending = false;
				continue;
			}

			TResource<TRndSector> Sector = pWorld->GetSector(Mesh.m_SectorIndex, false);
			if (Mesh.m_SceneMeshNameId.IsEmpty() || !Sector.IsPtrValid())
			{
				Mesh.m_IsBlending = false;
				continue;
			}
		}

		if (Mesh.m_IsBlending)
		{
			if (!Mesh.m_BlendingReversed)
			{
				Mesh.m_Timer += params.elapsed;
				if (Mesh.m_Timer >= Mesh.m_BlendTime)
				{
					if (!Mesh.m_SentTrigger && Mesh.m_pTriggerWhenDone)
					{
						Mesh.m_SentTrigger = true;
						SendTrigger(Mesh.m_pTriggerWhenDone, false);
					}
					if (!Mesh.m_HoldOnLastFrame)
						Mesh.m_IsBlending = false;
				}
			}
			else
			{
				Mesh.m_Timer -= params.elapsed;
				if (Mesh.m_Timer <= 0.0f)
				{
					if (!Mesh.m_SentTrigger && Mesh.m_pTriggerWhenReversed)
					{
						Mesh.m_SentTrigger = true;
						SendTrigger(Mesh.m_pTriggerWhenReversed, false);
					}
					Mesh.m_IsBlending = false;
				}
			}

			Mesh.m_Timer = MClamp(Mesh.m_Timer, 0.0f, Mesh.m_BlendTime);
		}

		float Scale = Mesh.m_Timer / Mesh.m_BlendTime;

		if (!Mesh.m_dSubMesh.IsEmpty())
		{
			for (int x = 0, CountX = Mesh.m_dSubMesh.Length(); x < CountX; ++x)
			{
				TRndRenderable* pRnd = Mesh.m_dSubMesh[x];
				if (!pRnd)
					continue;

				pRnd->VisualHint_Lerp(Scale, TResource<TRndMaterial>::Null);
			}
		}
		else
		{
			if (!Mesh.m_pMesh || !Mesh.m_pMesh->m_pMesh)
				continue;

			TResource<TRndModel>& pModel = Mesh.m_pMesh->m_pMesh->m_pModel;
			if (!pModel.IsResourceValid())
				continue;

			pModel->VisualHint_Lerp(Scale, TResource<TRndMaterial>::Null);
		}

		IsFinished = false;
	}

	if (IsFinished)
	{
		SetManagerFlags(managerFlags & ~8);
		ForgetMeshes();
	}
}





















void IMaterialBlendControl::Trigger() // FUNCTION: SHH 0x102abc20 // FUNCTION: SHH360 0x8238db88
{
	FindMeshes();
	StartBlend();
}





void IMaterialBlendControl::UnTrigger() // FUNCTION: SHH 0x102abc40 // FUNCTION: SHH360 0x8238dbc0
{
	FindMeshes();
	ReverseBlend();
}





void IMaterialBlendControl::StartBlend() // FUNCTION: SHH 0x102abc60 // FUNCTION: SHH360 0x8238bfd0
{
	SetManagerFlags(managerFlags | 8);

	for (int i = 0, nMeshes = m_dMaterialBlendMesh.Length(); i < nMeshes; ++i)
	{
		TMaterialBlendMesh& mesh = m_dMaterialBlendMesh[i];

		if ((!mesh.m_pMesh || !mesh.m_pMesh->Mesh() || !mesh.m_pMesh->Mesh()->m_pModel.IsPtrValid()) && mesh.m_dSubMesh.IsEmpty())
			continue;

		mesh.m_IsBlending = true;
		mesh.m_SentTrigger = false;
		mesh.m_BlendingReversed = false;
	}
}





void IMaterialBlendControl::ReverseBlend() // FUNCTION: SHH 0x102abda0 // FUNCTION: SHH360 0x8238c130
{
	SetManagerFlags(managerFlags | 8);

	for (int i = 0, nMeshes = m_dMaterialBlendMesh.Length(); i < nMeshes; ++i)
	{
		TMaterialBlendMesh& mesh = m_dMaterialBlendMesh[i];

		if ((!mesh.m_pMesh || !mesh.m_pMesh->Mesh() || !mesh.m_pMesh->Mesh()->m_pModel.IsPtrValid()) && mesh.m_dSubMesh.IsEmpty())
			continue;

		mesh.m_IsBlending = true;
		mesh.m_SentTrigger = false;
		mesh.m_BlendingReversed = true;
	}
}





















TMaterialBlendMesh::TMaterialBlendMesh() // FUNCTION: SHH 0x102abee0 // FUNCTION: SHH360 0x8238e160
	: m_Timer(0.0f), m_BlendTime(1.0f), m_SectorIndex(-1), m_pMesh(0), m_pTriggerWhenDone(0), m_pTriggerWhenReversed(0),
	  m_SentTrigger(false), m_IsBlending(false), m_BlendingReversed(false), m_HoldOnLastFrame(false)
{
	if (TGO::RunningEditor())
		m_dMeshNameList.Add("None");
}






void TMaterialBlendMesh::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102ac040 // FUNCTION: SHH360 0x8238e288
{
	TProperty* pProp = 0;

	pProp = pScriptDef->Prop_AddInstPtr("Mesh", m_pMesh, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Mesh to use for material blending.");

	pProp = pScriptDef->Prop_AddComp("Scene Mesh", m_SceneMeshName, 0, esctModel);
	pProp->SetHelpText("The names of the meshes in the scene file.");

	pProp = pScriptDef->Prop_AddFlt("Blend Time", m_BlendTime, 0, -1e38f, 1e38f);
	pProp->SetHelpText("Time to blend between materials.");

	pProp = pScriptDef->Prop_AddBool("Hold on last frame", m_HoldOnLastFrame, 0);
	pProp->SetHelpText("When the material blend is done the target material will render.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger when done", m_pTriggerWhenDone, 0);
	pProp->SetHelpText("Trigger this object when the blend is done blending forward.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger when reversed", m_pTriggerWhenReversed, 0);
	pProp->SetHelpText("Trigger this object when the blend is done blending reverse.");

	if (TGO::RunningEditor())
	{
		pProp = pScriptDef->Prop_AddDataDrpStrList("Mesh Names", m_dSubMeshList, 256, 0, m_dMeshNameList);
	}
	else
	{
		pScriptDef->Prop_AddStrList("Mesh Names", m_dSubMeshList, 256, 0);
	}
}


// FUNCTION: SHH 0x102acca0 ??1?$IInstancePtr@UIMesh@@@@QAE@XZ
// FUNCTION: SHH 0x102accb0 ??0?$TArray@PAUTRndRenderable@@@@QAE@XZ // FUNCTION: SHH360 0x8238b680
// FUNCTION: SHH 0x102acd30 ??1?$TArray@PAUTRndRenderable@@@@UAE@XZ // FUNCTION: SHH360 0x8238c290
// FUNCTION: SHH 0x102ace20 ?Clear@?$TArray@PAUTRndRenderable@@@@QAEXXZ // FUNCTION: SHH360 0x8238c308
// FUNCTION: SHH 0x102acea0 ?OnHeapSwitch@?$TArray@PAUTRndRenderable@@@@UAEXXZ // FUNCTION: SHH360 0x8238b6d8
// FUNCTION: SHH 0x102acee0 ?OnHeapReset@?$TArray@PAUTRndRenderable@@@@UAEXXZ // FUNCTION: SHH360 0x8238c350
// FUNCTION: SHH 0x102acfa0 ?SetLength@?$TArray@PAUTRndRenderable@@@@QAEXHABQAUTRndRenderable@@@Z // FUNCTION: SHH360 0x8238cdf8
// FUNCTION: SHH 0x102ad0a0 ??0?$TArray@UTMaterialBlendMesh@@@@QAE@XZ // FUNCTION: SHH360 0x8238b700
// FUNCTION: SHH 0x102ad120 ??1?$TArray@UTMaterialBlendMesh@@@@UAE@XZ // FUNCTION: SHH360 0x8238e3d8
// FUNCTION: SHH 0x102ad220 ?OnHeapSwitch@?$TArray@UTMaterialBlendMesh@@@@UAEXXZ // FUNCTION: SHH360 0x8238b758
// FUNCTION: SHH 0x102ad260 ?OnHeapReset@?$TArray@UTMaterialBlendMesh@@@@UAEXXZ // FUNCTION: SHH360 0x8238e478
// FUNCTION: SHH 0x102ad330 ??_E?$TArray@PAUTRndRenderable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8238c3b8
// FUNCTION: SHH 0x102ad370 ??_G?$TArray@UTMaterialBlendMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8238e508
// FUNCTION: SHH 0x102ad3b0 ?At@?$TArray@PAUTRndRenderable@@@@QAEAAPAUTRndRenderable@@H@Z // FUNCTION: SHH360 0x8238b7a0
// FUNCTION: SHH 0x102ad4a0 ?Erase@?$TArray@PAUTRndRenderable@@@@QAEXPAPAUTRndRenderable@@0@Z // FUNCTION: SHH360 0x8238c408
// FUNCTION: SHH 0x102ad580 ?Expand@?$TArray@PAUTRndRenderable@@@@AAEXH@Z // FUNCTION: SHH360 0x8238cb68
// FUNCTION: SHH 0x102ad620 ?At@?$TArray@UTMaterialBlendMesh@@@@QAEAAUTMaterialBlendMesh@@H@Z // FUNCTION: SHH360 0x8238b848
// FUNCTION: SHH 0x102ad720 ??$Destroy@PAUTMaterialBlendMesh@@@opt@@YAXPAUTMaterialBlendMesh@@0@Z // FUNCTION: SHH360 0x8238dbf8
// FUNCTION: SHH 0x102ae970 ?SetAllocLength@?$TArray@PAUTRndRenderable@@@@QAEXH@Z // FUNCTION: SHH360 0x8238c4b0
// FUNCTION: SHH 0x102aeee0 ?Remove@?$TArray@UTMaterialBlendMesh@@@@QAE_NH@Z // FUNCTION: SHH360 0x8238ecb8
// FUNCTION: SHH 0x102af180 ??0?$TArray@PAUTRndRenderable@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8238e0f0
// FUNCTION: SHH 0x102af250 ?Reset@?$TArray@PAUTRndRenderable@@@@QAEXXZ // FUNCTION: SHH360 0x8238bb30
// FUNCTION: SHH 0x102af390 ?Add@?$TArray@PAUTRndRenderable@@@@QAEHABQAUTRndRenderable@@@Z // FUNCTION: SHH360 0x8238ccd8
// FUNCTION: SHH 0x102af4f0 ?Allocate@?$TArray@PAUTRndRenderable@@@@CAPAPAUTRndRenderable@@H@Z // FUNCTION: SHH360 0x8238b9b0
// FUNCTION: SHH 0x102af540 ?Erase@?$TArray@UTMaterialBlendMesh@@@@QAEXPAUTMaterialBlendMesh@@0@Z // FUNCTION: SHH360 0x8238eb28
// FUNCTION: SHH 0x102af640 ?Expand@?$TArray@UTMaterialBlendMesh@@@@AAEXH@Z // FUNCTION: SHH360 0x8238f0c0
// FUNCTION: SHH 0x102af760 ?MoveToNewBuffer@?$TArray@PAUTRndRenderable@@@@AAEXXZ // FUNCTION: SHH360 0x8238bbe0
// FUNCTION: SHH 0x102af810 ??$Add@PBQAUTRndRenderable@@@?$TArray@PAUTRndRenderable@@@@QAEXPBQAUTRndRenderable@@0@Z // FUNCTION: SHH360 0x8238cdb8
// FUNCTION: SHH 0x102af850 ?SetAllocLength@?$TArray@UTMaterialBlendMesh@@@@QAEXH@Z // FUNCTION: SHH360 0x8238efa8
// FUNCTION: SHH 0x102afa10 ?Allocate@?$TArray@UTMaterialBlendMesh@@@@CAPAUTMaterialBlendMesh@@H@Z // FUNCTION: SHH360 0x8238ba30
// FUNCTION: SHH 0x102afc00 ?CreateInstance@?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8238b558
// FUNCTION: SHH 0x102afd80 ?GetTypeInfo@?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8238ba90
// FUNCTION: SHH 0x102afdb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMaterialBlendControl@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8238e7a8

template IInstancePtr<IMesh>::~IInstancePtr();
template TArray<TRndRenderable*>::TArray();
template TArray<TRndRenderable*>::~TArray();
template void TArray<TRndRenderable*>::Clear();
template void TArray<TRndRenderable*>::OnHeapSwitch();
template void TArray<TRndRenderable*>::OnHeapReset();
template void TArray<TRndRenderable*>::SetLength(int, TRndRenderable* const&);
template TArray<TMaterialBlendMesh>::TArray();
template TArray<TMaterialBlendMesh>::~TArray();
template void TArray<TMaterialBlendMesh>::OnHeapSwitch();
template void TArray<TMaterialBlendMesh>::OnHeapReset();
template TRndRenderable*& TArray<TRndRenderable*>::At(int);
template void TArray<TRndRenderable*>::Erase(TRndRenderable**, TRndRenderable**);
template void TArray<TRndRenderable*>::Expand(int);
template TMaterialBlendMesh& TArray<TMaterialBlendMesh>::At(int);
template void opt::Destroy<TMaterialBlendMesh*>(TMaterialBlendMesh*, TMaterialBlendMesh*);
template void TArray<TRndRenderable*>::SetAllocLength(int);
template bool TArray<TMaterialBlendMesh>::Remove(int);
template TArray<TRndRenderable*>::TArray(TArray<TRndRenderable*> const&);
template void TArray<TRndRenderable*>::Reset();
template int TArray<TRndRenderable*>::Add(TRndRenderable* const&);
template TRndRenderable** TArray<TRndRenderable*>::Allocate(int);
template void TArray<TMaterialBlendMesh>::Erase(TMaterialBlendMesh*, TMaterialBlendMesh*);
template void TArray<TMaterialBlendMesh>::Expand(int);
template void TArray<TRndRenderable*>::MoveToNewBuffer();
template void TArray<TRndRenderable*>::Add<TRndRenderable* const*>(TRndRenderable* const*, TRndRenderable* const*);
template void TArray<TMaterialBlendMesh>::SetAllocLength(int);
template TMaterialBlendMesh* TArray<TMaterialBlendMesh>::Allocate(int);
template IInstance* TScriptDefTemplate<IMaterialBlendControl>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IMaterialBlendControl>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IMaterialBlendControl>::CreateDefaultInstance();
// FUNCTION: SHH 0x102af300 ?Add@?$TArray@PAUTRndRenderable@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8238d428
template void TArray<TRndRenderable*>::Add(TArray<TRndRenderable*> const&);
// FUNCTION: SHH 0x102ae890 ??4?$TArray@PAUTRndRenderable@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8238e060
template TArray<TRndRenderable*>& TArray<TRndRenderable*>::operator=(TArray<TRndRenderable*> const&);

// FUNCTION: SHH 0x102adaa0 ??1?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAE@XZ // FUNCTION: SHH360 0x8238dc28
template TProperty_GroupList<TMaterialBlendMesh>::~TProperty_GroupList();
// FUNCTION: SHH 0x102adb70 ?GetTypeInfo@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8238de68
template TTypeInfoPrim TProperty_GroupList<TMaterialBlendMesh>::GetTypeInfo()const ;
// FUNCTION: SHH 0x102adba0 ?IsTypeOf@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8238dea0
template bool TProperty_GroupList<TMaterialBlendMesh>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102adc20 ?GetParentTypeInfo@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8238de30
template TTypeInfoPrim TProperty_GroupList<TMaterialBlendMesh>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102adc50 ?GetTypeName@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAEPBDXZ // FUNCTION: SHH360 0x8238dcc0
template char const* TProperty_GroupList<TMaterialBlendMesh>::GetTypeName();
// FUNCTION: SHH 0x102adc70 ?NewProperty@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x8238df30
template TProperty* TProperty_GroupList<TMaterialBlendMesh>::NewProperty()const ;
// FUNCTION: SHH 0x102add50 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x8238dcd0
template void* TProperty_GroupList<TMaterialBlendMesh>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102add80 ?GetValue@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UBEPAUTMaterialBlendMesh@@QAXF@Z // FUNCTION: SHH360 0x8238dce0
template TMaterialBlendMesh* TProperty_GroupList<TMaterialBlendMesh>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102ade20 ?SetValue@?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAEXPAXABQAUTMaterialBlendMesh@@F@Z // FUNCTION: SHH360 0x8238ec10
template void TProperty_GroupList<TMaterialBlendMesh>::SetValue(void*, TMaterialBlendMesh* const&, short);
// FUNCTION: SHH 0x102adf50 ?SerializeList@?$TProperty_GroupList@UTMaterialBlendMesh@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x8238f500
template void TProperty_GroupList<TMaterialBlendMesh>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x102ae0b0 ?SerializeItem@?$TProperty_GroupList@UTMaterialBlendMesh@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8238dd78
template void TProperty_GroupList<TMaterialBlendMesh>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102ae110 ?ConstrainItem@?$TProperty_GroupList@UTMaterialBlendMesh@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x8238dde8
template void TProperty_GroupList<TMaterialBlendMesh>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102ae150 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x8238e558
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::NewProperty()const ;
// FUNCTION: SHH 0x102ae200 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x8238f618
template int TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x102ae2f0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x8238ee38
template void TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102ae330 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x8238cf38
template int TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102ae370 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x8238cf68
template void TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x102ae3d0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8238cfc8
template void TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102ae450 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x8238d000
template void TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::Constrain(void*, short);
// FUNCTION: SHH 0x102ae500 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMaterialBlendMesh@@@@QAX@Z // FUNCTION: SHH360 0x8238d0a0
template TArray<TMaterialBlendMesh>& TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102ae560 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMaterialBlendMesh@@QAXF@Z // FUNCTION: SHH360 0x8238d120
template TMaterialBlendMesh& TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102ae620 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x8238d248
template bool TPropertyTemplateBase<TProperty_GroupList<TMaterialBlendMesh>, TMaterialBlendMesh, TProperty_GroupInterface, TMaterialBlendMesh*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102aef50 ??$rtti_cast@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@@@YAPAU?$TProperty_GroupList@UTMaterialBlendMesh@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8238d1d8
template TProperty_GroupList<TMaterialBlendMesh>* rtti_cast<TProperty_GroupList<TMaterialBlendMesh> >(TRTTI*);

// FUNCTION: SHH 0x102aeb20 ?SetLength@?$TArray@UTMaterialBlendMesh@@@@QAEXHABUTMaterialBlendMesh@@@Z // FUNCTION: SHH360 0x8238f168
template void TArray<TMaterialBlendMesh>::SetLength(int, TMaterialBlendMesh const&);
// FUNCTION: SHH 0x102aec70 ?Add@?$TArray@UTMaterialBlendMesh@@@@QAEHABUTMaterialBlendMesh@@@Z // FUNCTION: SHH360 0x8238f210
template int TArray<TMaterialBlendMesh>::Add(TMaterialBlendMesh const&);
// FUNCTION: SHH 0x102af6e0 ?MoveToNewBuffer@?$TArray@UTMaterialBlendMesh@@@@AAEXXZ // FUNCTION: SHH360 0x8238ef18
template void TArray<TMaterialBlendMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x102aca90 ??_GIMaterialBlendControl@@UAEPAXI@Z // Generated by the blend control lifetime path and pending compile verification. // FUNCTION: SHH360 0x8238e8a0
// FUNCTION: SHH 0x102ad780 ??$Prop_AddGrpList__@UTMaterialBlendMesh@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMaterialBlendMesh@@@@FG0H@Z // FUNCTION: SHH360 0x8238f300
// FUNCTION: SHH 0x102adac0 ??1TMaterialBlendMesh@@QAE@XZ // Generated by the array element lifetime path and pending compile verification. // FUNCTION: SHH360 0x8238cc10
// FUNCTION: SHH 0x102ae6a0 ??_G?$TProperty_GroupList@UTMaterialBlendMesh@@@@UAEPAXI@Z // Generated by the group list property lifetime path and pending compile verification. // FUNCTION: SHH360 0x8238dfa0
// FUNCTION: SHH 0x102ae6e0 ??4TMaterialBlendMesh@@QAEAAU0@ABU0@@Z // Generated by the array element assignment path and pending compile verification. // FUNCTION: SHH360 0x8238e910
// FUNCTION: SHH 0x102aefc0 ??0TMaterialBlendMesh@@QAE@ABU0@@Z // Generated by the array element copy path and pending compile verification. // FUNCTION: SHH360 0x8238e9d8
// FUNCTION: SHH 0x102aff50 ??_G?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAEPAXI@Z // Generated by the script definition lifetime path and pending compile verification. // FUNCTION: SHH360 0x8238b630

// FUNCTION: SHH 0x102afa60 ??$UninitializedCopy@PAUTMaterialBlendMesh@@PAU1@@opt@@YAXPAUTMaterialBlendMesh@@00@Z // FUNCTION: SHH360 0x8238ee98
template void opt::UninitializedCopy(TMaterialBlendMesh*, TMaterialBlendMesh*, TMaterialBlendMesh*);
// FUNCTION: SHH 0x102afb30 ??$MoveOpt@PAUTMaterialBlendMesh@@PAU1@@detail@opt@@YAXPAUTMaterialBlendMesh@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8238ed68
template void opt::detail::MoveOpt(TMaterialBlendMesh*, TMaterialBlendMesh*, TMaterialBlendMesh*, opt::detail::IsPODTag<false>);

// FUNCTION: SHH 0x102ae850 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x8238d2f8
// FUNCTION: SHH 0x102acc70 ??_GTRndVisualHint_Lerp@@UAEPAXI@Z // FUNCTION: SHH360 0x8238b3c0

// FUNCTION: SHH360 0x8238b2a0 ??0TRndVisualHint_Lerp@@QAA@M@Z
// FUNCTION: SHH360 0x8238b2d0 ??0TRndVisualHint_Lerp@@QAA@PAU0@@Z
// FUNCTION: SHH360 0x8238b310 ??1TRndVisualHint_Lerp@@UAA@XZ
// FUNCTION: SHH360 0x8238b320 ??2TRndVisualHint_Lerp@@SAPAXI@Z
// FUNCTION: SHH360 0x8238b328 ??3TRndVisualHint_Lerp@@SAXPAX@Z
// FUNCTION: SHH360 0x8238b470 ?GetName@TRndMesh@@QBAPBDXZ
// FUNCTION: SHH360 0x8238b478 ??1?$TScriptDefTemplate@UIMaterialBlendControl@@@@UAA@XZ
// FUNCTION: SHH360 0x8238b500 ??0?$TScriptDefTemplate@UIMaterialBlendControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x8238b548 ?GetRTTIName@IMaterialBlendControl@@SAPBDXZ
// FUNCTION: SHH360 0x8238b6f8 ?Length@?$TArray@PAUTRndRenderable@@@@QBAHXZ
// FUNCTION: SHH360 0x8238b778 ?Length@?$TArray@UTMaterialBlendMesh@@@@QBAHXZ
// FUNCTION: SHH360 0x8238b780 ?Begin@?$TArray@PAUTRndRenderable@@@@QAAPAPAUTRndRenderable@@XZ
// FUNCTION: SHH360 0x8238b788 ?End@?$TArray@PAUTRndRenderable@@@@QAAPAPAUTRndRenderable@@XZ
// FUNCTION: SHH360 0x8238b828 ?Begin@?$TArray@UTMaterialBlendMesh@@@@QAAPAUTMaterialBlendMesh@@XZ
// FUNCTION: SHH360 0x8238b830 ?End@?$TArray@UTMaterialBlendMesh@@@@QAAPAUTMaterialBlendMesh@@XZ
// FUNCTION: SHH360 0x8238b8d0 ??4?$IInstancePtr@UIMesh@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8238b8e0 ??$DestroyOpt@PAPAUTRndRenderable@@@detail@opt@@YAXPAPAUTRndRenderable@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8238b970 ?IsPtrType@?$type_utils@UTMaterialBlendMesh@@@@SA_NXZ
// FUNCTION: SHH360 0x8238b978 ?IsInGlobalHeap@?$type_utils@UTMaterialBlendMesh@@@@SA_NABUTMaterialBlendMesh@@@Z
// FUNCTION: SHH360 0x8238b980 ??0?$IInstancePtr@UIMesh@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x8238b990 ?Begin@?$TArray@PAUTRndRenderable@@@@QBAPBQAUTRndRenderable@@XZ
// FUNCTION: SHH360 0x8238b998 ?End@?$TArray@PAUTRndRenderable@@@@QBAPBQAUTRndRenderable@@XZ
// FUNCTION: SHH360 0x8238b9d8 ?IsPtrType@?$type_utils@PAUTRndRenderable@@@@SA_NXZ
// FUNCTION: SHH360 0x8238b9e0 ?IsInGlobalHeap@?$type_utils@PAUTRndRenderable@@@@SA_NPBUTRndRenderable@@@Z
// FUNCTION: SHH360 0x8238b9e8 ??$UninitializedCopyOpt@PAPAUTRndRenderable@@PAPAU1@@detail@opt@@YAXPAPAUTRndRenderable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8238ba10 ??$MoveOpt@PAUTRndRenderable@@@detail@opt@@YAXPAPAUTRndRenderable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8238ba58 ?GetRTTI@IMaterialBlendControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8238baf8 ?IsEmpty@?$TArray@PAUTRndRenderable@@@@QBA_NXZ
// FUNCTION: SHH360 0x8238bb18 ??A?$TArray@PAUTRndRenderable@@@@QAAAAPAUTRndRenderable@@H@Z
// FUNCTION: SHH360 0x8238bb20 ??A?$TArray@UTMaterialBlendMesh@@@@QAAAAUTMaterialBlendMesh@@H@Z
// FUNCTION: SHH360 0x8238bb28 ??$Destroy@PAPAUTRndRenderable@@@opt@@YAXPAPAUTRndRenderable@@0@Z
// FUNCTION: SHH360 0x8238bb98 ??$UninitializedCopy@PAPAUTRndRenderable@@PAPAU1@@opt@@YAXPAPAUTRndRenderable@@00@Z
// FUNCTION: SHH360 0x8238bbc0 ??$Move@PAPAUTRndRenderable@@PAPAU1@@opt@@YAXPAPAUTRndRenderable@@00@Z
// FUNCTION: SHH360 0x8238c5c8 ?Reserve@?$TArray@PAUTRndRenderable@@@@QAAXH@Z
// FUNCTION: SHH360 0x8238cc60 ??_GTMaterialBlendMesh@@QAAPAXI@Z
// FUNCTION: SHH360 0x8238cea0 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x8238cef8 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMaterialBlendMesh@@@@UTMaterialBlendMesh@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x8238d110 ?GetRTTIName@?$TProperty_GroupList@UTMaterialBlendMesh@@@@SAPBDXZ
// FUNCTION: SHH360 0x8238d1a0 ?GetRTTI@?$TProperty_GroupList@UTMaterialBlendMesh@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8238d378 ??$DestroyOpt@PAUTMaterialBlendMesh@@@detail@opt@@YAXPAUTMaterialBlendMesh@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8238dc80 ??0?$TProperty_GroupList@UTMaterialBlendMesh@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x8238e020 ??0?$TProperty_GroupList@UTMaterialBlendMesh@@@@QAA@XZ
// FUNCTION: SHH360 0x8238ebf8 ??$placement_new@UTMaterialBlendMesh@@U1@@@YAPAUTMaterialBlendMesh@@PAXABU0@@Z
// FUNCTION: SHH360 0x8238ed18 ??$UninitializedCopyOpt@PAUTMaterialBlendMesh@@PAU1@@detail@opt@@YAXPAUTMaterialBlendMesh@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8238eee8 ??$Move@PAUTMaterialBlendMesh@@PAU1@@opt@@YAXPAUTMaterialBlendMesh@@00@Z
// FUNCTION: SHH360 0x8238f6b8 ??$Prop_AddGrpList_@UTMaterialBlendMesh@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTMaterialBlendMesh@@@@FG0H@Z
// FUNCTION: SHH360 0x8238b4e8 ?SlayEd_QueryDrawSpriteID@IMaterialBlendControl@@QAAPBDXZ

// FUNCTION: SHH360 0x8318dcb8 static ??__E__s_IMaterialBlendControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de0c0 static ??__F__s_IMaterialBlendControlScriptDef@@YAXXZ
