#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"
#include "XMLDataLoader.hpp"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "StdMathInclude.h"
#include "StdMathBound.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.hpp"
// Name inferred; matches the inline linear-interpolation helper in ILensGlow.cpp.
static inline float InterpValues(float a, float b, float t) { return a * (1.0f - t) + b * t; }
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
// flags: /D RND_EXTERNAL

// GLOBAL: SHH 0x11defd58
bool IInvestigationPuzzleController::m_bDrawDebug = false;































IInvestigationPuzzleController::~IInvestigationPuzzleController() // FUNCTION: SHH 0x10e9f760 // FUNCTION: SHH360 0x82b7c360
{
	delete m_pXMLData;
	m_pXMLData = 0;
}

void IInvestigationPuzzleController::Reset() // FUNCTION: SHH 0x10e9f8d0 // FUNCTION: SHH360 0x82b7c408
{
	m_dSelectedFPList.Clear();
}

void IInvestigationPuzzleController::SendActivateFPTriggers() // FUNCTION: SHH 0x10e9f8f0 // FUNCTION: SHH360 0x82b7b2b0
{

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		m_dSuccessActivateFPList.At(i)->Activate();
}

void IInvestigationPuzzleController::SendDeactivateFPTriggers() // FUNCTION: SHH 0x10e9f950 // FUNCTION: SHH360 0x82b7b368
{

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
	{
		m_dSuccessDeactivateFPList.At(i)->Deactivate();
	}



	for (int i = 0; i < m_dPuzzleFPList.Length(); ++i)
	{
		m_dPuzzleFPList.At(i)->Deactivate();
	}
}
void IInvestigationPuzzleController::SendSuccessTriggers() // FUNCTION: SHH 0x10e9fa10 // FUNCTION: SHH360 0x82b7b4a0
{

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		SendTrigger(m_dSuccessTriggerList.At(i).GetPtr(), false);
}

void IInvestigationPuzzleController::SendAllTriggers() // FUNCTION: SHH 0x10e9fa90 // FUNCTION: SHH360 0x82b7a550
{



	SendActivateFPTriggers();


	SendDeactivateFPTriggers();


	SendSuccessTriggers();
}

void IInvestigationPuzzleController::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e9fad0
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (TGO::RunningEngine())
		return;
#ifndef _XBOX
	if (m_pXMLData && m_puzzleXMLDirectory != m_puzzleXMLFile)
	{
		m_pXMLData->Clear();
		if (m_puzzleXMLDirectory == TString("gameinfo\\puzzles"))
		{
			m_puzzleXMLDirectory.Append('\\');
			m_puzzleXMLDirectory.Append(m_puzzleXMLFile);
			m_puzzleXMLFile = m_puzzleXMLDirectory;
		}
		TFileName fileName(m_puzzleXMLFile.Res_GetFile());
		if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && StdGetInterface()->base.pIF->pRes->QueryResourceExists(fileName.GetFullFilePath(), RESOURCETYPE_BINARY_XML))
			|| StdGetInterface()->base.pIF->pRes->QueryResourceExists(fileName.GetFullFilePath(), RESOURCETYPE_XML))
		{
			StdGetInterface()->base.pIF->pRes->BeginDebugLock();
			bool bLoaded = TXMLDataLoader::XML_Deserialize("Puzzle", *m_pXMLData, fileName, true);
			StdGetInterface()->base.pIF->pRes->EndDebugLock();
			if (!bLoaded || !m_pXMLData->ValidatePuzzleData())
				Warning(WARNING_Programming, TString("File %s doesn't contain a valid puzzle", m_puzzleXMLFile.GetBufPtr()));
			else
				m_pXMLData->CreateXMLAssets();
		}
		else
			Warning(WARNING_Programming, TString("File %s doesn't contain a valid puzzle", m_puzzleXMLFile.GetBufPtr()));
		m_puzzleXMLDirectory = m_puzzleXMLFile;
	}
#endif
	if (m_pXMLData)
	{
		m_pXMLData->GetFocusPointGrid().SetPuzzleScaleX(m_puzzleScaleX);
		m_pXMLData->GetFocusPointGrid().SetPuzzleScaleY(m_puzzleScaleY);
		m_pXMLData->SetShowArrow(m_bDrawArrow);
		m_pXMLData->SlayEdRender(dList, Mtx_GetWorld());
	}

	for (int i = 0; i < m_dPuzzleFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dPuzzleFPList[i].GetPtr(), g_colorBlack, true, 1.0f, false));

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dSuccessActivateFPList[i].GetPtr(), g_colorGreen, true, 1.0f, false));

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dSuccessDeactivateFPList[i].GetPtr(), g_colorRed, true, 1.0f, false));

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dSuccessTriggerList[i].GetPtr(), g_colorBlue, true, 1.0f, false));
}















#ifndef _XBOX
int IInvestigationPuzzleController::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x10ea09c0
{
	enum { SLAYED_UPDATE_DRAW_INFO = 2 };

	if (unk330)
	{
		unk330 = false;
		return IEntity::SlayEd_Tick(elapsed) | SLAYED_UPDATE_DRAW_INFO;
	}
	return IEntity::SlayEd_Tick(elapsed);
}
#endif
void IInvestigationPuzzleController::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x10ea0a10 // FUNCTION: SHH360 0x82b7a5b0
{

#ifndef _XBOX
	unk330 = unk331;
#endif
	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
	UpdateFPLocations(input);
}
void IInvestigationPuzzleController::SelectFocusPoint(IInstancePtr<IInvestigationFocusPoint> pFP) // FUNCTION: SHH 0x10ea0a60 // FUNCTION: SHH360 0x82b7d768
{
	if (pFP->IsPuzzle())
		m_dSelectedFPList.Add(pFP);

	if (m_dSelectedFPList.Length() >= m_nNumSelectForAction)
	{
		PerformSelectionAction();
		m_dSelectedFPList.Clear();
	}
}

void IInvestigationPuzzleController::PerformSelectionAction() // FUNCTION: SHH 0x10ea0b10 // FUNCTION: SHH360 0x82b7a600
{
}


void IInvestigationPuzzleController::DisplaySelection() // FUNCTION: SHH 0x10ea0b20 // FUNCTION: SHH360 0x82b7a608
{
}


bool IInvestigationPuzzleController::IsSolved() // FUNCTION: SHH 0x10ea0b30 // FUNCTION: SHH360 0x82b7a610
{
	if (m_bSolved)
		return true;

	bool bSolved = TestForSolution();
	return bSolved;
}


bool IInvestigationPuzzleController::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10ea0b70 // FUNCTION: SHH360 0x82b7b570
{
	if (m_pInvestigation->GetActiveFocusPoint())
	{
		m_pInvestigation->GetActiveFocusPoint()->GetState()->ProcessState(input, elapsed);
		return true;
	}
	else
	{
		return false;
	}
}

void IInvestigationPuzzleController::Prop_Serialize() // FUNCTION: SHH 0x10ea0c00 // FUNCTION: SHH360 0x82b7d808
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Investigation", m_pInvestigation, 6);
	GetClassScriptDef()->Prop_AddInstPtrList("Puzzle Focus Points", m_dPuzzleFPList, 255, 6);
	GetClassScriptDef()->Prop_AddInstPtrList("Focus Points to Activate on puzzle completion", m_dSuccessActivateFPList, 255, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Focus Points to Deactivate on puzzle completion", m_dSuccessDeactivateFPList, 255, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Objects to trigger on puzzle completion", m_dSuccessTriggerList, 255, 0);
	GetClassScriptDef()->Prop_AddBool("Disable On Success", m_bDisableOnSuccess, 0)->SetHelpText("Should this puzzle controller disables all its focus points when the puzzles is solved");
	if (m_pXMLData)
	{
		GetScriptDef()->Prop_AddRes("Puzzle File Name", "gameinfo\\puzzles", "gameinfo\\puzzles", ".xml", m_puzzleXMLFile, 0)->nSlayEdPropType = 3;
		GetScriptDef()->Prop_AddFlt("Puzzle Scale X", m_puzzleScaleX, 0, 0.001f, 1.0e38f)->nSlayEdPropType = 2;
		GetScriptDef()->Prop_AddFlt("Puzzle Scale Y", m_puzzleScaleY, 0, 0.001f, 1.0e38f)->nSlayEdPropType = 2;
		GetScriptDef()->Prop_AddBool("Draw Direction Arrow", m_bDrawArrow, 0)->nSlayEdPropType = 2;
	}
}



INSTANCE_IMPLEMENT(IInvestigationPuzzleController, IEntity) // FUNCTION: SHH 0x10ea0e80 // FUNCTION: SHH 0x10ea0e90 // FUNCTION: SHH 0x10ea0ea0 // FUNCTION: SHH 0x10ea0eb0 // FUNCTION: SHH 0x10ea0ec0 // FUNCTION: SHH360 0x82b7a640 // FUNCTION: SHH360 0x82b7a650 // FUNCTION: SHH360 0x82b7a660 // FUNCTION: SHH360 0x82b7a668 // FUNCTION: SHH360 0x82b7a678
void IInvestigationPuzzleController::SetFocusPoints(const TArray<IInstancePtr<IInvestigationFocusPoint> >& dPuzzleFPList) // FUNCTION: SHH 0x10ea0f00 // FUNCTION: SHH360 0x82b7da38
{
	m_dPuzzleFPList.Clear();
	for (int i = dPuzzleFPList.Length() - 1; i >= 0; --i)
	{
		if (dPuzzleFPList.At(i) && dPuzzleFPList.At(i)->IsPuzzle())
		{
			m_dPuzzleFPList.Add(dPuzzleFPList.At(i));
		}
	}
}

void IInvestigationPuzzleController::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ea0fb0 // FUNCTION: SHH360 0x82b7d090
{
	ProcessMeshMovement(params.elapsed);
	ProcessMeshFade(params.elapsed);


	if (m_bDrawDebug)
	{
		if (m_pXMLData)
		{
			m_pXMLData->DebugRender();
		}
		if (m_pDebugInfo)
		{
			m_pDebugInfo->DrawDebugInfo();
		}
	}


	if (m_bSolved && !m_bAlreadySolved)
	{
		m_bAlreadySolved = true;
		if (m_bDisableOnSuccess)
			for (int i = m_dPuzzleFPList.Length() - 1; i >= 0; --i)
			{
				m_dPuzzleFPList.At(i)->Deactivate();
			}

		End();
	}
}

void IInvestigationPuzzleController::PreCache() // FUNCTION: SHH 0x10ea10d0 // FUNCTION: SHH360 0x82b7a6a8
{
	if (TGO::RunningEditor())
		return;



	TFileName fileName(m_puzzleXMLFile);
	bool bPreCached = false;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_BINARY_XML, 0);
		bPreCached = true;
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);
		bPreCached = true;
	}

	m_bPuzzleValid = (m_pXMLData == 0);
	if (!m_bPuzzleValid && bPreCached)
	{
		LoadXML();
		if (m_pXMLData)
			PreCacheDataFromXML();
	}
}




void IInvestigationPuzzleController::LoadXML() // FUNCTION: SHH 0x10ea1230 // FUNCTION: SHH360 0x82b7e890
{
	TFileName fileName(m_puzzleXMLFile);
	if (!m_puzzleXMLFile.IsEmpty())
		m_bPuzzleValid = TXMLDataLoader::XML_Deserialize("Puzzle", *m_pXMLData, fileName, true);
}

bool IInvestigationPuzzleController::ValidateXML() // FUNCTION: SHH 0x10ea12f0 // FUNCTION: SHH360 0x82b7a7e0
{
	if (!m_pXMLData)
		return true;

	m_pXMLData->GetFocusPointGrid().SetPuzzleScaleX(m_puzzleScaleX);
	m_pXMLData->GetFocusPointGrid().SetPuzzleScaleY(m_puzzleScaleY);

	m_bPuzzleValid &= m_pXMLData->ValidatePuzzleData();

	return m_bPuzzleValid;
}

void IInvestigationPuzzleController::PreCacheDataFromXML() // FUNCTION: SHH 0x10ea13b0 // FUNCTION: SHH360 0x82b7a868
{
	m_pXMLData->PreCacheDataFromXML();
}

void IInvestigationPuzzleController::CreateXMLAssets() // FUNCTION: SHH 0x10ea13e0 // FUNCTION: SHH360 0x82b7a880
{
	m_pXMLData->CreateXMLAssets();
}

bool IInvestigationPuzzleController::Init() // FUNCTION: SHH 0x10ea1410 // FUNCTION: SHH360 0x82b7b5f8
{
	if (!m_bPuzzleValid)
		LoadXML();

	if (!ValidateXML())
		return false;



	if (!IObject::Init())
		return false;

	if (m_bTickAlways)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}

	if (m_pXMLData && m_bPuzzleValid)
	{
		CreateXMLAssets();





		m_bPuzzleValid = m_pXMLData->Init();



		if (GetInvestigationPtr() && m_bPuzzleValid)
		{
			m_bPuzzleValid &= m_pXMLData->CreateFocusPoints(GetInvestigationPtr());

			IObject* pParent = Hier_GetParent();
			if (pParent)
			{
				m_pXMLData->SetFocusPointParent(pParent);
				pParent->Hier_ReorderLast(this);
			}
		}
		else
		{
			m_bPuzzleValid = false;
		}
		if (!m_bPuzzleValid)
		{
			m_pXMLData->Clear();
			Warning(WARNING_Programming, TString("Invalid Puzzle tell Neal or Kurt"));
		}
	}

	return true;
}


void IInvestigationPuzzleController::Start() // FUNCTION: SHH 0x10ea16f0 // FUNCTION: SHH360 0x82b7a898
{
	if (!m_bTickAlways)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}
}



void IInvestigationPuzzleController::End() // FUNCTION: SHH 0x10ea1720 // FUNCTION: SHH360 0x82b7a8b8
{
	if (!m_bTickAlways)
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}


bool IInvestigationPuzzleController::IsThisControllerActive() // FUNCTION: SHH 0x10ea1750 // FUNCTION: SHH360 0x82b7afd0
{
	if (!IInvestigation::GetActiveInvestigation())
		return false;

	if (IInvestigation::GetActiveInvestigation()->GetPuzzleController() != this)
		return false;

	if (!IInvestigation::GetActiveInvestigation()->IsPuzzleActive())
		return false;

	return true;
}

bool IInvestigationPuzzleController::ProcessInterrupt() // FUNCTION: SHH 0x10ea17b0 // FUNCTION: SHH360 0x82b7a8d8
{
#ifndef _XBOX
	bool bPlayerDying = TGO::GetPlayer()->IsDeathInitiated(); // the original reads it and never uses it
#endif
	if (!m_bTickAlways)
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

	return true;
}

void IInvestigationPuzzleController::InitInLevel() // FUNCTION: SHH 0x10ea1800 // FUNCTION: SHH360 0x82b7b808
{
	IObject::InitInLevel();



	if (m_bSolved && !m_bAlreadySolved)
	{
		m_bAlreadySolved = true;
		if (m_bDisableOnSuccess)
		{
			for (int i = m_dPuzzleFPList.Length() - 1; i >= 0; --i)
				m_dPuzzleFPList.At(i)->Deactivate();
		}
		SendSuccessTriggers();
	}
}
void IInvestigationPuzzleController::MoveMesh(TGMMesh* pMesh, const TMatrix4& from, const TMatrix4& to, float moveTime) // FUNCTION: SHH 0x10ea18b0 // FUNCTION: SHH360 0x82b7dfd8
{
	TMeshMovementData newData;
#ifdef _XBOX
	ASSERT(pMesh);
#else
	ASSERT(pMesh);
#endif
	newData.m_meshMovementTimer = 0.0f;
	newData.m_meshMovementTime = moveTime;
	newData.m_pCurrentlyMovingMesh = pMesh;
	newData.m_meshFrom = from;
	newData.m_meshTo = to;
	m_dMeshMovementData.Add(newData);
}
void IInvestigationPuzzleController::ProcessMeshMovement(float elapsed) // FUNCTION: SHH 0x10ea1950 // FUNCTION: SHH360 0x82b7c450
{
	if (m_bMeshMovementPaused)
		return;


	for (int i = m_dMeshMovementData.Length() - 1; i >= 0; --i)
	{
		m_dMeshMovementData[i].m_meshMovementTimer += elapsed;

		float fraction = m_dMeshMovementData[i].m_meshMovementTimer / m_dMeshMovementData[i].m_meshMovementTime;
		fraction = MClamp(fraction, 0.0f, 1.0f);
		TMatrix4 newPosition;
		Matrix4Interpolate(newPosition, m_dMeshMovementData[i].m_meshFrom, m_dMeshMovementData[i].m_meshTo, fraction);
		m_dMeshMovementData[i].m_pCurrentlyMovingMesh->Update_Base(newPosition, elapsed, 1.0f, TVector::ZERO);

		if (fraction >= 1.0)
			m_dMeshMovementData.Remove(i);
	}
}

bool IInvestigationPuzzleController::MeshMoving(TGMMesh* pMesh) // FUNCTION: SHH 0x10ea1b80 // FUNCTION: SHH360 0x82b7b8a0
{
	for (int i = m_dMeshMovementData.Length() - 1; i >= 0; --i)
	{

		if (m_dMeshMovementData[i].m_pCurrentlyMovingMesh == pMesh)
			return true;
	}
	return false;
}
void IInvestigationPuzzleController::FadeMesh(TGMMesh* pMesh, bool bFadeOut, float fadeOutTime) // FUNCTION: SHH 0x10ea1be0 // FUNCTION: SHH360 0x82b7db88
{
	TMeshFadeData newData;
#ifdef _XBOX
	ASSERT(pMesh);
#else
	ASSERT(pMesh);
#endif
	newData.m_meshFadeOutTimer = 0.0f;
	newData.m_meshFadeOutTime = fadeOutTime;
	newData.m_pCurrentlyFadingOutMesh = pMesh;
	newData.m_bFadingOut = bFadeOut;
	m_dMeshFadeData.Add(newData);
}
void IInvestigationPuzzleController::ProcessMeshFade(float elapsed) // FUNCTION: SHH 0x10ea1c60 // FUNCTION: SHH360 0x82b7c5c8
{
	for (int i = m_dMeshFadeData.Length() - 1; i >= 0; --i)
	{
		if (m_dMeshFadeData[i].m_bFadingOut)
		{
			if (!m_bMeshFadeOutPaused)
				m_dMeshFadeData[i].m_meshFadeOutTimer += elapsed;
			float fLerp = m_dMeshFadeData[i].m_meshFadeOutTimer / m_dMeshFadeData[i].m_meshFadeOutTime;
			fLerp = MClamp(fLerp, 0.0f, 1.0f);
			if (m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel.IsResourceValid())
			{
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->VisualHint_Tint(InterpValues(1.0f, 0.0f, fLerp), TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
			}
			if (fLerp >= 1.0f)
			{
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->SetVisible(false);
				m_dMeshFadeData.Remove(i);
			}
		}
		else
		{
			if (m_dMeshFadeData[i].m_meshFadeOutTimer == 0.0f)
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->SetVisible(true);
			if (!m_bMeshFadeOutPaused)
				m_dMeshFadeData[i].m_meshFadeOutTimer += elapsed;
			float fLerp = m_dMeshFadeData[i].m_meshFadeOutTimer / m_dMeshFadeData[i].m_meshFadeOutTime;
			fLerp = MClamp(fLerp, 0.0f, 1.0f);
			if (m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel.IsResourceValid())
			{
				m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh->m_pModel->VisualHint_Tint(InterpValues(0.0f, 1.0f, fLerp), TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
			}
			if (fLerp >= 1.0f)
				m_dMeshFadeData.Remove(i);
		}
	}
}








bool IInvestigationPuzzleController::MeshFading(TGMMesh* pMesh) // FUNCTION: SHH 0x10ea22a0 // FUNCTION: SHH360 0x82b7b968
{
	// The original uses the movement list's length to scan the fade list.
	for (int i = m_dMeshMovementData.Length() - 1; i >= 0; --i)
	{

		if (m_dMeshFadeData[i].m_pCurrentlyFadingOutMesh == pMesh)
			return true;
	}

	return false;
}

void IInvestigationPuzzleController::SetInvestigationObject(IInstancePtr<IInvestigation> pInvestigation) // FUNCTION: SHH 0x10ea2300 // FUNCTION: SHH360 0x82b7b048
{
	m_pInvestigation = pInvestigation;
}
bool IInvestigationPuzzleController::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10ea2330 // FUNCTION: SHH360 0x82b7a918
{
	IObject::SerializePersistentData(aArchive);

	aArchive << m_bSolved;

	return aArchive.errorMessage == 0;
}

void IInvestigationPuzzleController::ConvertToScreenBounds(TBoundBox& bounds, TVector2& min, TVector2& max) // FUNCTION: SHH 0x10ea2370
{
	TVector2 p1;
	TGO::WorldToScreen(p1, TVector(bounds.m_vMin), false);
	TVector2 p2;
	TGO::WorldToScreen(p2, TVector(bounds.m_vMax), false);
	min.x = MathMin(p1.x, p2.x);
	min.y = MathMin(p1.y, p2.y);
	max.x = MathMax(p1.x, p2.x);
	max.y = MathMax(p1.y, p2.y);
}

void TXMLPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ea2540 // FUNCTION: SHH360 0x82b7e090
{
	f.XML_Element("puzzles:FocusPointGrid", m_focusPointGrid, 0, "id");
}

void TXMLPuzzleControllerData::Clear() // FUNCTION: SHH 0x10ea2580 // FUNCTION: SHH360 0x82b7a978
{
	m_focusPointGrid.Clear();
}

bool TXMLPuzzleControllerData::ValidatePuzzleData() // FUNCTION: SHH 0x10ea25a0 // FUNCTION: SHH360 0x82b7a980
{
	return m_focusPointGrid.ValidateXMLData();
}

void TXMLPuzzleControllerData::PreCacheDataFromXML() // FUNCTION: SHH 0x10ea25c0 // FUNCTION: SHH360 0x82b7a988
{
}

void TXMLPuzzleControllerData::CreateXMLAssets() // FUNCTION: SHH 0x10ea25d0 // FUNCTION: SHH360 0x82b7a990
{
	m_focusPointGrid.CreateXMLAssets();
}


void TXMLPuzzleControllerData::DebugRender() // FUNCTION: SHH 0x10ea25f0 // FUNCTION: SHH360 0x82b7a998
{
	m_focusPointGrid.DebugRender();
}

void TXMLPuzzleControllerData::SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat) // FUNCTION: SHH 0x10ea2610
{
	m_focusPointGrid.SlayEdRender(renderData, worldMat);
}









bool TXMLPuzzleControllerData::CreateFocusPoints(IInvestigation* pInvestigationObject) // FUNCTION: SHH 0x10ea2630 // STUB: SHH360 0x82b7a9a0
{
	ASSERT(pInvestigationObject);
	return m_focusPointGrid.CreateFocusPoints(m_eFocusPointType, pInvestigationObject);
}

void TXMLPuzzleControllerData::SetFocusPointParent(IObject* pParent) // FUNCTION: SHH 0x10ea2690 // FUNCTION: SHH360 0x82b7aa08
{
	m_focusPointGrid.SetFocusPointParent(pParent);
}

// FUNCTION: SHH 0x10ea4cf0 ?At@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QBEABU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z // FUNCTION: SHH360 0x82b7acc8
template const IInstancePtr<IInvestigationFocusPoint>& TArray<IInstancePtr<IInvestigationFocusPoint> >::At(int) const;

// FUNCTION: SHH 0x10ea3280 ?Add@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEHABUTMeshMovementData@IInvestigationPuzzleController@@@Z // FUNCTION: SHH360 0x82b7dbf8
template int TArray<IInvestigationPuzzleController::TMeshMovementData>::Add(const IInvestigationPuzzleController::TMeshMovementData&);
// FUNCTION: SHH 0x10ea34d0 ?Remove@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b7be38
template bool TArray<IInvestigationPuzzleController::TMeshMovementData>::Remove(int);
// FUNCTION: SHH 0x10ea3540 ?Add@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEHABUTMeshFadeData@IInvestigationPuzzleController@@@Z // FUNCTION: SHH360 0x82b7d180
template int TArray<IInvestigationPuzzleController::TMeshFadeData>::Add(const IInvestigationPuzzleController::TMeshFadeData&);
// FUNCTION: SHH 0x10ea36c0 ?Remove@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b7bea0
template bool TArray<IInvestigationPuzzleController::TMeshFadeData>::Remove(int);
// FUNCTION: SHH 0x10ea44f0 ??$Prop_AddInstPtr@UIInvestigation@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInvestigation@@@@G@Z // FUNCTION: SHH360 0x82b7d290
template TProperty* TScriptDef::Prop_AddInstPtr<IInvestigation>(const char*, IInstancePtr<IInvestigation>&, unsigned short);
// FUNCTION: SHH 0x10ea45b0 ??0TMeshMovementData@IInvestigationPuzzleController@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82b7b0a8
// FUNCTION: SHH 0x10ea4620 ?At@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEAAUTMeshMovementData@IInvestigationPuzzleController@@H@Z // FUNCTION: SHH360 0x82b7abb0
template IInvestigationPuzzleController::TMeshMovementData& TArray<IInvestigationPuzzleController::TMeshMovementData>::At(int);
// FUNCTION: SHH 0x10ea4720 ?Erase@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEXPAUTMeshMovementData@IInvestigationPuzzleController@@0@Z // FUNCTION: SHH360 0x82b7ba28
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::Erase(IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*);
// FUNCTION: SHH 0x10ea4840 ?Expand@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@AAEXH@Z // FUNCTION: SHH360 0x82b7d338
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::Expand(int);
// FUNCTION: SHH 0x10ea48e0 ?MoveToNewBuffer@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@AAEXXZ // FUNCTION: SHH360 0x82b7cc78
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ea4960 ?At@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEAAUTMeshFadeData@IInvestigationPuzzleController@@H@Z // FUNCTION: SHH360 0x82b7ac40
template IInvestigationPuzzleController::TMeshFadeData& TArray<IInvestigationPuzzleController::TMeshFadeData>::At(int);
// FUNCTION: SHH 0x10ea4a50 ?Erase@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEXPAUTMeshFadeData@IInvestigationPuzzleController@@0@Z // FUNCTION: SHH360 0x82b7bb00
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::Erase(IInvestigationPuzzleController::TMeshFadeData*, IInvestigationPuzzleController::TMeshFadeData*);
// FUNCTION: SHH 0x10ea4b60 ?Expand@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@AAEXH@Z // FUNCTION: SHH360 0x82b7cd18
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::Expand(int);
// FUNCTION: SHH 0x10ea4c00 ?MoveToNewBuffer@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@AAEXXZ // FUNCTION: SHH360 0x82b7bf00
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ea5850 ?SetAllocLength@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEXH@Z // Open. The retail template expansion differs in record copy, allocation or cleanup. // FUNCTION: SHH360 0x82b7cdc0
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::SetAllocLength(int);
// FUNCTION: SHH 0x10ea5a00 ?Allocate@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@CAPAUTMeshMovementData@IInvestigationPuzzleController@@H@Z // FUNCTION: SHH360 0x82b7aeb0
template IInvestigationPuzzleController::TMeshMovementData* TArray<IInvestigationPuzzleController::TMeshMovementData>::Allocate(int);
// FUNCTION: SHH 0x10ea5a50 ??$UninitializedCopy@PAUTMeshMovementData@IInvestigationPuzzleController@@PAU12@@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@00@Z // FUNCTION: SHH360 0x82b7bfb0
template void opt::UninitializedCopy<IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*>(IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*);
// FUNCTION: SHH 0x10ea5b20 ?SetAllocLength@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAEXH@Z // FUNCTION: SHH360 0x82b7c000
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::SetAllocLength(int);
// FUNCTION: SHH 0x10ea5d70 ?Allocate@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@CAPAUTMeshFadeData@IInvestigationPuzzleController@@H@Z // FUNCTION: SHH360 0x82b7aee0
template IInvestigationPuzzleController::TMeshFadeData* TArray<IInvestigationPuzzleController::TMeshFadeData>::Allocate(int);
// FUNCTION: SHH 0x10ea6240 ??$Move@PAUTMeshMovementData@IInvestigationPuzzleController@@PAU12@@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@00@Z // FUNCTION: SHH360 0x82b7c168
template void opt::Move<IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*>(IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*, IInvestigationPuzzleController::TMeshMovementData*);

// FUNCTION: SHH 0x10ea6520 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b7c278
template void TXMLPropertyTextStreamWriter::Serialize<TXMLPuzzleControllerData>(TXMLPropertyFormatter&, char const*, TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6860 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b7aa58
template IInstance* TScriptDefTemplate<IInvestigationPuzzleController>::CreateInstance();
// FUNCTION: SHH 0x10ea69e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b7b058
template TTypeInfoPrim TScriptDefTemplate<IInvestigationPuzzleController>::GetTypeInfo();
// FUNCTION: SHH 0x10ea6a10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@MAEPAUIInstance@@XZ // The emitted default factory reserves a different frame for the inline constructor. // FUNCTION: SHH360 0x82b7cb80
template IInstance* TScriptDefTemplate<IInvestigationPuzzleController>::CreateDefaultInstance();

// FUNCTION: SHH 0x10ea6bb0 ??_G?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b7ab30
// FUNCTION: SHH 0x10ea4de0 ??$Res_DeserializeBinary@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82b7dcc8
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLPuzzleControllerData>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10ea5320 ??$Res_DeserializeText@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82b7d3e0
template void* TXMLDataLoader::Res_DeserializeText<TXMLPuzzleControllerData>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10ea5dc0 ??$XML_DeserializeBinary@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b7d500
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6010 ??$XML_DeserializeText@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPuzzleControllerData@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82b7cf18
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10ea6140 ??$XML_SerializeBinary@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b7d688
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6310 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82b7cfe0
template void TXMLPropertyFormatter::Serialize<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TArchive&);
// FUNCTION: SHH 0x10ea6430 ??$XML_DeserializeText@UTXMLPuzzleControllerData@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLPuzzleControllerData@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82b7c1b8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10ea6680 ??$Deserialize@UTXMLPuzzleControllerData@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLPuzzleControllerData@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82b7bd08
template void TXMLPropertyFormatter::Deserialize<TXMLPuzzleControllerData>(char const*, TXMLPuzzleControllerData&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10ea3730 ??$XML_Deserialize@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SA_NPBDAAUTXMLPuzzleControllerData@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82b7e0b8
template bool TXMLDataLoader::XML_Deserialize<TXMLPuzzleControllerData>(const char*, TXMLPuzzleControllerData&, const TFileName&, bool);
// FUNCTION: SHH 0x10ea4f80 ??$XML_DeserializeDelegate@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SA_NPBDAAUTXMLPuzzleControllerData@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82b7ad50
template bool TXMLDataLoader::XML_DeserializeDelegate<TXMLPuzzleControllerData>(const char*, TXMLPuzzleControllerData&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10ea54e0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLPuzzleControllerData@@@TXMLDataLoader@@SAXAAUTXMLPuzzleControllerData@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82b7ddc8
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TXMLPuzzleControllerData>(TXMLPuzzleControllerData&, const TFileName&, unsigned int);

// FUNCTION: SHH360 0x82b7a540 ?SetPuzzleScaleX@TXMLFocusPointGrid@@QAAXM@Z
// FUNCTION: SHH360 0x82b7a548 ?SetPuzzleScaleY@TXMLFocusPointGrid@@QAAXM@Z
// FUNCTION: SHH360 0x82b7a638 ??1?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@UAA@XZ
// FUNCTION: SHH360 0x82b7a910 ??0TMeshMovementData@IInvestigationPuzzleController@@QAA@XZ
// FUNCTION: SHH360 0x82b7aa10 ??0?$TScriptDefTemplate@UIInvestigationPuzzleController@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b7ab80 ??4?$IInstancePtr@UIInvestigation@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b7ab90 ?IsPtrType@?$type_utils@UTMeshMovementData@IInvestigationPuzzleController@@@@SA_NXZ
// FUNCTION: SHH360 0x82b7ab98 ?IsInGlobalHeap@?$type_utils@UTMeshMovementData@IInvestigationPuzzleController@@@@SA_NABUTMeshMovementData@IInvestigationPuzzleController@@@Z
// FUNCTION: SHH360 0x82b7aba0 ?IsPtrType@?$type_utils@UTMeshFadeData@IInvestigationPuzzleController@@@@SA_NXZ
// FUNCTION: SHH360 0x82b7aba8 ?IsInGlobalHeap@?$type_utils@UTMeshFadeData@IInvestigationPuzzleController@@@@SA_NABUTMeshFadeData@IInvestigationPuzzleController@@@Z
// FUNCTION: SHH360 0x82b7af08 ??$placement_new@UTMeshFadeData@IInvestigationPuzzleController@@U12@@@YAPAUTMeshFadeData@IInvestigationPuzzleController@@PAXABU01@@Z
// FUNCTION: SHH360 0x82b7af40 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b7af58 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b7af70 ??$Serialize@UTXMLPuzzleControllerData@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82b7af88 ??$Deserialize@UTXMLPuzzleControllerData@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b7afa0 ??$Deserialize@UTXMLPuzzleControllerData@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b7afb8 ??$Deserialize@UTXMLPuzzleControllerData@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b7b090 ??A?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAAAAUTMeshMovementData@IInvestigationPuzzleController@@H@Z
// FUNCTION: SHH360 0x82b7b098 ??A?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAAAAUTMeshFadeData@IInvestigationPuzzleController@@H@Z
// FUNCTION: SHH360 0x82b7b198 ??$UninitializedCopyOpt@PAUTMeshFadeData@IInvestigationPuzzleController@@PAU12@@detail@opt@@YAXPAUTMeshFadeData@IInvestigationPuzzleController@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b7b1e0 ??$placement_new@UTMeshMovementData@IInvestigationPuzzleController@@U12@@@YAPAUTMeshMovementData@IInvestigationPuzzleController@@PAXABU01@@Z
// FUNCTION: SHH360 0x82b7b1f8 ??$MoveOpt@PAUTMeshFadeData@IInvestigationPuzzleController@@PAU12@@detail@opt@@YAXPAUTMeshFadeData@IInvestigationPuzzleController@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b7b240 ??$Deserialize@UTXMLPuzzleControllerData@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLPuzzleControllerData@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82b7bbc8 ??$UninitializedCopy@PAUTMeshFadeData@IInvestigationPuzzleController@@PAU12@@opt@@YAXPAUTMeshFadeData@IInvestigationPuzzleController@@00@Z
// FUNCTION: SHH360 0x82b7bc18 ??$UninitializedCopyOpt@PAUTMeshMovementData@IInvestigationPuzzleController@@PAU12@@detail@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b7bc68 ??$Move@PAUTMeshFadeData@IInvestigationPuzzleController@@PAU12@@opt@@YAXPAUTMeshFadeData@IInvestigationPuzzleController@@00@Z
// FUNCTION: SHH360 0x82b7bcb8 ??$MoveOpt@PAUTMeshMovementData@IInvestigationPuzzleController@@PAU12@@detail@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH360 0x83198530 static ??__E__s_IInvestigationPuzzleControllerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0aa8 static ??__F__s_IInvestigationPuzzleControllerScriptDef@@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x82b7b0a0 ??A?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QBAABU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
template IInstancePtr<IInvestigationFocusPoint> const& TArray<IInstancePtr<IInvestigationFocusPoint> >::operator[](int)const ;
#endif
