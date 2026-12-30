#include "SHV_ISilentHillGuiManager.h"
#include <InstanceManager.h>
#include "SHV_UIScript.h"
#include "StdMem_Track.h"
enum { MANAGERFLAG_UNK400 = 0x400 };
#include "SHV_Main.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "CommandManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdOS/StdThreading.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/TFontManager.h"
#include "../../SrcCore/GCore/GObjects/IInteractiveMesh.h"
#include "SHV_ITip.h"
#include "SHV_SHELL_PopupMessage.h"
#include "StdPlatformGuard.h"
// GLOBAL: SHH 0x118f8650
static const char* g_AllFonts[] = { "shv_digital_font", "shv_fontcento01", "shv_font_japanese", 0 };
// GLOBAL: SHH 0x118f8660
static const char* g_NormalFonts[] = { "shv_digital_font", "shv_fontcento01", 0 };
// GLOBAL: SHH 0x118f866c
static const char* g_JapaneseFonts[] = { "shv_digital_font", "shv_font_japanese", 0 };
// GLOBAL: SHH 0x118f8678
static const char* g_AllLoadingScreenFonts[] = { "shv_fontcento01", "shv_font_japanese", 0 };
// GLOBAL: SHH 0x118f8684
static const char* g_NormalLoadingScreenFonts[] = { "shv_fontcento01", 0 };
// GLOBAL: SHH 0x118f868c
static const char* g_JapaneseLoadingScreenFonts[] = { "shv_font_japanese", 0 };

enum { RESOURCEFLAG_FONT_UNK2000 = 0x2000 };







































namespace _UI { INSTANCE_IMPLEMENT(ISilentHillUIManager, IUIManager) } // FUNCTION: SHH 0x10d53660 // FUNCTION: SHH 0x10d53670 // FUNCTION: SHH 0x10d53680 // FUNCTION: SHH 0x10d53690 // FUNCTION: SHH 0x10d536a0 // FUNCTION: SHH360 0x82a97788 // FUNCTION: SHH360 0x82a97798 // FUNCTION: SHH360 0x82a977a8 // FUNCTION: SHH360 0x82a977b0 // FUNCTION: SHH360 0x82a977c0

_UI::ISilentHillUIManager::ISilentHillUIManager() // FUNCTION: SHH 0x10d536e0 // FUNCTION: SHH360 0x82a99270
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK400;
	SetScriptInterface(CreateScriptInterface());
}


_UI::ISilentHillUIManager::~ISilentHillUIManager() // FUNCTION: SHH 0x10d53750 // FUNCTION: SHH360 0x82a977f0
{
}


_UI::TUIScriptInterface* _UI::ISilentHillUIManager::CreateScriptInterface() // FUNCTION: SHH 0x10d53770 // FUNCTION: SHH360 0x82a97828
{
	return new TUISilentHillScriptInterface(this);
}

const char* _UI::ISilentHillUIManager::GetSilentHillXMLFileName() // FUNCTION: SHH 0x10d537f0 // FUNCTION: SHH360 0x82a97890
{
	return "game.xml";
}


void _UI::ISilentHillUIManager::PreCache() // FUNCTION: SHH 0x10d53800 // FUNCTION: SHH360 0x82a99358
{
	PreCacheFonts();

	SetXMLFileName(GetSilentHillXMLFileName());
	IUIManager::PreCache();

	// The PC build calls the base precache twice.
	IUIManager::PreCache();
}
void _UI::ISilentHillUIManager::PreCacheForLevelSpecificSingleton() // FUNCTION: SHH 0x10d53880 // FUNCTION: SHH360 0x82a978a0
{
}



bool _UI::ISilentHillUIManager::Init() // FUNCTION: SHH 0x10d53890 // FUNCTION: SHH360 0x82a993b8
{
	if (m_xmlFileName.IsEmpty())
	{
		SetXMLFileName(GetSilentHillXMLFileName());
	}

	InitializeFonts();

	return IUIManager::Init();
}
#ifndef _XBOX
void _UI::ISilentHillUIManager::InitInLevel() // FUNCTION: SHH 0x10d53940
{
	bool bDisableWheel = false;
	char levelName[4];
	StrNCpy(levelName, *IStandard->base.pIF->pStaticParams->levelName, 3);
	levelName[3] = 0;
	if (StrICmp(levelName, "m15") == 0)
		bDisableWheel = true;
	if (bDisableWheel)
	{
		GetSilentHillUIScript()->CombatWheel_DisableWheel(true);
		GetSilentHillUIScript()->QuickInventory_DisableWheel(true);
	}
	IUIManager::InitInLevel();
}
#endif
void _UI::ISilentHillUIManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d539d0 // FUNCTION: SHH360 0x82a978a8
{
	if (TManager_SilentHill::GameMode() == GAMEMODE_Shell)
		return;
	IUIManager::Tick(params);
}


void _UI::ISilentHillUIManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10d53a00 // FUNCTION: SHH360 0x82a9a2d0
{
	if (TManager_SilentHill::GameMode() == GAMEMODE_Shell)
		return;

	if (!TGO::IsHUDEnabled())
	{
		GetSilentHillUIScript()->Subtitle_ForceRender();
		GetSilentHillUIScript()->PopupMessage_ForceRender();

#ifndef _XBOX
		IUIManager* pManager = IUIManager::Instance();
		if (pManager && pManager->GetScreenList())
		{
			TUIScreen* pScreen = pManager->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"));
			if (pScreen)
			{
				TUIScreenItem* pItem = pScreen->GetScreenItem("GamePaused_Title");
				if (pItem && pItem->IsVisible())
					pItem->Render();
			}
		}
#endif
	}

	IUIManager::RenderSetup(params);
}

void _UI::ISilentHillUIManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10d53b30 // FUNCTION: SHH360 0x82a978c0
{
	if (eEvent == IObject::MAPEVENT_PreStart)
	{
		TInteractiveMeshManager::GetSingleton()->m_pGuiManager = this;
	}
	else if (eEvent == IObject::MAPEVENT_Unload)
	{
		if (!IsInputEnabled())
			SetInputEnabled(true);

#ifndef _XBOX
		bool bDisableWheel = false;
		char levelName[4];
		StrNCpy(levelName, *IStandard->base.pIF->pStaticParams->levelName, 3);
		levelName[3] = 0;
		if (StrICmp(levelName, "m15") == 0)
			bDisableWheel = true;
		if (bDisableWheel)
		{
			GetSilentHillUIScript()->CombatWheel_DisableWheel(false);
			GetSilentHillUIScript()->QuickInventory_DisableWheel(false);
		}
#endif
		m_pScriptInterface->OnMapUnload();
	}

	IUIManager::Singleton_OnMapEvent(szMapName, eEvent, flags);
}

void _UI::ISilentHillUIManager::CleanupSingleton() // FUNCTION: SHH 0x10d53c20 // FUNCTION: SHH360 0x82a9a348
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}

void _UI::ISilentHillUIManager::PreCacheFonts() // FUNCTION: SHH 0x10d53c50 // FUNCTION: SHH360 0x82a97948
{
	for (unsigned int i = 0; g_AllFonts[i] != 0; ++i)
	{
		TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_TEXTURE, 0);
		if (pResource)
			pResource->m_flags |= RESOURCEFLAG_FONT_UNK2000;

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(g_AllFonts[i], RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_XML, 0);
		}
	}
}

void _UI::ISilentHillUIManager::InitializeFonts() // FUNCTION: SHH 0x10d53e50 // FUNCTION: SHH360 0x82a97a98
{
	if (!m_bFirstInit)
		return;

	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_JapaneseFonts[i]);
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_NormalFonts[i]);
	}
}

void _UI::ISilentHillUIManager::DestroyFonts() // FUNCTION: SHH 0x10d53ef0 // FUNCTION: SHH360 0x82a97b38
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_JapaneseFonts[i]));
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_NormalFonts[i]));
	}
}

_UI::TUIController* _UI::ISilentHillUIManager::ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d54020 // FUNCTION: SHH360 0x82a97c10
{
	if (StrICmp(name, STD_XBOX_ONLY(TUIControllerPopupMessageTrigger::XML_GetName()) STD_PC_ONLY("PopupMessageTrigger")) == 0) { TUIControllerPopupMessageTrigger* p = new TUIControllerPopupMessageTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, TUIControllerButtonIconChanger::XML_GetName()) == 0) { TUIControllerButtonIconChanger* p = new TUIControllerButtonIconChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomControllers(f, name, pParent, pScreen, bSerialize);
}

_UI::TUIScreenItem* _UI::ISilentHillUIManager::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d54180 // FUNCTION: SHH360 0x82a97d28
{
	if (StrICmp(name, TUITipScreenItem::XML_GetName()) == 0) { TUITipScreenItem* p = new TUITipScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomScreenItems(f, name, pParent, pScreen, bSerialize);
}
#ifdef _XBOX
void _UI::ISilentHillUIManager::TriggerTip(TIDString tidTip, float time, bool, COMMAND) // FUNCTION: SHH360 0x82a9a3d8
#else
void _UI::ISilentHillUIManager::TriggerTip(TIDString tidTip, float time, bool, unsigned char) // FUNCTION: SHH 0x10d54260
#endif
{
	GetSilentHillUIScript()->TextMessage_Queue(tidTip, TIDStringLiteral("White"), time, 1, 3, false);
}
bool _UI::ISilentHillUIManager::UntriggerTip(TIDString tidTip) // FUNCTION: SHH 0x10d54320 // FUNCTION: SHH360 0x82a9a4b0
{
	if (tidTip.IsEmpty())
		return false;
	GetSilentHillUIScript()->TextMessage_Remove(tidTip);
	return false;
}
void _UI::ISilentHillUIManager::TriggerText(TIDString tidText) // FUNCTION: SHH 0x10d543d0 // FUNCTION: SHH360 0x82a9a530
{
	GetSilentHillUIScript()->TextMessage_Queue(tidText, TIDStringLiteral("White"), -1.0f, 1, 3, false);
}

void _UI::ISilentHillUIManager::UntriggerText(TIDString tidText) // FUNCTION: SHH 0x10d54490 // FUNCTION: SHH360 0x82a9a600
{
	if (tidText.IsEmpty())
		return;

	GetSilentHillUIScript()->TextMessage_Remove(tidText);
}














_UI::TUISilentHillScriptInterface* _UI::ISilentHillUIManager::GetSilentHillUIScript() const // FUNCTION: SHH 0x10d54530 // The retail body inlines IUIManager::GetScriptInterface. // FUNCTION: SHH360 0x82a99b88
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillScriptInterface>(pScriptInterface);
}
bool _UI::ISilentHillUIManager::IsInspectionMeshActive() const // FUNCTION: SHH 0x10d54560 // FUNCTION: SHH360 0x82a99bf8
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)

		return pMesh->IsVisible();


	return false;
}

void _UI::ISilentHillUIManager::TriggerInspectionMesh(const TString& meshName) // FUNCTION: SHH 0x10d54610 // FUNCTION: SHH360 0x82a99cc0
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetMesh(meshName);
		pMesh->SetVisible(true);
	}
}

void _UI::ISilentHillUIManager::UntriggerInspectionMesh() // FUNCTION: SHH 0x10d546c0 // FUNCTION: SHH360 0x82a99d80
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetVisible(false);
		pMesh->Release();
	}
}

void _UI::ISilentHillUIManager::TriggerInspectionWeapon(const IWeapon* pWeapon, TIDString& glowName) // FUNCTION: SHH 0x10d54770 // FUNCTION: SHH360 0x82a99e50
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetWeapon(pWeapon, glowName);
		pMesh->SetVisible(true);
	}
}


void _UI::ISilentHillUIManager::SetInspectionMeshOrientation(int xRotation, int yRotation, int zRotation) // FUNCTION: SHH 0x10d54830 // FUNCTION: SHH360 0x82a99f18
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetXRotation(static_cast<float>(xRotation));
		pMesh->SetYRotation(static_cast<float>(yRotation));
		pMesh->SetZRotation(static_cast<float>(zRotation));
		pMesh->UpdateMesh(0.0f);
	}
}

void _UI::ISilentHillUIManager::SetInspectionMeshDepth(float depth) // FUNCTION: SHH 0x10d54910 // FUNCTION: SHH360 0x82a9a020
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		TVector position;
		pMesh->GetBasePosition(position);
		position.z = depth;
		pMesh->SetBasePosition(position);
		pMesh->UpdateMesh(0.0f);
	}
}

void _UI::ISilentHillUIManager::SetInspectionMeshOffset(TVector& offset) // FUNCTION: SHH 0x10d54a20 // FUNCTION: SHH360 0x82a9a120
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetBasePosition(offset);
		pMesh->UpdateMesh(0.0f);
	}
}


bool _UI::ISilentHillUIManager::IsHudScreenActive() const // FUNCTION: SHH 0x10d54af0 // FUNCTION: SHH360 0x82a97df0
{
	TUIScreen* pScreen = GetScreenList()->GetCurrentScreen();

	if (!pScreen)
		return false;

	if (pScreen->GetName() != TIDStringLiteral("HUD"))
		return false;

	return true;
}






namespace _UI { INSTANCE_IMPLEMENT(ISilentHillShellManager, IUIManager) } // FUNCTION: SHH 0x10d54c10 // FUNCTION: SHH 0x10d54c20 // FUNCTION: SHH 0x10d54c30 // FUNCTION: SHH 0x10d54c40 // FUNCTION: SHH 0x10d54c50 // FUNCTION: SHH360 0x82a97ec0 // FUNCTION: SHH360 0x82a97ed0 // FUNCTION: SHH360 0x82a97ee0 // FUNCTION: SHH360 0x82a97ee8 // FUNCTION: SHH360 0x82a97ef8

_UI::ISilentHillShellManager::ISilentHillShellManager() // FUNCTION: SHH 0x10d54c90 // FUNCTION: SHH360 0x82a99448
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK400;
	SetScriptInterface(CreateScriptInterface());
}


_UI::ISilentHillShellManager::~ISilentHillShellManager() // FUNCTION: SHH 0x10d54d00 // FUNCTION: SHH360 0x82a97f28
{
}


_UI::TUIScriptInterface* _UI::ISilentHillShellManager::CreateScriptInterface() // FUNCTION: SHH 0x10d54d20 // FUNCTION: SHH360 0x82a97f68
{
	return new TUISilentHillScriptInterface(this);
}

const char* _UI::ISilentHillShellManager::GetSilentHillXMLFileName() // FUNCTION: SHH 0x10d54da0 // FUNCTION: SHH360 0x82a97fd0
{
	return "shell.xml";
}

void _UI::ISilentHillShellManager::PreCache() // FUNCTION: SHH 0x10d54db0 // FUNCTION: SHH360 0x82a97fe0
{
}


void _UI::ISilentHillShellManager::PreCacheForLevelSpecificSingleton() // FUNCTION: SHH 0x10d54dc0 // FUNCTION: SHH360 0x82a97fe8
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;


	SetXMLFileName(GetSilentHillXMLFileName());
	IUIManager::PreCache();
}

bool _UI::ISilentHillShellManager::Init() // FUNCTION: SHH 0x10d54e40 // FUNCTION: SHH360 0x82a98050
{


	if (!m_pObjectTickData)
		m_pObjectTickData = new TObjectTickData;


	CreateUICamera();


	if (Mem_IsInLevelHeap())
		IUIManager::Init();

	return true;
}

void _UI::ISilentHillShellManager::InitInLevel() // FUNCTION: SHH 0x10d54ef0 // FUNCTION: SHH360 0x82a980d8
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::InitInLevel();
}


void _UI::ISilentHillShellManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d54f10 // FUNCTION: SHH360 0x82a980f0
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::Tick(params);
}


void _UI::ISilentHillShellManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10d54f40 // FUNCTION: SHH360 0x82a98108
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::RenderSetup(params);
}


void _UI::ISilentHillShellManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10d54f70 // FUNCTION: SHH360 0x82a99530
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;

	if (eEvent == IObject::MAPEVENT_PreStart)
	{
		if (m_xmlFileName.IsEmpty())
			SetXMLFileName(GetSilentHillXMLFileName());

		InitializeFonts();
	}
	else if (eEvent == IObject::MAPEVENT_PostStart)
	{
		for (int i = 0; i < 4; i++)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(TInputStreamId(i), true, true);
	}
	else if (eEvent == IObject::MAPEVENT_Unload)
	{
#ifdef _XBOX
		for (int i = 0; i < 4; i++)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(TInputStreamId(i), false, false);
#else
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ClearLockedInputStream();
#endif
	}


	IUIManager::Singleton_OnMapEvent(szMapName, eEvent, flags);
}

void _UI::ISilentHillShellManager::CleanupSingleton() // FUNCTION: SHH 0x10d55090 // FUNCTION: SHH360 0x82a9a680
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}

void _UI::ISilentHillShellManager::PreCacheFonts() // FUNCTION: SHH 0x10d550c0 // FUNCTION: SHH360 0x82a98120
{
	for (unsigned int i = 0; g_AllFonts[i] != 0; ++i)
	{
		TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_TEXTURE, 0);
		if (pResource)
			pResource->m_flags |= RESOURCEFLAG_FONT_UNK2000;

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(g_AllFonts[i], RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_XML, 0);
		}
	}
}

void _UI::ISilentHillShellManager::InitializeFonts() // FUNCTION: SHH 0x10d552c0 // FUNCTION: SHH360 0x82a98270
{
	if (!m_bFirstInit)
		return;

	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_JapaneseFonts[i]);
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_NormalFonts[i]);
	}
}

void _UI::ISilentHillShellManager::DestroyFonts() // FUNCTION: SHH 0x10d55360 // FUNCTION: SHH360 0x82a98310
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_JapaneseFonts[i]));
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_NormalFonts[i]));
	}
}

_UI::TUIController* _UI::ISilentHillShellManager::ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d55490 // FUNCTION: SHH360 0x82a983e8
{
	if (StrICmp(name, STD_XBOX_ONLY(TUIControllerPopupMessageTrigger::XML_GetName()) STD_PC_ONLY("PopupMessageTrigger")) == 0) { TUIControllerPopupMessageTrigger* p = new TUIControllerPopupMessageTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, TUIControllerButtonIconChanger::XML_GetName()) == 0) { TUIControllerButtonIconChanger* p = new TUIControllerButtonIconChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomControllers(f, name, pParent, pScreen, bSerialize);
}

_UI::TUIScreenItem* _UI::ISilentHillShellManager::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d555f0 // FUNCTION: SHH360 0x82a98500
{
	if (StrICmp(name, TUITipScreenItem::XML_GetName()) == 0) { TUITipScreenItem* p = new TUITipScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomScreenItems(f, name, pParent, pScreen, bSerialize);
}














_UI::TUISilentHillScriptInterface* _UI::ISilentHillShellManager::GetSilentHillUIScript() const // FUNCTION: SHH 0x10d556d0 // The retail body inlines IUIManager::GetScriptInterface. // FUNCTION: SHH360 0x82a9a1f0
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillScriptInterface>(pScriptInterface);
}
































namespace _UI { INSTANCE_IMPLEMENT(ISilentHillLoadingScreenManager, ILoadingScreenManager) } // FUNCTION: SHH 0x10d55700 // FUNCTION: SHH 0x10d55710 // FUNCTION: SHH 0x10d55720 // FUNCTION: SHH 0x10d55730 // FUNCTION: SHH 0x10d55740 // FUNCTION: SHH360 0x82a985d0 // FUNCTION: SHH360 0x82a985e0 // FUNCTION: SHH360 0x82a985f0 // FUNCTION: SHH360 0x82a985f8 // FUNCTION: SHH360 0x82a98608

_UI::ISilentHillLoadingScreenManager::ISilentHillLoadingScreenManager() // FUNCTION: SHH 0x10d55780 // FUNCTION: SHH360 0x82a99640
{
	SetScriptInterface(CreateScriptInterface());
}

_UI::ISilentHillLoadingScreenManager::~ISilentHillLoadingScreenManager() // FUNCTION: SHH 0x10d557e0 // FUNCTION: SHH360 0x82a98638
{
}


_UI::TUIScriptInterface* _UI::ISilentHillLoadingScreenManager::CreateScriptInterface() // FUNCTION: SHH 0x10d55800 // FUNCTION: SHH360 0x82a98670
{
	return new TUISilentHillLoadingScreenScriptInterface(this);
}

void _UI::ISilentHillLoadingScreenManager::PreCacheFonts() // FUNCTION: SHH 0x10d55880 // FUNCTION: SHH360 0x82a986d8
{
	for (unsigned int i = 0; g_AllLoadingScreenFonts[i] != 0; ++i)
	{
		TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(g_AllLoadingScreenFonts[i], RESOURCETYPE_TEXTURE, 0);
		if (pResource)
			pResource->m_flags |= RESOURCEFLAG_FONT_UNK2000;

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(g_AllLoadingScreenFonts[i], RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(g_AllLoadingScreenFonts[i], RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(g_AllLoadingScreenFonts[i], RESOURCETYPE_XML, 0);
		}
	}
}

void _UI::ISilentHillLoadingScreenManager::InitializeFonts() // FUNCTION: SHH 0x10d55a80 // FUNCTION: SHH360 0x82a98828
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_JapaneseLoadingScreenFonts[i]);
	}
	else
	{
		for (unsigned int i = 0; g_NormalLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_NormalLoadingScreenFonts[i]);
	}
}

void _UI::ISilentHillLoadingScreenManager::DestroyFonts() // FUNCTION: SHH 0x10d55b10 // FUNCTION: SHH360 0x82a988b8
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_JapaneseLoadingScreenFonts[i]));
	}
	else
	{
		for (unsigned int i = 0; g_NormalLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_NormalLoadingScreenFonts[i]));
	}
}

bool _UI::ISilentHillLoadingScreenManager::LoadingScreen_Init() // FUNCTION: SHH 0x10d55c40 // FUNCTION: SHH360 0x82a98990
{
	PreCacheFonts();
	InitializeFonts();

	return ILoadingScreenManager::LoadingScreen_Init();
}



void _UI::ISilentHillLoadingScreenManager::LoadingScreen_Disable() // FUNCTION: SHH 0x10d55c70 // FUNCTION: SHH360 0x82a9a710
{

	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
	{
		// Retail leaves this branch empty: pak creation skips the title-screen wait.
	}
	else
	{
		while (GetSilentHillLoadingScreenScript()->LoadingScreen_IsTitleScreenLoading())
		{
			Threading_Sleep(50.0f, true);
		}
	}

	ILoadingScreenManager::LoadingScreen_Disable();

}

void _UI::ISilentHillLoadingScreenManager::LoadingScreen_Destroy() // FUNCTION: SHH 0x10d55d10 // FUNCTION: SHH360 0x82a989d0
{
	DestroyFonts();
	ILoadingScreenManager::LoadingScreen_Destroy();
}


_UI::TUISilentHillLoadingScreenScriptInterface* _UI::ISilentHillLoadingScreenManager::GetSilentHillLoadingScreenScript() const // FUNCTION: SHH 0x10d55d30 // FUNCTION: SHH360 0x82a9a260
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillLoadingScreenScriptInterface>(pScriptInterface);
}




// FUNCTION: SHH 0x10d56850 ??_EISilentHillUIManager@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82a992f8
// FUNCTION: SHH 0x10d569d0 ??_GISilentHillShellManager@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82a994d0
// FUNCTION: SHH 0x10d56fb0 ??_G?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a98d68
// FUNCTION: SHH 0x10d57350 ??_E?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a98db8

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10d56c60 ?CreateInstance@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a98a50
template IInstance* TScriptDefTemplate<_UI::ISilentHillUIManager>::CreateInstance();
// FUNCTION: SHH 0x10d56de0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a99718
template TTypeInfoPrim TScriptDefTemplate<_UI::ISilentHillUIManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d56e10 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a99750
template IInstance* TScriptDefTemplate<_UI::ISilentHillUIManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d57000 ?CreateInstance@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a98b70
template IInstance* TScriptDefTemplate<_UI::ISilentHillShellManager>::CreateInstance();
// FUNCTION: SHH 0x10d57180 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a99848
template TTypeInfoPrim TScriptDefTemplate<_UI::ISilentHillShellManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d571b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a99880
template IInstance* TScriptDefTemplate<_UI::ISilentHillShellManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d56b80 ??$rtti_cast@UTUISilentHillScriptInterface@_UI@@@@YAPAUTUISilentHillScriptInterface@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a99aa8
template _UI::TUISilentHillScriptInterface* rtti_cast<_UI::TUISilentHillScriptInterface>(TRTTI*);

// FUNCTION: SHH 0x10d56bf0 ??$rtti_cast@UTUISilentHillLoadingScreenScriptInterface@_UI@@@@YAPAUTUISilentHillLoadingScreenScriptInterface@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82a99b18
template _UI::TUISilentHillLoadingScreenScriptInterface* rtti_cast<_UI::TUISilentHillLoadingScreenScriptInterface>(TRTTI*);

// FUNCTION: SHH 0x10d56b40 ??_GISilentHillLoadingScreenManager@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82a996b8
// FUNCTION: SHH 0x10d576f0 ??_E?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a98e08
// FUNCTION: SHH 0x10d573a0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a98c90
template IInstance* TScriptDefTemplate<_UI::ISilentHillLoadingScreenManager>::CreateInstance();
// FUNCTION: SHH 0x10d57520 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a99978
template TTypeInfoPrim TScriptDefTemplate<_UI::ISilentHillLoadingScreenManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d57550 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a999b0
template IInstance* TScriptDefTemplate<_UI::ISilentHillLoadingScreenManager>::CreateDefaultInstance();

// FUNCTION: SHH360 0x82a976f8 ?GetRTTIName@TUISilentHillScriptInterface@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82a97708 ?GetRTTIName@TUISilentHillLoadingScreenScriptInterface@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82a97728 ?GameMode@TManager_SilentHill@@SA?AW4EGameMode@@XZ
// FUNCTION: SHH360 0x82a97738 ?SetXRotation@TUIMeshScreenItem@_UI@@QAAXM@Z
// FUNCTION: SHH360 0x82a97740 ?SetYRotation@TUIMeshScreenItem@_UI@@QAAXM@Z
// FUNCTION: SHH360 0x82a97748 ?SetZRotation@TUIMeshScreenItem@_UI@@QAAXM@Z
// FUNCTION: SHH360 0x82a97750 ?XML_GetName@TUITipScreenItem@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82a97760 ?XML_GetName@TUIControllerButtonIconChanger@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82a97780 ??1?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAA@XZ
// FUNCTION: SHH360 0x82a97800 ?GetRTTIName@ISilentHillUIManager@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82a97eb8 ??1?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAA@XZ
// FUNCTION: SHH360 0x82a97f38 ?GetRTTIName@ISilentHillShellManager@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82a985c8 ??1?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAA@XZ
// FUNCTION: SHH360 0x82a98648 ?GetRTTIName@ISilentHillLoadingScreenManager@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82a98a08 ??0?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a98b28 ??0?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a98c48 ??0?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a98e58 ?GetRTTI@ISilentHillUIManager@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a98f90 ?GetRTTI@ISilentHillShellManager@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a990c8 ?GetRTTI@ISilentHillLoadingScreenManager@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a99200 ?GetRTTI@TUISilentHillScriptInterface@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a99238 ?GetRTTI@TUISilentHillLoadingScreenScriptInterface@_UI@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83196828 static ??__E__s_ISilentHillUIManagerScriptDef@_UI@@YAXXZ
// FUNCTION: SHH360 0x83196898 static ??__E__s_ISilentHillShellManagerScriptDef@_UI@@YAXXZ
// FUNCTION: SHH360 0x83196908 static ??__E__s_ISilentHillLoadingScreenManagerScriptDef@_UI@@YAXXZ
// FUNCTION: SHH360 0x832e04d0 static ??__F__s_ISilentHillUIManagerScriptDef@_UI@@YAXXZ
// FUNCTION: SHH360 0x832e04e0 static ??__F__s_ISilentHillShellManagerScriptDef@_UI@@YAXXZ
// FUNCTION: SHH360 0x832e04f0 static ??__F__s_ISilentHillLoadingScreenManagerScriptDef@_UI@@YAXXZ
// FUNCTION: SHH360 0x82a97770 ?XML_GetName@TUIControllerPopupMessageTrigger@_UI@@SAPBDXZ
