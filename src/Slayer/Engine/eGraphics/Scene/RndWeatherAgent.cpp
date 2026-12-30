#include "RndWeatherAgent.h"
#include "../Components/rndWeatherMgr.h"
#include "../system/RndCameraState.hpp"





TRndWeatherAgent::TRndWeatherAgent() // FUNCTION: SHH 0x11142180 // FUNCTION: SHH360 0x82960470
{
	InitLists(1, 0, 1);
}



TRndWeatherAgent::~TRndWeatherAgent() // FUNCTION: SHH 0x11142210 // FUNCTION: SHH360 0x829604d8
{
}





void TRndWeatherAgent::Execute() // FUNCTION: SHH 0x11142290 // FUNCTION: SHH360 0x82960530
{
#ifdef _XBOX
	if (g_pRndWeatherMgr && g_pRndWeatherMgr->GetRenderThreadFogData().GetEnabled())
		g_pRndWeatherMgr->GetRenderThreadFogData().Render(TRndCameraState::GetCurrent());
#else
	if (g_pRndWeatherMgr && g_pRndWeatherMgr->GetFogManager().GetEnabled())
		g_pRndWeatherMgr->GetFogManager().Render(TRndCameraState::GetCurrent());
#endif
}










































// FUNCTION: SHH 0x11142340 // FUNCTION: SHH360 0x829605e0
// FUNCTION: SHH360 0x82960468 ?GetRenderThreadFogData@TRndWeatherManager@@QAAAAUTRndWeatherFog@@XZ
