#include "StdDynArray.hpp"
#include "SHV_MapSystem.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
struct TRTTI;
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_SHELL_Map.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GMesh/GMAttachment.h"
#include "StdMathTrig.h"
#include "GO.h"
#include "CommandManager.h"
#include "SHV_DialogueTreeSystem.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "SHV_IInvestigation.h"
#include "IInteractiveMesh.h"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

namespace
{
	const TCommandId COMMAND_USE = TCommandId(9);
	const TCommandId COMMAND_CAMERA_X = TCommandId(19);
	const TCommandId COMMAND_CAMERA_Y = TCommandId(20);
	const TCommandId COMMAND_UI_LEFT = TCommandId(38);
	const TCommandId COMMAND_UI_RIGHT = TCommandId(39);
	const TCommandId COMMAND_UI_STICK_LEFT = TCommandId(42);
	const TCommandId COMMAND_UI_STICK_RIGHT = TCommandId(43);
	const TCommandId COMMAND_UI_BACK = TCommandId(49);
	const TCommandId COMMAND_UI_X = TCommandId(54);
	const TCommandId COMMAND_RIGHT_THUMBSTICK_BUTTON = TCommandId(68);
	const TCommandId COMMAND_MOUSE_LEFT_CLICK = TCommandId(79);
}

#ifndef _XBOX
// GLOBAL: SHH 0x118f9150
static float s_mouseScrollScale = 25.0f; // PC-only: scales mouse panning of the zoomed map
#endif

_UI::TUIMapScript::TUIMapScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d99530 // FUNCTION: SHH360 0x82acca18
	: TUISilentHillScript(pMasterScript), m_pCurrentMapScreenItem(0), m_bZoomedIn(false), m_bActive(false), m_bRenderedLastFrame(false)
{
}

_UI::TUIMapScript::~TUIMapScript() // FUNCTION: SHH 0x10d995c0 // FUNCTION: SHH360 0x82accc48
{
}


void _UI::TUIMapScript::Init() // FUNCTION: SHH 0x10d99640 // FUNCTION: SHH360 0x82acaff0
{
}


void _UI::TUIMapScript::OnMapUnload() // FUNCTION: SHH 0x10d99650 // FUNCTION: SHH360 0x82acc688
{
	if (IsActive())
		Deactivate();
}



bool _UI::TUIMapScript::Call(TIDString) // FUNCTION: SHH 0x10d99680 // FUNCTION: SHH360 0x82acd5a8
{
	Activate();
	return true;
}


void _UI::TUIMapScript::Tick(float elapsed) // FUNCTION: SHH 0x10d996e0 // FUNCTION: SHH360 0x82acd5e0
{
	TInputStreamId inputStream = static_cast<TInputStreamId>(GetSilentHillScriptInterface()->GetPlayerInputStream());

	if (!IsActive())
	{
		if (!GetScriptInterface()->GetManager()->IsInputEnabled())
			return;

		if (static_cast<IDialogueTreeManager*>(IDialogueTreeManager::GetSingleton())->IsDialogueTreeActive())
			return;

		if (!TGO::GetButton(COMMAND_USE, inputStream, true))
			return;

		if (!GetSilentHillScriptInterface()->IsHUDActive())
			return;

		if (GetSilentHillScriptInterface()->QuickInventory_IsActive())
			return;

		if (GetSilentHillScriptInterface()->CombatWheel_IsActive())
			return;

		if (GetSilentHillScriptInterface()->StrugglePrompt_IsActive())
			return;

		if (IInvestigation::AnInvestigationIsActive() && !IInvestigation::IsCurrentInvestigationInviting())
			return;

		if (GetSilentHillScriptInterface()->Inspection_IsActive())
			return;

		if (TRndPlaybackInterface::GetFullscreenPlaybackInterface())
			return;

		if (IInteractiveMesh::IsPlayerInInteractiveMesh())
			return;

		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

		if (!pPlayer)
			return;

		if (pPlayer->m_script->GetCurrentState()->GetScore() == 8)
			return;

		if (pPlayer->m_script->GetCurrentState()->GetScore() == 6)
			return;

		if (TGO::Cine_IsCutsceneRunning())
			return;

		if (TGO::IsGameFrozen())
			return;

#ifndef _XBOX
		TString mapName;

		TGO::Map_QueryName(mapName);


		if (!StrICmp(mapName.GetBufPtr(), "m15_010_010")) return;
		if (!StrICmp(mapName.GetBufPtr(), "M15_020")) return;
		if (!StrICmp(mapName.GetBufPtr(), "m15_030_010")) return;
		if (!StrICmp(mapName.GetBufPtr(), "M15_040")) return;
		if (!StrICmp(mapName.GetBufPtr(), "m15_045_010")) return;
		if (!StrICmp(mapName.GetBufPtr(), "M15_060")) return;
		if (!StrICmp(mapName.GetBufPtr(), "m09_050B_Lake")) return;
#endif

		Activate();
		return;
	}
#ifndef _XBOX
	bool bMouseClicked = false; if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())) bMouseClicked = TGO::GetButton(COMMAND_MOUSE_LEFT_CLICK, inputStream, true);
#endif
	if (TGO::GetButton(COMMAND_UI_BACK, inputStream, true))
	{
		if (GetSilentHillScriptInterface()->ObjectiveList_IsActive())
		{ GetSilentHillScriptInterface()->ObjectiveList_Deactivate(); return; }
#ifndef _XBOX
		if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && IsZoomedIn()) { ToggleZoomIn(); UpdateCurrentMap(); UpdateNavigationArrows(); return; }
#endif
		Deactivate();

		return;
	}
#ifdef _XBOX
	if (TGO::GetButton(COMMAND_UI_X, inputStream, true))
	{
		if (GetSilentHillScriptInterface()->ObjectiveList_IsActive())
			GetSilentHillScriptInterface()->ObjectiveList_Deactivate();
		else
			GetSilentHillScriptInterface()->ObjectiveList_Activate();
		return;
	}
#else
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())) { if (bMouseClicked && m_pObjectivesHover && m_pObjectivesHover->IsHovering() && !GetSilentHillScriptInterface()->ObjectiveList_IsActive()) GetSilentHillScriptInterface()->ObjectiveList_Activate(); } else if (TGO::GetButton(COMMAND_UI_X, inputStream, true)) { if (GetSilentHillScriptInterface()->ObjectiveList_IsActive()) GetSilentHillScriptInterface()->ObjectiveList_Deactivate(); else GetSilentHillScriptInterface()->ObjectiveList_Activate(); return; }
#endif
	if (GetSilentHillScriptInterface()->ObjectiveList_IsActive())
		return;

	if (TGO::GetButton(COMMAND_USE, inputStream, true))
	{
		Deactivate();
		return;
	}
#ifndef _XBOX
	if (m_pCurrentMapScreenItem && (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMouseClicked && m_pZoomHover && m_pZoomHover->IsHovering() && !IsZoomedIn()) { ToggleZoomIn(); UpdateCurrentMap(); UpdateNavigationArrows(); }
#endif
	if (m_pCurrentMapScreenItem && TGO::GetButton(COMMAND_RIGHT_THUMBSTICK_BUTTON, inputStream, true))
	{
		ToggleZoomIn();
		UpdateCurrentMap();
		UpdateNavigationArrows();
	}

	if (IsZoomedIn())
	{
		TVector mapPosition;
		m_pCurrentMapScreenItem->GetBasePosition(mapPosition);

#ifdef _XBOX
		float deltaX = elapsed * 1000.0f;
		float deltaY = elapsed * 1200.0f;

		if (TGO::GetControl(COMMAND_CAMERA_X, inputStream) < -0.25f)
			mapPosition.x -= TGO::GetControl(COMMAND_CAMERA_X, inputStream) * deltaX;

		if (TGO::GetControl(COMMAND_CAMERA_X, inputStream) > 0.25f)
			mapPosition.x -= TGO::GetControl(COMMAND_CAMERA_X, inputStream) * deltaX;

		if (TGO::GetControl(COMMAND_CAMERA_Y, inputStream) > 0.25f)
			mapPosition.y += TGO::GetControl(COMMAND_CAMERA_Y, inputStream) * deltaY;

		if (TGO::GetControl(COMMAND_CAMERA_Y, inputStream) < -0.25f)
			mapPosition.y += TGO::GetControl(COMMAND_CAMERA_Y, inputStream) * deltaY;
#else
		float deltaX = 0.0f;
		float deltaY = 0.0f;

		float controlX = TGO::GetControl(COMMAND_CAMERA_X, inputStream);
		float controlY = TGO::GetControl(COMMAND_CAMERA_Y, inputStream);
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			deltaX = elapsed * 1000.0f * controlX * s_mouseScrollScale;
			deltaY = elapsed * 1200.0f * controlY * s_mouseScrollScale;
		}
		else
		{
			if (controlX < -0.25f || controlX > 0.25f)
				deltaX = elapsed * 1000.0f * controlX;

			if (controlY < -0.25f || controlY > 0.25f)
				deltaY = elapsed * 1200.0f * controlY;
		}
		mapPosition.x -= deltaX;
		mapPosition.y += deltaY;
#endif

		mapPosition.x = MClamp(mapPosition.x, -160.0f, 1440.0f);
		mapPosition.y = MClamp(mapPosition.y, -740.0f, 1460.0f);

		m_pCurrentMapScreenItem->SetBasePosition(mapPosition);
	}
	else
	{


		m_countdownUntilNextInput -= elapsed;

		if (m_countdownUntilNextInput > 0.0f)
			return;

		if (TGO::GetButton(COMMAND_UI_LEFT, inputStream, false) || TGO::GetControl(COMMAND_UI_STICK_LEFT, inputStream) < -0.5f
#ifndef _XBOX
			|| ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMouseClicked && m_pLeftArrowHover && m_pLeftArrowHover->IsHovering())
#endif
		)
		{
			m_countdownUntilNextInput = GetTimeCountdown();

			if (DecrementCurrentIndex())
			{
				UpdateCurrentMap();
				UpdateNoCurrentMapText();
			}
		}

		if (TGO::GetButton(COMMAND_UI_RIGHT, inputStream, false) || TGO::GetControl(COMMAND_UI_STICK_RIGHT, inputStream) > 0.5f
#ifndef _XBOX
			|| ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMouseClicked && m_pRightArrowHover && m_pRightArrowHover->IsHovering())
#endif
		)
		{
			m_countdownUntilNextInput = GetTimeCountdown();

			if (IncrementCurrentIndex())
			{
				UpdateCurrentMap();
				UpdateNoCurrentMapText();
			}
		}
	}

	if (!m_pCurrentMapScreenItem)
		return;


	m_pCurrentMapScreenItem->UpdateMesh(0.0f);

	UpdatePlayerArrow(elapsed);
	UpdateNotationList(elapsed);
}

void _UI::TUIMapScript::Render() // FUNCTION: SHH 0x10d9a500 // FUNCTION: SHH360 0x82acb858
{
	if (!m_pCurrentMapScreenItem)
	{
		m_bRenderedLastFrame = false;
		return;
	}

	if (!m_pCurrentMapScreenItem->IsLoaded())
	{

		m_bRenderedLastFrame = false;
		return;
	}
	if (!m_bRenderedLastFrame)
	{
		m_bRenderedLastFrame = true;
		return;
	}

	if (!m_pCurrentMapEntity)
		return;

	for (int i = 0; i < m_dNotationList.Length(); ++i)
	{
		if (!m_dNotationList[i]->Ghosted())
			m_dNotationList[i]->GetMapNotation()->Render(m_pCurrentMapScreenItem->GetRenderAlpha());
	}

	if (m_pCurrentMapEntity == ICurrentMap::GetCurrentMap())
		m_pCurrentMapEntity->GetPlayerArrow()->Render(m_pCurrentMapScreenItem->GetRenderAlpha());
}


bool _UI::TUIMapScript::IsMapHorizontal() const // FUNCTION: SHH 0x10d9a640 // FUNCTION: SHH360 0x82acaff8
{
	if (!m_pCurrentMapScreenItem)
		return false;

	if (m_pCurrentMapScreenItem->GetZRotation() == 0.0)
		return true;
	return false;
}

void _UI::TUIMapScript::ClearNotationList() // FUNCTION: SHH 0x10d9a690 // FUNCTION: SHH360 0x82acc6a0
{
	m_dNotationList.Clear();
}

void _UI::TUIMapScript::ClearMapList() // FUNCTION: SHH 0x10d9a6b0 // FUNCTION: SHH360 0x82accc98
{
	m_dMapList.Clear();
}

void _UI::TUIMapScript::SetupNotationList() // FUNCTION: SHH 0x10d9a6d0 // FUNCTION: SHH360 0x82accdf8
{
	if (!m_pCurrentMapEntity)
		return;

	TArray<IInstancePtr<IObject> > dNotationList;
	m_pCurrentMapEntity->GetLinkedNotations(dNotationList);

	for (int i = 0; i < dNotationList.Length(); ++i)
	{
		if (rtti_cast<IMapNotation>(dNotationList[i].GetPtr()))
			m_dNotationList.Add(rtti_cast<IMapNotation>(dNotationList[i].GetPtr()));
	}
}

void _UI::TUIMapScript::SetupMapList() // FUNCTION: SHH 0x10d9a7d0 // FUNCTION: SHH360 0x82acd210
{
	TArray<TSilentHillMap> dMapList;
	static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->GetDatabase()->GetMapList(dMapList);

	for (int i = 0; i < dMapList.Length(); ++i)
	{
		if (dMapList[i].GetMapState() == MapState_Locked)
			continue;

		m_dMapList.Add(dMapList[i]);
	}
}

void _UI::TUIMapScript::Activate() // FUNCTION: SHH 0x10d9a890 // FUNCTION: SHH360 0x82acd360
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("SwitchToMapScreen"));

	if (pController)
		pController->Trigger(0);




	m_bActive = true;

	m_bZoomedIn = false;


	ClearMapList();

	SetupMapList();
	m_currentIndex = 0;
	m_countdownUntilNextInput = 0.0f;
	ICurrentMap* pCurrentMap = ICurrentMap::GetCurrentMap();
	if (pCurrentMap)
	{
		for (int i = 0; i < m_dMapList.Length(); ++i)
			if (m_dMapList[i].GetMapName() == pCurrentMap->GetMapName())
				m_currentIndex = i;
	}
	else if (m_dMapList.Length() > 0)
	{
		m_currentIndex = -1;
	}

	UpdateNavigationArrows();
	UpdateNoMapsText();
	UpdateNoCurrentMapText();
	UpdateCurrentMap();
#ifndef _XBOX
	m_pLeftArrowHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("HoverController_LeftArrow")); m_pRightArrowHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("HoverController_RightArrow")); m_pObjectivesHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ObjectivesHover")); m_pZoomHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ZoomHover")); unsigned char inputStream = static_cast<unsigned char>(GetSilentHillScriptInterface()->GetPlayerInputStream()); static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, COMMAND_UI_STICK_LEFT, true); static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, COMMAND_UI_STICK_RIGHT, true);
#endif
}
void _UI::TUIMapScript::Deactivate() // FUNCTION: SHH 0x10d9ae10 // FUNCTION: SHH360 0x82acb970
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("SwitchToHUD"));

	if (pController)
		pController->Trigger(0);

	if (GetSilentHillScriptInterface()->ObjectiveList_IsActive())
		GetSilentHillScriptInterface()->ObjectiveList_Deactivate();



	m_bActive = false;
	if (m_pCurrentMapScreenItem)
		m_pCurrentMapScreenItem->SetVisible(false);
	m_pCurrentMapScreenItem = NULL;
}

void _UI::TUIMapScript::UpdateNoMapsText() // FUNCTION: SHH 0x10d9af10 // FUNCTION: SHH360 0x82acba70
{
	TUITextScreenItem* pTextScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("NoMapsText"));

	if (pTextScreenItem)
	{
		if (m_dMapList.Length() <= 0)
			pTextScreenItem->SetVisible(true);
		else
			pTextScreenItem->SetVisible(false);
	}
}

void _UI::TUIMapScript::UpdateNoCurrentMapText() // FUNCTION: SHH 0x10d9afe0 // FUNCTION: SHH360 0x82acbb30
{
	TUITextScreenItem* pTextScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("NoCurrentMapText"));

	if (pTextScreenItem)
	{
		if (m_currentIndex == -1)
			pTextScreenItem->SetVisible(true);
		else
			pTextScreenItem->SetVisible(false);
	}
}

void _UI::TUIMapScript::UpdateNavigationArrows() // FUNCTION: SHH 0x10d9b0b0 // FUNCTION: SHH360 0x82acbbf0
{
	TUIScreenItem* pLeftArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("Map_LeftArrow"));
	TUIScreenItem* pRightArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("Map_RightArrow"));

	if (!pLeftArrow || !pRightArrow)
		return;

	if (m_dMapList.Length() > 1 && !IsZoomedIn())
	{
		pLeftArrow->SetVisible(true);
		pRightArrow->SetVisible(true);
	}
	else
	{
		pLeftArrow->SetVisible(false);
		pRightArrow->SetVisible(false);
	}
}

void _UI::TUIMapScript::ToggleZoomIn() // FUNCTION: SHH 0x10d9b220 // FUNCTION: SHH360 0x82acb028
{
	if (m_bZoomedIn == true) m_bZoomedIn = false; else m_bZoomedIn = true;

#ifndef _XBOX
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		if (m_bZoomedIn) IUIManager::Instance()->DisableCursor(); else IUIManager::Instance()->EnableCursor();
#endif
}

ICurrentMap* _UI::TUIMapScript::FindMapInLevel(const TIDString& mapName) // FUNCTION: SHH 0x10d9b2a0 // FUNCTION: SHH360 0x82acc6e8
{
	TArray<IObject *> dObjectList;
	TGO::List_GetNearObject(dObjectList, TProximity(), ICurrentMap::GetClassScriptDef(), true, (unsigned int)-1, false);

	for (int i = 0; i < dObjectList.Length(); ++i)
	{
		ICurrentMap* pCurrentMap = rtti_cast<ICurrentMap>(dObjectList[i]);

		if (pCurrentMap)
		{
			if (pCurrentMap->GetMapName() == mapName)
				return pCurrentMap;
		}
	}

	return NULL;
}

void _UI::TUIMapScript::UpdateCurrentMap() // FUNCTION: SHH 0x10d9b480 // FUNCTION: SHH360 0x82accfe0
{
	if (m_pCurrentMapScreenItem)
		m_pCurrentMapScreenItem->SetVisible(false);

	if (m_dMapList.Length() <= 0)
		return;

	if (m_currentIndex < 0)
		return;

	TIDString mapName = m_dMapList[m_currentIndex].GetMapName();

	m_pCurrentMapScreenItem = rtti_cast<TUIMeshScreenItem>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetScreenItem(mapName));
	m_pCurrentMapEntity = FindMapInLevel(mapName);

	if (!m_pCurrentMapScreenItem)
		return;

	m_pCurrentMapScreenItem->SetVisible(true);

	ClearNotationList();

	SetupNotationList();

	UpdateNotationList(0.0f);
	UpdatePlayerArrow(0.0f);

	TUIControllerStreamGroup* pStreamGroup = m_pCurrentMapScreenItem->GetStreamGroup();

	if (pStreamGroup)
		pStreamGroup->Trigger(0);

	if (IsZoomedIn())
		m_pCurrentMapScreenItem->SetBaseZCoordinate(m_dMapList[m_currentIndex].GetZoomMapDepth());
	else
	{
		m_pCurrentMapScreenItem->SetBaseXCoordinate(640.0f);


		if (m_pCurrentMapScreenItem->GetName() == TIDStringLiteral("M10B_Town_Map"))
			m_pCurrentMapScreenItem->SetBaseYCoordinate(225.0f);
		else
			m_pCurrentMapScreenItem->SetBaseYCoordinate(360.0f);

		m_pCurrentMapScreenItem->SetBaseZCoordinate(m_dMapList[m_currentIndex].GetNormalMapDepth());
	}


	m_pCurrentMapScreenItem->UpdateMesh(0.0f);
}

TGMAttachment* _UI::TUIMapScript::GetUpperLeftCorner() const // FUNCTION: SHH 0x10d9b850 // FUNCTION: SHH360 0x82acb048
{
	return m_pCurrentMapScreenItem->GetAttachment(TIDStringLiteral("ATT_UpperLeftCorner"));
}

TGMAttachment* _UI::TUIMapScript::GetLowerRightCorner() const // FUNCTION: SHH 0x10d9b8e0 // FUNCTION: SHH360 0x82acb0a8
{
	return m_pCurrentMapScreenItem->GetAttachment(TIDStringLiteral("ATT_LowerRightCorner"));
}

float _UI::TUIMapScript::GetMapWidth() const // FUNCTION: SHH 0x10d9b970 // FUNCTION: SHH360 0x82acb2c8
{
	TGMAttachment* pUpperLeft = GetUpperLeftCorner();
	TGMAttachment* pLowerRight = GetLowerRightCorner();

	if (!pUpperLeft)
		return 0.0f;

	if (!pLowerRight)
		return 0.0f;

	TVector upperLeft = pUpperLeft->GetWorld().GetTranslation();
	TVector lowerRight = pLowerRight->GetWorld().GetTranslation();

	return MathAbs(upperLeft.x - lowerRight.x);
}

float _UI::TUIMapScript::GetMapHeight() const // FUNCTION: SHH 0x10d9bad0 // FUNCTION: SHH360 0x82acb3b8
{
	TGMAttachment* pUpperLeft = GetUpperLeftCorner();
	TGMAttachment* pLowerRight = GetLowerRightCorner();

	if (!pUpperLeft)
		return 0.0f;

	if (!pLowerRight)
		return 0.0f;

	TVector upperLeft = pUpperLeft->GetWorld().GetTranslation();
	TVector lowerRight = pLowerRight->GetWorld().GetTranslation();

	return MathAbs(upperLeft.y - lowerRight.y);
}

void _UI::TUIMapScript::UpdatePlayerArrow(float elapsed) // FUNCTION: SHH 0x10d9bc30 // FUNCTION: SHH360 0x82acbd70
{
	if (m_pCurrentMapEntity != ICurrentMap::GetCurrentMap())
		return;

	TVector worldSpacePosition;
	float rotation;

	if (!GetObjectPosition(TGO::GetPlayer(), worldSpacePosition))
		return;

	if (!GetObjectRotation(TGO::GetPlayer(), TVector(0.0f, 0.0f, -1.0f), rotation))
		return;



	worldSpacePosition.z -= 0.01f;
	m_pCurrentMapEntity->GetPlayerArrow()->SetRenderPosition(worldSpacePosition);
	m_pCurrentMapEntity->GetPlayerArrow()->SetRotation(rotation);
	m_pCurrentMapEntity->GetPlayerArrow()->Tick(elapsed);
}

bool _UI::TUIMapScript::GetObjectPosition(IInstancePtr<IObject> pObject, TVector& position) // FUNCTION: SHH 0x10d9be20 // FUNCTION: SHH360 0x82acb4a8
{
	if (!m_pCurrentMapEntity)
		return false;

	if (!GetUpperLeftCorner())
		return false;

	if (!GetLowerRightCorner())
		return false;

	TVector2 ratio;
	m_pCurrentMapEntity->GetObjectRatio(pObject, ratio);

	float mapWidth = GetMapWidth();
	float mapHeight = GetMapHeight();
	TVector upperLeft = GetUpperLeftCorner()->GetWorld().GetTranslation();
#ifdef _XBOX
	if (IsMapHorizontal())
	{
		position.x = upperLeft.x - ratio.y * mapWidth;
		position.y = upperLeft.y - ratio.x * mapHeight;
		position.z = upperLeft.z - 0.01f;
	}
	else
	{
		position.x = upperLeft.x + ratio.x * mapWidth;
		position.y = upperLeft.y - ratio.y * mapHeight;
		position.z = upperLeft.z - 0.01f;
	}
#else
	float scaledWidth = mapWidth * (1.0f / GetUpperLeftCorner()->GetScale());
	float scaledHeight = mapHeight * (1.0f / GetUpperLeftCorner()->GetScale());
	if (IsMapHorizontal())
	{
		upperLeft.x += (scaledWidth - mapWidth) * 0.5f; upperLeft.y += (scaledHeight - mapHeight) * 0.5f;
		position.x = upperLeft.x - scaledWidth * ratio.y; position.y = upperLeft.y - scaledHeight * ratio.x;
		position.z = upperLeft.z - 0.01f;
	}
	else
	{
		upperLeft.x -= (scaledWidth - mapWidth) * 0.5f; upperLeft.y += (scaledHeight - mapHeight) * 0.5f;
		position.x = upperLeft.x + scaledWidth * ratio.x; position.y = upperLeft.y - scaledHeight * ratio.y;
		position.z = upperLeft.z - 0.01f;
	}
#endif
	return true;
}

bool _UI::TUIMapScript::GetObjectRotation(IInstancePtr<IObject> pObject, const TVector& initialOrientation, float& rotation) // FUNCTION: SHH 0x10d9c200 // FUNCTION: SHH360 0x82acb5d8
{
	if (!m_pCurrentMapEntity)
		return false;

	m_pCurrentMapEntity->GetObjectRotation(pObject, initialOrientation, rotation);

	if (IsMapHorizontal())
	{
		rotation += 90.0f;
	}

	return true;
}

bool _UI::TUIMapScript::IncrementCurrentIndex() // FUNCTION: SHH 0x10d9c2b0 // FUNCTION: SHH360 0x82acbea8
{
	if (m_dMapList.Length() <= 1)
		return false;

	if (m_pCurrentMapScreenItem && !m_pCurrentMapScreenItem->IsLoaded())
		return false;

	if (!m_bRenderedLastFrame && m_currentIndex != -1)
		return false;

	++m_currentIndex;

	if (m_currentIndex == m_dMapList.Length())
		m_currentIndex = 0;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("IncrementMap"));

	if (pController)
		pController->Trigger(0);

	return true;
}

bool _UI::TUIMapScript::DecrementCurrentIndex() // FUNCTION: SHH 0x10d9c3f0 // FUNCTION: SHH360 0x82acbfb0
{
	if (m_dMapList.Length() <= 1)
		return false;

	if (m_pCurrentMapScreenItem && !m_pCurrentMapScreenItem->IsLoaded())
		return false;

	if (!m_bRenderedLastFrame && m_currentIndex != -1)
		return false;

	--m_currentIndex;

	if (m_currentIndex < 0)
		m_currentIndex = m_dMapList.Length() - 1;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("DecrementMap"));

	if (pController)
		pController->Trigger(0);

	return true;
}

void _UI::TUIMapScript::UpdateNotationList(float elapsed) // FUNCTION: SHH 0x10d9c530 // FUNCTION: SHH360 0x82acc0b0
{
	for (int i = 0; i < m_dNotationList.Length(); ++i)
	{
		TVector worldSpacePosition;
		float rotation;

		if (!GetObjectPosition(m_dNotationList[i], worldSpacePosition))
			continue;

		if (!GetObjectRotation(m_dNotationList[i], TVector(0.0f, 0.0f, -1.0f), rotation))
			continue;

		m_dNotationList[i]->GetMapNotation()->SetRenderPosition(worldSpacePosition);
		m_dNotationList[i]->GetMapNotation()->SetRotation(rotation);
		m_dNotationList[i]->GetMapNotation()->Tick(elapsed);
	}
}

float _UI::TUIMapScript::GetTimeCountdown() const // FUNCTION: SHH 0x10d9c7e0 // FUNCTION: SHH360 0x82acb108
{
	return 0.25f;
}








// FUNCTION: SHH 0x10d9d6c0 ??0?$TArray@PAUIMapNotation@@@@QAE@XZ // FUNCTION: SHH360 0x82acb118
// FUNCTION: SHH 0x10d9d740 ??1?$TArray@PAUIMapNotation@@@@UAE@XZ // FUNCTION: SHH360 0x82acc2f0
// FUNCTION: SHH 0x10d9d830 ?Clear@?$TArray@PAUIMapNotation@@@@QAEXXZ // FUNCTION: SHH360 0x82acc368
// FUNCTION: SHH 0x10d9d8b0 ?OnHeapSwitch@?$TArray@PAUIMapNotation@@@@UAEXXZ // FUNCTION: SHH360 0x82acb170
// FUNCTION: SHH 0x10d9d8f0 ?OnHeapReset@?$TArray@PAUIMapNotation@@@@UAEXXZ // FUNCTION: SHH360 0x82acc3b0
// FUNCTION: SHH 0x10d9d9b0 ?Add@?$TArray@PAUIMapNotation@@@@QAEHABQAUIMapNotation@@@Z // FUNCTION: SHH360 0x82accca0
// FUNCTION: SHH 0x10d9dbf0 ??_E?$TArray@PAUIMapNotation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82acc490
// FUNCTION: SHH 0x10d9dc30 ?At@?$TArray@PAUIMapNotation@@@@QAEAAPAUIMapNotation@@H@Z // FUNCTION: SHH360 0x82acb1c8
// FUNCTION: SHH 0x10d9dd20 ?Expand@?$TArray@PAUIMapNotation@@@@AAEXH@Z // FUNCTION: SHH360 0x82acc970
// FUNCTION: SHH 0x10d9ddc0 ?MoveToNewBuffer@?$TArray@PAUIMapNotation@@@@AAEXXZ // FUNCTION: SHH360 0x82acc4e0
// FUNCTION: SHH 0x10d9dee0 ?SetAllocLength@?$TArray@PAUIMapNotation@@@@QAEXH@Z // FUNCTION: SHH360 0x82acc570
// FUNCTION: SHH 0x10d9e090 ?Allocate@?$TArray@PAUIMapNotation@@@@CAPAPAUIMapNotation@@H@Z // FUNCTION: SHH360 0x82acb250
// FUNCTION: SHH 0x10d9e0e0 ?Erase@?$TArray@PAUIMapNotation@@@@QAEXPAPAUIMapNotation@@0@Z // FUNCTION: SHH360 0x82acb790

template TArray<IMapNotation*>::TArray();
template TArray<IMapNotation*>::~TArray();
template void TArray<IMapNotation*>::Clear();
template void TArray<IMapNotation*>::OnHeapSwitch();
template void TArray<IMapNotation*>::OnHeapReset();
template int TArray<IMapNotation*>::Add(IMapNotation* const&);
template IMapNotation*& TArray<IMapNotation*>::At(int);
template void TArray<IMapNotation*>::Expand(int);
template void TArray<IMapNotation*>::MoveToNewBuffer();
template void TArray<IMapNotation*>::SetAllocLength(int);
template IMapNotation** TArray<IMapNotation*>::Allocate(int);
template void TArray<IMapNotation*>::Erase(IMapNotation**, IMapNotation**);

// FUNCTION: SHH 0x10d9d630 ?Clear@?$TArray@UTSilentHillMap@@@@QAEXXZ // FUNCTION: SHH360 0x82acc8e8
template void TArray<TSilentHillMap>::Clear();
// FUNCTION: SHH 0x10d9db10 ??$rtti_cast@UTUICursorHoverController@_UI@@@@YAPAUTUICursorHoverController@_UI@@PAUTRTTI@@@Z
template _UI::TUICursorHoverController* rtti_cast<_UI::TUICursorHoverController>(TRTTI*);
// FUNCTION: SHH 0x10d9db80 ??$rtti_cast@UICurrentMap@@@@YAPAUICurrentMap@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82acb680
template ICurrentMap* rtti_cast<ICurrentMap>(TRTTI*);
// FUNCTION: SHH 0x10d9de70 ??$rtti_cast@UIMapNotation@@@@YAPAUIMapNotation@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82acb6f8
template IMapNotation* rtti_cast<IMapNotation>(TRTTI*);

// FUNCTION: SHH 0x10d9d5f0 ??_GTUIMapScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82accd80

// FUNCTION: SHH360 0x82acaf88 ?SetRenderPosition@TMapNotation@@QAAXABUTVector@@@Z
// FUNCTION: SHH360 0x82acafa0 ?SetRotation@TMapNotation@@QAAXM@Z
// FUNCTION: SHH360 0x82acafa8 ?GetMapNotation@IMapNotation@@QBAPAUTMapNotation@@XZ
// FUNCTION: SHH360 0x82acafb0 ?GetPlayerArrow@ICurrentMap@@QBAPAUTMapNotationMesh@@XZ
// FUNCTION: SHH360 0x82acafb8 ?GetNormalMapDepth@TSilentHillMap@@QBAHXZ
// FUNCTION: SHH360 0x82acafc0 ?GetZoomMapDepth@TSilentHillMap@@QBAHXZ
// FUNCTION: SHH360 0x82acafd8 ?SetBaseXCoordinate@TUIScreenItem@_UI@@QAAXM@Z
// FUNCTION: SHH360 0x82acafe0 ?SetBaseZCoordinate@TUIScreenItem@_UI@@QAAXM@Z
// FUNCTION: SHH360 0x82acafe8 ?GetZRotation@TUIMeshScreenItem@_UI@@QBAMXZ
// FUNCTION: SHH360 0x82acb190 ?Length@?$TArray@PAUIMapNotation@@@@QBAHXZ
// FUNCTION: SHH360 0x82acb198 ?IsPtrType@?$type_utils@PAUIMapNotation@@@@SA_NXZ
// FUNCTION: SHH360 0x82acb1a0 ?IsInGlobalHeap@?$type_utils@PAUIMapNotation@@@@SA_NPBUIMapNotation@@@Z
// FUNCTION: SHH360 0x82acb1a8 ?Begin@?$TArray@PAUIMapNotation@@@@QAAPAPAUIMapNotation@@XZ
// FUNCTION: SHH360 0x82acb1b0 ?End@?$TArray@PAUIMapNotation@@@@QAAPAPAUIMapNotation@@XZ
// FUNCTION: SHH360 0x82acb278 ??$DestroyOpt@PAPAUIMapNotation@@@detail@opt@@YAXPAPAUIMapNotation@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82acb280 ??$UninitializedCopyOpt@PAPAUIMapNotation@@PAPAU1@@detail@opt@@YAXPAPAUIMapNotation@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82acb2a8 ??$MoveOpt@PAUIMapNotation@@@detail@opt@@YAXPAPAUIMapNotation@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82acb678 ??A?$TArray@PAUIMapNotation@@@@QAAAAPAUIMapNotation@@H@Z
// FUNCTION: SHH360 0x82acb6f0 ??$Destroy@PAPAUIMapNotation@@@opt@@YAXPAPAUIMapNotation@@0@Z
// FUNCTION: SHH360 0x82acb768 ??$UninitializedCopy@PAPAUIMapNotation@@PAPAU1@@opt@@YAXPAPAUIMapNotation@@00@Z
// FUNCTION: SHH360 0x82acb838 ??$Move@PAPAUIMapNotation@@PAPAU1@@opt@@YAXPAPAUIMapNotation@@00@Z
// FUNCTION: SHH360 0x82accaf0 ?GetRTTIName@TUIMapScript@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82accb10 ?GetRTTI@TUIMapScript@_UI@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x82acafc8 ?IsActive@TUIMapScript@_UI@@QBA_NXZ
// FUNCTION: SHH360 0x82acafd0 ?IsZoomedIn@TUIMapScript@_UI@@IBA_NXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x82acc418 ??$rtti_cast@UIMapNotation@@UIObject@@@@YAPAUIMapNotation@@AAU?$IInstancePtr@UIObject@@@@@Z
template IMapNotation* rtti_cast<IMapNotation, IObject>(IInstancePtr<IObject>&);
#endif
