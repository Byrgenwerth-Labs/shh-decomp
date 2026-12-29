#include "ControllerCheatDisplay.h"
#include "StdDynArray.hpp"
#include "gameexec.h"
#include "Manager_Time.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GameInfoManager.h"
#include "StdMem_Track.h"
#include "GO.h"
#include "ICharacter.h"
#include "CommandManager.h"
// GLOBAL: SHH 0x11a72878
TControllerCheatDisplay* TControllerCheatDisplay::ms_pInstance;
// include: c:\slayer\pc\srccore\gcore
#include "InteractiveConsoleDebugDisplay.hpp"
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "ICameraControl.h"
#include "StdMathTrig.h"
static char* g_cameraDebugModes[4] = { "Camera Debug Mode Normal", "Camera Debug Mode SlayEd", "Camera Debug Mode Object Camera", 0 };
static CAMERA_DEBUG_MODES g_eCameraModes[3] = { CAMERA_DEBUG_MODE_NORMAL, CAMERA_DEBUG_MODE_SLAYED, CAMERA_DEBUG_MODE_OBJECT_CAM };

// TControllerCheatDisplay::~TControllerCheatDisplay
TControllerCheatDisplay::~TControllerCheatDisplay() // FUNCTION: SHH 0x10118470 // FUNCTION: SHH360 0x82261b68
{
	for (int i = 0; i < m_dCheats.Length(); i++)
	{
		delete m_dCheats.At(i).m_pCheat;
	}
}
void TControllerCheatDisplay::Tick() // FUNCTION: SHH 0x10118550 // FUNCTION: SHH360 0x822638c8
{
	if (!Instance()->CanDisplay())
	{
		((TConsoleWindow*)Instance()->m_hDbgWnd)->SetVisible(false);
		Instance()->m_bCanDisplay = true;
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pCharacter)
		{
			Instance()->m_playerInputStream = static_cast<TDebugInputStream>(pCharacter->QueryInputStreamId());
			Instance()->m_dInputStreams.Add(Instance()->m_playerInputStream);
#ifdef _XBOX
			Instance()->m_dInputStreams.Add(static_cast<INPUT_STREAM>(IStandard->base.pIF->pDynamicParams->inputstream));
#else
			Instance()->m_dInputStreams.Add((unsigned char&)IStandard->base.pIF->pDynamicParams->inputstream);
#endif
			Instance()->m_bLockInput = true;
		}
	}
	if (Instance()->m_bDoDisplay)
		return;
	if (Instance()->m_inputTimer > 0)
	{
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}
	else if (Instance()->m_inputTimer == 0)
	{
		Instance()->m_displayCommand.SetEnabled(true);
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}

	Instance()->DrawDebugInfoResetParams();

	if (Instance()->m_displayCommand.Held(true))
	{
		if (!((TConsoleWindow*)Instance()->m_hDbgWnd)->GetVisible())
		{
			((TConsoleWindow*)Instance()->m_hDbgWnd)->SetVisible(true);
		}
		else
		{
			Instance()->Show();
		}
		Instance()->m_bDoDisplay = true;
		Instance()->m_inputTimer = 10;
		Instance()->m_displayCommand.SetEnabled(false);
		return;
	}

	for (int i = Instance()->m_dCheats.Length() - 1; i >= 0; i--)
	{
		if ((Instance()->m_cheatModeFlags & Instance()->m_dCheats[i].m_flag) && Instance()->m_dCheats[i].m_pCheat->m_bTick)
		{
			Instance()->m_dCheats[i].m_pCheat->Tick();
		}
	}
}













bool TControllerCheatDisplay::Init() // FUNCTION: SHH 0x10118810 // FUNCTION: SHH360 0x822650a8
{
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;
	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	m_displayCommand.AddCommand(static_cast<TDebugCommand>(pGameInfoManager->m_CHEATWINDOW_Start1));
	m_displayCommand.AddCommand(static_cast<TDebugCommand>(pGameInfoManager->m_CHEATWINDOW_Start2));
	m_displayCommand.AddCommand(static_cast<TDebugCommand>(pGameInfoManager->m_CHEATWINDOW_Start3));
	m_displayCommand.AddCommand(static_cast<TDebugCommand>(pGameInfoManager->m_CHEATWINDOW_Start4));
	m_displayCommand.SetAndCommands(true);


	AddCheat(new TCameraCheatDisplay);
	AddCheat(new TPhysicsCheatDisplay);
	AddCheat(new TKillAllCheatDisplay);
	AddCheat(new TKillAllButNearestCheatDisplay);
	AddCheat(new TKillNearestCheatDisplay);
	AddCheat(new TGodModeCheatDisplay);
	AddCheat(new TPauseCheatDisplay);
	m_bInited = true;

	return true;
}


TControllerCheatDisplay* TControllerCheatDisplay::Instance() // FUNCTION: SHH 0x10118b10 // FUNCTION: SHH360 0x82261ca8
{
	if (!ms_pInstance)
	{
		ms_pInstance = new TControllerCheatDisplay;
		ms_pInstance->Init();
	}
	return ms_pInstance;
}

void TControllerCheatDisplay::AddCheat(TCheatDisplayEntry* pCheat) // FUNCTION: SHH 0x10118bb0 // FUNCTION: SHH360 0x82263b40
{
	ASSERT(!m_pJustExecutedCheat);
	TCheatDisplayEntryWithFlag newCheat;
	newCheat.m_pCheat = pCheat;

	if (!m_pMainGroup)
	{
		CreateMainGroup(0);
	}

	TI_C_D_D_ElementToggleFlags* pFlags = rtti_cast<TI_C_D_D_ElementToggleFlags>(m_pMainGroup->GetFocusElement());
	ASSERT(pFlags);

	newCheat.m_flag = 1 << pFlags->GetNumberOfFlags();

	if (pCheat->m_pCheatDisplay)
	{
		pCheat->m_pCheatDisplay->SetMasterDisplay(this);
	}

	newCheat.m_bOn = false;
	m_dCheats.Add(newCheat);

	pFlags->AddFlag(pCheat->m_name);
}

void TControllerCheatDisplay::CreateMainGroup(TI_C_D_D_ElementGroup* pMainGroup) // FUNCTION: SHH 0x10118cc0 // FUNCTION: SHH360 0x8225fa18
{
	TInteractiveConsoleDebugDisplay::CreateMainGroup(pMainGroup);
	TI_C_D_D_ElementToggleFlags* pFlags = new TI_C_D_D_ElementToggleFlags(this, TString("In Game Cheats"), m_cheatModeFlags);
	TI_C_D_D_ElementToggleFlags::SetStandardPrefixAndColor(pFlags);
	TI_C_D_D_ElementToggleFlags::SetStandardControllerInput(pFlags);
	m_pMainGroup->AddElement(pFlags);
}

void TControllerCheatDisplay::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x10118dd0 // FUNCTION: SHH360 0x82261d20
{
	ASSERT(m_visibilityLockCount >=0);

	if (!m_bDoDisplay)
	{
		DrawDebugInfoLines(rectangle, textExtent);
		DrawDebugInfoErrorMessages(rectangle, textExtent);
		return;
	}

	if (Instance()->m_inputTimer > 0)
	{
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}
	else if (Instance()->m_inputTimer == 0)
	{
		Instance()->m_displayCommand.SetEnabled(true);
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}

	if (m_displayCommand.Held(true))
	{
		if (m_pJustExecutedCheat)
		{
			m_pJustExecutedCheat->m_pCheat->EndDisplay();
			m_cheatModeFlags &= !m_pJustExecutedCheat->m_flag; // original quirk: logical ! instead of ~
			m_pJustExecutedCheat->m_bOn = false;
			if (m_pJustExecutedCheat->m_pCheat->m_bLockVisibility)
			{
				m_visibilityLockCount--;
			}
			m_pJustExecutedCheat = 0;
		}
		if (m_visibilityLockCount == 0)
		{
			((TConsoleWindow*)m_hDbgWnd)->SetVisible(false);
		}
		else
		{
			Hide();
		}
		m_bDoDisplay = false;
		Instance()->m_inputTimer = 10;
		Instance()->m_displayCommand.SetEnabled(false);
	}

	if (m_pJustExecutedCheat)
	{
		if (!m_pJustExecutedCheat->m_pCheat->ContinueDisplay() || !m_pJustExecutedCheat->m_pCheat->m_pCheatDisplay)
		{
			m_pJustExecutedCheat = 0;
			if (m_visibilityLockCount == 0)
			{
				((TConsoleWindow*)m_hDbgWnd)->SetVisible(false);
			}
			else
			{
				Hide();
			}
			m_bDoDisplay = false;
		}
		else
		{
			TInteractiveConsoleDebugDisplay::DrawDebugInfoResizeThis(rectangle, textExtent);
			TInteractiveConsoleDebugDisplay::DrawDebugInfoResetParams();
			m_pJustExecutedCheat->m_pCheat->m_pCheatDisplay->SetFocus(true);
			m_pJustExecutedCheat->m_pCheat->m_pCheatDisplay->Tick();
			TInteractiveConsoleDebugDisplay::DrawDebugInfoLines(rectangle, textExtent);
			TInteractiveConsoleDebugDisplay::DrawDebugInfoErrorMessages(rectangle, textExtent);
		}
		return;
	}

	TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);

	for (int i = m_dCheats.Length() - 1; i >= 0; i--)
	{
		if (!m_dCheats[i].m_bOn && (m_cheatModeFlags & m_dCheats[i].m_flag))
		{
			if (m_bIsMutualyExclusiveCheat)
			{
				ErrorMessage(TString("CURRENTLY ACTIVE CHEAT REQUIRES THAT NO OTHER CHEATS ARE ACTIVE"), 180);
				m_cheatModeFlags &= ~m_dCheats[i].m_flag;
			}
			else
			{
				m_pJustExecutedCheat = &m_dCheats[i];
				if (m_dCheats[i].m_pCheat->m_bMutualyExclusive)
				{
					m_bIsMutualyExclusiveCheat = true;
					m_cheatModeFlags = m_dCheats[i].m_flag;
					for (int j = m_dCheats.Length() - 1; j >= 0; j--)
					{
						if (m_dCheats[j].m_bOn)
						{
							m_dCheats[j].m_pCheat->EndDisplay();
							m_dCheats[j].m_bOn = false;
							m_cheatModeFlags &= ~m_dCheats[i].m_flag; // original quirk: indexes by i instead of j
						}
					}
					m_visibilityLockCount = 0;
				}
				if (m_dCheats[i].m_pCheat->Init())
				{
					m_dCheats[i].m_bOn = true;
					if (m_dCheats[i].m_pCheat->m_bLockVisibility)
					{
						m_visibilityLockCount++;
					}
				}
				else
				{
					m_cheatModeFlags &= ~m_dCheats[i].m_flag;
				}
			}
		}

		if (m_dCheats[i].m_bOn && !(m_cheatModeFlags & m_dCheats[i].m_flag))
		{
			if (m_dCheats[i].m_pCheat->m_bLockVisibility)
			{
				m_visibilityLockCount--;
			}
			m_bIsMutualyExclusiveCheat = false;
			m_dCheats[i].m_bOn = false;
			m_dCheats[i].m_pCheat->EndDisplay();
			m_cheatModeFlags &= ~m_dCheats[i].m_flag;
			if (m_visibilityLockCount == 0)
			{
				((TConsoleWindow*)m_hDbgWnd)->SetVisible(false);
			}
			else
			{
				Hide();
			}
			m_bDoDisplay = false;
		}
	}
}

























void TControllerCheatDisplay::DeleteCheats() // FUNCTION: SHH 0x101196c0 // FUNCTION: SHH360 0x822622c0
{
	for (int i = m_dCheats.Length() - 1; i >= 0; i--)
	{
		delete m_dCheats.At(i).m_pCheat;
	}
	m_dCheats.Clear();
}
// TControllerCheatDisplay::CanDisplay
bool TControllerCheatDisplay::CanDisplay() // FUNCTION: SHH 0x10119740 // FUNCTION: SHH360 0x8225fad8
{
	return m_bCanDisplay;
}
// TControllerCheatDisplay::IsPhysicsCheatActive
bool TControllerCheatDisplay::IsPhysicsCheatActive() // FUNCTION: SHH 0x10119760 // FUNCTION: SHH360 0x8225fae0
{
	return m_bPhysicsCheatActive;
}
// TCheatDisplayEntry::Init
bool TCheatDisplayEntry::Init() // FUNCTION: SHH 0x10119780 // FUNCTION: SHH360 0x8225fae8
{
	return false;
}
// TCheatDisplayEntry::Tick
void TCheatDisplayEntry::Tick() // FUNCTION: SHH 0x10119790 // FUNCTION: SHH360 0x8225faf0
{

}






// TCheatDisplayEntry::ContinueDisplay
bool TCheatDisplayEntry::ContinueDisplay() // FUNCTION: SHH 0x101197f0 // FUNCTION: SHH360 0x8225fb50
{
	return false;
}
// TCheatDisplayEntry::EndDisplay
void TCheatDisplayEntry::EndDisplay() // FUNCTION: SHH 0x10119800 // FUNCTION: SHH360 0x8225fb58
{


}

TCheatDisplayEntry::~TCheatDisplayEntry() // FUNCTION: SHH 0x10119810 // FUNCTION: SHH360 0x8225fb60
{
	if (m_pCheatDisplay)
		delete m_pCheatDisplay;


}
bool TCameraCheatDisplay::Init() // FUNCTION: SHH 0x101198a0 // FUNCTION: SHH360 0x82263410
{
	ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pCam)
	{
		pCam->Debug_SetLockDebugCameraChange(true);
		if (m_pInitEdit)
		{
			TI_C_D_D_Field* pField = new TI_C_D_D_FieldFloat(TControllerCheatDisplay::Instance(), TString("Camera Movement Speed"), pCam->m_MovementScale, 0.1f);
			m_pInitEdit->AddField(pField);
			pField = new TI_C_D_D_FieldFloat(TControllerCheatDisplay::Instance(), TString("Camera Rotation Speed"), pCam->m_RotationScale, 0.1f);
			m_pInitEdit->AddField(pField);
			m_pInitEdit = 0;
		}
	}
	return true;
}

TCameraCheatDisplay::TCameraCheatDisplay() // FUNCTION: SHH 0x10119a80 // FUNCTION: SHH360 0x82264390
	: m_eDebugMode(CAMERA_DEBUG_MODE_NORMAL), m_flags(1), m_bDrawCameraMenu(false), m_pCameraMenu(0),
	  m_bPauseGame(false), m_bIncrementLightComplexity(false), m_pInitEdit(0), m_cameraObjectIndex(0)
{
	m_bTick = true;
	TI_C_D_D_ElementToggleFlags* pFlags = new TI_C_D_D_ElementToggleFlags(TControllerCheatDisplay::Instance(), TString("CAMERA DEBUG MODES"), m_flags);
	TI_C_D_D_ElementToggleFlags::SetStandardControllerInput(pFlags);
	TI_C_D_D_ElementToggleFlags::SetStandardPrefixAndColor(pFlags);
	pFlags->SetMutuallyExclusive(true);
	for (int i = 0; g_cameraDebugModes[i] && i < CAMERA_DEBUG_MODE_MAX; i++)
	{
		pFlags->AddFlag(TString(g_cameraDebugModes[i]));
	}
	m_name.Set("Camera Cheat");
	m_pCameraMenu = new TI_C_D_D_ElementGroup(TControllerCheatDisplay::Instance(), TString("Camera Menu"));
	TI_C_D_D_ElementGroup::SetStandardControllerInput(m_pCameraMenu);
	TI_C_D_D_ElementGroup::SetStandardPrefixAndColor(m_pCameraMenu);
	m_pCameraMenu->SetIndent(0);
	m_pCameraMenu->AddElement(pFlags);

	TI_C_D_D_ElementToggle* toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Pause Game"), m_bPauseGame);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Wire Frame"), IStandard->base.pIF->pDynamicParams->conRenderOptions.wire);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Dynamic Lighting"), IStandard->base.pIF->pDynamicParams->conRenderOptions.lighting);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Physics"), IStandard->base.pIF->pDynamicParams->drawPhysics);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Sector Bound"), IStandard->base.pIF->pDynamicParams->conRenderOptions.sectorBounds);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Portals"), IStandard->base.pIF->pDynamicParams->conRenderOptions.portals);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Real Time Lights"), IStandard->base.pIF->pDynamicParams->conRenderOptions.lightFrustums);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	TI_C_D_D_ElementEdit* pEdit = new TCameraCheatDisplayEditElement(TControllerCheatDisplay::Instance());
	TI_C_D_D_ElementEdit::SetStandardControllerInput(pEdit);
	TI_C_D_D_ElementEdit::SetStandardPrefixAndColor(pEdit);

	TI_C_D_D_Field* pField = new TI_C_D_D_FieldUlong(TControllerCheatDisplay::Instance(), TString("Light Complexity"), IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity, 1);
	pEdit->AddField(pField);

	pField = new TI_C_D_D_FieldSlong(TControllerCheatDisplay::Instance(), TString("Object Camera Target Index"), m_cameraObjectIndex, 1);
	pEdit->AddField(pField);

	m_pInitEdit = pEdit;
	m_pCameraMenu->AddElement(pEdit);
	m_pCameraMenu->SetFocus(true);
	m_bLockVisibility = true;
	m_bMutualyExclusive = true;
}

void TCameraCheatDisplay::Tick() // FUNCTION: SHH 0x1011a7c0 // FUNCTION: SHH360 0x822623a8
{
	int oldCameraIndex = m_cameraObjectIndex;
	unsigned int oldFlags = m_flags;
	m_pCameraMenu->Tick();
	if (oldFlags != m_flags)
	{
		int i;
		for (i = 0; i < CAMERA_DEBUG_MODE_MAX; i++)
		{
			if ((1 << i) & m_flags)
			{
				m_eDebugMode = g_eCameraModes[i];
				ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
				if (pCam)
				{
					pCam->Debug_SetLockDebugCameraChange(false);
					pCam->Debug_SetCameraMode(m_eDebugMode);
					m_cameraObjectIndex = pCam->Debug_GetObjectCameraTarget();
				}
				else
				{
					TControllerCheatDisplay::Instance()->ErrorMessage(TString("CANT FIND CAMERA MANAGER"), 180);
				}
				break;
			}
		}
		if (i == CAMERA_DEBUG_MODE_MAX)
		{
			TControllerCheatDisplay::Instance()->ErrorMessage(TString("UNKNOWN CAMERA MODE GOING TO NORMAL"), 180);
			m_eDebugMode = CAMERA_DEBUG_MODE_NORMAL;
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam)
			{
				pCam->Debug_SetLockDebugCameraChange(false);
				pCam->Debug_SetCameraMode(m_eDebugMode);
				m_cameraObjectIndex = pCam->Debug_GetObjectCameraTarget();
			}
			else
			{
				TControllerCheatDisplay::Instance()->ErrorMessage(TString("CANT FIND CAMERA MANAGER"), 180);
			}
		}
	}
	if (oldCameraIndex != m_cameraObjectIndex)
	{
		ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
		if (pCam) pCam->Debug_UpdateObjectCameraTarget(m_cameraObjectIndex);
	}
	gGame->m_pManagerTime->SetFrozen(m_bPauseGame);
	IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity = MClamp((int)IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity, 0, 2);
}

TCameraCheatDisplay::~TCameraCheatDisplay() // FUNCTION: SHH 0x1011aa60 // FUNCTION: SHH360 0x8225fbc0
{
	m_pCameraMenu->DeleteAllElements();
	delete m_pCameraMenu;
}

TCameraCheatDisplay::TCameraCheatDisplayEditElement::TCameraCheatDisplayEditElement(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1011aaf0 // FUNCTION: SHH360 0x82263d00
	: TI_C_D_D_ElementEdit(pMaster), m_valueTickUpCommands(pMaster), m_valueTickDownCommands(pMaster)
{
#ifdef _XBOX
	DrawTitle(false);
	m_valueTickDownCommands.AddCommand(static_cast<COMMAND>(5));
	m_valueTickUpCommands.AddCommand(static_cast<COMMAND>(4));
#else
	m_bDrawParent = false;
	m_valueTickDownCommands.AddCommand(5);
	m_valueTickUpCommands.AddCommand(4);
#endif
}

void TCameraCheatDisplay::TCameraCheatDisplayEditElement::Tick() // FUNCTION: SHH 0x1011ac00 // FUNCTION: SHH360 0x822611e0
{
	TI_C_D_D_ElementEdit::Tick();
	if (m_valueTickDownCommands.On(false) && m_bFocus)
	{
		SetInputHasBeenUsed(true);
		ValueTickDownFocusElement();
	}
	else if (m_valueTickUpCommands.On(false) && m_bFocus)
	{
		SetInputHasBeenUsed(true);
		ValueTickUpFocusElement();
	}
}
bool TPhysicsCheatDisplay::Init() // FUNCTION: SHH 0x1011ac80 // FUNCTION: SHH360 0x82262690
{
	ICharacter* unk1 = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (unk1)
	{
		unk1->EnablePhysicsDebugMode(true);
#ifdef _XBOX
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(static_cast<INPUT_STREAM>(unk1->QueryInputStreamId()), true, true);
#else
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(unk1->QueryInputStreamId(), true, true);
#endif
		TControllerCheatDisplay::Instance()->m_bPhysicsCheatActive = true;
	}
	return true;
}
void TPhysicsCheatDisplay::EndDisplay() // FUNCTION: SHH 0x1011ace0 // FUNCTION: SHH360 0x82262748
{
	ICharacter* unk1 = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (unk1)
	{
		unk1->EnablePhysicsDebugMode(false);
#ifdef _XBOX
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(static_cast<INPUT_STREAM>(unk1->QueryInputStreamId()), false, true);
#else
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(unk1->QueryInputStreamId(), false, true);
#endif
		TControllerCheatDisplay::Instance()->m_bPhysicsCheatActive = false;
	}
}
TPhysicsCheatDisplay::TPhysicsCheatDisplay() // FUNCTION: SHH 0x1011ad40 // FUNCTION: SHH360 0x8225fc50
{
	m_name.Set("Physics Cheat");
}
bool TKillAllCheatDisplay::Init() // FUNCTION: SHH 0x1011ada0 // FUNCTION: SHH360 0x8225fd30
{
	gGame->KillAllVisibleCharacters();
	return false;
}
TKillAllCheatDisplay::TKillAllCheatDisplay() // FUNCTION: SHH 0x1011adc0 // FUNCTION: SHH360 0x8225fd60
{
	m_name.Set("Kill All");
}
TKillNearestCheatDisplay::TKillNearestCheatDisplay() // FUNCTION: SHH 0x1011ae20 // FUNCTION: SHH360 0x8225fe40
{
	m_name.Set("Kill Nearest Character");
}
bool TKillNearestCheatDisplay::Init() // FUNCTION: SHH 0x1011ae80 // FUNCTION: SHH360 0x8225ff20
{
	gGame->KillNearestCharacterToCamera(true);
	return false;
}

TKillAllButNearestCheatDisplay::TKillAllButNearestCheatDisplay() // FUNCTION: SHH 0x1011aea0 // FUNCTION: SHH360 0x8225ff50
{
	m_name.Set("Kill All But Nearest");
}

bool TKillAllButNearestCheatDisplay::Init() // FUNCTION: SHH 0x1011af00 // FUNCTION: SHH360 0x82260030
{
	gGame->KillAllButNearestCharacterToPlayer();
	return false;
}

TGodModeCheatDisplay::TGodModeCheatDisplay() // FUNCTION: SHH 0x1011af20 // FUNCTION: SHH360 0x82260060
{
	m_name.Set("God Mode");
}

bool TGodModeCheatDisplay::Init() // FUNCTION: SHH 0x1011af80 // FUNCTION: SHH360 0x82260140
{
	IStandard->base.pIF->pDynamicParams->godMode = true;
	return true;
}

void TGodModeCheatDisplay::EndDisplay() // FUNCTION: SHH 0x1011afa0 // FUNCTION: SHH360 0x82260160
{
	IStandard->base.pIF->pDynamicParams->godMode = false;
}

TPauseCheatDisplay::TPauseCheatDisplay() // FUNCTION: SHH 0x1011afc0 // FUNCTION: SHH360 0x82260180
{
	m_name.Set("Pause Game");
}

bool TPauseCheatDisplay::Init() // FUNCTION: SHH 0x1011b020 // FUNCTION: SHH360 0x82260260
{
	gGame->m_pManagerTime->SetFrozen(true);
	return true;
}

void TPauseCheatDisplay::EndDisplay() // FUNCTION: SHH 0x1011b040 // FUNCTION: SHH360 0x82260298
{
	gGame->m_pManagerTime->SetFrozen(false);
}
#include "StdRTTI.h"
struct TRTTI;

struct TI_C_D_D_Field;

// FUNCTION: SHH 0x1011c960 ?Contains@?$TArray@E@@QBE_NABE@Z
// FUNCTION: SHH 0x1011c9c0 ?Contains@?$TArray@H@@QBE_NABH@Z
// FUNCTION: SHH 0x1011ca20 ?Add@?$TArray@PAUTI_C_D_D_Field@@@@QAEHABQAUTI_C_D_D_Field@@@Z // FUNCTION: SHH360 0x82262ef8
// FUNCTION: SHH 0x1011d3b0 ?At@?$TArray@PAUTI_C_D_D_Field@@@@QAEAAPAUTI_C_D_D_Field@@H@Z // FUNCTION: SHH360 0x822603f0
// FUNCTION: SHH 0x1011d4a0 ?Expand@?$TArray@PAUTI_C_D_D_Field@@@@AAEXH@Z // FUNCTION: SHH360 0x82262890
// FUNCTION: SHH 0x1011d540 ?MoveToNewBuffer@?$TArray@PAUTI_C_D_D_Field@@@@AAEXXZ // FUNCTION: SHH360 0x82261430
// FUNCTION: SHH 0x1011d910 ?SetAllocLength@?$TArray@PAUTI_C_D_D_Field@@@@QAEXH@Z // FUNCTION: SHH360 0x822614f0
// FUNCTION: SHH 0x1011dac0 ?Allocate@?$TArray@PAUTI_C_D_D_Field@@@@CAPAPAUTI_C_D_D_Field@@H@Z // FUNCTION: SHH360 0x82260590
// FUNCTION: SHH 0x1011dda0 ?Erase@?$TArray@PAUTI_C_D_D_Field@@@@QAEXPAPAUTI_C_D_D_Field@@0@Z // FUNCTION: SHH360 0x82260e08

template bool TArray<unsigned char>::Contains(unsigned char const&)const ;
template bool TArray<int>::Contains(int const&)const ;
template int TArray<TI_C_D_D_Field*>::Add(TI_C_D_D_Field* const&);
template TI_C_D_D_Field*& TArray<TI_C_D_D_Field*>::At(int);
template void TArray<TI_C_D_D_Field*>::Expand(int);
template void TArray<TI_C_D_D_Field*>::MoveToNewBuffer();
template void TArray<TI_C_D_D_Field*>::SetAllocLength(int);
template TI_C_D_D_Field** TArray<TI_C_D_D_Field*>::Allocate(int);
template void TArray<TI_C_D_D_Field*>::Erase(TI_C_D_D_Field**, TI_C_D_D_Field**);

// FUNCTION: SHH 0x1011d250 ??$rtti_cast@UTI_C_D_D_ElementToggleFlags@@@@YAPAUTI_C_D_D_ElementToggleFlags@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82260b78
template TI_C_D_D_ElementToggleFlags* rtti_cast<TI_C_D_D_ElementToggleFlags>(TRTTI*);
TControllerCheatDisplay::TControllerCheatDisplay() // FUNCTION: SHH 0x10118380 // FUNCTION: SHH360 0x82261780
	: m_displayCommand(0), m_cheatModeFlags(0), m_bIsMutualyExclusiveCheat(false), m_inputTimer(-1),
	  m_pJustExecutedCheat(0), m_bCanDisplay(false), m_visibilityLockCount(0), m_bDoDisplay(false), m_bPhysicsCheatActive(false)
{
	m_displayCommand.SetMasterDisplay(this);
}

TCheatDisplayEntry::TCheatDisplayEntry() // FUNCTION: SHH 0x101197a0 // FUNCTION: SHH360 0x8225faf8
	: m_pCheatDisplay(0), m_bMutualyExclusive(false), m_bLockVisibility(false), m_bTick(false)
{
}

// FUNCTION: SHH 0x1011bc10 ?GetTypeInfo@TControllerCheatDisplay@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82261a68
// FUNCTION: SHH 0x1011bc40 ?IsTypeOf@TControllerCheatDisplay@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82261aa0
// FUNCTION: SHH 0x1011bcc0 ?IsTypeOf@TInteractiveConsoleDebugDisplay@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x822619a0
// FUNCTION: SHH 0x1011bd40 ?IsTypeOf@TConsoleDebugDisplay@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x822618d0
// FUNCTION: SHH 0x1011bde0 ?GetParentTypeInfo@TControllerCheatDisplay@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82261b30
// FUNCTION: SHH 0x1011be10 ?GetTypeName@TControllerCheatDisplay@@UAEPBDXZ // FUNCTION: SHH360 0x82261888
// FUNCTION: SHH 0x1011be30 ??_ETControllerCheatDisplay@@EAEPAXI@Z // FUNCTION: SHH360 0x82262ea8
// FUNCTION: SHH 0x1011c130 ??_ETCheatDisplayEntry@@UAEPAXI@Z // FUNCTION: SHH360 0x82260798

#include "GameInfoManager.h"
#include "StdSequenceOptimizers.hpp"

// FUNCTION: SHH 0x1011cb80 ??0?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAE@XZ // FUNCTION: SHH360 0x82260300
template TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::TArray();
// FUNCTION: SHH 0x1011cc00 ??1?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAE@XZ // FUNCTION: SHH360 0x822612b8
template TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::~TArray();
// FUNCTION: SHH 0x1011cd10 ?Clear@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEXXZ // FUNCTION: SHH360 0x82261330
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Clear();
// FUNCTION: SHH 0x1011cdb0 ?OnHeapSwitch@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAEXXZ // FUNCTION: SHH360 0x82260358
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::OnHeapSwitch();
// FUNCTION: SHH 0x1011cdf0 ?OnHeapReset@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAEXXZ // FUNCTION: SHH360 0x82261378
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::OnHeapReset();
// FUNCTION: SHH 0x1011ced0 ?Add@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEHABUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@Z // FUNCTION: SHH360 0x82263730
template int TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Add(TControllerCheatDisplay::TCheatDisplayEntryWithFlag const&);
// FUNCTION: SHH 0x1011d040 ??1?$TArray@UTGlobalCue@@@@UAE@XZ // FUNCTION: SHH360 0x82262fd8
template TArray<TGlobalCue>::~TArray();
// FUNCTION: SHH 0x1011d140 ?OnHeapSwitch@?$TArray@UTGlobalCue@@@@UAEXXZ // FUNCTION: SHH360 0x82263078
template void TArray<TGlobalCue>::OnHeapSwitch();
// FUNCTION: SHH 0x1011d180 ?OnHeapReset@?$TArray@UTGlobalCue@@@@UAEXXZ // FUNCTION: SHH360 0x82263098
template void TArray<TGlobalCue>::OnHeapReset();
// FUNCTION: SHH 0x1011d330 ??_G?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAEPAXI@Z // FUNCTION: SHH360 0x822613e0
// FUNCTION: SHH 0x1011d370 ??_E?$TArray@UTGlobalCue@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82263128
// FUNCTION: SHH 0x1011d5f0 ?At@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEAAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@H@Z // FUNCTION: SHH360 0x822604a8
// FUNCTION: SHH 0x1011d6e0 ?Expand@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@AAEXH@Z // FUNCTION: SHH360 0x822632c8
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Expand(int);
// FUNCTION: SHH 0x1011d780 ?MoveToNewBuffer@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@AAEXXZ // FUNCTION: SHH360 0x822629d0
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::MoveToNewBuffer();
// FUNCTION: SHH 0x1011d860 ??$Destroy@PAUTGlobalCue@@@opt@@YAXPAUTGlobalCue@@0@Z // FUNCTION: SHH360 0x82262a88
template void opt::Destroy<TGlobalCue*>(TGlobalCue*, TGlobalCue*);
// FUNCTION: SHH 0x1011db10 ?SetAllocLength@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEXH@Z // FUNCTION: SHH360 0x82262d28
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::SetAllocLength(int);
// FUNCTION: SHH 0x1011dd50 ?Allocate@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@CAPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@H@Z // FUNCTION: SHH360 0x822605f8
// FUNCTION: SHH 0x1011de80 ?Erase@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@0@Z // FUNCTION: SHH360 0x82260fa8
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Erase(TControllerCheatDisplay::TCheatDisplayEntryWithFlag*, TControllerCheatDisplay::TCheatDisplayEntryWithFlag*);
// FUNCTION: SHH 0x1011c7e0 ??_ETPhysicsCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x82260868
// FUNCTION: SHH 0x1011c820 ??_GTKillAllCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x822608e8
// FUNCTION: SHH 0x1011c860 ??_GTKillNearestCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x82260968
// FUNCTION: SHH 0x1011c8a0 ??_ETKillAllButNearestCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x822609e8
// FUNCTION: SHH 0x1011c8e0 ??_ETGodModeCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x82260a68
// FUNCTION: SHH 0x1011c920 ??_ETPauseCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x82260ae8

// FUNCTION: SHH 0x1011d2c0 ??$rtti_cast@UICameraControlManager@@@@YAPAUICameraControlManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82260be8
template ICameraControlManager* rtti_cast<ICameraControlManager>(TRTTI*);

// FUNCTION: SHH 0x1011bee0 ?GetSingleton@TGameInfoManager@@SAPAU1@XZ // FUNCTION: SHH360 0x82264318
// FUNCTION: SHH 0x1011bf70 ??1TGameInfoManager@@QAE@XZ // FUNCTION: SHH360 0x82263878
// FUNCTION: SHH 0x1011c020 ??1TGlobalAudioInfo@@QAE@XZ // FUNCTION: SHH360 0x8225f9e0
// FUNCTION: SHH 0x1011c090 ??1TGlobalAudioCues@@QAE@XZ // FUNCTION: SHH360 0x82263408
// FUNCTION: SHH 0x1011c230 ??_ETCameraCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x82260818
// FUNCTION: SHH 0x1011c5f0 ??_GTCameraCheatDisplayEditElement@TCameraCheatDisplay@@UAEPAXI@Z // FUNCTION: SHH360 0x822642b0
// FUNCTION: SHH 0x1011c400 ?IsTypeOf@TI_C_D_D_ElementEdit@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x822640e8
// FUNCTION: SHH 0x1011c480 ?IsTypeOf@TI_C_D_D_Element@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82264020
// FUNCTION: SHH 0x1011c500 ?IsTypeOf@TI_C_D_D_Base@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82263f50
// FUNCTION: SHH 0x1011bbd0 ?HasInputBeenUsed@TInteractiveConsoleDebugDisplay@@MBE_NXZ // FUNCTION: SHH360 0x82261868
// FUNCTION: SHH 0x1011bbf0 ?SetInputHasBeenUsed@TInteractiveConsoleDebugDisplay@@MAEX_N@Z // FUNCTION: SHH360 0x82261870
// FUNCTION: SHH 0x1011be70 ?AddCommand@TI_C_D_D_CommandList@@QAEXABE@Z
// FUNCTION: SHH 0x1011c0b0 ?AddFlag@TI_C_D_D_ElementToggleFlags@@QAEXABUTString@@@Z // FUNCTION: SHH360 0x82263810
// FUNCTION: SHH 0x1011c1d0 ?AddToGroup@TI_C_D_D_Base@@QAEXXZ // FUNCTION: SHH360 0x8225f898
// FUNCTION: SHH 0x1011c270 ?HasInputBeenUsed@TI_C_D_D_Base@@MBE_NXZ // FUNCTION: SHH360 0x82263dc0
// FUNCTION: SHH 0x1011c2d0 ?SetFocusPrefix@TI_C_D_D_Element@@UAEXABUTString@@@Z // FUNCTION: SHH360 0x82263e20
// FUNCTION: SHH 0x1011c310 ?SetIndent@TI_C_D_D_ElementEdit@@UAEXH@Z // FUNCTION: SHH360 0x82263e68
// FUNCTION: SHH 0x1011c690 ?SetInputHasBeenUsed@TI_C_D_D_Base@@IBEX_N@Z // FUNCTION: SHH360 0x8225f900
// FUNCTION: SHH 0x115bdbf0 ??__FsgManager@?1??GetSingleton@TGameInfoManager@@SAPAU1@XZ@YAXXZ // FUNCTION: SHH360 0x832ddc08

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8225f8f0 ?GetRTTIName@TI_C_D_D_ElementToggleFlags@@SAPBDXZ
// FUNCTION: SHH360 0x8225f970 ?SetEnabled@TI_C_D_D_CommandList@@QAAX_N@Z
// FUNCTION: SHH360 0x8225f978 ?SetAndCommands@TI_C_D_D_CommandList@@QAAX_N@Z
// FUNCTION: SHH360 0x8225f980 ?SetFocus@TI_C_D_D_Element@@QAAX_N@Z
// FUNCTION: SHH360 0x8225f9a8 ?SetIndent@TI_C_D_D_Element@@QAAXH@Z
// FUNCTION: SHH360 0x8225f9c8 ?SetMutuallyExclusive@TI_C_D_D_ElementToggleFlags@@QAAX_N@Z
// FUNCTION: SHH360 0x8225f9d0 ?GetRTTIName@ICameraControlManager@@SAPBDXZ
// FUNCTION: SHH360 0x8225fcd0 ??1TPhysicsCheatDisplay@@UAA@XZ
// FUNCTION: SHH360 0x8225fde0 ??1TKillAllCheatDisplay@@UAA@XZ
// FUNCTION: SHH360 0x8225fec0 ??1TKillNearestCheatDisplay@@UAA@XZ
// FUNCTION: SHH360 0x8225ffd0 ??1TKillAllButNearestCheatDisplay@@UAA@XZ
// FUNCTION: SHH360 0x822600e0 ??1TGodModeCheatDisplay@@UAA@XZ
// FUNCTION: SHH360 0x82260200 ??1TPauseCheatDisplay@@UAA@XZ
// FUNCTION: SHH360 0x822602f8 ?Length@?$TArray@PAUTI_C_D_D_Field@@@@QBAHXZ
// FUNCTION: SHH360 0x82260378 ?Length@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QBAHXZ
// FUNCTION: SHH360 0x82260380 ?Length@?$TArray@UTGlobalCue@@@@QBAHXZ
// FUNCTION: SHH360 0x82260398 ?IsPtrType@?$type_utils@PAUTI_C_D_D_Field@@@@SA_NXZ
// FUNCTION: SHH360 0x822603a0 ?IsInGlobalHeap@?$type_utils@PAUTI_C_D_D_Field@@@@SA_NPBUTI_C_D_D_Field@@@Z
// FUNCTION: SHH360 0x822603b8 ?IsPtrType@?$type_utils@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@SA_NXZ
// FUNCTION: SHH360 0x822603c0 ?IsInGlobalHeap@?$type_utils@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@SA_NABUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@Z
// FUNCTION: SHH360 0x822603d0 ?Begin@?$TArray@PAUTI_C_D_D_Field@@@@QAAPAPAUTI_C_D_D_Field@@XZ
// FUNCTION: SHH360 0x822603d8 ?End@?$TArray@PAUTI_C_D_D_Field@@@@QAAPAPAUTI_C_D_D_Field@@XZ
// FUNCTION: SHH360 0x82260480 ?Begin@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAAPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@XZ
// FUNCTION: SHH360 0x82260488 ?End@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAAPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@XZ
// FUNCTION: SHH360 0x82260538 ?Begin@?$TArray@UTGlobalCue@@@@QAAPAUTGlobalCue@@XZ
// FUNCTION: SHH360 0x82260540 ?End@?$TArray@UTGlobalCue@@@@QAAPAUTGlobalCue@@XZ
// FUNCTION: SHH360 0x822605b8 ??$DestroyOpt@PAPAUTI_C_D_D_Field@@@detail@opt@@YAXPAPAUTI_C_D_D_Field@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82260628 ??$DestroyOpt@PAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@detail@opt@@YAXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82260630 ??1TGlobalCue@@QAA@XZ
// FUNCTION: SHH360 0x82260668 ??$UninitializedCopyOpt@PAPAUTI_C_D_D_Field@@PAPAU1@@detail@opt@@YAXPAPAUTI_C_D_D_Field@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822606b0 ??$MoveOpt@PAUTI_C_D_D_Field@@@detail@opt@@YAXPAPAUTI_C_D_D_Field@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x822606f0 ??$placement_new@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@U12@@@YAPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@PAXABU01@@Z
// FUNCTION: SHH360 0x82260720 ?GetRTTI@TI_C_D_D_ElementToggleFlags@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82260758 ?GetNumberOfFlags@TI_C_D_D_ElementToggleFlags@@QBAHXZ
// FUNCTION: SHH360 0x82260760 ?GetRTTI@ICameraControlManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82260b68 ??A?$TArray@PAUTI_C_D_D_Field@@@@QAAAAPAUTI_C_D_D_Field@@H@Z
// FUNCTION: SHH360 0x82260b70 ??A?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAAAAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@H@Z
// FUNCTION: SHH360 0x82260c78 ??$Destroy@PAPAUTI_C_D_D_Field@@@opt@@YAXPAPAUTI_C_D_D_Field@@0@Z
// FUNCTION: SHH360 0x82260ca0 ??$Destroy@PAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@opt@@YAXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@0@Z
// FUNCTION: SHH360 0x82260d50 ??$UninitializedCopy@PAPAUTI_C_D_D_Field@@PAPAU1@@opt@@YAXPAPAUTI_C_D_D_Field@@00@Z
// FUNCTION: SHH360 0x82260d78 ??_GTGlobalCue@@QAAPAXI@Z
// FUNCTION: SHH360 0x82260eb0 ??$Move@PAPAUTI_C_D_D_Field@@PAPAU1@@opt@@YAXPAPAUTI_C_D_D_Field@@00@Z
// FUNCTION: SHH360 0x82261070 ??$UninitializedCopyOpt@PAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@PAU12@@detail@opt@@YAXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82261110 ??$MoveOpt@PAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@PAU12@@detail@opt@@YAXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82261638 ??$UninitializedCopy@PAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@PAU12@@opt@@YAXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@00@Z
// FUNCTION: SHH360 0x82261680 ??$DestroyOpt@PAUTGlobalCue@@@detail@opt@@YAXPAUTGlobalCue@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82261738 ??$Move@PAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@PAU12@@opt@@YAXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@00@Z
// FUNCTION: SHH360 0x82261858 ?GetRTTIName@TInteractiveConsoleDebugDisplay@@SAPBDXZ
// FUNCTION: SHH360 0x82261878 ?GetRTTIName@TControllerCheatDisplay@@SAPBDXZ
// FUNCTION: SHH360 0x82261898 ?GetRTTI@TConsoleDebugDisplay@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82261968 ?GetRTTI@TInteractiveConsoleDebugDisplay@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82261a30 ?GetRTTI@TControllerCheatDisplay@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82263d90 ?GetRTTIName@TI_C_D_D_Base@@SAPBDXZ
// FUNCTION: SHH360 0x82263da0 ?GetRTTIName@TI_C_D_D_Element@@SAPBDXZ
// FUNCTION: SHH360 0x82263db0 ?GetRTTIName@TI_C_D_D_ElementEdit@@SAPBDXZ
// FUNCTION: SHH360 0x82263eb8 ?GetRTTIName@TCameraCheatDisplayEditElement@TCameraCheatDisplay@@SAPBDXZ
// FUNCTION: SHH360 0x82263ed8 ??1TCameraCheatDisplayEditElement@TCameraCheatDisplay@@UAA@XZ
// FUNCTION: SHH360 0x82263f18 ?GetRTTI@TI_C_D_D_Base@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82263fe8 ?GetRTTI@TI_C_D_D_Element@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x822640b0 ?GetRTTI@TI_C_D_D_ElementEdit@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82264178 ?GetRTTI@TCameraCheatDisplayEditElement@TCameraCheatDisplay@@SA?AUTTypeInfoPrim@@XZ

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8225f9c0 ?DrawTitle@TI_C_D_D_ElementEdit@@QAAX_N@Z
// FUNCTION: SHH360 0x822602b0 ?Contains@?$TArray@W4COMMAND@@@@QBA_NABW4COMMAND@@@Z
// FUNCTION: SHH360 0x82260388 ?IsPtrType@?$type_utils@W4COMMAND@@@@SA_NXZ
// FUNCTION: SHH360 0x82260390 ?IsInGlobalHeap@?$type_utils@W4COMMAND@@@@SA_NABW4COMMAND@@@Z
// FUNCTION: SHH360 0x822603a8 ?IsPtrType@?$type_utils@W4INPUT_STREAM@@@@SA_NXZ
// FUNCTION: SHH360 0x822603b0 ?IsInGlobalHeap@?$type_utils@W4INPUT_STREAM@@@@SA_NABW4INPUT_STREAM@@@Z
// FUNCTION: SHH360 0x822603c8 ?Begin@?$TArray@W4COMMAND@@@@QAAPAW4COMMAND@@XZ
// FUNCTION: SHH360 0x82260478 ?Begin@?$TArray@W4INPUT_STREAM@@@@QAAPAW4INPUT_STREAM@@XZ
// FUNCTION: SHH360 0x82260558 ?Length@?$TArray@W4COMMAND@@@@QBAHXZ
// FUNCTION: SHH360 0x82260560 ?Allocate@?$TArray@W4COMMAND@@@@CAPAW4COMMAND@@H@Z
// FUNCTION: SHH360 0x82260588 ??$DestroyOpt@PAW4COMMAND@@@detail@opt@@YAXPAW4COMMAND@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822605c0 ?Length@?$TArray@W4INPUT_STREAM@@@@QBAHXZ
// FUNCTION: SHH360 0x822605c8 ?Allocate@?$TArray@W4INPUT_STREAM@@@@CAPAW4INPUT_STREAM@@H@Z
// FUNCTION: SHH360 0x822605f0 ??$DestroyOpt@PAW4INPUT_STREAM@@@detail@opt@@YAXPAW4INPUT_STREAM@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82260690 ??$placement_new@W4COMMAND@@W41@@@YAPAW4COMMAND@@PAXABW40@@Z
// FUNCTION: SHH360 0x822606d0 ??$placement_new@W4INPUT_STREAM@@W41@@@YAPAW4INPUT_STREAM@@PAXABW40@@Z
// FUNCTION: SHH360 0x82260c58 ?End@?$TArray@W4COMMAND@@@@QAAPAW4COMMAND@@XZ
// FUNCTION: SHH360 0x82260c70 ??$Destroy@PAW4COMMAND@@@opt@@YAXPAW4COMMAND@@0@Z
// FUNCTION: SHH360 0x82260c80 ?End@?$TArray@W4INPUT_STREAM@@@@QAAPAW4INPUT_STREAM@@XZ
// FUNCTION: SHH360 0x82260c98 ??$Destroy@PAW4INPUT_STREAM@@@opt@@YAXPAW4INPUT_STREAM@@0@Z
// FUNCTION: SHH360 0x82260ca8 ?Erase@?$TArray@W4COMMAND@@@@QAAXPAW4COMMAND@@0@Z
// FUNCTION: SHH360 0x82260dd8 ??$UninitializedCopyOpt@PAW4COMMAND@@PAW41@@detail@opt@@YAXPAW4COMMAND@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82260ed0 ?Erase@?$TArray@W4INPUT_STREAM@@@@QAAXPAW4INPUT_STREAM@@0@Z
// FUNCTION: SHH360 0x82260f78 ??$UninitializedCopyOpt@PAW4INPUT_STREAM@@PAW41@@detail@opt@@YAXPAW4INPUT_STREAM@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822610b0 ??$MoveOpt@PAW4COMMAND@@PAW41@@detail@opt@@YAXPAW4COMMAND@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822610e0 ??$MoveOpt@PAW4INPUT_STREAM@@PAW41@@detail@opt@@YAXPAW4INPUT_STREAM@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x822614c0 ??$UninitializedCopy@PAW4COMMAND@@PAW41@@opt@@YAXPAW4COMMAND@@00@Z
// FUNCTION: SHH360 0x82261608 ??$UninitializedCopy@PAW4INPUT_STREAM@@PAW41@@opt@@YAXPAW4INPUT_STREAM@@00@Z
// FUNCTION: SHH360 0x822616d8 ??$Move@PAW4COMMAND@@PAW41@@opt@@YAXPAW4COMMAND@@00@Z
// FUNCTION: SHH360 0x82261708 ??$Move@PAW4INPUT_STREAM@@PAW41@@opt@@YAXPAW4INPUT_STREAM@@00@Z
// FUNCTION: SHH360 0x822627f8 ?MoveToNewBuffer@?$TArray@W4COMMAND@@@@AAAXXZ
// FUNCTION: SHH360 0x82262938 ?MoveToNewBuffer@?$TArray@W4INPUT_STREAM@@@@AAAXXZ
// FUNCTION: SHH360 0x82262ab8 ?SetAllocLength@?$TArray@W4COMMAND@@@@QAAXH@Z
// FUNCTION: SHH360 0x82262bf0 ?SetAllocLength@?$TArray@W4INPUT_STREAM@@@@QAAXH@Z
// FUNCTION: SHH360 0x82263178 ?Expand@?$TArray@W4COMMAND@@@@AAAXH@Z
// FUNCTION: SHH360 0x82263220 ?Expand@?$TArray@W4INPUT_STREAM@@@@AAAXH@Z
// FUNCTION: SHH360 0x822635c0 ?Add@?$TArray@W4COMMAND@@@@QAAHABW4COMMAND@@@Z
// FUNCTION: SHH360 0x82263678 ?Add@?$TArray@W4INPUT_STREAM@@@@QAAHABW4INPUT_STREAM@@@Z
// FUNCTION: SHH360 0x82263c90 ?AddUnique@?$TArray@W4COMMAND@@@@QAAHABW4COMMAND@@@Z
// FUNCTION: SHH360 0x82263ce8 ?AddCommand@TI_C_D_D_CommandList@@QAAXABW4COMMAND@@@Z
// FUNCTION: SHH360 0x82261830 ?GetRTTIName@TConsoleDebugDisplay@@SAPBDXZ
