#ifndef UISCREENITEMS_H
#define UISCREENITEMS_H

#include "IUIManager.h"
#include "StdMathMatrix.h"
#include "StdColor.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"

struct TRndRenderAgent;
struct TRndRenderAgent_Mesh;
struct TRndSector;
namespace localization { struct TText; }
struct TRndTexture;
struct TRndLight;
struct TRndPixelLight;
struct TRndMeshStatic;
struct IWeapon;
struct TGMAttachment;
struct TGMMesh;
struct TRectangle;

namespace _UI
{
void ScaleForResolution(TVector& screenPositon);
struct TUIControllerComponent;
struct TUIControllerStreamGroup;
struct TUILightScreenItem;
struct TUITextLine;
struct TUISimpleRenderParameters;
struct TUIControllerStreamGroup;

enum { UI_TEXT_LINE_MAX_LENGTH = 256, UI_WORD_WRAPPED_TEXT_MAX_LENGTH = 1024 };

struct TUITextLine
{
	TUITextLine(const unsigned short* pSrc, unsigned short index, int count);
	unsigned short lineInfo[UI_TEXT_LINE_MAX_LENGTH];
};

struct TUIScreenItem : public TUIElement
{
	TUIScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUIScreenItem();
	UI_XML_DECLARE("ScreenItem") // FUNCTION: SHH 0x108047a0 // FUNCTION: SHH360 0x82732b58
	RTTI_DECLARE(TUIScreenItem, TUIElement) // FUNCTION: SHH 0x108047c0 // FUNCTION: SHH 0x108047f0 // FUNCTION: SHH 0x10804870 // FUNCTION: SHH 0x108048a0 // FUNCTION: SHH360 0x82732b78 // FUNCTION: SHH360 0x82732bb0 // FUNCTION: SHH360 0x82732c40 // FUNCTION: SHH360 0x82732b68
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	virtual void Render();
	virtual void RenderChildren();
	virtual void GetRenderPosition(TVector& renderPosition) const;
#ifndef _XBOX
	virtual void GetRenderBounds(TRectangle& bounds) const;
#endif
	virtual TUIElement* Find(const TIDString& name);
	virtual void FreeLevelData();
	void SetVisible(bool bVisible);
	void SetBaseAlpha(float alpha);
	void SetBasePosition(const TVector& newPosition) { m_position = newPosition; } // FUNCTION: SHH360 0x8271cff8
	void SetBaseYCoordinate(float yCord) { m_position.y = yCord; }
	void SetBaseXCoordinate(float xCord) { m_position.x = xCord; }
	void SetBaseZCoordinate(float zCord) { m_position.z = zCord; }
	void GetBasePosition(TVector& basePosition) const { basePosition = m_position; } // FUNCTION: SHH360 0x8272d6a0
	void GetChildren(TArray<TUIScreenItem *>& dChildren, bool bIncludeRoot);
	float GetBaseYCoordinate() const { return m_position.y; }
	float GetBaseXCoordinate() const { return m_position.x; }
	float GetBaseZCoordinate() const { return m_position.z; }
	bool IsVisible() const;
	float GetRenderAlpha() const;
	float GetBaseAlpha() const { return m_alpha; } // FUNCTION: SHH360 0x8272d6b8
	TUIScreenItem* GetParent() const { return m_pParent; }
	TUIScreen* GetScreen() const { return m_pScreen; } // FUNCTION: SHH360 0x8272d6c0
	TUIScreenItem* GetChild(TIDString) const;
	void AddComponent(TUIControllerComponent* pController);
	void RemoveComponent(TUIControllerComponent* pController);
protected:
	TArray<TUIControllerComponent *> m_dComponents;
private:
	TVector m_position;
	TArray<TUIScreenItem *> m_dChildren;
	TUIScreenItem* m_pParent;
	TUIScreen* m_pScreen;
	float m_alpha;
	bool m_bVisible;
};

struct TUITextScreenItem : public TUIScreenItem
{
	TUITextScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);


























	UI_XML_DECLARE("Text") // FUNCTION: SHH 0x10804900 // FUNCTION: SHH360 0x82733cf0
	RTTI_DECLARE(TUITextScreenItem, TUIScreenItem) // FUNCTION: SHH 0x10804920 // FUNCTION: SHH 0x10804950 // FUNCTION: SHH 0x108049d0 // FUNCTION: SHH 0x10804a00 // FUNCTION: SHH360 0x82733d10 // FUNCTION: SHH360 0x82733d48 // FUNCTION: SHH360 0x82733dd8 // FUNCTION: SHH360 0x82733d00 // FUNCTION: SHH360 0x8271d010 // FUNCTION: SHH360 0x82720038
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
#ifndef _XBOX
	virtual void GetRenderBounds(TRectangle& bounds) const;
#endif
	virtual void Render();
	virtual void Clone(TUITextScreenItem* pScreenItem);
	virtual void SetText(TIDString);

	virtual void SetText(const unsigned short* pText) { m_pText = pText; } // FUNCTION: SHH 0x10804a20 // FUNCTION: SHH360 0x8272d6c8
	virtual void ClearText();
	virtual int GetWidth() const;


	void SetTextColorName(TIDString colorName) { m_colorName = colorName; } // FUNCTION: SHH360 0x8271d020
	void SetFontName(TIDString fontName) { m_fontName = fontName; } // FUNCTION: SHH360 0x8271d058
	void SetHorizontalJustification(UIJustification eJustification) { m_eHorizontalJustification = eJustification; } // FUNCTION: SHH360 0x8272d6d0
	void SetVerticalJustification(UIJustification eJustification) { m_eVerticalJustification = eJustification; } // FUNCTION: SHH360 0x8272d6d8
	TIDString GetFontName() const;

	TIDString GetColorName() const { return m_colorName; } // FUNCTION: SHH 0x10804b10 // FUNCTION: SHH360 0x8272d6e0
	TIDString GetTextTag() const { return m_textTag; } // FUNCTION: SHH 0x10804b80 // FUNCTION: SHH360 0x8272d700

	const unsigned short* GetText() const { return m_pText; } // FUNCTION: SHH360 0x8272d720
	void GetColor(TColor& color) const;


	UIJustification GetHorizontalJustification() const { return m_eHorizontalJustification; } // FUNCTION: SHH360 0x8272d728
	UIJustification GetVerticalJustification() const { return m_eVerticalJustification; } // FUNCTION: SHH360 0x8272d730

	bool RenderPost3D() const { return m_bRenderPost3D; } // FUNCTION: SHH360 0x8272d738
	float GetHeightScale() const;
	float GetWidthScale() const;


	void SetHeightScale(float scale) { m_heightScale = scale; } // FUNCTION: SHH360 0x8271d090
	void SetWidthScale(float scale) { m_widthScale = scale; } // FUNCTION: SHH360 0x8271d098
private:
	UIJustification m_eHorizontalJustification;
	UIJustification m_eVerticalJustification;
	TIDString m_fontName;
	TIDString m_colorName;
	TIDString m_textTag;
	const unsigned short* m_pText;
	float m_heightScale;
	float m_widthScale;
	bool m_bRenderPost3D;
};

struct TUIWordWrappedTextScreenItem : public TUITextScreenItem
{
	TUIWordWrappedTextScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUIWordWrappedTextScreenItem();



































	UI_XML_DECLARE("WordWrappedText") // FUNCTION: SHH 0x10804dd0 // FUNCTION: SHH360 0x82734158
	RTTI_DECLARE(TUIWordWrappedTextScreenItem, TUITextScreenItem) // FUNCTION: SHH 0x10804df0 // FUNCTION: SHH 0x10804e20 // FUNCTION: SHH 0x10804ea0 // FUNCTION: SHH 0x10804ed0 // FUNCTION: SHH360 0x82734188 // FUNCTION: SHH360 0x827341c0 // FUNCTION: SHH360 0x82734250 // FUNCTION: SHH360 0x82734168 // FUNCTION: SHH360 0x8271d0a0 // FUNCTION: SHH360 0x82720070
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void Render();
	virtual void SetText(TIDString);
	virtual void SetText(localization::TText);
	virtual void ClearText();
	virtual int GetWidth() const;
	virtual int GetLineWidth(int lineIndex) const;
	virtual void FreeLevelData();





	int GetNumberLines() const { return m_dTextLines.Length(); } // FUNCTION: SHH360 0x827200a8
	int GetLineSpacing() const { return m_lineSpacing; }

	void SetStartingLine(int line) { m_startingLine = line; } // FUNCTION: SHH360 0x8271d0b0
	int GetStartingLine() const { return m_startingLine; } // FUNCTION: SHH360 0x8271d0b8

	int GetMaxLines() const { return m_maxLines; } // FUNCTION: SHH360 0x8271d0c0
protected:





	virtual bool OnSpaceEvent() { return false; } // FUNCTION: SHH 0x10804ef0 // FUNCTION: SHH360 0x82734178
	virtual bool OnCharacterEvent(unsigned short* pText, unsigned short pCharacter, int& currentIndex, int& lineWidth, int& lastSpaceIndex, int& totalStringLength, int& currentLine, int& lineStartIndex, bool& bSpaceFound);
	virtual bool OnLineEndEvent() { return false; } // FUNCTION: SHH 0x10804f00 // FUNCTION: SHH360 0x82734180
private:
	int m_maxWidth;
	int m_maxLines;
	int m_lineSpacing;
	int m_startingLine;
	TArray<TUITextLine *> m_dTextLines;
};

struct TUINonLocalizedTextScreenItem : public TUITextScreenItem
{
	TUINonLocalizedTextScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	UI_XML_DECLARE("NonLocalizedText") // FUNCTION: SHH 0x10804c10 // FUNCTION: SHH360 0x82733ef8
	RTTI_DECLARE(TUINonLocalizedTextScreenItem, TUITextScreenItem) // FUNCTION: SHH 0x10804c30 // FUNCTION: SHH 0x10804c60 // FUNCTION: SHH 0x10804ce0 // FUNCTION: SHH 0x10804d10 // FUNCTION: SHH360 0x82733f60 // FUNCTION: SHH360 0x82733f98 // FUNCTION: SHH360 0x82734028 // FUNCTION: SHH360 0x82733f18 // FUNCTION: SHH360 0x82733f08 // FUNCTION: SHH360 0x82733f28
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void FreeLevelData();
	virtual void SetNonLocalizedText(TString);
private:
	localization::TTextModified m_nonLocalizedText;
	TString m_text;
};

struct TUILightScreenItem : public TUIScreenItem
{
	TUILightScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUILightScreenItem();
	UI_XML_DECLARE("Light") // FUNCTION: SHH 0x108055f0 // FUNCTION: SHH360 0x82734c90
	RTTI_DECLARE(TUILightScreenItem, TUIScreenItem) // FUNCTION: SHH 0x10805610 // FUNCTION: SHH 0x10805640 // FUNCTION: SHH 0x108056c0 // FUNCTION: SHH 0x108056f0 // FUNCTION: SHH360 0x82734cb0 // FUNCTION: SHH360 0x82734ce8 // FUNCTION: SHH360 0x82734d78 // FUNCTION: SHH360 0x82734ca0 // FUNCTION: SHH360 0x8272d788 // FUNCTION: SHH360 0x8272f208
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void Init();
	virtual void Tick(float elapsed);
	TRndLight* GetLight() const;
private:
	TColor m_color;
	TRndPixelLight* m_pLight;
	int m_range;
};

struct TUIStreamingScreenItem : public TUIScreenItem
{
	TUIStreamingScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUIStreamingScreenItem();


	RTTI_DECLARE(TUIStreamingScreenItem, TUIScreenItem) // FUNCTION: SHH 0x10804f50 // FUNCTION: SHH 0x10804f80 // FUNCTION: SHH 0x10805000 // FUNCTION: SHH 0x10805030 // FUNCTION: SHH360 0x827344d8 // FUNCTION: SHH360 0x82734510 // FUNCTION: SHH360 0x827345a0 // FUNCTION: SHH360 0x82734490 // FUNCTION: SHH360 0x82734480 // FUNCTION: SHH360 0x827344a0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();

	virtual void OnStreamGroupLoaded() {} // FUNCTION: SHH 0x10805050 // FUNCTION: SHH360 0x8272d740
	virtual void OnStreamGroupUnloaded() {} // FUNCTION: SHH 0x10805060 // FUNCTION: SHH360 0x8272d748
	bool IsLoaded() const;

	bool IsStreamed() const { return m_pStreamGroup != 0; } // FUNCTION: SHH360 0x8272d750
	TUIControllerStreamGroup* GetStreamGroup() const;
protected:
	void SetupStreamGroup();
private:
	TUIControllerStreamGroup* m_pStreamGroup;
	TIDString m_streamingGroupName;
};

struct TUITextureScreenItem : public TUIStreamingScreenItem
{
	TUITextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUITextureScreenItem();




	UI_XML_DECLARE("Texture") // FUNCTION: SHH 0x108050b0 // FUNCTION: SHH360 0x827346e0
	RTTI_DECLARE(TUITextureScreenItem, TUIStreamingScreenItem) // FUNCTION: SHH 0x108050d0 // FUNCTION: SHH 0x10805100 // FUNCTION: SHH 0x10805180 // FUNCTION: SHH 0x108051b0 // FUNCTION: SHH360 0x82734700 // FUNCTION: SHH360 0x82734738 // FUNCTION: SHH360 0x827347c8 // FUNCTION: SHH360 0x827346f0 // FUNCTION: SHH360 0x8271d0c8 // FUNCTION: SHH360 0x827200b0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
#ifndef _XBOX
	virtual void GetRenderBounds(TRectangle& bounds) const;
#endif
	virtual void Render();

	bool IsValid() const { return GetTexture() != 0; } // FUNCTION: SHH360 0x8272f1c0
	void ClearTexture(bool bClearTextureName);
	void SetTexture(const TString& textureName);
	void SetTextureFrame(unsigned int frameNumber);
	int GetBaseWidth() const;
	int GetBaseHeight() const;
	unsigned int GetNumberOfTextureFrames() const;
	virtual void GetRenderParams(TUISimpleRenderParameters& params) const;



	virtual int GetRenderWidth() const { return GetBaseWidth(); } // FUNCTION: SHH 0x108051d0 // FUNCTION: SHH360 0x8272f958
	virtual int GetRenderHeight() const { return GetBaseHeight(); } // FUNCTION: SHH 0x108051f0 // FUNCTION: SHH360 0x8272f960
	virtual unsigned int GetRenderFlags() const;
	virtual unsigned int GetFinalBlendType() const;
	virtual TResource<TRndTexture> GetTexture() const;
protected:
	TResource<TRndTexture> m_pTexture;
private:
	TString m_textureFileName;
	TString m_pcTextureFileName;
	TString m_xboxTextureFileName;
	TString m_ps3TextureFileName;
#ifndef _XBOX
	bool m_bHideIfUsingMouse;
	bool m_bHideIfNotUsingMouse;
#endif
};

struct TUIHeavyTextureScreenItem : public TUITextureScreenItem
{
	TUIHeavyTextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);









	UI_XML_DECLARE("HeavyTexture") // FUNCTION: SHH 0x10805490 // FUNCTION: SHH360 0x82734920
	RTTI_DECLARE(TUIHeavyTextureScreenItem, TUITextureScreenItem) // FUNCTION: SHH 0x108054b0 // FUNCTION: SHH 0x108054e0 // FUNCTION: SHH 0x10805560 // FUNCTION: SHH 0x10805590 // FUNCTION: SHH360 0x82734940 // FUNCTION: SHH360 0x82734978 // FUNCTION: SHH360 0x82734a08 // FUNCTION: SHH360 0x82734930 // FUNCTION: SHH360 0x8271d0d8 // FUNCTION: SHH360 0x827200e8
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void GetRenderParams(TUISimpleRenderParameters& params) const;
	virtual unsigned int GetRenderFlags() const;
	virtual unsigned int GetFinalBlendType() const;
	virtual int GetRenderWidth() const;
	virtual int GetRenderHeight() const;
	virtual TRndTexture* GetTextureOverride() const;
	void SetUV(float minU, float maxU, float minV, float maxV);



	void SetColor(const TColor& color) { m_color = color; } // FUNCTION: SHH360 0x8271d0e8
	void SetRotation(int);
	void SetHeightScale(float scale) { m_heightScale = scale; } // FUNCTION: SHH360 0x8271d110
	void SetWidthScale(float scale) { m_widthScale = scale; } // FUNCTION: SHH360 0x8271d118
	void SetTextureOverride(TRndTexture* pTexture) { m_pTextureOverride = pTexture; } // FUNCTION: SHH360 0x8271d120
	float GetWidthScale() const;
	float GetHeightScale() const;
	void GetColor(TColor& color) const;
	int GetRotation() const;


	UIJustification GetHorizontalJustification() const { return m_eHorizontalJustification; } // FUNCTION: SHH360 0x8272d768
	UIJustification GetVerticalJustification() const { return m_eVerticalJustification; } // FUNCTION: SHH360 0x8272d770

	bool IsVerticallyInverted() const { return m_bInvertVertically; } // FUNCTION: SHH360 0x8272d778
	bool IsHorizontallyInverted() const { return m_bInvertHorizontally; } // FUNCTION: SHH360 0x8272d780
	bool IsAdditiveMode() const;
private:
	TColor m_color;
	TRndTexture* m_pTextureOverride;
	float m_heightScale;
	float m_widthScale;
	float m_upperLeftU;
	float m_upperLeftV;
	float m_upperRightU;
	float m_upperRightV;
	float m_lowerLeftU;
	float m_lowerLeftV;
	float m_lowerRightU;
	float m_lowerRightV;
	int m_rotation;
	unsigned int m_finalBlendType;
	UIJustification m_eHorizontalJustification;
	UIJustification m_eVerticalJustification;
	bool m_bAdditiveMode;
	bool m_bInvertVertically;
	bool m_bInvertHorizontally;
	bool m_bPost3D;
};

struct TUIMeshScreenItem : public TUIStreamingScreenItem
{
	TUIMeshScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUIMeshScreenItem();




























	UI_XML_DECLARE("Mesh") // FUNCTION: SHH 0x108057e0 // FUNCTION: SHH360 0x82734f28
	RTTI_DECLARE(TUIMeshScreenItem, TUIStreamingScreenItem) // FUNCTION: SHH 0x10805800 // FUNCTION: SHH 0x10805830 // FUNCTION: SHH 0x108058b0 // FUNCTION: SHH 0x108058e0 // FUNCTION: SHH360 0x82734f48 // FUNCTION: SHH360 0x82734f80 // FUNCTION: SHH360 0x82735010 // FUNCTION: SHH360 0x82734f38 // FUNCTION: SHH360 0x8271d128 // FUNCTION: SHH360 0x82720120
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	virtual void PreCache();
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual void OnStreamGroupLoaded();
	virtual void OnStreamGroupUnloaded();
	virtual void FreeLevelData();
	void SetMesh(const TString& meshName);
	void SetWeapon(const IWeapon* pWeapon, TIDString& glowName);
	void Release();
	void AddLight(TUILightScreenItem* pLight);





	void SetXRotation(float xRotation) { m_xRotation = xRotation; }
	void SetYRotation(float yRotation) { m_yRotation = yRotation; }
	void SetZRotation(float zRotation) { m_zRotation = zRotation; }
	void SetScale(float);
	float GetLerpPercent() const;


	bool IsValid() const { return m_pMesh != 0; } // FUNCTION: SHH360 0x8272d798
	float GetXRotation() const;
	float GetYRotation() const;

	float GetZRotation() const { return m_zRotation; }
	void UpdateMesh(float elapsed);
	TGMAttachment* GetAttachment(TIDString) const;
protected:
	void CreateLightList();
private:
	void ReleaseMeshAndWeapon();
	void GetMeshCenter();
	void AddModelToLights();
	unsigned short m_glowMeshIdx;
	TVector m_center;
	TArray<TIDString> m_dLightLinkList;
	TArray<TUILightScreenItem *> m_dLightList;
	TString m_meshFileName;
	TGMMesh* m_pMesh;
	IWeapon* m_pWeapon;
	TMatrix4 m_SaveMtx;
	float m_xRotation;
	float m_yRotation;
	float m_zRotation;
	float m_scale;
	bool m_bRenderInWorldList;
};

struct TUIMouseCursorScreenItem : public TUIHeavyTextureScreenItem
{
	TUIMouseCursorScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen);
	virtual ~TUIMouseCursorScreenItem();
	UI_XML_DECLARE("MouseCursor") // FUNCTION: SHH 0x10805940
	RTTI_DECLARE(TUIMouseCursorScreenItem, TUIHeavyTextureScreenItem) // FUNCTION: SHH 0x10805960 // FUNCTION: SHH 0x10805990 // FUNCTION: SHH 0x10805a20 // FUNCTION: SHH 0x10805a50
	virtual void Init();
};

extern const char* UI_VERTICAL_TEXT_JUSTIFICATION[];
extern const char* FINALBLEND_TYPES[];
} // namespace _UI

#endif
