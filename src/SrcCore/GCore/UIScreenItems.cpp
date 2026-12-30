#include "StdDynArray.hpp"
#include "StdAlg.h"
#include <StdGlobalResource.h>
namespace _UI { struct TUIControllerComponent; }
namespace _UI { struct TUITextLine; }
namespace _UI { struct TUILightScreenItem; }
#include "UIScreenItems.h"
#include "UIControllers.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "TOptionsList.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial.h"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "StdMathInclude.h"
#include <limits.h>
#include "../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "GO.h"
#include "TFontManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "MouseCursor.h"
#include "GObjects/IWeapon.h"
#include "../GMesh/GMMesh.h"
#include "../GMesh/GMAttachment.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include <algorithm>
#include "../GMesh/GMMeshSpec.h"
#include "../GMesh/GMAnimMesh.h"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Lerp.h"
#include "GCoreReal.h"
// flags-x360: /D RND_EXTERNAL
// flags: /D RND_EXTERNAL
namespace _UI
{
const char* FINALBLEND_TYPES[] = { "RND_FINALBLEND_REPLACE", "RND_FINALBLEND_ALPHA", "RND_FINALBLEND_MULTIPLY", "RND_FINALBLEND_ADD", "RND_FINALBLEND_SUBTRACT", "RND_FINALBLEND_ADD_ALPHA", "RND_FINALBLEND_MULTIPLY_ADD", NULL };
}

_UI::TUIScreenItem::TUIScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fabf0 // FUNCTION: SHH360 0x82732a90
	: m_position(0.0f, 0.0f, 0.0f), m_alpha(1.0f), m_bVisible(true)
{
	m_pParent = pParent;
	m_pScreen = pScreen;
}
#include "StdPlatformGuard.h"



_UI::TUIScreenItem::~TUIScreenItem() // FUNCTION: SHH 0x107facc0 // FUNCTION: SHH360 0x82733a20
{
	ClearAndDelete(m_dChildren);
}

void _UI::TUIScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fad40 // FUNCTION: SHH360 0x82736910
{
	TUIElement::XML_Serialize(f);
	f.XML_Attr("X", m_position.x);
	f.XML_Attr("Y", m_position.y);
	f.XML_Attr("Z", m_position.z);
	f.XML_Attr("Visible", m_bVisible);
	f.XML_Attr("Alpha", m_alpha);
	f.XML_ElementInstanceList(TUIScreenItemSerializer(this, m_pScreen, GetScreen()->GetScreenList()->GetManager()), m_dChildren, INT_MAX);
}

void _UI::TUIScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fae10 // FUNCTION: SHH360 0x8272d7b0
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("X", m_position.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Y", m_position.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Z", m_position.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddBool("Visible", m_bVisible, 0);
	aOptionsList.Opt_AddFloat("Alpha", m_alpha, -1.0e38f, 1.0e38f, "%0.2f", 0);
}

void _UI::TUIScreenItem::PreCache() // FUNCTION: SHH 0x107fb010 // FUNCTION: SHH360 0x8272f968
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->PreCache();
	}
}

void _UI::TUIScreenItem::Init() // FUNCTION: SHH 0x107fb070 // FUNCTION: SHH360 0x8272fa20
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Init();
	}
}

void _UI::TUIScreenItem::InitInLevel() // FUNCTION: SHH 0x107fb0d0 // FUNCTION: SHH360 0x8272fad8
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->InitInLevel();
	}
}

void _UI::TUIScreenItem::Tick(float elapsed) // FUNCTION: SHH 0x107fb130 // FUNCTION: SHH360 0x8272fb90
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Tick(elapsed);
	}
}

void _UI::TUIScreenItem::FreeLevelData() // FUNCTION: SHH 0x107fb1a0 // FUNCTION: SHH360 0x82733a80
{
	for (int i = m_dChildren.Length() - 1; i >= 0; --i)
	{
		TUIScreenItem* pChild = m_dChildren.At(i);
		if (pChild && !Mem_DataIsInGlobalHeap(pChild))
		{
			delete pChild;
			m_dChildren.Remove(i);
		}
		else
		{
			pChild->FreeLevelData();
		}
	}
}

void _UI::TUIScreenItem::Render() // FUNCTION: SHH 0x107fb250 // FUNCTION: SHH360 0x8272d970
{
}


void _UI::TUIScreenItem::RenderChildren() // FUNCTION: SHH 0x107fb260 // FUNCTION: SHH360 0x8272fc58
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Render();
		m_dChildren[i]->RenderChildren();
	}
}






_UI::TUIElement* _UI::TUIScreenItem::Find(const TIDString& name) // FUNCTION: SHH 0x107fb2e0 // FUNCTION: SHH360 0x8272fd78
{
	TUIElement* pElement = TUIElement::Find(name);
	if (pElement)
		return pElement;

	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		pElement = m_dChildren[i]->Find(name);
		if (pElement)
			return pElement;
	}

	return 0;
}

void _UI::TUIScreenItem::GetRenderPosition(TVector& renderPosition) const // FUNCTION: SHH 0x107fb370 // FUNCTION: SHH360 0x8272fe50
{
	renderPosition = m_position;

	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustPosition(renderPosition);
	}

	if (!m_pParent)
		return;

	TVector parentPosition;
	m_pParent->GetRenderPosition(parentPosition);
	renderPosition += parentPosition;
}

void _UI::TUIScreenItem::GetChildren(TArray<_UI::TUIScreenItem *>& dChildren, bool bIncludeRoot) // FUNCTION: SHH 0x107fb4a0 // FUNCTION: SHH360 0x82735958
{
	int count = m_dChildren.Length();
	for (int i = 0; i < count; ++i)
		m_dChildren[i]->GetChildren(dChildren, true);

	if (bIncludeRoot)
		dChildren.Add(this);

}

_UI::TUIScreenItem* _UI::TUIScreenItem::GetChild(TIDString name) const // FUNCTION: SHH 0x107fb510 // FUNCTION: SHH360 0x8272ff78
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		if (m_dChildren[i]->GetName() == name)
			return m_dChildren[i];
	}

	return 0;
}

void _UI::TUIScreenItem::SetVisible(bool bVisible) // FUNCTION: SHH 0x107fb660 // FUNCTION: SHH360 0x8272d978
{
	m_bVisible = bVisible;
}

void _UI::TUIScreenItem::SetBaseAlpha(float alpha) // FUNCTION: SHH 0x107fb680 // FUNCTION: SHH360 0x8272d980
{
	m_alpha = MMin(MMax(alpha, 0.0), 1.0);
}

bool _UI::TUIScreenItem::IsVisible() const // FUNCTION: SHH 0x107fb700 // FUNCTION: SHH360 0x8272d9b8
{
	if (m_pParent && !m_pParent->IsVisible())
		return false;

	return m_bVisible;
}

float _UI::TUIScreenItem::GetRenderAlpha() const // FUNCTION: SHH 0x107fb730 // FUNCTION: SHH360 0x827300f8
{
	float alpha = GetBaseAlpha();

	if (m_pParent)
		alpha *= m_pParent->GetRenderAlpha();

	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustAlpha(alpha);
	}

	return alpha;
}

void _UI::TUIScreenItem::AddComponent(TUIControllerComponent* pController) // FUNCTION: SHH 0x107fb7d0 // FUNCTION: SHH360 0x82735a30
{
	if (m_dComponents.Contains(pController) == true)
		return;






	m_dComponents.Add(pController);
	pController->OnComponentAdded(this);
}
void _UI::TUIScreenItem::RemoveComponent(_UI::TUIControllerComponent* pController) // FUNCTION: SHH 0x107fb820 // FUNCTION: SHH360 0x82733b98
{

	if (!m_dComponents.Contains(pController))
		return;




#ifdef _XBOX
	m_dComponents.Erase(Std::Find(m_dComponents.Begin(), m_dComponents.End(), pController));
#else
	m_dComponents.Erase(std::find(m_dComponents.Begin(), m_dComponents.End(), pController));
#endif
	pController->OnComponentRemoved(this);
}

















































_UI::TUITextScreenItem::TUITextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fb8f0 // FUNCTION: SHH360 0x82733c70
	: TUIScreenItem(pParent, pScreen), m_eHorizontalJustification(Justify_Left), m_eVerticalJustification(Justify_Left), m_pText(0), m_heightScale(1.0f), m_widthScale(1.0f), m_bRenderPost3D(false)
{
}

void _UI::TUITextScreenItem::SetText(TIDString textTag) // FUNCTION: SHH 0x107fb9d0 // FUNCTION: SHH360 0x8272da08
{
	m_textTag = textTag;
	m_pText = IStandard->base.pIF->pStringTable->GetLocalText(textTag, 0).UnicodeString();
}

void _UI::TUITextScreenItem::ClearText() // FUNCTION: SHH 0x107fba90 // FUNCTION: SHH360 0x8272dab0
{
	m_pText = 0;
}

void _UI::TUITextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fbab0 // FUNCTION: SHH360 0x827369d0
{
	TUIScreenItem::XML_Serialize(f);
	f.XML_Attr("TextTag", m_textTag);
	f.XML_Attr("FontName", m_fontName);
	f.XML_Attr("ColorName", m_colorName);
	f.XML_Attr("RenderPost3D", m_bRenderPost3D);
	f.XML_Attr("HeightScale", m_heightScale);
	f.XML_Attr("WidthScale", m_widthScale);
	f.XML_EnumAttr("Justification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION);
	f.XML_EnumAttr("HorizontalJustification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION);
	f.XML_EnumAttr("VerticalJustification", reinterpret_cast<int&>(m_eVerticalJustification), _UI::UI_VERTICAL_TEXT_JUSTIFICATION);
}

void _UI::TUITextScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fbba0 // FUNCTION: SHH360 0x8272dac0
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TextTag", m_textTag, 0);
	aOptionsList.Opt_AddIDString("FontName", m_fontName, 0);
	aOptionsList.Opt_AddIDString("ColorName", m_colorName, 0);
	aOptionsList.Opt_AddBool("RenderPost3D", m_bRenderPost3D, 0);
	aOptionsList.Opt_AddIntDropList("Justification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION, 0);
}

void _UI::TUITextScreenItem::Init() // FUNCTION: SHH 0x107fbca0 // FUNCTION: SHH360 0x827301e0
{
	TUIScreenItem::Init();


	if (GetScreen()->GetManager()->GetUILanguage() == UILanguage_Japanese)
		SetFontName(TIDStringLiteral("shv_font_japanese"));

	SetText(m_textTag);
}

TIDString _UI::TUITextScreenItem::GetFontName() const // FUNCTION: SHH 0x107fbd80 // FUNCTION: SHH360 0x8272dbf0
{
	return m_fontName;
}






void _UI::TUITextScreenItem::GetColor(TColor& color) const // FUNCTION: SHH 0x107fbdc0 // FUNCTION: SHH360 0x82730290
{
	TUITextColor* pColor = GetScreen()->GetScreenList()->GetTextColor(GetColorName());

	if (pColor)
		pColor->GetColor(color);
	else
		color = TColor(255, 255, 255, 255);
	float alpha = GetRenderAlpha();
	color.a = static_cast<unsigned char>(color.a * alpha);
}


int _UI::TUITextScreenItem::GetWidth() const // FUNCTION: SHH 0x107fbea0 // FUNCTION: SHH360 0x8272dc10
{
	return (int)TGO::GetFontManager()->GetStringWidth(GetFontName(), GetText());
}








float _UI::TUITextScreenItem::GetHeightScale() const // FUNCTION: SHH 0x107fbf40 // FUNCTION: SHH360 0x82730360
{
	float heightScale = m_heightScale;
	float widthScale = 0.0f;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return heightScale;
}

float _UI::TUITextScreenItem::GetWidthScale() const // FUNCTION: SHH 0x107fbfd0 // FUNCTION: SHH360 0x82730438
{
	float heightScale = 0.0f;
	float widthScale = m_widthScale;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return widthScale;
}

void _UI::TUITextScreenItem::Render() // FUNCTION: SHH 0x107fc060 // FUNCTION: SHH360 0x82730510
{
	if (!IsVisible())
		return;
	if (!m_pText)
		return;
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	TColor color;
	GetColor(color);
	if (color.a == 0)
		return;
	switch (GetHorizontalJustification())
	{
	case Justify_Left: renderPosition.x = renderPosition.x; break;
#ifdef _XBOX
	case Justify_Center: renderPosition.x -= (TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) / 2.0f) * GetWidthScale(); break;
#else
	case Justify_Center: renderPosition.x -= (TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) / 2.0) * GetWidthScale(); break;
#endif
	case Justify_Right: renderPosition.x -= TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) * GetWidthScale(); break;
	default: renderPosition.x = renderPosition.x; break;
	}
	switch (GetVerticalJustification())
	{
	case Justify_Left: renderPosition.y = renderPosition.y; break;
#ifdef _XBOX
	case Justify_Center: renderPosition.y -= (TGO::GetFontManager()->GetStringHeight(GetFontName()) / 2.0f) * GetHeightScale(); break;
#else
	case Justify_Center: renderPosition.y -= (TGO::GetFontManager()->GetStringHeight(GetFontName()) / 2.0) * GetHeightScale(); break;
#endif
	case Justify_Right: renderPosition.y -= TGO::GetFontManager()->GetStringHeight(GetFontName()) * GetHeightScale(); break;
	default: renderPosition.y = renderPosition.y; break;
	}
	TFontRenderParams params(renderPosition);
	params.pUnicodeString = m_pText;
	params.fontName = GetFontName();
	params.startColor = color;
	params.renderColor = color;
	params.renderList = GetScreen()->GetManager()->Get2DRenderList(RenderPost3D());
	params.heightScale = GetHeightScale();
	params.widthScale = GetWidthScale();
	TGO::GetFontManager()->RenderString(params);
}

void _UI::TUITextScreenItem::Clone(_UI::TUITextScreenItem* pScreenItem) // FUNCTION: SHH 0x107fc5e0 // FUNCTION: SHH360 0x827307c8
{
	if (!pScreenItem)
		return;
	TVector basePos;
	pScreenItem->GetBasePosition(basePos);
	SetBasePosition(basePos);
	SetBaseAlpha(pScreenItem->GetBaseAlpha());

	SetText(pScreenItem->GetTextTag());
	SetTextColorName(pScreenItem->GetColorName());
	SetFontName(pScreenItem->GetFontName());
	SetVerticalJustification(pScreenItem->GetVerticalJustification());
	SetHorizontalJustification(pScreenItem->GetHorizontalJustification());

	SetHeightScale(pScreenItem->GetHeightScale());
	SetWidthScale(pScreenItem->GetWidthScale());
}

#ifndef _XBOX
void _UI::TUITextScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107fc870
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	switch (GetHorizontalJustification())
	{
	case Justify_Left: renderPosition.x = renderPosition.x; break;
	case Justify_Center: renderPosition.x -= (TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) / 2.0) * GetWidthScale(); break;
	case Justify_Right: renderPosition.x -= TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) * GetWidthScale(); break;
	default: renderPosition.x = renderPosition.x; break;
	}
	switch (GetVerticalJustification())
	{
	case Justify_Left: renderPosition.y = renderPosition.y; break;
	case Justify_Center: renderPosition.y -= (TGO::GetFontManager()->GetStringHeight(GetFontName()) / 2.0) * GetHeightScale(); break;
	case Justify_Right: renderPosition.y -= TGO::GetFontManager()->GetStringHeight(GetFontName()) * GetHeightScale(); break;
	default: renderPosition.y = renderPosition.y; break;
	}
	bounds.x = renderPosition.x;
	bounds.y = renderPosition.y;
	bounds.width = TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) * GetWidthScale();
	bounds.height = TGO::GetFontManager()->GetStringHeight(GetFontName()) * GetHeightScale();
}
#endif
_UI::TUINonLocalizedTextScreenItem::TUINonLocalizedTextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fcd70 // FUNCTION: SHH360 0x82733e88
	: TUITextScreenItem(pParent, pScreen)
{
}
void _UI::TUINonLocalizedTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fce20 // FUNCTION: SHH360 0x82736ac0
{
	TUITextScreenItem::XML_Serialize(f);
	f.XML_Attr("Text", m_text);
}
void _UI::TUINonLocalizedTextScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fce60 // FUNCTION: SHH360 0x8272dc88
{
	TUITextScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("Text", m_text, 0);
}
void _UI::TUINonLocalizedTextScreenItem::SetNonLocalizedText(TString text) // FUNCTION: SHH 0x107fceb0 // FUNCTION: SHH360 0x8272dce0
{
	m_nonLocalizedText.Clear();
	m_nonLocalizedText.AppendText(*text);
	SetText(m_nonLocalizedText.UnicodeString());
}
void _UI::TUINonLocalizedTextScreenItem::Init() // FUNCTION: SHH 0x107fcf60 // FUNCTION: SHH360 0x82730950
{
	TUITextScreenItem::Init();
	SetNonLocalizedText(m_text);
}
void _UI::TUINonLocalizedTextScreenItem::FreeLevelData() // FUNCTION: SHH 0x107fcfa0 // FUNCTION: SHH360 0x827340a0
{
	TUIScreenItem::FreeLevelData();
	m_nonLocalizedText.OnHeapReset();
}
void _UI::TUIWordWrappedTextScreenItem::Init() // FUNCTION: SHH 0x107fd360 // FUNCTION: SHH360 0x827309a8
{
	TUITextScreenItem::Init();
	if (m_lineSpacing == 0)
	{
		TFont* pFont = TGO::GetFontManager()->GetFontByName(GetFontName());
		if (pFont)
			m_lineSpacing = (int)pFont->GetCellHeight();
	}
}
void _UI::TUIWordWrappedTextScreenItem::SetText(TIDString textTag) // FUNCTION: SHH 0x107fd420 // FUNCTION: SHH360 0x8272df38
{
	TUITextScreenItem::SetText(textTag);
	SetText(IStandard->base.pIF->pStringTable->GetLocalText(textTag, 0));
}
void _UI::TUIWordWrappedTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fd1e0 // FUNCTION: SHH360 0x82736b10
{
	TUITextScreenItem::XML_Serialize(f);
	f.XML_Attr("MaxWidth", m_maxWidth);
	f.XML_Attr("MaxLines", m_maxLines);
	f.XML_Attr("LineSpacing", m_lineSpacing);
	f.XML_Attr("StartingLine", m_startingLine);
}
_UI::TUITextLine::TUITextLine(const unsigned short* pSrc, unsigned short index, int count) // FUNCTION: SHH 0x107fcfd0 // FUNCTION: SHH360 0x8272dd58
{
#ifdef _XBOX
	ASSERTMSG(count < UI_TEXT_LINE_MAX_LENGTH, "More characters in one line of Word Wrapped Text than allowed");
#else









































	ASSERTMSG(count < UI_TEXT_LINE_MAX_LENGTH, "More characters in one line of Word Wrapped Text than allowed");
#endif
	const unsigned short* pRead = pSrc + index;
	unsigned short* pDest = lineInfo;
	for (int i = 0; i < count; ++i) {
		*pDest = *pRead;
		++pDest; ++pRead;
	}
	*pDest = 0;
}

_UI::TUIWordWrappedTextScreenItem::TUIWordWrappedTextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fd0d0 // FUNCTION: SHH360 0x827340e0
	: TUITextScreenItem(pParent, pScreen), m_maxWidth(2000), m_maxLines(100), m_lineSpacing(0), m_startingLine(0)
{}

_UI::TUIWordWrappedTextScreenItem::~TUIWordWrappedTextScreenItem() // FUNCTION: SHH 0x107fd170 // FUNCTION: SHH360 0x82734288
{ ClearAndDelete(m_dTextLines); }

void _UI::TUIWordWrappedTextScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fd260 // FUNCTION: SHH360 0x8272de18
{
	TUITextScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddInteger("MaxWidth", m_maxWidth, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("MaxLines", m_maxLines, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("LineSpacing", m_lineSpacing, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("StartingLine", m_startingLine, -2147483646, 2147483647, 0);
}

void _UI::TUIWordWrappedTextScreenItem::SetText(localization::TText text) // FUNCTION: SHH 0x107fd4c0 // FUNCTION: SHH360 0x82735bf0
{
	TUITextScreenItem::SetText(text.UnicodeString());
	if (!GetText()) return;
	const unsigned short* pOrignalText = text.UnicodeString();
	int length = text.Length() + 1;
	STD_XBOX_ONLY(ASSERTMSG(length < UI_WORD_WRAPPED_TEXT_MAX_LENGTH, "More characters in a Word Wrapped Text than Allowed");)










































	STD_PC_ONLY(ASSERTMSG(length < UI_WORD_WRAPPED_TEXT_MAX_LENGTH, "More characters in a Word Wrapped Text than Allowed");)
	unsigned short pText[UI_WORD_WRAPPED_TEXT_MAX_LENGTH];
	MemCpy(pText, pOrignalText, length * sizeof(unsigned short));
	if (!pText)
		return;
	ClearAndDelete(m_dTextLines);
	TFont* pFont = TGO::GetFontManager()->GetFontByName(GetFontName());
	if (!pFont)
		return;
	int lineWidth = 0;
	int lastSpaceIndex = 0;
	int currentIndex = 0;
	int charWidth = 0;
	int kerning = (int)pFont->GetKerning();
	int spaceWidth = (int)pFont->GetSpaceWidth();
	int lineStartIndex = 0;
	int currentLine = 0;
	bool bSpaceFound = false;
	while (unsigned short pChar = pText[currentIndex])
	{
		TFontCharacter* pCharacter = pFont->FindCharacter(pChar);
		if (OnCharacterEvent(pText, pChar, currentIndex, lineWidth, lastSpaceIndex, length, currentLine, lineStartIndex, bSpaceFound))
			continue;
		if (!pCharacter)
		{
			lineWidth += spaceWidth;
			lastSpaceIndex = currentIndex;
			++currentIndex;
			bSpaceFound = true;
			continue;
		}
		charWidth = (int)pCharacter->GetWidth();
		if (lineWidth + charWidth > m_maxWidth)
		{
			TUITextLine* pLine = new TUITextLine(pText, lineStartIndex, lastSpaceIndex - lineStartIndex);
			m_dTextLines.Add(pLine);
			++currentLine;
			if (bSpaceFound == true)
			{
				currentIndex = lastSpaceIndex + 1;
				bSpaceFound = false;
			}
			else
			{
				++currentIndex;
			}
			lineStartIndex = currentIndex;
			lineWidth = 0;
		}
		else
		{
			lineWidth += charWidth;
			lineWidth += kerning;
			++currentIndex;
		}
	}
	TUITextLine* pLine = new TUITextLine(pText, lineStartIndex, currentIndex - lineStartIndex);
	m_dTextLines.Add(pLine);
}

void _UI::TUIWordWrappedTextScreenItem::FreeLevelData() // FUNCTION: SHH 0x107fda10 // FUNCTION: SHH360 0x827342e0
{
	TUIScreenItem::FreeLevelData();

	for (int i = m_dTextLines.Length() - 1; i >= 0; --i)
	{
		if (!Mem_DataIsInGlobalHeap(m_dTextLines[i]))
		{
			delete m_dTextLines[i];
			m_dTextLines.Remove(i);
		}
	}
}

bool _UI::TUIWordWrappedTextScreenItem::OnCharacterEvent(unsigned short* pText, unsigned short pCharacter, int& currentIndex, int& lineWidth, int& lastSpaceIndex, int& totalStringLength, int& currentLine, int& lineStartIndex, bool& bSpaceFound) // FUNCTION: SHH 0x107fdab0 // FUNCTION: SHH360 0x82735f48
{
	if (pCharacter == L'<')
	{
		++currentIndex;

		while ((pCharacter = pText[currentIndex]) != 0)
		{
			if (pCharacter == L'>')
			{
				++currentIndex;
				break;
			}
			++currentIndex;
		}
		return true;
	}
	if (pCharacter == L'\\' && pText[currentIndex + 1] == L'n')
	{
		m_dTextLines.Add(new TUITextLine(pText, lineStartIndex, currentIndex - lineStartIndex));
		++currentLine;
		++currentIndex;
		++currentIndex;
		lastSpaceIndex = currentIndex;
		lineStartIndex = currentIndex;
		lineWidth = 0;
		return true;
	}
	return false;
}






















int _UI::TUIWordWrappedTextScreenItem::GetLineWidth(int lineIndex) const // FUNCTION: SHH 0x107fdcc0 // FUNCTION: SHH360 0x82730a38
{
	return (int)TGO::GetFontManager()->GetStringWidth(GetFontName(), m_dTextLines[lineIndex]->lineInfo);
}


















void _UI::TUIWordWrappedTextScreenItem::ClearText() // FUNCTION: SHH 0x107fdc20 // FUNCTION: SHH360 0x82734418
{
	TUITextScreenItem::ClearText();
	ClearAndDelete(m_dTextLines);
}

int _UI::TUIWordWrappedTextScreenItem::GetWidth() const // FUNCTION: SHH 0x107fdc50 // FUNCTION: SHH360 0x8272f240
{
	int width = 0;
	for (int i = 0; i < m_dTextLines.Length(); ++i)
	{
		int lineWidth = GetLineWidth(i);

		if (lineWidth > width)
			width = lineWidth;
	}

	return width;
}

void _UI::TUIWordWrappedTextScreenItem::Render() // FUNCTION: SHH 0x107fdd70 // FUNCTION: SHH360 0x82730ab8
{
	if (!IsVisible())
		return;
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	TColor color;
	GetColor(color);
	if (color.a == 0)
		return;
	switch (GetVerticalJustification())
	{
	case Justify_Left: renderPosition.y = renderPosition.y; break;
#ifdef _XBOX
	case Justify_Center: renderPosition.y -= (m_lineSpacing * GetHeightScale() * m_dTextLines.Length()) / 2.0f; break;
#else
	case Justify_Center: renderPosition.y -= (m_lineSpacing * GetHeightScale() * m_dTextLines.Length()) / 2.0; break;
#endif
	case Justify_Right: renderPosition.y -= m_lineSpacing * GetHeightScale() * m_dTextLines.Length(); break;
	default: renderPosition.y = renderPosition.y; break;
	}
	float renderXCoordinate = renderPosition.x;
	TFontRenderParams params(renderPosition);
	params.fontName = GetFontName();
	params.startColor = color;
	params.renderColor = color;
	params.renderList = GetScreen()->GetManager()->Get2DRenderList(RenderPost3D());
	for (int i = m_startingLine, totalLines = m_dTextLines.Length(); i < totalLines; ++i)
	{
		if (i < m_startingLine + m_maxLines)
		{
			switch (GetHorizontalJustification())
			{
			case Justify_Left: renderPosition.x = renderXCoordinate; break;
			case Justify_Center: renderPosition.x = renderXCoordinate - ((float)GetLineWidth(i) / 2.0f); break;
			case Justify_Right: renderPosition.x = renderXCoordinate - (float)GetLineWidth(i); break;
			case Justify_Center_Left_Aligned: renderPosition.x = renderXCoordinate - ((float)GetWidth() / 2.0f); break;
			default: renderPosition.x = renderXCoordinate; break;
			}
			params.vector = renderPosition;
			params.pUnicodeString = m_dTextLines[i]->lineInfo;
			TGO::GetFontManager()->RenderString(params);
		}
		renderPosition.y += m_lineSpacing;
	}
}



















































































































_UI::TUIStreamingScreenItem::TUIStreamingScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fe230 // FUNCTION: SHH360 0x82734430
	: TUIScreenItem(pParent, pScreen), m_pStreamGroup(0)
{
}

_UI::TUIStreamingScreenItem::~TUIStreamingScreenItem() // FUNCTION: SHH 0x107fe2a0 // FUNCTION: SHH360 0x827345d8
{
	m_pStreamGroup = 0;
}

void _UI::TUIStreamingScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fe300 // FUNCTION: SHH360 0x82736b98
{
	TUIScreenItem::XML_Serialize(f);
	f.XML_Attr("StreamGroupName", m_streamingGroupName);
}

void _UI::TUIStreamingScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fe340 // FUNCTION: SHH360 0x8272dfc8
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("StreamGroupName", m_streamingGroupName, 0);
}

void _UI::TUIStreamingScreenItem::SetupStreamGroup() // FUNCTION: SHH 0x107fe390 // FUNCTION: SHH360 0x82730dd8
{
	m_pStreamGroup = rtti_cast<TUIControllerStreamGroup>(GetScreen()->GetController(m_streamingGroupName));

	if (m_pStreamGroup)
	{
		if (!m_pStreamGroup->IsRegistered())
			m_pStreamGroup->RegisterStreamGroup();

		m_pStreamGroup->AddStreamingScreenItem(this);
	}
}

void _UI::TUIStreamingScreenItem::PreCache() // FUNCTION: SHH 0x107fe400 // FUNCTION: SHH360 0x82730e90
{
	TUIScreenItem::PreCache();
	SetupStreamGroup();
}

void _UI::TUIStreamingScreenItem::Init() // FUNCTION: SHH 0x107fe420 // FUNCTION: SHH360 0x82730ec8
{
	TUIScreenItem::Init();
	SetupStreamGroup();
}

bool _UI::TUIStreamingScreenItem::IsLoaded() const // FUNCTION: SHH 0x107fe440 // FUNCTION: SHH360 0x8272f2a8
{
	if (IsStreamed())
		return IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(GetStreamGroup()->GetStreamGroupIndex());
	return true;
}


_UI::TUIControllerStreamGroup* _UI::TUIStreamingScreenItem::GetStreamGroup() const // FUNCTION: SHH 0x107fe490 // FUNCTION: SHH360 0x8272e020
{
	return m_pStreamGroup;
}





_UI::TUITextureScreenItem::TUITextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107fe4b0 // FUNCTION: SHH360 0x82734658
#ifdef _XBOX
	: TUIStreamingScreenItem(pParent, pScreen)
#else
	: TUIStreamingScreenItem(pParent, pScreen), m_bHideIfUsingMouse(false), m_bHideIfNotUsingMouse(false)
#endif
{
}

_UI::TUITextureScreenItem::~TUITextureScreenItem() // FUNCTION: SHH 0x107fe580 // FUNCTION: SHH360 0x82734800
{
	ClearTexture(false);
}








int _UI::TUITextureScreenItem::GetBaseWidth() const // FUNCTION: SHH 0x107fe620 // FUNCTION: SHH360 0x8272f2d8
{
	TResource<TRndTexture> pTexture = GetTexture();

	if (pTexture.IsPtrValid())
		return pTexture->Width();

	return 0;
}

int _UI::TUITextureScreenItem::GetBaseHeight() const // FUNCTION: SHH 0x107fe690 // FUNCTION: SHH360 0x8272f358
{
	TResource<TRndTexture> pTexture = GetTexture();

	if (pTexture.IsPtrValid())
		return pTexture->Height();

	return 0;
}






















void _UI::TUITextureScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fe700 // FUNCTION: SHH360 0x82736be8
{
	TUIStreamingScreenItem::XML_Serialize(f);
	f.XML_Attr("FileName", m_textureFileName);
	f.XML_Attr("PCFileName", m_pcTextureFileName);
	f.XML_Attr("XboxFileName", m_xboxTextureFileName);
	f.XML_Attr("PS3FileName", m_ps3TextureFileName);
	TString platformSpecificFileName;
	if (f.XML_IsReading() == true)
	{
		switch (GetScreen()->GetScreenList()->GetManager()->GetUIPlatform())
		{
		case UIPlatform_PC:
			platformSpecificFileName = m_pcTextureFileName;
			break;
		case UIPlatform_Xbox_360:
			platformSpecificFileName = m_xboxTextureFileName;
			break;
		case UIPlatform_Playstation_3:
			platformSpecificFileName = m_ps3TextureFileName;
			break;
		}
		if (platformSpecificFileName.Length() > 0)
			m_textureFileName = platformSpecificFileName;
	}
#ifndef _XBOX
	f.XML_Attr("HideIfUsingMouse", m_bHideIfUsingMouse);
	f.XML_Attr("HideIfNotUsingMouse", m_bHideIfNotUsingMouse);
#endif
}

void _UI::TUITextureScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fe8b0 // FUNCTION: SHH360 0x8272e028
{
	TUIStreamingScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("FileName", m_textureFileName, 0);
#ifndef _XBOX
	aOptionsList.Opt_AddBool("HideIfUsingMouse", m_bHideIfUsingMouse, 0);
	aOptionsList.Opt_AddBool("HideIfNotUsingMouse", m_bHideIfNotUsingMouse, 0);
#endif
}

void _UI::TUITextureScreenItem::PreCache() // FUNCTION: SHH 0x107fe950 // FUNCTION: SHH360 0x82730f00
{
	TUIStreamingScreenItem::PreCache();
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
	TResource_Base* pTexture = IStandard->base.pIF->pRes->PreCache(m_textureFileName, RESOURCETYPE_TEXTURE, 0);
	if (pTexture)
		pTexture->m_flags |= 0x2000;
#ifndef _XBOX
	if (StrICmp(*m_textureFileName, "shv_logoshh01") == 0)
	{
		TResource_Base* pJPTexture = IStandard->base.pIF->pRes->PreCache("shh_shhlogojapanese01", RESOURCETYPE_TEXTURE, 0);
		if (pJPTexture)
			pJPTexture->m_flags |= 0x2000;
	}
#endif
	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
}

void _UI::TUITextureScreenItem::SetTexture(const TString& textureName) // FUNCTION: SHH 0x107feb10 // FUNCTION: SHH360 0x82730fc0
{
	ClearTexture(false);
	m_textureFileName = textureName;
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
	IStandard->base.pIF->pRes->GetResource(m_pTexture, textureName, RESOURCETYPE_TEXTURE);
	IStandard->base.pIF->Res()->Lock(m_pTexture.m_pResBase, 0);
	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
}



void _UI::TUITextureScreenItem::ClearTexture(bool bClearTextureName) // FUNCTION: SHH 0x107fec50 // FUNCTION: SHH360 0x8272f3d8
{
	if (IsValid())
		IStandard->base.pIF->Res()->Unlock(m_pTexture.m_pResBase, false, false);

	m_pTexture = TResource<TRndTexture>();

	if (bClearTextureName)
		m_textureFileName = "";
}

void _UI::TUITextureScreenItem::SetTextureFrame(unsigned int frameNumber) // FUNCTION: SHH 0x107fecf0 // FUNCTION: SHH360 0x8272f478
{
	if (m_pTexture.IsPtrValid())
		m_pTexture->SetFrame(frameNumber);
}

void _UI::TUITextureScreenItem::Init() // FUNCTION: SHH 0x107feae0 // FUNCTION: SHH360 0x82732c78
{
	TUIStreamingScreenItem::Init();
	SetTexture(m_textureFileName);
}



void _UI::TUITextureScreenItem::Render() // FUNCTION: SHH 0x107fede0 // FUNCTION: SHH360 0x82731108
{
	if (!IsVisible())
		return;
	if (!(GetTexture() != 0))
		return;
	if (!IsLoaded())
		return;
#ifndef _XBOX
	if (m_bHideIfUsingMouse && (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) ||
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
		return;
	if (m_bHideIfNotUsingMouse && static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) &&
		!static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		return;
#endif

	TUISimpleRenderParameters params;
	GetRenderParams(params);
	GetScreen()->GetScreenList()->GetManager()->RenderTexture(params);
}

unsigned int _UI::TUITextureScreenItem::GetRenderFlags() const // FUNCTION: SHH 0x107fefb0 // FUNCTION: SHH360 0x8272e0b8
{

	unsigned int unk1 = 0x0c;
	return unk1;
}













void _UI::TUITextureScreenItem::GetRenderParams(_UI::TUISimpleRenderParameters& params) const // FUNCTION: SHH 0x107ff050 // FUNCTION: SHH360 0x827311f0
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);

	params.Create(GetTexture(), GetRenderFlags(), GetFinalBlendType(), renderPosition, (float)GetRenderWidth(), (float)GetRenderHeight(), GetRenderAlpha(), false);
}



unsigned int _UI::TUITextureScreenItem::GetNumberOfTextureFrames() const // FUNCTION: SHH 0x107fed70 // FUNCTION: SHH360 0x827310a0
{
	if (m_pTexture.IsPtrValid())
		return m_pTexture->NumFrames();

	return 0;
}


#ifndef _XBOX
void _UI::TUITextureScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107ff100
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	bounds.width = (float)GetRenderWidth();
	bounds.height = (float)GetRenderHeight();
	bounds.x = renderPosition.x - bounds.width * 0.5f;
	bounds.y = renderPosition.y - bounds.height * 0.5f;
}
#endif


unsigned int _UI::TUITextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fefd0 // FUNCTION: SHH360 0x8272e0c0
{
	return RND_FINALBLEND_ALPHA;
}

TResource<TRndTexture> _UI::TUITextureScreenItem::GetTexture() const // FUNCTION: SHH 0x107fefe0 // FUNCTION: SHH360 0x8272f4f8
{
	if (m_pTexture.IsPtrValid())
		return m_pTexture;

	return TResource<TRndTexture>();
}

void _UI::TUIHeavyTextureScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ff330 // FUNCTION: SHH360 0x82736d10
{
	TUITextureScreenItem::XML_Serialize(f);

	f.XML_Attr("UpperLeftU", m_upperLeftU);
	f.XML_Attr("UpperLeftV", m_upperLeftV);
	f.XML_Attr("UpperRightU", m_upperRightU);
	f.XML_Attr("UpperRightV", m_upperRightV);
	f.XML_Attr("LowerLeftU", m_lowerLeftU);
	f.XML_Attr("LowerLeftV", m_lowerLeftV);
	f.XML_Attr("LowerRightU", m_lowerRightU);
	f.XML_Attr("LowerRightV", m_lowerRightV);

	f.XML_Attr("RenderPost3D", m_bPost3D);
	f.XML_Attr("Additive", m_bAdditiveMode);
	f.XML_Attr("InvertVertically", m_bInvertVertically);
	f.XML_Attr("InvertHorizontally", m_bInvertHorizontally);
	f.XML_Attr("Rotation", m_rotation);
	f.XML_Attr("HeightScale", m_heightScale);
	f.XML_Attr("WidthScale", m_widthScale);
	f.XML_EnumAttr("FinalBlendType", m_finalBlendType, _UI::FINALBLEND_TYPES);
	f.XML_EnumAttr("HorizontalJustification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION);
	f.XML_EnumAttr("VerticalJustification", reinterpret_cast<int&>(m_eVerticalJustification), _UI::UI_VERTICAL_TEXT_JUSTIFICATION);
	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Blue", m_color.b);
}











_UI::TUIHeavyTextureScreenItem::TUIHeavyTextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107ff1b0 // FUNCTION: SHH360 0x82734868
	: TUITextureScreenItem(pParent, pScreen), m_color(TColor::White()), m_pTextureOverride(0),
	  m_heightScale(1.0f), m_widthScale(1.0f), m_upperLeftU(0.0f), m_upperLeftV(0.0f),
	  m_upperRightU(1.0f), m_upperRightV(0.0f), m_lowerLeftU(0.0f), m_lowerLeftV(1.0f),
	  m_lowerRightU(1.0f), m_lowerRightV(1.0f), m_rotation(0), m_finalBlendType(RND_FINALBLEND_ALPHA),
	  m_eHorizontalJustification(Justify_Left), m_eVerticalJustification(Justify_Left),
	  m_bAdditiveMode(false), m_bInvertVertically(false), m_bInvertHorizontally(false), m_bPost3D(false)
{
}















































void _UI::TUIHeavyTextureScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ff540 // FUNCTION: SHH360 0x8272e0c8
{
	TUITextureScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("UpperLeftU", m_upperLeftU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("UpperLeftV", m_upperLeftV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("UpperRightU", m_upperRightU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("UpperRightV", m_upperRightV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerLeftU", m_lowerLeftU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerLeftV", m_lowerLeftV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerRightU", m_lowerRightU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerRightV", m_lowerRightV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddBool("Additive", m_bAdditiveMode, 0);
	aOptionsList.Opt_AddBool("InvertVertically", m_bInvertVertically, 0);
	aOptionsList.Opt_AddBool("InvertHorizontally", m_bInvertHorizontally, 0);
	aOptionsList.Opt_AddInteger("Rotation", m_rotation, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddFloat("HeightScale", m_heightScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("WidthScale", m_widthScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIntDropList("FinalBlendType", reinterpret_cast<int&>(m_finalBlendType), FINALBLEND_TYPES, 0);
	aOptionsList.Opt_AddIntDropList("HorizontalJustification", reinterpret_cast<int&>(m_eHorizontalJustification), UI_HORIZONTAL_TEXT_JUSTIFICATION, 0);
	aOptionsList.Opt_AddIntDropList("VerticalJustification", reinterpret_cast<int&>(m_eVerticalJustification), UI_VERTICAL_TEXT_JUSTIFICATION, 0);
	aOptionsList.Opt_AddColor("Color", m_color, 0);
}

TRndTexture* _UI::TUIHeavyTextureScreenItem::GetTextureOverride() const // FUNCTION: SHH 0x107ffb90 // FUNCTION: SHH360 0x8272e610
{
	if (m_pTextureOverride)
		return m_pTextureOverride;
	return 0;
}

void _UI::TUIHeavyTextureScreenItem::GetRenderParams(TUISimpleRenderParameters& params) const // FUNCTION: SHH 0x107ffbc0 // FUNCTION: SHH360 0x82732cb8
{
	TColor color;
	GetColor(color);
	float width = (float)GetRenderWidth();
	float height = (float)GetRenderHeight();

	params.Texture = GetTexture();
	params.TextureOverride = GetTextureOverride();
	params.RenderFlags = GetRenderFlags();
	params.FinalBlendType = GetFinalBlendType();
	params.Post3D = m_bPost3D;

	params.VertexList[0].U = m_upperLeftU;
	params.VertexList[0].V = m_upperLeftV;
	params.VertexList[0].color = color;
	params.VertexList[0].position.x = m_upperLeftU * width;
	params.VertexList[0].position.y = m_upperLeftV * height;

	params.VertexList[2].U = m_upperRightU;
	params.VertexList[2].V = m_upperRightV;
	params.VertexList[2].color = color;
	params.VertexList[2].position.x = m_upperRightU * width;
	params.VertexList[2].position.y = m_upperRightV * height;

	params.VertexList[1].U = m_lowerLeftU;
	params.VertexList[1].V = m_lowerLeftV;
	params.VertexList[1].color = color;
	params.VertexList[1].position.x = m_lowerLeftU * width;
	params.VertexList[1].position.y = m_lowerLeftV * height;

	params.VertexList[3].U = m_lowerRightU;
	params.VertexList[3].V = m_lowerRightV;
	params.VertexList[3].color = color;
	params.VertexList[3].position.x = m_lowerRightU * width;
	params.VertexList[3].position.y = m_lowerRightV * height;

	if (IsVerticallyInverted())
		params.InvertVertically();
	if (IsHorizontallyInverted())
		params.InvertHorizontally();

	params.Rotate(GetRotation());
	params.JustifyHorizontally(GetHorizontalJustification());
	params.JustifyVertically(GetVerticalJustification());

	TVector renderPosition;
	GetRenderPosition(renderPosition);
	params.AdjustRenderPosition(renderPosition);
}


























void _UI::TUIHeavyTextureScreenItem::GetColor(TColor& color) const // FUNCTION: SHH 0x107fff40 // FUNCTION: SHH360 0x82731310
{
	color = m_color;

	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustColor(color);
	}

#ifdef _XBOX
	color.a = (unsigned char)(GetRenderAlpha() * 255.0f);
#else
	color.a = (unsigned char)(GetRenderAlpha() * 255.0);
#endif
}




















unsigned int _UI::TUIHeavyTextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fff00 // FUNCTION: SHH360 0x8272e618
{
	return m_finalBlendType;
}

unsigned int _UI::TUIHeavyTextureScreenItem::GetRenderFlags() const // FUNCTION: SHH 0x107fff20 // FUNCTION: SHH360 0x8272e620
{
	unsigned int flags = TUITextureScreenItem::GetRenderFlags();
	return flags;
}

float _UI::TUIHeavyTextureScreenItem::GetHeightScale() const // FUNCTION: SHH 0x107fffe0 // FUNCTION: SHH360 0x82731418
{
	float heightScale = m_heightScale;
	float widthScale = 0.0f;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return heightScale;
}

float _UI::TUIHeavyTextureScreenItem::GetWidthScale() const // FUNCTION: SHH 0x10800070 // FUNCTION: SHH360 0x827314f0
{
	float widthScale = m_widthScale;
	float heightScale = 0.0f;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return widthScale;
}


















int _UI::TUIHeavyTextureScreenItem::GetRotation() const // FUNCTION: SHH 0x10800100 // FUNCTION: SHH360 0x827315c8
{
	int degrees = m_rotation;
	for (int i = 0; i < m_dComponents.Length(); ++i)
	{
		m_dComponents[i]->AdjustRotation(degrees);
	}
	return degrees;
}



int _UI::TUIHeavyTextureScreenItem::GetRenderWidth() const // FUNCTION: SHH 0x10800170 // FUNCTION: SHH360 0x82731698
{
	if (m_pTextureOverride)
		return m_pTextureOverride->Width();


	return static_cast<int>(TUITextureScreenItem::GetRenderWidth() * GetWidthScale());
}

int _UI::TUIHeavyTextureScreenItem::GetRenderHeight() const // FUNCTION: SHH 0x108001d0 // FUNCTION: SHH360 0x82731718
{
	if (m_pTextureOverride)
		return m_pTextureOverride->Height();


	return static_cast<int>(TUITextureScreenItem::GetRenderHeight() * GetHeightScale());
}

void _UI::TUIHeavyTextureScreenItem::SetUV(float minU, float maxU, float minV, float maxV) // FUNCTION: SHH 0x10800230 // FUNCTION: SHH360 0x8272e628
{
	m_upperLeftU = minU;
	m_lowerLeftU = minU;
	m_upperRightU = maxU;
	m_lowerRightU = maxU;
	m_upperLeftV = minV;
	m_upperRightV = minV;
	m_lowerLeftV = maxV;
	m_lowerRightV = maxV;
}

void _UI::ScaleForResolution(TVector& screenPositon) // FUNCTION: SHH 0x108002c0 // FUNCTION: SHH360 0x8272e650
{
#ifdef _XBOX
	float scale = (float)IStandard->base.pIF->pStaticParams->vidRes / GCORE_REAL(1280.0);
#else
	float scale = (float)IStandard->base.pIF->pDynamicParams->ScreenResWidth / GCORE_REAL(1280.0);
#endif
	screenPositon.x *= scale;
	screenPositon.y *= scale;
}






_UI::TUILightScreenItem::TUILightScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10800330 // The allocation cleanup lands at a different unwind frame offset. // FUNCTION: SHH360 0x82734aa8
	: TUIScreenItem(pParent, pScreen), m_color(255, 255, 255, 255), m_pLight(0), m_range(100)
{
	m_pLight = new TRndPixelLight(RND_LIGHT_OMNI);
	m_pLight->SetAttenuationType(RND_LIGHT_ATTENUATION_LINEAR, 1.0f);
	m_pLight->SetInner(1.7453293f);
	m_pLight->SetOuter(3.1415927f);
}
_UI::TUILightScreenItem::~TUILightScreenItem() // FUNCTION: SHH 0x10800450 // FUNCTION: SHH360 0x82734db0
{
	if (m_pLight)
		m_pLight->MarkForDeletion();
	m_pLight = 0;
}


TRndLight* _UI::TUILightScreenItem::GetLight() const // FUNCTION: SHH 0x108004c0 // FUNCTION: SHH360 0x8272e6a0
{
	return m_pLight;
}

void _UI::TUILightScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108004e0 // FUNCTION: SHH360 0x82736f08
{
	TUIScreenItem::XML_Serialize(f);

	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Blue", m_color.b);
	f.XML_Attr("Range", m_range);
}
void _UI::TUILightScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10800550 // FUNCTION: SHH360 0x8272e6a8
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddColor("LightColor", m_color, 0);
	aOptionsList.Opt_AddInteger("Range", m_range, 0, INT_MAX, 0);
}

void _UI::TUILightScreenItem::Init() // FUNCTION: SHH 0x108005d0 // FUNCTION: SHH360 0x82731798
{
	TUIScreenItem::Init();
	m_pLight->SetColor(TRGB(m_color));
	m_pLight->SetRange(static_cast<float>(m_range));
}


















void _UI::TUILightScreenItem::Tick(float elapsed) // FUNCTION: SHH 0x10800690 // FUNCTION: SHH360 0x827318e8
{
	TUIScreenItem::Tick(elapsed);

	TVector renderPosition;
	GetRenderPosition(renderPosition);
	ScaleForResolution(renderPosition);

	TVector2 meshScreen;
	meshScreen.x = renderPosition.x;
	meshScreen.y = renderPosition.y;
	TMatrix4 meshWorld;
	IUIManager::Instance()->GetCamera()->ProjectScreenToWorld(meshWorld.rl, meshScreen, false, renderPosition.z);
	m_pLight->SetPosition(meshWorld.rl);
}


_UI::TUIMeshScreenItem::TUIMeshScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10800740 // FUNCTION: SHH360 0x82734e40
	: TUIStreamingScreenItem(pParent, pScreen), m_glowMeshIdx(0xffff), m_pMesh(0), m_pWeapon(0), m_xRotation(0.0f), m_yRotation(0.0f), m_zRotation(0.0f), m_scale(1.0f), m_bRenderInWorldList(false)
{
}

_UI::TUIMeshScreenItem::~TUIMeshScreenItem() // FUNCTION: SHH 0x10800850 // FUNCTION: SHH360 0x82735048
{
	ReleaseMeshAndWeapon();
}

void _UI::TUIMeshScreenItem::ReleaseMeshAndWeapon() // FUNCTION: SHH 0x108008e0 // FUNCTION: SHH360 0x82732f00
{
	if (m_pMesh)
	{
		if (m_pMesh->m_pModel.IsResourceValid())
		{
			for (int i = 0, listLength = m_dLightList.Length(); i < listLength; ++i)
			{
				if (m_dLightList[i]->GetLight())
					m_dLightList[i]->GetLight()->RemoveFromRenderable(m_pMesh->m_pModel.GetPtr());
			}
		}

		if (!m_pWeapon)
		{
			delete m_pMesh;
		}
		else
		{
			if (!m_pWeapon->IsHeld())
			{
				if (m_glowMeshIdx != 0xffff)
				{
					if (m_pMesh->m_pModel.IsResourceValid())
					{
						TRndMeshStatic* pGlow = m_pMesh->m_pModel->GetMesh(m_glowMeshIdx);
						if (pGlow)
							pGlow->ClearGhostingStateFlag();
					}
					m_glowMeshIdx = 0xffff;
				}
				m_pWeapon->EndAction(WEAPON_ACTION_INSPECT);
				m_pWeapon->Mtx_SetWorld(m_SaveMtx, true);
			}
			else
			{
				m_pWeapon->EndAction(WEAPON_ACTION_INSPECT);
				m_pWeapon->EndAction(WEAPON_ACTION_GLOW_OFF);
			}
		}

		m_pWeapon = 0;
		m_pMesh = 0;
	}
}











void _UI::TUIMeshScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10800b70 // FUNCTION: SHH360 0x82736f90
{
	TUIStreamingScreenItem::XML_Serialize(f);
	f.XML_Attr("FileName", m_meshFileName);
	f.XML_Attr("XRotation", m_xRotation);
	f.XML_Attr("YRotation", m_yRotation);
	f.XML_Attr("ZRotation", m_zRotation);
	f.XML_Attr("Scale", m_scale);
	f.XML_Attr("RenderInWorldList", m_bRenderInWorldList);
	f.XML_ChildValueList("LightLink", m_dLightLinkList);
}

void _UI::TUIMeshScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10800c30 // FUNCTION: SHH360 0x8272e740
{
	TUIStreamingScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("FileName", m_meshFileName, 0);
	aOptionsList.Opt_AddFloat("XRotation", m_xRotation, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YRotation", m_yRotation, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("ZRotation", m_zRotation, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIDStringArray("LinkedLights", m_dLightLinkList, 0);
}

TGMAttachment* _UI::TUIMeshScreenItem::GetAttachment(TIDString name) const // FUNCTION: SHH 0x10800e00 // FUNCTION: SHH360 0x82731a50
{
	if (!m_pMesh)
		return 0;

	int i = 0;
	for (int nAttachments = m_pMesh->m_dAttachment.Length(); i < nAttachments; ++i)
	{
		if (m_pMesh->m_dAttachment[i]->GetName() == name)
			return m_pMesh->m_dAttachment[i];
	}

	return 0;
}

void _UI::TUIMeshScreenItem::SetMesh(const TString& meshName) // FUNCTION: SHH 0x10800f80 // FUNCTION: SHH360 0x827350a0
{
	if (m_pMesh && Mem_DataIsInGlobalHeap(m_pMesh))
		return;
	if (meshName.IsEmpty())
		return;
	ReleaseMeshAndWeapon();

	TGMMeshSpec meshSpec;
	meshSpec.m_file.Set(meshName);
	m_pMesh = new TGMMesh();
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
	if (!m_pMesh->Load(meshSpec))
	{
		delete m_pMesh;
		m_pMesh = 0;
		return;
	}
	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
	if (IsStreamed() && !m_pMesh->m_pModel.IsResourceValid())
	{
		m_pMesh->m_pModel.GetResourceBase()->m_flags |= (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2;
	}
	unsigned short meshIDX;
	if (m_pMesh->m_pModel->GetMesh(TIDStringLiteral("Glow"), meshIDX))
	{
		TRndRenderable* pRenderable = m_pMesh->m_pModel->GetMesh(meshIDX);
		if (pRenderable)
			pRenderable->SetGhostingStateFlag();
	}
	GetMeshCenter();
	AddModelToLights();
}





















void _UI::TUIMeshScreenItem::SetWeapon(const IWeapon* pWeapon, TIDString& glowName) // FUNCTION: SHH 0x10801340 // FUNCTION: SHH360 0x82735410
{
	if (!pWeapon)
		return;

	ReleaseMeshAndWeapon();

	m_pWeapon = const_cast<IWeapon*>(pWeapon);
	m_SaveMtx = m_pWeapon->Mtx_GetWorld();

	if (m_pWeapon->m_bIsUpgraded)
		m_pMesh = m_pWeapon->m_pUpgrade->Mesh();
	else
		m_pMesh = m_pWeapon->Mesh();

	GetMeshCenter();
	AddModelToLights();

	m_glowMeshIdx = 0xffff;
	m_pMesh->m_pModel->GetMesh(glowName, m_glowMeshIdx);

	if (m_glowMeshIdx != 0xffff)
	{
		TRndMeshStatic* pGlowMesh = m_pMesh->m_pModel->GetMesh(m_glowMeshIdx);
		if (pGlowMesh)
			pGlowMesh->SetGhostingStateFlag();
	}

	m_pWeapon->BeginAction(WEAPON_ACTION_INSPECT, 0);
}






void _UI::TUIMeshScreenItem::GetMeshCenter() // FUNCTION: SHH 0x108014e0 // FUNCTION: SHH360 0x82733220
{
	if (m_pMesh->m_pModel.IsResourceValid())
	{
		TBoundBox bb;
		m_pMesh->GetLocalBounds(0, bb);
		m_center = bb.GetCenter() * m_scale;
		UpdateMesh(0.0f);
	}
}

void _UI::TUIMeshScreenItem::AddModelToLights() // FUNCTION: SHH 0x108015a0 // FUNCTION: SHH360 0x82733328
{
	if (m_pMesh->m_pModel.IsResourceValid())
	{
		int i = 0;
		for (int nLights = m_dLightList.Length(); i < nLights; ++i)
		{
			if (m_dLightList[i]->GetLight())
				m_dLightList[i]->GetLight()->AddToRenderable(m_pMesh->m_pModel.GetPtr());
		}
	}
}











void _UI::TUIMeshScreenItem::Release() // FUNCTION: SHH 0x108014c0 // FUNCTION: SHH360 0x82733218
{
	ReleaseMeshAndWeapon();
}

void _UI::TUIMeshScreenItem::PreCache() // FUNCTION: SHH 0x108016a0 // FUNCTION: SHH360 0x82731b88
{
	TUIStreamingScreenItem::PreCache();
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());

	IStandard->base.pIF->pRes->PreCache(m_meshFileName, RESOURCETYPE_MODEL, 0);

	TFileName meshFileName(m_meshFileName, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_BINARY_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(meshFileName, RESOURCETYPE_BINARY_GAT, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(meshFileName, RESOURCETYPE_GAT, 0);
	}

	if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshFileName, RESOURCETYPE_MATERIAL))
		IStandard->base.pIF->pRes->PreCache(m_meshFileName, RESOURCETYPE_MATERIAL, 0);

	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
}









void _UI::TUIMeshScreenItem::CreateLightList() // FUNCTION: SHH 0x108018e0 // FUNCTION: SHH360 0x827362b0
{
	for (int i = 0, nLinks = m_dLightLinkList.Length(); i < nLinks; ++i)
	{
		TUILightScreenItem* pLight = rtti_cast<TUILightScreenItem>(GetScreen()->GetScreenItem(m_dLightLinkList[i]));
		if (pLight)
			m_dLightList.Add(pLight);
		else
			Log(TString("UIERROR: Invalid Light Link"));
	}
}

void _UI::TUIMeshScreenItem::Init() // FUNCTION: SHH 0x10801a10 // FUNCTION: SHH360 0x82736438
{
	TUIStreamingScreenItem::Init();
	CreateLightList();
	if (IsStreamed())
	{
		if (!Mem_IsInLevelHeap())
			return;
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
		TFileName meshFileName(m_meshFileName, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_BINARY_GAT))
		{
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(meshFileName, RESOURCETYPE_BINARY_GAT);
			IStandard->base.pIF->pRes->Lock(pRes, 0);
		}
		else if (IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_GAT))
		{
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(meshFileName, RESOURCETYPE_GAT);
			IStandard->base.pIF->pRes->Lock(pRes, 0);
		}
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshFileName, RESOURCETYPE_MATERIAL))
		{
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(m_meshFileName, RESOURCETYPE_MATERIAL);
			IStandard->base.pIF->pRes->Lock(pRes, 0);
		}
		IStandard->base.pIF->pRes->EndStreamGroup();
	}
	else
	{
		SetMesh(m_meshFileName);
	}
}










void _UI::TUIMeshScreenItem::FreeLevelData() // FUNCTION: SHH 0x10801d80 // FUNCTION: SHH360 0x8272e918
{
	if (m_pMesh)
	{
		if (!Mem_DataIsInGlobalHeap(m_pMesh))
		{
			delete m_pMesh;
			m_pMesh = 0;
		}
		else
		{
			m_pMesh->FreeLevelData();
		}
	}
}















void _UI::TUIMeshScreenItem::Tick(float elapsed) // FUNCTION: SHH 0x10801e50 // FUNCTION: SHH360 0x82733458
{
	TUIScreenItem::Tick(elapsed);
	if (m_pWeapon)
	{
		if (!m_pWeapon->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_BEING_INSPECTED, 0))
			UpdateMesh(elapsed);
	}
	else
	{
		UpdateMesh(elapsed);
	}
}


















void _UI::TUIMeshScreenItem::OnStreamGroupLoaded() // FUNCTION: SHH 0x10801e10 // FUNCTION: SHH360 0x82735648
{
	SetMesh(m_meshFileName);
}



void _UI::TUIMeshScreenItem::OnStreamGroupUnloaded() // FUNCTION: SHH 0x10801e30 // FUNCTION: SHH360 0x82733450
{
	ReleaseMeshAndWeapon();
}



float _UI::TUIMeshScreenItem::GetLerpPercent() const // FUNCTION: SHH 0x10801ec0 // FUNCTION: SHH360 0x82731d28
{
	float lerpPercent = 0.0f;
	for (int i = 0; i < m_dComponents.Length(); ++i)
	{
		m_dComponents[i]->AdjustLerp(lerpPercent);
	}
	return lerpPercent;
}

void _UI::TUIMeshScreenItem::Render() // FUNCTION: SHH 0x10801f30 // FUNCTION: SHH360 0x827334d0
{
	if (!IsVisible())
		return;
	if (!IsValid())
		return;
	if (!IsLoaded())
		return;
	if (m_pMesh->m_pModel.IsResourceValid())
	{
		float lerpPercent = GetLerpPercent();
		if (lerpPercent != 0.0f)
			m_pMesh->m_pModel->VisualHint_Lerp(lerpPercent, TResource<TRndMaterial>::Null);
		if (GetRenderAlpha() < 1.0f)
			m_pMesh->m_pModel->VisualHint_Tint(GetRenderAlpha(), TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
		if (m_bRenderInWorldList)
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultScreenFXListID(), 1);
		else
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultUI3DListID(), 1);
	}
}

void _UI::TUIMeshScreenItem::UpdateMesh(float elapsed) // FUNCTION: SHH 0x108020d0 // STUB: SHH360 0x82731e08
{
	if (!IsValid())
		return;

	TMatrix4 meshWorld;
	meshWorld.Identity();

	TVector renderPosition;
	GetRenderPosition(renderPosition);
	ScaleForResolution(renderPosition);

	TVector2 meshScreen;
	meshScreen.x = renderPosition.x;
	meshScreen.y = renderPosition.y;

	TVector centerOffset;

	if (m_bRenderInWorldList)
	{
		TRndDisplayManager::GetDefaultScreenFXCamera()->ProjectScreen2World(centerOffset, meshScreen, false, renderPosition.z);
		meshWorld.rl.Set(m_center);
		ApplyRotationToMatrix(meshWorld, TVector(1.0f, 0.0f, 0.0f), m_xRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 1.0f, 0.0f), m_yRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 0.0f, 1.0f), m_zRotation * 0.017453292f);
		meshWorld.rl = centerOffset - meshWorld.rl;
	}
	else
	{
		IUIManager::Instance()->GetCamera()->ProjectScreenToWorld(centerOffset, meshScreen, false, renderPosition.z);
		meshWorld.rl.Set(m_center);
		ApplyRotationToMatrix(meshWorld, TVector(1.0f, 0.0f, 0.0f), m_xRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 1.0f, 0.0f), m_yRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 0.0f, 1.0f), m_zRotation * 0.017453292f);
		meshWorld.rl = centerOffset - meshWorld.rl;
	}

	if (m_pWeapon)
	{
		TGMAnimMesh* panimmesh = rtti_cast<TGMAnimMesh>(m_pMesh);
		if (panimmesh)
			panimmesh->SetDirty();
	}

	m_pMesh->Update_Base(meshWorld, elapsed, m_scale * ((float)IStandard->base.pIF->pDynamicParams->ScreenResWidth * (1.0f / 1280.0f)), TVector::ZERO);
}

void _UI::TUIMeshScreenItem::AddLight(_UI::TUILightScreenItem* pLight) // FUNCTION: SHH 0x10802610 // FUNCTION: SHH360 0x82736608
{
	for (int i = 0, listLength = m_dLightList.Length(); i < listLength; ++i)
	{
		if (pLight == m_dLightList[i])
			return;
	}
	m_dLightList.Add(pLight);
	pLight->GetLight()->AddToRenderable(m_pMesh->m_pModel.GetPtr());
}

#ifndef _XBOX
_UI::TUIMouseCursorScreenItem::TUIMouseCursorScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x108026e0
	: TUIHeavyTextureScreenItem(pParent, pScreen)
{
}

_UI::TUIMouseCursorScreenItem::~TUIMouseCursorScreenItem() // FUNCTION: SHH 0x10802710
{
}

void _UI::TUIMouseCursorScreenItem::Init() // FUNCTION: SHH 0x10802730
{
	TUITextureScreenItem::Init();
	SetVisible(false);
}
#endif


// FUNCTION: SHH 0x10805a70 ??_GTUIMouseCursorScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805b60 ??0?$TArray@PAUTUIControllerComponent@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x8272e9e8
// FUNCTION: SHH 0x10805be0 ??1?$TArray@PAUTUIControllerComponent@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82732048
// FUNCTION: SHH 0x10805cd0 ?OnHeapSwitch@?$TArray@PAUTUIControllerComponent@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x8272ea40
// FUNCTION: SHH 0x10805d10 ?OnHeapReset@?$TArray@PAUTUIControllerComponent@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x827320c0
// FUNCTION: SHH 0x10805dd0 ?Add@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEHABQAUTUIControllerComponent@_UI@@@Z // FUNCTION: SHH360 0x82735650
// FUNCTION: SHH 0x10805f30 ?Contains@?$TArray@PAUTUIControllerComponent@_UI@@@@QBE_NABQAUTUIControllerComponent@_UI@@@Z // FUNCTION: SHH360 0x8272ea88
// FUNCTION: SHH 0x10805f90 ??0?$TArray@PAUTUITextLine@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x8272ead0
// FUNCTION: SHH 0x10806010 ??1?$TArray@PAUTUITextLine@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82732128
// FUNCTION: SHH 0x10806100 ?OnHeapSwitch@?$TArray@PAUTUITextLine@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x8272eb28
// FUNCTION: SHH 0x10806140 ?OnHeapReset@?$TArray@PAUTUITextLine@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x827321a0
// FUNCTION: SHH 0x10806200 ?Add@?$TArray@PAUTUITextLine@_UI@@@@QAEHABQAUTUITextLine@_UI@@@Z // FUNCTION: SHH360 0x82735730
// FUNCTION: SHH 0x10806360 ?Remove@?$TArray@PAUTUITextLine@_UI@@@@QAE_NH@Z // FUNCTION: SHH360 0x82733668
// FUNCTION: SHH 0x108063d0 ??0?$TArray@PAUTUILightScreenItem@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x8272eb48
// FUNCTION: SHH 0x10806450 ??1?$TArray@PAUTUILightScreenItem@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82732208
// FUNCTION: SHH 0x10806540 ?OnHeapSwitch@?$TArray@PAUTUILightScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x8272eba0
// FUNCTION: SHH 0x10806580 ?OnHeapReset@?$TArray@PAUTUILightScreenItem@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82732280
// FUNCTION: SHH 0x10806640 ?Add@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEHABQAUTUILightScreenItem@_UI@@@Z // FUNCTION: SHH360 0x82735810
// FUNCTION: SHH 0x10806b20 ?At@?$TArray@PAUTUIControllerComponent@_UI@@@@QBEABQAUTUIControllerComponent@_UI@@H@Z // FUNCTION: SHH360 0x8272ebf8
// FUNCTION: SHH 0x10806c10 ?Erase@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEXPAPAUTUIControllerComponent@_UI@@0@Z // FUNCTION: SHH360 0x827323d8
// FUNCTION: SHH 0x10806cf0 ?Expand@?$TArray@PAUTUIControllerComponent@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82733828
// FUNCTION: SHH 0x10806d90 ?MoveToNewBuffer@?$TArray@PAUTUIControllerComponent@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82732480
// FUNCTION: SHH 0x10806e40 ?Clear@?$TArray@PAUTUITextLine@_UI@@@@QAEXXZ // FUNCTION: SHH360 0x82732510
// FUNCTION: SHH 0x10806ec0 ?At@?$TArray@PAUTUITextLine@_UI@@@@QAEAAPAUTUITextLine@_UI@@H@Z // FUNCTION: SHH360 0x8272eca0
// FUNCTION: SHH 0x10806fb0 ?At@?$TArray@PAUTUITextLine@_UI@@@@QBEABQAUTUITextLine@_UI@@H@Z // FUNCTION: SHH360 0x8272ed28
// FUNCTION: SHH 0x108070a0 ?Erase@?$TArray@PAUTUITextLine@_UI@@@@QAEXPAPAUTUITextLine@_UI@@0@Z // FUNCTION: SHH360 0x82732558
// FUNCTION: SHH 0x10807180 ?Expand@?$TArray@PAUTUITextLine@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x827338d0
// FUNCTION: SHH 0x10807220 ?MoveToNewBuffer@?$TArray@PAUTUITextLine@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82732600
// FUNCTION: SHH 0x108072d0 ?At@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEAAPAUTUILightScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x8272edd0
// FUNCTION: SHH 0x108073c0 ?Expand@?$TArray@PAUTUILightScreenItem@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82733978
// FUNCTION: SHH 0x10807460 ?MoveToNewBuffer@?$TArray@PAUTUILightScreenItem@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82732690
// FUNCTION: SHH 0x10807800 ?SetAllocLength@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82732748
// FUNCTION: SHH 0x108079b0 ?Allocate@?$TArray@PAUTUIControllerComponent@_UI@@@@CAPAPAUTUIControllerComponent@_UI@@H@Z // FUNCTION: SHH360 0x8272eec8
// FUNCTION: SHH 0x10807a00 ?SetAllocLength@?$TArray@PAUTUITextLine@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82732860
// FUNCTION: SHH 0x10807bb0 ?Allocate@?$TArray@PAUTUITextLine@_UI@@@@CAPAPAUTUITextLine@_UI@@H@Z // FUNCTION: SHH360 0x8272eef8
// FUNCTION: SHH 0x10807c00 ?SetAllocLength@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82732978
// FUNCTION: SHH 0x10807db0 ?Allocate@?$TArray@PAUTUILightScreenItem@_UI@@@@CAPAPAUTUILightScreenItem@_UI@@H@Z // FUNCTION: SHH360 0x8272ef28
// FUNCTION: SHH 0x10807e00 ?Erase@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEXPAPAUTUILightScreenItem@_UI@@0@Z // FUNCTION: SHH360 0x8272f890

template TArray<_UI::TUIControllerComponent*>::TArray();
template TArray<_UI::TUIControllerComponent*>::~TArray();
template void TArray<_UI::TUIControllerComponent*>::OnHeapSwitch();
template void TArray<_UI::TUIControllerComponent*>::OnHeapReset();
template int TArray<_UI::TUIControllerComponent*>::Add(_UI::TUIControllerComponent* const&);
template bool TArray<_UI::TUIControllerComponent*>::Contains(_UI::TUIControllerComponent* const&)const ;
template TArray<_UI::TUITextLine*>::TArray();
template TArray<_UI::TUITextLine*>::~TArray();
template void TArray<_UI::TUITextLine*>::OnHeapSwitch();
template void TArray<_UI::TUITextLine*>::OnHeapReset();
template int TArray<_UI::TUITextLine*>::Add(_UI::TUITextLine* const&);
template bool TArray<_UI::TUITextLine*>::Remove(int);
template TArray<_UI::TUILightScreenItem*>::TArray();
template TArray<_UI::TUILightScreenItem*>::~TArray();
template void TArray<_UI::TUILightScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUILightScreenItem*>::OnHeapReset();
template int TArray<_UI::TUILightScreenItem*>::Add(_UI::TUILightScreenItem* const&);
template _UI::TUIControllerComponent* const& TArray<_UI::TUIControllerComponent*>::At(int)const ;
template void TArray<_UI::TUIControllerComponent*>::Erase(_UI::TUIControllerComponent**, _UI::TUIControllerComponent**);
template void TArray<_UI::TUIControllerComponent*>::Expand(int);
template void TArray<_UI::TUIControllerComponent*>::MoveToNewBuffer();
template void TArray<_UI::TUITextLine*>::Clear();
template _UI::TUITextLine*& TArray<_UI::TUITextLine*>::At(int);
template _UI::TUITextLine* const& TArray<_UI::TUITextLine*>::At(int)const ;
template void TArray<_UI::TUITextLine*>::Erase(_UI::TUITextLine**, _UI::TUITextLine**);
template void TArray<_UI::TUITextLine*>::Expand(int);
template void TArray<_UI::TUITextLine*>::MoveToNewBuffer();
template _UI::TUILightScreenItem*& TArray<_UI::TUILightScreenItem*>::At(int);
template void TArray<_UI::TUILightScreenItem*>::Expand(int);
template void TArray<_UI::TUILightScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUIControllerComponent*>::SetAllocLength(int);
template _UI::TUIControllerComponent** TArray<_UI::TUIControllerComponent*>::Allocate(int);
template void TArray<_UI::TUITextLine*>::SetAllocLength(int);
template _UI::TUITextLine** TArray<_UI::TUITextLine*>::Allocate(int);
template void TArray<_UI::TUILightScreenItem*>::SetAllocLength(int);
template _UI::TUILightScreenItem** TArray<_UI::TUILightScreenItem*>::Allocate(int);
template void TArray<_UI::TUILightScreenItem*>::Erase(_UI::TUILightScreenItem**, _UI::TUILightScreenItem**);
// FUNCTION: SHH 0x10806a60 ??_E?$TArray@PAUTUIControllerComponent@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827322e8
// FUNCTION: SHH 0x10806aa0 ??_G?$TArray@PAUTUITextLine@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82732338
// FUNCTION: SHH 0x10806ae0 ??_G?$TArray@PAUTUILightScreenItem@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82732388

// FUNCTION: SHH 0x108048c0 ??_ETUIScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x827358f0
// FUNCTION: SHH 0x10804a40 ??_GTUITextScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82735ad8
// FUNCTION: SHH 0x10804d30 ??_GTUINonLocalizedTextScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82735b28
// FUNCTION: SHH 0x10804f10 ??_ETUIWordWrappedTextScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82735b90
// FUNCTION: SHH 0x10805070 ??_ETUIStreamingScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82736080
// FUNCTION: SHH 0x10805210 ??_GTUITextureScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x827360d0

// FUNCTION: SHH 0x108067a0 ??$ClearAndDelete@U?$TArray@PAUTUITextLine@_UI@@@@@@YAXAAU?$TArray@PAUTUITextLine@_UI@@@@@Z // FUNCTION: SHH360 0x827336f0
template void ClearAndDelete<TArray<_UI::TUITextLine*> >(TArray<_UI::TUITextLine*>&);
// FUNCTION: SHH 0x10806840 ??$rtti_cast@UTUIControllerStreamGroup@_UI@@@@YAPAUTUIControllerStreamGroup@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8272f5e0
template _UI::TUIControllerStreamGroup* rtti_cast<_UI::TUIControllerStreamGroup>(TRTTI*);
// FUNCTION: SHH 0x108069f0 ??$rtti_cast@UTUILightScreenItem@_UI@@@@YAPAUTUILightScreenItem@_UI@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8272f650
template _UI::TUILightScreenItem* rtti_cast<_UI::TUILightScreenItem>(TRTTI*);

// FUNCTION: SHH 0x10804a80 ??1TUITextScreenItem@_UI@@UAE@XZ // FUNCTION: SHH360 0x82733e10

// FUNCTION: SHH 0x108055b0 ??_ETUIHeavyTextureScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82736158

// FUNCTION: SHH 0x10805710 ??_GTUILightScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x827361e0
// FUNCTION: SHH 0x10805900 ??_ETUIMeshScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82736230
// FUNCTION: SHH 0x10805ab0 ??C?$TResource@UTRndTexture@@@@QBEPBUTRndTexture@@XZ // FUNCTION: SHH360 0x8272f540
template const TRndTexture* TResource<TRndTexture>::operator->() const;

#ifndef _XBOX
void _UI::TUIScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107fb440
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	bounds.x = renderPosition.x;
	bounds.y = renderPosition.y;
	bounds.width = 0.0f;
	bounds.height = 0.0f;
}
#endif

// Compiler-generated in this object:
// FUNCTION: SHH 0x10804b60 ??1TFontRenderParams@@QAE@XZ // FUNCTION: SHH360 0x8272dc80
// FUNCTION: SHH 0x10804bd0 ??_ETTextModified@localization@@UAEPAXI@Z // FUNCTION: SHH360 0x8272f0b8
// FUNCTION: SHH 0x108068b0 ??$XML_EnumAttr@I@TXMLPropertyFormatter@@QAE_NPBDAAIPBQBD@Z // FUNCTION: SHH360 0x82736808
#include "XMLDataLoader.hpp"
template bool TXMLPropertyFormatter::XML_EnumAttr<unsigned int>(char const*, unsigned int&, char const* const*);
// FUNCTION: SHH 0x10807510 ??$XML_EnumAttr@I@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z // FUNCTION: SHH360 0x8272f6d8
template bool TXMLPropertyTextStreamReader::XML_EnumAttr<unsigned int>(TXMLPropertyFormatter&, char const*, unsigned int&, char const* const*);
// FUNCTION: SHH 0x108076a0 ??$XML_EnumAttr@I@TXMLPropertyTextStreamWriter@@QAE_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z // FUNCTION: SHH360 0x82736720
template bool TXMLPropertyTextStreamWriter::XML_EnumAttr<unsigned int>(TXMLPropertyFormatter&, char const*, unsigned int&, char const* const*);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8272d660 ?UnicodeString@TText@localization@@QBAPBGXZ
// FUNCTION: SHH360 0x8272d680 ?GetDefaultScreenFXCamera@TRndDisplayManager@@SAPAUTRndCamera@@XZ
// FUNCTION: SHH360 0x8272d690 ?GetDefaultScreenFXListID@TRndScene@@SAGXZ
// FUNCTION: SHH360 0x8272e0b0 ??0TUITextureVertex@_UI@@QAA@XZ
// FUNCTION: SHH360 0x8272e9a8 ?GetPtr@?$TResource@UTRndTexture@@@@QBAPBUTRndTexture@@XZ
// FUNCTION: SHH360 0x8272ea60 ?Length@?$TArray@PAUTUIControllerComponent@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x8272ea68 ?Begin@?$TArray@PAUTUIControllerComponent@_UI@@@@QAAPAPAUTUIControllerComponent@_UI@@XZ
// FUNCTION: SHH360 0x8272ea70 ?End@?$TArray@PAUTUIControllerComponent@_UI@@@@QAAPAPAUTUIControllerComponent@_UI@@XZ
// FUNCTION: SHH360 0x8272ebc0 ?Length@?$TArray@PAUTUILightScreenItem@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x8272ebc8 ?IsPtrType@?$type_utils@PAUTUIControllerComponent@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x8272ebd0 ?IsInGlobalHeap@?$type_utils@PAUTUIControllerComponent@_UI@@@@SA_NPBUTUIControllerComponent@_UI@@@Z
// FUNCTION: SHH360 0x8272ebd8 ?IsPtrType@?$type_utils@PAUTUITextLine@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x8272ebe0 ?IsInGlobalHeap@?$type_utils@PAUTUITextLine@_UI@@@@SA_NPBUTUITextLine@_UI@@@Z
// FUNCTION: SHH360 0x8272ebe8 ?IsPtrType@?$type_utils@PAUTUILightScreenItem@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x8272ebf0 ?IsInGlobalHeap@?$type_utils@PAUTUILightScreenItem@_UI@@@@SA_NPBUTUILightScreenItem@_UI@@@Z
// FUNCTION: SHH360 0x8272ec80 ?Begin@?$TArray@PAUTUITextLine@_UI@@@@QAAPAPAUTUITextLine@_UI@@XZ
// FUNCTION: SHH360 0x8272ec88 ?End@?$TArray@PAUTUITextLine@_UI@@@@QAAPAPAUTUITextLine@_UI@@XZ
// FUNCTION: SHH360 0x8272edb0 ?Begin@?$TArray@PAUTUILightScreenItem@_UI@@@@QAAPAPAUTUILightScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x8272edb8 ?End@?$TArray@PAUTUILightScreenItem@_UI@@@@QAAPAPAUTUILightScreenItem@_UI@@XZ
// FUNCTION: SHH360 0x8272ee58 ??$XML_EnumAttr@I@TXMLPropertyBinaryStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z
// FUNCTION: SHH360 0x8272ee90 ??$XML_EnumAttr@I@TXMLPropertyBinaryStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z
// FUNCTION: SHH360 0x8272eef0 ??$DestroyOpt@PAPAUTUIControllerComponent@_UI@@@detail@opt@@YAXPAPAUTUIControllerComponent@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272ef20 ??$DestroyOpt@PAPAUTUITextLine@_UI@@@detail@opt@@YAXPAPAUTUITextLine@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272ef50 ??$DestroyOpt@PAPAUTUILightScreenItem@_UI@@@detail@opt@@YAXPAPAUTUILightScreenItem@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272ef58 ??$_Find@PAPAUTUIControllerComponent@_UI@@PAU12@@std@@YAPAPAUTUIControllerComponent@_UI@@PAPAU12@0ABQAU12@@Z
// FUNCTION: SHH360 0x8272ef80 ??$_Checked_assign_from_base@PAPAUTUIControllerComponent@_UI@@@std@@YAXAAPAPAUTUIControllerComponent@_UI@@ABQAPAU12@@Z
// FUNCTION: SHH360 0x8272ef90 ??$UninitializedCopyOpt@PAPAUTUIControllerComponent@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUIControllerComponent@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272efb8 ??$UninitializedCopyOpt@PAPAUTUITextLine@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUITextLine@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272efe0 ??$UninitializedCopyOpt@PAPAUTUILightScreenItem@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTUILightScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272f008 ??$_Checked_base@PAPAUTUIControllerComponent@_UI@@@std@@YAPAPAUTUIControllerComponent@_UI@@AAPAPAU12@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x8272f010 ??$MoveOpt@PAUTUIControllerComponent@_UI@@@detail@opt@@YAXPAPAUTUIControllerComponent@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272f030 ??$MoveOpt@PAUTUITextLine@_UI@@@detail@opt@@YAXPAPAUTUITextLine@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272f050 ??$MoveOpt@PAUTUILightScreenItem@_UI@@@detail@opt@@YAXPAPAUTUILightScreenItem@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8272f070 ??0TTextModified@localization@@QAA@XZ
// FUNCTION: SHH360 0x8272f4e8 ??0TUISimpleRenderParameters@_UI@@QAA@XZ
// FUNCTION: SHH360 0x8272f5c0 ??A?$TArray@PAUTUIControllerComponent@_UI@@@@QBAABQAUTUIControllerComponent@_UI@@H@Z
// FUNCTION: SHH360 0x8272f5c8 ??A?$TArray@PAUTUITextLine@_UI@@@@QAAAAPAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH360 0x8272f5d0 ??A?$TArray@PAUTUITextLine@_UI@@@@QBAABQAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH360 0x8272f5d8 ??A?$TArray@PAUTUILightScreenItem@_UI@@@@QAAAAPAUTUILightScreenItem@_UI@@H@Z
// FUNCTION: SHH360 0x8272f6c0 ??$Destroy@PAPAUTUIControllerComponent@_UI@@@opt@@YAXPAPAUTUIControllerComponent@_UI@@0@Z
// FUNCTION: SHH360 0x8272f6c8 ??$Destroy@PAPAUTUITextLine@_UI@@@opt@@YAXPAPAUTUITextLine@_UI@@0@Z
// FUNCTION: SHH360 0x8272f6d0 ??$Destroy@PAPAUTUILightScreenItem@_UI@@@opt@@YAXPAPAUTUILightScreenItem@_UI@@0@Z
// FUNCTION: SHH360 0x8272f7d0 ??$UninitializedCopy@PAPAUTUIControllerComponent@_UI@@PAPAU12@@opt@@YAXPAPAUTUIControllerComponent@_UI@@00@Z
// FUNCTION: SHH360 0x8272f7f8 ??$UninitializedCopy@PAPAUTUITextLine@_UI@@PAPAU12@@opt@@YAXPAPAUTUITextLine@_UI@@00@Z
// FUNCTION: SHH360 0x8272f820 ??$UninitializedCopy@PAPAUTUILightScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUILightScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x8272f848 ??$_Checked_base@PAPAUTUIControllerComponent@_UI@@@std@@YAPAPAUTUIControllerComponent@_UI@@AAPAPAU12@@Z
// FUNCTION: SHH360 0x8272f850 ??$Move@PAPAUTUIControllerComponent@_UI@@PAPAU12@@opt@@YAXPAPAUTUIControllerComponent@_UI@@00@Z
// FUNCTION: SHH360 0x8272f870 ??$Move@PAPAUTUITextLine@_UI@@PAPAU12@@opt@@YAXPAPAUTUITextLine@_UI@@00@Z
// FUNCTION: SHH360 0x8272f938 ??$Move@PAPAUTUILightScreenItem@_UI@@PAPAU12@@opt@@YAXPAPAUTUILightScreenItem@_UI@@00@Z
// FUNCTION: SHH360 0x82732720 ??$find@PAPAUTUIControllerComponent@_UI@@PAU12@@std@@YAPAPAUTUIControllerComponent@_UI@@PAPAU12@0ABQAU12@@Z
// FUNCTION: SHH360 0x82733660 ?Erase@?$TArray@PAUTUIControllerComponent@_UI@@@@QAAXPAPAUTUIControllerComponent@_UI@@@Z
// FUNCTION: SHH360 0x82734060 ??1TUINonLocalizedTextScreenItem@_UI@@UAA@XZ
// FUNCTION: SHH360 0x82734a40 ??1TUIHeavyTextureScreenItem@_UI@@UAA@XZ

// FUNCTION: SHH360 0x8272d480 static ValidateName
