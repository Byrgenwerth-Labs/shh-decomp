#include "XMLSpecialFXDisplayObject.h"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"
#include "StdMemory.h"
#include "GCoreReal.h"







void TXML_SFX_WeatherTexture_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10807ee0 // FUNCTION: SHH360 0x827376d8
{
	if (m_Initialised)
		return;

	m_Initialised = true;
	PushNewState(pInitialState, 0);
}

void TXML_SFX_WeatherTexture_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10807f20 // FUNCTION: SHH360 0x82737708
{
	ASSERT(pNewState->IsType( XML_SFX_WEATHER_TEXTURES ));
	if (!pNewState->IsType( XML_SFX_WEATHER_TEXTURES ))
	{
		return;
	}

	const TWeatherFXTextures* pState = static_cast<const TWeatherFXTextures*>(pNewState);
	g_pRndWeatherMgr->SetSnowTextures(pState->m_SnowTexture);
	g_pRndWeatherMgr->SetRainTextures(pState->m_RainDiffuseTexture, pState->m_RainNormalTexture, pState->m_RainSplashTexture);






	m_CurrentState = *pNewState;
}



void TXML_SFX_WeatherFog_DisplayObj::CopyParametersToFogManager(const TWeatherFogFX& data) // FUNCTION: SHH 0x10807fd0 // FUNCTION: SHH360 0x82738b88
{
	TRndWeatherFog& fog = g_pRndWeatherMgr->GetFogManager();

	TRndWeatherFog::Settings settings(data.m_Settings);
	settings.m_Color.r /= GCORE_REAL(255.0);
	settings.m_Color.g /= GCORE_REAL(255.0);
	settings.m_Color.b /= GCORE_REAL(255.0);
	settings.m_Color.a /= GCORE_REAL(255.0);

	fog.ReplaceSettings(settings);
}


void TXML_SFX_WeatherFog_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10808090 // FUNCTION: SHH360 0x82738c10
{
	if (m_Initialised)
		return;
	m_Initialised = true;


	Mem_PushCategory("Weather Fog", MEMORYGROUP_FX_UI);


	m_CurrentState = *pInitialState;

	CopyParametersToFogManager(m_CurrentState);
	g_pRndWeatherMgr->Enable(0, false, m_CurrentState.m_enable, true);



	Mem_PopCategory("Weather Fog");
}

void TXML_SFX_WeatherFog_DisplayObj::UpdateEffect() // FUNCTION: SHH 0x10808120 // FUNCTION: SHH360 0x82738c98
{
	g_pRndWeatherMgr->GetFogManager().SetEnabled(m_CurrentState.m_enable);
	CopyParametersToFogManager(m_CurrentState);
}




void TXML_SFX_WeatherParticleFog_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10808170 // FUNCTION: SHH360 0x82737790
{
	if (m_Initialised)
		return;
	m_Initialised = true;


	Mem_PushCategory("Weather Particle Fog", MEMORYGROUP_FX_UI);


	m_CurrentState = *pInitialState;

	g_pRndWeatherMgr->GetParticleFogManager().ApplyParams(m_CurrentState.m_farFogParams);

	g_pRndWeatherMgr->EnableParticleFog(m_CurrentState.m_enable);


	Mem_PopCategory("Weather Particle Fog");
}

void TXML_SFX_WeatherParticleFog_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10808250 // FUNCTION: SHH360 0x82738cb0
{
	DisplayObjectBase<TWeatherParticleFogFX>::PushNewState(pNewState, channel);
	if (pNewState != &m_ZeroState)
	{
		InitOnce();
	}
}



void TXML_SFX_WeatherParticleFog_DisplayObj::UpdateEffect() // FUNCTION: SHH 0x10808290 // FUNCTION: SHH360 0x82738488
{

	g_pRndWeatherMgr->EnableParticleFog(m_CurrentState.m_enable);
	g_pRndWeatherMgr->GetParticleFogManager().ApplyParams(m_CurrentState.m_farFogParams);
	if (m_CurrentState.m_particleFogTexture != TResource<TRndTexture>::Null)
		TRndWeatherParticleFog::SetTexture(m_CurrentState.m_particleFogTexture);


}


void TXML_SFX_WeatherParticleFog_DisplayObj::InitOnce() // FUNCTION: SHH 0x10808350 // FUNCTION: SHH360 0x82737848
{
}


void TXML_SFX_WeatherRain_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10808360 // FUNCTION: SHH360 0x82738530
{
	if (m_Initialised)
		return;
	m_Initialised = true;


	Mem_PushCategory("Weather Rain", MEMORYGROUP_FX_UI);


	m_CurrentState = *pInitialState;


	LoadResources();
	g_pRndWeatherMgr->SetWind(m_CurrentState.m_windDirection, m_CurrentState.m_windMagnitude, m_CurrentState.m_windChangeMin, m_CurrentState.m_windChangeMax);
	g_pRndWeatherMgr->Enable(1, m_CurrentState.m_enable, m_CurrentState.m_enableFog, true);

	g_pRndWeatherMgr->SetIntensity(m_CurrentState.m_intensityMin, m_CurrentState.m_changeTimeMin, m_CurrentState.m_changeTimeMax, m_CurrentState.m_intensity);

	g_pRndWeatherMgr->SetBlockableByGeometryState(m_CurrentState.m_blockableByGeometry);
	g_pRndWeatherMgr->SetRainSplashOpacity(m_CurrentState.m_rainSplashOpacity);
	g_pRndWeatherMgr->SetRainSplashSizeStart(m_CurrentState.m_rainSplashSizeStart);
	g_pRndWeatherMgr->SetRainSplashSizeEndRange(m_CurrentState.m_rainSplashSizeEndMin, m_CurrentState.m_rainSplashSizeEndMax);
	g_pRndWeatherMgr->SetRainSplashLifeSpanRange(m_CurrentState.m_rainSplashLifeSpanMin, m_CurrentState.m_rainSplashLifeSpanMax);
	g_pRndWeatherMgr->SetRainSplashSpawningCharacterBias(m_CurrentState.m_rainSplashSpawningCharacterBias);


	Mem_PopCategory("Weather Rain");
}

void TXML_SFX_WeatherRain_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10808620 // FUNCTION: SHH360 0x82738cb8
{
	DisplayObjectBase<TWeatherRainFX>::PushNewState(pNewState, channel);
	if (pNewState != &m_ZeroState)
	{
		InitOnce();
	}
}

void TXML_SFX_WeatherRain_DisplayObj::LoadResources() // FUNCTION: SHH 0x10808660 // FUNCTION: SHH360 0x82737850
{
}






void TXML_SFX_WeatherRain_DisplayObj::UpdateEffect() // FUNCTION: SHH 0x10808670 // FUNCTION: SHH360 0x82737858
{



















	g_pRndWeatherMgr->Enable(1, m_CurrentState.m_enable, m_CurrentState.m_enableFog, m_CurrentState.m_enable);






	g_pRndWeatherMgr->SetIntensity(m_CurrentState.m_intensityMin, m_CurrentState.m_changeTimeMin, m_CurrentState.m_changeTimeMax, m_CurrentState.m_intensity);

	g_pRndWeatherMgr->SetBlockableByGeometryState(m_CurrentState.m_blockableByGeometry);


	g_pRndWeatherMgr->SetRainSplashOpacity(m_CurrentState.m_rainSplashOpacity);
	g_pRndWeatherMgr->SetRainSplashSizeStart(m_CurrentState.m_rainSplashSizeStart);
	g_pRndWeatherMgr->SetRainSplashSizeEndRange(m_CurrentState.m_rainSplashSizeEndMin, m_CurrentState.m_rainSplashSizeEndMax);
	g_pRndWeatherMgr->SetRainSplashLifeSpanRange(m_CurrentState.m_rainSplashLifeSpanMin, m_CurrentState.m_rainSplashLifeSpanMax);
	g_pRndWeatherMgr->SetRainSplashSpawningCharacterBias(m_CurrentState.m_rainSplashSpawningCharacterBias);
}

void TXML_SFX_WeatherRain_DisplayObj::InitOnce() // FUNCTION: SHH 0x10808870 // MATCH-PENDING: R17, two code-free statements (lines 231-232) at X360 _d lines 228-232 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82737940
{



	g_pRndWeatherMgr->SetWind(m_CurrentState.m_windDirection, m_CurrentState.m_windMagnitude, m_CurrentState.m_windChangeMin, m_CurrentState.m_windChangeMax);



	if (0) {}
	if (0) {}
	g_pRndWeatherMgr->SetBlockableByGeometryState(m_CurrentState.m_blockableByGeometry);


	g_pRndWeatherMgr->SetRainSplashOpacity(m_CurrentState.m_rainSplashOpacity);
	g_pRndWeatherMgr->SetRainSplashSizeStart(m_CurrentState.m_rainSplashSizeStart);
	g_pRndWeatherMgr->SetRainSplashSizeEndRange(m_CurrentState.m_rainSplashSizeEndMin, m_CurrentState.m_rainSplashSizeEndMax);
	g_pRndWeatherMgr->SetRainSplashLifeSpanRange(m_CurrentState.m_rainSplashLifeSpanMin, m_CurrentState.m_rainSplashLifeSpanMax);
	g_pRndWeatherMgr->SetRainSplashSpawningCharacterBias(m_CurrentState.m_rainSplashSpawningCharacterBias);
}


void TXML_SFX_WeatherSnow_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10808a50 // FUNCTION: SHH360 0x827379e0
{
	if (m_Initialised)
		return;
	m_Initialised = true;


	Mem_PushCategory("Weather Snow", MEMORYGROUP_FX_UI);


	m_CurrentState = *pInitialState;

	g_pRndWeatherMgr->SetWind(m_CurrentState.m_windDirection, m_CurrentState.m_windMagnitude, m_CurrentState.m_windChangeMin, m_CurrentState.m_windChangeMax);
	g_pRndWeatherMgr->Enable(2, m_CurrentState.m_enable, m_CurrentState.m_enableFog, true);
	g_pRndWeatherMgr->SetIntensity(m_CurrentState.m_intensityMin, m_CurrentState.m_changeTimeMin, m_CurrentState.m_changeTimeMax, m_CurrentState.m_intensity);

	g_pRndWeatherMgr->SetFogIntensity(m_CurrentState.m_enableFog == true ? m_CurrentState.m_weatherFogIntensity : 0.0f);

	g_pRndWeatherMgr->SetBlockableByGeometryState(m_CurrentState.m_blockableByGeometry);
	g_pRndWeatherMgr->GetSnowManager().SetSnowSize(m_CurrentState.m_snowSizeMin, m_CurrentState.m_snowSizeMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowLifeSpan(m_CurrentState.m_snowLifeSpanMin, m_CurrentState.m_snowLifeSpanMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowGravity(m_CurrentState.m_snowGravityMin, m_CurrentState.m_snowGravityMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowDensity(m_CurrentState.m_snowDensityMin, m_CurrentState.m_snowDensityMax);

	Mem_PopCategory("Weather Snow");
}
void TXML_SFX_WeatherSnow_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10808d40 // FUNCTION: SHH360 0x82738d08
{
	DisplayObjectBase<TWeatherSnowFX>::PushNewState(pNewState, channel);
	if (pNewState != &m_ZeroState)
	{
		InitOnce();
	}
}

void TXML_SFX_WeatherSnow_DisplayObj::UpdateEffect() // FUNCTION: SHH 0x10808d80 // FUNCTION: SHH360 0x82737b18
{

	g_pRndWeatherMgr->Enable(2, m_CurrentState.m_enable, m_CurrentState.m_enableFog, m_CurrentState.m_enable);




	g_pRndWeatherMgr->SetIntensity(m_CurrentState.m_intensityMin, m_CurrentState.m_changeTimeMin, m_CurrentState.m_changeTimeMax, m_CurrentState.m_intensity);

	g_pRndWeatherMgr->SetFogIntensity(m_CurrentState.m_enableFog == true ? m_CurrentState.m_weatherFogIntensity : 0.0f);
	g_pRndWeatherMgr->SetBlockableByGeometryState(m_CurrentState.m_blockableByGeometry);
	g_pRndWeatherMgr->GetSnowManager().SetSnowSize(m_CurrentState.m_snowSizeMin, m_CurrentState.m_snowSizeMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowLifeSpan(m_CurrentState.m_snowLifeSpanMin, m_CurrentState.m_snowLifeSpanMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowGravity(m_CurrentState.m_snowGravityMin, m_CurrentState.m_snowGravityMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowDensity(m_CurrentState.m_snowDensityMin, m_CurrentState.m_snowDensityMax);
}

void TXML_SFX_WeatherSnow_DisplayObj::InitOnce() // FUNCTION: SHH 0x10808fc0 // MATCH-PENDING: R17, two code-free statements (lines 305-306) at X360 _d lines 303-306 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82737c08
{



	g_pRndWeatherMgr->SetWind(m_CurrentState.m_windDirection, m_CurrentState.m_windMagnitude, m_CurrentState.m_windChangeMin, m_CurrentState.m_windChangeMax);


	if (0) {}
	if (0) {}
	g_pRndWeatherMgr->SetBlockableByGeometryState(m_CurrentState.m_blockableByGeometry);

	g_pRndWeatherMgr->GetSnowManager().SetSnowSize(m_CurrentState.m_snowSizeMin, m_CurrentState.m_snowSizeMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowLifeSpan(m_CurrentState.m_snowLifeSpanMin, m_CurrentState.m_snowLifeSpanMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowGravity(m_CurrentState.m_snowGravityMin, m_CurrentState.m_snowGravityMax);
	g_pRndWeatherMgr->GetSnowManager().SetSnowDensity(m_CurrentState.m_snowDensityMin, m_CurrentState.m_snowDensityMax);
}

void TXML_SFX_MotionBlur_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x108091b0 // FUNCTION: SHH360 0x82737cb0
{
	if (m_Initialised)
		return;

	m_Initialised = true;
	m_CurrentState = *pInitialState;
}

bool TXML_SFX_MotionBlur_DisplayObj::Tick(float elapsed) // FUNCTION: SHH 0x108091f0 // FUNCTION: SHH360 0x82738d58
{
	if (DisplayObjectBase<TMotionBlurFX>::Tick(elapsed))
	{
		m_CurrentState.SetRnDEffect(0);
	}
	return true;
}



void TXML_SFX_HeatHaze_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10809230 // FUNCTION: SHH360 0x82737ce0
{
	if (m_Initialised)
		return;

	m_Initialised = true;
	m_CurrentState = *pInitialState;
}

bool TXML_SFX_HeatHaze_DisplayObj::Tick(float elapsed) // FUNCTION: SHH 0x10809270 // FUNCTION: SHH360 0x82738db0
{
	if (DisplayObjectBase<THeatHazeFX>::Tick(elapsed))
	{
		m_CurrentState.SetRnDEffect(0);
	}
	return true;
}

// FUNCTION: SHH 0x10809d50 ?PushNewState@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x82738660
template void DisplayObjectBase<TWeatherParticleFogFX>::PushNewState(TXMLSpecialFX const*, int);
// FUNCTION: SHH 0x10809f10 ?PushNewState@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x82738780
template void DisplayObjectBase<TWeatherRainFX>::PushNewState(TXMLSpecialFX const*, int);
// FUNCTION: SHH 0x1080a0c0 ?PushNewState@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXPBUTXMLSpecialFX@@H@Z // FUNCTION: SHH360 0x827388a8
template void DisplayObjectBase<TWeatherSnowFX>::PushNewState(TXMLSpecialFX const*, int);
// FUNCTION: SHH 0x1080a270 ?Tick@?$DisplayObjectBase@UTMotionBlurFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x827389d0
template bool DisplayObjectBase<TMotionBlurFX>::Tick(float);
// FUNCTION: SHH 0x1080a3c0 ?Tick@?$DisplayObjectBase@UTHeatHazeFX@@@@UAE_NM@Z // FUNCTION: SHH360 0x82738ab0
template bool DisplayObjectBase<THeatHazeFX>::Tick(float);
// FUNCTION: SHH 0x1080a510 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEHXZ // FUNCTION: SHH360 0x82737d10
template int DisplayObjectBase<TWeatherParticleFogFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080a5c0 ?EnableChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82737d78
template void DisplayObjectBase<TWeatherParticleFogFX>::EnableChannel(int);
// FUNCTION: SHH 0x1080a650 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82737df0
template void DisplayObjectBase<TWeatherParticleFogFX>::SetupTransitionToChannel(int);
// FUNCTION: SHH 0x1080a760 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEHXZ // FUNCTION: SHH360 0x82737ea8
template int DisplayObjectBase<TWeatherRainFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080a810 ?EnableChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82737f10
template void DisplayObjectBase<TWeatherRainFX>::EnableChannel(int);
// FUNCTION: SHH 0x1080a8a0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82737f88
template void DisplayObjectBase<TWeatherRainFX>::SetupTransitionToChannel(int);
// FUNCTION: SHH 0x1080a9a0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEHXZ // FUNCTION: SHH360 0x82738048
template int DisplayObjectBase<TWeatherSnowFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080aa50 ?EnableChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEXH@Z // FUNCTION: SHH360 0x827380b0
template void DisplayObjectBase<TWeatherSnowFX>::EnableChannel(int);
// FUNCTION: SHH 0x1080aae0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEXH@Z // FUNCTION: SHH360 0x82738128
template void DisplayObjectBase<TWeatherSnowFX>::SetupTransitionToChannel(int);
// FUNCTION: SHH 0x1080abe0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEHXZ // FUNCTION: SHH360 0x827381e8
template int DisplayObjectBase<TMotionBlurFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080ac90 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEMXZ // FUNCTION: SHH360 0x82738250
template float DisplayObjectBase<TMotionBlurFX>::CalculateNormalizedInterpolant();
// FUNCTION: SHH 0x1080adc0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEHXZ // FUNCTION: SHH360 0x827382a8
template int DisplayObjectBase<THeatHazeFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080ae70 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEMXZ // FUNCTION: SHH360 0x82738310
template float DisplayObjectBase<THeatHazeFX>::CalculateNormalizedInterpolant();

// FUNCTION: SHH 0x108097a0 ??0Settings@TRndWeatherFog@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82738368

// FUNCTION: SHH360 0x82737068 ?SetEnabled@TRndWeatherFog@@QAAX_N@Z
// FUNCTION: SHH360 0x82737070 ?ReplaceSettings@TRndWeatherFog@@QAAXABUSettings@1@@Z
// FUNCTION: SHH360 0x82737080 ?SetBlockableByGeometryState@TRndWeatherParticleSys@@QAAX_N@Z
// FUNCTION: SHH360 0x82737088 ?Enable@TRndWeatherParticleFog@@QAAX_N@Z
// FUNCTION: SHH360 0x827370c8 ?SetTexture@TRndWeatherParticleFog@@SAXAAU?$TResource@UTRndTexture@@@@@Z
// FUNCTION: SHH360 0x827370e8 ?ApplyParams@TRndWeatherParticleFog@@QAAXABUTParams@1@@Z
// FUNCTION: SHH360 0x827370f8 ?SetRainSplashOpacity@TRndRainSplash@@QAAXM@Z
// FUNCTION: SHH360 0x82737100 ?SetRainSplashSizeStart@TRndRainSplash@@QAAXM@Z
// FUNCTION: SHH360 0x82737108 ?SetRainSplashSizeEndRange@TRndRainSplash@@QAAXMM@Z
// FUNCTION: SHH360 0x82737118 ?SetRainSplashLifeSpanRange@TRndRainSplash@@QAAXMM@Z
// FUNCTION: SHH360 0x82737128 ?SetRainSplashSpawningCharacterBias@TRndRainSplash@@QAAXM@Z
// FUNCTION: SHH360 0x82737130 ?Enable@TRndWeatherRain@@QAAX_N@Z
// FUNCTION: SHH360 0x82737138 ?SetForce@TRndWeatherRain@@QAAX_N@Z
// FUNCTION: SHH360 0x82737140 ?GetRainSplashManager@TRndWeatherRain@@QAAAAUTRndRainSplash@@XZ
// FUNCTION: SHH360 0x82737148 ?SetSnowSize@TRndWeatherSnow@@QAAXMM@Z
// FUNCTION: SHH360 0x82737158 ?SetSnowLifeSpan@TRndWeatherSnow@@QAAXMM@Z
// FUNCTION: SHH360 0x82737168 ?SetSnowGravity@TRndWeatherSnow@@QAAXMM@Z
// FUNCTION: SHH360 0x82737178 ?SetSnowDensity@TRndWeatherSnow@@QAAXMM@Z
// FUNCTION: SHH360 0x82737188 ?Enable@TRndWeatherSnow@@QAAX_N@Z
// FUNCTION: SHH360 0x82737190 ?SetForce@TRndWeatherSnow@@QAAX_N@Z
// FUNCTION: SHH360 0x82737240 ?EnableParticleFog@TRndWeatherManager@@QAAX_N@Z
// FUNCTION: SHH360 0x82737370 ?GetSnowManager@TRndWeatherManager@@QAAAAUTRndWeatherSnow@@XZ
// FUNCTION: SHH360 0x82737378 ?GetFogManager@TRndWeatherManager@@QAAAAUTRndWeatherFog@@XZ
// FUNCTION: SHH360 0x82737380 ?GetParticleFogManager@TRndWeatherManager@@QAAAAUTRndWeatherParticleFog@@XZ
// FUNCTION: SHH360 0x82737388 ?SetIntensity@TRndWeatherManager@@QAAXMMMM@Z
// FUNCTION: SHH360 0x82737390 ?SetFogIntensity@TRndWeatherManager@@QAAXM@Z
// FUNCTION: SHH360 0x82737398 ?SetWind@TRndWeatherManager@@QAAXMMMM@Z
// FUNCTION: SHH360 0x827373a0 ?SetRainSplashOpacity@TRndWeatherManager@@QAAXM@Z
// FUNCTION: SHH360 0x827373a8 ?SetRainSplashSizeStart@TRndWeatherManager@@QAAXM@Z
// FUNCTION: SHH360 0x827373b0 ?SetRainSplashSizeEndRange@TRndWeatherManager@@QAAXMM@Z
// FUNCTION: SHH360 0x827373c0 ?SetRainSplashLifeSpanRange@TRndWeatherManager@@QAAXMM@Z
// FUNCTION: SHH360 0x827373d0 ?SetRainSplashSpawningCharacterBias@TRndWeatherManager@@QAAXM@Z
// FUNCTION: SHH360 0x827373d8 ?SetBlockableByGeometryState@TRndWeatherManager@@QAAX_N@Z
// FUNCTION: SHH360 0x82737448 ?GetRampTime@TXMLSpecialFX@@QAAMXZ
// FUNCTION: SHH360 0x82737450 ?IsType@TXMLSpecialFX@@QBA_NW4XMLSpecialFXType@@@Z
// FUNCTION: SHH360 0x82737468 ??4TWeatherParticleFogFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827374e8 ??4TWeatherRainFX@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827375e0 ??4TWeatherSnowFX@@QAAAAU0@ABU0@@Z
