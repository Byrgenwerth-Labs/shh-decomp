#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include "InstanceManager.h"
#endif
#include "SHV_ITip.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "GO.h"
#include "../../SrcCore/GCore/TFontManager.h"
#include "../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include <limits.h>
namespace _UI { struct TTipIcon; }
namespace _UI { struct TImbeddedTipIcon; }
#include "CommandManager.h"
#include "SHV_ControllerRemap.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/MouseCursor.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
// GLOBAL: SHH 0x118f89e4
static const char* TIP_COMMANDS[] =
{
	"COMMAND_INVALID", "COMMAND_FORWARD", "COMMAND_BACKWARD", "COMMAND_LEFT", "COMMAND_RIGHT",
	"COMMAND_PUNCH", "COMMAND_KICK", "COMMAND_JUMP", "COMMAND_STALK", "COMMAND_BLOCK",
	"COMMAND_USE", "COMMAND_RELOAD", "COMMAND_INVENTORY", 0
};













INSTANCE_IMPLEMENT(ITip, IEntity) // FUNCTION: SHH 0x10d6afb0 // FUNCTION: SHH 0x10d6afc0 // FUNCTION: SHH 0x10d6afd0 // FUNCTION: SHH 0x10d6afe0 // FUNCTION: SHH 0x10d6aff0 // FUNCTION: SHH360 0x82aa9da8 // FUNCTION: SHH360 0x82aa9db8 // FUNCTION: SHH360 0x82aa9dc8 // FUNCTION: SHH360 0x82aa9dd0 // FUNCTION: SHH360 0x82aa9de0





ITip::ITip() // FUNCTION: SHH 0x10d6b030 // FUNCTION: SHH360 0x82aa9e10
	: m_time(10.0f), m_bFreezesGame(false), m_bDisabledDuringCinematics(true), m_cancelCommand(0)
{
}

const char* ITip::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10d6b0c0
{
	return "tip";
}

void ITip::Prop_Serialize() // FUNCTION: SHH 0x10d6b0d0 // FUNCTION: SHH360 0x82aa9ee8
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddIDStr("Tip text", m_text, 0)->SetHelpText("The IDS tag from the string table");
	GetClassScriptDef()->Prop_AddFlt("Time to show tip", m_time, 0, 0.0f, 20.0f)->SetHelpText("This is for time-duration tips.  If this field is zero, the tip will display until this class is Untriggered.");
	GetClassScriptDef()->Prop_AddBool("Freezes Game", m_bFreezesGame, 0)->SetHelpText("Does this Tip freeze the game while it is displaying");
	GetClassScriptDef()->Prop_AddBool("Disabled During Cinematics", m_bDisabledDuringCinematics, 0)->SetHelpText("Should this tip render during cinematics");
	GetClassScriptDef()->Prop_AddDrp("Cancel Command", reinterpret_cast<unsigned int&>(m_cancelCommand), 0, TIP_COMMANDS, sizeof(TIP_COMMANDS) / sizeof(TIP_COMMANDS[0]) - 1)->SetHelpText("The command that can dismiss the ITip");
}

bool ITip::Init() // FUNCTION: SHH 0x10d6b200 // FUNCTION: SHH360 0x82aa9ff8
{
	if (!Parent::Init())
		return false;

	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(reinterpret_cast<TCommandId*>(&m_cancelCommand), TIP_COMMANDS[m_cancelCommand]))
		m_cancelCommand = -1;

	return true;
}

void ITip::Trigger() // FUNCTION: SHH 0x10d6b260 // FUNCTION: SHH360 0x82aaa080
{
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(m_text, TIDStringLiteral("White"), m_time, 1, 3, false);
}


void ITip::UnTrigger() // FUNCTION: SHH 0x10d6b320 // FUNCTION: SHH360 0x82aaa120
{
	((_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(m_text);
}




_UI::TTipIconSerializer::TTipIconSerializer() // FUNCTION: SHH 0x10d6b360 // Open. Original-path byte verification is pending. // FUNCTION: SHH360 0x82aaa170
{

}

_UI::TTipIcon* _UI::TTipIconSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d6b370 // Open. Original-path allocator and exception-handler relocation verification is pending. // FUNCTION: SHH360 0x82aad358
{
	if (StrICmp(name, TTipIcon::XML_GetName()) == 0) { TTipIcon* pIcon = new TTipIcon; pIcon->XML_Serialize(f); return pIcon; }

	return 0;
}





_UI::TTipIcon::TTipIcon() // FUNCTION: SHH 0x10d6b410 // FUNCTION: SHH360 0x82aaad18
	: m_numberOfSpaces(0), m_xOffset(0), m_yOffset(0)
{
}

_UI::TTipIcon::~TTipIcon() // FUNCTION: SHH 0x10d6b470 // FUNCTION: SHH360 0x82aaad80
{
	if (m_pIconTexture.IsPtrValid())
		IStandard->base.pIF->Res()->Unlock(m_pIconTexture.m_pResBase, false, false);

	m_pIconTexture = TResource<TRndTexture>();
}

void _UI::TTipIcon::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6b530 // FUNCTION: SHH360 0x82aace50
{
	f.XML_Attr("IconFileName", m_IconFileName);
	f.XML_Attr("IconXOFfset", m_xOffset);
	f.XML_Attr("IconYOffset", m_yOffset);
	f.XML_Attr("NumberOfSpaces", m_numberOfSpaces);
}

void _UI::TTipIcon::Init() // FUNCTION: SHH 0x10d6b590 // FUNCTION: SHH360 0x82aab068
{
	IStandard->base.pIF->pRes->GetResource(m_pIconTexture, m_IconFileName, RESOURCETYPE_TEXTURE);
	IStandard->base.pIF->Res()->Lock(m_pIconTexture.m_pResBase, 0);
}

void _UI::TTipIcon::PreCache() // FUNCTION: SHH 0x10d6b650 // FUNCTION: SHH360 0x82aaa178
{
	IStandard->base.pIF->pRes->PreCache(m_IconFileName, RESOURCETYPE_TEXTURE, 0);
}




_UI::TUITipScreenItem::TUITipScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10d6b6c0 // FUNCTION: SHH360 0x82aac150
	: TUIWordWrappedTextScreenItem(pParent, pScreen)
{
}

_UI::TUITipScreenItem::~TUITipScreenItem() // FUNCTION: SHH 0x10d6b740 // FUNCTION: SHH360 0x82aac7e0
{
	ClearImbeddedIcons();
	ClearAndDelete(m_dTipIcons);
}

void _UI::TUITipScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6b7e0 // FUNCTION: SHH360 0x82aad600
{
	TUIWordWrappedTextScreenItem::XML_Serialize(f);
	f.XML_ElementInstanceList(TTipIconSerializer(), m_dTipIcons, INT_MAX);
}

void _UI::TUITipScreenItem::Init() // FUNCTION: SHH 0x10d6b830 // FUNCTION: SHH360 0x82aab0f0
{
	for (int i = 0; i < m_dTipIcons.Length(); ++i)
	{
		m_dTipIcons[i]->Init();
	}

	TUIWordWrappedTextScreenItem::Init();
}

void _UI::TUITipScreenItem::PreCache() // FUNCTION: SHH 0x10d6b890 // FUNCTION: SHH360 0x82aab218
{
	for (int i = 0; i < m_dTipIcons.Length(); ++i)
	{
		m_dTipIcons[i]->PreCache();
	}

	TUIScreenItem::PreCache();
}

void _UI::TUITipScreenItem::Reset() // FUNCTION: SHH 0x10d6b8f0 // FUNCTION: SHH360 0x82aaa1c8
{
	SetText(GetTextTag());
}

void _UI::TUITipScreenItem::SetText(TIDString textTag) // FUNCTION: SHH 0x10d6b970 // FUNCTION: SHH360 0x82aac838
{
	ClearImbeddedIcons();
	TUIWordWrappedTextScreenItem::SetText(textTag);
}

void _UI::TUITipScreenItem::CreateImbeddedTipIcon(_UI::TTipIcon* pTipIcon, int lineWidth, int currentLine) // FUNCTION: SHH 0x10d6b9e0 // FUNCTION: SHH360 0x82aacbb8
{
	int xCord = lineWidth + pTipIcon->m_xOffset;
	int yCord = pTipIcon->m_yOffset;
	TImbeddedTipIcon* pIcon = new TImbeddedTipIcon(xCord, yCord, currentLine, pTipIcon->m_pIconTexture);
	m_dImbeddedIcons.Add(pIcon);
}

void _UI::TUITipScreenItem::FreeLevelData() // FUNCTION: SHH 0x10d6ba90 // FUNCTION: SHH360 0x82aac890
{
	TUIWordWrappedTextScreenItem::FreeLevelData();

	for (int i = m_dImbeddedIcons.Length() - 1; i >= 0; --i)
	{
		TImbeddedTipIcon* pIcon = m_dImbeddedIcons[i];
		if (pIcon && !Mem_DataIsInGlobalHeap(pIcon))
		{
			delete pIcon;
			m_dImbeddedIcons.Remove(i);
		}
	}
}

bool _UI::TUITipScreenItem::OnCharacterEvent(unsigned short* pText, unsigned short pCharacter, int& currentIndex, int& lineWidth, int& lastSpaceIndex, int& totalStringLength, int& currentLine, int& lineStartIndex, bool& bSpaceFound) // FUNCTION: SHH 0x10d6bb30 // FUNCTION: SHH360 0x82aacc50
{
	if (pCharacter != '<')
		return TUIWordWrappedTextScreenItem::OnCharacterEvent(pText, pCharacter, currentIndex, lineWidth, lastSpaceIndex, totalStringLength, currentLine, lineStartIndex, bSpaceFound);

	TFont* pFont = TGO::GetFontManager()->GetFontByName(GetFontName());
	int internalIndex = currentIndex + 1;
	int commandIndex = 0;
	int spaceWidth = (int)pFont->GetSpaceWidth();
	unsigned short command[128];
	while (unsigned short pNextChar = pText[internalIndex])
	{
		command[commandIndex] = pNextChar;
		++commandIndex;
		++internalIndex;
		if (pNextChar == '>')
			break;
	}
	command[commandIndex - 1] = 0;

	TTipIcon* pTipIcon = GetCorrectTipIcon(command);
	if (pTipIcon)
	{
		CreateImbeddedTipIcon(pTipIcon, lineWidth, currentLine);
		int numberOfSpaces = pTipIcon->m_numberOfSpaces;
		for (int i = 0; i < numberOfSpaces; ++i)
		{
			pText[currentIndex] = ' ';
			++currentIndex;
			lineWidth += spaceWidth;
		}
		unsigned short* pRestOfString = &pText[internalIndex];
		MemCpy(&pText[currentIndex], pRestOfString, (totalStringLength - internalIndex) * sizeof(unsigned short));
		return true;
	}

	return TUIWordWrappedTextScreenItem::OnCharacterEvent(pText, pCharacter, currentIndex, lineWidth, lastSpaceIndex, totalStringLength, currentLine, lineStartIndex, bSpaceFound);
}

void _UI::TUITipScreenItem::Render() // FUNCTION: SHH 0x10d6bdc0 // FUNCTION: SHH360 0x82aac348
{
	if (IsVisible())
	{
		if (m_dImbeddedIcons.Length() != 0)
			Reset();

		TUIWordWrappedTextScreenItem::Render();
		RenderTipIcons();
	}
}


void _UI::TUITipScreenItem::RenderTipIcons() // FUNCTION: SHH 0x10d6be10 // FUNCTION: SHH360 0x82aab300
{
	unsigned int renderFlags = 12;
	TVector basePos;
	GetRenderPosition(basePos);
	for (int i = 0; i < m_dImbeddedIcons.Length(); ++i)
	{
		TResource<TRndTexture> tex = m_dImbeddedIcons[i]->pTexture;
		TVector pos((float)m_dImbeddedIcons[i]->xCoordinate, (float)m_dImbeddedIcons[i]->yCoordinate, 0.0f);
		switch (GetHorizontalJustification())
		{
		case 0:
			break;
		case 2:
#ifdef _XBOX
			pos.x -= (float)GetLineWidth(m_dImbeddedIcons[i]->lineNumber) / 2.0f;
#else
			pos.x -= (float)GetLineWidth(m_dImbeddedIcons[i]->lineNumber) / 2.0;
#endif
			break;
		case 1:
			pos.x -= GetLineWidth(m_dImbeddedIcons[i]->lineNumber);
			break;
		case 3:
#ifdef _XBOX
			pos.x -= (float)GetWidth() / 2.0f;
#else
			pos.x -= (float)GetWidth() / 2.0;
#endif
			break;
		}
#ifdef _XBOX
		switch (GetVerticalJustification())
		{
		case 0:
			pos.y += GetLineSpacing() * (GetHeightScale() * m_dImbeddedIcons[i]->lineNumber);
			break;
		case 2:
			pos.y -= GetLineSpacing() * (GetHeightScale() * (GetNumberLines() / 2.0f - m_dImbeddedIcons[i]->lineNumber));
			break;
		case 1:
			pos.y -= GetLineSpacing() * (GetHeightScale() * (GetNumberLines() - m_dImbeddedIcons[i]->lineNumber));
			break;
		}
#else
		switch (GetVerticalJustification())
		{
		case 0:
			pos.y += (GetLineSpacing() * GetHeightScale()) * m_dImbeddedIcons[i]->lineNumber;
			break;
		case 2:
			pos.y -= (GetLineSpacing() * GetHeightScale()) * (GetNumberLines() / 2.0 - m_dImbeddedIcons[i]->lineNumber);
			break;
		case 1:
			pos.y -= (GetLineSpacing() * GetHeightScale()) * (GetNumberLines() - m_dImbeddedIcons[i]->lineNumber);
			break;
		}
#endif
		pos += basePos;
		TUISimpleRenderParameters params;
		params.Create(tex, renderFlags, 1, pos, (float)tex->CreationWidth(), (float)tex->CreationHeight(), GetRenderAlpha(), RenderPost3D());
		GetScreen()->GetScreenList()->GetManager()->RenderTexture(params);
	}
}

bool GetExtraIconFileNames(const TString& commandString, TString& fileName) // FUNCTION: SHH 0x10d6c400 // FUNCTION: SHH360 0x82aaa220
{
	if (commandString == "COMMAND_LEFT_STICK_LEFTRIGHT")
	{
		if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetUIPlatform() == 2)
			fileName = "shv_buttonps3stickl_leftright";
		else
			fileName = "shv_buttonstickx360_l_leftright";
		return true;
	}
	else if (commandString == "COMMAND_LEFT_STICK_UPDOWN")
	{
		if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetUIPlatform() == 2)
			fileName = "shv_buttonps3stickl_updown";
		else
			fileName = "shv_buttonstickx360_l_updown";
		return true;
	}
	return false;
}

_UI::TTipIcon* _UI::TUITipScreenItem::GetCorrectTipIcon(unsigned short* pCommand) const // FUNCTION: SHH 0x10d6c4a0 // FUNCTION: SHH360 0x82aab848
{
	TString cmdStr(pCommand);
	int eCommand = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetCommandFromString(cmdStr);
#ifdef _XBOX
	const char* pIconName = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand(eCommand, false);
#else
	const char* pIconName = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand((unsigned char)eCommand, false);
#endif
	if (!pIconName)
	{
		TString extraName;
		if (!GetExtraIconFileNames(cmdStr, extraName))
			return 0;
		pIconName = *extraName;
	}
#ifndef _XBOX
	if (!(unsigned char)IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		if (pIconName)
			pIconName = "shv_buttonactionpc";
	}
#endif
	for (int i = 0; i < m_dTipIcons.Length(); ++i)
	{
		if (!StrICmp(pIconName, *m_dTipIcons[i]->m_IconFileName))
			return m_dTipIcons[i];
	}
	return 0;
}




_UI::TUIControllerButtonIconChanger::TUIControllerButtonIconChanger(TUIController* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10d6c650 // FUNCTION: SHH360 0x82aaa308
	: TUIController(pParent, pScreen)
{
}

_UI::TUIControllerButtonIconChanger::~TUIControllerButtonIconChanger() // FUNCTION: SHH 0x10d6c6c0 // FUNCTION: SHH360 0x82aaa388
{
}


void _UI::TUIControllerButtonIconChanger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6c730 // FUNCTION: SHH360 0x82aaced8
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("Command", m_commandString);
	f.XML_Attr("TargetScreenItem", m_targetScreenItem);
}

void _UI::TUIControllerButtonIconChanger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x10d6c780 // FUNCTION: SHH360 0x82aab9c0
{
	Parent::Trigger(pCaller);

	int command = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetCommandFromString(m_commandString);
#ifdef _XBOX
	const char* iconFileName = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand(command, false);
#else
	const char* iconFileName = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand((unsigned char)command, false);
#endif
#ifndef _XBOX
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		iconFileName = "shv_buttonactionpc";
#endif
	if (!iconFileName)
		return;

	TUITextureScreenItem* pScreenItem = rtti_cast<TUITextureScreenItem>(GetScreen()->GetScreenList()->GetScreenItem(m_targetScreenItem));

	if (pScreenItem)
		pScreenItem->SetTexture(iconFileName);
}









// FUNCTION: SHH 0x10d6db70 ??$ClearAndDelete@U?$TArray@PAUTImbeddedTipIcon@_UI@@@@@@YAXAAU?$TArray@PAUTImbeddedTipIcon@_UI@@@@@Z // FUNCTION: SHH360 0x82aac408
template void ClearAndDelete<TArray<_UI::TImbeddedTipIcon*> >(TArray<_UI::TImbeddedTipIcon*>&);
// FUNCTION: SHH 0x10d6dc10 ??$ClearAndDelete@U?$TArray@PAUTTipIcon@_UI@@@@@@YAXAAU?$TArray@PAUTTipIcon@_UI@@@@@Z // FUNCTION: SHH360 0x82aac540
template void ClearAndDelete<TArray<_UI::TTipIcon*> >(TArray<_UI::TTipIcon*>&);

// FUNCTION: SHH 0x10d6d320 ??_GTUITipScreenItem@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82aacb48
// FUNCTION: SHH 0x10d6d480 ??_GTUIControllerButtonIconChanger@_UI@@UAEPAXI@Z // FUNCTION: SHH360 0x82aaae10

// FUNCTION: SHH 0x10d6d040 ?GetTypeInfo@ITip@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82aaaa60
// FUNCTION: SHH 0x10d6d070 ?IsTypeOf@ITip@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82aaaa98
// FUNCTION: SHH 0x10d6d100 ?GetParentTypeInfo@ITip@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82aaab28
// FUNCTION: SHH 0x10d6d130 ?GetTypeName@ITip@@UAEPBDXZ // FUNCTION: SHH360 0x82aa9e88
// FUNCTION: SHH 0x10d6d150 ?IsEditorType@ITip@@UBE_NXZ // FUNCTION: SHH360 0x82aa9e98
// FUNCTION: SHH 0x10d6d160 ??_GITip@@UAEPAXI@Z // FUNCTION: SHH360 0x82aaacb8
// FUNCTION: SHH 0x10d6f180 ?CreateInstance@?$TScriptDefTemplate@UITip@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aaa420
// FUNCTION: SHH 0x10d6f300 ?GetTypeInfo@?$TScriptDefTemplate@UITip@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82aaae80
// FUNCTION: SHH 0x10d6f330 ?CreateDefaultInstance@?$TScriptDefTemplate@UITip@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82aaa4f8
// FUNCTION: SHH 0x10d6f4d0 ??_E?$TScriptDefTemplate@UITip@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aaa5f0

// FUNCTION: SHH 0x10d6d4c0 ??0?$TArray@PAUTTipIcon@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x82aaa640
// FUNCTION: SHH 0x10d6d540 ??1?$TArray@PAUTTipIcon@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82aaba68
// FUNCTION: SHH 0x10d6d630 ?OnHeapSwitch@?$TArray@PAUTTipIcon@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82aaa698
// FUNCTION: SHH 0x10d6d670 ?OnHeapReset@?$TArray@PAUTTipIcon@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82aabae0
// FUNCTION: SHH 0x10d6d730 ??0?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAE@XZ // FUNCTION: SHH360 0x82aaa6c0
// FUNCTION: SHH 0x10d6d7b0 ??1?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAE@XZ // FUNCTION: SHH360 0x82aabb48
// FUNCTION: SHH 0x10d6d8a0 ?OnHeapSwitch@?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82aaa718
// FUNCTION: SHH 0x10d6d8e0 ?OnHeapReset@?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEXXZ // FUNCTION: SHH360 0x82aabbc0
// FUNCTION: SHH 0x10d6d9a0 ?Add@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEHABQAUTImbeddedTipIcon@_UI@@@Z // FUNCTION: SHH360 0x82aac988
// FUNCTION: SHH 0x10d6db00 ?Remove@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAE_NH@Z // FUNCTION: SHH360 0x82aac3a8
// FUNCTION: SHH 0x10d6ded0 ?Clear@?$TArray@PAUTTipIcon@_UI@@@@QAEXXZ // FUNCTION: SHH360 0x82aabcc8
// FUNCTION: SHH 0x10d6df50 ?At@?$TArray@PAUTTipIcon@_UI@@@@QAEAAPAUTTipIcon@_UI@@H@Z // FUNCTION: SHH360 0x82aaa770
// FUNCTION: SHH 0x10d6e040 ?At@?$TArray@PAUTTipIcon@_UI@@@@QBEABQAUTTipIcon@_UI@@H@Z // FUNCTION: SHH360 0x82aaa7f8
// FUNCTION: SHH 0x10d6e130 ?Clear@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXXZ // FUNCTION: SHH360 0x82aabd10
// FUNCTION: SHH 0x10d6e1b0 ?At@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEAAPAUTImbeddedTipIcon@_UI@@H@Z // FUNCTION: SHH360 0x82aaa8a0
// FUNCTION: SHH 0x10d6e2a0 ?Erase@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXPAPAUTImbeddedTipIcon@_UI@@0@Z // FUNCTION: SHH360 0x82aabd58
// FUNCTION: SHH 0x10d6e380 ?Expand@?$TArray@PAUTImbeddedTipIcon@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82aac688
// FUNCTION: SHH 0x10d6e420 ?MoveToNewBuffer@?$TArray@PAUTImbeddedTipIcon@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82aabe00
// FUNCTION: SHH 0x10d6e9f0 ?Add@?$TArray@PAUTTipIcon@_UI@@@@QAEHABQAUTTipIcon@_UI@@@Z // FUNCTION: SHH360 0x82aaca68
// FUNCTION: SHH 0x10d6eb50 ?SetAllocLength@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82aabe90
// FUNCTION: SHH 0x10d6ed00 ?Allocate@?$TArray@PAUTImbeddedTipIcon@_UI@@@@CAPAPAUTImbeddedTipIcon@_UI@@H@Z // FUNCTION: SHH360 0x82aaa930
// FUNCTION: SHH 0x10d6ed50 ?Expand@?$TArray@PAUTTipIcon@_UI@@@@AAEXH@Z // FUNCTION: SHH360 0x82aac730
// FUNCTION: SHH 0x10d6edf0 ?MoveToNewBuffer@?$TArray@PAUTTipIcon@_UI@@@@AAEXXZ // FUNCTION: SHH360 0x82aabfa8
// FUNCTION: SHH 0x10d6eea0 ?SetAllocLength@?$TArray@PAUTTipIcon@_UI@@@@QAEXH@Z // FUNCTION: SHH360 0x82aac038
// FUNCTION: SHH 0x10d6f050 ?Allocate@?$TArray@PAUTTipIcon@_UI@@@@CAPAPAUTTipIcon@_UI@@H@Z // FUNCTION: SHH360 0x82aaa998
// FUNCTION: SHH 0x10d6f0a0 ?Erase@?$TArray@PAUTTipIcon@_UI@@@@QAEXPAPAUTTipIcon@_UI@@0@Z // FUNCTION: SHH360 0x82aaafa0
template TArray<_UI::TTipIcon*>::TArray();
template TArray<_UI::TTipIcon*>::~TArray();
template void TArray<_UI::TTipIcon*>::OnHeapSwitch();
template void TArray<_UI::TTipIcon*>::OnHeapReset();
template TArray<_UI::TImbeddedTipIcon*>::TArray();
template TArray<_UI::TImbeddedTipIcon*>::~TArray();
template void TArray<_UI::TImbeddedTipIcon*>::OnHeapSwitch();
template void TArray<_UI::TImbeddedTipIcon*>::OnHeapReset();
template int TArray<_UI::TImbeddedTipIcon*>::Add(_UI::TImbeddedTipIcon* const&);
template bool TArray<_UI::TImbeddedTipIcon*>::Remove(int);
template void TArray<_UI::TTipIcon*>::Clear();
template _UI::TTipIcon*& TArray<_UI::TTipIcon*>::At(int);
template _UI::TTipIcon* const& TArray<_UI::TTipIcon*>::At(int)const ;
template void TArray<_UI::TImbeddedTipIcon*>::Clear();
template _UI::TImbeddedTipIcon*& TArray<_UI::TImbeddedTipIcon*>::At(int);
template void TArray<_UI::TImbeddedTipIcon*>::Erase(_UI::TImbeddedTipIcon**, _UI::TImbeddedTipIcon**);
template void TArray<_UI::TImbeddedTipIcon*>::Expand(int);
template void TArray<_UI::TImbeddedTipIcon*>::MoveToNewBuffer();
template int TArray<_UI::TTipIcon*>::Add(_UI::TTipIcon* const&);
template void TArray<_UI::TImbeddedTipIcon*>::SetAllocLength(int);
template _UI::TImbeddedTipIcon** TArray<_UI::TImbeddedTipIcon*>::Allocate(int);
template void TArray<_UI::TTipIcon*>::Expand(int);
template void TArray<_UI::TTipIcon*>::MoveToNewBuffer();
template void TArray<_UI::TTipIcon*>::SetAllocLength(int);
template _UI::TTipIcon** TArray<_UI::TTipIcon*>::Allocate(int);
template void TArray<_UI::TTipIcon*>::Erase(_UI::TTipIcon**, _UI::TTipIcon**);
// FUNCTION: SHH 0x10d6de50 ??_G?$TArray@PAUTTipIcon@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aabc28
// FUNCTION: SHH 0x10d6de90 ??_E?$TArray@PAUTImbeddedTipIcon@_UI@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aabc78
// FUNCTION: SHH 0x10d6dcf0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyFormatter@@QAEXABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z // FUNCTION: SHH360 0x82aad560
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementInstanceList<_UI::TTipIcon, _UI::TTipIconSerializer>(_UI::TTipIconSerializer const&, TArray<_UI::TTipIcon*>&, int);
// FUNCTION: SHH 0x10d6e4d0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z // FUNCTION: SHH360 0x82aad3f8
template void TXMLPropertyTextStreamReader::XML_ElementInstanceList<_UI::TTipIcon, _UI::TTipIconSerializer>(TXMLPropertyFormatter&, _UI::TTipIconSerializer const&, TArray<_UI::TTipIcon*>&, int);
// FUNCTION: SHH 0x10d6e5c0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z // FUNCTION: SHH360 0x82aad4a8
template void TXMLPropertyBinaryStreamReader::XML_ElementInstanceList<_UI::TTipIcon, _UI::TTipIconSerializer>(TXMLPropertyFormatter&, _UI::TTipIconSerializer const&, TArray<_UI::TTipIcon*>&, int);
// FUNCTION: SHH 0x10d6e6e0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z // FUNCTION: SHH360 0x82aacf38
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<_UI::TTipIcon, _UI::TTipIconSerializer>(TXMLPropertyFormatter&, _UI::TTipIconSerializer const&, TArray<_UI::TTipIcon*>&, int);
// FUNCTION: SHH 0x10d6e8d0 ??$XML_ElementInstanceList@UTTipIcon@_UI@@UTTipIconSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTTipIconSerializer@_UI@@AAU?$TArray@PAUTTipIcon@_UI@@@@H@Z // FUNCTION: SHH360 0x82aad1a0
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<_UI::TTipIcon, _UI::TTipIconSerializer>(TXMLPropertyFormatter&, _UI::TTipIconSerializer const&, TArray<_UI::TTipIcon*>&, int);

// FUNCTION: SHH360 0x82aa9d88 ?GetLineSpacing@TUIWordWrappedTextScreenItem@_UI@@QBAHXZ
// FUNCTION: SHH360 0x82aa9d90 ?XML_GetName@TTipIcon@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82aa9da0 ??1?$TScriptDefTemplate@UITip@@@@UAA@XZ
// FUNCTION: SHH360 0x82aa9e78 ?GetRTTIName@ITip@@SAPBDXZ
// FUNCTION: SHH360 0x82aa9ea0 ??1ITip@@UAA@XZ
// FUNCTION: SHH360 0x82aaa368 ?GetRTTIName@TUIControllerButtonIconChanger@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82aaa3d8 ??0?$TScriptDefTemplate@UITip@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82aaa6b8 ?Length@?$TArray@PAUTTipIcon@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x82aaa738 ?Length@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QBAHXZ
// FUNCTION: SHH360 0x82aaa740 ?IsPtrType@?$type_utils@PAUTImbeddedTipIcon@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x82aaa748 ?IsInGlobalHeap@?$type_utils@PAUTImbeddedTipIcon@_UI@@@@SA_NPBUTImbeddedTipIcon@_UI@@@Z
// FUNCTION: SHH360 0x82aaa750 ?Begin@?$TArray@PAUTTipIcon@_UI@@@@QAAPAPAUTTipIcon@_UI@@XZ
// FUNCTION: SHH360 0x82aaa758 ?End@?$TArray@PAUTTipIcon@_UI@@@@QAAPAPAUTTipIcon@_UI@@XZ
// FUNCTION: SHH360 0x82aaa880 ?Begin@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAAPAPAUTImbeddedTipIcon@_UI@@XZ
// FUNCTION: SHH360 0x82aaa888 ?End@?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAAPAPAUTImbeddedTipIcon@_UI@@XZ
// FUNCTION: SHH360 0x82aaa928 ??$DestroyOpt@PAPAUTTipIcon@_UI@@@detail@opt@@YAXPAPAUTTipIcon@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82aaa958 ??$DestroyOpt@PAPAUTImbeddedTipIcon@_UI@@@detail@opt@@YAXPAPAUTImbeddedTipIcon@_UI@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82aaa960 ?IsPtrType@?$type_utils@PAUTTipIcon@_UI@@@@SA_NXZ
// FUNCTION: SHH360 0x82aaa968 ?IsInGlobalHeap@?$type_utils@PAUTTipIcon@_UI@@@@SA_NPBUTTipIcon@_UI@@@Z
// FUNCTION: SHH360 0x82aaa970 ??$UninitializedCopyOpt@PAPAUTImbeddedTipIcon@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTImbeddedTipIcon@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82aaa9c0 ??$MoveOpt@PAUTImbeddedTipIcon@_UI@@@detail@opt@@YAXPAPAUTImbeddedTipIcon@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82aaa9e0 ??$UninitializedCopyOpt@PAPAUTTipIcon@_UI@@PAPAU12@@detail@opt@@YAXPAPAUTTipIcon@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82aaaa08 ??$MoveOpt@PAUTTipIcon@_UI@@@detail@opt@@YAXPAPAUTTipIcon@_UI@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82aaaa28 ?GetRTTI@ITip@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82aaab60 ??0TImbeddedTipIcon@_UI@@QAA@HHHU?$TResource@UTRndTexture@@@@@Z
// FUNCTION: SHH360 0x82aaab80 ?GetRTTI@TUIControllerButtonIconChanger@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82aaaeb8 ??A?$TArray@PAUTTipIcon@_UI@@@@QAAAAPAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH360 0x82aaaec0 ??A?$TArray@PAUTTipIcon@_UI@@@@QBAABQAUTTipIcon@_UI@@H@Z
// FUNCTION: SHH360 0x82aaaec8 ??A?$TArray@PAUTImbeddedTipIcon@_UI@@@@QAAAAPAUTImbeddedTipIcon@_UI@@H@Z
// FUNCTION: SHH360 0x82aaaed0 ??_GTTipIcon@_UI@@QAAPAXI@Z
// FUNCTION: SHH360 0x82aaaf20 ??$Destroy@PAPAUTTipIcon@_UI@@@opt@@YAXPAPAUTTipIcon@_UI@@0@Z
// FUNCTION: SHH360 0x82aaaf28 ??$Destroy@PAPAUTImbeddedTipIcon@_UI@@@opt@@YAXPAPAUTImbeddedTipIcon@_UI@@0@Z
// FUNCTION: SHH360 0x82aaaf30 ??$UninitializedCopy@PAPAUTImbeddedTipIcon@_UI@@PAPAU12@@opt@@YAXPAPAUTImbeddedTipIcon@_UI@@00@Z
// FUNCTION: SHH360 0x82aaaf58 ??$Move@PAPAUTImbeddedTipIcon@_UI@@PAPAU12@@opt@@YAXPAPAUTImbeddedTipIcon@_UI@@00@Z
// FUNCTION: SHH360 0x82aaaf78 ??$UninitializedCopy@PAPAUTTipIcon@_UI@@PAPAU12@@opt@@YAXPAPAUTTipIcon@_UI@@00@Z
// FUNCTION: SHH360 0x82aab048 ??$Move@PAPAUTTipIcon@_UI@@PAPAU12@@opt@@YAXPAPAUTTipIcon@_UI@@00@Z
// FUNCTION: SHH360 0x82aac1f0 ?GetRTTIName@TUITipScreenItem@_UI@@SAPBDXZ
// FUNCTION: SHH360 0x82aac210 ?GetRTTI@TUITipScreenItem@_UI@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82aac7d8 ?ClearImbeddedIcons@TUITipScreenItem@_UI@@IAAXXZ
// FUNCTION: SHH360 0x82aa9ed8 ?SlayEd_QueryDrawSpriteID@ITip@@QAAPBDXZ

// FUNCTION: SHH360 0x83196ac8 static ??__E__s_ITipScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0530 static ??__F__s_ITipScriptDef@@YAXXZ
// FUNCTION: SHH360 0x82aa9cb8 static ValidateName
