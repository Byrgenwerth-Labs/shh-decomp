// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include "InstanceManager.h"
#endif
#include "SHV_IScreenFilterMgr.h"
#include "GOTypes.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
// The timer group is named for its owner.
enum { SCREEN_FILTER_TIMER_GROUP = 21 };
#include "StdAssert.h"








INSTANCE_IMPLEMENT(IScreenFilterMgr, IObject) // FUNCTION: SHH 0x10edf3f0 // FUNCTION: SHH 0x10edf400 // FUNCTION: SHH 0x10edf410 // FUNCTION: SHH 0x10edf420 // FUNCTION: SHH 0x10edf430 // FUNCTION: SHH360 0x82ba1de0 // FUNCTION: SHH360 0x82ba1df0 // FUNCTION: SHH360 0x82ba1e00 // FUNCTION: SHH360 0x82ba1e08 // FUNCTION: SHH360 0x82ba1e18



IScreenFilterMgr::IScreenFilterMgr() // FUNCTION: SHH 0x10edf470 // FUNCTION: SHH360 0x82ba1e48
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	managerFlags |= MANAGERFLAG_UNK8;
	Sleep_Allow(false);
	m_timerGroup = SCREEN_FILTER_TIMER_GROUP;
}



IScreenFilterMgr::~IScreenFilterMgr() // FUNCTION: SHH 0x10edf500 // FUNCTION: SHH360 0x82ba1ed0
{
}



bool IScreenFilterMgr::Init() // FUNCTION: SHH 0x10edf520 // FUNCTION: SHH360 0x82ba1ee0
{
	bool bSuccess = true;

	bSuccess = bSuccess && Parent::Init();

	m_bActive = false;

	return bSuccess;
}



void IScreenFilterMgr::SetScreenFilter(const TRGBA& color, float time_overall_including_in_out, float time_fadein, float time_fadeout) // FUNCTION: SHH 0x10edf570 // FUNCTION: SHH360 0x82ba1f28
{
	ASSERT(time_fadein >= 0);
	ASSERT(time_fadeout >= 0);
	ASSERT(time_overall_including_in_out >= time_fadein + time_fadeout);

	m_bActive = true;

	if (m_timeRemaining > 0.0f)
	{
		m_color_at_start = m_color_lastcomputed;
	}
	else
	{
		m_color_at_start = color;
		m_color_at_start.a = 0.0f;
	}

	m_color_target = color;
	m_timeRemaining = time_overall_including_in_out;
	m_timeTotal = time_overall_including_in_out;
	m_timeFadein = time_fadein;
	m_timeFadeout = time_fadeout;
}


void IScreenFilterMgr::StopScreenFilter() // FUNCTION: SHH 0x10edf710 // FUNCTION: SHH360 0x82ba2060
{
	m_timeRemaining = 0.0f;
}



void IScreenFilterMgr::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10edf730 // FUNCTION: SHH360 0x82ba2070
{
	Parent::Tick(params);
	m_timeRemaining -= params.elapsed;

}


void IScreenFilterMgr::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10edf770 // FUNCTION: SHH360 0x82ba24e0
{
	if (!m_bActive)
	{
		return;
	}

	m_color_lastcomputed = TRGBA(0.0f, 0.0f, 0.0f, 0.0f);

	if (m_timeRemaining > 0.0f)
	{

		if (m_timeRemaining < m_timeFadeout)
		{
			ASSERT(m_timeFadeout > 0);
			m_color_lastcomputed = m_color_target * (m_timeRemaining / m_timeFadeout);
		}
		else if (m_timeFadein > 0.0f && (m_timeTotal - m_timeRemaining) < m_timeFadein)
		{
			float t = (m_timeTotal - m_timeRemaining) / m_timeFadein;
			m_color_lastcomputed = m_color_target * t + m_color_at_start * (1.0f - t);
		}
		else
		{
			m_color_lastcomputed = m_color_target;
		}
	}
	else
	{
		m_bActive = false;
	}

	TRnd2DPrim::FullScreenRectangle(TColor(m_color_lastcomputed), true, 0.0f, true, TRndScene::GetDefaultUI2DListID());
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10edfd20 ??_GIScreenFilterMgr@@UAEPAXI@Z // FUNCTION: SHH360 0x82ba2480
// FUNCTION: SHH 0x10ee00b0 ??_G?$TScriptDefTemplate@UIScreenFilterMgr@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ba22f8
// FUNCTION: SHH 0x10edfd60 // FUNCTION: SHH360 0x82ba2100
// FUNCTION: SHH 0x10edfee0 // FUNCTION: SHH360 0x82ba2710
// FUNCTION: SHH 0x10edff10 // FUNCTION: SHH360 0x82ba21d8

// FUNCTION: SHH360 0x82ba1dd8 ??1?$TScriptDefTemplate@UIScreenFilterMgr@@@@UAA@XZ
// FUNCTION: SHH360 0x82ba1ea8 ?GetRTTIName@IScreenFilterMgr@@SAPBDXZ
// FUNCTION: SHH360 0x82ba20b8 ??0?$TScriptDefTemplate@UIScreenFilterMgr@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ba2348 ?GetRTTI@IScreenFilterMgr@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83198760 static ??__E__s_IScreenFilterMgrScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0af8 static ??__F__s_IScreenFilterMgrScriptDef@@YAXXZ
