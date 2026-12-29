#ifndef UICONTROLLERS_H
#define UICONTROLLERS_H

#include "IUIManager.h"
#ifdef _XBOX
#include "GObjects/GO.h"
#endif
#include "GSound.h"
#include "StdMathVector.h"
#include "StdColor.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndMovieFile;
struct TRndPlaybackInterface;
struct TRndTexture;
namespace _UI
{
struct TUIStreamingScreenItem;

struct TUIInputTrigger : public TUIElement
{
#ifdef _XBOX
	TUIInputTrigger();
#else
	TUIInputTrigger(TUIScreen* pScreen);
#endif
	UI_XML_DECLARE("InputTrigger") // FUNCTION: SHH 0x107f5c60 // FUNCTION: SHH360 0x8271e050
	RTTI_DECLARE(TUIInputTrigger, TUIElement) // FUNCTION: SHH 0x107f5c80 // FUNCTION: SHH 0x107f5cb0 // FUNCTION: SHH 0x107f5d30 // FUNCTION: SHH 0x107f5d60 // FUNCTION: SHH360 0x8271ff38 // FUNCTION: SHH360 0x8271ff70 // FUNCTION: SHH360 0x82720000 // FUNCTION: SHH360 0x8271e060
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	bool ProcessInput();
#ifdef _XBOX
	INPUT_STREAM GetInputStream() const;
	COMMAND GetCommand() const { return m_eCommand; } // FUNCTION: SHH360 0x8271cf28
#else
	unsigned char GetInputStream() const;
	unsigned char GetCommand() const { return static_cast<unsigned char>(m_eCommand); }
#endif
	TIDString GetTriggerItem() const { return m_triggerItem; } // FUNCTION: SHH 0x107f5f90 // FUNCTION: SHH360 0x8271cf30
	float GetTimeUntilNextScan() const { return m_timeToWaitBetweenScans; } // FUNCTION: SHH360 0x8271cf50
private:
#ifndef _XBOX
	TUIScreen* m_pScreen;
#endif
	TIDString m_triggerItem;
#ifdef _XBOX
	COMMAND m_eCommand;
#else
	TIDString m_cursorBounds;
	int m_eCommand;
#endif
	float m_timeToWaitBetweenScans;
	bool m_bIgnoreUntilReleased;
};

struct TUIController : public TUIElement
{
	TUIController(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIController();








	UI_XML_DECLARE("Controller") // FUNCTION: SHH 0x107f3bf0 // FUNCTION: SHH360 0x827241c8
	RTTI_DECLARE(TUIController, TUIElement) // FUNCTION: SHH 0x107f3c10 // FUNCTION: SHH 0x107f3c40 // FUNCTION: SHH 0x107f3cc0 // FUNCTION: SHH 0x107f3cf0 // FUNCTION: SHH360 0x827241e8 // FUNCTION: SHH360 0x82724220 // FUNCTION: SHH360 0x827242b0 // FUNCTION: SHH360 0x827241d8
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	virtual TUIElement* Find(const TIDString& name);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();



	virtual void FreeLevelData() {} // FUNCTION: SHH 0x107f3d10 // FUNCTION: SHH360 0x8271cf58
	void GetChildren(TArray<TUIController *>& dChildren, bool bIncludeRoot);
	TUIController* GetChild(TIDString) const;


	TUIScreen* GetScreen() const { return m_pScreen; } // FUNCTION: SHH360 0x8271cf60
	TUIController* GetParent() const { return m_pParent; }
private:
	TArray<TUIController *> m_dChildren;
	TArray<TIDString> m_dAdditionalTriggerItemList;
	TUIScreen* m_pScreen;
	TUIController* m_pParent;
};

struct TUIControllerScreenItemModifier : public TUIController
{
	TUIControllerScreenItemModifier(TUIController* pParent, TUIScreen* pScreen);


















	RTTI_DECLARE(TUIControllerScreenItemModifier, TUIController) // FUNCTION: SHH 0x107f4110 // FUNCTION: SHH 0x107f4140 // FUNCTION: SHH 0x107f41c0 // FUNCTION: SHH 0x107f41f0 // FUNCTION: SHH360 0x82724858 // FUNCTION: SHH360 0x82724890 // FUNCTION: SHH360 0x82724920 // FUNCTION: SHH360 0x82724810 // FUNCTION: SHH360 0x82724800 // FUNCTION: SHH360 0x82724820
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);


	void SetTargetScreenItemName(TIDString name) { m_targetScreenItemName = name; }
	TIDString GetTargetScreenItemName() const { return m_targetScreenItemName; } // FUNCTION: SHH 0x107f4290 // FUNCTION: SHH360 0x8271cf68
	TUIScreenItem* GetTargetScreenItem() const;
private:
	TIDString m_targetScreenItemName;
};

struct TUIControllerComponent : public TUIControllerScreenItemModifier
{
	TUIControllerComponent(TUIController* pParent, TUIScreen* pScreen);




	RTTI_DECLARE(TUIControllerComponent, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f42e0 // FUNCTION: SHH 0x107f4310 // FUNCTION: SHH 0x107f4390 // FUNCTION: SHH 0x107f43c0 // FUNCTION: SHH360 0x82724aa8 // FUNCTION: SHH360 0x82724ae0 // FUNCTION: SHH360 0x82724b70 // FUNCTION: SHH360 0x82724a20 // FUNCTION: SHH360 0x82724a10 // FUNCTION: SHH360 0x82724a70
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Trigger(TUIElement* pCaller);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Untrigger();


	virtual void OnComponentAdded(TUIScreenItem* pScreenItem) {} // FUNCTION: SHH 0x107f43e0 // FUNCTION: SHH360 0x82724a30
	virtual void OnComponentRemoved(TUIScreenItem* pScreenItem) {} // FUNCTION: SHH 0x107f43f0 // FUNCTION: SHH360 0x82724a38

	virtual void AdjustPosition(TVector& position) {} // FUNCTION: SHH 0x107f4400 // FUNCTION: SHH360 0x82724a40
	virtual void AdjustScale(float& xScale, float& yScale) {} // FUNCTION: SHH 0x107f4410 // FUNCTION: SHH360 0x82724a48
	virtual void AdjustAlpha(float& alpha) {} // FUNCTION: SHH 0x107f4420 // FUNCTION: SHH360 0x82724a50
	virtual void AdjustColor(TColor& color) {} // FUNCTION: SHH 0x107f4430 // FUNCTION: SHH360 0x82724a58
	virtual void AdjustRotation(int& rotation) {} // FUNCTION: SHH 0x107f4440 // FUNCTION: SHH360 0x82724a60
	virtual void AdjustLerp(float& lerpPercent) {} // FUNCTION: SHH 0x107f4450 // FUNCTION: SHH360 0x82724a68
};

struct TUIControllerScriptTrigger : public TUIController
{
	TUIControllerScriptTrigger(TUIController* pParent, TUIScreen* pScreen);






	UI_XML_DECLARE("ScriptTrigger") // FUNCTION: SHH 0x107f3d60 // FUNCTION: SHH360 0x82724398
	RTTI_DECLARE(TUIControllerScriptTrigger, TUIController) // FUNCTION: SHH 0x107f3d80 // FUNCTION: SHH 0x107f3db0 // FUNCTION: SHH 0x107f3e30 // FUNCTION: SHH 0x107f3e60 // FUNCTION: SHH360 0x82724400 // FUNCTION: SHH360 0x82724438 // FUNCTION: SHH360 0x827244c8 // FUNCTION: SHH360 0x827243b8 // FUNCTION: SHH360 0x827243a8 // FUNCTION: SHH360 0x827243c8
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	TIDString GetScriptFunctionName() const;
private:
	TIDString m_scriptFunctionName;
	TIDString m_scriptMessage;
};

struct TUIControllerConditionalTrigger : public TUIController
{
	TUIControllerConditionalTrigger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("ConditionalTrigger") // FUNCTION: SHH 0x107f3f10 // FUNCTION: SHH360 0x827245d0
	RTTI_DECLARE(TUIControllerConditionalTrigger, TUIController) // FUNCTION: SHH 0x107f3f30 // FUNCTION: SHH 0x107f3f60 // FUNCTION: SHH 0x107f3fe0 // FUNCTION: SHH 0x107f4010 // FUNCTION: SHH360 0x82724638 // FUNCTION: SHH360 0x82724670 // FUNCTION: SHH360 0x82724700 // FUNCTION: SHH360 0x827245f0 // FUNCTION: SHH360 0x827245e0 // FUNCTION: SHH360 0x82724600
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	TIDString GetScriptFunctionName() const;
private:
	TIDString m_scriptFunctionName;
	TIDString m_scriptMessage;
	TIDString m_triggerOnSuccess;
	TIDString m_triggerOnFailure;
};

struct TUIControllerTriggerRandom : public TUIController
{
	TUIControllerTriggerRandom(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("TriggerRandom") // FUNCTION: SHH 0x107f8190 // FUNCTION: SHH360 0x827296f0
	RTTI_DECLARE(TUIControllerTriggerRandom, TUIController) // FUNCTION: SHH 0x107f81b0 // FUNCTION: SHH 0x107f81e0 // FUNCTION: SHH 0x107f8260 // FUNCTION: SHH 0x107f8290 // FUNCTION: SHH360 0x82729758 // FUNCTION: SHH360 0x82729790 // FUNCTION: SHH360 0x82729820 // FUNCTION: SHH360 0x82729710 // FUNCTION: SHH360 0x82729700 // FUNCTION: SHH360 0x82729720
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TArray<TIDString> m_dRandomTriggerList;
};

struct TUIControllerUntrigger : public TUIController
{
	TUIControllerUntrigger(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("Untrigger") // FUNCTION: SHH 0x107f8330 // FUNCTION: SHH360 0x82729908
	RTTI_DECLARE(TUIControllerUntrigger, TUIController) // FUNCTION: SHH 0x107f8350 // FUNCTION: SHH 0x107f8380 // FUNCTION: SHH 0x107f8400 // FUNCTION: SHH 0x107f8430 // FUNCTION: SHH360 0x82729970 // FUNCTION: SHH360 0x827299a8 // FUNCTION: SHH360 0x82729a38 // FUNCTION: SHH360 0x82729928 // FUNCTION: SHH360 0x82729918 // FUNCTION: SHH360 0x82729938
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_targetController;
};

struct TUIControllerTimer : public TUIControllerComponent
{
	TUIControllerTimer(TUIController* pParent, TUIScreen* pScreen);








	UI_XML_DECLARE("Timer") // FUNCTION: SHH 0x107f44e0 // FUNCTION: SHH360 0x82724c80
	RTTI_DECLARE(TUIControllerTimer, TUIControllerComponent) // FUNCTION: SHH 0x107f4500 // FUNCTION: SHH 0x107f4530 // FUNCTION: SHH 0x107f45b0 // FUNCTION: SHH 0x107f45e0 // FUNCTION: SHH360 0x82724cf0 // FUNCTION: SHH360 0x82724d28 // FUNCTION: SHH360 0x82724db8 // FUNCTION: SHH360 0x82724ca0 // FUNCTION: SHH360 0x82724c90 // FUNCTION: SHH360 0x82724cb8
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Tick(float elapsed);
	virtual void OnTimerFinished();


	float GetTimeRemaining() const { return m_timeRemaining; } // FUNCTION: SHH360 0x8271cf88
	float GetOriginalTime() const { return m_originalTime; } // FUNCTION: SHH360 0x8271cf90
	void SetOriginalTime(float time) { m_originalTime = time; }
	float GetElapsedPercent() const { return 1.0f - GetTimeRemaining() / GetOriginalTime(); } // FUNCTION: SHH360 0x8271cf98

	virtual bool IsTriggered() const { return m_bTriggered; } // FUNCTION: SHH 0x107f4600 // FUNCTION: SHH360 0x82724cb0
	void SetTriggerWhenFinished(TIDString);
protected:


	void SetTimeRemaining(float time) { m_timeRemaining = time; } // FUNCTION: SHH360 0x8271cfb8
private:
	float m_originalTime;
	float m_timeRemaining;
	TIDString m_triggerWhenFinished;
	bool m_bTriggered;
};

struct TUIControllerRandomTimer : public TUIControllerTimer
{
	TUIControllerRandomTimer(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("RandomTimer") // FUNCTION: SHH 0x107f4720 // FUNCTION: SHH360 0x82724ef8
	RTTI_DECLARE(TUIControllerRandomTimer, TUIControllerTimer) // FUNCTION: SHH 0x107f4740 // FUNCTION: SHH 0x107f4770 // FUNCTION: SHH 0x107f4800 // FUNCTION: SHH 0x107f4830 // FUNCTION: SHH360 0x82724f60 // FUNCTION: SHH360 0x82724f98 // FUNCTION: SHH360 0x82725028 // FUNCTION: SHH360 0x82724f18 // FUNCTION: SHH360 0x82724f08 // FUNCTION: SHH360 0x82724f28
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	float m_minRandomTime;
	float m_maxRandomTime;
};

enum UIInterpolationType
{
	UIInterpolation_Linear = 0,
	UIInterpolation_Sinewave = 1,
	UIInterpolation_Exponential = 2,
	UIInterpolation_Logarithmic = 3,
	UIInterpolation_Count = 4
};

struct TUIControllerInterpolationTimer : public TUIControllerTimer
{
	TUIControllerInterpolationTimer(TUIController* pParent, TUIScreen* pScreen);
	RTTI_DECLARE(TUIControllerInterpolationTimer, TUIControllerTimer) // FUNCTION: SHH 0x107f48f0 // FUNCTION: SHH 0x107f4920 // FUNCTION: SHH 0x107f49b0 // FUNCTION: SHH 0x107f49e0 // FUNCTION: SHH360 0x82725140 // FUNCTION: SHH360 0x82725178 // FUNCTION: SHH360 0x82725208 // FUNCTION: SHH360 0x827250f8 // FUNCTION: SHH360 0x827250e8 // FUNCTION: SHH360 0x82725108
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Tick(float elapsed);
	virtual void InterpolateValue(float) = 0;
private:
	UIInterpolationType m_eInterpolationType;
};

struct TUIControllerAlphaTimer : public TUIControllerInterpolationTimer
{
	TUIControllerAlphaTimer(TUIController* pParent, TUIScreen* pScreen);
	UI_XML_DECLARE("AlphaTimer") // FUNCTION: SHH 0x107f4aa0 // FUNCTION: SHH360 0x827252b8
	RTTI_DECLARE(TUIControllerAlphaTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f4ac0 // FUNCTION: SHH 0x107f4af0 // FUNCTION: SHH 0x107f4b90 // FUNCTION: SHH 0x107f4bc0 // FUNCTION: SHH360 0x82725320 // FUNCTION: SHH360 0x82725358 // FUNCTION: SHH360 0x827253e8 // FUNCTION: SHH360 0x827252d8 // FUNCTION: SHH360 0x827252c8 // FUNCTION: SHH360 0x827252e8
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustAlpha(float& alpha);
	virtual void OnTimerFinished();
	void SetStartAlpha(float);
	void SetEndAlpha(float);
private:
	float m_startAlpha;
	float m_endAlpha;
	float m_currentAlpha;
	bool m_bSetAlphaWhenStarted;
	bool m_bSetAlphaWhenFinished;
	bool m_bSetVisibleWhenStarted;
	bool m_bSetInvisibleWhenFinished;
};

struct TUIControllerMovementTimer : public TUIControllerInterpolationTimer
{
	TUIControllerMovementTimer(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("MovementTimer") // FUNCTION: SHH 0x107f4c80 // FUNCTION: SHH360 0x82725488
	RTTI_DECLARE(TUIControllerMovementTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f4ca0 // FUNCTION: SHH 0x107f4cd0 // FUNCTION: SHH 0x107f4d70 // FUNCTION: SHH 0x107f4da0 // FUNCTION: SHH360 0x827254f0 // FUNCTION: SHH360 0x82725528 // FUNCTION: SHH360 0x827255b8 // FUNCTION: SHH360 0x827254a8 // FUNCTION: SHH360 0x82725498 // FUNCTION: SHH360 0x827254b8
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustPosition(TVector& position);


	void SetStartOffset(const TVector& startOffset) { m_startOffset = startOffset; }
	void SetEndOffset(const TVector& endOffset) { m_endOffset = endOffset; }
private:
	TVector m_startOffset;
	TVector m_endOffset;
	TVector m_currentOffset;
};

struct TUIControllerScaleTimer : public TUIControllerInterpolationTimer
{
	TUIControllerScaleTimer(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("ScaleTimer") // FUNCTION: SHH 0x107f4e60 // FUNCTION: SHH360 0x82725668
	RTTI_DECLARE(TUIControllerScaleTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f4e80 // FUNCTION: SHH 0x107f4eb0 // FUNCTION: SHH 0x107f4f50 // FUNCTION: SHH 0x107f4f80 // FUNCTION: SHH360 0x827256d0 // FUNCTION: SHH360 0x82725708 // FUNCTION: SHH360 0x82725798 // FUNCTION: SHH360 0x82725688 // FUNCTION: SHH360 0x82725678 // FUNCTION: SHH360 0x82725698
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustScale(float& xScale, float& yScale);
	virtual void OnTimerFinished();
	float globalStartScale;
	float globalEndScale;
private:
	float m_startScaleX;
	float m_startScaleY;
	float m_endScaleX;
	float m_endScaleY;
	float m_currentScaleX;
	float m_currentScaleY;
	bool m_bSetStartScaleWhenStarted;
	bool m_bSetEndScaleWhenFinished;
};

struct TUIControllerRotationTimer : public TUIControllerInterpolationTimer
{
	TUIControllerRotationTimer(TUIController* pParent, TUIScreen* pScreen);







	UI_XML_DECLARE("RotationTimer") // FUNCTION: SHH 0x107f5040 // FUNCTION: SHH360 0x82725828
	RTTI_DECLARE(TUIControllerRotationTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f5060 // FUNCTION: SHH 0x107f5090 // FUNCTION: SHH 0x107f5130 // FUNCTION: SHH 0x107f5160 // FUNCTION: SHH360 0x82725890 // FUNCTION: SHH360 0x827258c8 // FUNCTION: SHH360 0x82725958 // FUNCTION: SHH360 0x82725848 // FUNCTION: SHH360 0x82725838 // FUNCTION: SHH360 0x82725858
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustRotation(int& rotation);
private:
	int m_startRotation;
	int m_endRotation;
	int m_currentRotation;
};

struct TUIControllerLerpTimer : public TUIControllerInterpolationTimer
{
	TUIControllerLerpTimer(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("LerpTimer") // FUNCTION: SHH 0x107f5220 // FUNCTION: SHH360 0x827259f0
	RTTI_DECLARE(TUIControllerLerpTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f5240 // FUNCTION: SHH 0x107f5270 // FUNCTION: SHH 0x107f5310 // FUNCTION: SHH 0x107f5340 // FUNCTION: SHH360 0x82725a58 // FUNCTION: SHH360 0x82725a90 // FUNCTION: SHH360 0x82725b20 // FUNCTION: SHH360 0x82725a10 // FUNCTION: SHH360 0x82725a00 // FUNCTION: SHH360 0x82725a20
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustLerp(float& lerpPercent);
private:
	float m_startLerp;
	float m_endLerp;
	float m_currentLerp;
};

struct TUIControllerColorTimer : public TUIControllerInterpolationTimer
{
	TUIControllerColorTimer(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("ColorTimer") // FUNCTION: SHH 0x107f5400 // FUNCTION: SHH360 0x82725ba8
	RTTI_DECLARE(TUIControllerColorTimer, TUIControllerInterpolationTimer) // FUNCTION: SHH 0x107f5420 // FUNCTION: SHH 0x107f5450 // FUNCTION: SHH 0x107f54f0 // FUNCTION: SHH 0x107f5520 // FUNCTION: SHH360 0x82725c10 // FUNCTION: SHH360 0x82725c48 // FUNCTION: SHH360 0x82725cd8 // FUNCTION: SHH360 0x82725bc8 // FUNCTION: SHH360 0x82725bb8 // FUNCTION: SHH360 0x82725bd8
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InterpolateValue(float percentage);
	virtual void AdjustColor(TColor& color);
	virtual void OnTimerFinished();
private:
	TColor m_startColor;
	TColor m_endColor;
	TColor m_currentColor;
	bool m_bSetColorWhenFinished;
};

struct TUIControllerTextSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextSwitcher(TUIController* pParent, TUIScreen* pScreen);










	UI_XML_DECLARE("TextSwitcher") // FUNCTION: SHH 0x107f6830 // FUNCTION: SHH360 0x82727330
	RTTI_DECLARE(TUIControllerTextSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6850 // FUNCTION: SHH 0x107f6880 // FUNCTION: SHH 0x107f6900 // FUNCTION: SHH 0x107f6930 // FUNCTION: SHH360 0x82727398 // FUNCTION: SHH360 0x827273d0 // FUNCTION: SHH360 0x82727460 // FUNCTION: SHH360 0x82727350 // FUNCTION: SHH360 0x82727340 // FUNCTION: SHH360 0x82727360
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_newText;
};

struct TUIControllerTextColorSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextColorSwitcher(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("TextColorSwitcher") // FUNCTION: SHH 0x107f6a50 // FUNCTION: SHH360 0x82727560
	RTTI_DECLARE(TUIControllerTextColorSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6a70 // FUNCTION: SHH 0x107f6aa0 // FUNCTION: SHH 0x107f6b20 // FUNCTION: SHH 0x107f6b50 // FUNCTION: SHH360 0x827275c8 // FUNCTION: SHH360 0x82727600 // FUNCTION: SHH360 0x82727690 // FUNCTION: SHH360 0x82727580 // FUNCTION: SHH360 0x82727570 // FUNCTION: SHH360 0x82727590
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_newTextColor;
};

struct TUIControllerTextFontSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextFontSwitcher(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("TextFontSwitcher") // FUNCTION: SHH 0x107f6c10 // FUNCTION: SHH360 0x82727790
	RTTI_DECLARE(TUIControllerTextFontSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6c30 // FUNCTION: SHH 0x107f6c60 // FUNCTION: SHH 0x107f6ce0 // FUNCTION: SHH 0x107f6d10 // FUNCTION: SHH360 0x827277f8 // FUNCTION: SHH360 0x82727830 // FUNCTION: SHH360 0x827278c0 // FUNCTION: SHH360 0x827277b0 // FUNCTION: SHH360 0x827277a0 // FUNCTION: SHH360 0x827277c0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TIDString m_newFont;
};

struct TUIControllerStartingLineChanger : public TUIControllerScreenItemModifier
{
	TUIControllerStartingLineChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("StartingLineChanger") // FUNCTION: SHH 0x107f6dd0 // FUNCTION: SHH360 0x827279c0
	RTTI_DECLARE(TUIControllerStartingLineChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f6df0 // FUNCTION: SHH 0x107f6e20 // FUNCTION: SHH 0x107f6ea0 // FUNCTION: SHH 0x107f6ed0 // FUNCTION: SHH360 0x82727a28 // FUNCTION: SHH360 0x82727a60 // FUNCTION: SHH360 0x82727af0 // FUNCTION: SHH360 0x827279e0 // FUNCTION: SHH360 0x827279d0 // FUNCTION: SHH360 0x827279f0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	int m_startingLineDiff;
};

struct TUIControllerOnOffSwitch : public TUIControllerScreenItemModifier
{
	TUIControllerOnOffSwitch(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("OnOffSwitch") // FUNCTION: SHH 0x107f55e0 // FUNCTION: SHH360 0x82725d70
	RTTI_DECLARE(TUIControllerOnOffSwitch, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f5600 // FUNCTION: SHH 0x107f5630 // FUNCTION: SHH 0x107f56b0 // FUNCTION: SHH 0x107f56e0 // FUNCTION: SHH360 0x82725dd8 // FUNCTION: SHH360 0x82725e10 // FUNCTION: SHH360 0x82725ea0 // FUNCTION: SHH360 0x82725d90 // FUNCTION: SHH360 0x82725d80 // FUNCTION: SHH360 0x82725da0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	void SetTurnOn(bool);
private:
	bool m_bSetVisible;
};

struct TUIControllerAlphaChanger : public TUIControllerScreenItemModifier
{
	TUIControllerAlphaChanger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("AlphaChanger") // FUNCTION: SHH 0x107f5780 // FUNCTION: SHH360 0x82725fa0
	RTTI_DECLARE(TUIControllerAlphaChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f57a0 // FUNCTION: SHH 0x107f57d0 // FUNCTION: SHH 0x107f5850 // FUNCTION: SHH 0x107f5880 // FUNCTION: SHH360 0x82726008 // FUNCTION: SHH360 0x82726040 // FUNCTION: SHH360 0x827260d0 // FUNCTION: SHH360 0x82725fc0 // FUNCTION: SHH360 0x82725fb0 // FUNCTION: SHH360 0x82725fd0
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	float m_alphaValue;
};

struct TUIControllerScaleChanger : public TUIControllerScreenItemModifier
{
	TUIControllerScaleChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("ScaleChanger") // FUNCTION: SHH 0x107f5920 // FUNCTION: SHH360 0x827261d0
	RTTI_DECLARE(TUIControllerScaleChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f5940 // FUNCTION: SHH 0x107f5970 // FUNCTION: SHH 0x107f59f0 // FUNCTION: SHH 0x107f5a20 // FUNCTION: SHH360 0x82726238 // FUNCTION: SHH360 0x82726270 // FUNCTION: SHH360 0x82726300 // FUNCTION: SHH360 0x827261f0 // FUNCTION: SHH360 0x827261e0 // FUNCTION: SHH360 0x82726200
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	float m_heightScale;
	float m_widthScale;
};

struct TUIControllerPositionChanger : public TUIControllerScreenItemModifier
{
	TUIControllerPositionChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("PositionChanger") // FUNCTION: SHH 0x107f5ac0 // FUNCTION: SHH360 0x82726408
	RTTI_DECLARE(TUIControllerPositionChanger, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f5ae0 // FUNCTION: SHH 0x107f5b10 // FUNCTION: SHH 0x107f5b90 // FUNCTION: SHH 0x107f5bc0 // FUNCTION: SHH360 0x82726470 // FUNCTION: SHH360 0x827264a8 // FUNCTION: SHH360 0x82726538 // FUNCTION: SHH360 0x82726428 // FUNCTION: SHH360 0x82726418 // FUNCTION: SHH360 0x82726438
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	void SetPosition(TVector&);
private:
	TVector m_position;
};

struct TUIControllerTextureSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextureSwitcher(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerTextureSwitcher();




	UI_XML_DECLARE("TextureSwitcher") // FUNCTION: SHH 0x107f7230 // FUNCTION: SHH360 0x82728038
	RTTI_DECLARE(TUIControllerTextureSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f7250 // FUNCTION: SHH 0x107f7280 // FUNCTION: SHH 0x107f7300 // FUNCTION: SHH 0x107f7330 // FUNCTION: SHH360 0x827280a0 // FUNCTION: SHH360 0x827280d8 // FUNCTION: SHH360 0x82728168 // FUNCTION: SHH360 0x82728058 // FUNCTION: SHH360 0x82728048 // FUNCTION: SHH360 0x82728068
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
	void SetNewTextureFilename(const TString&);


	const char* GetNewTextureFilename() const { return *m_newTextureFileName; }
private:
	TResource<TRndTexture> m_pTexture;
	TString m_newTextureFileName;
	TString m_newPCTextureFileName;
	TString m_newXBOX360TextureFileName;
	TString m_newPS3TextureFileName;
	bool m_bDelayLockUntilTrigger;
};

struct TUIControllerMeshSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerMeshSwitcher(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("MeshSwitcher") // FUNCTION: SHH 0x107f7390 // FUNCTION: SHH360 0x827282d8
	RTTI_DECLARE(TUIControllerMeshSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f73b0 // FUNCTION: SHH 0x107f73e0 // FUNCTION: SHH 0x107f7460 // FUNCTION: SHH 0x107f7490 // FUNCTION: SHH360 0x82728340 // FUNCTION: SHH360 0x82728378 // FUNCTION: SHH360 0x82728408 // FUNCTION: SHH360 0x827282f8 // FUNCTION: SHH360 0x827282e8 // FUNCTION: SHH360 0x82728308
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
private:
	TString m_newMeshFileName;
};

struct TUIControllerTextureColorSwitcher : public TUIControllerScreenItemModifier
{
	TUIControllerTextureColorSwitcher(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("TextureColorSwitcher") // FUNCTION: SHH 0x107f7550 // FUNCTION: SHH360 0x82728500
	RTTI_DECLARE(TUIControllerTextureColorSwitcher, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f7570 // FUNCTION: SHH 0x107f75a0 // FUNCTION: SHH 0x107f7620 // FUNCTION: SHH 0x107f7650 // FUNCTION: SHH360 0x82728568 // FUNCTION: SHH360 0x827285a0 // FUNCTION: SHH360 0x82728630 // FUNCTION: SHH360 0x82728520 // FUNCTION: SHH360 0x82728510 // FUNCTION: SHH360 0x82728530
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
private:
	TColor m_color;
};

struct TUIControllerAdjustForLanguage : public TUIControllerComponent
{
	TUIControllerAdjustForLanguage(TUIController* pParent, TUIScreen* pScreen);


	UI_XML_DECLARE("AdjustForLanguage") // FUNCTION: SHH 0x107f84d0 // FUNCTION: SHH360 0x82729b48
	RTTI_DECLARE(TUIControllerAdjustForLanguage, TUIControllerComponent) // FUNCTION: SHH 0x107f84f0 // FUNCTION: SHH 0x107f8520 // FUNCTION: SHH 0x107f85a0 // FUNCTION: SHH 0x107f85d0 // FUNCTION: SHH360 0x82729bb0 // FUNCTION: SHH360 0x82729be8 // FUNCTION: SHH360 0x82729c78 // FUNCTION: SHH360 0x82729b68 // FUNCTION: SHH360 0x82729b58 // FUNCTION: SHH360 0x82729b78
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void AdjustPosition(TVector& position);
	virtual void AdjustScale(float& xScale, float& yScale);
private:
	TVector m_languageOffset;
	float m_languageScale;
	UILanguage m_eLanguage;
};

struct TUIControllerAdjustForAspectRatio : public TUIControllerComponent
{
	TUIControllerAdjustForAspectRatio(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("AdjustForAspectRatio") // FUNCTION: SHH 0x107f8670 // FUNCTION: SHH360 0x82729d88
	RTTI_DECLARE(TUIControllerAdjustForAspectRatio, TUIControllerComponent) // FUNCTION: SHH 0x107f8690 // FUNCTION: SHH 0x107f86c0 // FUNCTION: SHH 0x107f8740 // FUNCTION: SHH 0x107f8770 // FUNCTION: SHH360 0x82729df0 // FUNCTION: SHH360 0x82729e28 // FUNCTION: SHH360 0x82729eb8 // FUNCTION: SHH360 0x82729da8 // FUNCTION: SHH360 0x82729d98 // FUNCTION: SHH360 0x82729db8
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void AdjustPosition(TVector& position);
	virtual void AdjustScale(float& xScale, float& yScale);
private:
	TVector m_aspectRatioOffset;
	float m_aspectRatioScale;
	UIAspectRatio m_eAspectRatio;
};

struct TUIControllerAdjustForPlatform : public TUIControllerComponent
{
	TUIControllerAdjustForPlatform(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("AdjustForPlatform") // FUNCTION: SHH 0x107f8810 // FUNCTION: SHH360 0x82729fd8
	RTTI_DECLARE(TUIControllerAdjustForPlatform, TUIControllerComponent) // FUNCTION: SHH 0x107f8830 // FUNCTION: SHH 0x107f8860 // FUNCTION: SHH 0x107f88e0 // FUNCTION: SHH 0x107f8910 // FUNCTION: SHH360 0x8272a040 // FUNCTION: SHH360 0x8272a078 // FUNCTION: SHH360 0x8272a108 // FUNCTION: SHH360 0x82729ff8 // FUNCTION: SHH360 0x82729fe8 // FUNCTION: SHH360 0x8272a008
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void AdjustPosition(TVector& position);
	virtual void AdjustScale(float& xScale, float& yScale);
private:
	TVector m_platformOffset;
	float m_platformScale;
	UIPlatform m_ePlatform;
};

struct TUIControllerInputListener : public TUIController
{
	TUIControllerInputListener(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerInputListener();









	UI_XML_DECLARE("InputListener") // FUNCTION: SHH 0x107f5e10 // FUNCTION: SHH360 0x82726658
	RTTI_DECLARE(TUIControllerInputListener, TUIController) // FUNCTION: SHH 0x107f5e30 // FUNCTION: SHH 0x107f5e60 // FUNCTION: SHH 0x107f5ee0 // FUNCTION: SHH 0x107f5f10 // FUNCTION: SHH360 0x82726680 // FUNCTION: SHH360 0x827266b8 // FUNCTION: SHH360 0x82726748 // FUNCTION: SHH360 0x82726668
	static float GetTimeSinceLastScan();
#ifdef _XBOX
	static COMMAND GetLastValidCommand();
#else
	static unsigned char GetLastValidCommand();
#endif

	static bool IsInputDisabled() { return m_sInputDisableCount > 0; }

#ifdef _XBOX
	static void SetLastValidCommand(COMMAND eCommand) { m_seLastValidCommand = eCommand; } // FUNCTION: SHH360 0x8271cfc0
#else
	static void SetLastValidCommand(unsigned char eCommand) { m_seLastValidCommand = eCommand; }
#endif
	static void DisableInput(bool bDisable);
	static void SetTimeUntilNextScane(float time) { m_sTimeUntilNextScan = time; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Tick(float elapsed);
	bool IsCurrentInputFocus() const;


	bool IsDisabledDuringCinematics() const { return m_bDisableDuringCinematics; } // FUNCTION: SHH360 0x8271cfd0
	bool IsDisabledDuringMovies() const { return m_bDisableDuringMovies; } // FUNCTION: SHH360 0x8271cfd8
	void ScanInput();
	void OnLostInputFocus();
	void OnGainedInputFocus();
protected:








	virtual bool OnInputDetected(TUIInputTrigger* pInputTrigger) { return true; } // FUNCTION: SHH 0x107f5f30 // FUNCTION: SHH360 0x82726678
private:
	TArray<TUIInputTrigger *> m_dInputTriggerList;
	TIDString m_triggerOnLostInputFocus;
	TIDString m_triggerOnGainedInputFocus;
	bool m_bDisableDuringCinematics;
	bool m_bDisableDuringMovies;
	static float m_sTimeSinceLastScan;
	static float m_sTimeUntilNextScan;
	static int m_sInputDisableCount;
#ifdef _XBOX
	static COMMAND m_seLastValidCommand;
#else
	static unsigned char m_seLastValidCommand;
#endif
};

struct TUIControllerInputDisable : public TUIController
{
	TUIControllerInputDisable(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("InputDisable") // FUNCTION: SHH 0x107f5fe0 // FUNCTION: SHH360 0x82726858
	RTTI_DECLARE(TUIControllerInputDisable, TUIController) // FUNCTION: SHH 0x107f6000 // FUNCTION: SHH 0x107f6030 // FUNCTION: SHH 0x107f60b0 // FUNCTION: SHH 0x107f60e0 // FUNCTION: SHH360 0x827268c0 // FUNCTION: SHH360 0x827268f8 // FUNCTION: SHH360 0x82726988 // FUNCTION: SHH360 0x82726878 // FUNCTION: SHH360 0x82726868 // FUNCTION: SHH360 0x82726888
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	bool m_bDisableInput;
};

struct TUIControllerInputFocusChanger : public TUIController
{
	TUIControllerInputFocusChanger(TUIController* pParent, TUIScreen* pScreen);








	UI_XML_DECLARE("InputFocusChanger") // FUNCTION: SHH 0x107f6140 // FUNCTION: SHH360 0x82726a70
	RTTI_DECLARE(TUIControllerInputFocusChanger, TUIController) // FUNCTION: SHH 0x107f6160 // FUNCTION: SHH 0x107f6190 // FUNCTION: SHH 0x107f6210 // FUNCTION: SHH 0x107f6240 // FUNCTION: SHH360 0x82726ad8 // FUNCTION: SHH360 0x82726b10 // FUNCTION: SHH360 0x82726ba0 // FUNCTION: SHH360 0x82726a90 // FUNCTION: SHH360 0x82726a80 // FUNCTION: SHH360 0x82726aa0
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	TIDString m_newFocus;
	bool m_bForceRefresh;
};

struct TUIControllerScreenChanger : public TUIController
{
	TUIControllerScreenChanger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("ScreenChanger") // FUNCTION: SHH 0x107f62e0 // FUNCTION: SHH360 0x82726c88
	RTTI_DECLARE(TUIControllerScreenChanger, TUIController) // FUNCTION: SHH 0x107f6300 // FUNCTION: SHH 0x107f6330 // FUNCTION: SHH 0x107f63b0 // FUNCTION: SHH 0x107f63e0 // FUNCTION: SHH360 0x82726cf0 // FUNCTION: SHH360 0x82726d28 // FUNCTION: SHH360 0x82726db8 // FUNCTION: SHH360 0x82726ca8 // FUNCTION: SHH360 0x82726c98 // FUNCTION: SHH360 0x82726cb8
	virtual void Trigger(TUIElement* pCaller);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
private:
	TIDString m_newScreen;
};

struct TUIControllerForegroundScreenTrigger : public TUIController
{
	TUIControllerForegroundScreenTrigger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("ForegroundScreenTrigger") // FUNCTION: SHH 0x107f6f70 // FUNCTION: SHH360 0x82727bd8
	RTTI_DECLARE(TUIControllerForegroundScreenTrigger, TUIController) // FUNCTION: SHH 0x107f6f90 // FUNCTION: SHH 0x107f6fc0 // FUNCTION: SHH 0x107f7040 // FUNCTION: SHH 0x107f7070 // FUNCTION: SHH360 0x82727c40 // FUNCTION: SHH360 0x82727c78 // FUNCTION: SHH360 0x82727d08 // FUNCTION: SHH360 0x82727bf8 // FUNCTION: SHH360 0x82727be8 // FUNCTION: SHH360 0x82727c08
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	bool m_bEnable;
};

struct TUIControllerBackgroundScreenTrigger : public TUIController
{
	TUIControllerBackgroundScreenTrigger(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("BackgroundScreenTrigger") // FUNCTION: SHH 0x107f70d0 // FUNCTION: SHH360 0x82727de8
	RTTI_DECLARE(TUIControllerBackgroundScreenTrigger, TUIController) // FUNCTION: SHH 0x107f70f0 // FUNCTION: SHH 0x107f7120 // FUNCTION: SHH 0x107f71a0 // FUNCTION: SHH 0x107f71d0 // FUNCTION: SHH360 0x82727e50 // FUNCTION: SHH360 0x82727e88 // FUNCTION: SHH360 0x82727f18 // FUNCTION: SHH360 0x82727e08 // FUNCTION: SHH360 0x82727df8 // FUNCTION: SHH360 0x82727e18
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	bool m_bEnable;
};

struct TUIControllerSound : public TUIController
{
	TUIControllerSound(TUIController* pParent, TUIScreen* pScreen);








	UI_XML_DECLARE("Sound") // FUNCTION: SHH 0x107f6480 // FUNCTION: SHH360 0x82726eb0
	RTTI_DECLARE(TUIControllerSound, TUIController) // FUNCTION: SHH 0x107f64a0 // FUNCTION: SHH 0x107f64d0 // FUNCTION: SHH 0x107f6550 // FUNCTION: SHH 0x107f6580 // FUNCTION: SHH360 0x82726f18 // FUNCTION: SHH360 0x82726f50 // FUNCTION: SHH360 0x82726fe0 // FUNCTION: SHH360 0x82726ed0 // FUNCTION: SHH360 0x82726ec0 // FUNCTION: SHH360 0x82726ee0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void InitInLevel();
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
private:
	TString m_soundCueName;
	GSound m_sound;
	bool m_bStopWhenTriggered;
};

struct TUIControllerDialogue : public TUIController
{
	TUIControllerDialogue(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("Dialogue") // FUNCTION: SHH 0x107f6630 // FUNCTION: SHH360 0x827270f0
	RTTI_DECLARE(TUIControllerDialogue, TUIController) // FUNCTION: SHH 0x107f6650 // FUNCTION: SHH 0x107f6680 // FUNCTION: SHH 0x107f6700 // FUNCTION: SHH 0x107f6730 // FUNCTION: SHH360 0x82727158 // FUNCTION: SHH360 0x82727190 // FUNCTION: SHH360 0x82727220 // FUNCTION: SHH360 0x82727110 // FUNCTION: SHH360 0x82727100 // FUNCTION: SHH360 0x82727120
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
protected:
	void PlayDialogue();
	void PlayDialogueAsUnmanaged();
private:
	TString m_dialogueType;
	TString m_dialogueTag;
	TString m_lineID;
	TString m_recordingID;
	int m_playingThread;
	bool m_bPlayAsUnmanaged;
};

struct TUIControllerGameFreezeTrigger : public TUIController
{
	TUIControllerGameFreezeTrigger(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("GameFreezeTrigger") // FUNCTION: SHH 0x107f76f0 // FUNCTION: SHH360 0x82728720
	RTTI_DECLARE(TUIControllerGameFreezeTrigger, TUIController) // FUNCTION: SHH 0x107f7710 // FUNCTION: SHH 0x107f7740 // FUNCTION: SHH 0x107f77c0 // FUNCTION: SHH 0x107f77f0 // FUNCTION: SHH360 0x82728788 // FUNCTION: SHH360 0x827287c0 // FUNCTION: SHH360 0x82728850 // FUNCTION: SHH360 0x82728740 // FUNCTION: SHH360 0x82728730 // FUNCTION: SHH360 0x82728750
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	void SetFreezeGame(bool);
private:
	bool m_bFreezeGame;
	bool m_bFreezeSound;
	bool m_bFreezeDialog;
	bool m_bFreezeMusic;
};

struct TUIControllerGameResumeFreezeTrigger : public TUIController
{
	TUIControllerGameResumeFreezeTrigger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("GameResumeFreezeTrigger") // FUNCTION: SHH 0x107f79b0 // FUNCTION: SHH360 0x82728b40
	RTTI_DECLARE(TUIControllerGameResumeFreezeTrigger, TUIController) // FUNCTION: SHH 0x107f79d0 // FUNCTION: SHH 0x107f7a00 // FUNCTION: SHH 0x107f7a80 // FUNCTION: SHH 0x107f7ab0 // FUNCTION: SHH360 0x82728ba8 // FUNCTION: SHH360 0x82728be0 // FUNCTION: SHH360 0x82728c70 // FUNCTION: SHH360 0x82728b60 // FUNCTION: SHH360 0x82728b50 // FUNCTION: SHH360 0x82728b70
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
};

struct TUIControllerGameOverrideFreezeTrigger : public TUIController
{
	TUIControllerGameOverrideFreezeTrigger(TUIController* pParent, TUIScreen* pScreen);





	UI_XML_DECLARE("GameOverrideFreezeTrigger") // FUNCTION: SHH 0x107f7850 // FUNCTION: SHH360 0x82728938
	RTTI_DECLARE(TUIControllerGameOverrideFreezeTrigger, TUIController) // FUNCTION: SHH 0x107f7870 // FUNCTION: SHH 0x107f78a0 // FUNCTION: SHH 0x107f7920 // FUNCTION: SHH 0x107f7950 // FUNCTION: SHH360 0x827289a0 // FUNCTION: SHH360 0x827289d8 // FUNCTION: SHH360 0x82728a68 // FUNCTION: SHH360 0x82728958 // FUNCTION: SHH360 0x82728948 // FUNCTION: SHH360 0x82728968
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	void SetFreezeGame(bool);
private:
	bool m_bFreezeGame;
	bool m_bFreezeSound;
	bool m_bFreezeDialog;
	bool m_bFreezeMusic;
};

struct TUIControllerMapLaunchTrigger : public TUIController
{
	TUIControllerMapLaunchTrigger(TUIController* pParent, TUIScreen* pScreen);




	UI_XML_DECLARE("MapLaunchTrigger") // FUNCTION: SHH 0x107f7b10 // FUNCTION: SHH360 0x82728d58
	RTTI_DECLARE(TUIControllerMapLaunchTrigger, TUIController) // FUNCTION: SHH 0x107f7b30 // FUNCTION: SHH 0x107f7b60 // FUNCTION: SHH 0x107f7be0 // FUNCTION: SHH 0x107f7c10 // FUNCTION: SHH360 0x82728dc0 // FUNCTION: SHH360 0x82728df8 // FUNCTION: SHH360 0x82728e88 // FUNCTION: SHH360 0x82728d78 // FUNCTION: SHH360 0x82728d68 // FUNCTION: SHH360 0x82728d88
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
private:
	TString m_mapToLaunch;
	bool m_bClearCheckPoint;
	bool m_bRelaunchCurrentMap;
};

struct TUIControllerAnimatedTexture : public TUIController
{
	TUIControllerAnimatedTexture(TUIController* pParent, TUIScreen* pScreen);



	UI_XML_DECLARE("AnimatedTextureController") // FUNCTION: SHH 0x107f7cb0 // FUNCTION: SHH360 0x82728f88
	RTTI_DECLARE(TUIControllerAnimatedTexture, TUIController) // FUNCTION: SHH 0x107f7cd0 // FUNCTION: SHH 0x107f7d00 // FUNCTION: SHH 0x107f7d80 // FUNCTION: SHH 0x107f7db0 // FUNCTION: SHH360 0x82728ff8 // FUNCTION: SHH360 0x82729030 // FUNCTION: SHH360 0x827290c0 // FUNCTION: SHH360 0x82728fa8 // FUNCTION: SHH360 0x82728f98 // FUNCTION: SHH360 0x82728fc0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void Tick(float elapsed);

	virtual bool IsTriggered() const { return m_bTriggered; } // FUNCTION: SHH 0x107f7dd0 // FUNCTION: SHH360 0x82728fb8
private:
	TIDString m_targetTextureScreenItem;
	TIDString m_triggerWhenFinished;
	int m_framesPerSecond;
	int m_currentFrame;
	float m_elapsedSinceLastFrame;
	bool m_bTriggered;
};

struct TUIControllerMovie : public TUIController
{
	TUIControllerMovie(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerMovie();





	UI_XML_DECLARE("Movie") // FUNCTION: SHH 0x107f7e80 // FUNCTION: SHH360 0x827291f0
	RTTI_DECLARE(TUIControllerMovie, TUIController) // FUNCTION: SHH 0x107f7ea0 // FUNCTION: SHH 0x107f7ed0 // FUNCTION: SHH 0x107f7f50 // FUNCTION: SHH 0x107f7f80 // FUNCTION: SHH360 0x82729258 // FUNCTION: SHH360 0x82729290 // FUNCTION: SHH360 0x82729320 // FUNCTION: SHH360 0x82729210 // FUNCTION: SHH360 0x82729200 // FUNCTION: SHH360 0x82729220
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void FreeLevelData();
	void PlayMovie();
	void StopMovie();
protected:
	void LoadMovie();
	void UnloadMovie();
	void PauseMovie();
	void ResumeMovie();
	void FinishMovie();
	bool IsMovieFinished() const;
	bool IsMovieLoaded() const;






	bool IsFullScreen() const { return m_bFullScreen; } // FUNCTION: SHH360 0x8271cfe0
	bool IsMemoryFile() const { return m_bMemoryFile; } // FUNCTION: SHH360 0x8271cfe8
private:
	TString m_movieName;
	TRndPlaybackInterface* m_pMovieInterface;
	TResource<TRndMovieFile> m_pMemoryFile;
	TIDString m_targetHeavyTextureScreenItem;
	TIDString m_triggerWhenFinished;
	int m_firstFrame;
	int m_lastFrame;
	bool m_bLooping;
	bool m_bFullScreen;
	bool m_bBackground;
	bool m_bMemoryFile;
};

struct TUIControllerVisualEffectTrigger : public TUIController
{
	TUIControllerVisualEffectTrigger(TUIController* pParent, TUIScreen* pScreen);







	UI_XML_DECLARE("VisualEffectTrigger") // FUNCTION: SHH 0x107f7fe0 // FUNCTION: SHH360 0x827294a0
	RTTI_DECLARE(TUIControllerVisualEffectTrigger, TUIController) // FUNCTION: SHH 0x107f8000 // FUNCTION: SHH 0x107f8030 // FUNCTION: SHH 0x107f80b0 // FUNCTION: SHH 0x107f80e0 // FUNCTION: SHH360 0x82729508 // FUNCTION: SHH360 0x82729540 // FUNCTION: SHH360 0x827295d0 // FUNCTION: SHH360 0x827294c0 // FUNCTION: SHH360 0x827294b0 // FUNCTION: SHH360 0x827294d0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
private:
	TString m_effectTypeName;
	TString m_effectName;
	unsigned int m_channel;
};

struct TUIControllerStreamGroup : public TUIController
{
	TUIControllerStreamGroup(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUIControllerStreamGroup();







	UI_XML_DECLARE("StreamGroup") // FUNCTION: SHH 0x107f89b0 // FUNCTION: SHH360 0x8272a230
	RTTI_DECLARE(TUIControllerStreamGroup, TUIController) // FUNCTION: SHH 0x107f89d0 // FUNCTION: SHH 0x107f8a00 // FUNCTION: SHH 0x107f8a80 // FUNCTION: SHH 0x107f8ab0 // FUNCTION: SHH360 0x8272a298 // FUNCTION: SHH360 0x8272a2d0 // FUNCTION: SHH360 0x8272a360 // FUNCTION: SHH360 0x8272a250 // FUNCTION: SHH360 0x8272a240 // FUNCTION: SHH360 0x8272a260
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void FreeLevelData();


	int GetStreamGroupIndex() const { return m_streamGroupIndex; } // FUNCTION: SHH360 0x8271cff0
	void AddStreamingScreenItem(TUIStreamingScreenItem* pItem);
	bool IsRegistered() const;
	void RegisterStreamGroup();
protected:
	void RegisterCallback();
	void OnStreamGroupLoaded();
private:
	static void StreamGroupCallback(int groupIndex, void* pData);
	static bool m_sbCallbackInitRegistered;
	static TUIControllerStreamGroup* m_spCurrentGroup;
	TArray<TUIStreamingScreenItem *> m_dStreamingScreenItemList;
	int m_streamGroupIndex;
	TIDString m_triggerWhenLoaded;
};

struct TUICursorController : public TUIControllerScreenItemModifier
{
	TUICursorController(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUICursorController();
	UI_XML_DECLARE("CursorController") // FUNCTION: SHH 0x107f8b60
	// BUG: Retail uses the stream-group controller's RTTI name for the cursor controller.
	RTTI_DECLARE(TUIControllerStreamGroup, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f8b80 // FUNCTION: SHH 0x107f8bb0 // FUNCTION: SHH 0x107f8c30 // FUNCTION: SHH 0x107f8c60
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void Tick(float elapsed);
private:
	float m_xOffset;
	float m_yOffset;
};

struct TUICursorHoverController : public TUIControllerScreenItemModifier
{
	TUICursorHoverController(TUIController* pParent, TUIScreen* pScreen);
	virtual ~TUICursorHoverController();
	UI_XML_DECLARE("CursorHoverController") // FUNCTION: SHH 0x107f8cc0
	RTTI_DECLARE(TUICursorHoverController, TUIControllerScreenItemModifier) // FUNCTION: SHH 0x107f8ce0 // FUNCTION: SHH 0x107f8d10 // FUNCTION: SHH 0x107f8d90 // FUNCTION: SHH 0x107f8dc0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Trigger(TUIElement* pCaller);
	virtual void Untrigger();
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	bool IsHovering() const { return m_bHovering; }
private:
	TUIScreenItem* m_pScreenItem;
	TIDString m_enterTrigger;
	TIDString m_exitTrigger;
	bool m_bHovering;
	float m_overrideWidth;
	float m_overrideHeight;
};

extern const char* UI_INTERPOLATION_TYPES[];

} // namespace _UI

#endif
