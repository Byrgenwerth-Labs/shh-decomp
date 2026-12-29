#include "RndFont.h"
#include "StdAssert.h"
#include "../Geometry/RndIMM.h"
#include "../material/RndTexture.h"
#include "StdDynArray.hpp"
#include "../material/RndMaterial_IMM.h"
#include "StdAlg.h"
namespace
{
	struct TUnicodeMapRec
	{
		unsigned short unicode;
		unsigned short index;
		TUnicodeMapRec(unsigned short unicode, unsigned short index) : unicode(unicode), index(index) {} // FUNCTION: SHH360 0x8281aa90
		bool operator<(const TUnicodeMapRec& other) const { return unicode < other.unicode; }
	};
	struct TUnicodeMapFactory
	{
		~TUnicodeMapFactory();
		const TRndFont::TUnicodeMap* CreateUnicodeMap(int numChars);
		const TRndFont::TUnicodeMap* CreateUnicodeMap(const unsigned short* map, int numChars);
		void DestroyUnicodeMap(const TRndFont::TUnicodeMap* p);
	private:
		TArray<TRndFont::TUnicodeMap*> m_maps;
	};
// flags-x360: /D RND_HINT_INTERNAL /D RND_HINT_OVERRIDE_INTERNAL /GS-
	// GLOBAL: SHH 0x11dfc7dc
	TUnicodeMapFactory* gpUnicodeMapFactory;

	enum { DEFAULT_FONT_NUM_CHARS = 160, DEFAULT_FONT_CHAR_WIDTH = 15,
		DEFAULT_FONT_CHAR_HEIGHT = 24, DEFAULT_FONT_CHARS_PER_LINE = 16 };
	enum { FONT_PRIMITIVE = 0x41, FONT_VERTICES_PER_GLYPH = 4, FONT_VERTEX_COMPONENTS = 3 };
}
#include "StdTextReader.h"
#include "../VisualHints/RndVisualHint.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../Scene/RndCamera.hpp"
struct TRndFont::TUnicodeMap
{
	bool InitASCIIMap(unsigned char (&asciiMap)[128]) const;
	int Lookup(unsigned short c) const;
	TArray<TUnicodeMapRec> m_map;
	int m_refCounter;
	TUnicodeMap(int numChars);
	TUnicodeMap(const unsigned short*, int);
private:
	void RemapLowerToUpperCase();
};
// GLOBAL: SHH 0x11dfc7d0
TRndFont* TRndFont::s_defaultFont;
// GLOBAL: SHH 0x11dfc7d4
TRndFont* TRndFont::s_currentFont;
// GLOBAL: SHH 0x11dfc7e0
TArray<TRndFont*> TRndFont::s_fonts;
// GLOBAL: SHH 0x11dfc800
TResource<TRndMaterial> TRndFont::s_pMaterial;
// GLOBAL: SHH 0x11900774
int TRndFont::s_currentRenderList = -1;
TRndFont* TRndFont::s_lastFont;
inline bool TRndFont::TUnicodeMap::InitASCIIMap(unsigned char (&asciiMap)[128]) const // FUNCTION: SHH 0x10fdee00 // FUNCTION: SHH360 0x8281e9e8
{
	std::fill(asciiMap, asciiMap + TRndFont::m_asciiMapSize, 0);
	int count = 0;
	for (int recIdx = 0, nChars = m_map.Length(); recIdx < nChars; ++recIdx)
	{
		const TUnicodeMapRec& rec = m_map[recIdx];
		if (rec.unicode < TRndFont::m_asciiMapSize)
		{
			unsigned short i = rec.index;
			ASSERT(i<TRndFont::m_asciiMapSize && i<256);
			asciiMap[rec.unicode] = static_cast<unsigned char>(i);
			++count;
		}
	}
	return count == m_map.Length();
}


inline int TRndFont::TUnicodeMap::Lookup(unsigned short c) const // FUNCTION: SHH 0x10fded20 // FUNCTION: SHH360 0x8281f0c0
{
	const TUnicodeMapRec* i = std::lower_bound(m_map.Begin(), m_map.End(), TUnicodeMapRec(c, 0));
	if (m_map.End() != i && i->unicode == c)
		return i->index;
	else
		return 0;
}






inline TRndFont::TUnicodeMap::TUnicodeMap(int numChars) // FUNCTION: SHH 0x10fdf110 // FUNCTION: SHH360 0x82824718
{
	m_refCounter = 1;
	m_map.Reserve(numChars);
	for (int i = 0, c = ' '; i != numChars; ++i, ++c)
		m_map.Add(TUnicodeMapRec(static_cast<unsigned short>(c), static_cast<unsigned short>(i)));
	RemapLowerToUpperCase();
}










inline void TRndFont::TUnicodeMap::RemapLowerToUpperCase() // FUNCTION: SHH 0x10fdf220 // FUNCTION: SHH360 0x82824510
{
	static const unsigned short s_pRemap[][2] =
	{
		{ L'a', L'A' }, { L'b', L'B' }, { L'c', L'C' }, { L'd', L'D' },
		{ L'e', L'E' }, { L'f', L'F' }, { L'g', L'G' }, { L'h', L'H' },
		{ L'i', L'I' }, { L'j', L'J' }, { L'k', L'K' }, { L'l', L'L' },
		{ L'm', L'M' }, { L'n', L'N' }, { L'o', L'O' }, { L'p', L'P' },
		{ L'q', L'Q' }, { L'r', L'R' }, { L's', L'S' }, { L't', L'T' },
		{ L'u', L'U' }, { L'v', L'V' }, { L'w', L'W' }, { L'x', L'X' },
		{ 0x0079, 0x0059 }, { 0x007a, 0x005a }, { 0x00e0, 0x00c0 }, { 0x00e1, 0x00c1 },
		{ 0x00e2, 0x00c2 }, { 0x00e3, 0x00c3 }, { 0x00e4, 0x00c4 }, { 0x00e8, 0x00c8 },
		{ 0x00e9, 0x00c9 }, { 0x00ea, 0x00ca }, { 0x00eb, 0x00cb }, { 0x00ec, 0x00cc },
		{ 0x00ed, 0x00cd }, { 0x00ee, 0x00ce }, { 0x00ef, 0x00cf }, { 0x00f2, 0x00d2 },
		{ 0x00f3, 0x00d3 }, { 0x00f4, 0x00d4 }, { 0x00f5, 0x00d5 }, { 0x00f6, 0x00d6 },
		{ 0x00f9, 0x00d9 }, { 0x00fa, 0x00da }, { 0x00fb, 0x00db }, { 0x00fc, 0x00dc },
		{ 0x00e7, 0x00c7 }, { 0x00f1, 0x00d1 }, { 0x0092, 0x0027 }, { 0x00b0, 0x00ba },
	};
	TArray<TUnicodeMapRec> lowercaseRemap;
	lowercaseRemap.Reserve(m_map.Length());
	for (int i = 0; i < static_cast<int>(sizeof(s_pRemap) / sizeof(s_pRemap[0])); ++i)
	{
		const unsigned short remapFrom = s_pRemap[i][0];
		if (!Lookup(remapFrom))
		{
			const unsigned short remapTo = s_pRemap[i][1];
			if (const int remapToIndex = Lookup(remapTo))
				lowercaseRemap.Push(TUnicodeMapRec(remapFrom, static_cast<unsigned short>(remapToIndex)));
		}
	}
	m_map.Reserve(m_map.Length() + lowercaseRemap.Length());
	Std::Copy(lowercaseRemap.Begin(), lowercaseRemap.End(), Std::Inserter(m_map, m_map.End()));
	Std::Sort(m_map.Begin(), m_map.End());
}






















inline const TRndFont::TUnicodeMap* TUnicodeMapFactory::CreateUnicodeMap(int numChars) // FUNCTION: SHH 0x10fdef60 // FUNCTION: SHH360 0x828247b8
{
	for (int i = 0, end = m_maps.Length(); i != end; ++i)
	{
		TRndFont::TUnicodeMap& map = *m_maps.At(i);
		const TArray<TUnicodeMapRec>& m = map.m_map;
		if (m.Length() != numChars)
			continue;

		int j;
		for (j = 0; j < numChars; ++j)
		{
			const TUnicodeMapRec& r = m[i]; // The original tests the map index in each iteration.
			if (r.unicode != j + ' ')
				break;
		}
		if (j != numChars)
			continue;
		++map.m_refCounter;
		return &map;
	}
	TRndFont::TUnicodeMap* newMap = new TRndFont::TUnicodeMap(numChars);
	m_maps.Add(newMap);
	return newMap;
}




inline void TUnicodeMapFactory::DestroyUnicodeMap(const TRndFont::TUnicodeMap* p) // FUNCTION: SHH 0x10fdf600 // FUNCTION: SHH360 0x8281f230
{
	for (TRndFont::TUnicodeMap** i = m_maps.Begin(), **end = m_maps.End(); i != end; ++i)
	{
		TRndFont::TUnicodeMap* map = *i;
		if (p == map)
		{
			if (--map->m_refCounter == 0)
			{
				delete map;
				m_maps.Erase(i);
			}
			return;
		}
	}




















	ASSERT(0);
}

inline TUnicodeMapFactory::~TUnicodeMapFactory() // FUNCTION: SHH 0x10fdf740 // FUNCTION: SHH360 0x8281f138
{
	for (TRndFont::TUnicodeMap** p = m_maps.Begin(), **end = m_maps.End(); p != end; ++p)
		delete *p;
}




TRndFont::TNormalizedCharCoords::TNormalizedCharCoords(const TCharCoords& c, int imageWidth, int imageHeight) // FUNCTION: SHH 0x10fdc480 // FUNCTION: SHH360 0x8281aab8
{
	coords[0] = (static_cast<float>(c[0]) + 0.5f) / static_cast<float>(imageWidth);
	coords[1] = (static_cast<float>(c[1]) + 0.5f) / static_cast<float>(imageHeight);
	coords[2] = (static_cast<float>(c[2]) + 1.5f) / static_cast<float>(imageWidth);
	coords[3] = (static_cast<float>(c[3]) + 1.5f) / static_cast<float>(imageHeight);
	ASSERT(coords[0]>=0.0f && coords[0]<1.004f);
	ASSERT(coords[1]>=0.0f && coords[1]<1.004f);
	ASSERT(coords[2]>=0.0f && coords[2]<1.004f);
	ASSERT(coords[3]>=0.0f && coords[3]<1.004f);
}


int TRndFont::UnicodeCharLookup(unsigned short c) const // FUNCTION: SHH 0x10fdc6b0 // FUNCTION: SHH360 0x8281f2c8
{
	if (m_unicodeMap)
		return m_unicodeMap->Lookup(c);
	return 0;
}



void TRndFont::Set(TResource<TRndTexture>& pTexture, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, int numCharsPerLine) // FUNCTION: SHH 0x10fdc6e0 // FUNCTION: SHH360 0x82824950
{
	if (!pTexture.IsPtrValid())
		return;
	m_pTexture = pTexture;
	m_Kerning = kerning;
	m_MasterScale = masterScale;
	m_charWidth = charWidth;
	m_charHeight = charHeight;
	m_id = id;
	m_unicodeMap = gpUnicodeMapFactory->CreateUnicodeMap(numChars);
	m_naturalCharWidths.Reserve(numChars);
	m_normalizedCharCoords.Reserve(numChars);
	int i = 0;
	unsigned short c = ' '; // Retail increments the character code while indexing the atlas by i.
	int height = pTexture->Height();
	int width = pTexture->Width();
	for (int h = 0; h < height; h += charHeight)
	{
		for (int w = 0, nc = 0; i != numChars && nc != numCharsPerLine; w += charWidth, ++nc, ++i, ++c)
		{
			m_normalizedCharCoords.Add(TNormalizedCharCoords(TCharCoords(w, h, w + charWidth - 1, h + charHeight - 1), width, height));

			m_naturalCharWidths.Add(static_cast<char>(charWidth));
		}
	}
	if (m_unicodeMap->InitASCIIMap(m_asciiMap))
	{
		gpUnicodeMapFactory->DestroyUnicodeMap(m_unicodeMap);
		m_unicodeMap = 0;
	}
	s_fonts.Add(this);
}



void TRndFont::Set(TResource<TRndTexture>& pTexture, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, TCharCoords* characterUV, const unsigned short* characterMap) // FUNCTION: SHH 0x10fdc970 // FUNCTION: SHH360 0x82824b08
{
	if (!m_pTexture.IsPtrValid()) // Retail tests the current texture before assigning the supplied one.
		return;
	m_pTexture = pTexture;
	m_Kerning = kerning;
	m_MasterScale = masterScale;
	m_charWidth = charWidth;
	m_charHeight = charHeight;
	m_id = id;
	m_unicodeMap = gpUnicodeMapFactory->CreateUnicodeMap(numChars);
	m_naturalCharWidths.Reserve(numChars);
	m_normalizedCharCoords.Reserve(numChars);
	int i = 0;
	int c = ' '; // Retail increments the character code while indexing the imported coordinates by i.
	int width = pTexture->Width();
	int height = pTexture->Height();
	for (; i != numChars; ++i, ++c)
	{
		const TCharCoords& uv = characterUV[i];
		m_normalizedCharCoords.Add(TNormalizedCharCoords(uv, width, height));
		m_naturalCharWidths.Add(static_cast<char>(uv[2] - uv[0] + 1));
	}
	if (m_unicodeMap->InitASCIIMap(m_asciiMap))
	{
		gpUnicodeMapFactory->DestroyUnicodeMap(m_unicodeMap);
		m_unicodeMap = 0;
	}
	s_fonts.Add(this);
}

TRndFont::~TRndFont() // FUNCTION: SHH 0x10fdcbb0 // FUNCTION: SHH360 0x8281f2e0
{
	if (m_unicodeMap)
		gpUnicodeMapFactory->DestroyUnicodeMap(m_unicodeMap);
	s_fonts.Erase(std::find(s_fonts.Begin(), s_fonts.End(), this));

}



inline void TRndFont::CreateFontMaterial() // FUNCTION: SHH 0x10fdf830 // FUNCTION: SHH360 0x8281c520
{
	if (!s_pMaterial.IsPtrValid())
	{
		s_pMaterial.Allocate(new TRndMaterial_IMM, RESOURCETYPE_MATERIAL);

		s_pMaterial->SetNumTextures(1);
		s_pMaterial->SetTexture(0, TRndTexture::CreateFromAsset("white"));
		s_pMaterial->m_alphaTestThreshold = 0.0f;
		s_pMaterial->m_alphaTestMode = RND_ALPHATEST_GREATER;
		s_pMaterial->m_zTest = false;
		s_pMaterial->m_zWrite = false;
		s_pMaterial->m_backfaceCull = false;
		s_pMaterial->m_finalBlendMode = RND_FINALBLEND_ALPHA;
	}
}






void TRndFont::Init() // FUNCTION: SHH 0x10fdccd0 // FUNCTION: SHH360 0x82825f48
{
	gpUnicodeMapFactory = new TUnicodeMapFactory;
	if (s_defaultFont)
		delete s_defaultFont;

	s_defaultFont = 0;
	s_currentFont = 0;

	s_fonts.SetAllocLength(0);
	SetFont(0);

}

void TRndFont::ShutDown() // FUNCTION: SHH 0x10fdcdc0 // FUNCTION: SHH360 0x8281f540
{
	s_pMaterial.Free(false);
	if (s_defaultFont)
		delete s_defaultFont;

	s_defaultFont = 0;
	s_currentFont = 0;

	s_fonts.SetAllocLengthAndClear(0);
	delete gpUnicodeMapFactory;
	gpUnicodeMapFactory = 0;

}


TRndFont::TRndFont(TResource<TRndTexture>& pTexture, float kerning, float masterScale, int numChars, int charWidth, int charHeight, int numCharsPerLine) // FUNCTION: SHH 0x10fdce90 // Font construction needs the retail material helper and initializer frame. // STUB: SHH360 0x82824c78
{
	CreateFontMaterial();
	Set(pTexture, kerning, masterScale, s_fonts.Length(), numChars, charWidth, charHeight, numCharsPerLine);

}


TRndFont::TRndFont(TResource<TRndTexture>& pTexture, const char* pFilename, float masterScale) // FUNCTION: SHH 0x10fdcf40 // STUB: SHH360 0x82824ee0
{

	TTextReaderParams textparams(" ", "", " ", "");
	textparams.bReturnDelimiters = textparams.bReturnSeparators = false;

	TResource<TTextReader> pReader;
	IStandard->base.pIF->Res()->PreCache(pReader, pFilename, RESOURCETYPE_STANDARDTEXT, 0);
	IStandard->base.pIF->pRes->Lock(pReader, &textparams);



	ASSERTMSG(pReader.IsPtrValid(), TString("Couldn't open font helper text file '%s'", pFilename));
	if (!pReader.IsPtrValid())
		return;

	unsigned int iString = 0;
	int imageWidth = AToI(pReader->GetString(iString++));
	int imageHeight = AToI(pReader->GetString(iString++));
	int charWidth = AToI(pReader->GetString(iString++));
	int charHeight = AToI(pReader->GetString(iString++));
	int spaceWidth = AToI(pReader->GetString(iString++)); // Retail consumes the atlas dimensions and space width without using them here.
	int kerning = AToI(pReader->GetString(iString++));

	TArray<unsigned short> characterMap;
	characterMap.Reserve(pReader->nLines);

	TArray<TCharCoords> characterUVs;
	characterUVs.Reserve(pReader->nLines);

	{
		const char* tok = pReader->GetString(iString);
		if (*tok != '0' || tok[1] != 'x')
		{
			characterMap.Add(' ');
			int uv0 = AToI(pReader->GetString(iString++));
			int uv1 = AToI(pReader->GetString(iString++));
			int uv2 = AToI(pReader->GetString(iString++));
			int uv3 = AToI(pReader->GetString(iString++));
			characterUVs.Add(TCharCoords(uv0, uv1, uv2, uv3));
		}
	}

	{
		int iLine = 0;
		for (; iLine < pReader->nLines; ++iLine)
			if (pReader->dLine[iLine].indexFirstString == iString)
				break;
		for (; iLine < pReader->nLines; ++iLine) {
			if (pReader->dLine[iLine].indexStringCount >= 4)
			{
				int iString = pReader->dLine[iLine].indexFirstString;
				int charIndex = characterMap.Length(); // Retail records the index before appending the character.
				const char* tok = pReader->GetString(iString++);
				if (*tok == '0' && tok[1] == 'x')
					characterMap.Add(static_cast<unsigned short>(strtol(tok, 0, 0)));
				else
					characterMap.Add(static_cast<unsigned char>(*tok));
				int uv0 = AToI(pReader->GetString(iString++));
				int uv1 = AToI(pReader->GetString(iString++));
				int uv2 = AToI(pReader->GetString(iString++));
				int uv3 = AToI(pReader->GetString(iString++));
				characterUVs.Add(TCharCoords(uv0, uv1, uv2, uv3));
			}
		}
	}
	CreateFontMaterial();

	Set(pTexture, static_cast<float>(kerning), masterScale, s_fonts.Length(), characterUVs.Length(), charWidth, charHeight, &characterUVs[0], &characterMap[0]);

	IStandard->base.pIF->pRes->Unlock(pReader);
}


void TRndFont::DestroyDefault() // FUNCTION: SHH 0x10fdd9e0 // FUNCTION: SHH360 0x8281f410
{
	if (s_defaultFont)
	{
		delete s_defaultFont;
		s_defaultFont = 0;
		s_currentFont = 0;
	}
}


TRndFont* TRndFont::CreateDefault(TResource<TRndTexture>& pTexture) // FUNCTION: SHH 0x10fdda50 // FUNCTION: SHH360 0x82825768
{
	return new TRndFont(pTexture, 0.0f, 1.0f, DEFAULT_FONT_NUM_CHARS, DEFAULT_FONT_CHAR_WIDTH, DEFAULT_FONT_CHAR_HEIGHT, DEFAULT_FONT_CHARS_PER_LINE);
}

void TRndFont::LoadSelectDefault() // FUNCTION: SHH 0x10fddae0 // FUNCTION: SHH360 0x82826010
{
	SetFont(0);
}




















bool TRndFont::SetFont(void* fontHandle) // FUNCTION: SHH 0x10fddaf0 // FUNCTION: SHH360 0x828257f0
{
	if (fontHandle)
	{
		s_currentFont = static_cast<TRndFont*>(fontHandle);
	}
	else
	{
		if (!s_defaultFont && TResourceManager::s_bUseResourceManager)
		{
			Mem_PushCategory("System font", MEMORYGROUP_FIXED_OVERHEAD);
			TString str("%s\\stdfont", "Interface");
			TResource<TRndTexture> resTexture;


			IStandard->base.pIF->Res()->PreCache(resTexture, str, RESOURCETYPE_TEXTURE, 0);

			IStandard->base.pIF->Res()->Lock(resTexture, 0);
			ASSERTMSG(resTexture.IsPtrValid(), TString("Failed to load font file '%s'", *str));
			SetDefault(CreateDefault(resTexture));
			Mem_PopCategory("System font");
		}
		s_currentFont = s_defaultFont;
	}
	return s_currentFont != 0;
}




bool TRndFont::SetDefault(void* fontHandle) // FUNCTION: SHH 0x10fddd40 // FUNCTION: SHH360 0x8281ac78
{
	s_defaultFont = static_cast<TRndFont*>(fontHandle);
	return true;

}


float TRndFont::GetDesiredScaleX(void* fontHandle, int desiredCharWidth) // FUNCTION: SHH 0x10fddd50 // FUNCTION: SHH360 0x82825960
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* pFont = static_cast<const TRndFont*>(fontHandle);
	float scale = static_cast<float>(desiredCharWidth) / pFont->CharWidth();
	return scale;




}

float TRndFont::GetDesiredScaleY(void* fontHandle, int desiredCharHeight) // FUNCTION: SHH 0x10fdddc0 // FUNCTION: SHH360 0x828259e8
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* pFont = static_cast<const TRndFont*>(fontHandle);
	float scale = static_cast<float>(desiredCharHeight) / pFont->CharHeight();
	return scale;


}


float TRndFont::GetHeight(void* fontHandle, float scaleY) // FUNCTION: SHH 0x10fdde30 // FUNCTION: SHH360 0x82825a70
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* pFont = static_cast<const TRndFont*>(fontHandle);
	return pFont->CharHeight() * scaleY;


}


float TRndFont::GetStringWidth(void* fontHandle, const unsigned short* string, float scaleX) // FUNCTION: SHH 0x10fdde80 // FUNCTION: SHH360 0x82825ae8
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* font = static_cast<const TRndFont*>(fontHandle);
	float width = 0.0f;
	for (; *string; ++string)
	{
		int charIndex = font->CharIndexByUnicode(*string);
		width += (font->ExactCharWidthByIndex(charIndex)) + font->Kerning();
	}
	return width * scaleX;








}

float TRndFont::GetASCIIStringWidth(void* fontHandle, const char* string, float scaleX) // FUNCTION: SHH 0x10fddfa0 // FUNCTION: SHH360 0x82825c68
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* font = static_cast<const TRndFont*>(fontHandle);
	float width = 0.0f;
	for (; *string; ++string)
	{
		int charIndex = font->CharIndexByUnicode(*string);
		width += (font->ExactCharWidthByIndex(charIndex)) + font->Kerning();
	}
	return width * scaleX;








}


namespace
{
	inline unsigned short ConvertToUshort(char x) // FUNCTION: SHH360 0x8281ac88
	{
		return static_cast<unsigned char>(x);
	}

	inline unsigned short ConvertToUshort(unsigned short x) // FUNCTION: SHH360 0x8281ac90
	{
		return x;
	}
}

template <class T>
RND_FORCEINLINE bool TRndFont::RenderString(const TVector2& position, const T* string, const TColor& color, float scaleX, float scaleY, int nChars, eRndCoordSystem coordSystem, int renderList) // FUNCTION: SHH 0x10fe1300 // FUNCTION: SHH 0x10fe1b70 // FUNCTION: SHH360 0x8281f618 // FUNCTION: SHH360 0x82820288
{
	// Static font drawing can dispatch through a null current font.
	if (!this)
		return false;

	ASSERT(string);
	if (!*string)
		return false;
	if (!nChars)
		return true;

	int numDrawnChars = 0;
	const T* pScan = string;
	for (int i = 0; i != nChars && *pScan; ++pScan, ++i)
	{
		if (*pScan != ' ')
		{
			++numDrawnChars;
		}
	}

	TRndImm::SetMaterial(s_pMaterial);
	if (renderList == -1)
		renderList = s_currentRenderList == -1 ? TRndScene::m_debug2DList : s_currentRenderList;

	if (numDrawnChars)
	{
		TRndImmStreamAPI* pStream = TRndImm::Begin(renderList, FONT_PRIMITIVE, numDrawnChars * FONT_VERTICES_PER_GLYPH, coordSystem, FONT_VERTEX_COMPONENTS);
		if (pStream)
		{
			TRndImm::SetTextureOverride(m_pTexture);
			float posX = position.x;
			float posY = position.y;
			float bottom = posY + CharHeight() * scaleY;
			float spacing = Kerning() * scaleX;
			int numDrawn = 0;
			for (const T* current = string; numDrawn < numDrawnChars; ++current)
			{
				T c = *current;




				ASSERT(c);
				int glyph = CharIndexByUnicode(ConvertToUshort(c));
				float charWidth = ExactCharWidthByIndex(glyph) * scaleX;
				float right = posX + charWidth;
				if (c != ' ')
				{
					const TUV& uv = NormalizedUVsByIndex(glyph);
					float u0 = uv[0];
					float v0 = uv[1];
					float u1 = uv[2];
					float v1 = uv[3];
					pStream->SetColor(color);
					pStream->SetPosition(posX, posY, 0.0f);
					pStream->SetUV(u0, v0);
					pStream->Next();
					pStream->SetColor(color);
					pStream->SetPosition(posX, bottom, 0.0f);
					pStream->SetUV(u0, v1);
					pStream->Next();
					pStream->SetColor(color);
					pStream->SetPosition(right, posY, 0.0f);
					pStream->SetUV(u1, v0);
					pStream->Next();
					pStream->SetColor(color);
					pStream->SetPosition(right, bottom, 0.0f);
					pStream->SetUV(u1, v1);
					pStream->NextAndBreakStrip();
					++numDrawn;
				}
				posX = right + spacing;
			}
			TRndImm::End();
		}
	}
	return true;
}













bool TRndFont::DrawString(float x, float y, const unsigned short* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde0c0 // FUNCTION: SHH360 0x82821058
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_VIRTUAL, renderList);
}


bool TRndFont::DrawStringList(float x, float y, int yDelta, const unsigned short** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde110 // FUNCTION: SHH360 0x82821cc8
{
	for (int i = 0; i < nString; ++i)
	{
		DrawString(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}


bool TRndFont::DrawASCIIString(float x, float y, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde190 // FUNCTION: SHH360 0x82821d68
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_VIRTUAL, renderList);
}


bool TRndFont::DrawASCIIStringList(float x, float y, int yDelta, const char** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde1e0 // FUNCTION: SHH360 0x828229e0
{
	for (int i = 0; i < nString; ++i)
	{
		DrawASCIIString(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}




bool TRndFont::DrawStringAbsolute(float x, float y, const unsigned short* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde260 // FUNCTION: SHH360 0x82822a80
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_ABSOLUTE, renderList);
}


bool TRndFont::DrawStringAbsoluteList(float x, float y, int yDelta, const unsigned short** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde2b0 // FUNCTION: SHH360 0x828236f0
{
	for (int i = 0; i < nString; ++i)
	{
		DrawStringAbsolute(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}


bool TRndFont::DrawASCIIStringAbsolute(float x, float y, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde330 // FUNCTION: SHH360 0x82823790
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_ABSOLUTE, renderList);
}


bool TRndFont::DrawASCIIStringAbsoluteList(float x, float y, int yDelta, const char** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde380 // FUNCTION: SHH360 0x82824408
{
	for (int i = 0; i < nString; ++i)
	{
		DrawASCIIStringAbsolute(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}




void TRndFont::DebugText3D(TRndCamera* pCamera, int nMessages, const char** messages, const TVector& position, const TRGBA& color) // FUNCTION: SHH 0x10fde400 // FUNCTION: SHH360 0x82825df0
{
	TVector2 screenPos;
	if (pCamera->ProjectWorld2Screen(screenPos, position, false))
	{
		int x = static_cast<int>(screenPos.x);
		int y = static_cast<int>(screenPos.y) - (nMessages * 14) / 2;
		TColor drawColor;
		drawColor.Set(color);
		float scale = TRndScalar(12.0) / GetHeight(0, 1.0f);
		for (int i = 0; i < nMessages; ++i)
		{
			int halfW = static_cast<int>(GetASCIIStringWidth(0, messages[i], scale)) >> 1;
			DrawASCIIStringAbsolute(static_cast<float>(x - halfW), static_cast<float>(y), messages[i], drawColor, scale, scale, -1, -1);
			y += 14;
		}
	}
}












// FUNCTION: SHH 0x10fe07a0 (no PDB evidence: ??0?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAE@XZ)

// FUNCTION: SHH 0x10fe0820 ??1?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAE@XZ

// FUNCTION: SHH 0x10fe0930 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAEXXZ)

// FUNCTION: SHH 0x10fe0970 ?OnHeapReset@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAEXXZ

// FUNCTION: SHH 0x10fe0a50 ?Add@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAEHABUTUnicodeMapRec@?A0x504ec43a@@@Z

// FUNCTION: SHH 0x10fe2950 (no PDB evidence: ?At@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QBEABUTUnicodeMapRec@?A0x504ec43a@@H@Z)

// FUNCTION: SHH 0x10fe2a40 ?SetAllocLength@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAEXH@Z

// FUNCTION: SHH 0x10fe2c60 (no PDB evidence: ?Expand@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@AAEXH@Z)

// FUNCTION: SHH 0x10fe2d00 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@AAEXXZ)

// FUNCTION: SHH 0x10fe36f0 (no PDB evidence: ?Erase@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAEXPAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe37f0 ?Allocate@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@CAPAUTUnicodeMapRec@?A0x504ec43a@@H@Z

// FUNCTION: SHH 0x10fe3840 (no PDB evidence: ??$_Lower_bound@PBUTUnicodeMapRec@?A0x504ec43a@@U12@H@std@@YAPBUTUnicodeMapRec@?A0x504ec43a@@PBU12@0ABU12@PAH@Z)

// FUNCTION: SHH 0x10fe38f0 (no PDB evidence: ??$_Sort@PAUTUnicodeMapRec@?A0x504ec43a@@H@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@0H@Z)

// FUNCTION: SHH 0x10fe3df0 ??4?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@@Std@@QAEAAV01@ABUTUnicodeMapRec@?A0x504ec43a@@@Z

// FUNCTION: SHH 0x10fe3e40

// FUNCTION: SHH 0x10fe4110 (no PDB evidence: ??$_Unguarded_partition@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YA?AU?$pair@PAUTUnicodeMapRec@?A0x504ec43a@@PAU12@@0@PAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe4510 (no PDB evidence: ??$make_heap@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe45a0 (no PDB evidence: ??$_Median@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@00@Z)

// FUNCTION: SHH 0x10fe4a40 (no PDB evidence: ??$_Insertion_sort1@PAUTUnicodeMapRec@?A0x504ec43a@@U12@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@00@Z)

// FUNCTION: SHH 0x10fe4b40 (no PDB evidence: ??$_Adjust_heap@PAUTUnicodeMapRec@?A0x504ec43a@@HU12@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@HHU12@@Z)

// FUNCTION: SHH 0x10fe4c90 (no PDB evidence: ??$pop_heap@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe4d00 (no PDB evidence: ??$unchecked_copy_backward@PAUTUnicodeMapRec@?A0x504ec43a@@PAU12@@stdext@@YAPAUTUnicodeMapRec@?A0x504ec43a@@PAU12@00@Z)


// Compiler-generated in this object:
// FUNCTION: SHH 0x10fe19c0 ??_ETRndVisualHint@@UAEPAXI@Z // FUNCTION: SHH360 0x8281a998
// FUNCTION: SHH 0x10fe2100 ??_G?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8281cde8
// FUNCTION: SHH 0x10fe2140 ??_G?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe2180 ??_E?$TArray@PAUTUnicodeMap@TRndFont@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8281cf28
// FUNCTION: SHH 0x10fe21c0 ??_E?$TArray@UTCharCoords@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8281cf78
// FUNCTION: SHH 0x10fe4f40 ??_E?$TArray@PAUTRndFont@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8281ce88

// FUNCTION: SHH 0x10fdf9e0 ?SetNumTextures@TRndMaterial@@QAEXG@Z // FUNCTION: SHH360 0x8281c3a8
// FUNCTION: SHH 0x10fdfbc0 // STUB: SHH360 0x8281ba48
// FUNCTION: SHH 0x10fdfd00 // STUB: SHH360 0x8281c6c0
// FUNCTION: SHH 0x10fdffa0 ??0?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAE@XZ // FUNCTION: SHH360 0x8281ac98
// FUNCTION: SHH 0x10fe0020 ??1?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAE@XZ // FUNCTION: SHH360 0x8281c810
// FUNCTION: SHH 0x10fe0130 ?OnHeapSwitch@?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAEXXZ // FUNCTION: SHH360 0x8281acf0
// FUNCTION: SHH 0x10fe0170 ?OnHeapReset@?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAEXXZ // FUNCTION: SHH360 0x8281c888
// FUNCTION: SHH 0x10fe0250 ?Add@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAEHABUTNormalizedCharCoords@TRndFont@@@Z // FUNCTION: SHH360 0x8281eb70
// FUNCTION: SHH 0x10fe03d0 ?Add@?$TArray@PAUTRndFont@@@@QAEHABQAUTRndFont@@@Z // FUNCTION: SHH360 0x8281ec80
// FUNCTION: SHH 0x10fe0530 ?SetAllocLength@?$TArray@PAUTRndFont@@@@QAEXH@Z // FUNCTION: SHH360 0x8281da78
// FUNCTION: SHH 0x10fe06e0 ?SetAllocLengthAndClear@?$TArray@PAUTRndFont@@@@QAEXH@Z // FUNCTION: SHH360 0x8281cab0
template void TArray<TRndFont*>::SetAllocLengthAndClear(int);
// FUNCTION: SHH 0x10fe0ba0 ??0?$TArray@PAUTUnicodeMap@TRndFont@@@@QAE@XZ // FUNCTION: SHH360 0x8281aee8
// FUNCTION: SHH 0x10fe0c20 ??1?$TArray@PAUTUnicodeMap@TRndFont@@@@UAE@XZ // FUNCTION: SHH360 0x8281cc28
// FUNCTION: SHH 0x10fe0d10 ?OnHeapSwitch@?$TArray@PAUTUnicodeMap@TRndFont@@@@UAEXXZ // FUNCTION: SHH360 0x8281af40
// FUNCTION: SHH 0x10fe0d50 ?OnHeapReset@?$TArray@PAUTUnicodeMap@TRndFont@@@@UAEXXZ // FUNCTION: SHH360 0x8281cca0
// FUNCTION: SHH 0x10fe0e10 ?Add@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEHABQAUTUnicodeMap@TRndFont@@@Z // FUNCTION: SHH360 0x8281ee40
// FUNCTION: SHH 0x10fe0f70 ??1?$TArray@UTCharCoords@@@@UAE@XZ // FUNCTION: SHH360 0x8281cd08
template TArray<TCharCoords>::~TArray();
// FUNCTION: SHH 0x10fe1080 ?OnHeapSwitch@?$TArray@UTCharCoords@@@@UAEXXZ // FUNCTION: SHH360 0x8281afe0
template void TArray<TCharCoords>::OnHeapSwitch();
// FUNCTION: SHH 0x10fe10c0 ?OnHeapReset@?$TArray@UTCharCoords@@@@UAEXXZ // FUNCTION: SHH360 0x8281cd80
template void TArray<TCharCoords>::OnHeapReset();
// FUNCTION: SHH 0x10fe11a0 ?Add@?$TArray@UTCharCoords@@@@QAEHABUTCharCoords@@@Z // FUNCTION: SHH360 0x8281ef38
template int TArray<TCharCoords>::Add(const TCharCoords&);
// FUNCTION: SHH 0x10fe1880 ?SetTextureOverride@TRndImm@@SAXAAU?$TResource@UTRndTexture@@@@@Z // FUNCTION: SHH360 0x8281b9a8
// FUNCTION: SHH 0x10fe19a0 ?Duplicate@TRndVisualHint@@UAEPAU1@XZ // FUNCTION: SHH360 0x8281a980
// FUNCTION: SHH 0x10fe1a00 ?Duplicate@TRndVisualHintP_Texture@@UAEPAUTRndVisualHint@@XZ // FUNCTION: SHH360 0x8281b830
// FUNCTION: SHH 0x10fe1ab0 ?Duplicate@TRndVisualHintT_Texture@@UAEPAUTRndVisualHint@@XZ // FUNCTION: SHH360 0x8281b8e0
// FUNCTION: SHH 0x10fe2200 ?At@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QBEABUTNormalizedCharCoords@TRndFont@@H@Z // FUNCTION: SHH360 0x8281b080
// FUNCTION: SHH 0x10fe22f0 ?SetAllocLength@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAEXH@Z // FUNCTION: SHH360 0x8281dbd0
// FUNCTION: SHH 0x10fe2540 ?Expand@?$TArray@UTNormalizedCharCoords@TRndFont@@@@AAEXH@Z // FUNCTION: SHH360 0x8281dd38
// FUNCTION: SHH 0x10fe25e0 ?MoveToNewBuffer@?$TArray@UTNormalizedCharCoords@TRndFont@@@@AAEXXZ // FUNCTION: SHH360 0x8281dde0
// FUNCTION: SHH 0x10fe26d0 ?Erase@?$TArray@PAUTRndFont@@@@QAEXPAPAUTRndFont@@0@Z // FUNCTION: SHH360 0x8281d1f8
// FUNCTION: SHH 0x10fe27b0 ?Expand@?$TArray@PAUTRndFont@@@@AAEXH@Z // FUNCTION: SHH360 0x8281de90
// FUNCTION: SHH 0x10fe2850 ?Allocate@?$TArray@PAUTRndFont@@@@CAPAPAUTRndFont@@H@Z // FUNCTION: SHH360 0x8281b198
// FUNCTION: SHH 0x10fe28a0 ?MoveToNewBuffer@?$TArray@PAUTRndFont@@@@AAEXXZ // FUNCTION: SHH360 0x8281d2a0
// FUNCTION: SHH 0x10fe2dd0 ?At@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEAAPAUTUnicodeMap@TRndFont@@H@Z // FUNCTION: SHH360 0x8281b248
// FUNCTION: SHH 0x10fe2ec0 ?Erase@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEXPAPAUTUnicodeMap@TRndFont@@0@Z // FUNCTION: SHH360 0x8281d340
// FUNCTION: SHH 0x10fe2fa0 ?Expand@?$TArray@PAUTUnicodeMap@TRndFont@@@@AAEXH@Z // FUNCTION: SHH360 0x8281e1d0
// FUNCTION: SHH 0x10fe3040 ?MoveToNewBuffer@?$TArray@PAUTUnicodeMap@TRndFont@@@@AAEXXZ // FUNCTION: SHH360 0x8281d3e8
// FUNCTION: SHH 0x10fe30f0 ?At@?$TArray@UTCharCoords@@@@QAEAAUTCharCoords@@H@Z // FUNCTION: SHH360 0x8281b330
template TCharCoords& TArray<TCharCoords>::At(int);
// FUNCTION: SHH 0x10fe31e0 ?SetAllocLength@?$TArray@UTCharCoords@@@@QAEXH@Z // FUNCTION: SHH360 0x8281e278
template void TArray<TCharCoords>::SetAllocLength(int);
// FUNCTION: SHH 0x10fe3410 ?Expand@?$TArray@UTCharCoords@@@@AAEXH@Z // FUNCTION: SHH360 0x8281e3e0
template void TArray<TCharCoords>::Expand(int);
// FUNCTION: SHH 0x10fe34b0 ?MoveToNewBuffer@?$TArray@UTCharCoords@@@@AAEXXZ // FUNCTION: SHH360 0x8281e488
template void TArray<TCharCoords>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fe3590 ?Erase@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAEXPAUTNormalizedCharCoords@TRndFont@@0@Z // FUNCTION: SHH360 0x8281bc38
// FUNCTION: SHH 0x10fe36a0 ?Allocate@?$TArray@UTNormalizedCharCoords@TRndFont@@@@CAPAUTNormalizedCharCoords@TRndFont@@H@Z // FUNCTION: SHH360 0x8281b3c0
// FUNCTION: SHH 0x10fe3aa0 ?SetAllocLength@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEXH@Z // FUNCTION: SHH360 0x8281d620
// FUNCTION: SHH 0x10fe3c50 ?Allocate@?$TArray@PAUTUnicodeMap@TRndFont@@@@CAPAPAUTUnicodeMap@TRndFont@@H@Z // FUNCTION: SHH360 0x8281b4d0
// FUNCTION: SHH 0x10fe3ca0 ?Erase@?$TArray@UTCharCoords@@@@QAEXPAUTCharCoords@@0@Z // FUNCTION: SHH360 0x8281bed8
template void TArray<TCharCoords>::Erase(TCharCoords*, TCharCoords*);
// FUNCTION: SHH 0x10fe3da0 ?Allocate@?$TArray@UTCharCoords@@@@CAPAUTCharCoords@@H@Z // FUNCTION: SHH360 0x8281b538
template TCharCoords* TArray<TCharCoords>::Allocate(int);
// FUNCTION: SHH 0x10fe4dc0 ??0?$TArray@PAUTRndFont@@@@QAE@XZ // FUNCTION: SHH360 0x8281ad88
// FUNCTION: SHH 0x10fe4e40 ?OnHeapSwitch@?$TArray@PAUTRndFont@@@@UAEXXZ // FUNCTION: SHH360 0x8281ade0
// FUNCTION: SHH 0x10fe4e80 ?OnHeapReset@?$TArray@PAUTRndFont@@@@UAEXXZ // FUNCTION: SHH360 0x8281ca48
// FUNCTION: SHH 0x10fe4f80 ??1?$TArray@PAUTRndFont@@@@UAE@XZ // FUNCTION: SHH360 0x8281c9d0

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8281a970 ?_Fill@std@@YAXPAE0H@Z
// FUNCTION: SHH360 0x8281a988 ??1TRndVisualHint@@UAA@XZ
// FUNCTION: SHH360 0x8281a9f0 ??0TCharCoords@@QAA@HHHH@Z
// FUNCTION: SHH360 0x8281aa08 ??ATCharCoords@@QBAHH@Z
// FUNCTION: SHH360 0x8281ad10 ??0?$TArray@D@@QAA@XZ
// FUNCTION: SHH360 0x8281ad68 ?OnHeapSwitch@?$TArray@D@@UAAXXZ
// FUNCTION: SHH360 0x8281ae00 ?Length@?$TArray@PAUTRndFont@@@@QBAHXZ
// FUNCTION: SHH360 0x8281ae08 ?Begin@?$TArray@PAUTRndFont@@@@QAAPAPAUTRndFont@@XZ
// FUNCTION: SHH360 0x8281ae10 ?End@?$TArray@PAUTRndFont@@@@QAAPAPAUTRndFont@@XZ
// FUNCTION: SHH360 0x8281af60 ?Length@?$TArray@PAUTUnicodeMap@TRndFont@@@@QBAHXZ
// FUNCTION: SHH360 0x8281af68 ?Begin@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAAPAPAUTUnicodeMap@TRndFont@@XZ
// FUNCTION: SHH360 0x8281af70 ?End@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAAPAPAUTUnicodeMap@TRndFont@@XZ
// FUNCTION: SHH360 0x8281af88 ??0?$TArray@UTCharCoords@@@@QAA@XZ
// FUNCTION: SHH360 0x8281b000 ?Length@?$TArray@UTCharCoords@@@@QBAHXZ
// FUNCTION: SHH360 0x8281b018 ?IsPtrType@?$type_utils@UTNormalizedCharCoords@TRndFont@@@@SA_NXZ
// FUNCTION: SHH360 0x8281b020 ?IsInGlobalHeap@?$type_utils@UTNormalizedCharCoords@TRndFont@@@@SA_NABUTNormalizedCharCoords@TRndFont@@@Z
// FUNCTION: SHH360 0x8281b028 ?IsPtrType@?$type_utils@D@@SA_NXZ
// FUNCTION: SHH360 0x8281b030 ?IsInGlobalHeap@?$type_utils@D@@SA_NABD@Z
// FUNCTION: SHH360 0x8281b038 ?IsPtrType@?$type_utils@PAUTRndFont@@@@SA_NXZ
// FUNCTION: SHH360 0x8281b040 ?IsInGlobalHeap@?$type_utils@PAUTRndFont@@@@SA_NPBUTRndFont@@@Z
// FUNCTION: SHH360 0x8281b058 ?IsPtrType@?$type_utils@PAUTUnicodeMap@TRndFont@@@@SA_NXZ
// FUNCTION: SHH360 0x8281b060 ?IsInGlobalHeap@?$type_utils@PAUTUnicodeMap@TRndFont@@@@SA_NPBUTUnicodeMap@TRndFont@@@Z
// FUNCTION: SHH360 0x8281b068 ?IsPtrType@?$type_utils@UTCharCoords@@@@SA_NXZ
// FUNCTION: SHH360 0x8281b070 ?IsInGlobalHeap@?$type_utils@UTCharCoords@@@@SA_NABUTCharCoords@@@Z
// FUNCTION: SHH360 0x8281b078 ?Begin@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAAPAUTNormalizedCharCoords@TRndFont@@XZ
// FUNCTION: SHH360 0x8281b108 ?Begin@?$TArray@D@@QAAPADXZ
// FUNCTION: SHH360 0x8281b110 ?At@?$TArray@D@@QBAABDH@Z
// FUNCTION: SHH360 0x8281b2d0 ??$PreCache@UTTextReader@@@TResourceManager@@QAAXAAU?$TResource@UTTextReader@@@@ABUTIDString@@II@Z
// FUNCTION: SHH360 0x8281b310 ?Begin@?$TArray@UTCharCoords@@@@QAAPAUTCharCoords@@XZ
// FUNCTION: SHH360 0x8281b318 ?End@?$TArray@UTCharCoords@@@@QAAPAUTCharCoords@@XZ
// FUNCTION: SHH360 0x8281b3b8 ?Length@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QBAHXZ
// FUNCTION: SHH360 0x8281b3e8 ??$DestroyOpt@PAUTNormalizedCharCoords@TRndFont@@@detail@opt@@YAXPAUTNormalizedCharCoords@TRndFont@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281b3f0 ?Length@?$TArray@D@@QBAHXZ
// FUNCTION: SHH360 0x8281b3f8 ?Allocate@?$TArray@D@@CAPADH@Z
// FUNCTION: SHH360 0x8281b420 ??$DestroyOpt@PAD@detail@opt@@YAXPAD0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b428 ??$DestroyOpt@PAPAUTRndFont@@@detail@opt@@YAXPAPAUTRndFont@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b430 ??$UninitializedCopyOpt@PAPAUTRndFont@@PAPAU1@@detail@opt@@YAXPAPAUTRndFont@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b458 ??$MoveOpt@PAUTRndFont@@@detail@opt@@YAXPAPAUTRndFont@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b4f8 ??$DestroyOpt@PAPAUTUnicodeMap@TRndFont@@@detail@opt@@YAXPAPAUTUnicodeMap@TRndFont@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b500 ??$_Find@PAPAUTRndFont@@PAU1@@std@@YAPAPAUTRndFont@@PAPAU1@0ABQAU1@@Z
// FUNCTION: SHH360 0x8281b528 ??$_Checked_assign_from_base@PAPAUTRndFont@@@std@@YAXAAPAPAUTRndFont@@ABQAPAU1@@Z
// FUNCTION: SHH360 0x8281b560 ??$DestroyOpt@PAUTCharCoords@@@detail@opt@@YAXPAUTCharCoords@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281b578 ??$UninitializedCopyOpt@PADPAD@detail@opt@@YAXPAD00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b5a0 ??$MoveOpt@D@detail@opt@@YAXPAD00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b5b8 ??$_Checked_base@PAE@std@@YAPAEAAPAEU_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x8281b5d0 ??$UninitializedCopyOpt@PAPAUTUnicodeMap@TRndFont@@PAPAU12@@detail@opt@@YAXPAPAUTUnicodeMap@TRndFont@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b5f8 ??$_Checked_base@PAPAUTRndFont@@@std@@YAPAPAUTRndFont@@AAPAPAU1@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x8281b618 ??$placement_new@UTNormalizedCharCoords@TRndFont@@U12@@@YAPAUTNormalizedCharCoords@TRndFont@@PAXABU01@@Z
// FUNCTION: SHH360 0x8281b6c8 ??$MoveOpt@PAUTUnicodeMap@TRndFont@@@detail@opt@@YAXPAPAUTUnicodeMap@TRndFont@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8281b6e8 ??$placement_new@UTCharCoords@@U1@@@YAPAUTCharCoords@@PAXABU0@@Z
// FUNCTION: SHH360 0x8281b998 ??_F?$TResource@UTRndTexture@@@@QAAXXZ
// FUNCTION: SHH360 0x8281bb00 ??A?$TArray@UTNormalizedCharCoords@TRndFont@@@@QBAABUTNormalizedCharCoords@TRndFont@@H@Z
// FUNCTION: SHH360 0x8281bb08 ??A?$TArray@D@@QBAABDH@Z
// FUNCTION: SHH360 0x8281bb30 ??$PreCache@UTTextReader@@@TResourceManager@@QAAXAAU?$TResource@UTTextReader@@@@ABUTFileName@@II@Z
// FUNCTION: SHH360 0x8281bb90 ??A?$TArray@UTCharCoords@@@@QAAAAUTCharCoords@@H@Z
// FUNCTION: SHH360 0x8281bb98 ?End@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAAPAUTNormalizedCharCoords@TRndFont@@XZ
// FUNCTION: SHH360 0x8281bbb0 ??$Destroy@PAUTNormalizedCharCoords@TRndFont@@@opt@@YAXPAUTNormalizedCharCoords@TRndFont@@0@Z
// FUNCTION: SHH360 0x8281bbb8 ?End@?$TArray@D@@QAAPADXZ
// FUNCTION: SHH360 0x8281bbc8 ??$Destroy@PAD@opt@@YAXPAD0@Z
// FUNCTION: SHH360 0x8281bbd0 ??$Destroy@PAPAUTRndFont@@@opt@@YAXPAPAUTRndFont@@0@Z
// FUNCTION: SHH360 0x8281bbd8 ??$UninitializedCopy@PAPAUTRndFont@@PAPAU1@@opt@@YAXPAPAUTRndFont@@00@Z
// FUNCTION: SHH360 0x8281bc00 ??$Move@PAPAUTRndFont@@PAPAU1@@opt@@YAXPAPAUTRndFont@@00@Z
// FUNCTION: SHH360 0x8281bc28 ??$Destroy@PAPAUTUnicodeMap@TRndFont@@@opt@@YAXPAPAUTUnicodeMap@TRndFont@@0@Z
// FUNCTION: SHH360 0x8281bc30 ??$Destroy@PAUTCharCoords@@@opt@@YAXPAUTCharCoords@@0@Z
// FUNCTION: SHH360 0x8281bd00 ?Erase@?$TArray@D@@QAAXPAD0@Z
// FUNCTION: SHH360 0x8281bd98 ??$UninitializedCopy@PADPAD@opt@@YAXPAD00@Z
// FUNCTION: SHH360 0x8281bdc0 ??$Move@PADPAD@opt@@YAXPAD00@Z
// FUNCTION: SHH360 0x8281be90 ??$_Checked_base@PAE@std@@YAPAEAAPAE@Z
// FUNCTION: SHH360 0x8281bea8 ??$UninitializedCopy@PAPAUTUnicodeMap@TRndFont@@PAPAU12@@opt@@YAXPAPAUTUnicodeMap@TRndFont@@00@Z
// FUNCTION: SHH360 0x8281bed0 ??$_Checked_base@PAPAUTRndFont@@@std@@YAPAPAUTRndFont@@AAPAPAU1@@Z
// FUNCTION: SHH360 0x8281bfa0 ??$UninitializedCopyOpt@PAUTNormalizedCharCoords@TRndFont@@PAU12@@detail@opt@@YAXPAUTNormalizedCharCoords@TRndFont@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281bfe8 ??$MoveOpt@PAUTNormalizedCharCoords@TRndFont@@PAU12@@detail@opt@@YAXPAUTNormalizedCharCoords@TRndFont@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281c0d0 ??$Move@PAPAUTUnicodeMap@TRndFont@@PAPAU12@@opt@@YAXPAPAUTUnicodeMap@TRndFont@@00@Z
// FUNCTION: SHH360 0x8281c0f0 ??$UninitializedCopyOpt@PAUTCharCoords@@PAU1@@detail@opt@@YAXPAUTCharCoords@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281c138 ??$MoveOpt@PAUTCharCoords@@PAU1@@detail@opt@@YAXPAUTCharCoords@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281c8f0 ??1?$TArray@D@@UAA@XZ
// FUNCTION: SHH360 0x8281c968 ?OnHeapReset@?$TArray@D@@UAAXXZ
// FUNCTION: SHH360 0x8281ce38 ??_G?$TArray@D@@UAAPAXI@Z
// FUNCTION: SHH360 0x8281cfc8 ?SetAllocLength@?$TArray@D@@QAAXH@Z
// FUNCTION: SHH360 0x8281d0c8 ?Expand@?$TArray@D@@AAAXH@Z
// FUNCTION: SHH360 0x8281d170 ?MoveToNewBuffer@?$TArray@D@@AAAXXZ
// FUNCTION: SHH360 0x8281d330 ??$fill@PAEH@std@@YAXPAE0ABH@Z
// FUNCTION: SHH360 0x8281d478 ??$find@PAPAUTRndFont@@PAU1@@std@@YAPAPAUTRndFont@@PAPAU1@0ABQAU1@@Z
// FUNCTION: SHH360 0x8281d4a0 ??$UninitializedCopy@PAUTNormalizedCharCoords@TRndFont@@PAU12@@opt@@YAXPAUTNormalizedCharCoords@TRndFont@@00@Z
// FUNCTION: SHH360 0x8281d4f0 ??$Move@PAUTNormalizedCharCoords@TRndFont@@PAU12@@opt@@YAXPAUTNormalizedCharCoords@TRndFont@@00@Z
// FUNCTION: SHH360 0x8281d738 ??$UninitializedCopy@PAUTCharCoords@@PAU1@@opt@@YAXPAUTCharCoords@@00@Z
// FUNCTION: SHH360 0x8281d788 ??$Move@PAUTCharCoords@@PAU1@@opt@@YAXPAUTCharCoords@@00@Z
// FUNCTION: SHH360 0x8281d9a0 ??1TUnicodeMap@TRndFont@@QAA@XZ
// FUNCTION: SHH360 0x8281d9a8 ?Reserve@?$TArray@D@@QAAXH@Z
// FUNCTION: SHH360 0x8281d9c0 ?Add@?$TArray@D@@QAAHABD@Z
// FUNCTION: SHH360 0x8281da70 ?Erase@?$TArray@PAUTRndFont@@@@QAAXPAPAUTRndFont@@@Z
// FUNCTION: SHH360 0x8281dba0 ?Erase@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAAXPAPAUTUnicodeMap@TRndFont@@@Z
// FUNCTION: SHH360 0x8281eb08 ??_GTUnicodeMap@TRndFont@@QAAPAXI@Z
// FUNCTION: SHH360 0x8281eb58 ?Reserve@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAAXH@Z
// FUNCTION: SHH360 0x8281ef20 ?Reserve@?$TArray@UTCharCoords@@@@QAAXH@Z
// FUNCTION: SHH360 0x8281f370 ??_GTRndFont@@QAAPAXI@Z
// FUNCTION: SHH360 0x8281ae28 ??0?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAA@XZ
// FUNCTION: SHH360 0x8281ae80 ?OnHeapSwitch@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@UAAXXZ
// FUNCTION: SHH360 0x8281aea0 ?Length@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QBAHXZ
// FUNCTION: SHH360 0x8281aea8 ?Begin@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAAPAUTUnicodeMapRec@?A0xab9d6ce9@@XZ
// FUNCTION: SHH360 0x8281aeb0 ?Begin@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QBAPBUTUnicodeMapRec@?A0xab9d6ce9@@XZ
// FUNCTION: SHH360 0x8281aeb8 ?End@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAAPAUTUnicodeMapRec@?A0xab9d6ce9@@XZ
// FUNCTION: SHH360 0x8281aed0 ?End@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QBAPBUTUnicodeMapRec@?A0xab9d6ce9@@XZ
// FUNCTION: SHH360 0x8281b008 ??0?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@QAA@AAU?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@PAUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281b048 ?IsPtrType@?$type_utils@UTUnicodeMapRec@?A0xab9d6ce9@@@@SA_NXZ
// FUNCTION: SHH360 0x8281b050 ?IsInGlobalHeap@?$type_utils@UTUnicodeMapRec@?A0xab9d6ce9@@@@SA_NABUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281b1c0 ?At@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QBAABUTUnicodeMapRec@?A0xab9d6ce9@@H@Z
// FUNCTION: SHH360 0x8281b478 ?Allocate@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@CAPAUTUnicodeMapRec@?A0xab9d6ce9@@H@Z
// FUNCTION: SHH360 0x8281b4a0 ??$DestroyOpt@PAUTUnicodeMapRec@?A0xab9d6ce9@@@detail@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281b4a8 ??$_Dist_type@PBUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAPAHPBUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281b4b0 ??$_Checked_assign_from_base@PBUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXAAPBUTUnicodeMapRec@?A0xab9d6ce9@@ABQBU12@@Z
// FUNCTION: SHH360 0x8281b4c0 ??$_Iter_random@PAUTUnicodeMapRec@?A0xab9d6ce9@@V?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@@std@@YA?AUforward_iterator_tag@0@ABQAUTUnicodeMapRec@?A0xab9d6ce9@@ABV?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@@Z
// FUNCTION: SHH360 0x8281b4c8 ??$_Ptr_cat@PAUTUnicodeMapRec@?A0xab9d6ce9@@V?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@@std@@YA?AU_Nonscalar_ptr_iterator_tag@0@AAPAUTUnicodeMapRec@?A0xab9d6ce9@@AAV?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@@Z
// FUNCTION: SHH360 0x8281b568 ??D?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@QAAAAV01@XZ
// FUNCTION: SHH360 0x8281b570 ??E?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@QAAAAV01@XZ
// FUNCTION: SHH360 0x8281b5c0 ??$_Checked_base@PBUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAPBUTUnicodeMapRec@?A0xab9d6ce9@@AAPBU12@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x8281b5c8 ??$_Checked_base@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAPAUTUnicodeMapRec@?A0xab9d6ce9@@AAPAU12@U_Unchanged_checked_iterator_base_type_tag@0@@Z
// FUNCTION: SHH360 0x8281b600 ??0?$pair@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@std@@QAA@ABQAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281b650 ?Capacity@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QBAHXZ
// FUNCTION: SHH360 0x8281b658 ??$placement_new@UTUnicodeMapRec@?A0xab9d6ce9@@U12@@@YAPAUTUnicodeMapRec@?A0xab9d6ce9@@PAXABU01@@Z
// FUNCTION: SHH360 0x8281b680 ??$_Iter_cat@PBUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YA?AUrandom_access_iterator_tag@0@ABQBUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281b688 ??$_Distance2@PBUTUnicodeMapRec@?A0xab9d6ce9@@H@std@@YAXPBUTUnicodeMapRec@?A0xab9d6ce9@@0AAHUrandom_access_iterator_tag@0@@Z
// FUNCTION: SHH360 0x8281b6a0 ??$_Advance@PBUTUnicodeMapRec@?A0xab9d6ce9@@H@std@@YAXAAPBUTUnicodeMapRec@?A0xab9d6ce9@@HUrandom_access_iterator_tag@0@@Z
// FUNCTION: SHH360 0x8281b6b8 ??$_Dist_type@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAPAHPAUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281b6c0 ??$_Val_type@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAPAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@Z
// FUNCTION: SHH360 0x8281b720 ??$MoveBackwardsOpt@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@detail@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281b758 ??$swap@UTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXAAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281b778 ??$_Push_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@HU12@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@HHU12@@Z
// FUNCTION: SHH360 0x8281b7f0 ??$_Iter_random@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@std@@YA?AUrandom_access_iterator_tag@0@ABQAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281b7f8 ??$_Ptr_cat@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@std@@YA?AU_Nonscalar_ptr_iterator_tag@0@AAPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281b800 ??$_Copy_backward_opt@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@Uforward_iterator_tag@std@@@std@@YAPAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@00Uforward_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x8281bb10 ??A?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QBAABUTUnicodeMapRec@?A0xab9d6ce9@@H@Z
// FUNCTION: SHH360 0x8281bb18 ??$Inserter@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@PAUTUnicodeMapRec@?A0xab9d6ce9@@@Std@@YA?AV?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@0@AAU?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@PAUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281bc20 ??$Destroy@PAUTUnicodeMapRec@?A0xab9d6ce9@@@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281bdd8 ?Erase@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281be98 ??$_Checked_base@PBUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAPBUTUnicodeMapRec@?A0xab9d6ce9@@AAPBU12@@Z
// FUNCTION: SHH360 0x8281bea0 ??$_Checked_base@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAPAUTUnicodeMapRec@?A0xab9d6ce9@@AAPAU12@@Z
// FUNCTION: SHH360 0x8281c030 ??$UninitializedCopyOpt@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@detail@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281c068 ??$MoveOpt@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@detail@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8281c0a0 ??$_Distance@PBUTUnicodeMapRec@?A0xab9d6ce9@@H@std@@YAXPBUTUnicodeMapRec@?A0xab9d6ce9@@0AAH@Z
// FUNCTION: SHH360 0x8281c0b8 ??$advance@PBUTUnicodeMapRec@?A0xab9d6ce9@@H@std@@YAXAAPBUTUnicodeMapRec@?A0xab9d6ce9@@H@Z
// FUNCTION: SHH360 0x8281c180 ??$MoveBackwards@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00@Z
// FUNCTION: SHH360 0x8281c1c0 ??$iter_swap@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281c1e0 ??$_Med3@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00@Z
// FUNCTION: SHH360 0x8281c280 ??$_Adjust_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@HU12@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@HHU12@@Z
// FUNCTION: SHH360 0x8281c338 ??$_Copy_backward_opt@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@std@@YAPAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@00Urandom_access_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x8281c380 ??$_Pop_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@HU12@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00U12@PAH@Z
// FUNCTION: SHH360 0x8281cb48 ??1?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@UAA@XZ
// FUNCTION: SHH360 0x8281cbc0 ?OnHeapReset@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@UAAXXZ
// FUNCTION: SHH360 0x8281ced8 ??_G?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x8281d540 ??$UninitializedCopy@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00@Z
// FUNCTION: SHH360 0x8281d580 ??$Move@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@opt@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00@Z
// FUNCTION: SHH360 0x8281d5c0 ??$_Lower_bound@PBUTUnicodeMapRec@?A0xab9d6ce9@@U12@H@std@@YAPBUTUnicodeMapRec@?A0xab9d6ce9@@PBU12@0ABU12@PAH@Z
// FUNCTION: SHH360 0x8281d7d8 ??$_Median@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00@Z
// FUNCTION: SHH360 0x8281d870 ??$_Make_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@HU12@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0PAH0@Z
// FUNCTION: SHH360 0x8281d8d0 ??$unchecked_copy_backward@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@stdext@@YAPAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@00@Z
// FUNCTION: SHH360 0x8281d918 ??$_Pop_heap_0@PAUTUnicodeMapRec@?A0xab9d6ce9@@U12@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00@Z
// FUNCTION: SHH360 0x8281d948 ??0TUnicodeMapFactory@?A0xab9d6ce9@@QAA@XZ
// FUNCTION: SHH360 0x8281df38 ?SetAllocLength@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAAXH@Z
// FUNCTION: SHH360 0x8281e080 ?Expand@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@AAAXH@Z
// FUNCTION: SHH360 0x8281e128 ?MoveToNewBuffer@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@AAAXXZ
// FUNCTION: SHH360 0x8281e1c8 ??$lower_bound@PBUTUnicodeMapRec@?A0xab9d6ce9@@U12@@std@@YAPBUTUnicodeMapRec@?A0xab9d6ce9@@PBU12@0ABU12@@Z
// FUNCTION: SHH360 0x8281e538 ?Insert@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAAPAUTUnicodeMapRec@?A0xab9d6ce9@@PAU23@ABU23@@Z
// FUNCTION: SHH360 0x8281e638 ??$_Unguarded_partition@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YA?AU?$pair@PAUTUnicodeMapRec@?A0xab9d6ce9@@PAU12@@0@PAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281e8c8 ??$make_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281e8e8 ??$_Insertion_sort1@PAUTUnicodeMapRec@?A0xab9d6ce9@@U12@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@00@Z
// FUNCTION: SHH360 0x8281e9a8 ??$pop_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281ed60 ?Reserve@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAAXH@Z
// FUNCTION: SHH360 0x8281ed78 ?Add@?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@QAAHABUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281f008 ??4?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@QAAAAV01@ABUTUnicodeMapRec@?A0xab9d6ce9@@@Z
// FUNCTION: SHH360 0x8281f050 ??$_Insertion_sort@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281f058 ??$_Sort_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x8281f3c0 ??_GTUnicodeMapFactory@?A0xab9d6ce9@@QAAPAXI@Z
// FUNCTION: SHH360 0x8281f470 ??$_Copy_opt@PAUTUnicodeMapRec@?A0xab9d6ce9@@V?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@Uforward_iterator_tag@std@@@std@@YA?AV?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@PAUTUnicodeMapRec@?A0xab9d6ce9@@0V12@Uforward_iterator_tag@0@U_Nonscalar_ptr_iterator_tag@0@U_Range_checked_iterator_tag@0@@Z
// FUNCTION: SHH360 0x8281f4d0 ??$sort_heap@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x82820f00 ??$copy@PAUTUnicodeMapRec@?A0xab9d6ce9@@V?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@@std@@YA?AV?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@PAUTUnicodeMapRec@?A0xab9d6ce9@@0V12@@Z
// FUNCTION: SHH360 0x82820f48 ??$_Sort@PAUTUnicodeMapRec@?A0xab9d6ce9@@H@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0H@Z
// FUNCTION: SHH360 0x828244a8 ??$Copy@PAUTUnicodeMapRec@?A0xab9d6ce9@@V?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@Std@@@Std@@YA?AV?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0xab9d6ce9@@@@@0@PAUTUnicodeMapRec@?A0xab9d6ce9@@0V10@@Z
// FUNCTION: SHH360 0x828244f0 ??$sort@PAUTUnicodeMapRec@?A0xab9d6ce9@@@std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z
// FUNCTION: SHH360 0x82824500 ??$Sort@PAUTUnicodeMapRec@?A0xab9d6ce9@@@Std@@YAXPAUTUnicodeMapRec@?A0xab9d6ce9@@0@Z

// FUNCTION: SHH360 0x83193ca8 static ??__E?s_fonts@TRndFont@@0U?$TArray@PAUTRndFont@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832df800 static ??__F?s_fonts@TRndFont@@0U?$TArray@PAUTRndFont@@@@A@@YAXXZ
