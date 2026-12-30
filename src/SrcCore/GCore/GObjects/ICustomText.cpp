// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "StdDynArray.hpp"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include <Slayer\standard\TPropertySystem.h>
#include "ICustomText.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "../../../Slayer/StdGlobal/EGInterface.h"
// GLOBAL: SHH 0x11a92124
TArray<const char*> g_FontNameMessages;
#include "TInstRenderData.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
// include: c:\slayer\PC
#include "GO.h"
#include "../../GMesh/GMAttachment.h"
#include "StdTimer.h"
#include "XMLDataLoader.hpp"
INSTANCE_IMPLEMENT(ICustomTextManager, IEntity) // FUNCTION: SHH 0x10284970 // FUNCTION: SHH 0x10284980 // FUNCTION: SHH 0x10284990 // FUNCTION: SHH 0x102849a0 // FUNCTION: SHH 0x102849b0 // FUNCTION: SHH360 0x8236d630 // FUNCTION: SHH360 0x8236d640 // FUNCTION: SHH360 0x8236d650 // FUNCTION: SHH360 0x8236d658 // FUNCTION: SHH360 0x8236d668
#include "../../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
INSTANCE_IMPLEMENT(ICustomTextPoint, IPoint) // FUNCTION: SHH 0x102849f0 // FUNCTION: SHH 0x10284a00 // FUNCTION: SHH 0x10284a10 // FUNCTION: SHH 0x10284a20 // FUNCTION: SHH 0x10284a30 // FUNCTION: SHH360 0x8236d6a0 // FUNCTION: SHH360 0x8236d6b0 // FUNCTION: SHH360 0x8236d6c0 // FUNCTION: SHH360 0x8236d6c8 // FUNCTION: SHH360 0x8236d6d8

#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"












inline void TXMLCharacter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10291450 // FUNCTION: SHH360 0x823744d8
{
	f.XML_Attr("character", m_ch);
	f.XML_Attr("ustart", m_uStart);
	f.XML_Attr("vstart", m_vStart);
	f.XML_Attr("width", m_width);
	f.XML_Attr("height", m_height);
}








inline void TXMLFontTexture::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("filename", m_name);
	f.XML_ElementList("character", m_characterList, INT_MAX);
}







inline void TXMLFontGroup::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("name", m_name);
	f.XML_ElementList("texturegroup", m_textureList, INT_MAX);
}






inline void TXMLFont::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementList("fontgroup", m_fontList, INT_MAX);
}





static void SlayEd_GetFontNames() // FUNCTION: SHH 0x102860b0 static SlayEd_GetFontNames // FUNCTION: SHH360 0x8237a718 static SlayEd_GetFontNames
{
	TXMLFont aXMLData;
	TXMLDataLoader::XML_Deserialize("customtext", aXMLData, "GameInfo\\CustomText.xml", false);


	for (int i = 0; i < aXMLData.m_fontList.Length(); ++i)
	{
		TXMLFontGroup* fontGroup = &aXMLData.m_fontList[i];


		char* pString = new char[fontGroup->m_name.Length() + 1];
		StrCpy(pString, fontGroup->m_name.GetBufPtr());
		pString[fontGroup->m_name.Length()] = 0;

		g_FontNameMessages.Add(pString);
	}

	if (g_FontNameMessages.IsEmpty())
		g_FontNameMessages.Add("none");
}




TFontData::TFontData() // FUNCTION: SHH 0x10284a70 // FUNCTION: SHH360 0x823724b0
	: m_numChars(0), m_invalidChar('?'), m_used(false)
{
	for (int i = 0; i < NUM_CHARACTERS; ++i)
		m_charData[i] = 0;
}


bool TFontData::LoadTextures() // FUNCTION: SHH 0x10284b10 // FUNCTION: SHH360 0x8236fcf0
{


	int i;
	bool failed = false; // original quirk: initialized false so &= below always leaves it false

	for (i = 0; i < m_textures.Length(); ++i)
	{
		TString name = m_textures[i].m_fontName;
		TString strTexture("Interfc\\fonts\\");
		strTexture += m_textures[i].m_fontName;

		m_textures[i].m_texture = TParticleSynthInterface::GetInterface()->Texture_Precache(*strTexture, false);
		TParticleSynthInterface::GetInterface()->Texture_GetSize(m_textures[i].m_texture, m_textures[i].m_width, m_textures[i].m_height);
		failed &= m_textures[i].m_texture.IsPtrValid();
	}
	return !failed;
}
void TFontData::PreCacheTextures() // FUNCTION: SHH 0x10284d00 // FUNCTION: SHH360 0x82370068
{
	for (int i = 0; i < m_textures.Length(); ++i)
	{
		TString name = m_textures[i].m_fontName;
		TString strTexture("Interfc\\fonts\\");
		strTexture += m_textures[i].m_fontName;
		StdGetInterface()->base.pIF->pRes->PreCache(static_cast<const TFileName&>(strTexture), RESOURCETYPE_TEXTURE, 0);
	}
}

void TFontData::CalculateUVs() // FUNCTION: SHH 0x10284e00 // FUNCTION: SHH360 0x823701d0
{


	for (int i = 0; i < NUM_CHARACTERS; ++i)
	{
		TCharacterData* pCharacter = m_charData[i];
		if (pCharacter)
		{
			int textureIndex = pCharacter->m_textureNum;
			if (textureIndex < m_textures.Length())
			{
				float textureWidth = static_cast<float>(m_textures[textureIndex].m_width);
				float textureHeight = static_cast<float>(m_textures[textureIndex].m_height);
				pCharacter->u0 /= textureWidth;
				pCharacter->u1 /= textureWidth;
				pCharacter->v0 /= textureHeight;
				pCharacter->v1 /= textureHeight;
			}
		}
	}

}





TCustomText::TCustomText() // FUNCTION: SHH 0x10284f30 // FUNCTION: SHH360 0x823718a8
	: m_pObject(0), m_fontNum(-1), m_fontData(0), m_color(1.0f, 1.0f, 1.0f), m_pAttach(0), m_bManaged(true)
{
	m_text.Empty();
	m_world.Identity();
}

void TCustomText::ConstructTexture() // FUNCTION: SHH 0x10285060 // FUNCTION: SHH360 0x82374570
{
	TMatrix4 mtx(true);
	TVector startPos(mtx.rl);
	TVector currPos(startPos);
	TVector rightVec(mtx.rx);
	TVector upVec(mtx.ry);
	m_textureData.Clear();
	float zOffset = 0.05f;

	for (int t = 0; t < m_fontData->m_textures.Length(); ++t)
	{
		TFontTextureData& fontTex = m_fontData->m_textures[t]; // original quirk: unused ref retained by /Od
		TResource<TRndTexture> tex = m_fontData->m_textures[t].m_texture;
		if (!tex.IsPtrValid())
			continue;

		currPos = startPos;
		for (int i = 0; i < m_text.Length(); ++i)
		{
			char ch = m_text[i];
			TCharacterData* pChar = m_fontData->m_charData[ch];
			if (!pChar)
				pChar = m_fontData->m_charData[m_fontData->m_invalidChar];
			if (!pChar)
				continue;

			TVector step = rightVec * (pChar->m_width * m_height);
			if (pChar->m_textureNum == t && !pChar->m_isBlank)
			{
				TCharacterTextureData ctd;
				TVector upScaled = upVec * m_height;

				ctd.pos[0] = currPos + upScaled;
				ctd.u[0] = pChar->u0;
				ctd.v[0] = pChar->v0;

				ctd.pos[1] = currPos;
				ctd.u[1] = pChar->u0;
				ctd.v[1] = pChar->v1;

				ctd.pos[2] = currPos + upScaled + step;
				ctd.u[2] = pChar->u1;
				ctd.v[2] = pChar->v0;

				ctd.pos[3] = currPos + step;
				ctd.u[3] = pChar->u1;
				ctd.v[3] = pChar->v1;

				ctd.texture = tex;

				for (int j = 0; j < 4; ++j)
					ctd.pos[j].z -= zOffset;

				m_textureData.Add(ctd);
			}
			currPos += step;
		}
	}
}

















void TCustomText::Render(const TMatrix4& tmLocalToWorld, bool bWireframe) // FUNCTION: SHH 0x10285680 // FUNCTION: SHH360 0x823702c0
{
	if (!m_bManaged && m_pCustomTextPoint && m_pCustomTextPoint->Ghosted())
		return;
	if (m_fontData)
	{
		unsigned int flags = 6;
		int numChars = m_textureData.Length();
		if (m_fontData->m_textures.Length() == 1)
		{
			for (int i = 0, max = m_fontData->m_textures.Length(); i < max; ++i)
			{
				TResource<TRndTexture> tex = m_fontData->m_textures[i].m_texture;
				if (!tex.IsPtrValid())
					continue;

				TRndImm::SetMaterial(tex, flags, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
				TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 0x41, numChars * 4, (eRndCoordSystem)0, 3);
				if (pVtx)
				{
					TRndImm::SetWorldMtx(&tmLocalToWorld);
					for (int j = 0; j < numChars; ++j)
					{
						TCharacterTextureData& charData = m_textureData[j];
						for (int k = 0; k < 4; ++k)
						{
							pVtx->SetColor(TColor(m_color));
							pVtx->SetUV(charData.u[k], charData.v[k]);
							pVtx->SetPosition(charData.pos[k]);
							pVtx->Next();
						}
						pVtx->BreakStrip();
					}
					TRndImm::End();
				}
			}
		}
		else
		{
			TResource<TRndTexture> prevTex;
			for (int Index = 0; Index < numChars; ++Index)
			{
				TCharacterTextureData& charData = m_textureData[Index];
				TResource<TRndTexture> pTex = charData.texture;
				if (pTex != prevTex)
					TRndImm::SetMaterial(pTex, flags, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

				TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 1, 4, (eRndCoordSystem)0, 3);
				if (pVtx)
				{
					TRndImm::SetWorldMtx(&tmLocalToWorld);
					for (int k = 0; k < 4; ++k)
					{
						pVtx->SetColor(TColor(m_color));
						pVtx->SetUV(charData.u[k], charData.v[k]);
						pVtx->SetPosition(charData.pos[k]);
						pVtx->Next();
					}
					TRndImm::End();
				}
			}
		}
	}
}














































































void TCustomText::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10285a80 // FUNCTION: SHH360 0x82373b28
{
	pScriptDef->Prop_AddStr("Text", m_text, 6);
	pScriptDef->Prop_AddFlt("Character Height", m_height, 6, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddInstPtr("Parent Object", m_pObject, 6);
	pScriptDef->Prop_AddStr("Attachment Point", m_attName, 6);
	pScriptDef->Prop_AddClr("Text Color", m_color, 6);
	pScriptDef->Prop_AddTfm("World", m_world, 6);
}









ICustomTextPoint::ICustomTextPoint() // FUNCTION: SHH 0x10285b50 // FUNCTION: SHH360 0x8236f2f8
{
	m_height = 6.0f;
	m_pObject = static_cast<IObject*>(0);
	m_color = TColor(255, 255, 255, 255);
	m_bManaged = true;
}

void ICustomTextPoint::PreCache() // FUNCTION: SHH 0x10285cc0 // FUNCTION: SHH360 0x8236d708
{

	ICustomTextManager::GetSingleton()->PreCache();

}



bool ICustomTextPoint::Init() // FUNCTION: SHH 0x10285cf0 // FUNCTION: SHH360 0x8237aef8
{
	if (!Parent::Init())
		return false;

	static_cast<ICustomTextManager*>(ICustomTextManager::GetSingleton())->LoadFontData();
	static_cast<ICustomTextManager*>(ICustomTextManager::GetSingleton())->SlayEd_BorrowData(this);

	return true;
}



void ICustomTextPoint::CalculateSize(float& width, float& height) // FUNCTION: SHH 0x10285d40 // FUNCTION: SHH360 0x8236d748
{
	width = 0.0f;
	height = 0.0f;
	TFontData* pFont = 0; // The retail code leaves the font unset.
	if (pFont)
	{
		for (int i = 0; i < m_text.Length(); ++i)
		{
			char character = (*m_text)[i];
			TCharacterData* pCharacter = pFont->m_charData[character];
			if (!pCharacter)
				pCharacter = pFont->m_charData[pFont->m_invalidChar];
			if (!pCharacter)
				continue;

			width += pCharacter->m_width;
		}

		width *= m_height;
		height = m_height;
	}
	else
	{







		width = m_height * m_text.Length();
		height = m_height;
	}
}


bool ICustomTextPoint::ValidString() // FUNCTION: SHH 0x10285e80 // FUNCTION: SHH360 0x8236d7a8
{
	int i;
	TFontData* pFont = 0; // The retail code leaves the font unset.



	if (!pFont)
		return false;

	for (i = 0; i < m_text.Length(); ++i)
		if (!pFont->m_charData[(*m_text)[i]])
			return false;
	return true;
}


void ICustomTextPoint::Prop_Serialize() // FUNCTION: SHH 0x10285ef0 // FUNCTION: SHH360 0x8237a8a8
{
	Parent::Prop_Serialize();
	TScriptDef* pScriptDef = GetClassScriptDef();
	if (TGO::RunningEditor())
	{
		if (g_FontNameMessages.IsEmpty())
			SlayEd_GetFontNames();
		pScriptDef->Prop_AddDrpStr("FontName", m_fontName, 0, g_FontNameMessages);
	}
	else
	{
		pScriptDef->Prop_AddStr("FontName", m_fontName, 0);
	}
	pScriptDef->Prop_AddStr("Text", m_text, 0)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddBool("Managed", m_bManaged, 0);
	TProperty* pProp = pScriptDef->Prop_AddFlt("Character Height", m_height, 0, -1e38f, 1e38f);
	pProp->SetHelpText("Height of an average character.");
	pProp->nSlayEdPropType = 2;
	pProp = pScriptDef->Prop_AddInstPtr("Parent Object", m_pObject, 0);
	pProp->SetHelpText("Moving parent for the object.");
	pProp->nSlayEdPropType = 2;
	pScriptDef->Prop_AddStr("Attachment Point", m_attName, 0)->SetHelpText("The name of the attachment point.");
	pProp = pScriptDef->Prop_AddClr("Text Color", m_color, 0);
	pProp->SetHelpText("Color of the text");
	pProp->nSlayEdPropType = 2;
}

















void ICustomTextPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10286230
{
	Parent::SlayEd_QueryDrawInfo(dList);
	bool bValid = ValidString(); // Original quirk (R36): result stored and unused.
	float width, height;
	CalculateSize(width, height);
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zNeg));
	TVector vSize(width, height, 1.0f);
	if (width > 0.0 && height > 0.0)
	{
		dList.Add(new TInstRenderDataBox(vSize, false, TVector(0.0f, 0.0f, 0.0f)));
	}
	if (m_pObject)
	{
		dList.Add(new TInstRenderDataLink(this, m_pObject, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
}













ICustomTextManager::ICustomTextManager() // FUNCTION: SHH 0x10286690 // FUNCTION: SHH360 0x82375098
{

	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_customText.Clear();
	Sleep_Allow(false);



}

ICustomTextManager::~ICustomTextManager() // FUNCTION: SHH 0x10286730 // FUNCTION: SHH360 0x82375260
{
	CleanupSingleton();
}






void ICustomTextManager::SlayEd_Init() // FUNCTION: SHH 0x102867b0
{


	Init();
	for (int i = 0; i < m_fonts.Length(); ++i)
		m_fonts[i].LoadTextures();
}


bool ICustomTextManager::SlayEd_BorrowData(IObject* pObject) // FUNCTION: SHH 0x10286810 // FUNCTION: SHH360 0x82378258
{
	if (pObject->IsTypeOf(ICustomTextPoint::GetRTTI()))
	{
		ICustomTextPoint* pPoint = static_cast<ICustomTextPoint*>(pObject);
		TCustomText cText;
		cText.m_fontName = pPoint->m_fontName;
		cText.m_text = pPoint->m_text;
		cText.m_height = pPoint->m_height;
		cText.m_pObject = pPoint->m_pObject;
		cText.m_world = pPoint->Mtx_GetWorld();
		cText.m_color = pPoint->m_color;
		cText.m_attName = pPoint->m_attName;
		cText.m_bManaged = pPoint->m_bManaged;
		if (!cText.m_bManaged)
			cText.m_pCustomTextPoint = pPoint;
		for (int i = 0, max = m_fonts.Length(); i < max; ++i)
		{
			TFontData& font = m_fonts[i];
			if (font.m_fontName == cText.m_fontName)
			{
				cText.m_fontNum = i;
				font.LoadTextures();
			}
		}
		m_customText.Add(cText);
		if (cText.m_bManaged == true)
			return true;
		else
			return false;
	}
	return false;
}

















void ICustomTextManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10286b00
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataSprite("Director", 32.0f));
}






void ICustomTextManager::PreCache() // FUNCTION: SHH 0x10286c20 // FUNCTION: SHH360 0x8237afa0
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(static_cast<const TFileName&>("customtext"), RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>("customtext"), RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>("customtext"), RESOURCETYPE_XML, 0);

	LoadFontData();
	for (int i = 0, count = m_fonts.Length(); i < count; ++i)
	{
		TFontData& font = m_fonts[i];
		font.PreCacheTextures();
	}
}



bool ICustomTextManager::Init() // FUNCTION: SHH 0x10286de0 // FUNCTION: SHH360 0x82371038
{


	if (!Parent::Init())
		return false;
	if (m_customText.IsEmpty())
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
		return true;
	}
	return true;























}


void ICustomTextManager::InitInLevel() // FUNCTION: SHH 0x10286e40 // FUNCTION: SHH360 0x823748e8
{
	for (int i = 0; i < m_fonts.Length(); ++i)
	{
		TFontData& font = m_fonts[i];
		font.CalculateUVs();
	}
	for (int i = 0; i < m_customText.Length(); ++i)
	{
		TCustomText& cText = m_customText[i];
		for (int j = 0, max = m_fonts.Length(); j < max; ++j)
		{
			if (m_fonts[j].m_fontName == cText.m_fontName)
				cText.m_fontNum = j;
		}
		if (cText.m_fontNum == -1)
			cText.m_fontNum = 0;
		cText.m_fontData = &m_fonts[cText.m_fontNum];
		if (cText.m_pObject)
		{
			TMatrix4 Inverse;
			Matrix4Inverse(&Inverse, &cText.m_pObject->Mtx_GetWorld());
			Matrix4Mul(&cText.m_world, &cText.m_world, &Inverse);
			if (cText.m_attName.Length() > 0)
				cText.m_pAttach = cText.m_pObject->Attachment_Get(TIDString(cText.m_attName), false);
		}
	}
	for (int i = 0; i < m_customText.Length(); ++i)
	{
		if (m_customText[i].m_textureData.Length() == 0)
			m_customText[i].ConstructTexture();
	}
}



















void ICustomTextManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10287210 // FUNCTION: SHH360 0x823710c0
{
	TScopeTimer st_ICustomTextManager(__FILE__, __LINE__, "ICustomTextManager");

	Parent::Tick(params);



	const TMatrix4& mCamera = TGO::GetCamera()->Mtx_GetWorld();





	for (int i = 0; i < m_customText.Length(); ++i)
	{
		TCustomText& text = m_customText[i];
		TMatrix4 mat;
		if (text.m_pAttach)
		{
			mat = text.m_pAttach->GetWorld();
		}
		else if (text.m_pObject)
		{
			mat = text.m_pObject->Mtx_GetWorld();
			Matrix4Mul(&mat, &text.m_world, &mat);
		}
		else
		{
			mat = text.m_world;
		}



		text.Render(mat, false);
	}


}



void ICustomTextManager::Prop_Serialize() // FUNCTION: SHH 0x10287400 // FUNCTION: SHH360 0x82378790
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("MGR_CustomTextPoints", m_customText, 10000, 6, __FILE__, __LINE__);
}


void ICustomTextManager::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x10287460 // FUNCTION: SHH360 0x8236d7b0
{
}

void ICustomTextManager::CleanupSingleton() // FUNCTION: SHH 0x10287470 // FUNCTION: SHH360 0x823719e8
{
	for (int i = 0; i < m_fonts.Length(); ++i)
	{
		for (int j = 0; j < TFontData::NUM_CHARACTERS; ++j)
		{
			if (m_fonts[i].m_charData[j])
			{
				delete m_fonts[i].m_charData[j];
				m_fonts[i].m_charData[j] = 0;
			}
		}
	}
	g_FontNameMessages.Clear();
}
void ICustomTextManager::LoadFontData() // FUNCTION: SHH 0x10287540 // FUNCTION: SHH360 0x8237aa50
{
	if (!m_fonts.IsEmpty())
		return;
	int i, j, k, n;
	TXMLFont aXMLData;
	TXMLDataLoader::XML_Deserialize("customtext", aXMLData, TFileName("GameInfo\\CustomText.xml"), true);



	for (i = 0; i < aXMLData.m_fontList.Length(); i++)
	{
		TXMLFontGroup* fontGroup = &aXMLData.m_fontList[i];
		TFontData fontData;

		fontData.m_fontName = fontGroup->m_name;
		fontData.m_numChars = 0;
		fontData.m_invalidChar = 0;
		fontData.m_used = false;

		for (j = 0; j < fontGroup->m_textureList.Length(); j++)
		{
			TXMLFontTexture* fontTexture = &fontGroup->m_textureList[j];
			TFontTextureData textureData;

			textureData.m_fontName = fontTexture->m_name.GetBufPtr();
			textureData.m_texture = TResource<TRndTexture>();

			for (n = 0; n < fontTexture->m_characterList.Length(); n++)
			{
				TXMLCharacter* fontCharacter = &fontTexture->m_characterList.At(n);




				signed char ch = fontCharacter->m_ch.GetBufPtr()[0];
				int u0 = fontCharacter->m_uStart;
				int v0 = fontCharacter->m_vStart;
				int u1 = u0 + fontCharacter->m_width - 1;
				int v1 = v0 + fontCharacter->m_height - 1;

				if (ch < TFontData::NUM_CHARACTERS)
				{
					TCharacterData* cd = new TCharacterData;
					cd->m_char = ch;
					cd->m_isBlank = (ch == ' ');
					cd->m_textureNum = j;
					cd->u0 = (float)u0;
					cd->v0 = (float)v0;
					cd->u1 = (float)u1;
					cd->v1 = (float)v1;
					cd->m_width = (float)fontCharacter->m_width / (float)fontCharacter->m_height;


					fontData.m_charData[ch] = cd;
					fontData.m_numChars++;
				}
			}


			fontData.m_textures.Add(textureData);
		}




		if (fontData.m_charData['?'] != NULL)
			fontData.m_invalidChar = '?';
		else
		{
			for (k = 0; k < TFontData::NUM_CHARACTERS && !fontData.m_invalidChar; k++)
			{
				if (fontData.m_charData[k] != NULL)
					fontData.m_invalidChar = (char)k;
			}
		}


		m_fonts.Add(fontData);
	}
}

// FUNCTION: SHH 0x1028f590 (no PDB evidence: ??4?$TArray@UTXMLFontGroup@@@@QAEAAU0@ABU0@@Z)

// FUNCTION: SHH 0x10290240 (no PDB evidence: ?Reset@?$TArray@UTXMLFontGroup@@@@QAEXXZ)

// FUNCTION: SHH 0x10290300 (no PDB evidence: ?Add@?$TArray@UTXMLFontGroup@@@@QAEXABU1@@Z)




// Compiler-generated in this object:
// FUNCTION: SHH 0x10288a60 ??_GICustomTextPoint@@UAEPAXI@Z // FUNCTION: SHH360 0x82370f08
// FUNCTION: SHH 0x10288aa0 ??1ICustomTextPoint@@UAE@XZ // FUNCTION: SHH360 0x8236f5a8
// FUNCTION: SHH 0x10288b40 ??1TXMLFont@@QAE@XZ // FUNCTION: SHH360 0x82376568
// FUNCTION: SHH 0x10288c80 ??_EICustomTextManager@@UAEPAXI@Z // FUNCTION: SHH360 0x82375dd8
// FUNCTION: SHH 0x10288cc0 ??1TCustomText@@QAE@XZ // FUNCTION: SHH360 0x823719a0
// FUNCTION: SHH 0x10288d60 ??1TFontData@@QAE@XZ // FUNCTION: SHH360 0x82372530
// FUNCTION: SHH 0x10288dd0 ??1TFontTextureData@@QAE@XZ // FUNCTION: SHH360 0x8236d7b8
// FUNCTION: SHH 0x1028b2b0 ??_G?$TArray@UTFontTextureData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82371e10
// FUNCTION: SHH 0x1028b2f0 ??_G?$TArray@UTCharacterTextureData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82371398
// FUNCTION: SHH 0x1028b330 ??0TCharacterTextureData@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8236f828
// FUNCTION: SHH 0x1028b420 ??_E?$TArray@UTCustomText@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82374040
// FUNCTION: SHH 0x1028b460 ??0TCustomText@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82376030
// FUNCTION: SHH 0x1028b620 ??_E?$TArray@UTFontData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82374dc0
// FUNCTION: SHH 0x1028b660 ??0TFontData@@QAE@ABU0@@Z // FUNCTION: SHH360 0x823753a8
// FUNCTION: SHH 0x1028b730 ??_G?$TArray@UTXMLFontGroup@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82376178
// FUNCTION: SHH 0x1028c8b0 ??_G?$TArray@UTXMLFontTexture@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82374090
// FUNCTION: SHH 0x1028cbb0 ??_G?$TArray@UTXMLCharacter@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82371e60
// FUNCTION: SHH 0x1028da80 ??1?$TProperty_GroupList@UTCustomText@@@@UAE@XZ // FUNCTION: SHH360 0x82373510
// FUNCTION: SHH 0x1028e620 ??_E?$TProperty_GroupList@UTCustomText@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82373888
// FUNCTION: SHH 0x1028e660 ??4TCustomText@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823761c8
// FUNCTION: SHH 0x1028e7b0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82372af0
// FUNCTION: SHH 0x102905d0 ??1TXMLFontGroup@@QAE@XZ // FUNCTION: SHH360 0x82374180
// FUNCTION: SHH 0x10292260 ??1TXMLCharacter@@QAE@XZ // FUNCTION: SHH360 0x8236e540
// FUNCTION: SHH 0x10292280 ??1TXMLFontTexture@@QAE@XZ // FUNCTION: SHH360 0x82371fb0
// FUNCTION: SHH 0x10292800 ??0TXMLCharacter@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8236e7b8
// FUNCTION: SHH 0x10293430 ??4TFontData@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82374fb0
// FUNCTION: SHH 0x102934e0 ??4TXMLCharacter@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8236e930
// FUNCTION: SHH 0x10294d70 ??_E?$TScriptDefTemplate@UICustomTextManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8236da30
// FUNCTION: SHH 0x10295110 ??_G?$TScriptDefTemplate@UICustomTextPoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8236da80

// FUNCTION: SHH 0x10288df0 ??0?$TArray@UTFontTextureData@@@@QAE@XZ // FUNCTION: SHH360 0x8236db58
template TArray<TFontTextureData>::TArray();
// FUNCTION: SHH 0x10288e70 ??1?$TArray@UTFontTextureData@@@@UAE@XZ // FUNCTION: SHH360 0x82371ba0
template TArray<TFontTextureData>::~TArray();
// FUNCTION: SHH 0x10288f70 ?OnHeapSwitch@?$TArray@UTFontTextureData@@@@UAEXXZ // FUNCTION: SHH360 0x8236dbb0
template void TArray<TFontTextureData>::OnHeapSwitch();
// FUNCTION: SHH 0x10288fb0 ?OnHeapReset@?$TArray@UTFontTextureData@@@@UAEXXZ // FUNCTION: SHH360 0x82371c40
template void TArray<TFontTextureData>::OnHeapReset();
// FUNCTION: SHH 0x10289080 ?Add@?$TArray@UTFontTextureData@@@@QAEHABUTFontTextureData@@@Z // FUNCTION: SHH360 0x82373320
template int TArray<TFontTextureData>::Add(TFontTextureData const&);
// FUNCTION: SHH 0x102892c0 ??0?$TArray@UTCharacterTextureData@@@@QAE@XZ // FUNCTION: SHH360 0x8236dbd8
template TArray<TCharacterTextureData>::TArray();
// FUNCTION: SHH 0x10289340 ??1?$TArray@UTCharacterTextureData@@@@UAE@XZ // FUNCTION: SHH360 0x82371270
template TArray<TCharacterTextureData>::~TArray();
// FUNCTION: SHH 0x10289450 ?Clear@?$TArray@UTCharacterTextureData@@@@QAEXXZ // FUNCTION: SHH360 0x823712e8
template void TArray<TCharacterTextureData>::Clear();
// FUNCTION: SHH 0x102894f0 ?OnHeapSwitch@?$TArray@UTCharacterTextureData@@@@UAEXXZ // FUNCTION: SHH360 0x8236dc30
template void TArray<TCharacterTextureData>::OnHeapSwitch();
// FUNCTION: SHH 0x10289530 ?OnHeapReset@?$TArray@UTCharacterTextureData@@@@UAEXXZ // FUNCTION: SHH360 0x82371330
template void TArray<TCharacterTextureData>::OnHeapReset();
// FUNCTION: SHH 0x10289610 ?Add@?$TArray@UTCharacterTextureData@@@@QAEHABUTCharacterTextureData@@@Z // FUNCTION: SHH360 0x82373c38
template int TArray<TCharacterTextureData>::Add(TCharacterTextureData const&);
// FUNCTION: SHH 0x10289850 ??0?$TArray@UTCustomText@@@@QAE@XZ // FUNCTION: SHH360 0x8236dc58
template TArray<TCustomText>::TArray();
// FUNCTION: SHH 0x102898d0 ??1?$TArray@UTCustomText@@@@UAE@XZ // FUNCTION: SHH360 0x82373d48
template TArray<TCustomText>::~TArray();
// FUNCTION: SHH 0x102899d0 ?Clear@?$TArray@UTCustomText@@@@QAEXXZ // FUNCTION: SHH360 0x82373de8
template void TArray<TCustomText>::Clear();
// FUNCTION: SHH 0x10289a60 ?OnHeapSwitch@?$TArray@UTCustomText@@@@UAEXXZ // FUNCTION: SHH360 0x8236dcb0
template void TArray<TCustomText>::OnHeapSwitch();
// FUNCTION: SHH 0x10289aa0 ?OnHeapReset@?$TArray@UTCustomText@@@@UAEXXZ // FUNCTION: SHH360 0x82373e70
template void TArray<TCustomText>::OnHeapReset();
// FUNCTION: SHH 0x10289b70 ?Add@?$TArray@UTCustomText@@@@QAEHABUTCustomText@@@Z // FUNCTION: SHH360 0x82377bc8
template int TArray<TCustomText>::Add(TCustomText const&);
// FUNCTION: SHH 0x10289dd0 ??0?$TArray@UTFontData@@@@QAE@XZ // FUNCTION: SHH360 0x8236dcd8
template TArray<TFontData>::TArray();
// FUNCTION: SHH 0x10289e50 ??1?$TArray@UTFontData@@@@UAE@XZ // FUNCTION: SHH360 0x82374c90
template TArray<TFontData>::~TArray();
// FUNCTION: SHH 0x10289f50 ?OnHeapSwitch@?$TArray@UTFontData@@@@UAEXXZ // FUNCTION: SHH360 0x8236dd30
template void TArray<TFontData>::OnHeapSwitch();
// FUNCTION: SHH 0x10289f90 ?OnHeapReset@?$TArray@UTFontData@@@@UAEXXZ // FUNCTION: SHH360 0x82374d30
template void TArray<TFontData>::OnHeapReset();
// FUNCTION: SHH 0x1028a060 ?Add@?$TArray@UTFontData@@@@QAEHABUTFontData@@@Z // FUNCTION: SHH360 0x823776d8
template int TArray<TFontData>::Add(TFontData const&);
// FUNCTION: SHH 0x1028a2e0 ??1?$TArray@UTXMLFontGroup@@@@UAE@XZ // FUNCTION: SHH360 0x82375ef0
template TArray<TXMLFontGroup>::~TArray();
// FUNCTION: SHH 0x1028a3e0 ?OnHeapSwitch@?$TArray@UTXMLFontGroup@@@@UAEXXZ // FUNCTION: SHH360 0x8236ddc0
template void TArray<TXMLFontGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x1028a420 ?OnHeapReset@?$TArray@UTXMLFontGroup@@@@UAEXXZ // FUNCTION: SHH360 0x82375f98
template void TArray<TXMLFontGroup>::OnHeapReset();
// FUNCTION: SHH 0x1028b770 ??0?$TArray@UTFontTextureData@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82374e10
template TArray<TFontTextureData>::TArray(TArray<TFontTextureData> const&);
// FUNCTION: SHH 0x1028b840 ?At@?$TArray@UTFontTextureData@@@@QAEAAUTFontTextureData@@H@Z // FUNCTION: SHH360 0x8236df08
template TFontTextureData& TArray<TFontTextureData>::At(int);
// FUNCTION: SHH 0x1028b930 ?Expand@?$TArray@UTFontTextureData@@@@AAEXH@Z // FUNCTION: SHH360 0x82372568
template void TArray<TFontTextureData>::Expand(int);
// FUNCTION: SHH 0x1028b9d0 ?MoveToNewBuffer@?$TArray@UTFontTextureData@@@@AAEXXZ // FUNCTION: SHH360 0x82371eb0
template void TArray<TFontTextureData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028ba90 ??$Destroy@PAUTFontTextureData@@@opt@@YAXPAUTFontTextureData@@0@Z // FUNCTION: SHH360 0x823713e8
template void opt::Destroy<TFontTextureData*>(TFontTextureData*, TFontTextureData*);
// FUNCTION: SHH 0x1028baf0 ??0?$TArray@UTCharacterTextureData@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82375438
template TArray<TCharacterTextureData>::TArray(TArray<TCharacterTextureData> const&);
// FUNCTION: SHH 0x1028bbc0 ?At@?$TArray@UTCharacterTextureData@@@@QAEAAUTCharacterTextureData@@H@Z // FUNCTION: SHH360 0x8236dfb0
template TCharacterTextureData& TArray<TCharacterTextureData>::At(int);
// FUNCTION: SHH 0x1028bcb0 ?Expand@?$TArray@UTCharacterTextureData@@@@AAEXH@Z // FUNCTION: SHH360 0x82373408
template void TArray<TCharacterTextureData>::Expand(int);
// FUNCTION: SHH 0x1028bd50 ?MoveToNewBuffer@?$TArray@UTCharacterTextureData@@@@AAEXXZ // FUNCTION: SHH360 0x82372610
template void TArray<TCharacterTextureData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028bdd0 ?At@?$TArray@UTCustomText@@@@QAEAAUTCustomText@@H@Z // FUNCTION: SHH360 0x8236e058
template TCustomText& TArray<TCustomText>::At(int);
// FUNCTION: SHH 0x1028bed0 ?Expand@?$TArray@UTCustomText@@@@AAEXH@Z // FUNCTION: SHH360 0x823777b0
template void TArray<TCustomText>::Expand(int);
// FUNCTION: SHH 0x1028bf70 ?MoveToNewBuffer@?$TArray@UTCustomText@@@@AAEXXZ // FUNCTION: SHH360 0x82377258
template void TArray<TCustomText>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028bff0 ??$Destroy@PAUTCustomText@@@opt@@YAXPAUTCustomText@@0@Z // FUNCTION: SHH360 0x823734b0
template void opt::Destroy<TCustomText*>(TCustomText*, TCustomText*);
// FUNCTION: SHH 0x1028c050 ?At@?$TArray@UTFontData@@@@QAEAAUTFontData@@H@Z // FUNCTION: SHH360 0x8236e100
template TFontData& TArray<TFontData>::At(int);
// FUNCTION: SHH 0x1028c150 ?Expand@?$TArray@UTFontData@@@@AAEXH@Z // FUNCTION: SHH360 0x823772e8
template void TArray<TFontData>::Expand(int);
// FUNCTION: SHH 0x1028c1f0 ?MoveToNewBuffer@?$TArray@UTFontData@@@@AAEXXZ // FUNCTION: SHH360 0x82376ad0
template void TArray<TFontData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028c270 ??$Destroy@PAUTFontData@@@opt@@YAXPAUTFontData@@0@Z // FUNCTION: SHH360 0x823740e0
template void opt::Destroy<TFontData*>(TFontData*, TFontData*);
// FUNCTION: SHH 0x1028c320 ?At@?$TArray@UTXMLCharacter@@@@QAEAAUTXMLCharacter@@H@Z // FUNCTION: SHH360 0x8236e1b0
template TXMLCharacter& TArray<TXMLCharacter>::At(int);
// FUNCTION: SHH 0x1028c410 ?At@?$TArray@UTXMLFontTexture@@@@QAEAAUTXMLFontTexture@@H@Z // FUNCTION: SHH360 0x8236e268
template TXMLFontTexture& TArray<TXMLFontTexture>::At(int);
// FUNCTION: SHH 0x1028c500 ?At@?$TArray@UTXMLFontGroup@@@@QAEAAUTXMLFontGroup@@H@Z // FUNCTION: SHH360 0x8236e320
template TXMLFontGroup& TArray<TXMLFontGroup>::At(int);
// FUNCTION: SHH 0x1028c5f0 ??$Destroy@PAUTXMLFontGroup@@@opt@@YAXPAUTXMLFontGroup@@0@Z // FUNCTION: SHH360 0x82375970
template void opt::Destroy<TXMLFontGroup*>(TXMLFontGroup*, TXMLFontGroup*);
// FUNCTION: SHH 0x1028c6a0 ??1?$TArray@UTXMLFontTexture@@@@UAE@XZ // FUNCTION: SHH360 0x82373f00
template TArray<TXMLFontTexture>::~TArray();
// FUNCTION: SHH 0x1028c7a0 ?OnHeapSwitch@?$TArray@UTXMLFontTexture@@@@UAEXXZ // FUNCTION: SHH360 0x8236e748
template void TArray<TXMLFontTexture>::OnHeapSwitch();
// FUNCTION: SHH 0x1028c7e0 ?OnHeapReset@?$TArray@UTXMLFontTexture@@@@UAEXXZ // FUNCTION: SHH360 0x82373fa8
template void TArray<TXMLFontTexture>::OnHeapReset();
// FUNCTION: SHH 0x1028c8f0 ??$Destroy@PAUTXMLFontTexture@@@opt@@YAXPAUTXMLFontTexture@@0@Z // FUNCTION: SHH360 0x823734e0
template void opt::Destroy<TXMLFontTexture*>(TXMLFontTexture*, TXMLFontTexture*);
// FUNCTION: SHH 0x1028c9a0 ??1?$TArray@UTXMLCharacter@@@@UAE@XZ // FUNCTION: SHH360 0x82371cd0
template TArray<TXMLCharacter>::~TArray();
// FUNCTION: SHH 0x1028caa0 ?OnHeapSwitch@?$TArray@UTXMLCharacter@@@@UAEXXZ // FUNCTION: SHH360 0x8236e6d0
template void TArray<TXMLCharacter>::OnHeapSwitch();
// FUNCTION: SHH 0x1028cae0 ?OnHeapReset@?$TArray@UTXMLCharacter@@@@UAEXXZ // FUNCTION: SHH360 0x82371d78
template void TArray<TXMLCharacter>::OnHeapReset();
// FUNCTION: SHH 0x1028cbf0 ??$Destroy@PAUTXMLCharacter@@@opt@@YAXPAUTXMLCharacter@@0@Z // FUNCTION: SHH360 0x82371418
template void opt::Destroy<TXMLCharacter*>(TXMLCharacter*, TXMLCharacter*);
// FUNCTION: SHH 0x1028daa0 ?GetTypeInfo@?$TProperty_GroupList@UTCustomText@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82373750
template TTypeInfoPrim TProperty_GroupList<TCustomText>::GetTypeInfo()const ;
// FUNCTION: SHH 0x1028dad0 ?IsTypeOf@?$TProperty_GroupList@UTCustomText@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82373788
template bool TProperty_GroupList<TCustomText>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1028db50 ?GetParentTypeInfo@?$TProperty_GroupList@UTCustomText@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82373718
template TTypeInfoPrim TProperty_GroupList<TCustomText>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1028db80 ?GetTypeName@?$TProperty_GroupList@UTCustomText@@@@UAEPBDXZ // FUNCTION: SHH360 0x823735a8
template char const* TProperty_GroupList<TCustomText>::GetTypeName();
// FUNCTION: SHH 0x1028dba0 ?NewProperty@?$TProperty_GroupList@UTCustomText@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82373818
template TProperty* TProperty_GroupList<TCustomText>::NewProperty()const ;
// FUNCTION: SHH 0x1028dc80 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCustomText@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x823735b8
template void* TProperty_GroupList<TCustomText>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x1028dcb0 ?GetValue@?$TProperty_GroupList@UTCustomText@@@@UBEPAUTCustomText@@QAXF@Z // FUNCTION: SHH360 0x823735c8
template TCustomText* TProperty_GroupList<TCustomText>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x1028dd50 ?SetValue@?$TProperty_GroupList@UTCustomText@@@@UAEXPAXABQAUTCustomText@@F@Z // FUNCTION: SHH360 0x82376570
template void TProperty_GroupList<TCustomText>::SetValue(void*, TCustomText* const&, short);
// FUNCTION: SHH 0x1028de90 ?SerializeList@?$TProperty_GroupList@UTCustomText@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82377f80
template void TProperty_GroupList<TCustomText>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x1028e020 ?SerializeItem@?$TProperty_GroupList@UTCustomText@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82373660
template void TProperty_GroupList<TCustomText>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1028e080 ?ConstrainItem@?$TProperty_GroupList@UTCustomText@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x823736d0
template void TProperty_GroupList<TCustomText>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x1028e0c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823741b8
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::NewProperty()const ;
// FUNCTION: SHH 0x1028e170 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82378090
template int TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1028e270 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82376e18
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1028e2b0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x82372730
template int TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1028e2f0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82372760
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1028e350 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823727c0
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1028e3d0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x823727f8
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::Constrain(void*, short);
// FUNCTION: SHH 0x1028e480 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTCustomText@@@@QAX@Z // FUNCTION: SHH360 0x82372898
template TArray<TCustomText>& TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::GetList(void* const)const ;
// FUNCTION: SHH 0x1028e4e0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTCustomText@@QAXF@Z // FUNCTION: SHH360 0x82372918
template TCustomText& TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1028e5a0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82372a40
template bool TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1028e7f0 ?Add@?$TArray@UTFontTextureData@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82374230
template void TArray<TFontTextureData>::Add(TArray<TFontTextureData> const&);
// FUNCTION: SHH 0x1028e880 ?SetAllocLength@?$TArray@UTFontTextureData@@@@QAEXH@Z // FUNCTION: SHH360 0x82371fe8
template void TArray<TFontTextureData>::SetAllocLength(int);
// FUNCTION: SHH 0x1028ea20 ?Allocate@?$TArray@UTFontTextureData@@@@CAPAUTFontTextureData@@H@Z // FUNCTION: SHH360 0x8236e548
template TFontTextureData* TArray<TFontTextureData>::Allocate(int);
// FUNCTION: SHH 0x1028ea70 ??4?$TArray@UTCharacterTextureData@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823759a0
template TArray<TCharacterTextureData>& TArray<TCharacterTextureData>::operator=(TArray<TCharacterTextureData> const&);
// FUNCTION: SHH 0x1028eb50 ?Add@?$TArray@UTCharacterTextureData@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82374e80
template void TArray<TCharacterTextureData>::Add(TArray<TCharacterTextureData> const&);
// FUNCTION: SHH 0x1028ebe0 ?SetAllocLength@?$TArray@UTCharacterTextureData@@@@QAEXH@Z // FUNCTION: SHH360 0x82372b70
template void TArray<TCharacterTextureData>::SetAllocLength(int);
// FUNCTION: SHH 0x1028ed80 ?Allocate@?$TArray@UTCharacterTextureData@@@@CAPAUTCharacterTextureData@@H@Z // FUNCTION: SHH360 0x8236e570
template TCharacterTextureData* TArray<TCharacterTextureData>::Allocate(int);
// FUNCTION: SHH 0x1028ee90 ?SetLength@?$TArray@UTCustomText@@@@QAEXHABUTCustomText@@@Z // FUNCTION: SHH360 0x82377a10
template void TArray<TCustomText>::SetLength(int, TCustomText const&);
// FUNCTION: SHH 0x1028efe0 ?Remove@?$TArray@UTCustomText@@@@QAE_NH@Z // FUNCTION: SHH360 0x82376610
template bool TArray<TCustomText>::Remove(int);
// FUNCTION: SHH 0x1028f050 ?SetAllocLength@?$TArray@UTCustomText@@@@QAEXH@Z // FUNCTION: SHH360 0x82377510
template void TArray<TCustomText>::SetAllocLength(int);
// FUNCTION: SHH 0x1028f1d0 ?Allocate@?$TArray@UTCustomText@@@@CAPAUTCustomText@@H@Z // FUNCTION: SHH360 0x8236e628
template TCustomText* TArray<TCustomText>::Allocate(int);
// FUNCTION: SHH 0x1028f2f0 ?SetAllocLength@?$TArray@UTFontData@@@@QAEXH@Z // FUNCTION: SHH360 0x82376ec8
template void TArray<TFontData>::SetAllocLength(int);
// FUNCTION: SHH 0x1028f470 ?Allocate@?$TArray@UTFontData@@@@CAPAUTFontData@@H@Z // FUNCTION: SHH360 0x8236e650
template TFontData* TArray<TFontData>::Allocate(int);
// FUNCTION: SHH 0x1028fb10 ??$rtti_cast@U?$TProperty_GroupList@UTCustomText@@@@@@YAPAU?$TProperty_GroupList@UTCustomText@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823729d0
template TProperty_GroupList<TCustomText>* rtti_cast<TProperty_GroupList<TCustomText> >(TRTTI*);
// FUNCTION: SHH 0x1028fb80 ?Erase@?$TArray@UTFontTextureData@@@@QAEXPAUTFontTextureData@@0@Z // FUNCTION: SHH360 0x82371478
template void TArray<TFontTextureData>::Erase(TFontTextureData*, TFontTextureData*);
// FUNCTION: SHH 0x1028fc90 ??$Add@PBUTFontTextureData@@@?$TArray@UTFontTextureData@@@@QAEXPBUTFontTextureData@@0@Z // FUNCTION: SHH360 0x823739e0
template void TArray<TFontTextureData>::Add<TFontTextureData const*>(TFontTextureData const*, TFontTextureData const*);
// FUNCTION: SHH 0x1028fd60 ?Reset@?$TArray@UTCharacterTextureData@@@@QAEXXZ // FUNCTION: SHH360 0x8236f9c8
template void TArray<TCharacterTextureData>::Reset();
// FUNCTION: SHH 0x1028fe30 ?Erase@?$TArray@UTCharacterTextureData@@@@QAEXPAUTCharacterTextureData@@0@Z // FUNCTION: SHH360 0x8236fa30
template void TArray<TCharacterTextureData>::Erase(TCharacterTextureData*, TCharacterTextureData*);
// FUNCTION: SHH 0x1028ff40 ??$Add@PBUTCharacterTextureData@@@?$TArray@UTCharacterTextureData@@@@QAEXPBUTCharacterTextureData@@0@Z // FUNCTION: SHH360 0x823742f8
template void TArray<TCharacterTextureData>::Add<TCharacterTextureData const*>(TCharacterTextureData const*, TCharacterTextureData const*);
// FUNCTION: SHH 0x10290040 ?Erase@?$TArray@UTCustomText@@@@QAEXPAUTCustomText@@0@Z // FUNCTION: SHH360 0x823762b0
template void TArray<TCustomText>::Erase(TCustomText*, TCustomText*);
// FUNCTION: SHH 0x10290140 ?Erase@?$TArray@UTFontData@@@@QAEXPAUTFontData@@0@Z // FUNCTION: SHH360 0x82375a30
template void TArray<TFontData>::Erase(TFontData*, TFontData*);
// FUNCTION: SHH 0x10290390 ?Add@?$TArray@UTXMLFontGroup@@@@QAEHABUTXMLFontGroup@@@Z // FUNCTION: SHH360 0x82378e88
template int TArray<TXMLFontGroup>::Add(TXMLFontGroup const&);
// FUNCTION: SHH 0x10290630 ??0?$TArray@UTXMLFontTexture@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82377ab8
template TArray<TXMLFontTexture>::TArray(TArray<TXMLFontTexture> const&);
// FUNCTION: SHH 0x10290700 ?Erase@?$TArray@UTXMLFontGroup@@@@QAEXPAUTXMLFontGroup@@0@Z // FUNCTION: SHH360 0x823784d0
template void TArray<TXMLFontGroup>::Erase(TXMLFontGroup*, TXMLFontGroup*);
// FUNCTION: SHH 0x10290800 ?SetAllocLength@?$TArray@UTXMLFontGroup@@@@QAEXH@Z // FUNCTION: SHH360 0x82378b00
template void TArray<TXMLFontGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x10290970 ?Expand@?$TArray@UTXMLFontGroup@@@@AAEXH@Z // FUNCTION: SHH360 0x82378c20
template void TArray<TXMLFontGroup>::Expand(int);
// FUNCTION: SHH 0x10290ce0 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z // FUNCTION: SHH360 0x82379130
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10291050 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z // FUNCTION: SHH360 0x82377858
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x102914e0 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z // FUNCTION: SHH360 0x823754a8
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLCharacter>(TXMLPropertyFormatter&, char const*, TArray<TXMLCharacter>&, int);
// FUNCTION: SHH 0x10291670 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z // FUNCTION: SHH360 0x823755f8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLCharacter>(TXMLPropertyFormatter&, char const*, TArray<TXMLCharacter>&, int);
// FUNCTION: SHH 0x10291790 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z // FUNCTION: SHH360 0x82375718
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLCharacter>(TXMLPropertyFormatter&, char const*, TArray<TXMLCharacter>&, int);
// FUNCTION: SHH 0x10291960 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z // FUNCTION: SHH360 0x82377390
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291af0 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z // FUNCTION: SHH360 0x82376b60
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291d10 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z // FUNCTION: SHH360 0x82376d10
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291de0 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z // FUNCTION: SHH360 0x82378f70
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10291f70 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z // FUNCTION: SHH360 0x823787e8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10292190 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z // FUNCTION: SHH360 0x82378998
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x102922e0 ??0?$TArray@UTXMLCharacter@@@@QAE@XZ // FUNCTION: SHH360 0x8236e678
template TArray<TXMLCharacter>::TArray();
// FUNCTION: SHH 0x10292360 ?SetLength@?$TArray@UTXMLCharacter@@@@QAEXHABUTXMLCharacter@@@Z // FUNCTION: SHH360 0x82372d38
template void TArray<TXMLCharacter>::SetLength(int, TXMLCharacter const&);
// FUNCTION: SHH 0x102924a0 ??0?$TArray@UTXMLFontTexture@@@@QAE@XZ // FUNCTION: SHH360 0x8236e6f0
template TArray<TXMLFontTexture>::TArray();
// FUNCTION: SHH 0x10292520 ?SetLength@?$TArray@UTXMLFontTexture@@@@QAEXHABUTXMLFontTexture@@@Z // FUNCTION: SHH360 0x82376fe0
template void TArray<TXMLFontTexture>::SetLength(int, TXMLFontTexture const&);
// FUNCTION: SHH 0x10292690 ?SetLength@?$TArray@UTXMLFontGroup@@@@QAEXHABUTXMLFontGroup@@@Z // FUNCTION: SHH360 0x82378d68
template void TArray<TXMLFontGroup>::SetLength(int, TXMLFontGroup const&);
// FUNCTION: SHH 0x10292860 ??0?$TArray@UTXMLCharacter@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82374338
template TArray<TXMLCharacter>::TArray(TArray<TXMLCharacter> const&);
// FUNCTION: SHH 0x10292930 ?Add@?$TArray@UTXMLCharacter@@@@QAEHABUTXMLCharacter@@@Z // FUNCTION: SHH360 0x82372f08
template int TArray<TXMLCharacter>::Add(TXMLCharacter const&);
// FUNCTION: SHH 0x10292af0 ?Erase@?$TArray@UTXMLCharacter@@@@QAEXPAUTXMLCharacter@@0@Z // FUNCTION: SHH360 0x823715d0
template void TArray<TXMLCharacter>::Erase(TXMLCharacter*, TXMLCharacter*);
// FUNCTION: SHH 0x10292be0 ?SetAllocLength@?$TArray@UTXMLCharacter@@@@QAEXH@Z // FUNCTION: SHH360 0x82372248
template void TArray<TXMLCharacter>::SetAllocLength(int);
// FUNCTION: SHH 0x10292d50 ?Expand@?$TArray@UTXMLCharacter@@@@AAEXH@Z // FUNCTION: SHH360 0x82372368
template void TArray<TXMLCharacter>::Expand(int);
// FUNCTION: SHH 0x10292df0 ?Add@?$TArray@UTXMLFontTexture@@@@QAEHABUTXMLFontTexture@@@Z // FUNCTION: SHH360 0x82377130
template int TArray<TXMLFontTexture>::Add(TXMLFontTexture const&);
// FUNCTION: SHH 0x10293030 ?Erase@?$TArray@UTXMLFontTexture@@@@QAEXPAUTXMLFontTexture@@0@Z // FUNCTION: SHH360 0x82375b00
template void TArray<TXMLFontTexture>::Erase(TXMLFontTexture*, TXMLFontTexture*);
// FUNCTION: SHH 0x10293130 ?SetAllocLength@?$TArray@UTXMLFontTexture@@@@QAEXH@Z // FUNCTION: SHH360 0x823767a8
template void TArray<TXMLFontTexture>::SetAllocLength(int);
// FUNCTION: SHH 0x102932a0 ?Expand@?$TArray@UTXMLFontTexture@@@@AAEXH@Z // FUNCTION: SHH360 0x823768c8
template void TArray<TXMLFontTexture>::Expand(int);
// FUNCTION: SHH 0x10293540 ??4?$TArray@UTFontTextureData@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x823743a8
template TArray<TFontTextureData>& TArray<TFontTextureData>::operator=(TArray<TFontTextureData> const&);
// FUNCTION: SHH 0x10293910 ??4?$TArray@UTXMLCharacter@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82374438
template TArray<TXMLCharacter>& TArray<TXMLCharacter>::operator=(TArray<TXMLCharacter> const&);
// FUNCTION: SHH 0x102939f0 ?Add@?$TArray@UTXMLCharacter@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82373a20
template void TArray<TXMLCharacter>::Add(TArray<TXMLCharacter> const&);
// FUNCTION: SHH 0x10293a80 ?Allocate@?$TArray@UTXMLCharacter@@@@CAPAUTXMLCharacter@@H@Z // FUNCTION: SHH360 0x8236ea28
template TXMLCharacter* TArray<TXMLCharacter>::Allocate(int);
// FUNCTION: SHH 0x10293ad0 ?MoveToNewBuffer@?$TArray@UTXMLCharacter@@@@AAEXXZ // FUNCTION: SHH360 0x82372410
template void TArray<TXMLCharacter>::MoveToNewBuffer();
// FUNCTION: SHH 0x10293c10 ??4?$TArray@UTXMLFontTexture@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82377b28
template TArray<TXMLFontTexture>& TArray<TXMLFontTexture>::operator=(TArray<TXMLFontTexture> const&);
// FUNCTION: SHH 0x10293cf0 ?Add@?$TArray@UTXMLFontTexture@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82377668
template void TArray<TXMLFontTexture>::Add(TArray<TXMLFontTexture> const&);
// FUNCTION: SHH 0x10293d80 ?Allocate@?$TArray@UTXMLFontTexture@@@@CAPAUTXMLFontTexture@@H@Z // FUNCTION: SHH360 0x8236ea58
template TXMLFontTexture* TArray<TXMLFontTexture>::Allocate(int);
// FUNCTION: SHH 0x10293dd0 ?MoveToNewBuffer@?$TArray@UTXMLFontTexture@@@@AAEXXZ // FUNCTION: SHH360 0x82376a30
template void TArray<TXMLFontTexture>::MoveToNewBuffer();
// FUNCTION: SHH 0x10293f30 ?Allocate@?$TArray@UTXMLFontGroup@@@@CAPAUTXMLFontGroup@@H@Z // FUNCTION: SHH360 0x8236ea88
template TXMLFontGroup* TArray<TXMLFontGroup>::Allocate(int);
// FUNCTION: SHH 0x10293f80 ?MoveToNewBuffer@?$TArray@UTXMLFontGroup@@@@AAEXXZ // FUNCTION: SHH360 0x82378cc8
template void TArray<TXMLFontGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10294480 ?Reset@?$TArray@UTFontTextureData@@@@QAEXXZ // FUNCTION: SHH360 0x82371780
template void TArray<TFontTextureData>::Reset();
// FUNCTION: SHH 0x10294540 ?Reset@?$TArray@UTXMLCharacter@@@@QAEXXZ // FUNCTION: SHH360 0x82371810
template void TArray<TXMLCharacter>::Reset();
// FUNCTION: SHH 0x10294600 ??$Add@PBUTXMLCharacter@@@?$TArray@UTXMLCharacter@@@@QAEXPBUTXMLCharacter@@0@Z // FUNCTION: SHH360 0x82373008
template void TArray<TXMLCharacter>::Add<TXMLCharacter const*>(TXMLCharacter const*, TXMLCharacter const*);
// FUNCTION: SHH 0x10294700 ?Reset@?$TArray@UTXMLFontTexture@@@@QAEXXZ // FUNCTION: SHH360 0x82373a90
template void TArray<TXMLFontTexture>::Reset();
// FUNCTION: SHH 0x102947c0 ??$Add@PBUTXMLFontTexture@@@?$TArray@UTXMLFontTexture@@@@QAEXPBUTXMLFontTexture@@0@Z // FUNCTION: SHH360 0x82377218
template void TArray<TXMLFontTexture>::Add<TXMLFontTexture const*>(TXMLFontTexture const*, TXMLFontTexture const*);
template TArray<TXMLFontGroup>& TArray<TXMLFontGroup>::operator=(TArray<TXMLFontGroup> const&);
template void TArray<TXMLFontGroup>::Reset();
template void TArray<TXMLFontGroup>::Add(TArray<TXMLFontGroup> const&);
template void TArray<TXMLFontGroup>::Add<TXMLFontGroup const*>(TXMLFontGroup const*, TXMLFontGroup const*);

// FUNCTION: SHH 0x10294a20 ?CreateInstance@?$TScriptDefTemplate@UICustomTextManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8236d838
// FUNCTION: SHH 0x10294ba0 ?GetTypeInfo@?$TScriptDefTemplate@UICustomTextManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8236f628
// FUNCTION: SHH 0x10294bd0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICustomTextManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823752b0
// FUNCTION: SHH 0x10294dc0 ?CreateInstance@?$TScriptDefTemplate@UICustomTextPoint@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8236d958
// FUNCTION: SHH 0x10294f40 ?GetTypeInfo@?$TScriptDefTemplate@UICustomTextPoint@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8236f660
// FUNCTION: SHH 0x10294f70 ?CreateDefaultInstance@?$TScriptDefTemplate@UICustomTextPoint@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8236f698

// Compiler-generated functions
// FUNCTION: SHH 0x10288970 ?IsTypeOf@IPoint@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8236f418
// FUNCTION: SHH 0x1028edd0 ??$UninitializedCopy@PAUTCharacterTextureData@@PAU1@@opt@@YAXPAUTCharacterTextureData@@00@Z // FUNCTION: SHH360 0x823720e0
// FUNCTION: SHH 0x1028f4c0 ??$UninitializedCopy@PAUTFontData@@PAU1@@opt@@YAXPAUTFontData@@00@Z // FUNCTION: SHH360 0x82376670
// FUNCTION: SHH 0x1028fcd0 ??$Move@PAUTFontTextureData@@PAU1@@opt@@YAXPAUTFontTextureData@@00@Z // FUNCTION: SHH360 0x82371558
// FUNCTION: SHH 0x1028ff80 ??$Move@PAUTCharacterTextureData@@PAU1@@opt@@YAXPAUTCharacterTextureData@@00@Z // FUNCTION: SHH360 0x82372208
// FUNCTION: SHH 0x10293620 ??$placement_new@UTFontTextureData@@U1@@@YAPAUTFontTextureData@@PAXABU0@@Z // FUNCTION: SHH360 0x8236e9c0
// FUNCTION: SHH 0x102936d0 ??$placement_new@UTCharacterTextureData@@U1@@@YAPAUTCharacterTextureData@@PAXABU0@@Z // FUNCTION: SHH360 0x8236fb68
// FUNCTION: SHH 0x10293820 ??$MoveOpt@PAUTFontData@@PAU1@@detail@opt@@YAXPAUTFontData@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x823763e8
// FUNCTION: SHH 0x10293b50 ??$UninitializedCopy@PAUTXMLCharacter@@PAU1@@opt@@YAXPAUTXMLCharacter@@00@Z // FUNCTION: SHH360 0x82371720
// FUNCTION: SHH 0x10293e50 ??$UninitializedCopy@PAUTXMLFontTexture@@PAU1@@opt@@YAXPAUTXMLFontTexture@@00@Z // FUNCTION: SHH360 0x82376448
// FUNCTION: SHH 0x10294000 ??$Add@PBUTXMLFontGroup@@@?$TArray@UTXMLFontGroup@@@@QAEXPBUTXMLFontGroup@@0@Z
// FUNCTION: SHH 0x10294040 ??$UninitializedCopy@PAUTXMLFontGroup@@PAU1@@opt@@YAXPAUTXMLFontGroup@@00@Z // FUNCTION: SHH360 0x82378aa0
// FUNCTION: SHH 0x10294640 ??$MoveOpt@PAUTXMLCharacter@@PAU1@@detail@opt@@YAXPAUTXMLCharacter@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8236fc78
// FUNCTION: SHH 0x10294800 ??$MoveOpt@PAUTXMLFontTexture@@PAU1@@detail@opt@@YAXPAUTXMLFontTexture@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82375ce8
// FUNCTION: SHH 0x10294910 ??$MoveOpt@PAUTXMLFontGroup@@PAU1@@detail@opt@@YAXPAUTXMLFontGroup@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x823786a0

// FUNCTION: SHH 0x1028d6a0 ??$Prop_AddGrpList__@UTCustomText@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCustomText@@@@FG0H@Z // FUNCTION: SHH360 0x82377d50

// FUNCTION: SHH 0x10294120 ??$Serialize@UTXMLFont@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823793c8
template void TXMLPropertyTextStreamWriter::Serialize<TXMLFont>(TXMLPropertyFormatter&, char const*, TXMLFont&, TArchive&);
// FUNCTION: SHH 0x1028cc50 ??$Res_DeserializeBinary@UTXMLFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82379a48
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLFont>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1028d170 ??$Res_DeserializeText@UTXMLFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82379e20
template void* TXMLDataLoader::Res_DeserializeText<TXMLFont>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1028f670 ??$XML_DeserializeBinary@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLFont@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82379720
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLFont>(TXMLFont&, TArchive&);
// FUNCTION: SHH 0x1028f8d0 ??$XML_DeserializeText@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLFont@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82379d58
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLFont>(char const*, TXMLFont&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x1028fa00 ??$XML_SerializeBinary@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLFont@@AAUTArchive@@@Z // FUNCTION: SHH360 0x823798a8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLFont>(TXMLFont&, TArchive&);
// FUNCTION: SHH 0x10290a10 ??$Serialize@UTXMLFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLFont@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82379548
template void TXMLPropertyFormatter::Serialize<TXMLFont>(char const*, TXMLFont&, TArchive&);
// FUNCTION: SHH 0x10290b70 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFontGroup@@@@H@Z // FUNCTION: SHH360 0x823792e8
template void TXMLPropertyFormatter::XML_ElementList<TXMLFontGroup>(char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10290ee0 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFontTexture@@@@H@Z // FUNCTION: SHH360 0x82377cb0
template void TXMLPropertyFormatter::XML_ElementList<TXMLFontTexture>(char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291250 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLCharacter@@@@H@Z // FUNCTION: SHH360 0x82375e50
template void TXMLPropertyFormatter::XML_ElementList<TXMLCharacter>(char const*, TArray<TXMLCharacter>&, int);
// FUNCTION: SHH 0x10293340 ??$XML_DeserializeText@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLFont@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82379988
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLFont>(char const*, TXMLFont&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x102942a0 ??$Deserialize@UTXMLFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLFont@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x823795f0
template void TXMLPropertyFormatter::Deserialize<TXMLFont>(char const*, TXMLFont&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1028a4f0 ??$XML_Deserialize@UTXMLFont@@@TXMLDataLoader@@SA_NPBDAAUTXMLFont@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82379f40
template bool TXMLDataLoader::XML_Deserialize<TXMLFont>(const char*, TXMLFont&, const TFileName&, bool);
// FUNCTION: SHH 0x1028cdf0 ??$XML_DeserializeDelegate@UTXMLFont@@@TXMLDataLoader@@SA_NPBDAAUTXMLFont@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x8236e3b0
template bool TXMLDataLoader::XML_DeserializeDelegate<TXMLFont>(const char*, TXMLFont&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x1028d330 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLFont@@@TXMLDataLoader@@SAXAAUTXMLFont@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82379b48
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TXMLFont>(TXMLFont&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x1028f220 ??$UninitializedCopy@PAUTCustomText@@PAU1@@opt@@YAXPAUTCustomText@@00@Z // FUNCTION: SHH360 0x82376e78
template void opt::UninitializedCopy<TCustomText*, TCustomText*>(TCustomText*, TCustomText*, TCustomText*);
// FUNCTION: SHH 0x10293750 ??$MoveOpt@PAUTCustomText@@PAU1@@detail@opt@@YAXPAUTCustomText@@00U?$IsPODTag@$0A@@01@@Z // Frame is 0x10 smaller than retail (TCustomText copy ctor declined inline). // FUNCTION: SHH360 0x82376970
template void opt::detail::MoveOpt<TCustomText*, TCustomText*>(TCustomText*, TCustomText*, TCustomText*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x10288790 ?BreakStrip@TRndImmStreamAPI@@QAEXXZ // FUNCTION: SHH360 0x8236d500

// FUNCTION: SHH 0x102879a0 static ValidateName // FUNCTION: SHH360 0x8236d008 static ValidateName

// FUNCTION: SHH360 0x8236d138 ??0TInstRenderDataDirection@@QAA@HABUTMatrix4@@@Z
// FUNCTION: SHH360 0x8236d198 ?GetRTTIName@TInstRenderDataDirection@@SAPBDXZ
// FUNCTION: SHH360 0x8236d1a8 ?GetTypeName@TInstRenderDataDirection@@UAAPBDXZ
// FUNCTION: SHH360 0x8236d1b8 ??1TInstRenderDataDirection@@UAA@XZ
// FUNCTION: SHH360 0x8236d1c8 ??_ETInstRenderDataDirection@@UAAPAXI@Z
// FUNCTION: SHH360 0x8236d228 ??0TInstRenderDataSprite@@QAA@ABUTString@@M@Z
// FUNCTION: SHH360 0x8236d288 ?GetRTTIName@TInstRenderDataSprite@@SAPBDXZ
// FUNCTION: SHH360 0x8236d298 ?GetTypeName@TInstRenderDataSprite@@UAAPBDXZ
// FUNCTION: SHH360 0x8236d2a8 ??1TInstRenderDataSprite@@UAA@XZ
// FUNCTION: SHH360 0x8236d2f0 ??_ETInstRenderDataSprite@@UAAPAXI@Z
// FUNCTION: SHH360 0x8236d3c8 ?GetRTTIName@TInstRenderDataBox@@SAPBDXZ
// FUNCTION: SHH360 0x8236d3d8 ?GetTypeName@TInstRenderDataBox@@UAAPBDXZ
// FUNCTION: SHH360 0x8236d3e8 ??1TInstRenderDataBox@@UAA@XZ
// FUNCTION: SHH360 0x8236d3f8 ??_GTInstRenderDataBox@@UAAPAXI@Z
// FUNCTION: SHH360 0x8236d460 ?GetRTTIName@ICustomTextPoint@@SAPBDXZ
// FUNCTION: SHH360 0x8236d610 ?GetInterface@TParticleSynthInterface@@SAPAU1@XZ
// FUNCTION: SHH360 0x8236d628 ??1?$TScriptDefTemplate@UICustomTextManager@@@@UAA@XZ
// FUNCTION: SHH360 0x8236d698 ??1?$TScriptDefTemplate@UICustomTextPoint@@@@UAA@XZ
// FUNCTION: SHH360 0x8236d7c0 ??9?$TResource@UTRndTexture@@@@QBA_NABU0@@Z
// FUNCTION: SHH360 0x8236d7e0 ??0?$TScriptDefTemplate@UICustomTextManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x8236d828 ?GetRTTIName@ICustomTextManager@@SAPBDXZ
// FUNCTION: SHH360 0x8236d910 ??0?$TScriptDefTemplate@UICustomTextPoint@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x8236dad0 ??0?$IInstancePtr@UIInstance@@@@QAA@PAUIInstance@@@Z
// FUNCTION: SHH360 0x8236db28 ??0?$IInstancePtr@UIInstance@@@@QAA@XZ
// FUNCTION: SHH360 0x8236db38 ??1?$IInstancePtr@UIInstance@@@@QAA@XZ
// FUNCTION: SHH360 0x8236db40 ??4?$IInstancePtr@UIInstance@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8236db50 ??0?$IInstancePtr@UIObject@@@@QAA@H@Z
// FUNCTION: SHH360 0x8236dbd0 ?Length@?$TArray@UTFontTextureData@@@@QBAHXZ
// FUNCTION: SHH360 0x8236dc50 ?Length@?$TArray@UTCharacterTextureData@@@@QBAHXZ
// FUNCTION: SHH360 0x8236dcd0 ?Length@?$TArray@UTCustomText@@@@QBAHXZ
// FUNCTION: SHH360 0x8236dd50 ?Length@?$TArray@UTFontData@@@@QBAHXZ
// FUNCTION: SHH360 0x8236dd58 ?Length@?$TArray@UTXMLCharacter@@@@QBAHXZ
// FUNCTION: SHH360 0x8236dd60 ?Length@?$TArray@UTXMLFontTexture@@@@QBAHXZ
// FUNCTION: SHH360 0x8236dd68 ??0?$TArray@UTXMLFontGroup@@@@QAA@XZ
// FUNCTION: SHH360 0x8236dde0 ?Length@?$TArray@UTXMLFontGroup@@@@QBAHXZ
// FUNCTION: SHH360 0x8236dde8 ??$?0UIObject@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH360 0x8236ddf8 ??$?4UICustomTextPoint@@@?$IInstancePtr@UIObject@@@@QAAAAU0@PAUICustomTextPoint@@@Z
// FUNCTION: SHH360 0x8236de50 ??0TFontTextureData@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x8236dea8 ?IsPtrType@?$type_utils@UTFontTextureData@@@@SA_NXZ
// FUNCTION: SHH360 0x8236deb0 ?IsInGlobalHeap@?$type_utils@UTFontTextureData@@@@SA_NABUTFontTextureData@@@Z
// FUNCTION: SHH360 0x8236deb8 ?IsPtrType@?$type_utils@UTCharacterTextureData@@@@SA_NXZ
// FUNCTION: SHH360 0x8236dec0 ?IsInGlobalHeap@?$type_utils@UTCharacterTextureData@@@@SA_NABUTCharacterTextureData@@@Z
// FUNCTION: SHH360 0x8236dec8 ?IsPtrType@?$type_utils@UTCustomText@@@@SA_NXZ
// FUNCTION: SHH360 0x8236ded0 ?IsInGlobalHeap@?$type_utils@UTCustomText@@@@SA_NABUTCustomText@@@Z
// FUNCTION: SHH360 0x8236ded8 ?IsPtrType@?$type_utils@UTFontData@@@@SA_NXZ
// FUNCTION: SHH360 0x8236dee0 ?IsInGlobalHeap@?$type_utils@UTFontData@@@@SA_NABUTFontData@@@Z
// FUNCTION: SHH360 0x8236dee8 ?Begin@?$TArray@UTFontTextureData@@@@QAAPAUTFontTextureData@@XZ
// FUNCTION: SHH360 0x8236def0 ?End@?$TArray@UTFontTextureData@@@@QAAPAUTFontTextureData@@XZ
// FUNCTION: SHH360 0x8236df90 ?Begin@?$TArray@UTCharacterTextureData@@@@QAAPAUTCharacterTextureData@@XZ
// FUNCTION: SHH360 0x8236df98 ?End@?$TArray@UTCharacterTextureData@@@@QAAPAUTCharacterTextureData@@XZ
// FUNCTION: SHH360 0x8236e038 ?Begin@?$TArray@UTCustomText@@@@QAAPAUTCustomText@@XZ
// FUNCTION: SHH360 0x8236e040 ?End@?$TArray@UTCustomText@@@@QAAPAUTCustomText@@XZ
// FUNCTION: SHH360 0x8236e0e0 ?Begin@?$TArray@UTFontData@@@@QAAPAUTFontData@@XZ
// FUNCTION: SHH360 0x8236e0e8 ?End@?$TArray@UTFontData@@@@QAAPAUTFontData@@XZ
// FUNCTION: SHH360 0x8236e188 ?Begin@?$TArray@UTXMLCharacter@@@@QAAPAUTXMLCharacter@@XZ
// FUNCTION: SHH360 0x8236e190 ?End@?$TArray@UTXMLCharacter@@@@QAAPAUTXMLCharacter@@XZ
// FUNCTION: SHH360 0x8236e240 ?Begin@?$TArray@UTXMLFontTexture@@@@QAAPAUTXMLFontTexture@@XZ
// FUNCTION: SHH360 0x8236e248 ?End@?$TArray@UTXMLFontTexture@@@@QAAPAUTXMLFontTexture@@XZ
// FUNCTION: SHH360 0x8236e2f8 ?Begin@?$TArray@UTXMLFontGroup@@@@QAAPAUTXMLFontGroup@@XZ
// FUNCTION: SHH360 0x8236e300 ?End@?$TArray@UTXMLFontGroup@@@@QAAPAUTXMLFontGroup@@XZ
// FUNCTION: SHH360 0x8236e510 ??0TXMLCharacter@@QAA@XZ
// FUNCTION: SHH360 0x8236e598 ??$DestroyOpt@PAUTCharacterTextureData@@@detail@opt@@YAXPAUTCharacterTextureData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8236e768 ??_GTFontTextureData@@QAAPAXI@Z
// FUNCTION: SHH360 0x8236e818 ??_GTXMLCharacter@@QAAPAXI@Z
// FUNCTION: SHH360 0x8236e868 ?Begin@?$TArray@UTFontTextureData@@@@QBAPBUTFontTextureData@@XZ
// FUNCTION: SHH360 0x8236e870 ?End@?$TArray@UTFontTextureData@@@@QBAPBUTFontTextureData@@XZ
// FUNCTION: SHH360 0x8236e888 ?Begin@?$TArray@UTCharacterTextureData@@@@QBAPBUTCharacterTextureData@@XZ
// FUNCTION: SHH360 0x8236e890 ?End@?$TArray@UTCharacterTextureData@@@@QBAPBUTCharacterTextureData@@XZ
// FUNCTION: SHH360 0x8236e8a8 ?Back@?$TArray@UTXMLCharacter@@@@QAAAAUTXMLCharacter@@XZ
// FUNCTION: SHH360 0x8236e8b8 ?Back@?$TArray@UTXMLFontTexture@@@@QAAAAUTXMLFontTexture@@XZ
// FUNCTION: SHH360 0x8236e8c8 ?Back@?$TArray@UTXMLFontGroup@@@@QAAAAUTXMLFontGroup@@XZ
// FUNCTION: SHH360 0x8236e8d8 ??4TFontTextureData@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8236e990 ?IsPtrType@?$type_utils@UTXMLCharacter@@@@SA_NXZ
// FUNCTION: SHH360 0x8236e998 ?IsInGlobalHeap@?$type_utils@UTXMLCharacter@@@@SA_NABUTXMLCharacter@@@Z
// FUNCTION: SHH360 0x8236e9a0 ?IsPtrType@?$type_utils@UTXMLFontTexture@@@@SA_NXZ
// FUNCTION: SHH360 0x8236e9a8 ?IsInGlobalHeap@?$type_utils@UTXMLFontTexture@@@@SA_NABUTXMLFontTexture@@@Z
// FUNCTION: SHH360 0x8236e9b0 ?IsPtrType@?$type_utils@UTXMLFontGroup@@@@SA_NXZ
// FUNCTION: SHH360 0x8236e9b8 ?IsInGlobalHeap@?$type_utils@UTXMLFontGroup@@@@SA_NABUTXMLFontGroup@@@Z
// FUNCTION: SHH360 0x8236eab8 ??$Serialize@UTXMLFont@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8236ead0 ?Begin@?$TArray@UTXMLCharacter@@@@QBAPBUTXMLCharacter@@XZ
// FUNCTION: SHH360 0x8236ead8 ?End@?$TArray@UTXMLCharacter@@@@QBAPBUTXMLCharacter@@XZ
// FUNCTION: SHH360 0x8236eaf8 ?Begin@?$TArray@UTXMLFontTexture@@@@QBAPBUTXMLFontTexture@@XZ
// FUNCTION: SHH360 0x8236eb00 ?End@?$TArray@UTXMLFontTexture@@@@QBAPBUTXMLFontTexture@@XZ
// FUNCTION: SHH360 0x8236eb20 ??$Deserialize@UTXMLFont@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8236eb38 ??$Deserialize@UTXMLFont@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8236eb50 ??$Deserialize@UTXMLFont@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8236eb68 ??$placement_new@UTXMLCharacter@@U1@@@YAPAUTXMLCharacter@@PAXABU0@@Z
// FUNCTION: SHH360 0x8236ebd8 ??0TRGB@@QAA@ABUTColor@@@Z
// FUNCTION: SHH360 0x8236ec38 ?GetRTTI@TInstRenderDataDirection@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236ec70 ?GetTypeInfo@TInstRenderDataDirection@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236eca8 ?IsTypeOf@TInstRenderDataDirection@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x8236ed38 ?GetParentTypeInfo@TInstRenderDataDirection@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236ed70 ?GetRTTI@TInstRenderDataSprite@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236eda8 ?GetTypeInfo@TInstRenderDataSprite@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236ede0 ?IsTypeOf@TInstRenderDataSprite@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x8236ee70 ?GetParentTypeInfo@TInstRenderDataSprite@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236eea8 ?GetRTTI@TInstRenderDataBox@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236eee0 ?GetTypeInfo@TInstRenderDataBox@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236ef18 ?IsTypeOf@TInstRenderDataBox@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x8236efa8 ?GetParentTypeInfo@TInstRenderDataBox@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236f0b0 ?GetRTTIName@TInstRenderDataLink@@SAPBDXZ
// FUNCTION: SHH360 0x8236f0d0 ?GetRTTI@TInstRenderDataLink@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236f208 ??1TInstRenderDataLink@@UAA@XZ
// FUNCTION: SHH360 0x8236f218 ??_GTInstRenderDataLink@@UAAPAXI@Z
// FUNCTION: SHH360 0x8236f278 ?GetRTTI@ICustomTextPoint@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236f2b0 ?GetRTTI@ICustomTextManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236f2e8 ??0TCharacterTextureData@@QAA@XZ
// FUNCTION: SHH360 0x8236f3b8 ?GetRTTIName@IPoint@@SAPBDXZ
// FUNCTION: SHH360 0x8236f3e0 ?GetRTTI@IPoint@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236f5f0 ??0TFontTextureData@@QAA@XZ
// FUNCTION: SHH360 0x8236f790 ??A?$TArray@UTFontTextureData@@@@QAAAAUTFontTextureData@@H@Z
// FUNCTION: SHH360 0x8236f798 ??A?$TArray@UTCharacterTextureData@@@@QAAAAUTCharacterTextureData@@H@Z
// FUNCTION: SHH360 0x8236f7a0 ?IsEmpty@?$TArray@UTCustomText@@@@QBA_NXZ
// FUNCTION: SHH360 0x8236f7c0 ??A?$TArray@UTCustomText@@@@QAAAAUTCustomText@@H@Z
// FUNCTION: SHH360 0x8236f7c8 ?IsEmpty@?$TArray@UTFontData@@@@QBA_NXZ
// FUNCTION: SHH360 0x8236f7e8 ??A?$TArray@UTFontData@@@@QAAAAUTFontData@@H@Z
// FUNCTION: SHH360 0x8236f7f0 ?IsEmpty@?$TArray@PBD@@QBA_NXZ
// FUNCTION: SHH360 0x8236f810 ??A?$TArray@UTXMLCharacter@@@@QAAAAUTXMLCharacter@@H@Z
// FUNCTION: SHH360 0x8236f818 ??A?$TArray@UTXMLFontTexture@@@@QAAAAUTXMLFontTexture@@H@Z
// FUNCTION: SHH360 0x8236f820 ??A?$TArray@UTXMLFontGroup@@@@QAAAAUTXMLFontGroup@@H@Z
// FUNCTION: SHH360 0x8236f8b8 ??$Destroy@PAUTCharacterTextureData@@@opt@@YAXPAUTCharacterTextureData@@0@Z
// FUNCTION: SHH360 0x8236f8c0 ??$DestroyOpt@PAUTFontTextureData@@@detail@opt@@YAXPAUTFontTextureData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8236f910 ??$DestroyOpt@PAUTXMLCharacter@@@detail@opt@@YAXPAUTXMLCharacter@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8236f960 ??$UninitializedCopyOpt@PAUTFontTextureData@@PAU1@@detail@opt@@YAXPAUTFontTextureData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8236faf8 ??$MoveOpt@PAUTFontTextureData@@PAU1@@detail@opt@@YAXPAUTFontTextureData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8236fc08 ??$UninitializedCopyOpt@PAUTXMLCharacter@@PAU1@@detail@opt@@YAXPAUTXMLCharacter@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82371448 ??$UninitializedCopy@PAUTFontTextureData@@PAU1@@opt@@YAXPAUTFontTextureData@@00@Z
// FUNCTION: SHH360 0x82371588 ??$UninitializedCopyOpt@PAUTCharacterTextureData@@PAU1@@detail@opt@@YAXPAUTCharacterTextureData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823716d8 ??$MoveOpt@PAUTCharacterTextureData@@PAU1@@detail@opt@@YAXPAUTCharacterTextureData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82371750 ??$Move@PAUTXMLCharacter@@PAU1@@opt@@YAXPAUTXMLCharacter@@00@Z
// FUNCTION: SHH360 0x82371f40 ??0TXMLFontTexture@@QAA@XZ
// FUNCTION: SHH360 0x82372120 ??_GTCustomText@@QAAPAXI@Z
// FUNCTION: SHH360 0x82372190 ??_GTXMLFontTexture@@QAAPAXI@Z
// FUNCTION: SHH360 0x823721f0 ?Reserve@?$TArray@UTFontTextureData@@@@QAAXH@Z
// FUNCTION: SHH360 0x82372698 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x823726f0 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x82372908 ?GetRTTIName@?$TProperty_GroupList@UTCustomText@@@@SAPBDXZ
// FUNCTION: SHH360 0x82372998 ?GetRTTI@?$TProperty_GroupList@UTCustomText@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82372c90 ??$DestroyOpt@PAUTCustomText@@@detail@opt@@YAXPAUTCustomText@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82372e20 ?Reserve@?$TArray@UTXMLCharacter@@@@QAAXH@Z
// FUNCTION: SHH360 0x82372e38 ??$DestroyOpt@PAUTXMLFontTexture@@@detail@opt@@YAXPAUTXMLFontTexture@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82372e90 ??_GTFontData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82372ef0 ?Reserve@?$TArray@UTCharacterTextureData@@@@QAAXH@Z
// FUNCTION: SHH360 0x82373568 ??0?$TProperty_GroupList@UTCustomText@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82373908 ??0?$TProperty_GroupList@UTCustomText@@@@QAA@XZ
// FUNCTION: SHH360 0x82373948 ??$DestroyOpt@PAUTFontData@@@detail@opt@@YAXPAUTFontData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823739a0 ?AddAndGet@?$TArray@UTXMLCharacter@@@@QAAAAUTXMLCharacter@@ABU2@@Z
// FUNCTION: SHH360 0x82374110 ??0TXMLFontGroup@@QAA@XZ
// FUNCTION: SHH360 0x82374298 ??_GTXMLFontGroup@@QAAPAXI@Z
// FUNCTION: SHH360 0x82374ee8 ??$XML_SerializationDelegate@UTXMLCharacter@@@@YAXAAUTXMLCharacter@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82374ef0 ??$DestroyOpt@PAUTXMLFontGroup@@@detail@opt@@YAXPAUTXMLFontGroup@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82374f48 ??0TXMLFontTexture@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82375038 ??4TXMLFontTexture@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82375080 ??$placement_new@UTXMLFontTexture@@U1@@@YAPAUTXMLFontTexture@@PAXABU0@@Z
// FUNCTION: SHH360 0x82375898 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z
// FUNCTION: SHH360 0x82375bf0 ??$placement_new@UTFontData@@U1@@@YAPAUTFontData@@PAXABU0@@Z
// FUNCTION: SHH360 0x82375c08 ??$UninitializedCopyOpt@PAUTXMLFontTexture@@PAU1@@detail@opt@@YAXPAUTXMLFontTexture@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82376380 ??$UninitializedCopyOpt@PAUTFontData@@PAU1@@detail@opt@@YAXPAUTFontData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823763d0 ??$placement_new@UTCustomText@@U1@@@YAPAUTCustomText@@PAXABU0@@Z
// FUNCTION: SHH360 0x82376478 ??$Move@PAUTXMLFontTexture@@PAU1@@opt@@YAXPAUTXMLFontTexture@@00@Z
// FUNCTION: SHH360 0x823764a8 ?XML_Serialize@TXMLFontTexture@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82376510 ??0TXMLFont@@QAA@XZ
// FUNCTION: SHH360 0x823766c0 ??$XML_SerializationDelegate@UTXMLFontTexture@@@@YAXAAUTXMLFontTexture@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82376728 ??$UninitializedCopyOpt@PAUTCustomText@@PAU1@@detail@opt@@YAXPAUTCustomText@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82376778 ??$Move@PAUTFontData@@PAU1@@opt@@YAXPAUTFontData@@00@Z
// FUNCTION: SHH360 0x823770e8 ?Reserve@?$TArray@UTXMLFontTexture@@@@QAAXH@Z
// FUNCTION: SHH360 0x82377100 ??$Move@PAUTCustomText@@PAU1@@opt@@YAXPAUTCustomText@@00@Z
// FUNCTION: SHH360 0x82377628 ?AddAndGet@?$TArray@UTXMLFontTexture@@@@QAAAAUTXMLFontTexture@@ABU2@@Z
// FUNCTION: SHH360 0x82378128 ??0TXMLFontGroup@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82378190 ??4TXMLFontGroup@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x823781d8 ??$placement_new@UTXMLFontGroup@@U1@@@YAPAUTXMLFontGroup@@PAXABU0@@Z
// FUNCTION: SHH360 0x823781f0 ?XML_Serialize@TXMLFontGroup@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82378460 ??$Prop_AddGrpList_@UTCustomText@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTCustomText@@@@FG0H@Z
// FUNCTION: SHH360 0x82378468 ??$XML_SerializationDelegate@UTXMLFontGroup@@@@YAXAAUTXMLFontGroup@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823785c0 ??$UninitializedCopyOpt@PAUTXMLFontGroup@@PAU1@@detail@opt@@YAXPAUTXMLFontGroup@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82378ad0 ??$Move@PAUTXMLFontGroup@@PAU1@@opt@@YAXPAUTXMLFontGroup@@00@Z
// FUNCTION: SHH360 0x82378e70 ?Reserve@?$TArray@UTXMLFontGroup@@@@QAAXH@Z
// FUNCTION: SHH360 0x823790f0 ?AddAndGet@?$TArray@UTXMLFontGroup@@@@QAAAAUTXMLFontGroup@@ABU2@@Z
// FUNCTION: SHH360 0x82379388 ?XML_Serialize@TXMLFont@@QAAXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x823793a8 ??$Serialize@UTXMLFont@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823794b0 ??$Serialize@UTXMLFont@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x823794d0 ??$Deserialize@UTXMLFont@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82370f78 ?SlayEd_Init@ICustomTextManager@@QAAXXZ
// FUNCTION: SHH360 0x82373048 ?SlayEd_QueryDrawInfo@ICustomTextPoint@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z
// FUNCTION: SHH360 0x82373258 ?SlayEd_QueryDrawInfo@ICustomTextManager@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z
// FUNCTION: SHH360 0x8236d558 ?SetPosition@TRndImmStreamAPI@@QAAXABUTVector@@@Z

// FUNCTION: SHH360 0x8318d7e8 static ??__E__s_ICustomTextManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318d858 static ??__E__s_ICustomTextPointScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318d8c8 static ??__Eg_FontNameMessages@@YAXXZ
// FUNCTION: SHH360 0x832de010 static ??__F__s_ICustomTextManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de020 static ??__F__s_ICustomTextPointScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de030 static ??__Fg_FontNameMessages@@YAXXZ
