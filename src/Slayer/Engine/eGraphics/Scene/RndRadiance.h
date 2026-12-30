#ifndef RNDRADIANCE_H
#define RNDRADIANCE_H

#include "../../../Standard/StdMathVector.h"
#include "../RndColor.h"
#include "../RndAccess.h"

struct TRndColor;
struct TRndRadianceColour
{
	union
	{
		struct
		{
			unsigned short m_r : 5;
			unsigned short m_g : 5;
			unsigned short m_b : 5;
			unsigned short m_bit : 1;
		};
		unsigned short m_ushort;
	};
	void SetColor(float r, float g, float b);
	void SetColor(unsigned short col);
	TRndRadianceColour() {}
	TRndRadianceColour(float r, float g, float b) { SetColor(r, g, b); } // FUNCTION: SHH360 0x82919a08
	TRndRadianceColour(const TRndRadianceColour&, const TRndRadianceColour&, const float);
	const TRndColor GetRGB();
	void operator*=(const float);
};

struct TRndNodeCoord
{
	int m_x;
	int m_y;
	int m_z;
	TRndNodeCoord(int x, int y, int z) : m_x(x), m_y(y), m_z(z) {}
};

struct TVector4;
struct TRndColor;
struct TRndRadianceNode
{
private:
	static TVector4 s_normals[6];
public:
	TRndRadianceColour m_light[6];
	TRndRadianceNode();
	TRndRadianceNode(const TRndColor& col);
	TRndRadianceNode(const TRndRadianceNode&, const TRndRadianceNode&, const float);
	void Clear();
	static const TVector4* GetVectors() { return s_normals; } // FUNCTION: SHH360 0x82919df0 ?GetVectors@TRndRadianceNode@@SAPBUTVector4@@XZ
};

struct TRndRadianceColourHiRes
{
	float m_r;
	float m_g;
	float m_b;
	TRndRadianceColourHiRes();
	TRndRadianceColourHiRes(float r, float g, float b) : m_r(r), m_g(g), m_b(b) {}
	TRndRadianceColourHiRes(const TRndRadianceColour& col);
	TRndRadianceColourHiRes(const TRndRadianceColourHiRes& col1, const TRndRadianceColourHiRes& col2, const float weight);
	void operator*=(const float scale);
	void operator+=(const TRndRadianceColourHiRes& col);
	const TRndColor GetRGB();
};

struct TRndRadianceNodeHiRes
{
	TRndRadianceColourHiRes m_light[6];
	float m_sunLightAmount;
	TRndRadianceNodeHiRes() { m_sunLightAmount = 0.0f; }
	TRndRadianceNodeHiRes(const TRndColor& col);
	TRndRadianceNodeHiRes(TRndRadianceNode&);
	TRndRadianceNodeHiRes(const TRndRadianceNodeHiRes& node1, const TRndRadianceNodeHiRes& node2, const float weight);
	TRndRadianceNodeHiRes& operator=(const TRndRadianceNode& node);
	TRndRadianceNodeHiRes& operator+=(const TRndRadianceNodeHiRes& node);
	TRndRadianceNodeHiRes& operator/=(const float val);
};

#ifdef _XBOX
#define RADIANCE_UNIT 1.0f
#define RADIANCE_MAX_COMPONENT 31.0f
#else
#define RADIANCE_UNIT 1.0
#define RADIANCE_MAX_COMPONENT 31.0
#endif
struct TArchive;
struct TRndRadiance
{
	unsigned int GetNodeOffset(const TRndNodeCoord& pos);
	float m_step;
	TRndRadianceNode* m_pData;
	TVector m_offset; // check alignment
	unsigned int m_dimx;
	unsigned int m_dimy;
	unsigned int m_dimz;
	unsigned int m_nodeDimx;
	unsigned int m_nodeDimy;
	void Init(float step, float width, float height, float length, TVector& offset);
	bool GetNode(const TVector& inpos, TRndRadianceNodeHiRes& radianceNode, float& sunlightIntensity, const unsigned int beautylit);
	TRndRadiance();
	~TRndRadiance();
	void LoadFromArchive(TArchive& archive);
};

RND_FORCEINLINE void TRndRadianceColour::SetColor(float r, float g, float b) // FUNCTION: SHH 0x110f2da0 // FUNCTION: SHH360 0x82919968
{
	m_r = static_cast<unsigned char>(r >= RADIANCE_UNIT ? RADIANCE_MAX_COMPONENT : r * RADIANCE_MAX_COMPONENT);
	m_g = static_cast<unsigned char>(g >= RADIANCE_UNIT ? RADIANCE_MAX_COMPONENT : g * RADIANCE_MAX_COMPONENT);
	m_b = static_cast<unsigned char>(b >= RADIANCE_UNIT ? RADIANCE_MAX_COMPONENT : b * RADIANCE_MAX_COMPONENT);
}

inline TRndRadianceNode::TRndRadianceNode(const TRndColor& col) // FUNCTION: SHH 0x110f3050 // FUNCTION: SHH360 0x82919ab0
{
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColour(col.r, col.g, col.b);
}

inline void TRndRadianceColour::SetColor(unsigned short col)
{
#ifdef _XBOX
	m_r = static_cast<unsigned char>(col);
	m_g = static_cast<unsigned char>(col >> 5);
	m_b = static_cast<unsigned char>(col >> 10);
	m_bit = static_cast<unsigned char>(col >> 15);
#else
	m_ushort = col;
#endif
}





inline TRndRadianceColourHiRes::TRndRadianceColourHiRes() // FUNCTION: SHH 0x110f25b0 // FUNCTION: SHH360 0x82919e00
{
}





inline TRndRadianceColourHiRes::TRndRadianceColourHiRes(const TRndRadianceColour& col) // FUNCTION: SHH 0x110f2a30 // FUNCTION: SHH360 0x82919e18
{
	m_r = static_cast<float>(col.m_r) / RADIANCE_MAX_COMPONENT;
	m_g = static_cast<float>(col.m_g) / RADIANCE_MAX_COMPONENT;
	m_b = static_cast<float>(col.m_b) / RADIANCE_MAX_COMPONENT;
}

inline TRndRadianceColourHiRes::TRndRadianceColourHiRes(const TRndRadianceColourHiRes& col1, const TRndRadianceColourHiRes& col2, const float weight) // FUNCTION: SHH 0x110f2be0 // FUNCTION: SHH360 0x82919e90
{
	m_r = (col2.m_r - col1.m_r) * weight + col1.m_r;
	m_g = (col2.m_g - col1.m_g) * weight + col1.m_g;
	m_b = (col2.m_b - col1.m_b) * weight + col1.m_b;
}

#undef RADIANCE_UNIT
#undef RADIANCE_MAX_COMPONENT

inline void TRndRadianceColourHiRes::operator*=(const float scale) // FUNCTION: SHH 0x110f2870 // FUNCTION: SHH360 0x82919ed0
{
	m_r *= scale;
	m_g *= scale;
	m_b *= scale;
}

inline void TRndRadianceColourHiRes::operator+=(const TRndRadianceColourHiRes& col) // FUNCTION: SHH 0x110f2740 // FUNCTION: SHH360 0x82919ef8
{
	m_r += col.m_r;
	m_g += col.m_g;
	m_b += col.m_b;
}














inline TRndRadianceNodeHiRes::TRndRadianceNodeHiRes(const TRndColor& col) // FUNCTION: SHH 0x110f25d0 // FUNCTION: SHH360 0x82919f40
{
	m_sunLightAmount = 0.0f;
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColourHiRes(col.r, col.g, col.b);
}











































inline TRndRadianceNodeHiRes& TRndRadianceNodeHiRes::operator+=(const TRndRadianceNodeHiRes& node) // FUNCTION: SHH 0x110f26c0 // FUNCTION: SHH360 0x8291a090
{
	m_sunLightAmount += node.m_sunLightAmount;
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] += node.m_light[i];
	return *this;
}





inline TRndRadianceNodeHiRes& TRndRadianceNodeHiRes::operator/=(const float val) // FUNCTION: SHH 0x110f27d0 // FUNCTION: SHH360 0x8291a1c8
{
#ifdef _XBOX
	float scale = 1.0f / val;
#else
	float scale = 1.0 / val;
#endif
	m_sunLightAmount *= scale;
	for (unsigned int j = 0; j < 6; ++j)
		m_light[j] *= scale;
	return *this;
}


inline TRndRadianceNodeHiRes& TRndRadianceNodeHiRes::operator=(const TRndRadianceNode& node) // FUNCTION: SHH 0x110f28f0 // FUNCTION: SHH360 0x8291a2c0
{
	unsigned char sunlight = node.m_light[1].m_bit;
	sunlight |= node.m_light[2].m_bit << 1;
	sunlight |= node.m_light[3].m_bit << 2;
	sunlight |= node.m_light[4].m_bit << 3;
	sunlight |= node.m_light[5].m_bit << 4;
#ifdef _XBOX
	m_sunLightAmount = static_cast<float>(sunlight) / 31.0f;
#else
	m_sunLightAmount = static_cast<float>(sunlight) / 31.0;
#endif
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColourHiRes(node.m_light[i]);
	return *this;
}



inline TRndRadianceNodeHiRes::TRndRadianceNodeHiRes(const TRndRadianceNodeHiRes& node1, const TRndRadianceNodeHiRes& node2, const float weight) // FUNCTION: SHH 0x110f2af0 // FUNCTION: SHH360 0x8291a630
{
	m_sunLightAmount = (node2.m_sunLightAmount - node1.m_sunLightAmount) * weight + node1.m_sunLightAmount;
	for (unsigned int i = 0; i < 6; ++i)
		m_light[i] = TRndRadianceColourHiRes(node1.m_light[i], node2.m_light[i], weight);
}

inline const TRndColor TRndRadianceColourHiRes::GetRGB() // FUNCTION: SHH360 0x82942fc0 ?GetRGB@TRndRadianceColourHiRes@@QAA?BUTRndColor@@XZ
{
	return TRndColorConvert(m_r, m_g, m_b, 1.0f);
}

#endif
