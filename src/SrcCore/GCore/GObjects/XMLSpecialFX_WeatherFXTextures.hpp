#ifndef XMLSPECIALFX_WEATHERFXTEXTURES_HPP
#define XMLSPECIALFX_WEATHERFXTEXTURES_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"

struct TRndTexture;

struct TWeatherFXTextures : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10368550 // FUNCTION: SHH360 0x8274a4d8
	static const char* XML_GetName() { return "WeatherTextures"; }

	TWeatherFXTextures() // FUNCTION: SHH 0x103683e0 // FUNCTION: SHH360 0x8274a428
		: TXMLSpecialFX(XML_SFX_WEATHER_TEXTURES)
	{}

	virtual ~TWeatherFXTextures() // FUNCTION: SHH 0x10368ca0 // FUNCTION: SHH360 0x82751fb8
	{
		UnlockResources();
	}
	template <class T> void CommonSerialize(T& f);
	void FormatFilenameForPlatform(TString& name) { name.Path_StripExt(); }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368710 // FUNCTION: SHH360 0x8274a5d8
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368720 // FUNCTION: SHH360 0x8274a5e0
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x10368730 // FUNCTION: SHH360 0x8274a5e8
	virtual TXMLSpecialFX* CreateCopy();
	static void Lock(TResource<TRndTexture>& res, TString& name);
	static void Precache(TResource<TRndTexture>& res, TString& name);

	static void Unlock(TResource<TRndTexture>& res, TString& name) // FUNCTION: SHH 0x10368be0 // FUNCTION: SHH360 0x8274a838
	{
		if (res.IsPtrValid())
		{
			IStandard->base.pIF->pRes->Unlock(res);

			res = TResource<TRndTexture>::Null;
		}
	}

	void ToAllTextures(void (*func)(TResource<TRndTexture>&, TString&)) // FUNCTION: SHH 0x103689e0 // FUNCTION: SHH360 0x82745968
	{
		func(m_SnowTexture, m_SnowName);
		func(m_RainDiffuseTexture, m_RainName);
		func(m_RainNormalTexture, m_RainNormalName);
		func(m_RainSplashTexture, m_SplashName);
		func(m_FogTexture, m_FogName);
	}

	virtual void LockResources();
	virtual void PreCacheResources();
	virtual void UnlockResources();

	TResource<TRndTexture> m_SnowTexture; /* +0x014 */
	TResource<TRndTexture> m_RainDiffuseTexture; /* +0x018 */
	TResource<TRndTexture> m_RainNormalTexture; /* +0x01C */
	TResource<TRndTexture> m_RainSplashTexture; /* +0x020 */
	TResource<TRndTexture> m_FogTexture; /* +0x024 */
	TString m_SnowName; /* +0x028 */
	TString m_RainName; /* +0x02C */
	TString m_RainNormalName; /* +0x030 */
	TString m_SplashName; /* +0x034 */
	TString m_FogName; /* +0x038 */
}; // sizeof 0x3C

#include "StdMem_Track.h"

inline TXMLSpecialFX* TWeatherFXTextures::CreateCopy() // FUNCTION: SHH 0x10368750 // FUNCTION: SHH360 0x8274a7c0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherFXTextures* pNewFx = new TWeatherFXTextures;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

template <class T>
inline void TWeatherFXTextures::CommonSerialize(T& f)
{
	f.XML_Attr("SnowTexture", m_SnowName);
	f.XML_Attr("RainTexture", m_RainName);
	f.XML_Attr("RainNormalTexture", m_RainNormalName);
	f.XML_Attr("SplashTexture", m_SplashName);
	f.XML_Attr("FogTexture", m_FogName);

	FormatFilenameForPlatform(m_SnowName);
	FormatFilenameForPlatform(m_RainName);
	FormatFilenameForPlatform(m_RainNormalName);
	FormatFilenameForPlatform(m_SplashName);
	FormatFilenameForPlatform(m_FogName);
}

inline void TWeatherFXTextures::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10368570 // FUNCTION: SHH360 0x82759be8
{
	TXMLSpecialFX::XML_Serialize(f);
	CommonSerialize(f);
}

inline void TWeatherFXTextures::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x103685a0 // FUNCTION: SHH360 0x8274a778
{
	TXMLSpecialFX::Dbg_Serialize(f);
	CommonSerialize(f);
}

inline void TWeatherFXTextures::Lock(TResource<TRndTexture>& res, TString& name) // FUNCTION: SHH 0x10368870 // FUNCTION: SHH360 0x82752038
{
	if (!name.IsEmpty() && !res.IsPtrValid())
	{
		IStandard->base.pIF->pRes->GetResource(res, *name, RESOURCETYPE_TEXTURE);

		IStandard->base.pIF->Res()->Lock(res.m_pResBase, 0);
	}
}

inline void TWeatherFXTextures::Precache(TResource<TRndTexture>& res, TString& name) // FUNCTION: SHH 0x10368ac0 // FUNCTION: SHH360 0x82752120
{
	if (!name.IsEmpty())
	{
		IStandard->base.pIF->pRes->PreCache(res, name, RESOURCETYPE_TEXTURE);

	}
}

inline void TWeatherFXTextures::LockResources() // FUNCTION: SHH 0x10368820 // FUNCTION: SHH360 0x827521e0
{
	Mem_PushCategory("Weather Textures", MEMORYGROUP_FX_UI);
	ToAllTextures(Lock);
	Mem_PopCategory("Weather Textures");
}

#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"

inline void TWeatherFXTextures::PreCacheResources() // FUNCTION: SHH 0x10368a70 // FUNCTION: SHH360 0x82752240
{
	ToAllTextures(Precache);
	g_pRndWeatherMgr->GetFogManager().PreCache();
}

inline void TWeatherFXTextures::UnlockResources() // FUNCTION: SHH 0x10368bc0 // FUNCTION: SHH360 0x8274a8b8
{
	ToAllTextures(Unlock);
}

inline TXMLSpecialFX& TWeatherFXTextures::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x103685d0 // FUNCTION: SHH360 0x8274a4f0
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TWeatherFXTextures& other = static_cast<const TWeatherFXTextures&>(otherEffect);

	UnlockResources();
	m_SnowName = other.m_SnowName;
	m_RainName = other.m_RainName;
	m_RainNormalName = other.m_RainNormalName;
	m_SplashName = other.m_SplashName;
	m_FogName = other.m_FogName;
	LockResources();

	return *this;
}

#endif
