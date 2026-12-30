#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "StdRTTI.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include <limits.h>
#include "StdSimple.h"
INSTANCE_IMPLEMENT(IInvestigationPuzzle_BlockSlider, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e767d0 // FUNCTION: SHH 0x10e767e0 // FUNCTION: SHH 0x10e767f0 // FUNCTION: SHH 0x10e76800 // FUNCTION: SHH 0x10e76810 // FUNCTION: SHH360 0x82b5eb38 // FUNCTION: SHH360 0x82b5eb48 // FUNCTION: SHH360 0x82b5eb58 // FUNCTION: SHH360 0x82b5eb60 // FUNCTION: SHH360 0x82b5eb70
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
IInvestigationPuzzle_BlockSlider::~IInvestigationPuzzle_BlockSlider() // FUNCTION: SHH 0x10e76850 // FUNCTION: SHH360 0x82b5eba0
{
	delete m_pXMLData;
	m_pXMLData = 0;
	delete m_pDebugInfo;
	m_pDebugInfo = 0;
}
#include "SHV_Platform.h"
#include "SHV_UIScript.h"
#ifdef _XBOX
#include "SHV_SHELL_GameScript.h"
#endif
#include "StdMathBound.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
void IInvestigationPuzzle_BlockSlider::Prop_Serialize() // FUNCTION: SHH 0x10e76900 // FUNCTION: SHH360 0x82b5ec90
{
	Parent::Prop_Serialize();
}
















































































































































void IInvestigationPuzzle_BlockSlider::ActionStart() // FUNCTION: SHH 0x10e76da0 // FUNCTION: SHH360 0x82b622c8
{
	IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
	TXML2DGridLocation location(1, 1);
	if (!pFP)
	{
		IInvestigationFocusPoint* pDefaultFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(location)->GetFocusPoint();
		m_pInvestigation->SelectNewFocus(pDefaultFP);
		return;
	}
	TXML2DGridLocation currentFPlocation = pFP->GetState()->GetLocation();
	TArray<TXML2DGridLocation> dPieceLocations;
	TXMLBlockSliderPiece* pPiece = 0;
	TXML2DGridLocation adjacentlocation;
	int maxdepth;
	if (currentFPlocation.IsValidLocation())
	{
		pPiece = GetPuzzleControllerData()->GetPiece(currentFPlocation);
		adjacentlocation = pPiece->m_location;
		switch (m_LastInput)
		{
		case INPUT_RSTICK_LT:
			adjacentlocation.SetXCoord(adjacentlocation.x - 1);
			maxdepth = adjacentlocation.x + 1;
			break;
		case INPUT_RSTICK_RT:
			adjacentlocation.SetXCoord(adjacentlocation.x + 1);
			maxdepth = GetPuzzleControllerData()->GetFocusPointGrid().GetGridXSize() - adjacentlocation.x;
			break;
		case INPUT_RSTICK_UP:
			adjacentlocation.SetYCoord(adjacentlocation.GetYCoord() - 1);
			maxdepth = adjacentlocation.GetYCoord() + 1;
			break;
		case INPUT_RSTICK_DN:
			adjacentlocation.SetYCoord(adjacentlocation.GetYCoord() + 1);
			maxdepth = GetPuzzleControllerData()->GetFocusPointGrid().GetGridYSize() - adjacentlocation.GetYCoord();
			break;
		}
		pPiece->GetMyGridLocations(adjacentlocation, dPieceLocations);
	}
	if (dPieceLocations.Length())
	{
		TArray<TXML2DGridLocation> dEmptyLocations;
		for (int depth = 0; depth < maxdepth; ++depth)
		{
			for (int i = 0; i < dPieceLocations.Length(); ++i)
			{
				TXML2DGridLocation testlocation = dPieceLocations[i];
				switch (m_LastInput)
				{
				case INPUT_RSTICK_LT:
					testlocation.SetXCoord(testlocation.x - depth);
					break;
				case INPUT_RSTICK_RT:
					testlocation.SetXCoord(testlocation.x + depth);
					break;
				case INPUT_RSTICK_UP:
					testlocation.SetYCoord(testlocation.GetYCoord() - depth);
					break;
				case INPUT_RSTICK_DN:
					testlocation.SetYCoord(testlocation.GetYCoord() + depth);
					break;
				}
				TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(testlocation);
				if (pTestPiece && pTestPiece != pPiece)
				{
					IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(testlocation)->GetFocusPoint();
					m_pInvestigation->SelectNewFocus(pNewFP);
					GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(testlocation)->GetFocusPoint()->Activate();
					return;
				}
				else if (!pTestPiece && depth == 0)
				{
					dEmptyLocations.Add(dPieceLocations[i]);
				}
			}
		}
		if (dEmptyLocations.Length() && pPiece)
		{
			int maxX = GetPuzzleControllerData()->GetFocusPointGrid().GetGridXSize() - 1;
			int maxY = GetPuzzleControllerData()->GetFocusPointGrid().GetGridYSize() - 1;
			switch (m_LastInput)
			{
			case INPUT_RSTICK_LT:
			case INPUT_RSTICK_RT:
			{
				TXML2DGridLocation Scanlocation = dEmptyLocations[0];
				for (int y = dEmptyLocations[0].GetYCoord() - 1; y >= 0; --y)
				{
					Scanlocation.y = y;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
				Scanlocation = dEmptyLocations[0];
				for (int y = dEmptyLocations[0].GetYCoord() + 1; y <= maxY; ++y)
				{
					Scanlocation.y = y;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
				break;
			}
			case INPUT_RSTICK_UP:
			case INPUT_RSTICK_DN:
			{
				TXML2DGridLocation Scanlocation = dEmptyLocations[0];
				for (int x = dEmptyLocations[0].GetXCoord() - 1; x >= 0; --x)
				{
					Scanlocation.x = x;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
#ifdef _XBOX
				Scanlocation = dEmptyLocations[0];
#else
				Scanlocation = dEmptyLocations.At(0);
#endif
				for (int x = dEmptyLocations[0].GetXCoord() + 1; x <= maxX; ++x)
				{
					Scanlocation.x = x;
					if (Scanlocation.ValidateData(maxX, maxY))
					{
						TXMLBlockSliderPiece* pTestPiece = GetPuzzleControllerData()->GetPiece(Scanlocation);
						if (pTestPiece && pTestPiece != pPiece)
						{
							IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint();
							m_pInvestigation->SelectNewFocus(pNewFP);
							GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(Scanlocation)->GetFocusPoint()->Activate();
							return;
						}
					}
				}
				break;
			}
			}
		}
	}
}
bool IInvestigationPuzzle_BlockSlider::ActionTick(float elapsed) // FUNCTION: SHH 0x10e77bc0 // FUNCTION: SHH360 0x82b5ece0
{
	return false;
}
bool IInvestigationPuzzle_BlockSlider::ProcessInterrupt() // FUNCTION: SHH 0x10e77bd0 // FUNCTION: SHH360 0x82b5ece8
{
	return true;
}




















void IInvestigationPuzzle_BlockSlider::PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) // FUNCTION: SHH 0x10e77c40 // STUB: SHH360 0x82b62c88
{
	TPuzzleBlockSliderStateMachineMessage* pMoveMessage = rtti_cast<TPuzzleBlockSliderStateMachineMessage>(pMessage);
	TPuzzleBlockSliderInteruptStateMachineMessage* pInterruptMessage;
	if (pMoveMessage)
	{
		TXMLBlockSliderPiece* pPiece = GetPuzzleControllerData()->CanMovePiece(pMoveMessage->m_from, pMoveMessage->m_to);
		if (pPiece)
		{
			if (GetPuzzleControllerData()->m_lastPosition.IsValidLocation())
			{
				TBlockSliderMessageDoneMoving message;
				TXMLFocusPointref* pFPRef = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(pMoveMessage->m_from);
				ASSERT(pFPRef);
				pFPRef->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
				return;
			}

			TXML2DGridLocation moveFrom = pMoveMessage->m_from;
			GetPuzzleControllerData()->m_lastPosition = moveFrom;
			TXML2DGridLocation adjustedTo = pPiece->m_location - pMoveMessage->m_from + pMoveMessage->m_to;
			MovePiece(pPiece, adjustedTo);
		}
		else
		{
			TBlockSliderMessageDoneMoving message;
			TXMLFocusPointref* pFPRef = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(pMoveMessage->m_from);
			ASSERT(pFPRef);
			pFPRef->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
			if (GetPuzzleControllerData()->m_SndBlocked.IsValid())
			{
				GetPuzzleControllerData()->m_SndBlocked.Set3DPosition(pFPRef->GetFocusPoint()->Mtx_GetWorld());
				GetPuzzleControllerData()->m_SndBlocked.Play();
			}
		}
	}
	else
		pInterruptMessage = rtti_cast<TPuzzleBlockSliderInteruptStateMachineMessage>(pMessage);
}
















void IInvestigationPuzzle_BlockSlider::InitInLevel() // FUNCTION: SHH 0x10e77f90 // STUB: SHH360 0x82b62e80
{
	IInvestigationPuzzleController::InitInLevel();
	for (int i = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		IInvestigationFocusPoint* pFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint();
		ASSERT(pFP);
		TMatrix4 FPWorldMat(pFP->Mtx_GetWorld());
		FPWorldMat.rl = FPWorldMat.rl;
		pFP->Mtx_SetWorld(FPWorldMat, true);
	}
	for (int i = GetPuzzleControllerData()->m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPRef = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(GetPuzzleControllerData()->m_dPuzzlePieces[i].m_location);
		ASSERT(pFPRef);
		IInvestigationFocusPoint* pFP = pFPRef->GetFocusPoint();
		ASSERT(pFP);
		if (GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh)
		{
			ASSERT(GetPuzzleControllerData()->m_dPuzzlePieces[i].GetRenderMatrix().ValidNumbers());
			TMatrix4 fromMat(GetPuzzleControllerData()->m_dPuzzlePieces[i].GetRenderMatrix() * pFP->Mtx_GetWorld());
			ASSERT(pFP->Mtx_GetWorld().ValidNumbers());
			GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh->Update_Base(fromMat, 1.0f, 1.0f, TVector::ZERO);
			GetPuzzleControllerData()->ActivateFocusPoints(&GetPuzzleControllerData()->m_dPuzzlePieces[i]);
		}
	}
}









































































void IInvestigationPuzzle_BlockSlider::SlayEd_Init() // FUNCTION: SHH 0x10e79040
{
}








TXMLBlockSliderPiece::~TXMLBlockSliderPiece() // FUNCTION: SHH 0x10e793e0 // FUNCTION: SHH360 0x82b63480
{
	Clear();
}

























void TXMLBlockSliderPiece::PreCacheDataFromXML() // FUNCTION: SHH 0x10e79660 // Open. The TFileName temporary layout and resource-manager call evaluation order still differ. // FUNCTION: SHH360 0x82b5ed60
{
	TFileName file(m_meshName, LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(file, RESOURCETYPE_MODEL, 0);
}


void TXMLBlockSliderPiece::CreateXMLAssets() // FUNCTION: SHH 0x10e796d0 // FUNCTION: SHH360 0x82b5fd98
{
	m_shape.CreateXMLAssets();
	m_meshSpec.m_file.Set(m_meshName);
	m_pMesh = new TGMMesh();
	m_pMesh->Load(m_meshSpec);
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
	switch (m_eOrientation)
	{
#ifdef _XBOX
	case DEG0: Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z, TVector(0.0f, 0.0f, 0.0f));
		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG90:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 1.5707963705062866f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG180:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 3.1415927410125732f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG270:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 4.7123889923095703f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	default:


		ASSERT(FALSE);
#else

















































	case DEG0:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z, TVector(0.0f, 0.0f, 0.0f));
		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG90:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 1.5707963705062866f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG180:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 3.1415927410125732f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	case DEG270:
		Matrix4Construct(m_renderMatrix, m_rotationOffset.x, m_rotationOffset.y, m_rotationOffset.z + 4.7123889923095703f, TVector(0.0f, 0.0f, 0.0f));


		ASSERT(m_renderMatrix.ValidNumbers());
		break;
	default:


		ASSERT(FALSE);
#endif
		break;
	}
}
bool TXMLBlockSliderPiece::ValidateXMLData() // FUNCTION: SHH 0x10e79b20 // FUNCTION: SHH360 0x82b5edc0
{
	return m_location.IsValidLocation() && m_shape.ValidateXMLData();
}


bool TXMLBlockSliderPiece::ThisPieceOccupiesThisPosition(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e79b80 // STUB: SHH360 0x82b5ee28
{
	TXML2DGridLocation adjustedLocation;
	switch (m_eOrientation)
	{
	case DEG0:
		{
			adjustedLocation.x = location.GetXCoord() - m_location.GetXCoord();
			adjustedLocation.y = location.GetYCoord() - m_location.GetYCoord();
			break;
		}
	case DEG90:
		{
			adjustedLocation.x = location.GetYCoord() - m_location.GetYCoord();
			adjustedLocation.y = m_location.GetXCoord() - location.GetXCoord();
			break;
		}
	case DEG180:
		{
			adjustedLocation.x = m_location.GetXCoord() - location.GetXCoord();
			adjustedLocation.y = m_location.GetYCoord() - location.GetYCoord();
			break;
		}
	case DEG270:
		{
			adjustedLocation.x = m_location.GetYCoord() - location.GetYCoord();
			adjustedLocation.y = location.GetXCoord() - m_location.GetXCoord();
			break;
		}
	default:
		{
			ASSERT(FALSE);
		}
	}

	return m_shape.GetFocusPointRef(adjustedLocation) != 0;
}


























void TXMLBlockSliderPiece::GetMyGridLocations(const TXML2DGridLocation& location, TArray<TXML2DGridLocation>& dMyLocations) // FUNCTION: SHH 0x10e79d40 // STUB: SHH360 0x82b611f0
{
	dMyLocations.Clear();
	for (int i = m_shape.GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		TXML2DGridLocation newLocation;
		switch (m_eOrientation)
		{
		case DEG0:
			newLocation.SetXCoord(location.GetXCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			newLocation.SetYCoord(location.GetYCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			break;
		case DEG90:
			newLocation.SetXCoord(location.GetXCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			newLocation.SetYCoord(location.GetYCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			break;
		case DEG180:
			newLocation.SetXCoord(location.GetXCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			newLocation.SetYCoord(location.GetYCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			break;
		case DEG270:
			newLocation.SetXCoord(location.GetXCoord() + m_shape.GetFocusPointRefs()[i].GetLocation().GetYCoord());
			newLocation.SetYCoord(location.GetYCoord() - m_shape.GetFocusPointRefs()[i].GetLocation().GetXCoord());
			break;
		default:
			ASSERT(FALSE);
		}
		dMyLocations.Add(newLocation);
	}
}






























void TXMLBlockSliderPiece::GetMyMiddleLocations(const TXML2DGridLocation& location, TArray<TXML2DGridLocation>& MyMiddleLocation) // FUNCTION: SHH 0x10e7a090 // STUB: SHH360 0x82b613c8
{
	if (m_shape.GetFocusPointBlock().Length())
	{
		for (int i = m_shape.GetFocusPointBlock().Length() - 1; i >= 0; --i)
		{
			TXML2DGridLocation middle;
			middle.x = (m_shape.GetFocusPointBlock()[i].GetUpperLeft().GetXCoord() + m_shape.GetFocusPointBlock()[i].GetLowerRight().GetXCoord()) / 2;
			middle.y = (m_shape.GetFocusPointBlock()[i].GetUpperLeft().GetYCoord() + m_shape.GetFocusPointBlock()[i].GetLowerRight().GetYCoord()) / 2;
			TXML2DGridLocation newLocation;
			switch (m_eOrientation)
			{
			case DEG0:
				newLocation.x = location.GetXCoord() + middle.x;
				newLocation.y = location.GetYCoord() + middle.GetYCoord();
				break;
			case DEG90:
				newLocation.x = location.GetXCoord() - middle.GetYCoord();
				newLocation.SetYCoord(location.GetYCoord() + middle.x);
				break;
			case DEG180:
				newLocation.x = location.GetXCoord() - middle.x;
				newLocation.y = location.GetYCoord() - middle.GetYCoord();
				break;
			case DEG270:
				newLocation.x = location.GetXCoord() + middle.GetYCoord();
				newLocation.SetYCoord(location.GetYCoord() - middle.x);
				break;
			default:
				ASSERT(FALSE);
			}
			MyMiddleLocation.Add(newLocation);
		}
	}
	else
		GetMyGridLocations(location, MyMiddleLocation);
}
struct TRTTI;

// FUNCTION: SHH 0x10e7e070 ??$rtti_cast@UTPuzzleBlockSliderStateMachineMessage@@@@YAPAUTPuzzleBlockSliderStateMachineMessage@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b5fae8
template TPuzzleBlockSliderStateMachineMessage* rtti_cast<TPuzzleBlockSliderStateMachineMessage>(TRTTI*);
// FUNCTION: SHH 0x10e7e0e0 ??$rtti_cast@UTPuzzleBlockSliderInteruptStateMachineMessage@@@@YAPAUTPuzzleBlockSliderInteruptStateMachineMessage@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b5fb58
template TPuzzleBlockSliderInteruptStateMachineMessage* rtti_cast<TPuzzleBlockSliderInteruptStateMachineMessage>(TRTTI*);

bool IInvestigationPuzzle_BlockSlider::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e76d30 // FUNCTION: SHH360 0x82b5ec98
{
	switch (input)
	{
	case INPUT_RSTICK_UP:
	case INPUT_RSTICK_DN:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:
		return true;
	}
	return false;
}

bool IInvestigationPuzzle_BlockSlider::DoesThisInputCauseAction(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e76d60 // FUNCTION: SHH360 0x82b5ecb8
{
	switch (input)
	{
	case INPUT_RSTICK_UP:
	case INPUT_RSTICK_DN:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:
		m_LastInput = input;
		return true;
	}
	return false;
}

bool IInvestigationPuzzle_BlockSlider::TestForSolution() // FUNCTION: SHH 0x10e77be0 // FUNCTION: SHH360 0x82b60900
{
	return GetPuzzleControllerData()->TestForSolution();
}

void IInvestigationPuzzle_BlockSlider::End() // FUNCTION: SHH 0x10e77c10 // FUNCTION: SHH360 0x82b5ecf0
{
	Parent::End();
	SendAllTriggers();
}

void IInvestigationPuzzle_BlockSlider::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e77f70 // FUNCTION: SHH360 0x82b5ed30
{
	SHV_XBOX_ONLY(IObject::SlayEd_QueryDrawInfo(dList);) SHV_PC_ONLY(Parent::SlayEd_QueryDrawInfo(dList);)
	TGO::RunningEngine();
}

IInvestigationPuzzle_BlockSlider::IInvestigationPuzzle_BlockSlider() : pMovingPiece(0), m_nDisplayState(0) // FUNCTION: SHH 0x10e78ec0 // FUNCTION: SHH360 0x82b641e8
{
	m_pXMLData = new TXMLBlockSliderPuzzleControllerData();
	m_puzzleXMLFile.Set("CoffinPuzzle");
	m_pXMLData->SetFocusPointType(TYPE_PUZZLE_BLOCK_SLIDER);
	m_pDebugInfo = new TBlockSliderDebugInfo(this);
}

void TXMLBlockSliderPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e7a3e0 // FUNCTION: SHH360 0x82b65498
{
	TXMLPuzzleControllerData::XML_Serialize(f);
	f.XML_Attr("MovementTime", m_movementTime);
	f.XML_ElementList("Piece", m_dPuzzlePieces, INT_MAX);
	f.XML_Element("HighlightColor", m_highlightColor, 0, "id");
	f.XML_Attr("MovementSound", m_movementSound);
	f.XML_Attr("BlockedSound", m_blockedSound);
}

void TXMLBlockSliderPuzzleControllerData::PreCacheDataFromXML() // FUNCTION: SHH 0x10e7a4a0 // FUNCTION: SHH360 0x82b60008
{
	if (TGO::RunningEngine())
	{
		for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
		{
			m_dPuzzlePieces.At(i).PreCacheDataFromXML();
		}
	}
}

TXMLBlockSliderPiece* TXMLBlockSliderPuzzleControllerData::GetPiece(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e7a9d0 // FUNCTION: SHH360 0x82b60430
{
	for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		if (m_dPuzzlePieces[i].ThisPieceOccupiesThisPosition(location))
			return &m_dPuzzlePieces.At(i);
	}
	return 0;
}

bool TXMLBlockSliderPuzzleControllerData::TestForSolution() // FUNCTION: SHH 0x10e7aa50 // FUNCTION: SHH360 0x82b60550
{
	for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		if (!m_dPuzzlePieces[i].IsSolved())
			return false;
	}
	return true;
}

void TXMLBlockSliderPuzzleControllerData::Clear() // FUNCTION: SHH 0x10e7ae90 // FUNCTION: SHH360 0x82b642d0
{
	TXMLPuzzleControllerData::Clear();
	for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		m_dPuzzlePieces.At(i).Clear();
	}
	m_dPuzzlePieces.Clear();
}

bool TXMLBlockSliderPuzzleControllerData::ValidatePuzzleData() // FUNCTION: SHH 0x10e7a780 // FUNCTION: SHH360 0x82b60350
{
	if (TGO::RunningEngine())
	{
		if (!TXMLPuzzleControllerData::ValidatePuzzleData())
			return false;

		for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
		{
			if (!m_dPuzzlePieces[i].ValidateXMLData())
				return false;
		}
	}
	return true;
}

void TXMLBlockSliderPuzzleControllerData::DisplayPieceDescription(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e7ac70 // FUNCTION: SHH360 0x82b60908
{
	RemovePieceDescription();
	TXMLBlockSliderPiece* pPiece = GetPiece(location);
	if (pPiece)
	{
		pPiece->Display_DescriptionTID();
		m_lastHighlightLocation = location;
	}
}

void TXMLBlockSliderPuzzleControllerData::RemovePieceDescription() // FUNCTION: SHH 0x10e7acd0 // FUNCTION: SHH360 0x82b60670
{
	if (m_lastHighlightLocation.IsValidLocation())
	{
		TXMLBlockSliderPiece* pPiece = GetPiece(m_lastHighlightLocation);
		if (pPiece)
			pPiece->Remove_DescriptionTID();

		m_lastHighlightLocation.SetInvalidLocation();
	}
}










void TXMLBlockSliderPuzzleControllerData::ActivateFocusPoints(TXMLBlockSliderPiece* pPiece) // FUNCTION: SHH 0x10e7aab0 // STUB: SHH360 0x82b619b0
{
	TArray<TXML2DGridLocation> dLocations;
	pPiece->GetMyGridLocations(pPiece->m_location, dLocations);
	for (int i = dLocations.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPref = m_focusPointGrid.GetFocusPointRef(dLocations[i]);
		ASSERT(pFPref);
		pFPref->GetFocusPoint()->Activate();
	}
}



void TXMLBlockSliderPuzzleControllerData::DeactivateFocusPoints(TXMLBlockSliderPiece* pPiece) // FUNCTION: SHH 0x10e7ab90 // STUB: SHH360 0x82b61b28
{
	TArray<TXML2DGridLocation> dLocations;
	pPiece->GetMyGridLocations(pPiece->m_location, dLocations);
	for (int i = dLocations.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPref = m_focusPointGrid.GetFocusPointRef(dLocations[i]);
		ASSERT(pFPref);
		pFPref->GetFocusPoint()->Deactivate();
	}
}

void TXMLBlockSliderPuzzleControllerData::TickPieceHighlight(float elapsed, const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e7ad60 // FUNCTION: SHH360 0x82b60968
{
	TXML2DGridLocation pieceOrigin;
	TXMLBlockSliderPiece* pPiece = GetPiece(location);
	if (pPiece)
	{
		pieceOrigin = pPiece->m_location;
		if (!m_PieceBlurJitter.IsManagingMesh(pPiece->m_pMesh))
		{
			if (m_PieceBlurJitter.IsRunning())
			{
				RemovePieceDescription();
				m_PieceBlurJitter.Stop();
			}
			m_PieceBlurJitter.Start(pPiece->m_pMesh);
			m_PieceBlurJitter.AxisDepth(0.4f);
			DisplayPieceDescription(location);
		}
		m_PieceBlurJitter.Tick(elapsed);
	}
	else
	{
		RemovePieceDescription();
		m_PieceBlurJitter.Stop();
	}
}

void TXMLBlockSliderPiece::Display_DescriptionTID() // FUNCTION: SHH 0x10e7a2c0 // FUNCTION: SHH360 0x82b5f078
{
	if (m_tidDescription.IsEmpty())
		return;
	_UI::ISilentHillUIManager* pUIManager = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton());
#ifdef _XBOX
	pUIManager->TriggerTip(m_tidDescription, m_fDescriptionTime, false, COMMAND_INVALID);
#else
	pUIManager->TriggerTip(m_tidDescription, m_fDescriptionTime, false, 0x5D);
#endif
}
void TXMLBlockSliderPiece::Remove_DescriptionTID() // FUNCTION: SHH 0x10e7a350 // FUNCTION: SHH360 0x82b5f0f8
{
	if (m_tidDescription.IsEmpty())
		return;
	_UI::ISilentHillUIManager* pUIManager = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton());
	while (pUIManager->UntriggerTip(m_tidDescription))
	{
	}
}
// GLOBAL: SHH 0x118fc82c
static const char* g_pCurPieceSliderPieceOrientationStrings[] =
{
	"Forward",
	"Right",
	"Backward",
	"Left",
	0
};

EBlockSliderPieceOrientation TXMLBlockSliderPiece::GetOrientationFromString(const char* orientation) // FUNCTION: SHH 0x10e79cf0 // Open. The original-path check must resolve the file-local orientation string table. // FUNCTION: SHH360 0x82b5ef50
{
	for (int i = 0; g_pCurPieceSliderPieceOrientationStrings[i]; ++i)
	{
		if (StrICmp(g_pCurPieceSliderPieceOrientationStrings[i], orientation) == 0)
			return static_cast<EBlockSliderPieceOrientation>(i);
	}
	return INVALID_ORIENTATION;
}

bool TXMLBlockSliderPiece::IsSolved() // FUNCTION: SHH 0x10e79fb0 // FUNCTION: SHH360 0x82b5efc0
{
	if (m_solution.IsValidLocation())
		return m_location == m_solution;
	return true;
}

void TXMLBlockSliderPiece::Clear() // FUNCTION: SHH 0x10e7a030 // Open. Original-path byte verification is pending. // FUNCTION: SHH360 0x82b5f028
{
	if (m_pMesh)
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
}

#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"

void TBlockSliderDebugInfo::DrawDebugInfo() // FUNCTION: SHH 0x10e7af00 // FUNCTION: SHH360 0x82b606e8
{
	if (m_highlightLocation.IsValidLocation())
	{
		TXMLFocusPointref* pFPRef = m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(m_highlightLocation);
		if (pFPRef)
		{
			TRnd3DPrim::Sphere(pFPRef->GetFocusPoint()->Mtx_GetWorld(), 1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, -1);
		}
	}
	for (int i = m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs().Length() - 1; i >= 0; --i)
	{
		if (m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint()->IsActive())
		{
			TRnd3DPrim::Sphere(m_pPuzzleController->GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRefs()[i].GetFocusPoint()->Mtx_GetWorld(), 0.8f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 6, 6, false, false, -1);
		}
	}
}

void IInvestigationPuzzle_BlockSlider::MovePiece(TXMLBlockSliderPiece* pPiece, const TXML2DGridLocation& to) // FUNCTION: SHH 0x10e78690 // FUNCTION: SHH360 0x82b5f9c0
{
	pMovingPiece = pPiece;
	TMatrix4 fromMat(pPiece->m_renderMatrix * GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(pPiece->m_location)->GetFocusPoint()->Mtx_GetWorld());
	fromMat.rl = fromMat.rl;
	TMatrix4 toMat(pPiece->m_renderMatrix * GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(to)->GetFocusPoint()->Mtx_GetWorld());
	toMat.rl = toMat.rl;
	MoveMesh(pPiece->m_pMesh, fromMat, toMat, GetPuzzleControllerData()->m_movementTime);
	m_movingto = to;
	if (GetPuzzleControllerData()->m_SndMove.IsValid())
	{
		GetPuzzleControllerData()->m_SndMove.Set3DPosition(fromMat);
		GetPuzzleControllerData()->m_SndMove.Play();
	}
#ifndef _XBOX
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		TVector worldPos(pMovingPiece->m_pMesh->m_pModel->GetWorldTransform().rl);
		TVector2 screenPos;
		TGO::WorldToScreen(screenPos, worldPos, false);
		float x, y;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPosScreenSpace(x, y);
		m_cursorOffset = TVector2(x - screenPos.x, y - screenPos.y);
		m_pDraggedMesh = pMovingPiece->m_pMesh;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->LockCursor(true);
	}
#endif
}

TXMLBlockSliderPiece* TXMLBlockSliderPuzzleControllerData::CanMovePiece(const TXML2DGridLocation& from, const TXML2DGridLocation& to) // FUNCTION: SHH 0x10e7a800 // FUNCTION: SHH360 0x82b61690
{
	TXMLBlockSliderPiece* pPiece = GetPiece(from);
	if (pPiece == NULL)
		return NULL;

	TXML2DGridLocation adjustedTo = pPiece->m_location - from + to;
	TArray<TXML2DGridLocation> dMyNewLocations;
	pPiece->GetMyGridLocations(adjustedTo, dMyNewLocations);
	for (int i = dMyNewLocations.Length() - 1; i >= 0; --i)
	{
		if (!m_focusPointGrid.GetFocusPointRef(dMyNewLocations[i]))
			return NULL;

		for (int j = m_dPuzzlePieces.Length() - 1; j >= 0; --j)
		{
			if (pPiece != &m_dPuzzlePieces.At(j) && m_dPuzzlePieces[j].ThisPieceOccupiesThisPosition(dMyNewLocations[i]))
				return NULL;
		}
	}
	return pPiece;
}

const unsigned char COMMAND_MOUSE_LEFT_CLICK = 79; // g_rgpszCommands[79]

void IInvestigationPuzzle_BlockSlider::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e76920 // FUNCTION: SHH360 0x82b63810
{
	IInvestigationPuzzleController::Tick(params);
#ifndef _XBOX
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		const TCommandState& mouseClick = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream), COMMAND_MOUSE_LEFT_CLICK, false, 0);
		if (mouseClick.m_Info.m_FirstOn)
		{
			if (IsCursorInBounds(m_pInvestigation->GetActiveFocusPoint()))
				static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->LockCursor(true);
		}
		if (!mouseClick.m_Info.m_on && !AMeshIsMoving())
			static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->LockCursor(false);
	}
#endif
	ProcessPieceMovement(params.elapsed);
	HighlightPiece(params);
	DisplayActions();
	if (m_bSolved || !IsThisControllerActive())
		GetPuzzleControllerData()->RemovePieceDescription();
	if (!IInvestigation::GetActiveInvestigation())
		IInvestigationPuzzleController::End();
}

void IInvestigationPuzzle_BlockSlider::DisplayActions() // FUNCTION: SHH 0x10e76be0 // FUNCTION: SHH360 0x82b60ff0
{
	if (m_bSolved)
	{
		switch (m_nDisplayState)
		{
		case 1:
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(3);
			m_nDisplayState = 0;
			break;
		}
#ifdef _XBOX
		return;
#endif
	}
#ifdef _XBOX
	if (!IsThisControllerActive())
#else
	else if (!IsThisControllerActive())
#endif
	{
		switch (m_nDisplayState)
		{
		case 1:
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Deactivate(3);
			m_nDisplayState = 0;
			break;
		}
#ifdef _XBOX
		return;
#endif
	}
#ifndef _XBOX
	else
#endif
	{
#ifndef _XBOX
		_UI::IUIManager* pUI = _UI::IUIManager::Instance();
#endif
		TIDString tidsItemSelect("IDS_INVESTIGATION_SLIDER_SELECT");
		TIDString tidsItemMove("IDS_INVESTIGATION_SLIDER_MOVE");
		TIDString tidsBack("IDS_INVESTIGATION_WIRE_BACK");
		switch (m_nDisplayState)
		{
		case 0:
			m_nDisplayState = 1;
#ifdef _XBOX
			TArray<TUIHelpButtonData> dButtonList;
			dButtonList.Add(TUIHelpButtonData(0, tidsItemMove));
			dButtonList.Add(TUIHelpButtonData(20, tidsItemSelect));
			dButtonList.Add(TUIHelpButtonData(6, tidsBack));
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HelpButton_Activate(dButtonList);
#endif
			break;
		}
	}
}

void IInvestigationPuzzle_BlockSlider::HighlightPiece(const TGTickParams& params) // FUNCTION: SHH 0x10e76aa0 // FUNCTION: SHH360 0x82b60ad8
{
	if (!IsThisControllerActive())
		return;

	IInvestigationFocusPoint* pFocusPoint = GetInvestigationPtr()->GetActiveFocusPoint();
	if (pFocusPoint)
	{
		GetPuzzleControllerData()->TickPieceHighlight(params.elapsed, pFocusPoint->GetState()->GetLocation());
		static_cast<TBlockSliderDebugInfo*>(m_pDebugInfo)->m_highlightLocation = pFocusPoint->GetState()->GetLocation();
	}
	else
	{
		GetPuzzleControllerData()->TickPieceHighlight(params.elapsed, TXML2DGridLocation::INVALID);
		static_cast<TBlockSliderDebugInfo*>(m_pDebugInfo)->m_highlightLocation.SetInvalidLocation();
	}
}

#ifdef _XBOX
static const float DEGREES_TO_RADIANS = 0.017453292f;
#else
static const double DEGREES_TO_RADIANS = 0.017453292f;
#endif

void TXMLBlockSliderPiece::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e794b0 // FUNCTION: SHH360 0x82b63a20
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Element("PieceShape", m_shape);
	f.XML_Element("PieceLocation", m_location);
	f.XML_Element("Solution", m_solution);
	f.XML_Attr("Description", m_tidDescription);
	f.XML_Attr("DescriptionTime", m_fDescriptionTime);
	f.XML_Attr("PieceOrientation", orientationString);
	if (f.XML_IsReading())
		m_eOrientation = GetOrientationFromString(orientationString.GetBufPtr());

	f.XML_Element("RotationOffset", rotationOffset);
	if (f.XML_IsReading())
	{
		m_rotationOffset.x = rotationOffset.x * DEGREES_TO_RADIANS;
		m_rotationOffset.y = rotationOffset.y * DEGREES_TO_RADIANS;
		m_rotationOffset.z = rotationOffset.z * DEGREES_TO_RADIANS;
	}
}

void IInvestigationPuzzle_BlockSlider::UpdateFPLocations(const TMatrix4& input) // FUNCTION: SHH 0x10e78460 // FUNCTION: SHH360 0x82b5fc30
{
	for (int i = GetPuzzleControllerData()->m_dPuzzlePieces.Length() - 1; i >= 0; --i)
	{
		TXMLFocusPointref* pFPref = GetPuzzleControllerData()->m_focusPointGrid.GetFocusPointRef(GetPuzzleControllerData()->m_dPuzzlePieces[i].m_location);
		if (pFPref)
		{
			IInvestigationFocusPoint* pFP = pFPref->GetFocusPoint();
			if (pFP && GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh)
			{
				TMatrix4 fromMat = GetPuzzleControllerData()->m_dPuzzlePieces[i].m_renderMatrix * pFP->Mtx_GetWorld();
				GetPuzzleControllerData()->m_dPuzzlePieces[i].m_pMesh->Update_Base(fromMat, 1.0f, 1.0f, TVector::ZERO);
			}
		}
	}
}

void TXMLBlockSliderPuzzleControllerData::CreateXMLAssets() // FUNCTION: SHH 0x10e7a500 // FUNCTION: SHH360 0x82b60100
{
	if (TGO::RunningEngine())
	{
		TXMLPuzzleControllerData::CreateXMLAssets();
		for (int i = m_dPuzzlePieces.Length() - 1; i >= 0; --i)
			m_dPuzzlePieces.At(i).CreateXMLAssets();

		if (!m_movementSound.IsEmpty())
		{
			if (!m_SndMove.Init(m_movementSound))
				Warning(WARNING_Programming, TString("Block Slider Puzzle movement sound failed init"));
		}
		if (!m_blockedSound.IsEmpty())
		{
			if (!m_SndBlocked.Init(m_blockedSound))
				Warning(WARNING_Programming, TString("Block Slider Puzzle blocked sound failed init"));
		}
	}
	if (TGO::RunningEditor())
		TXMLPuzzleControllerData::CreateXMLAssets();
}

bool IInvestigationPuzzle_BlockSlider::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e79050
{
	TXMLBlockSliderPiece* pPiece = 0;
	TXMLFocusPointref* pFocusPointRef = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(pFocusPoint);
	if (pFocusPointRef)
		pPiece = GetPuzzleControllerData()->GetPiece(pFocusPointRef->GetLocation());

	if (pPiece)
	{
		TBoundBox bounds;
		pPiece->m_pMesh->GetLocalBounds(0, bounds);
		bounds.m_vMin = pPiece->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMin);
		bounds.m_vMax = pPiece->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMax);
		TVector2 min;
		TVector2 max;
		ConvertToScreenBounds(bounds, min, max);
		float x, y;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPosScreenSpace(x, y);
		if (x >= min.x && x < max.x && y >= min.y && y < max.y)
			return true;
	}
	return false;
}

void IInvestigationPuzzle_BlockSlider::ProcessPieceMovement(float elapsed) // FUNCTION: SHH 0x10e78a60 // FUNCTION: SHH360 0x82b63330
{
#ifndef _XBOX
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && GetPuzzleControllerData()->m_lastPosition.IsValidLocation())
	{
		TVector meshPos = m_pDraggedMesh->m_pModel->GetWorldTransform().GetTranslation();
		TVector2 screenPos;
		TGO::WorldToScreen(screenPos, meshPos, false);
		TVector2 cursorPos;
		cursorPos = screenPos + m_cursorOffset;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->SetCursorPosScreenSpace(cursorPos.x, cursorPos.y);
	}
#endif

	if (GetPuzzleControllerData()->m_lastPosition.IsValidLocation() && !AMeshIsMoving())
	{
		TBlockSliderMessageDoneMoving message;
		TXMLFocusPointref* pFPRef_From = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(GetPuzzleControllerData()->m_lastPosition);
		pFPRef_From->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
		TXMLFocusPointref* pFPRef_To = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(m_movingto);
		pFPRef_To->GetFocusPoint()->GetState()->PuzzleControllerMessage(&message);
		pFPRef_From->GetFocusPoint()->Deactivate();
		GetPuzzleControllerData()->DeactivateFocusPoints(pMovingPiece);
		pMovingPiece->m_location = m_movingto;
		GetPuzzleControllerData()->ActivateFocusPoints(pMovingPiece);
		m_pInvestigation->SelectNewFocus(pFPRef_To->GetFocusPoint());
		pFPRef_To->GetFocusPoint()->Activate();
		m_bSolved = TestForSolution();
		GetPuzzleControllerData()->m_lastPosition.SetInvalidLocation();
	}
}

// FUNCTION: SHH 0x10e7d080 ??_ETXMLBlockSliderPuzzleControllerData@@UAEPAXI@Z // FUNCTION: SHH360 0x82b644e0
// FUNCTION: SHH 0x10e7d0c0 ??1TXMLBlockSliderPuzzleControllerData@@UAE@XZ // FUNCTION: SHH360 0x82b64170

// FUNCTION: SHH 0x10e7d1c0 ??1TXMLFocusPointGrid@@QAE@XZ // FUNCTION: SHH360 0x82b62140
// FUNCTION: SHH 0x10e7e490 ??$XML_Element@UTRGBA@@@TXMLPropertyFormatter@@QAEXPBDAAUTRGBA@@00@Z // FUNCTION: SHH360 0x82b638b0
// FUNCTION: SHH 0x10e7f500 ??$XML_Element@UTRGBA@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRGBA@@11@Z // FUNCTION: SHH360 0x82b63568
// FUNCTION: SHH 0x10e804e0 ??4TXMLFocusPointGrid@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b647a8
// FUNCTION: SHH 0x10e7e150 ??$XML_Element@UTXMLFocusPointGrid@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLFocusPointGrid@@00@Z // FUNCTION: SHH360 0x82b61dd0
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_Element<TXMLFocusPointGrid>(char const*, TXMLFocusPointGrid&, char const*, char const*);
// FUNCTION: SHH 0x10e7ead0 ??$XML_Element@UTXMLFocusPointGrid@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLFocusPointGrid@@11@Z // FUNCTION: SHH360 0x82b60d48
template void TXMLPropertyTextStreamWriter::XML_Element<TXMLFocusPointGrid>(TXMLPropertyFormatter&, char const*, TXMLFocusPointGrid&, char const*, char const*);




// FUNCTION: SHH 0x10e7d230 ??0?$TArray@UTXMLFocusPointref@@@@QAE@XZ // FUNCTION: SHH360 0x82b5f2f8
template TArray<TXMLFocusPointref>::TArray();
// FUNCTION: SHH 0x10e7d2b0 ??1?$TArray@UTXMLFocusPointref@@@@UAE@XZ // FUNCTION: SHH360 0x82b60b88
template TArray<TXMLFocusPointref>::~TArray();
// FUNCTION: SHH 0x10e7d3b0 ?OnHeapSwitch@?$TArray@UTXMLFocusPointref@@@@UAEXXZ // FUNCTION: SHH360 0x82b5f350
template void TArray<TXMLFocusPointref>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7d3f0 ?OnHeapReset@?$TArray@UTXMLFocusPointref@@@@UAEXXZ // FUNCTION: SHH360 0x82b60c28
template void TArray<TXMLFocusPointref>::OnHeapReset();
// FUNCTION: SHH 0x10e7d4c0 ??0?$TArray@UTMXLFocusPointBlock@@@@QAE@XZ // FUNCTION: SHH360 0x82b5f370
template TArray<TMXLFocusPointBlock>::TArray();
// FUNCTION: SHH 0x10e7d540 ??1?$TArray@UTMXLFocusPointBlock@@@@UAE@XZ // FUNCTION: SHH360 0x82b61ca0
template TArray<TMXLFocusPointBlock>::~TArray();
// FUNCTION: SHH 0x10e7d640 ?OnHeapSwitch@?$TArray@UTMXLFocusPointBlock@@@@UAEXXZ // FUNCTION: SHH360 0x82b5f3c8
template void TArray<TMXLFocusPointBlock>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7d680 ?OnHeapReset@?$TArray@UTMXLFocusPointBlock@@@@UAEXXZ // FUNCTION: SHH360 0x82b61d40
template void TArray<TMXLFocusPointBlock>::OnHeapReset();
// FUNCTION: SHH 0x10e7dd50 ??0?$TArray@UTXMLBlockSliderPiece@@@@QAE@XZ // FUNCTION: SHH360 0x82b5f3f8
template TArray<TXMLBlockSliderPiece>::TArray();
// FUNCTION: SHH 0x10e7ddd0 ??1?$TArray@UTXMLBlockSliderPiece@@@@UAE@XZ // FUNCTION: SHH360 0x82b63bd0
template TArray<TXMLBlockSliderPiece>::~TArray();
// FUNCTION: SHH 0x10e7ded0 ?Clear@?$TArray@UTXMLBlockSliderPiece@@@@QAEXXZ // FUNCTION: SHH360 0x82b63c70
template void TArray<TXMLBlockSliderPiece>::Clear();
// FUNCTION: SHH 0x10e7df60 ?OnHeapSwitch@?$TArray@UTXMLBlockSliderPiece@@@@UAEXXZ // FUNCTION: SHH360 0x82b5f450
template void TArray<TXMLBlockSliderPiece>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7dfa0 ?OnHeapReset@?$TArray@UTXMLBlockSliderPiece@@@@UAEXXZ // FUNCTION: SHH360 0x82b63cf8
template void TArray<TXMLBlockSliderPiece>::OnHeapReset();
// FUNCTION: SHH 0x10e7e790 ?At@?$TArray@UTXMLFocusPointref@@@@QBEABUTXMLFocusPointref@@H@Z // FUNCTION: SHH360 0x82b5f478
template TXMLFocusPointref const& TArray<TXMLFocusPointref>::At(int)const ;
// FUNCTION: SHH 0x10e7e880 ?At@?$TArray@UTMXLFocusPointBlock@@@@QBEABUTMXLFocusPointBlock@@H@Z // FUNCTION: SHH360 0x82b5f500
template TMXLFocusPointBlock const& TArray<TMXLFocusPointBlock>::At(int)const ;
// FUNCTION: SHH 0x10e7e970 ?At@?$TArray@UTXMLBlockSliderPiece@@@@QAEAAUTXMLBlockSliderPiece@@H@Z // FUNCTION: SHH360 0x82b5f5a8
template TXMLBlockSliderPiece& TArray<TXMLBlockSliderPiece>::At(int);
// FUNCTION: SHH 0x10e7ea70 ??$Destroy@PAUTXMLBlockSliderPiece@@@opt@@YAXPAUTXMLBlockSliderPiece@@0@Z // FUNCTION: SHH360 0x82b63b98
template void opt::Destroy<TXMLBlockSliderPiece*>(TXMLBlockSliderPiece*, TXMLBlockSliderPiece*);
// FUNCTION: SHH 0x10e7ed70 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z // FUNCTION: SHH360 0x82b65258
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLBlockSliderPiece>(TXMLPropertyFormatter&, char const*, TArray<TXMLBlockSliderPiece>&, int);
// FUNCTION: SHH 0x10e7f1a0 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z // FUNCTION: SHH360 0x82b65100
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLBlockSliderPiece>(TXMLPropertyFormatter&, char const*, TArray<TXMLBlockSliderPiece>&, int);
// FUNCTION: SHH 0x10e7f330 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z // FUNCTION: SHH360 0x82b63dd8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLBlockSliderPiece>(TXMLPropertyFormatter&, char const*, TArray<TXMLBlockSliderPiece>&, int);
// FUNCTION: SHH 0x10e7f7a0 ?SetLength@?$TArray@UTXMLBlockSliderPiece@@@@QAEXHABUTXMLBlockSliderPiece@@@Z // FUNCTION: SHH360 0x82b64f58
template void TArray<TXMLBlockSliderPiece>::SetLength(int, TXMLBlockSliderPiece const&);
// FUNCTION: SHH 0x10e7fbf0 ?Add@?$TArray@UTXMLBlockSliderPiece@@@@QAEHABUTXMLBlockSliderPiece@@@Z // FUNCTION: SHH360 0x82b65018
template int TArray<TXMLBlockSliderPiece>::Add(TXMLBlockSliderPiece const&);
// FUNCTION: SHH 0x10e7fe50 ?Erase@?$TArray@UTXMLBlockSliderPiece@@@@QAEXPAUTXMLBlockSliderPiece@@0@Z // FUNCTION: SHH360 0x82b64ac0
template void TArray<TXMLBlockSliderPiece>::Erase(TXMLBlockSliderPiece*, TXMLBlockSliderPiece*);
// FUNCTION: SHH 0x10e7ff50 ?SetAllocLength@?$TArray@UTXMLBlockSliderPiece@@@@QAEXH@Z // FUNCTION: SHH360 0x82b64d08
template void TArray<TXMLBlockSliderPiece>::SetAllocLength(int);
// FUNCTION: SHH 0x10e800d0 ?Expand@?$TArray@UTXMLBlockSliderPiece@@@@AAEXH@Z // FUNCTION: SHH360 0x82b64e20
template void TArray<TXMLBlockSliderPiece>::Expand(int);
// FUNCTION: SHH 0x10e80170 ??0?$TArray@UTXMLFocusPointref@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b61f00
template TArray<TXMLFocusPointref>::TArray(TArray<TXMLFocusPointref> const&);
// FUNCTION: SHH 0x10e80240 ??0?$TArray@UTMXLFocusPointBlock@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b645d8
template TArray<TMXLFocusPointBlock>::TArray(TArray<TMXLFocusPointBlock> const&);
// FUNCTION: SHH 0x10e80580 ?Allocate@?$TArray@UTXMLBlockSliderPiece@@@@CAPAUTXMLBlockSliderPiece@@H@Z // FUNCTION: SHH360 0x82b5f658
template TXMLBlockSliderPiece* TArray<TXMLBlockSliderPiece>::Allocate(int);
// FUNCTION: SHH 0x10e805d0 ?MoveToNewBuffer@?$TArray@UTXMLBlockSliderPiece@@@@AAEXXZ // FUNCTION: SHH360 0x82b64ec8
template void TArray<TXMLBlockSliderPiece>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e80720 ??4?$TArray@UTXMLFocusPointref@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b61f70
template TArray<TXMLFocusPointref>& TArray<TXMLFocusPointref>::operator=(TArray<TXMLFocusPointref> const&);
// FUNCTION: SHH 0x10e80800 ?Add@?$TArray@UTXMLFocusPointref@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82b60ef8
template void TArray<TXMLFocusPointref>::Add(TArray<TXMLFocusPointref> const&);
// FUNCTION: SHH 0x10e80890 ??4?$TArray@UTMXLFocusPointBlock@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b64648
template TArray<TMXLFocusPointBlock>& TArray<TMXLFocusPointBlock>::operator=(TArray<TMXLFocusPointBlock> const&);
// FUNCTION: SHH 0x10e80970 ?Add@?$TArray@UTMXLFocusPointBlock@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82b64570
template void TArray<TMXLFocusPointBlock>::Add(TArray<TMXLFocusPointBlock> const&);
// FUNCTION: SHH 0x10e80ad0 ?Reset@?$TArray@UTXMLFocusPointref@@@@QAEXXZ // FUNCTION: SHH360 0x82b60a48
template void TArray<TXMLFocusPointref>::Reset();
// FUNCTION: SHH 0x10e80b90 ??$Add@PBUTXMLFocusPointref@@@?$TArray@UTXMLFocusPointref@@@@QAEXPBUTXMLFocusPointref@@0@Z // FUNCTION: SHH360 0x82b60d08
template void TArray<TXMLFocusPointref>::Add<TXMLFocusPointref const*>(TXMLFocusPointref const*, TXMLFocusPointref const*);
// FUNCTION: SHH 0x10e80bd0 ?Reset@?$TArray@UTMXLFocusPointBlock@@@@QAEXXZ // FUNCTION: SHH360 0x82b60f60
template void TArray<TMXLFocusPointBlock>::Reset();
// FUNCTION: SHH 0x10e80c90 ??$Add@PBUTMXLFocusPointBlock@@@?$TArray@UTMXLFocusPointBlock@@@@QAEXPBUTMXLFocusPointBlock@@0@Z // FUNCTION: SHH360 0x82b64530
template void TArray<TMXLFocusPointBlock>::Add<TMXLFocusPointBlock const*>(TMXLFocusPointBlock const*, TMXLFocusPointBlock const*);
// FUNCTION: SHH 0x10e7e650 ??_E?$TArray@UTXMLFocusPointref@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b60cb8
// FUNCTION: SHH 0x10e7e690 ??_E?$TArray@UTMXLFocusPointBlock@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b61eb0
// FUNCTION: SHH 0x10e7e750 ??_G?$TArray@UTXMLBlockSliderPiece@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b63d88

// FUNCTION: SHH 0x10e7ce70 ??0TXMLFocusPointGrid@@QAE@XZ // FUNCTION: SHH360 0x82b62088
// FUNCTION: SHH 0x10e7cf50 ??1TXMLPuzzleControllerData@@UAE@XZ // Open. The block-slider controller-data constructor is needed to emit the retail copy. // FUNCTION: SHH360 0x82b63770
// FUNCTION: SHH 0x10e7cfd0 ?Init@TXMLPuzzleControllerData@@UAE_NXZ // Open. The block-slider controller-data constructor is needed to emit the retail copy. // FUNCTION: SHH360 0x82b622c0
// FUNCTION: SHH 0x10e7cfe0 ??_ETXMLPuzzleControllerData@@UAEPAXI@Z // Open. The block-slider controller-data constructor is needed to emit the retail copy. // FUNCTION: SHH360 0x82b637b8
// FUNCTION: SHH 0x10e7efc0 ??0TXMLBlockSliderPiece@@QAE@XZ // FUNCTION: SHH360 0x82b62178
// FUNCTION: SHH 0x10e7f8f0 ??0TXMLBlockSliderPiece@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b64828
// FUNCTION: SHH 0x10e7fb20 ??0TXMLFocusPointGrid@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b646d8
// FUNCTION: SHH 0x10e80310 ??4TXMLBlockSliderPiece@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b64980

// FUNCTION: SHH 0x10e7c670 ??_EIInvestigationPuzzle_BlockSlider@@UAEPAXI@Z // FUNCTION: SHH360 0x82b5ec40
// FUNCTION: SHH 0x10e80cd0 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b5f1d0
// FUNCTION: SHH 0x10e80e50 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b5fa98
// FUNCTION: SHH 0x10e80e80 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b643e8
// FUNCTION: SHH 0x10e81020 ??_G?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b5f2a8
// FUNCTION: SHH 0x10e7cc40 ??_GIInvestigationPuzzleController@@UAEPAXI@Z // Base-class deleting destructor emitted by the inline constructor.
// FUNCTION: SHH 0x10e7d750 ??0?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAE@XZ
template TArray<IInvestigationPuzzleController::TMeshMovementData>::TArray();
// FUNCTION: SHH 0x10e7d7d0 ??1?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAE@XZ
template TArray<IInvestigationPuzzleController::TMeshMovementData>::~TArray();
// FUNCTION: SHH 0x10e7d8e0 ?Clear@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::Clear();
// FUNCTION: SHH 0x10e7d980 ?OnHeapSwitch@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7d9c0 ?OnHeapReset@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshMovementData>::OnHeapReset();
// FUNCTION: SHH 0x10e7daa0 ??0?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAE@XZ
template TArray<IInvestigationPuzzleController::TMeshFadeData>::TArray();
// FUNCTION: SHH 0x10e7db20 ??1?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAE@XZ
template TArray<IInvestigationPuzzleController::TMeshFadeData>::~TArray();
// FUNCTION: SHH 0x10e7dc30 ?OnHeapSwitch@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e7dc70 ?OnHeapReset@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAEXXZ
template void TArray<IInvestigationPuzzleController::TMeshFadeData>::OnHeapReset();
// FUNCTION: SHH 0x10e7e6d0 ??_G?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e7e710 ??_G?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAEPAXI@Z


// FUNCTION: SHH 0x10e7e290 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z // Stream and array helper reservations leave the formatter frame 672 bytes short. // FUNCTION: SHH360 0x82b653f8
// FUNCTION: SHH 0x10e80650 ??$UninitializedCopy@PAUTXMLBlockSliderPiece@@PAU1@@opt@@YAXPAUTXMLBlockSliderPiece@@00@Z // FUNCTION: SHH360 0x82b64c88
// FUNCTION: SHH 0x10e80a00 ??$MoveOpt@PAUTXMLBlockSliderPiece@@PAU1@@detail@opt@@YAXPAUTXMLBlockSliderPiece@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b64be0
// FUNCTION: SHH 0x10e7c6f0 ?GetTypeInfo@TBlockSliderMessageDoneMoving@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b5f868
// FUNCTION: SHH 0x10e7c720 ?IsTypeOf@TBlockSliderMessageDoneMoving@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b5f8a0
// FUNCTION: SHH 0x10e7c7a0 ?GetParentTypeInfo@TBlockSliderMessageDoneMoving@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b5f930
// FUNCTION: SHH 0x10e7c7d0 ?GetTypeName@TBlockSliderMessageDoneMoving@@UAEPBDXZ // FUNCTION: SHH360 0x82b5f858
// FUNCTION: SHH 0x10e7c7f0 ??1TBlockSliderMessageDoneMoving@@UAE@XZ // FUNCTION: SHH360 0x82b5f968
// FUNCTION: SHH 0x10e7c810 ??_GTBlockSliderMessageDoneMoving@@UAEPAXI@Z // FUNCTION: SHH360 0x82b5f978
// FUNCTION: SHH 0x10e7c850 ??0TPuzzleControllerMessage@@QAE@XZ
// FUNCTION: SHH 0x10e7b0d0 static ValidateName // FUNCTION: SHH360 0x82b5e9c0 static ValidateName

// FUNCTION: SHH360 0x82b5ea90 ?IsValidLocation@TXML2DGridLocation@@QBA_NXZ
// FUNCTION: SHH360 0x82b5eab8 ?SetInvalidLocation@TXML2DGridLocation@@QAAXXZ
// FUNCTION: SHH360 0x82b5eac8 ?GetUpperLeft@TMXLFocusPointBlock@@QBAABUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b5ead0 ?GetLowerRight@TMXLFocusPointBlock@@QBAABUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b5ead8 ?GetGridXSize@TXMLFocusPointGrid@@QAAHXZ
// FUNCTION: SHH360 0x82b5eae0 ?GetGridYSize@TXMLFocusPointGrid@@QAAHXZ
// FUNCTION: SHH360 0x82b5eae8 ?GetFocusPointRefs@TXMLFocusPointGrid@@QBAABU?$TArray@UTXMLFocusPointref@@@@XZ
// FUNCTION: SHH360 0x82b5eaf0 ?GetFocusPointBlock@TXMLFocusPointGrid@@QAAABU?$TArray@UTMXLFocusPointBlock@@@@XZ
// FUNCTION: SHH360 0x82b5eaf8 ?GetLocation@IInvestigationFocusState@@QAAABUTXML2DGridLocation@@XZ
// FUNCTION: SHH360 0x82b5eb00 ?GetFocusPointGrid@TXMLPuzzleControllerData@@QAAAAUTXMLFocusPointGrid@@XZ
// FUNCTION: SHH360 0x82b5eb08 ?SetFocusPointType@TXMLPuzzleControllerData@@QAAXW4EFocusPointTypes@@@Z
// FUNCTION: SHH360 0x82b5eb10 ?GetRenderMatrix@TXMLBlockSliderPiece@@QAAAAUTMatrix4@@XZ
// FUNCTION: SHH360 0x82b5eb18 ?GetPuzzleControllerData@IInvestigationPuzzle_BlockSlider@@IAAPAUTXMLBlockSliderPuzzleControllerData@@XZ
// FUNCTION: SHH360 0x82b5eb20 ??0TXMLPuzzleControllerDebugInfo@@QAA@XZ
// FUNCTION: SHH360 0x82b5eb30 ??1?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@UAA@XZ
// FUNCTION: SHH360 0x82b5ec18 ?GetRTTIName@IInvestigationPuzzle_BlockSlider@@SAPBDXZ
// FUNCTION: SHH360 0x82b5f188 ??0?$TScriptDefTemplate@UIInvestigationPuzzle_BlockSlider@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b5f3e8 ??0?$IInstancePtr@UIInvestigation@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b5f470 ?Length@?$TArray@UTXMLBlockSliderPiece@@@@QBAHXZ
// FUNCTION: SHH360 0x82b5f588 ?Begin@?$TArray@UTXMLBlockSliderPiece@@@@QAAPAUTXMLBlockSliderPiece@@XZ
// FUNCTION: SHH360 0x82b5f590 ?End@?$TArray@UTXMLBlockSliderPiece@@@@QAAPAUTXMLBlockSliderPiece@@XZ
// FUNCTION: SHH360 0x82b5f630 ??$XML_SerializationDelegate@UTXMLFocusPointGrid@@@@YAXAAUTXMLFocusPointGrid@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b5f638 ?Back@?$TArray@UTXMLBlockSliderPiece@@@@QAAAAUTXMLBlockSliderPiece@@XZ
// FUNCTION: SHH360 0x82b5f648 ?IsPtrType@?$type_utils@UTXMLBlockSliderPiece@@@@SA_NXZ
// FUNCTION: SHH360 0x82b5f650 ?IsInGlobalHeap@?$type_utils@UTXMLBlockSliderPiece@@@@SA_NABUTXMLBlockSliderPiece@@@Z
// FUNCTION: SHH360 0x82b5f680 ?Begin@?$TArray@UTXMLFocusPointref@@@@QBAPBUTXMLFocusPointref@@XZ
// FUNCTION: SHH360 0x82b5f6a0 ?Begin@?$TArray@UTMXLFocusPointBlock@@@@QBAPBUTMXLFocusPointBlock@@XZ
// FUNCTION: SHH360 0x82b5f6a8 ?End@?$TArray@UTMXLFocusPointBlock@@@@QBAPBUTMXLFocusPointBlock@@XZ
// FUNCTION: SHH360 0x82b5f6c0 ?AMeshIsMoving@IInvestigationPuzzleController@@QAA_NXZ
// FUNCTION: SHH360 0x82b5f6f0 ?GetRTTI@IInvestigationPuzzle_BlockSlider@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b5f828 ??0TBlockSliderDebugInfo@@QAA@PAUIInvestigationPuzzle_BlockSlider@@@Z
// FUNCTION: SHH360 0x82b5f848 ??0TBlockSliderMessageDoneMoving@@QAA@XZ
// FUNCTION: SHH360 0x82b5fad0 ??A?$TArray@UTXMLFocusPointref@@@@QBAABUTXMLFocusPointref@@H@Z
// FUNCTION: SHH360 0x82b5fad8 ??A?$TArray@UTMXLFocusPointBlock@@@@QBAABUTMXLFocusPointBlock@@H@Z
// FUNCTION: SHH360 0x82b5fae0 ??A?$TArray@UTXMLBlockSliderPiece@@@@QAAAAUTXMLBlockSliderPiece@@H@Z
// FUNCTION: SHH360 0x82b5fbc8 ??$XML_Element@UTXMLFocusPointGrid@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFocusPointGrid@@11@Z
// FUNCTION: SHH360 0x82b5fc20 ??$XML_Element@UTXMLFocusPointGrid@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFocusPointGrid@@11@Z
// FUNCTION: SHH360 0x82b5fc28 ??$XML_Element@UTXMLFocusPointGrid@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFocusPointGrid@@11@Z
// FUNCTION: SHH360 0x82b62280 ??0TXMLPuzzleControllerData@@QAA@XZ
// FUNCTION: SHH360 0x82b63508 ??$XML_Element@UTRGBA@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRGBA@@11@Z
// FUNCTION: SHH360 0x82b63560 ??$XML_Element@UTRGBA@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRGBA@@11@Z
// FUNCTION: SHH360 0x82b63718 ??$XML_Element@UTRGBA@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTRGBA@@11@Z
// FUNCTION: SHH360 0x82b63720 ??_GTXMLBlockSliderPiece@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b63990 ??$DestroyOpt@PAUTXMLBlockSliderPiece@@@detail@opt@@YAXPAUTXMLBlockSliderPiece@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b63bc8 ??$XML_SerializationDelegate@UTXMLBlockSliderPiece@@@@YAXAAUTXMLBlockSliderPiece@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82b63fc0 ??$XML_ElementList@UTXMLBlockSliderPiece@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBlockSliderPiece@@@@H@Z
// FUNCTION: SHH360 0x82b64aa8 ??$placement_new@UTXMLBlockSliderPiece@@U1@@@YAPAUTXMLBlockSliderPiece@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b64b90 ??$UninitializedCopyOpt@PAUTXMLBlockSliderPiece@@PAU1@@detail@opt@@YAXPAUTXMLBlockSliderPiece@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b64cd8 ??$Move@PAUTXMLBlockSliderPiece@@PAU1@@opt@@YAXPAUTXMLBlockSliderPiece@@00@Z
// FUNCTION: SHH360 0x82b65000 ?Reserve@?$TArray@UTXMLBlockSliderPiece@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b65218 ?AddAndGet@?$TArray@UTXMLBlockSliderPiece@@@@QAAAAUTXMLBlockSliderPiece@@ABU2@@Z
// FUNCTION: SHH360 0x82b5ed58 ?SlayEd_Init@IInvestigationPuzzle_BlockSlider@@QAAXXZ

// FUNCTION: SHH360 0x83198220 static ??__E__s_IInvestigationPuzzle_BlockSliderScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0a38 static ??__F__s_IInvestigationPuzzle_BlockSliderScriptDef@@YAXXZ
// FUNCTION: SHH360 0x82b5f688 ?End@?$TArray@UTXMLFocusPointref@@@@QBAPBUTXMLFocusPointref@@XZ
