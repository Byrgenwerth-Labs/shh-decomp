// include: c:\slayer\pc
#include <slayer\stdglobal\StdGlobalResource.h>
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "UIControllers.h"
#include "UIScreenItems.h"
#include "TXMLPropertyFormatter.hpp"
#include "TOptionsList.h"
#include "StdMathTrig.h"
#include "StdDynArray.hpp"
#include <limits.h>
#include "IInstancePtr.hpp"
#include "GObjects/GO.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "bindstrings.h"
#include "MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "GObjects/DialogueEngine.h"
#include "GObjects/XMLSpecialFXManager.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
using namespace _UI;
_UI::TUIController::TUIController(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9460 // FUNCTION: SHH360 0x82724128
	: m_pScreen(pScreen), m_pParent(pParent)
{

}

_UI::TUIController::~TUIController() // FUNCTION: SHH 0x107e94e0 // FUNCTION: SHH360 0x827242e8
{
	ClearAndDelete(m_dChildren);
}

void _UI::TUIController::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e9560 // FUNCTION: SHH360 0x8272ba80
{
	TUIElement::XML_Serialize(f);
	f.XML_ElementInstanceList(TUIControllerSerializer(this, m_pScreen, m_pScreen->GetManager()), m_dChildren, INT_MAX);
	f.XML_ChildValueList("AdditionalTriggerItem", m_dAdditionalTriggerItemList);
}

void _UI::TUIController::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107e95f0 // FUNCTION: SHH360 0x8271d138
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDStringArray("AdditionalTriggerItems", m_dAdditionalTriggerItemList, 0);
}

void _UI::TUIController::PreCache() // FUNCTION: SHH 0x107e9640 // FUNCTION: SHH360 0x82720ac8
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->PreCache();
	}
}

void _UI::TUIController::Init() // FUNCTION: SHH 0x107e96a0 // FUNCTION: SHH360 0x82720b80
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Init();
	}
}

void _UI::TUIController::InitInLevel() // FUNCTION: SHH 0x107e9700 // FUNCTION: SHH360 0x82720c38
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->InitInLevel();
	}
}

void _UI::TUIController::Tick(float elapsed) // FUNCTION: SHH 0x107e9760 // FUNCTION: SHH360 0x82720cf0
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Tick(elapsed);
	}
}

_UI::TUIElement* _UI::TUIController::Find(const TIDString& name) // FUNCTION: SHH 0x107e97d0 // FUNCTION: SHH360 0x82720db8
{
	TUIElement* pElement = TUIElement::Find(name);
	if (pElement)
	{
		return pElement;
	}
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		pElement = m_dChildren[i]->Find(name);
		if (pElement)
		{
			return pElement;
		}
	}
	return 0;
}

void _UI::TUIController::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107e9860 // FUNCTION: SHH360 0x82720e90
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Trigger(this);
	}
	
	for (int i = 0, nItems = m_dAdditionalTriggerItemList.Length(); i < nItems; ++i)
	{
		GetScreen()->GetScreenList()->TriggerController(m_dAdditionalTriggerItemList[i], this);
	}









}

void _UI::TUIController::Untrigger() // FUNCTION: SHH 0x107e9920 // FUNCTION: SHH360 0x82720fd8
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Untrigger();
	}
	
	for (int i = 0, nItems = m_dAdditionalTriggerItemList.Length(); i < nItems; ++i)
	{
		GetScreen()->GetScreenList()->UntriggerController(m_dAdditionalTriggerItemList[i], this);
	}
}

void _UI::TUIController::GetChildren(TArray<_UI::TUIController *>& dChildren, bool bIncludeRoot) // FUNCTION: SHH 0x107e99e0 // FUNCTION: SHH360 0x8272a6d0
{
	int n = m_dChildren.Length();
	for (int i = 0; i < n; ++i)
	{
		m_dChildren[i]->GetChildren(dChildren, true);
	}
	if (bIncludeRoot)
		dChildren.Add(this);
}

TUIController* TUIController::GetChild(TIDString name) const // FUNCTION: SHH 0x107e9a50 // FUNCTION: SHH360 0x82721118
{
	int n = m_dChildren.Length();
	for (int i = 0; i < n; ++i)
	{
		if (m_dChildren[i]->GetName() == name)
			return m_dChildren[i];
	}
	return 0;


}





















































_UI::TUIControllerScriptTrigger::TUIControllerScriptTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9ba0 // FUNCTION: SHH360 0x82724348
	: TUIController(pParent, pScreen)
{
}

void _UI::TUIControllerScriptTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e9c10 // FUNCTION: SHH360 0x8272baf0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("ScriptFunctionName", m_scriptFunctionName);
	f.XML_Attr("ScriptMessage", m_scriptMessage);
}

void _UI::TUIControllerScriptTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107e9c60 // FUNCTION: SHH360 0x8271d190
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("ScriptFunctionName", m_scriptFunctionName, 0);
	aOptionsList.Opt_AddIDString("ScriptMessage", m_scriptMessage, 0);
}

void _UI::TUIControllerScriptTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107e9cd0 // FUNCTION: SHH360 0x82721298
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->GetManager()->TriggerScript(m_scriptFunctionName, m_scriptMessage);
}




_UI::TUIControllerConditionalTrigger::TUIControllerConditionalTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9d60 // FUNCTION: SHH360 0x82724570
	: TUIController(pParent, pScreen)
{
}

void _UI::TUIControllerConditionalTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e9df0 // FUNCTION: SHH360 0x8272bb88
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("ScriptFunctionName", m_scriptFunctionName);
	f.XML_Attr("ScriptMessage", m_scriptMessage);
	f.XML_Attr("TriggerOnSuccess", m_triggerOnSuccess);
	f.XML_Attr("TriggerOnFailure", m_triggerOnFailure);
}

void _UI::TUIControllerConditionalTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107e9e60 // FUNCTION: SHH360 0x8271d250
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("ScriptFunctionName", m_scriptFunctionName, 0);
	aOptionsList.Opt_AddIDString("TriggerOnSuccess", m_triggerOnSuccess, 0);
	aOptionsList.Opt_AddIDString("TriggerOnFailure", m_triggerOnFailure, 0);
}

void _UI::TUIControllerConditionalTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107e9f00 // FUNCTION: SHH360 0x82721300
{
	TUIController::Trigger(pCaller);
	
	if (GetScreen()->GetScreenList()->GetManager()->TriggerScript(m_scriptFunctionName, m_scriptMessage) == true)
	{
		GetScreen()->GetScreenList()->TriggerController(m_triggerOnSuccess, this);
	}
	else
	{
		GetScreen()->GetScreenList()->TriggerController(m_triggerOnFailure, this);
	}








}




_UI::TUIControllerScreenItemModifier::TUIControllerScreenItemModifier(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107e9fe0 // FUNCTION: SHH360 0x827247b8
	: TUIController(pParent, pScreen)
{
}

void _UI::TUIControllerScreenItemModifier::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea050 // FUNCTION: SHH360 0x8272bc48
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TargetScreenItem", m_targetScreenItemName);
}

void _UI::TUIControllerScreenItemModifier::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea090 // FUNCTION: SHH360 0x8271d340
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TargetScreenItem", m_targetScreenItemName, 0);
}

_UI::TUIScreenItem* _UI::TUIControllerScreenItemModifier::GetTargetScreenItem() const // FUNCTION: SHH 0x107ea0e0 // FUNCTION: SHH360 0x8271d3c8
{
	TUIScreenItem* pScreenItem = GetScreen()->GetScreenList()->GetScreenItem(GetTargetScreenItemName());
	if (pScreenItem)
		return pScreenItem;
	pScreenItem = GetScreen()->GetScreenItem(GetTargetScreenItemName());
	return pScreenItem;



}




_UI::TUIControllerComponent::TUIControllerComponent(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea1b0 // FUNCTION: SHH360 0x827249c0
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}

void _UI::TUIControllerComponent::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea1e0 // FUNCTION: SHH360 0x8272bcd0
{ TUIControllerScreenItemModifier::XML_Serialize(f); }



void _UI::TUIControllerComponent::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea200 // FUNCTION: SHH360 0x8271d470
{ TUIControllerScreenItemModifier::GetOptions(aOptionsList); }



void _UI::TUIControllerComponent::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ea220 // FUNCTION: SHH360 0x82721390
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		pScreenItem->AddComponent(this);
	}
}

void _UI::TUIControllerComponent::Untrigger() // FUNCTION: SHH 0x107ea260 // FUNCTION: SHH360 0x827213d8
{
	TUIController::Untrigger();
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		pScreenItem->RemoveComponent(this);
	}
}





_UI::TUIControllerTimer::TUIControllerTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea2a0 // FUNCTION: SHH360 0x82724c10
	: TUIControllerComponent(pParent, pScreen), m_originalTime(1.0f), m_timeRemaining(1.0f), m_bTriggered(false)
{
}

void _UI::TUIControllerTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea330 // FUNCTION: SHH360 0x8272bcd8
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("Time", m_originalTime);
	f.XML_Attr("TriggerWhenFinished", m_triggerWhenFinished);
}

void _UI::TUIControllerTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea380 // FUNCTION: SHH360 0x8271d478
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("Time", m_originalTime, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIDString("TriggerWhenFinished", m_triggerWhenFinished, 0);
}

void _UI::TUIControllerTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ea450 // FUNCTION: SHH360 0x82721420
{
	TUIControllerComponent::Trigger(pCaller);
	m_bTriggered = true;
	m_timeRemaining = m_originalTime;
}

void _UI::TUIControllerTimer::Untrigger() // FUNCTION: SHH 0x107ea480 // FUNCTION: SHH360 0x82721478
{
	TUIControllerComponent::Untrigger();
	m_bTriggered = false;
}

void _UI::TUIControllerTimer::Tick(float elapsed) // FUNCTION: SHH 0x107ea4a0 // FUNCTION: SHH360 0x827214c8
{
	TUIController::Tick(elapsed);
	
	if (!IsTriggered())
		return;
	
	m_timeRemaining -= elapsed;
	if (m_timeRemaining < 0.0f)
	{
		Untrigger();
		OnTimerFinished();
	}

}

void _UI::TUIControllerTimer::OnTimerFinished() // FUNCTION: SHH 0x107ea520 // FUNCTION: SHH360 0x8271d540
{ GetScreen()->GetScreenList()->TriggerController(m_triggerWhenFinished, this); }







_UI::TUIControllerRandomTimer::TUIControllerRandomTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea560 // FUNCTION: SHH360 0x82724e60
	: TUIControllerTimer(pParent, pScreen), m_minRandomTime(0.0f), m_maxRandomTime(1.0f)
{
}

void _UI::TUIControllerRandomTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea5b0 // FUNCTION: SHH360 0x8272bd38
{
	TUIControllerTimer::XML_Serialize(f);
	f.XML_Attr("MinTime", m_minRandomTime);
	f.XML_Attr("MaxTime", m_maxRandomTime);
}

void _UI::TUIControllerRandomTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea600 // FUNCTION: SHH360 0x8271d558
{
	TUIControllerTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("MinTime", m_minRandomTime, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("MaxTime", m_maxRandomTime, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerRandomTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ea710 // FUNCTION: SHH360 0x82721568
{
	TUIControllerTimer::Trigger(pCaller);
	SetTimeRemaining(TGO::Rand(m_maxRandomTime - m_minRandomTime) + m_minRandomTime);
}





_UI::TUIControllerInterpolationTimer::TUIControllerInterpolationTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea770 // FUNCTION: SHH360 0x82725068
	: TUIControllerTimer(pParent, pScreen), m_eInterpolationType(UIInterpolation_Linear)
{
}

void _UI::TUIControllerInterpolationTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ea7b0 // FUNCTION: SHH360 0x8272bdc0
{
	TUIControllerTimer::XML_Serialize(f);
	f.XML_EnumAttr("Movement", reinterpret_cast<int&>(m_eInterpolationType), UI_INTERPOLATION_TYPES);
	f.XML_EnumAttr("Transition", reinterpret_cast<int&>(m_eInterpolationType), UI_INTERPOLATION_TYPES);
	f.XML_EnumAttr("Interpolation", reinterpret_cast<int&>(m_eInterpolationType), UI_INTERPOLATION_TYPES);
}

void _UI::TUIControllerInterpolationTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ea820 // FUNCTION: SHH360 0x8271d640
{ TUIControllerTimer::GetOptions(aOptionsList); }



void _UI::TUIControllerInterpolationTimer::Tick(float elapsed) // FUNCTION: SHH 0x107ea840 // FUNCTION: SHH360 0x827215d8
{
	TUIControllerTimer::Tick(elapsed);
	if (!IsTriggered())
		return;
	float timePercentage = GetElapsedPercent();
	switch (m_eInterpolationType)
	{
	case UIInterpolation_Linear:
		InterpolateValue(timePercentage);
		break;
	case UIInterpolation_Sinewave:
		InterpolateValue(MSin(timePercentage * 1.5707964f));
		break;
	case UIInterpolation_Exponential:
		InterpolateValue(timePercentage * timePercentage);
		break;
	case UIInterpolation_Logarithmic:
#ifdef _XBOX
		InterpolateValue(MLog(timePercentage * 10.0f));
#else
		InterpolateValue(logf(timePercentage * 10.0f));
#endif
		break;
	}
}
_UI::TUIControllerAlphaTimer::TUIControllerAlphaTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ea990 // FUNCTION: SHH360 0x82725248
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startAlpha(0.0f), m_endAlpha(0.0f), m_currentAlpha(1.0f), m_bSetAlphaWhenStarted(false), m_bSetAlphaWhenFinished(false), m_bSetVisibleWhenStarted(false), m_bSetInvisibleWhenFinished(false)
{
}

void _UI::TUIControllerAlphaTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eaa20 // FUNCTION: SHH360 0x8272be60
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartAlpha", m_startAlpha);
	f.XML_Attr("EndAlpha", m_endAlpha);
	f.XML_Attr("SetAlphaWhenStarted", m_bSetAlphaWhenStarted);
	f.XML_Attr("SetAlphaWhenFinished", m_bSetAlphaWhenFinished);
	f.XML_Attr("SetVisibleWhenStarted", m_bSetVisibleWhenStarted);
	f.XML_Attr("SetInvisibleWhenFinished", m_bSetInvisibleWhenFinished);
}

void _UI::TUIControllerAlphaTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eaad0 // FUNCTION: SHH360 0x8271d648
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartAlpha", m_startAlpha, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndAlpha", m_endAlpha, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerAlphaTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eabe0 // FUNCTION: SHH360 0x827216b8
{
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		if (m_bSetAlphaWhenStarted)
			pScreenItem->SetBaseAlpha(m_endAlpha);
		if (m_bSetVisibleWhenStarted)
			pScreenItem->SetVisible(true);
	}
	m_currentAlpha = m_startAlpha;
	TUIControllerTimer::Trigger(pCaller);




}

void _UI::TUIControllerAlphaTimer::Untrigger() // FUNCTION: SHH 0x107eac60 // FUNCTION: SHH360 0x82721750
{
	m_currentAlpha = m_endAlpha;
	TUIControllerTimer::Untrigger();
}

void _UI::TUIControllerAlphaTimer::AdjustAlpha(float& alpha) // FUNCTION: SHH 0x107eac90 // FUNCTION: SHH360 0x8271d730
{
	alpha *= m_currentAlpha;
}

void _UI::TUIControllerAlphaTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eacc0 // FUNCTION: SHH360 0x8271d748
{
	m_currentAlpha = m_startAlpha + (m_endAlpha - m_startAlpha) * percentage;
}

void _UI::TUIControllerAlphaTimer::OnTimerFinished() // FUNCTION: SHH 0x107ead10 // FUNCTION: SHH360 0x8271d760
{
	TUIScreenItem* pScreenItem = GetTargetScreenItem();
	if (pScreenItem)
	{
		if (m_bSetAlphaWhenFinished)
			pScreenItem->SetBaseAlpha(m_endAlpha);
		if (m_bSetInvisibleWhenFinished)
			pScreenItem->SetVisible(false);
	}
	TUIControllerTimer::OnTimerFinished();



}





_UI::TUIControllerMovementTimer::TUIControllerMovementTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ead80 // FUNCTION: SHH360 0x82725428
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startOffset(0.0f, 0.0f, 0.0f), m_endOffset(0.0f, 0.0f, 0.0f)
{
}

void _UI::TUIControllerMovementTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eae20 // FUNCTION: SHH360 0x8272bf10
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartPositionX", m_startOffset.x);
	f.XML_Attr("StartPositionY", m_startOffset.y);
	f.XML_Attr("StartPositionZ", m_startOffset.z);
	f.XML_Attr("EndPositionX", m_endOffset.x);
	f.XML_Attr("EndPositionY", m_endOffset.y);
	f.XML_Attr("EndPositionZ", m_endOffset.z);
}

void _UI::TUIControllerMovementTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eaed0 // FUNCTION: SHH360 0x8271d7e0
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartPositionX", m_startOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("StartPositionY", m_startOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("StartPositionZ", m_startOffset.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndPositionX", m_endOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndPositionY", m_endOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndPositionZ", m_endOffset.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerMovementTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eb180 // FUNCTION: SHH360 0x827217a8
{
	m_currentOffset = m_startOffset;
	TUIControllerTimer::Trigger(pCaller);
}

void _UI::TUIControllerMovementTimer::Untrigger() // FUNCTION: SHH 0x107eb1c0 // FUNCTION: SHH360 0x82721818
{
	m_currentOffset = m_endOffset;
	TUIControllerTimer::Untrigger();
}

void _UI::TUIControllerMovementTimer::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107eb200 // FUNCTION: SHH360 0x8271da08
{
	position += m_currentOffset;
}

void _UI::TUIControllerMovementTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eb220 // FUNCTION: SHH360 0x82720158
{
	m_currentOffset = m_startOffset + (m_endOffset - m_startOffset) * percentage;
}










_UI::TUIControllerScaleTimer::TUIControllerScaleTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eb2a0 // FUNCTION: SHH360 0x827255f8
	: TUIControllerInterpolationTimer(pParent, pScreen), globalStartScale(0.0f), globalEndScale(0.0f), m_startScaleX(1.0f), m_startScaleY(1.0f), m_endScaleX(1.0f), m_endScaleY(1.0f), m_bSetStartScaleWhenStarted(false), m_bSetEndScaleWhenFinished(false)
{
}

void _UI::TUIControllerScaleTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eb350 // FUNCTION: SHH360 0x8272bfc0
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartScale", globalStartScale);
	f.XML_Attr("EndScale", globalEndScale);
	if (f.XML_IsReading())
	{
		if (globalStartScale != 0.0f)
		{
			m_startScaleX = globalStartScale;
			m_startScaleY = globalStartScale;
		}
		if (globalEndScale != 0.0f)
		{
			m_endScaleX = globalEndScale;
			m_endScaleY = globalEndScale;
		}
	}
	f.XML_Attr("StartScaleX", m_startScaleX);
	f.XML_Attr("EndScaleX", m_endScaleX);
	f.XML_Attr("StartScaleY", m_startScaleY);
	f.XML_Attr("EndScaleY", m_endScaleY);
	f.XML_Attr("SetWhenFinished", m_bSetEndScaleWhenFinished);
	f.XML_Attr("SetWhenStarted", m_bSetStartScaleWhenStarted);
}









void _UI::TUIControllerScaleTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eb4d0 // FUNCTION: SHH360 0x8271da40
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartScale", m_startScaleX, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndScale", m_endScaleX, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerScaleTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eb5e0 // FUNCTION: SHH360 0x82721880
{
	if (m_bSetStartScaleWhenStarted)
	{
		TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
		if (pText)
		{
			pText->SetHeightScale(m_endScaleY);
			pText->SetWidthScale(m_endScaleX);
		}
		else
		{
			TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
			if (pTexture)
			{
				pTexture->SetHeightScale(m_endScaleY);
				pTexture->SetWidthScale(m_endScaleX);
			}
		}
	}
	m_currentScaleX = m_startScaleX;
	m_currentScaleY = m_startScaleX;
	TUIControllerTimer::Trigger(pCaller);




}

void _UI::TUIControllerScaleTimer::Untrigger() // FUNCTION: SHH 0x107eb6f0 // FUNCTION: SHH360 0x82721948
{
	m_currentScaleX = m_endScaleX;
	m_currentScaleY = m_endScaleY;
	TUIControllerTimer::Untrigger();

}

void _UI::TUIControllerScaleTimer::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107eb730 // FUNCTION: SHH360 0x8271db28
{
	xScale *= m_currentScaleX;
	yScale *= m_currentScaleY;
}

void _UI::TUIControllerScaleTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eb780 // FUNCTION: SHH360 0x8271db50
{
	m_currentScaleX = m_startScaleX + (m_endScaleX - m_startScaleX) * percentage;
	m_currentScaleY = m_startScaleY + (m_endScaleY - m_startScaleY) * percentage;
}

void _UI::TUIControllerScaleTimer::OnTimerFinished() // FUNCTION: SHH 0x107eb810 // FUNCTION: SHH360 0x827219a8
{
	TUIControllerTimer::OnTimerFinished();
	if (m_bSetEndScaleWhenFinished)
	{
		TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
		if (pText)
		{
			pText->SetHeightScale(m_endScaleY);
			pText->SetWidthScale(m_endScaleX);
		}
		else
		{
			TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
			if (pTexture)
			{
				pTexture->SetHeightScale(m_endScaleY);
				pTexture->SetWidthScale(m_endScaleX);
			}
		}
	}



}





_UI::TUIControllerRotationTimer::TUIControllerRotationTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eb8f0 // FUNCTION: SHH360 0x827257d8
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startRotation(0), m_endRotation(360)
{
}

void _UI::TUIControllerRotationTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eb940 // FUNCTION: SHH360 0x8272c0e0
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartRotation", m_startRotation);
	f.XML_Attr("EndRotation", m_endRotation);
}

void _UI::TUIControllerRotationTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eb990 // FUNCTION: SHH360 0x8271db80
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddInteger("StartRotation", m_startRotation, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("EndRotation", m_endRotation, -2147483646, 2147483647, 0);
}

void _UI::TUIControllerRotationTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eba20 // FUNCTION: SHH360 0x82721a50
{
	m_currentRotation = m_startRotation;
	TUIControllerTimer::Trigger(pCaller);
}

void _UI::TUIControllerRotationTimer::Untrigger() // FUNCTION: SHH 0x107eba50 // FUNCTION: SHH360 0x82721ab0
{
	TUIControllerTimer::Untrigger();
}

void _UI::TUIControllerRotationTimer::AdjustRotation(int& rotation) // FUNCTION: SHH 0x107eba70 // FUNCTION: SHH360 0x8271dc28
{
	rotation += m_currentRotation;
}

void _UI::TUIControllerRotationTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107eba90 // FUNCTION: SHH360 0x8271dc40
{
	m_currentRotation = static_cast<int>(m_startRotation + (m_endRotation - m_startRotation) * percentage);
}





_UI::TUIControllerLerpTimer::TUIControllerLerpTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ebae0 // FUNCTION: SHH360 0x82725998
	: TUIControllerInterpolationTimer(pParent, pScreen), m_startLerp(0.0f), m_endLerp(1.0f)
{
}

void _UI::TUIControllerLerpTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ebb30 // FUNCTION: SHH360 0x8272c140
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartLerp", m_startLerp);
	f.XML_Attr("EndLerp", m_endLerp);
}

void _UI::TUIControllerLerpTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ebb80 // FUNCTION: SHH360 0x8271dc88
{
	TUIControllerInterpolationTimer::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("StartLerp", m_startLerp, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("EndLerp", m_endLerp, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerLerpTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ebc90 // FUNCTION: SHH360 0x82721b00
{
	m_currentLerp = m_startLerp;
	TUIControllerTimer::Trigger(pCaller);
}

void _UI::TUIControllerLerpTimer::Untrigger() // FUNCTION: SHH 0x107ebcc0 // FUNCTION: SHH360 0x82721b60
{
	m_currentLerp = m_endLerp;
	TUIControllerTimer::Untrigger();
}

void _UI::TUIControllerLerpTimer::AdjustLerp(float& lerpPercent) // FUNCTION: SHH 0x107ebcf0 // FUNCTION: SHH360 0x8271dd70
{
	lerpPercent = m_currentLerp;
}

void _UI::TUIControllerLerpTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107ebd10 // FUNCTION: SHH360 0x8271dd80
{
	m_currentLerp = m_startLerp + (m_endLerp - m_startLerp) * percentage;
}





_UI::TUIControllerColorTimer::TUIControllerColorTimer(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ebd60 // FUNCTION: SHH360 0x82725b60
	: TUIControllerInterpolationTimer(pParent, pScreen), m_bSetColorWhenFinished(false)
{
}

void _UI::TUIControllerColorTimer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ebda0 // FUNCTION: SHH360 0x8272c1a0
{
	TUIControllerInterpolationTimer::XML_Serialize(f);
	f.XML_Attr("StartRed", m_startColor.r);
	f.XML_Attr("StartGreen", m_startColor.g);
	f.XML_Attr("StartBlue", m_startColor.b);
	f.XML_Attr("EndRed", m_endColor.r);
	f.XML_Attr("EndGreen", m_endColor.g);
	f.XML_Attr("EndBlue", m_endColor.b);
	f.XML_Attr("SetWhenFinished", m_bSetColorWhenFinished);
}

void _UI::TUIControllerColorTimer::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ebe60 // FUNCTION: SHH360 0x8271dd98
{ TUIControllerInterpolationTimer::GetOptions(aOptionsList); }



void _UI::TUIControllerColorTimer::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ebe80 // FUNCTION: SHH360 0x82721bb8
{
	m_currentColor = m_startColor;
	TUIControllerTimer::Trigger(pCaller);
}

void _UI::TUIControllerColorTimer::Untrigger() // FUNCTION: SHH 0x107ebeb0 // FUNCTION: SHH360 0x82721c38
{
	m_currentColor = m_endColor;
	TUIControllerTimer::Untrigger();
}

void _UI::TUIControllerColorTimer::AdjustColor(TColor& color) // FUNCTION: SHH 0x107ebee0 // FUNCTION: SHH360 0x8271dda0
{
	color = m_currentColor;
}

void _UI::TUIControllerColorTimer::InterpolateValue(float percentage) // FUNCTION: SHH 0x107ebf00 // FUNCTION: SHH360 0x827201c8
{
	TRGB startColor(m_startColor);
	TRGB endColor(m_endColor);
	TRGB currentColor;
	currentColor = startColor + (endColor - startColor) * percentage;
	m_currentColor = TColor(currentColor);
}


void _UI::TUIControllerColorTimer::OnTimerFinished() // FUNCTION: SHH 0x107ebfc0 // FUNCTION: SHH360 0x82721cb0
{
	TUIControllerTimer::OnTimerFinished();
	if (m_bSetColorWhenFinished)
	{
		TUIHeavyTextureScreenItem* pItem = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
		if (pItem)
			pItem->SetColor(m_endColor);
	}




}





_UI::TUIControllerOnOffSwitch::TUIControllerOnOffSwitch(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec010 // FUNCTION: SHH360 0x82725d18
	: TUIControllerScreenItemModifier(pParent, pScreen), m_bSetVisible(true)
{
}

void _UI::TUIControllerOnOffSwitch::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec040 // FUNCTION: SHH360 0x8272c268
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("TurnOn", m_bSetVisible);
}

void _UI::TUIControllerOnOffSwitch::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec080 // FUNCTION: SHH360 0x8271ddc8
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("TurnOn", m_bSetVisible, 0);
}

void _UI::TUIControllerOnOffSwitch::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec0d0 // FUNCTION: SHH360 0x82721d38
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetVisible(m_bSetVisible);


}





_UI::TUIControllerAlphaChanger::TUIControllerAlphaChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec110 // FUNCTION: SHH360 0x82725f40
	: TUIControllerScreenItemModifier(pParent, pScreen), m_alphaValue(1.0f)
{
}

void _UI::TUIControllerAlphaChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec150 // FUNCTION: SHH360 0x8272c2b8
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("Alpha", m_alphaValue);
}

void _UI::TUIControllerAlphaChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec190 // FUNCTION: SHH360 0x8271de20
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("Alpha", m_alphaValue, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerAlphaChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec230 // FUNCTION: SHH360 0x82721d80
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetBaseAlpha(m_alphaValue);


}





_UI::TUIControllerScaleChanger::TUIControllerScaleChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec270 // FUNCTION: SHH360 0x82726170
	: TUIControllerScreenItemModifier(pParent, pScreen), m_heightScale(1.0f), m_widthScale(1.0f)
{
}

void _UI::TUIControllerScaleChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec2c0 // FUNCTION: SHH360 0x8272c308
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("HeightScale", m_heightScale);
	f.XML_Attr("WidthScale", m_widthScale);
}

void _UI::TUIControllerScaleChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec310 // FUNCTION: SHH360 0x8271deb8
{ TUIControllerScreenItemModifier::GetOptions(aOptionsList); }



void _UI::TUIControllerScaleChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec330 // FUNCTION: SHH360 0x82721dc8
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
	{
		pText->SetHeightScale(m_heightScale);
		pText->SetWidthScale(m_widthScale);
	}
	else
	{
		TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
		if (pTexture)
		{
			pTexture->SetHeightScale(m_heightScale);
			pTexture->SetWidthScale(m_widthScale);
		}
	}



}





_UI::TUIControllerPositionChanger::TUIControllerPositionChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ec400 // FUNCTION: SHH360 0x827263a0
	: TUIControllerScreenItemModifier(pParent, pScreen), m_position(0.0f, 0.0f, 0.0f)
{
}

void _UI::TUIControllerPositionChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec470 // FUNCTION: SHH360 0x8272c368
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("X", m_position.x);
	f.XML_Attr("Y", m_position.y);
	f.XML_Attr("Z", m_position.z);
}

void _UI::TUIControllerPositionChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec4d0 // FUNCTION: SHH360 0x8271dec0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("X", m_position.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Y", m_position.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Z", m_position.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerPositionChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ec640 // FUNCTION: SHH360 0x82721e80
{
	TUIController::Trigger(pCaller);
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetBasePosition(m_position);


}






#ifdef _XBOX
TUIInputTrigger::TUIInputTrigger() // FUNCTION: SHH360 0x8271dff8
	: m_timeToWaitBetweenScans(0.25f), m_bIgnoreUntilReleased(false)
#else
TUIInputTrigger::TUIInputTrigger(TUIScreen* pScreen) // FUNCTION: SHH 0x107ec690
	: m_pScreen(pScreen), m_timeToWaitBetweenScans(0.25f), m_bIgnoreUntilReleased(false)
#endif
{
}

void _UI::TUIInputTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ec720 // FUNCTION: SHH360 0x8272c3e0
{
	TUIElement::XML_Serialize(f);
	f.XML_Attr("TriggerItem", m_triggerItem);
	f.XML_Attr("TimeBetweenScans", m_timeToWaitBetweenScans);
	f.XML_Attr("IgnoreUntilReleased", m_bIgnoreUntilReleased);
#ifdef _XBOX
	f.XML_EnumAttr("Command", reinterpret_cast<int&>(m_eCommand), GetInpuCommandsStringArray());
#else
	f.XML_EnumAttr("Command", m_eCommand, GetInpuCommandsStringArray());
#endif
#ifndef _XBOX
	f.XML_Attr("CursorBounds", m_cursorBounds);
#endif
}
void _UI::TUIInputTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ec7b0 // FUNCTION: SHH360 0x8271e0a8
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TriggerItem", m_triggerItem, 0);
	aOptionsList.Opt_AddFloat("TimeBetweenScans", m_timeToWaitBetweenScans, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddBool("IgnoreUntilReleased", m_bIgnoreUntilReleased, 0);
#ifdef _XBOX
	aOptionsList.Opt_AddIntDropList("Command", reinterpret_cast<int&>(m_eCommand), GetInpuCommandsStringArray(), 0);
#else
	aOptionsList.Opt_AddIntDropList("Command", m_eCommand, GetInpuCommandsStringArray(), 0);
#endif
#ifndef _XBOX
	aOptionsList.Opt_AddIDString("CursorBounds", m_cursorBounds, 0);
#endif
}
#ifdef _XBOX
INPUT_STREAM TUIInputTrigger::GetInputStream() const // FUNCTION: SHH360 0x8271e1e8
{
	return static_cast<INPUT_STREAM>(IStandard->base.pIF->pDynamicParams->inputstream);
#else
unsigned char TUIInputTrigger::GetInputStream() const // FUNCTION: SHH 0x107ec900
{
	return static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
#endif
}

bool _UI::TUIInputTrigger::ProcessInput() // FUNCTION: SHH 0x107ec920 // FUNCTION: SHH360 0x8271e200
{
#ifdef _XBOX
	INPUT_STREAM inputStream = GetInputStream();
	COMMAND command = GetCommand();
#else
	unsigned char inputStream = GetInputStream();
	unsigned char command = GetCommand();
	if (!m_cursorBounds.IsEmpty())
	{
		TUIScreenItem* pItem = m_pScreen->GetScreenList()->GetScreenItem(m_cursorBounds);
		if (pItem)
		{
			TRectangle bounds;
			pItem->GetRenderBounds(bounds);
			if (!static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsInBounds(bounds))
				return false;
		}
	}
#endif
	if (m_bIgnoreUntilReleased == true)
	{
		if (TGO::GetButton(command, inputStream, m_bIgnoreUntilReleased) == true)
			return true;
		return false;
	}
	if (MAbs(TGO::GetControl(command, inputStream)) > 0.5f)
		return true;
	return false;
}

float TUIControllerInputListener::m_sTimeSinceLastScan; // GLOBAL: SHH 0x11aa2dcc
float TUIControllerInputListener::m_sTimeUntilNextScan; // GLOBAL: SHH 0x11aa2dd0
int TUIControllerInputListener::m_sInputDisableCount; // GLOBAL: SHH 0x11aa2dd4
#ifdef _XBOX
COMMAND TUIControllerInputListener::m_seLastValidCommand = COMMAND_COUNT;
#else
unsigned char TUIControllerInputListener::m_seLastValidCommand = 93; // GLOBAL: SHH 0x118e8ea8
#endif



void _UI::TUIControllerInputListener::DisableInput(bool bDisable) // FUNCTION: SHH 0x107eca60 // FUNCTION: SHH360 0x8271e288
{
	if (bDisable)
		++m_sInputDisableCount;
	else
		--m_sInputDisableCount;
	
	if (m_sInputDisableCount < 0)
	{
		Log(TString("UIERROR: Input Disable Count reduced below zero!"));
		m_sInputDisableCount = 0;
	}


}



_UI::TUIControllerInputListener::TUIControllerInputListener(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ecb50 // FUNCTION: SHH360 0x827265d8
	: TUIController(pParent, pScreen), m_bDisableDuringCinematics(true), m_bDisableDuringMovies(false)
{
}

_UI::TUIControllerInputListener::~TUIControllerInputListener() // FUNCTION: SHH 0x107ecbf0 // FUNCTION: SHH360 0x82726780
{
	ClearAndDelete(m_dInputTriggerList);
}

void _UI::TUIControllerInputListener::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ecc80 // FUNCTION: SHH360 0x8272c470
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("OnLostInputFocus", m_triggerOnLostInputFocus);
	f.XML_Attr("OnGainedInputFocus", m_triggerOnGainedInputFocus);
	f.XML_Attr("DisableDuringCinematics", m_bDisableDuringCinematics);
	f.XML_Attr("DisableDuringMovies", m_bDisableDuringMovies);
	f.XML_ElementInstanceList(TUIInputTriggerSerializer(GetScreen(), GetScreen()->GetScreenList()->GetManager()), m_dInputTriggerList, INT_MAX);
}

void _UI::TUIControllerInputListener::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ecd40 // FUNCTION: SHH360 0x8271e340
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("OnLostInputFocus", m_triggerOnLostInputFocus, 0);
	aOptionsList.Opt_AddIDString("OnGainedInputFocus", m_triggerOnGainedInputFocus, 0);
}

float _UI::TUIControllerInputListener::GetTimeSinceLastScan() // FUNCTION: SHH 0x107ecdb0 // FUNCTION: SHH360 0x8271e400
{
	return m_sTimeSinceLastScan;
}

#ifdef _XBOX
COMMAND TUIControllerInputListener::GetLastValidCommand() // FUNCTION: SHH360 0x8271e410
#else
unsigned char TUIControllerInputListener::GetLastValidCommand() // FUNCTION: SHH 0x107ecdc0
#endif
{
	return m_seLastValidCommand;
}

bool _UI::TUIControllerInputListener::IsCurrentInputFocus() const // FUNCTION: SHH 0x107ecdd0 // FUNCTION: SHH360 0x8271e420
{
	if (GetScreen()->GetCurrentInputFocus() == GetName())
		return true;
	return false;

}

void _UI::TUIControllerInputListener::Tick(float elapsed) // FUNCTION: SHH 0x107eced0 // FUNCTION: SHH360 0x82723968
{
	if (IsCurrentInputFocus())
	{
		m_sTimeSinceLastScan += elapsed;
		m_sTimeUntilNextScan -= elapsed;
		ScanInput();
	}






}

void _UI::TUIControllerInputListener::ScanInput() // FUNCTION: SHH 0x107ecf30 // FUNCTION: SHH360 0x82721ed8
{
	if (IsInputDisabled() == true)
		return;
	if (IsDisabledDuringCinematics() && TGO::Cine_IsCutsceneRunning())
		return;
	if (IsDisabledDuringMovies() && TRndPlaybackInterface::GetFullscreenPlaybackInterface())
		return;
	if (m_sTimeUntilNextScan > 0.0f)
		return;
	int count = m_dInputTriggerList.Length();
	for (int i = 0; i < count; ++i)
	{
		TUIInputTrigger* pInputTrigger = m_dInputTriggerList[i];
		if (pInputTrigger->ProcessInput())
		{
			if (OnInputDetected(pInputTrigger) == true)
			{
				SetLastValidCommand(pInputTrigger->GetCommand());
				GetScreen()->GetScreenList()->TriggerController(pInputTrigger->GetTriggerItem(), this);
			}
			m_sTimeSinceLastScan = 0.0f;
			SetTimeUntilNextScane(pInputTrigger->GetTimeUntilNextScan());
			break;
		}
	}





















}

void _UI::TUIControllerInputListener::OnGainedInputFocus() // FUNCTION: SHH 0x107ed0d0 // FUNCTION: SHH360 0x8271e4c0
{ GetScreen()->GetScreenList()->TriggerController(m_triggerOnGainedInputFocus, this); }



void _UI::TUIControllerInputListener::OnLostInputFocus() // FUNCTION: SHH 0x107ed110 // FUNCTION: SHH360 0x8271e4d8
{ GetScreen()->GetScreenList()->TriggerController(m_triggerOnLostInputFocus, this); }

























_UI::TUIControllerInputDisable::TUIControllerInputDisable(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed150 // FUNCTION: SHH360 0x82726810
	: TUIController(pParent, pScreen), m_bDisableInput(true)
{
}

void _UI::TUIControllerInputDisable::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed180 // FUNCTION: SHH360 0x8272c560
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Disable", m_bDisableInput);
}

void _UI::TUIControllerInputDisable::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed1c0 // FUNCTION: SHH360 0x8271e4f0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("Disable", m_bDisableInput, 0);
}

void _UI::TUIControllerInputDisable::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed210 // FUNCTION: SHH360 0x82722030
{
	TUIController::Trigger(pCaller);
	TUIControllerInputListener::DisableInput(m_bDisableInput);
}





_UI::TUIControllerInputFocusChanger::TUIControllerInputFocusChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed240 // FUNCTION: SHH360 0x82726a20
	: TUIController(pParent, pScreen), m_bForceRefresh(false)
{
}

void _UI::TUIControllerInputFocusChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed2b0 // FUNCTION: SHH360 0x8272c5e8
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("NewFocus", m_newFocus);
	f.XML_Attr("ForceRefresh", m_bForceRefresh);
}

void _UI::TUIControllerInputFocusChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed300 // FUNCTION: SHH360 0x8271e578
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewFocus", m_newFocus, 0);
}

void _UI::TUIControllerInputFocusChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed350 // FUNCTION: SHH360 0x82722068
{
	TUIController::Trigger(pCaller);
	GetScreen()->ChangeInputFocus(m_newFocus, m_bForceRefresh);
}




_UI::TUIControllerScreenChanger::TUIControllerScreenChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed3a0 // FUNCTION: SHH360 0x82726c40
	: TUIController(pParent, pScreen)
{
}

void _UI::TUIControllerScreenChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed410 // FUNCTION: SHH360 0x8272c680
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("NewScreen", m_newScreen);
}

void _UI::TUIControllerScreenChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed450 // FUNCTION: SHH360 0x8271e600
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewScreen", m_newScreen, 0);
}

void _UI::TUIControllerScreenChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed4a0 // FUNCTION: SHH360 0x827220b0
{

	GetScreen()->GetScreenList()->ChangeCurrentScreen(m_newScreen);

	TUIController::Trigger(pCaller);

}





_UI::TUIControllerSound::TUIControllerSound(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed4f0 // FUNCTION: SHH360 0x82726e58
	: TUIController(pParent, pScreen), m_bStopWhenTriggered(true)
{
}

void _UI::TUIControllerSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed570 // FUNCTION: SHH360 0x8272c708
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("SoundCueName", m_soundCueName);
	f.XML_Attr("StopWhenTriggered", m_bStopWhenTriggered);
}

void _UI::TUIControllerSound::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed5c0 // FUNCTION: SHH360 0x8271e688
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("SoundCueName", m_soundCueName, 0);
	aOptionsList.Opt_AddBool("StopWhenTriggered", m_bStopWhenTriggered, 0);
}


void _UI::TUIControllerSound::InitInLevel() // FUNCTION: SHH 0x107ed630 // FUNCTION: SHH360 0x82722110
{
	TUIController::InitInLevel();
	
	m_sound.Set3D(false);
	m_sound.Init("none", *m_soundCueName);
}

void _UI::TUIControllerSound::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed670 // FUNCTION: SHH360 0x82722168
{
	TUIController::Trigger(pCaller);
	
	if (m_bStopWhenTriggered == true)
	{
		m_sound.Restart(1.0f);
	}
	else if (!m_sound.IsPlaying())
	{
		m_sound.Play();
	}
}

void _UI::TUIControllerSound::Untrigger() // FUNCTION: SHH 0x107ed6d0 // FUNCTION: SHH360 0x8271e748
{
	if (m_sound.IsPlaying())
		m_sound.Stop();
}





_UI::TUIControllerDialogue::TUIControllerDialogue(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ed700 // FUNCTION: SHH360 0x82727088
	: TUIController(pParent, pScreen), m_playingThread(0), m_bPlayAsUnmanaged(false)
{
}

void _UI::TUIControllerDialogue::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ed7a0 // FUNCTION: SHH360 0x8272c7a0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("DialogueType", m_dialogueType);
	f.XML_Attr("DialogueTag", m_dialogueTag);
	f.XML_Attr("LineID", m_lineID);
	f.XML_Attr("RecordingID", m_recordingID);
	f.XML_Attr("PlayAsUnmanaged", m_bPlayAsUnmanaged);
}

void _UI::TUIControllerDialogue::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ed820 // FUNCTION: SHH360 0x8271e790
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("DialogueType", m_dialogueType, 0);
	aOptionsList.Opt_AddString("DialogueTag", m_dialogueTag, 0);
	aOptionsList.Opt_AddString("LineID", m_lineID, 0);
	aOptionsList.Opt_AddString("RecordingID", m_recordingID, 0);
	aOptionsList.Opt_AddBool("PlayAsUnmanaged", m_bPlayAsUnmanaged, 0);
}

void _UI::TUIControllerDialogue::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ed910 // FUNCTION: SHH360 0x827221e8
{
	TUIController::Trigger(pCaller);
	if (m_bPlayAsUnmanaged)
		PlayDialogueAsUnmanaged();
	else
		PlayDialogue();

}




void _UI::TUIControllerDialogue::PlayDialogue() // FUNCTION: SHH 0x107ed950 // FUNCTION: SHH360 0x8271e8e8
{
	if (TGO::Interface_DialogueEngine()->IsThreadPlaying(m_playingThread))
		return;
	TString listenerTag;
	TString speakerTag;
	m_playingThread = TGO::Interface_DialogueEngine()->PlayDialog(0, m_dialogueType, m_dialogueTag, listenerTag, speakerTag, m_lineID);
}





void _UI::TUIControllerDialogue::PlayDialogueAsUnmanaged() // FUNCTION: SHH 0x107eda00 // FUNCTION: SHH360 0x82720348
{
	TGO::Interface_DialogueEngine()->PlayDialogAsUnmanagedSound(*m_recordingID);
}




_UI::TUIControllerTextSwitcher::TUIControllerTextSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eda30 // FUNCTION: SHH360 0x827272d8
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}

void _UI::TUIControllerTextSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edaa0 // FUNCTION: SHH360 0x8272c878
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewText", m_newText);
}

void _UI::TUIControllerTextSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edae0 // FUNCTION: SHH360 0x8271e978
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewText", m_newText, 0);
}

void _UI::TUIControllerTextSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107edb30 // FUNCTION: SHH360 0x82722250
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
		pText->SetText(m_newText);


}




_UI::TUIControllerTextColorSwitcher::TUIControllerTextColorSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107edb90 // FUNCTION: SHH360 0x82727508
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}

void _UI::TUIControllerTextColorSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edc00 // FUNCTION: SHH360 0x8272c8c8
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewTextColor", m_newTextColor);
}

void _UI::TUIControllerTextColorSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edc40 // FUNCTION: SHH360 0x8271e9d0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewTextColor", m_newTextColor, 0);
}

void _UI::TUIControllerTextColorSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107edc90 // FUNCTION: SHH360 0x827222f0
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
		pText->SetTextColorName(m_newTextColor);


}





_UI::TUIControllerTextFontSwitcher::TUIControllerTextFontSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107edd30 // FUNCTION: SHH360 0x82727738
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}

void _UI::TUIControllerTextFontSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edda0 // FUNCTION: SHH360 0x8272c918
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewFont", m_newFont);
}

void _UI::TUIControllerTextFontSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edde0 // FUNCTION: SHH360 0x8271ea28
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("NewFont", m_newFont, 0);
}

void _UI::TUIControllerTextFontSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ede30 // FUNCTION: SHH360 0x827223a0
{
	TUIController::Trigger(pCaller);
	TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(GetTargetScreenItem());
	if (pText)
		pText->SetFontName(m_newFont);


}





_UI::TUIControllerStartingLineChanger::TUIControllerStartingLineChanger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107edec0 // FUNCTION: SHH360 0x82727968
	: TUIControllerScreenItemModifier(pParent, pScreen), m_startingLineDiff(0)
{
}

void _UI::TUIControllerStartingLineChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107edf00 // FUNCTION: SHH360 0x8272c968
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("ChangeAmount", m_startingLineDiff);
}

void _UI::TUIControllerStartingLineChanger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107edf40 // FUNCTION: SHH360 0x8271ea80
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddInteger("ChangeAmount", m_startingLineDiff, -2147483646, 2147483647, 0);
}

void _UI::TUIControllerStartingLineChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107edf90 // FUNCTION: SHH360 0x82722450
{
	TUIController::Trigger(pCaller);
	TUIWordWrappedTextScreenItem* pItem = rtti_cast<TUIWordWrappedTextScreenItem>(GetTargetScreenItem());
	if (pItem)
	{
		int startingLine = pItem->GetStartingLine();
		int maxLines = pItem->GetMaxLines();
		startingLine += m_startingLineDiff;
		if (startingLine < 0)
			startingLine = 0;
		else if (startingLine + maxLines > pItem->GetNumberLines())
			startingLine = pItem->GetNumberLines() - 1;
		pItem->SetStartingLine(startingLine);
	}


}





_UI::TUIControllerForegroundScreenTrigger::TUIControllerForegroundScreenTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee030 // FUNCTION: SHH360 0x82727b90
	: TUIController(pParent, pScreen), m_bEnable(true)
{
}

void _UI::TUIControllerForegroundScreenTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee060 // FUNCTION: SHH360 0x8272c9b8
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Enable", m_bEnable);
}

void _UI::TUIControllerForegroundScreenTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee0a0 // FUNCTION: SHH360 0x8271eaf0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("Enable", m_bEnable, 0);
}

void _UI::TUIControllerForegroundScreenTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee0f0 // FUNCTION: SHH360 0x82722508
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->SetForegroundScreenEnabled(m_bEnable);
}





_UI::TUIControllerBackgroundScreenTrigger::TUIControllerBackgroundScreenTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee140 // FUNCTION: SHH360 0x82727da0
	: TUIController(pParent, pScreen), m_bEnable(true)
{
}

void _UI::TUIControllerBackgroundScreenTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee170 // FUNCTION: SHH360 0x8272ca40
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Enable", m_bEnable);
}

void _UI::TUIControllerBackgroundScreenTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee1b0 // FUNCTION: SHH360 0x8271eb78
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("Enable", m_bEnable, 0);
}

void _UI::TUIControllerBackgroundScreenTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee200 // FUNCTION: SHH360 0x82722548
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->SetBackgroundScreenEnabled(m_bEnable);
}





_UI::TUIControllerTextureSwitcher::TUIControllerTextureSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee250 // FUNCTION: SHH360 0x82727fb0
	: TUIControllerScreenItemModifier(pParent, pScreen), m_bDelayLockUntilTrigger(false)
{
}

_UI::TUIControllerTextureSwitcher::~TUIControllerTextureSwitcher() // FUNCTION: SHH 0x107ee300 // FUNCTION: SHH360 0x827281a0
{
	if (m_pTexture.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(m_pTexture.m_pResBase, false, false);


}

void _UI::TUIControllerTextureSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee3f0 // FUNCTION: SHH360 0x8272cac8
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewTextureFileName", m_newTextureFileName);
	f.XML_Attr("DelayLockUntilTrigger", m_bDelayLockUntilTrigger);
	f.XML_Attr("NewTexturePCFileName", m_newPCTextureFileName);
	f.XML_Attr("NewTextureXboxFileName", m_newXBOX360TextureFileName);
	f.XML_Attr("NewTexturePS3FileName", m_newPS3TextureFileName);
}

void _UI::TUIControllerTextureSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee470 // FUNCTION: SHH360 0x8271ec00
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("NewTextureFileName", m_newTextureFileName, 0);
}

void _UI::TUIControllerTextureSwitcher::PreCache() // FUNCTION: SHH 0x107ee4c0 // FUNCTION: SHH360 0x82722588
{
	TUIController::PreCache();
	TResource_Base* pResBase = IStandard->base.pIF->pRes->PreCache(m_newTextureFileName, RESOURCETYPE_TEXTURE, 0);
	if (pResBase)
		pResBase->m_flags |= 0x2000;



}

void _UI::TUIControllerTextureSwitcher::Init() // FUNCTION: SHH 0x107ee550 // FUNCTION: SHH360 0x827225f8
{
	TUIController::Init();
	if (!m_bDelayLockUntilTrigger)
	{
		IStandard->base.pIF->pRes->GetResource(m_pTexture, m_newTextureFileName, RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(m_pTexture.m_pResBase, 0);

	}
}

void _UI::TUIControllerTextureSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee620 // FUNCTION: SHH360 0x82722690
{
	TUIController::Trigger(pCaller);
	TUITextureScreenItem* pTexture = rtti_cast<TUITextureScreenItem>(GetTargetScreenItem());
	if (pTexture)
		pTexture->SetTexture(m_newTextureFileName);
	else
		Log(TString("UIError: Texture Switcher's Target Screen Item not found."));





}




_UI::TUIControllerMeshSwitcher::TUIControllerMeshSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee700 // FUNCTION: SHH360 0x82728280
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}

void _UI::TUIControllerMeshSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee770 // FUNCTION: SHH360 0x8272cb68
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("NewMeshFileName", m_newMeshFileName);
}

void _UI::TUIControllerMeshSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee7b0 // FUNCTION: SHH360 0x8271ec58
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("NewMeshFileName", m_newMeshFileName, 0);
}

void _UI::TUIControllerMeshSwitcher::Init() // FUNCTION: SHH 0x107ee800 // FUNCTION: SHH360 0x82722770
{
	TUIController::Init();
	IStandard->base.pIF->pRes->PreCache(m_newMeshFileName, RESOURCETYPE_MODEL, 0);


}

void _UI::TUIControllerMeshSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee870 // FUNCTION: SHH360 0x827227d0
{
	TUIController::Trigger(pCaller);
	TUIMeshScreenItem* pItem = rtti_cast<TUIMeshScreenItem>(GetTargetScreenItem());
	if (pItem)
		pItem->SetMesh(m_newMeshFileName);


}




_UI::TUIControllerTextureColorSwitcher::TUIControllerTextureColorSwitcher(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ee8c0 // FUNCTION: SHH360 0x827284b0
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
}

void _UI::TUIControllerTextureColorSwitcher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ee8f0 // FUNCTION: SHH360 0x8272cbb8
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Blue", m_color.b);
	f.XML_Attr("Alpha", m_color.a);
}

void _UI::TUIControllerTextureColorSwitcher::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ee960 // FUNCTION: SHH360 0x8271ecb0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddColor("Color", m_color, 0);
}

void _UI::TUIControllerTextureColorSwitcher::Init() // FUNCTION: SHH 0x107ee9b0 // FUNCTION: SHH360 0x82722858
{ TUIController::Init(); }



void _UI::TUIControllerTextureColorSwitcher::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ee9d0 // FUNCTION: SHH360 0x82722860
{
	TUIController::Trigger(pCaller);
	TUIHeavyTextureScreenItem* pItem = rtti_cast<TUIHeavyTextureScreenItem>(GetTargetScreenItem());
	if (pItem)
		pItem->SetColor(m_color);


}






_UI::TUIControllerGameFreezeTrigger::TUIControllerGameFreezeTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eea20 // FUNCTION: SHH360 0x827286d0
	: TUIController(pParent, pScreen), m_bFreezeGame(false), m_bFreezeSound(false), m_bFreezeDialog(false), m_bFreezeMusic(false)
{
}

void _UI::TUIControllerGameFreezeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eea70 // FUNCTION: SHH360 0x8272cc40
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("FreezeGame", m_bFreezeGame);
	f.XML_Attr("FreezeSound", m_bFreezeSound);
	f.XML_Attr("FreezeMusic", m_bFreezeMusic);
	f.XML_Attr("FreezeDialog", m_bFreezeDialog);
}

void _UI::TUIControllerGameFreezeTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eeae0 // FUNCTION: SHH360 0x8271ed08
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("FreezeGame", m_bFreezeGame, 0);
	aOptionsList.Opt_AddBool("FreezeSound", m_bFreezeSound, 0);
	aOptionsList.Opt_AddBool("FreezeMusic", m_bFreezeMusic, 0);
	aOptionsList.Opt_AddBool("FreezeDialog", m_bFreezeDialog, 0);
}

void _UI::TUIControllerGameFreezeTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eeba0 // FUNCTION: SHH360 0x82722908
{

	TUIController::Trigger(pCaller);

	TGO::FreezeGame(m_bFreezeGame, m_bFreezeSound, m_bFreezeDialog, m_bFreezeMusic);

}






_UI::TUIControllerGameOverrideFreezeTrigger::TUIControllerGameOverrideFreezeTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eebe0 // FUNCTION: SHH360 0x827288e8
	: TUIController(pParent, pScreen), m_bFreezeGame(false), m_bFreezeSound(false), m_bFreezeDialog(false), m_bFreezeMusic(false)
{
}

void _UI::TUIControllerGameOverrideFreezeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eec30 // FUNCTION: SHH360 0x8272cd00
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("FreezeGame", m_bFreezeGame);
	f.XML_Attr("FreezeSound", m_bFreezeSound);
	f.XML_Attr("FreezeMusic", m_bFreezeMusic);
	f.XML_Attr("FreezeDialog", m_bFreezeDialog);
}

void _UI::TUIControllerGameOverrideFreezeTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eeca0 // FUNCTION: SHH360 0x8271ee30
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddBool("FreezeGame", m_bFreezeGame, 0);
	aOptionsList.Opt_AddBool("FreezeSound", m_bFreezeSound, 0);
	aOptionsList.Opt_AddBool("FreezeMusic", m_bFreezeMusic, 0);
	aOptionsList.Opt_AddBool("FreezeDialog", m_bFreezeDialog, 0);
}

void _UI::TUIControllerGameOverrideFreezeTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eed60 // FUNCTION: SHH360 0x82722948
{
	TUIController::Trigger(pCaller);
	TGO::OverrideFreezeState(m_bFreezeGame, m_bFreezeSound, m_bFreezeDialog, m_bFreezeMusic);
}





_UI::TUIControllerGameResumeFreezeTrigger::TUIControllerGameResumeFreezeTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) : TUIController(pParent, pScreen) // FUNCTION: SHH 0x107eeda0 // FUNCTION: SHH360 0x82728b00
{
}

void _UI::TUIControllerGameResumeFreezeTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eedd0 // FUNCTION: SHH360 0x8272cdc0
{
	TUIController::XML_Serialize(f);
}

void _UI::TUIControllerGameResumeFreezeTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eedf0 // FUNCTION: SHH360 0x8271ef58
{
	TUIController::GetOptions(aOptionsList);
}

void _UI::TUIControllerGameResumeFreezeTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eee10 // FUNCTION: SHH360 0x82722988
{
	TUIController::Trigger(pCaller);
	TGO::ResumeFreezeState();
}






_UI::TUIControllerMapLaunchTrigger::TUIControllerMapLaunchTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eee30 // FUNCTION: SHH360 0x82728d08
	: TUIController(pParent, pScreen), m_bClearCheckPoint(false), m_bRelaunchCurrentMap(false)
{
}

void _UI::TUIControllerMapLaunchTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eeea0 // FUNCTION: SHH360 0x8272ce30
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("MapToLaunch", m_mapToLaunch);
	f.XML_Attr("RelaunchCurrentMap", m_bRelaunchCurrentMap);
	f.XML_Attr("ClearCheckPoint", m_bClearCheckPoint);

}

void _UI::TUIControllerMapLaunchTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107eef00 // FUNCTION: SHH360 0x8271efb0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("MapToLaunch", m_mapToLaunch, 0);
	aOptionsList.Opt_AddBool("RelaunchCurrentMap", m_bRelaunchCurrentMap, 0);
	aOptionsList.Opt_AddBool("ClearCheckPoint", m_bClearCheckPoint, 0);
}

void _UI::TUIControllerMapLaunchTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107eefa0 // FUNCTION: SHH360 0x827229b0
{
	TUIController::Trigger(pCaller);
	TParamsMapSet params;
	TString mapName(m_mapToLaunch);
	if (m_bClearCheckPoint)
		IStandard->base.pIF->pStaticParams->spawnIndex = -1;
	if (m_bRelaunchCurrentMap == true)
		TGO::Map_QueryName(mapName);
	params.pNewName = *mapName;
	params.nextInSequence = false;
	TGO::Map_Set(params);
}














_UI::TUIControllerAnimatedTexture::TUIControllerAnimatedTexture(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ef070 // FUNCTION: SHH360 0x82728f28
	: TUIController(pParent, pScreen), m_framesPerSecond(30), m_currentFrame(0), m_bTriggered(false)
{
}

void _UI::TUIControllerAnimatedTexture::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ef100 // FUNCTION: SHH360 0x8272cee0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TargetScreenItem", m_targetTextureScreenItem);
	f.XML_Attr("TriggerWhenFinished", m_triggerWhenFinished);
	f.XML_Attr("FramesPerSecond", m_framesPerSecond);
}

void _UI::TUIControllerAnimatedTexture::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ef160 // FUNCTION: SHH360 0x8271f0a0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TargetScreenItem", m_targetTextureScreenItem, 0);
	aOptionsList.Opt_AddIDString("TriggerWhenFinished", m_triggerWhenFinished, 0);
	aOptionsList.Opt_AddInteger("FramesPerSecond", m_framesPerSecond, -2147483646, 2147483647, 0);
}

void _UI::TUIControllerAnimatedTexture::Tick(float elapsed) // FUNCTION: SHH 0x107ef200 // FUNCTION: SHH360 0x82722a48
{
	TUIController::Tick(elapsed);
	if (!m_bTriggered)
		return;
	
	TUITextureScreenItem* pTexture = rtti_cast<TUITextureScreenItem>(GetScreen()->GetScreenList()->GetScreenItem(m_targetTextureScreenItem));
	if (!pTexture)
		return;
	
	m_elapsedSinceLastFrame += elapsed;
	float timePerFrame = 1.0f / m_framesPerSecond;
	if (m_elapsedSinceLastFrame > timePerFrame)
	{
		m_elapsedSinceLastFrame = 0.0f;
		++m_currentFrame;
	}
	if (static_cast<unsigned int>(m_currentFrame) > pTexture->GetNumberOfTextureFrames() - 1)
		Untrigger();
	else
		pTexture->SetTextureFrame(m_currentFrame);








}

void _UI::TUIControllerAnimatedTexture::Untrigger() // FUNCTION: SHH 0x107ef310 // FUNCTION: SHH360 0x82722b30
{
	if (!m_bTriggered)
		return;
	TUIController::Untrigger();
	m_bTriggered = false;
	GetScreen()->GetScreenList()->TriggerController(m_triggerWhenFinished, this);



}

void _UI::TUIControllerAnimatedTexture::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ef360 // FUNCTION: SHH360 0x82722b88
{
	if (m_bTriggered)
		return;
	TUIController::Trigger(pCaller);
	m_elapsedSinceLastFrame = 0.0f;
	m_currentFrame = 0;
	m_bTriggered = true;


}







_UI::TUIControllerMovie::TUIControllerMovie(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ef3b0 // FUNCTION: SHH360 0x82729168
	: TUIController(pParent, pScreen), m_pMovieInterface(0), m_firstFrame(1), m_lastFrame(-1), m_bLooping(true), m_bFullScreen(false), m_bBackground(false), m_bMemoryFile(false)
{
}

_UI::TUIControllerMovie::~TUIControllerMovie() // FUNCTION: SHH 0x107ef490 // FUNCTION: SHH360 0x82729358
{
	if (IsMovieLoaded())
		UnloadMovie();
	if (m_pMemoryFile.GetPtr())
#ifdef _XBOX
		IStandard->base.pIF->Res()->Unlock(m_pMemoryFile);
#else
		IStandard->base.pIF->Res()->Unlock(m_pMemoryFile.m_pResBase, false, false);
#endif

}

void _UI::TUIControllerMovie::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ef590 // FUNCTION: SHH360 0x8272cf90
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("MovieName", m_movieName);
	f.XML_Attr("FirstFrame", m_firstFrame);
	f.XML_Attr("LastFrame", m_lastFrame);
	f.XML_Attr("Looping", m_bLooping);
	f.XML_Attr("FullScreen", m_bFullScreen);
	f.XML_Attr("Background", m_bBackground);
	f.XML_Attr("MemoryFile", m_bMemoryFile);
	f.XML_Attr("TargetScreenItem", m_targetHeavyTextureScreenItem);
	f.XML_Attr("TriggerWhenFinished", m_triggerWhenFinished);
}

void _UI::TUIControllerMovie::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ef670 // FUNCTION: SHH360 0x8271f1a8
{
	TUIController::GetOptions(aOptionsList);
}

void _UI::TUIControllerMovie::PreCache() // FUNCTION: SHH 0x107ef690 // FUNCTION: SHH360 0x82722be0
{
	TUIController::PreCache();
	if (IsMemoryFile())
	{
		IStandard->base.pIF->pRes->PreCache(m_movieName, RESOURCETYPE_BINK_MOVIE, 0);

	}
}

#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndMovieFile.h"
void _UI::TUIControllerMovie::Init() // FUNCTION: SHH 0x107ef710 // FUNCTION: SHH360 0x82722c48
{
	TUIController::Init();
	if (IsMemoryFile())
	{
		IStandard->base.pIF->pRes->GetResource(m_pMemoryFile, m_movieName, RESOURCETYPE_BINK_MOVIE);
#ifdef _XBOX
		IStandard->base.pIF->Res()->Lock(m_pMemoryFile);
#else
		IStandard->base.pIF->Res()->Lock(m_pMemoryFile.m_pResBase, 0);
#endif
		TRndPlaybackInterface::PrepareMemoryFileMovie(m_pMemoryFile->m_pMovieFileData, m_pMemoryFile->m_movieFileSize);
	}
}void _UI::TUIControllerMovie::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107ef810 // FUNCTION: SHH360 0x827239d8
{
	TUIController::Trigger(pCaller);
	PlayMovie();
}

void _UI::TUIControllerMovie::Untrigger() // FUNCTION: SHH 0x107ef840 // FUNCTION: SHH360 0x82723a10
{
	TUIController::Untrigger();
	StopMovie();
}

void _UI::TUIControllerMovie::Tick(float elapsed) // FUNCTION: SHH 0x107ef860 // FUNCTION: SHH360 0x82723a48
{
	TUIController::Tick(elapsed);
	if (!IsMovieLoaded())
		return;
	if (IsMovieFinished())
	{
		FinishMovie();
		StopMovie();
		return;
	}
#ifdef _XBOX
	if (m_bLooping == true && m_lastFrame == m_pMovieInterface->GetCurrentFrameNumber())
#else
	if (m_bLooping == true && m_lastFrame == (int)m_pMovieInterface->GetCurrentFrameNumber())
#endif
	{
		m_pMovieInterface->Seek((unsigned int)m_firstFrame);
	}
	if (IsFullScreen())
	{
		TRndPlaybackInterface::GetFullscreenQuadGeometry()->AddToRenderList(GetScreen()->GetScreenList()->GetManager()->Get2DRenderList(false), -1);
	}
	else if (!m_targetHeavyTextureScreenItem.IsEmpty())
	{
		TUIHeavyTextureScreenItem* pTexture = rtti_cast<TUIHeavyTextureScreenItem>(GetScreen()->GetScreenItem(m_targetHeavyTextureScreenItem));
		if (pTexture)
		{
			pTexture->SetTextureOverride(m_pMovieInterface->GetCurrentFrame());
		}
	}
}




void _UI::TUIControllerMovie::FreeLevelData() // FUNCTION: SHH 0x107ef9e0 // FUNCTION: SHH360 0x82722d08
{

	UnloadMovie();
}

void _UI::TUIControllerMovie::LoadMovie() // FUNCTION: SHH 0x107efa00 // FUNCTION: SHH360 0x82722d48
{
	if (IsMovieLoaded())
		UnloadMovie();

	if (IsMemoryFile())
	{
		m_pMovieInterface = TRndPlaybackInterface::LoadMovieFromMemoryFile(m_pMemoryFile->m_pMovieFileData, m_bFullScreen, m_bBackground);
	}
	else
	{
		m_pMovieInterface = TRndPlaybackInterface::LoadMovie(*m_movieName, m_bFullScreen, m_bBackground);
	}

	bool bSoundEnabled = TSoundAPI::GetSingleton()->GetContext() != 0;
	m_pMovieInterface->SetSoundEnabled(bSoundEnabled);
}

void _UI::TUIControllerMovie::UnloadMovie() // FUNCTION: SHH 0x107efac0 // FUNCTION: SHH360 0x82720380
{
	if (IsMovieLoaded())
	{
		TRndPlaybackInterface::Free(m_pMovieInterface);
		m_pMovieInterface = 0;
	}
}

bool _UI::TUIControllerMovie::IsMovieLoaded() const // FUNCTION: SHH 0x107efb00 // FUNCTION: SHH360 0x8271f200
{
	return m_pMovieInterface != 0;
}

void _UI::TUIControllerMovie::PlayMovie() // FUNCTION: SHH 0x107efb20 // FUNCTION: SHH360 0x82722de0
{
	if (!IsMovieLoaded())
		LoadMovie();
	m_pMovieInterface->Loop(m_bLooping);
	if (m_firstFrame != 1)
		m_pMovieInterface->Seek(static_cast<unsigned int>(m_firstFrame));
	m_pMovieInterface->Play();



}

void _UI::TUIControllerMovie::StopMovie() // FUNCTION: SHH 0x107efba0 // FUNCTION: SHH360 0x82722e68
{
	UnloadMovie();
	if (!m_targetHeavyTextureScreenItem.IsEmpty())
	{
		TUIHeavyTextureScreenItem* pItem = rtti_cast<TUIHeavyTextureScreenItem>(GetScreen()->GetScreenItem(m_targetHeavyTextureScreenItem));
		if (pItem)
			pItem->SetTextureOverride(0);
	}


}

void _UI::TUIControllerMovie::FinishMovie() // FUNCTION: SHH 0x107efc20 // FUNCTION: SHH360 0x8271f218
{
	if (!m_triggerWhenFinished.IsEmpty())
	{
		TUIController* pController = GetScreen()->GetController(m_triggerWhenFinished);
		if (pController)
			pController->Trigger(this);
	}

}

void _UI::TUIControllerMovie::PauseMovie() // FUNCTION: SHH 0x107efca0 // FUNCTION: SHH360 0x8271f298
{
	if (IsMovieLoaded())
		m_pMovieInterface->Pause();
}



void _UI::TUIControllerMovie::ResumeMovie() // FUNCTION: SHH 0x107efcd0 // FUNCTION: SHH360 0x8271f2c0
{
	if (IsMovieLoaded())
		m_pMovieInterface->Play();
}



bool _UI::TUIControllerMovie::IsMovieFinished() const // FUNCTION: SHH 0x107efd00 // FUNCTION: SHH360 0x8271f2e8
{
	if (!IsMovieLoaded())
		return true;
	if (m_bLooping == true)
		return false;
	if (m_lastFrame == m_pMovieInterface->GetCurrentFrameNumber())
		return true;
	if (m_pMovieInterface->GetNumFrames() == m_pMovieInterface->GetCurrentFrameNumber())
		return true;
	return false;




}




_UI::TUIControllerVisualEffectTrigger::TUIControllerVisualEffectTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107efd90 // FUNCTION: SHH360 0x82729450
	: TUIController(pParent, pScreen)
{
}

void _UI::TUIControllerVisualEffectTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107efe00 // FUNCTION: SHH360 0x8272d0b8
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("EffectTypeName", m_effectTypeName);
	f.XML_Attr("EffectName", m_effectName);
	f.XML_Attr("Channel", m_channel);
}

void _UI::TUIControllerVisualEffectTrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107efe60 // FUNCTION: SHH360 0x8271f3a0
{
	TUIController::GetOptions(aOptionsList);
}

void _UI::TUIControllerVisualEffectTrigger::Trigger(TUIElement* pCaller) // FUNCTION: SHH 0x107efe80 // FUNCTION: SHH360 0x82722ef8
{
	TUIController::Trigger(pCaller);
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect(*m_effectTypeName, *m_effectName, m_channel);
}

void _UI::TUIControllerVisualEffectTrigger::Untrigger() // FUNCTION: SHH 0x107efed0 // FUNCTION: SHH360 0x82722f38
{
	TUIController::Untrigger();
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ClearEffectChannel(m_channel);
}




_UI::TUIControllerTriggerRandom::TUIControllerTriggerRandom(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107eff00 // FUNCTION: SHH360 0x82729678
	: TUIController(pParent, pScreen)
{
}

void _UI::TUIControllerTriggerRandom::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107eff70 // FUNCTION: SHH360 0x8272d168
{
	TUIController::XML_Serialize(f);
	f.XML_ChildValueList("Trigger", m_dRandomTriggerList);
}

void _UI::TUIControllerTriggerRandom::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107effc0 // FUNCTION: SHH360 0x8271f3f8
{
	TUIController::GetOptions(aOptionsList);
}

void _UI::TUIControllerTriggerRandom::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107effe0 // FUNCTION: SHH360 0x82722f78
{
	TUIController::Trigger(pCaller);
	int randomIndex = TGO::RandInt(m_dRandomTriggerList.Length());
	if (randomIndex < m_dRandomTriggerList.Length())
		GetScreen()->GetScreenList()->TriggerController(m_dRandomTriggerList[randomIndex], this);




}




_UI::TUIControllerUntrigger::TUIControllerUntrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0060 // FUNCTION: SHH360 0x827298c0
	: TUIController(pParent, pScreen)
{
}

void _UI::TUIControllerUntrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f00d0 // FUNCTION: SHH360 0x8272d1f0
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TargetController", m_targetController);
}

void _UI::TUIControllerUntrigger::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f0110 // FUNCTION: SHH360 0x8271f450
{
	TUIController::GetOptions(aOptionsList);
}

void _UI::TUIControllerUntrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107f0130 // FUNCTION: SHH360 0x82722fd8
{
	TUIController::Trigger(pCaller);
	GetScreen()->GetScreenList()->UntriggerController(m_targetController, this);
}






_UI::TUIControllerAdjustForLanguage::TUIControllerAdjustForLanguage(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0170 // FUNCTION: SHH360 0x82729ad8
	: TUIControllerComponent(pParent, pScreen), m_languageOffset(0.0f, 0.0f, 0.0f), m_languageScale(1.0f)
{
}

void _UI::TUIControllerAdjustForLanguage::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f01f0 // FUNCTION: SHH360 0x8272d278
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("XOffset", m_languageOffset.x);
	f.XML_Attr("YOffset", m_languageOffset.y);
	f.XML_Attr("Scale", m_languageScale);
	f.XML_EnumAttr("Language", reinterpret_cast<int&>(m_eLanguage), UI_LANGUAGES);
}

void _UI::TUIControllerAdjustForLanguage::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f0270 // FUNCTION: SHH360 0x8271f4a8
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_languageOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_languageOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Scale", m_languageScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIntDropList("Language", reinterpret_cast<int&>(m_eLanguage), UI_LANGUAGES, 0);
}

void _UI::TUIControllerAdjustForLanguage::Init() // FUNCTION: SHH 0x107f0410 // FUNCTION: SHH360 0x82723018
{
	TUIController::Init();
	if (GetScreen()->GetScreenList()->GetManager()->GetUILanguage() == m_eLanguage)
		Trigger(this);

}

void _UI::TUIControllerAdjustForLanguage::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107f0470 // FUNCTION: SHH360 0x8271f620
{
	position += m_languageOffset;
}

void _UI::TUIControllerAdjustForLanguage::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107f0490 // FUNCTION: SHH360 0x8271f658
{
	xScale *= m_languageScale;
	yScale *= m_languageScale;
}






_UI::TUIControllerAdjustForAspectRatio::TUIControllerAdjustForAspectRatio(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f04e0 // FUNCTION: SHH360 0x82729d18
	: TUIControllerComponent(pParent, pScreen), m_aspectRatioOffset(0.0f, 0.0f, 0.0f), m_aspectRatioScale(1.0f)
{
}

void _UI::TUIControllerAdjustForAspectRatio::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f0560 // FUNCTION: SHH360 0x8272d308
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("XOffset", m_aspectRatioOffset.x);
	f.XML_Attr("YOffset", m_aspectRatioOffset.y);
	f.XML_Attr("Scale", m_aspectRatioScale);
}

void _UI::TUIControllerAdjustForAspectRatio::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f05c0 // FUNCTION: SHH360 0x8271f680
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_aspectRatioOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_aspectRatioOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Scale", m_aspectRatioScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerAdjustForAspectRatio::Init() // FUNCTION: SHH 0x107f0730 // FUNCTION: SHH360 0x82723078
{
	TUIController::Init();
	if (GetScreen()->GetScreenList()->GetManager()->GetUIAspectRatio() == m_eAspectRatio)
		Trigger(this);

}

void _UI::TUIControllerAdjustForAspectRatio::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107f0790 // FUNCTION: SHH360 0x8271f7b8
{
	position += m_aspectRatioOffset;
}

void _UI::TUIControllerAdjustForAspectRatio::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107f07b0 // FUNCTION: SHH360 0x8271f7f0
{
	xScale *= m_aspectRatioScale;
	yScale *= m_aspectRatioScale;
}






_UI::TUIControllerAdjustForPlatform::TUIControllerAdjustForPlatform(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0800 // FUNCTION: SHH360 0x82729f58
	: TUIControllerComponent(pParent, pScreen), m_platformOffset(0.0f, 0.0f, 0.0f), m_platformScale(1.0f)
{
}

void _UI::TUIControllerAdjustForPlatform::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f0880 // FUNCTION: SHH360 0x8272d380
{
	TUIControllerComponent::XML_Serialize(f);
	f.XML_Attr("XOffset", m_platformOffset.x);
	f.XML_Attr("YOffset", m_platformOffset.y);
	f.XML_Attr("Scale", m_platformScale);
}

void _UI::TUIControllerAdjustForPlatform::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f08e0 // FUNCTION: SHH360 0x8271f818
{
	TUIControllerComponent::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_platformOffset.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_platformOffset.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Scale", m_platformScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIControllerAdjustForPlatform::Init() // FUNCTION: SHH 0x107f0a50 // FUNCTION: SHH360 0x827230d8
{
	TUIController::Init();
	if (static_cast<int>(GetScreen()->GetScreenList()->GetManager()->GetUIAspectRatio()) == m_ePlatform)
		Trigger(this);

}
bool TUIControllerStreamGroup::m_sbCallbackInitRegistered;
void _UI::TUIControllerAdjustForPlatform::AdjustPosition(TVector& position) // FUNCTION: SHH 0x107f0ab0 // FUNCTION: SHH360 0x8271f950
{
	position += m_platformOffset;
}

void _UI::TUIControllerAdjustForPlatform::AdjustScale(float& xScale, float& yScale) // FUNCTION: SHH 0x107f0ad0 // FUNCTION: SHH360 0x8271f988
{
	xScale *= m_platformScale;
	yScale *= m_platformScale;
}

TUIControllerStreamGroup* TUIControllerStreamGroup::m_spCurrentGroup = 0;






_UI::TUIControllerStreamGroup::TUIControllerStreamGroup(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107f0b20 // FUNCTION: SHH360 0x8272a1a8
	: TUIController(pParent, pScreen), m_streamGroupIndex(-1)
{
}

_UI::TUIControllerStreamGroup::~TUIControllerStreamGroup() // FUNCTION: SHH 0x107f0ba0 // FUNCTION: SHH360 0x8272a398
{
	if (m_spCurrentGroup == this)
		m_spCurrentGroup = 0;


}

void _UI::TUIControllerStreamGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f0c20 // FUNCTION: SHH360 0x8272d3f8
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TriggerWhenLoaded", m_triggerWhenLoaded);
}

void _UI::TUIControllerStreamGroup::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f0c60 // FUNCTION: SHH360 0x8271f9b0
{
	TUIController::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TriggerWhenLoaded", m_triggerWhenLoaded, 0);
}

void _UI::TUIControllerStreamGroup::PreCache() // FUNCTION: SHH 0x107f0cb0 // FUNCTION: SHH360 0x82723138
{
	TUIController::PreCache();
	RegisterStreamGroup();
}

void _UI::TUIControllerStreamGroup::Init() // FUNCTION: SHH 0x107f0cd0 // FUNCTION: SHH360 0x8272a430
{
	TUIController::Init();
	RegisterStreamGroup();
	RegisterCallback();
}

void _UI::TUIControllerStreamGroup::AddStreamingScreenItem(_UI::TUIStreamingScreenItem* pItem) // FUNCTION: SHH 0x107f0d00 // FUNCTION: SHH360 0x8272b848
{
	m_dStreamingScreenItemList.Add(pItem);
}

void _UI::TUIControllerStreamGroup::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x107f0d20 // FUNCTION: SHH360 0x82723b98
{
	if (m_spCurrentGroup != this && m_spCurrentGroup)
		m_spCurrentGroup->Untrigger();
	if (IStandard->base.pIF->pStreamMgr)
	{
		if (!IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(m_streamGroupIndex))
			IStandard->base.pIF->pStreamMgr->LoadStreamGroup(m_streamGroupIndex);
		else
			OnStreamGroupLoaded();
	}
	m_spCurrentGroup = this;





}

void _UI::TUIControllerStreamGroup::FreeLevelData() // FUNCTION: SHH 0x107f0db0 // FUNCTION: SHH360 0x8271fa38
{


	if (m_spCurrentGroup == this && m_spCurrentGroup)

		m_spCurrentGroup->Untrigger();
}



void _UI::TUIControllerStreamGroup::Untrigger() // FUNCTION: SHH 0x107f0df0 // FUNCTION: SHH360 0x82723170
{
	if (m_spCurrentGroup == this)
	{
		m_spCurrentGroup = 0;
		for (int i = 0; i < m_dStreamingScreenItemList.Length(); ++i)
		{
			m_dStreamingScreenItemList[i]->OnStreamGroupUnloaded();
		}
	}

}

bool _UI::TUIControllerStreamGroup::IsRegistered() const // FUNCTION: SHH 0x107f0e60 // FUNCTION: SHH360 0x8271fa68
{
	return m_streamGroupIndex != -1;
}

void _UI::TUIControllerStreamGroup::RegisterStreamGroup() // FUNCTION: SHH 0x107f0e80 // FUNCTION: SHH360 0x8271fa80
{
	if (IsRegistered())
		return;
	
	if (IStandard->base.pIF->pStreamMgr)
		m_streamGroupIndex = IStandard->base.pIF->pStreamMgr->RegisterStreamGroup(
			GetName(), GetScreen()->GetScreenList()->GetManager()->GetUIStreamingBucketName(), 4);

}

void _UI::TUIControllerStreamGroup::RegisterCallback() // FUNCTION: SHH 0x107f0f90 // FUNCTION: SHH360 0x82723c30
{
	if (m_sbCallbackInitRegistered)
		return;
	m_sbCallbackInitRegistered = true;
	if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->RegisterStreamingCallback(StreamGroupCallback, 0);

}


void _UI::TUIControllerStreamGroup::OnStreamGroupLoaded() // FUNCTION: SHH 0x107f0fe0 // FUNCTION: SHH360 0x82723248
{
	for (int i = 0; i < m_dStreamingScreenItemList.Length(); ++i)
	{
		m_dStreamingScreenItemList[i]->OnStreamGroupLoaded();
	}
	
	GetScreen()->GetScreenList()->TriggerController(m_triggerWhenLoaded, this);
}

void _UI::TUIControllerStreamGroup::StreamGroupCallback(int groupIndex, void* pData) // FUNCTION: SHH 0x107f1060 // FUNCTION: SHH360 0x82723318
{
	if (!m_spCurrentGroup)
		return;
	
	Mem_PushCategory("Stream_UICallback", MEMORYGROUP_PROGRAMMING);
	if (m_spCurrentGroup->GetStreamGroupIndex() == groupIndex)
		m_spCurrentGroup->OnStreamGroupLoaded();
	Mem_PopCategory("Stream_UICallback");


}

#ifndef _XBOX
TUICursorController::TUICursorController(TUIController* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107f10b0
	: TUIControllerScreenItemModifier(pParent, pScreen)
{
	m_yOffset = 0.0f;
	m_xOffset = 0.0f;
}

TUICursorController::~TUICursorController() // FUNCTION: SHH 0x107f1100
{
}

TUICursorHoverController::TUICursorHoverController(TUIController* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107f1450
	: TUIControllerScreenItemModifier(pParent, pScreen), m_pScreenItem(0), m_bHovering(false), m_overrideWidth(0.0f), m_overrideHeight(0.0f)
{
}

TUICursorHoverController::~TUICursorHoverController() // FUNCTION: SHH 0x107f1500
{
}

void TUICursorController::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f1160
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("XOffset", m_xOffset);
	f.XML_Attr("YOffset", m_yOffset);
}

void TUICursorHoverController::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107f1580
{
	TUIControllerScreenItemModifier::XML_Serialize(f);
	f.XML_Attr("EnterTrigger", m_enterTrigger);
	f.XML_Attr("ExitTrigger", m_exitTrigger);
	f.XML_Attr("OverrideWidth", m_overrideWidth);
	f.XML_Attr("OverrideHeight", m_overrideHeight);
}

void TUICursorController::Untrigger() // FUNCTION: SHH 0x107f1320
{
	TUIController::Untrigger();
	static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->EnableCursor(false);
}

void TUICursorController::Tick(float elapsed) // FUNCTION: SHH 0x107f1350
{
	TVector position(0.0f, 0.0f, 0.0f);
	static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPos(position.x, position.y);
	position.x *= 1280.0f;
	position.y *= 720.0f;
	position.x -= m_xOffset;
	position.y -= m_yOffset;
	
	TUIScreenItem* pItem = GetTargetScreenItem();
	if (pItem)
		pItem->SetBasePosition(position);
}

void TUICursorHoverController::Trigger(TUIElement* pCaller) // FUNCTION: SHH 0x107f1750
{
	TUIController::Trigger(pCaller);
}

void TUICursorHoverController::Untrigger() // FUNCTION: SHH 0x107f1770
{
	TUIController::Untrigger();
}

void TUICursorHoverController::InitInLevel() // FUNCTION: SHH 0x107f1790
{
	m_pScreenItem = GetTargetScreenItem();
}

void TUICursorHoverController::Tick(float elapsed) // FUNCTION: SHH 0x107f17b0
{
	TUIScreenItem* pItem = m_pScreenItem;
	if (pItem && pItem->IsVisible())
	{
		TRectangle bounds;
		pItem->GetRenderBounds(bounds);
		if (m_overrideWidth > 0.0f)
		{
			bounds.x += (bounds.width - m_overrideWidth) * 0.5f;
			bounds.width = m_overrideWidth;
		}
		if (m_overrideHeight > 0.0f)
		{
			bounds.y += (bounds.height - m_overrideHeight) * 0.5f;
			bounds.height = m_overrideHeight;
		}
		if (static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsInBounds(bounds))
		{
			if (!m_bHovering)
			{
				GetScreen()->GetScreenList()->TriggerController(m_enterTrigger, this);
				m_bHovering = true;
			}
		}
		else if (m_bHovering)
		{
			GetScreen()->GetScreenList()->TriggerController(m_exitTrigger, this);
			m_bHovering = false;
		}
	}
	else
	{
		m_bHovering = false;
	}
}

void TUICursorController::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f11b0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("XOffset", m_xOffset, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YOffset", m_yOffset, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void TUICursorController::Trigger(TUIElement* pCaller) // FUNCTION: SHH 0x107f12c0
{
	TUIController::Trigger(pCaller);
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) ||
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->EnableCursor(true);
	}
}

void TUICursorHoverController::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107f15f0
{
	TUIControllerScreenItemModifier::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("EnterTrigger", m_enterTrigger, 0);
	aOptionsList.Opt_AddIDString("ExitTrigger", m_exitTrigger, 0);
	aOptionsList.Opt_AddFloat("OverrideWidth", m_overrideWidth, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("OverrideHeight", m_overrideHeight, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
#endif
// FUNCTION: SHH 0x107f3d20 ??_GTUIController@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a668
// FUNCTION: SHH 0x107f3e80 ??_GTUIControllerScriptTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a7a8
// FUNCTION: SHH 0x107f4030 ??_ETUIControllerConditionalTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a7f8
// FUNCTION: SHH 0x107f4070 ??1TUIControllerConditionalTrigger@_UI@@UAE@XZ // FUNCTION: SHH360 0x82724738
// FUNCTION: SHH 0x107f4210 ??_GTUIControllerScreenItemModifier@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a848
// FUNCTION: SHH 0x107f4460 ??_ETUIControllerComponent@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a8b8
// FUNCTION: SHH 0x107f4620 ??1TUIControllerComponent@_UI@@UAE@XZ // FUNCTION: SHH360 0x82724ba8
// FUNCTION: SHH 0x107f4680 ??_GTUIControllerTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a928
// FUNCTION: SHH 0x107f4850 ??_GTUIControllerRandomTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a978
// FUNCTION: SHH 0x107f4a00 ??_ETUIControllerInterpolationTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272a9c8
// FUNCTION: SHH 0x107f4be0 ??_GTUIControllerAlphaTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272aa18
// FUNCTION: SHH 0x107f4dc0 ??_GTUIControllerMovementTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272aa68
// FUNCTION: SHH 0x107f4fa0 ??_ETUIControllerScaleTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272aab8
// FUNCTION: SHH 0x107f5180 ??_GTUIControllerRotationTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272ab08
// FUNCTION: SHH 0x107f5360 ??_ETUIControllerLerpTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272ab58
// FUNCTION: SHH 0x107f5540 ??_ETUIControllerColorTimer@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272aba8
// FUNCTION: SHH 0x107f5700 ??_GTUIControllerOnOffSwitch@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272abf8
// FUNCTION: SHH 0x107f58a0 ??_ETUIControllerAlphaChanger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272ac68
// FUNCTION: SHH 0x107f5a40 ??_GTUIControllerScaleChanger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272acd8
// FUNCTION: SHH 0x107f5be0 ??_GTUIControllerPositionChanger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272ad48
// FUNCTION: SHH 0x107f5d80 ??_ETUIInputTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x827202e8
// FUNCTION: SHH 0x107f5f50 ??_GTUIControllerInputListener@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272adb8
// FUNCTION: SHH 0x107f6100 ??_ETUIControllerInputDisable@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272ae08
// FUNCTION: SHH 0x107f6260 ??_ETUIControllerInputFocusChanger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272ae70
// FUNCTION: SHH 0x107f6400 ??_ETUIControllerScreenChanger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272aee0
// FUNCTION: SHH 0x107f65a0 ??_ETUIControllerSound@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272af50
// FUNCTION: SHH 0x107f6750 ??_GTUIControllerDialogue@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272afa0
// FUNCTION: SHH 0x107f6790 ??1TUIControllerDialogue@_UI@@UAE@XZ // FUNCTION: SHH360 0x82727258
// FUNCTION: SHH 0x107f6950 ??1TUIControllerScreenItemModifier@_UI@@UAE@XZ // FUNCTION: SHH360 0x82724958
// FUNCTION: SHH 0x107f69b0 ??_GTUIControllerTextSwitcher@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272aff0
// FUNCTION: SHH 0x107f6b70 ??_ETUIControllerTextColorSwitcher@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b040
// FUNCTION: SHH 0x107f6d30 ??_GTUIControllerTextFontSwitcher@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b090
// FUNCTION: SHH 0x107f6ef0 ??_GTUIControllerStartingLineChanger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b0e0
// FUNCTION: SHH 0x107f7090 ??_GTUIControllerForegroundScreenTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b150
// FUNCTION: SHH 0x107f71f0 ??_ETUIControllerBackgroundScreenTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b1b8
// FUNCTION: SHH 0x107f7350 ??_GTUIControllerTextureSwitcher@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b220
// FUNCTION: SHH 0x107f74b0 ??_ETUIControllerMeshSwitcher@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b270
// FUNCTION: SHH 0x107f7670 ??_ETUIControllerTextureColorSwitcher@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b2c0
// FUNCTION: SHH 0x107f7810 ??_ETUIControllerGameFreezeTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b330
// FUNCTION: SHH 0x107f7970 ??_ETUIControllerGameOverrideFreezeTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b398
// FUNCTION: SHH 0x107f7ad0 ??_ETUIControllerGameResumeFreezeTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b400
// FUNCTION: SHH 0x107f7c30 ??_GTUIControllerMapLaunchTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b468
// FUNCTION: SHH 0x107f7df0 ??_GTUIControllerAnimatedTexture@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b4d8
// FUNCTION: SHH 0x107f7fa0 ??_GTUIControllerMovie@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b528
// FUNCTION: SHH 0x107f8100 ??_GTUIControllerVisualEffectTrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b578
// FUNCTION: SHH 0x107f82b0 ??_GTUIControllerTriggerRandom@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b5c8
// FUNCTION: SHH 0x107f8450 ??_ETUIControllerUntrigger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b638
// FUNCTION: SHH 0x107f85f0 ??_GTUIControllerAdjustForLanguage@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b6a8
// FUNCTION: SHH 0x107f8790 ??_ETUIControllerAdjustForAspectRatio@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b718
// FUNCTION: SHH 0x107f8930 ??_ETUIControllerAdjustForPlatform@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b788
// FUNCTION: SHH 0x107f8ad0 ??_ETUIControllerStreamGroup@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x8272b7f8
// FUNCTION: SHH 0x107f8c80 ??_GTUICursorController@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107f8de0 ??_ETUICursorHoverController@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x107f8f80 ??0?$TArray@PAUTUIInputTrigger@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x8271fb80
template TArray<_UI::TUIInputTrigger*>::TArray();
// FUNCTION: SHH 0x107f9000 ??1?$TArray@PAUTUIInputTrigger@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82723370
template TArray<_UI::TUIInputTrigger*>::~TArray();
// FUNCTION: SHH 0x107f90f0 ?OnHeapSwitch@?$TArray@PAUTUIInputTrigger@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x8271fbd8
template void TArray<_UI::TUIInputTrigger*>::OnHeapSwitch();
// FUNCTION: SHH 0x107f9130 ?OnHeapReset@?$TArray@PAUTUIInputTrigger@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x827233e8
template void TArray<_UI::TUIInputTrigger*>::OnHeapReset();
// FUNCTION: SHH 0x107f91f0 ??0?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x8271fc00
template TArray<_UI::TUIStreamingScreenItem*>::TArray();
// FUNCTION: SHH 0x107f9270 ??1?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82723450
template TArray<_UI::TUIStreamingScreenItem*>::~TArray();
// FUNCTION: SHH 0x107f9360 ?OnHeapSwitch@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x8271fc58
template void TArray<_UI::TUIStreamingScreenItem*>::OnHeapSwitch();
// FUNCTION: SHH 0x107f93a0 ?OnHeapReset@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x827234c8
template void TArray<_UI::TUIStreamingScreenItem*>::OnHeapReset();
// FUNCTION: SHH 0x107f9460 ?Add@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEHABQAUTUIStreamingScreenItem@_UI@@@Z // FUNCTION: SHH360 0x8272a4a8
template int TArray<_UI::TUIStreamingScreenItem*>::Add(_UI::TUIStreamingScreenItem* const&);
// FUNCTION: SHH 0x107f95c0 ??$rtti_cast@UTUITextScreenItem@_UI@@@@YAPAUTUITextScreenItem@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x827204e0
template _UI::TUITextScreenItem* rtti_cast<_UI::TUITextScreenItem>(TRTTI*);
// FUNCTION: SHH 0x107f9630 ??$rtti_cast@UTUIHeavyTextureScreenItem@_UI@@@@YAPAUTUIHeavyTextureScreenItem@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82720550
template _UI::TUIHeavyTextureScreenItem* rtti_cast<_UI::TUIHeavyTextureScreenItem>(TRTTI*);
// FUNCTION: SHH 0x107f96a0 ??$ClearAndDelete@U?$TArray@PAUTUIInputTrigger@_UI@@@@@@YAXAAU?$TArray@PAUTUIInputTrigger@_UI@@@@@Z // FUNCTION: SHH360 0x82723c78
template void ClearAndDelete<TArray<_UI::TUIInputTrigger*> >(TArray<_UI::TUIInputTrigger*>&);
// FUNCTION: SHH 0x107f98c0 ??$rtti_cast@UTUIWordWrappedTextScreenItem@_UI@@@@YAPAUTUIWordWrappedTextScreenItem@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x827205c0
template _UI::TUIWordWrappedTextScreenItem* rtti_cast<_UI::TUIWordWrappedTextScreenItem>(TRTTI*);
// FUNCTION: SHH 0x107f9930 ??$rtti_cast@UTUITextureScreenItem@_UI@@@@YAPAUTUITextureScreenItem@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82720630
template _UI::TUITextureScreenItem* rtti_cast<_UI::TUITextureScreenItem>(TRTTI*);
// FUNCTION: SHH 0x107f99a0 ??$rtti_cast@UTUIMeshScreenItem@_UI@@@@YAPAUTUIMeshScreenItem@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x827206a0
template _UI::TUIMeshScreenItem* rtti_cast<_UI::TUIMeshScreenItem>(TRTTI*);
// FUNCTION: SHH 0x107f9a10 ??_E?$TArray@PAUTUIInputTrigger@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82723530
// FUNCTION: SHH 0x107f9a50 ??_G?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82723580
// FUNCTION: SHH 0x107f9a90 ?Clear@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXXZ // FUNCTION: SHH360 0x827235d0
template void TArray<_UI::TUIInputTrigger*>::Clear();
// FUNCTION: SHH 0x107f9b10 ?At@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEAAPAUTUIInputTrigger@_UI@@H@Z // FUNCTION: SHH360 0x8271fcd0
template _UI::TUIInputTrigger*& TArray<_UI::TUIInputTrigger*>::At(int);
// FUNCTION: SHH 0x107f9c00 ?At@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEAAPAUTUIStreamingScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x8271fd78
template _UI::TUIStreamingScreenItem*& TArray<_UI::TUIStreamingScreenItem*>::At(int);
// FUNCTION: SHH 0x107f9cf0 ?Expand@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82723dc8
template void TArray<_UI::TUIStreamingScreenItem*>::Expand(int);
// FUNCTION: SHH 0x107f9d90 ?MoveToNewBuffer@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82723618
template void TArray<_UI::TUIStreamingScreenItem*>::MoveToNewBuffer();
// FUNCTION: SHH 0x107fa380 ?Add@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEHABQAUTUIInputTrigger@_UI@@@Z // FUNCTION: SHH360 0x8272a588
template int TArray<_UI::TUIInputTrigger*>::Add(_UI::TUIInputTrigger* const&);
// FUNCTION: SHH 0x107fa4e0 ?SetAllocLength@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x827236a8
template void TArray<_UI::TUIStreamingScreenItem*>::SetAllocLength(int);
// FUNCTION: SHH 0x107fa690 ?Allocate@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@CAPAPAUTUIStreamingScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x8271fe40
template _UI::TUIStreamingScreenItem** TArray<_UI::TUIStreamingScreenItem*>::Allocate(int);
// FUNCTION: SHH 0x107fa6e0 ?Expand@?$TArray@PAUTUIInputTrigger@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82724080
template void TArray<_UI::TUIInputTrigger*>::Expand(int);
// FUNCTION: SHH 0x107fa780 ?MoveToNewBuffer@?$TArray@PAUTUIInputTrigger@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x827237c0
template void TArray<_UI::TUIInputTrigger*>::MoveToNewBuffer();
// FUNCTION: SHH 0x107fa830 ?Erase@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEXPAPAUTUIStreamingScreenItem@_UI@@0@Z // FUNCTION: SHH360 0x82720910
template void TArray<_UI::TUIStreamingScreenItem*>::Erase(_UI::TUIStreamingScreenItem**, _UI::TUIStreamingScreenItem**);
// FUNCTION: SHH 0x107fa910 ?SetAllocLength@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82723850
template void TArray<_UI::TUIInputTrigger*>::SetAllocLength(int);
// FUNCTION: SHH 0x107faac0 ?Allocate@?$TArray@PAUTUIInputTrigger@_UI@@@@CAPAPAUTUIInputTrigger@_UI@@H@Z // FUNCTION: SHH360 0x8271fea8
template _UI::TUIInputTrigger** TArray<_UI::TUIInputTrigger*>::Allocate(int);
// FUNCTION: SHH 0x107fab10 ?Erase@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXPAPAUTUIInputTrigger@_UI@@0@Z // FUNCTION: SHH360 0x82720a00
template void TArray<_UI::TUIInputTrigger*>::Erase(_UI::TUIInputTrigger**, _UI::TUIInputTrigger**);

// FUNCTION: SHH 0x107f8e20 ??C?$TResource@UTRndMovieFile@@@@QAEPAUTRndMovieFile@@XZ // FUNCTION: SHH360 0x827203c0
// FUNCTION: SHH 0x107f9760 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyFormatter@@QAEXABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z // FUNCTION: SHH360 0x8272b9e0
// FUNCTION: SHH 0x107f9e40 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z // Template body or instantiation still needed. // FUNCTION: SHH360 0x8272b878
// FUNCTION: SHH 0x107f9f30 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z // Template body or instantiation still needed. // FUNCTION: SHH360 0x8272b928
// FUNCTION: SHH 0x107fa050 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z // FUNCTION: SHH360 0x82723e70
// FUNCTION: SHH 0x107fa250 ??$XML_ElementInstanceList@UTUIInputTrigger@_UI@@UTUIInputTriggerSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIInputTriggerSerializer@_UI@@AAU?$TArray@PAUTUIInputTrigger@_UI@@@@H@Z // FUNCTION: SHH360 0x82720778

// FUNCTION: SHH 0x107f1940 static ValidateName // FUNCTION: SHH360 0x8271ce20 static ValidateName // XML-name validation helper from TXMLPropertyFormatter.h.

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8271cda8 logf
// FUNCTION: SHH360 0x8271cdf8 ??0TParamsMapSet@@QAA@XZ
// FUNCTION: SHH360 0x8271e070 ??1TUIInputTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x8271fb50 ??0?$TResource@UTRndMovieFile@@@@QAA@PAUTResource_Base@@@Z
// FUNCTION: SHH360 0x8271fb58 ?IsPtrValid@?$TResource@UTRndMovieFile@@@@QBA_NXZ
// FUNCTION: SHH360 0x8271fbf8 ?Length@?$TArray@PAUTUIInputTrigger@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x8271fc78 ?Length@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x8271fc80 ?Length@?$TArray@PAUTUITextLine@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x8271fc88 ??$Unlock@UTRndMovieFile@@@TResourceManager@@QAA_NAAU?$TResource@UTRndMovieFile@@@@_N@Z
// FUNCTION: SHH360 0x8271fc98 ??$Lock@UTRndMovieFile@@@TResourceManager@@QAA_NAAU?$TResource@UTRndMovieFile@@@@PAUTTextReaderParams@@@Z
// FUNCTION: SHH360 0x8271fca0 ?IsPtrType@?$type_utils@PAUTUIStreamingScreenItem@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x8271fca8 ?IsInGlobalHeap@?$type_utils@PAUTUIStreamingScreenItem@_UI@@@@SA_NPBUTUIStreamingScreenItem@_UI@@@Z
// FUNCTION: SHH360 0x8271fcb0 ?Begin@?$TArray@PAUTUIInputTrigger@_UI@@@@QAAPAPAUTUIInputTrigger@_UI@@XZ
// FUNCTION: SHH360 0x8271fcb8 ?End@?$TArray@PAUTUIInputTrigger@_UI@@@@QAAPAPAUTUIInputTrigger@_UI@@XZ
// FUNCTION: SHH360 0x8271fd58 ?Begin@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAAPAPAUTUIStreamingScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x8271fd60 ?End@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAAPAPAUTUIStreamingScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x8271fe00 ??$GetResource@UTRndMovieFile@@@TResourceManager@@QAAXAAU?$TResource@UTRndMovieFile@@@@ABUTIDString@@I@Z
// FUNCTION: SHH360 0x8271fe38 ??$DestroyOpt@PAPAUTUIInputTrigger@_UI@@@detail@opt@@YAXPAPAUTUIInputTrigger@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8271fe68 ??$DestroyOpt@PAPAUTUIStreamingScreenItem@_UI@@@detail@opt@@YAXPAPAUTUIStreamingScreenItem@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8271fe70 ?IsPtrType@?$type_utils@PAUTUIInputTrigger@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x8271fe78 ?IsInGlobalHeap@?$type_utils@PAUTUIInputTrigger@_UI@@@@SA_NPBUTUIInputTrigger@_UI@@@Z
// FUNCTION: SHH360 0x8271fe80 ??$UninitializedCopyOpt@PAPAUTUIStreamingScreenItem@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUIStreamingScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8271fed0 ??$MoveOpt@PAUTUIStreamingScreenItem@_UI@@@detail@opt@@YAXPAPAUTUIStreamingScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8271fef0 ??$UninitializedCopyOpt@PAPAUTUIInputTrigger@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUIInputTrigger@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8271ff18 ??$MoveOpt@PAUTUIInputTrigger@_UI@@@detail@opt@@YAXPAPAUTUIInputTrigger@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82720490 ?GetPtr@?$TResource@UTRndMovieFile@@@@QAAPAUTRndMovieFile@@XZ
// FUNCTION: SHH360 0x827204d0 ??A?$TArray@PAUTUIInputTrigger@_UI@@@@QAAAAPAUTUIInputTrigger@_UI@@H@Z
// FUNCTION: SHH360 0x827204d8 ??A?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAAAAPAUTUIStreamingScreenItem@_UI@@H@Z
// FUNCTION: SHH360 0x82720710 ??$GetResource@UTRndMovieFile@@@TResourceManager@@QAAXAAU?$TResource@UTRndMovieFile@@@@ABUTFileName@@I@Z
// FUNCTION: SHH360 0x82720768 ??$Destroy@PAPAUTUIInputTrigger@_UI@@@opt@@YAXPAPAUTUIInputTrigger@_UI@@0@Z
// FUNCTION: SHH360 0x82720770 ??$Destroy@PAPAUTUIStreamingScreenItem@_UI@@@opt@@YAXPAPAUTUIStreamingScreenItem@_UI@@0@Z
// FUNCTION: SHH360 0x827208e8 ??$UninitializedCopy@PAPAUTUIStreamingScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUIStreamingScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x827209b8 ??$Move@PAPAUTUIStreamingScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUIStreamingScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x827209d8 ??$UninitializedCopy@PAPAUTUIInputTrigger@_UI@@PAPAU12@@opt@@YAXPAPAUTUIInputTrigger@_UI@@00@Z
// FUNCTION: SHH360 0x82720aa8 ??$Move@PAPAUTUIInputTrigger@_UI@@PAPAU12@@opt@@YAXPAPAUTUIInputTrigger@_UI@@00@Z
// FUNCTION: SHH360 0x82724500 ??1TUIControllerScriptTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82724df0 ??1TUIControllerTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82725060 ??1TUIControllerRandomTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82725240 ??1TUIControllerInterpolationTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82725420 ??1TUIControllerAlphaTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x827255f0 ??1TUIControllerMovementTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x827257d0 ??1TUIControllerScaleTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82725990 ??1TUIControllerRotationTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82725b58 ??1TUIControllerLerpTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82725d10 ??1TUIControllerColorTimer@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82725ed8 ??1TUIControllerOnOffSwitch@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82726108 ??1TUIControllerAlphaChanger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82726338 ??1TUIControllerScaleChanger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82726570 ??1TUIControllerPositionChanger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x827269c0 ??1TUIControllerInputDisable@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82726bd8 ??1TUIControllerInputFocusChanger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82726df0 ??1TUIControllerScreenChanger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82727018 ??1TUIControllerSound@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82727498 ??1TUIControllerTextSwitcher@_UI@@UAA@XZ
// FUNCTION: SHH360 0x827276c8 ??1TUIControllerTextColorSwitcher@_UI@@UAA@XZ
// FUNCTION: SHH360 0x827278f8 ??1TUIControllerTextFontSwitcher@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82727b28 ??1TUIControllerStartingLineChanger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82727d40 ??1TUIControllerForegroundScreenTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82727f50 ??1TUIControllerBackgroundScreenTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82728440 ??1TUIControllerMeshSwitcher@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82728668 ??1TUIControllerTextureColorSwitcher@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82728888 ??1TUIControllerGameFreezeTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82728aa0 ??1TUIControllerGameOverrideFreezeTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82728ca8 ??1TUIControllerGameResumeFreezeTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82728ec0 ??1TUIControllerMapLaunchTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x827290f8 ??1TUIControllerAnimatedTexture@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82729608 ??1TUIControllerVisualEffectTrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82729858 ??1TUIControllerTriggerRandom@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82729a70 ??1TUIControllerUntrigger@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82729cb0 ??1TUIControllerAdjustForLanguage@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82729ef0 ??1TUIControllerAdjustForAspectRatio@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82729fc8 ?XML_GetName@TUIControllerAdjustForPlatform@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x8272a140 ??1TUIControllerAdjustForPlatform@_UI@@UAA@XZ
