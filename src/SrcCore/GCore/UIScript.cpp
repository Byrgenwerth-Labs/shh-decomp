#include "UIScript.h"
#include "IInstancePtr.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GObjects/GO.h"
#include "StdSimple.h"
#include "IUIManager.h"
#include "StdMemory.h"


_UI::TUIScript::TUIScript(_UI::TUIScriptInterface* pScriptInterface) // FUNCTION: SHH 0x10896ac0 // FUNCTION: SHH360 0x827a3cb8
{
	m_pScriptInterface = pScriptInterface;
}




_UI::TUIScriptInterface::TUIScriptInterface(_UI::IUIManager* pManager) // FUNCTION: SHH 0x10896af0 // FUNCTION: SHH360 0x827a4e28
{
	m_pManager = pManager;
}

_UI::TUIScriptInterface::~TUIScriptInterface() // FUNCTION: SHH 0x10896b60 // FUNCTION: SHH360 0x827a5548
{
	DestroyScripts();
	m_pManager = 0;
}

void _UI::TUIScriptInterface::ReceiveEvent(int eEventType) // FUNCTION: SHH 0x10896bd0 // FUNCTION: SHH360 0x827a3db8
{
	switch (eEventType)
	{
	case UIEvent_Precache: PreCacheEvent(); break;
	case UIEvent_Init: InitEvent(); break;
	case UIEvent_InitInLevel: InitInLevelEvent(); break;
	case UIEvent_Tick: TickEvent(); break;
	case UIEvent_Render: RenderEvent(); break;
	}
}

void _UI::TUIScriptInterface::CleanupLevelData() // FUNCTION: SHH 0x10896c60 // FUNCTION: SHH360 0x827a5348
{
	for (int i = m_dScriptList.Length() - 1; i >= 0; --i)
	{
		TUIScript* pScript = m_dScriptList.At(i);
		if (pScript && !Mem_DataIsInGlobalHeap(pScript))
		{
			delete pScript;
			m_dScriptList.Remove(i);
		}
		else
		{
			// Retail invokes the cleanup callback on this path even for a null entry.
			pScript->CleanupLevelData();
		}
	}
}
void _UI::TUIScriptInterface::OnMapUnload() // FUNCTION: SHH 0x10896d10 // FUNCTION: SHH360 0x827a4348
{
	for (int i = m_dScriptList.Length() - 1; i >= 0; --i)
	{
		TUIScript* pScript = m_dScriptList.At(i);
		if (pScript)
			pScript->OnMapUnload();
	}
}



bool _UI::TUIScriptInterface::CallScript(TIDString scriptName, TIDString scriptMessage) // FUNCTION: SHH 0x10896d70 // FUNCTION: SHH360 0x827a4ff8
{

	TUIScript* pScript = GetScript(scriptName);

	if (pScript)
	{
		return pScript->Call(scriptMessage);
	}

	Log(TString("UIError: Called script not found"));


	return false;
}

_UI::TUIScript* _UI::TUIScriptInterface::GetScript(TIDString scriptName) const // FUNCTION: SHH 0x10896eb0 // FUNCTION: SHH360 0x827a4400
{
	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		if (m_dScriptList[i]->GetScriptName() == scriptName)
			return m_dScriptList[i];
	}

	return 0;
}

void _UI::TUIScriptInterface::DestroyScripts() // FUNCTION: SHH 0x10897010 // FUNCTION: SHH360 0x827a5460
{
	ClearAndDelete(m_dScriptList);
}

void _UI::TUIScriptInterface::AddScript(_UI::TUIScript* pScript) // FUNCTION: SHH 0x10897030 // FUNCTION: SHH360 0x827a55b0
{
	m_dScriptList.Add(pScript);
}

int _UI::TUIScriptInterface::GetPlayerInputStream() const // FUNCTION: SHH 0x10897050 // FUNCTION: SHH360 0x827a3e40
{
#ifdef _XBOX
	return IStandard->base.pIF->pDynamicParams->inputstream;
#else
	return static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
#endif
}

bool _UI::TUIScriptInterface::IsScreenActive(const char* screenName) const // FUNCTION: SHH 0x10897070 // The temporary identifier and its unwind data need byte verification. // FUNCTION: SHH360 0x827a4290
{
	return IsScreenActive(TIDStringLiteral(screenName));
}


bool _UI::TUIScriptInterface::IsScreenActive(TIDString screenName) const // FUNCTION: SHH 0x10897100 // FUNCTION: SHH360 0x827a3e58
{
	TUIScreen* pScreen = GetManager()->GetScreenList()->GetCurrentScreen();

	if (!pScreen)
		return false;

	return pScreen->GetName() == screenName;
}

void _UI::TUIScriptInterface::PreCacheEvent() // FUNCTION: SHH 0x10897220 // FUNCTION: SHH360 0x827a4588
{
	CreateScripts();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->PreCache();
	}
}

void _UI::TUIScriptInterface::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10897290 // FUNCTION: SHH360 0x827a4658
{
	CreateScripts();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->SerializePersistentData(archive);
	}
}

float _UI::TUIScriptInterface::GetElapsedTime() const // FUNCTION: SHH 0x10897300 // FUNCTION: SHH360 0x827a3f10
{
	return TGO::Time_GetTrueElapsed();
}

void _UI::TUIScriptInterface::InitEvent() // FUNCTION: SHH 0x10897310 // FUNCTION: SHH360 0x827a4730
{
	CreateScripts();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->Init();
	}
}

void _UI::TUIScriptInterface::InitInLevelEvent() // FUNCTION: SHH 0x10897380 // FUNCTION: SHH360 0x827a4800
{
	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->InitInLevel();
	}
}

void _UI::TUIScriptInterface::TickEvent() // FUNCTION: SHH 0x108973e0 // FUNCTION: SHH360 0x827a48c0
{
	float elapsed = GetElapsedTime();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->Tick(elapsed);
	}
}

void _UI::TUIScriptInterface::RenderEvent() // FUNCTION: SHH 0x10897450 // FUNCTION: SHH360 0x827a49a0
{
	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->Render();
	}
}



// FUNCTION: SHH 0x10897900 ??_ETUIScript@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x827a3d70
// FUNCTION: SHH 0x10897a80 ??_ETUIScriptInterface@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x827a55e0




namespace _UI { struct TUIScript; }

// FUNCTION: SHH 0x10897ac0 ??0?$TArray@PAUTUIScript@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x827a3f18
// FUNCTION: SHH 0x10897b40 ??1?$TArray@PAUTUIScript@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x827a4a60
// FUNCTION: SHH 0x10897c30 ?OnHeapSwitch@?$TArray@PAUTUIScript@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x827a3f70
// FUNCTION: SHH 0x10897c70 ?OnHeapReset@?$TArray@PAUTUIScript@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x827a4ad8
// FUNCTION: SHH 0x10897d30 ?Add@?$TArray@PAUTUIScript@_UI@@@@QAEHABQAUTUIScript@_UI@@@Z // FUNCTION: SHH360 0x827a5468
// FUNCTION: SHH 0x10897e90 ?Remove@?$TArray@PAUTUIScript@_UI@@@@QAE_NH@Z // FUNCTION: SHH360 0x827a50f0
// FUNCTION: SHH 0x10898000 ?Clear@?$TArray@PAUTUIScript@_UI@@@@QAEXXZ // FUNCTION: SHH360 0x827a4b90
// FUNCTION: SHH 0x10898080 ?At@?$TArray@PAUTUIScript@_UI@@@@QAEAAPAUTUIScript@_UI@@H@Z // FUNCTION: SHH360 0x827a3fc8
// FUNCTION: SHH 0x10898170 ?At@?$TArray@PAUTUIScript@_UI@@@@QBEABQAUTUIScript@_UI@@H@Z // FUNCTION: SHH360 0x827a4050
// FUNCTION: SHH 0x10898260 ?Erase@?$TArray@PAUTUIScript@_UI@@@@QAEXPAPAUTUIScript@_UI@@0@Z // FUNCTION: SHH360 0x827a4bd8
// FUNCTION: SHH 0x10898340 ?Expand@?$TArray@PAUTUIScript@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x827a52a0
// FUNCTION: SHH 0x108983e0 ?MoveToNewBuffer@?$TArray@PAUTUIScript@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x827a4c80
// FUNCTION: SHH 0x10898490 ?SetAllocLength@?$TArray@PAUTUIScript@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x827a4d10
// FUNCTION: SHH 0x10898640 ?Allocate@?$TArray@PAUTUIScript@_UI@@@@CAPAPAUTUIScript@_UI@@H@Z // FUNCTION: SHH360 0x827a40d8

template TArray<_UI::TUIScript*>::TArray();
template TArray<_UI::TUIScript*>::~TArray();
template void TArray<_UI::TUIScript*>::OnHeapSwitch();
template void TArray<_UI::TUIScript*>::OnHeapReset();
template int TArray<_UI::TUIScript*>::Add(_UI::TUIScript* const&);
template bool TArray<_UI::TUIScript*>::Remove(int);
template void TArray<_UI::TUIScript*>::Clear();
template _UI::TUIScript*& TArray<_UI::TUIScript*>::At(int);
template _UI::TUIScript* const& TArray<_UI::TUIScript*>::At(int)const ;
template void TArray<_UI::TUIScript*>::Erase(_UI::TUIScript**, _UI::TUIScript**);
template void TArray<_UI::TUIScript*>::Expand(int);
template void TArray<_UI::TUIScript*>::MoveToNewBuffer();
template void TArray<_UI::TUIScript*>::SetAllocLength(int);
template _UI::TUIScript** TArray<_UI::TUIScript*>::Allocate(int);
// FUNCTION: SHH 0x10897fc0 ??_G?$TArray@PAUTUIScript@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827a4b40

// FUNCTION: SHH 0x10897f00 ??$ClearAndDelete@U?$TArray@PAUTUIScript@_UI@@@@@@YAXAAU?$TArray@PAUTUIScript@_UI@@@@@Z // FUNCTION: SHH360 0x827a5150
template void ClearAndDelete<TArray<_UI::TUIScript*> >(TArray<_UI::TUIScript*>&);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x827a3f90 ?Length@?$TArray@PAUTUIScript@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x827a3f98 ?IsPtrType@?$type_utils@PAUTUIScript@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x827a3fa0 ?IsInGlobalHeap@?$type_utils@PAUTUIScript@_UI@@@@SA_NPBUTUIScript@_UI@@@Z
// FUNCTION: SHH360 0x827a3fa8 ?Begin@?$TArray@PAUTUIScript@_UI@@@@QAAPAPAUTUIScript@_UI@@XZ
// FUNCTION: SHH360 0x827a3fb0 ?End@?$TArray@PAUTUIScript@_UI@@@@QAAPAPAUTUIScript@_UI@@XZ
// FUNCTION: SHH360 0x827a4100 ??$DestroyOpt@PAPAUTUIScript@_UI@@@detail@opt@@YAXPAPAUTUIScript@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827a4108 ??$UninitializedCopyOpt@PAPAUTUIScript@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUIScript@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827a4130 ??$MoveOpt@PAUTUIScript@_UI@@@detail@opt@@YAXPAPAUTUIScript@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x827a42e8 ??A?$TArray@PAUTUIScript@_UI@@@@QAAAAPAUTUIScript@_UI@@H@Z
// FUNCTION: SHH360 0x827a42f0 ??A?$TArray@PAUTUIScript@_UI@@@@QBAABQAUTUIScript@_UI@@H@Z
// FUNCTION: SHH360 0x827a42f8 ??$Destroy@PAPAUTUIScript@_UI@@@opt@@YAXPAPAUTUIScript@_UI@@0@Z
// FUNCTION: SHH360 0x827a4300 ??$UninitializedCopy@PAPAUTUIScript@_UI@@PAPAU12@@opt@@YAXPAPAUTUIScript@_UI@@00@Z
// FUNCTION: SHH360 0x827a4328 ??$Move@PAPAUTUIScript@_UI@@PAPAU12@@opt@@YAXPAPAUTUIScript@_UI@@00@Z
