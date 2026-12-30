#include "IAudioFermata.h"
#include "InstanceManager.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "ILevelProperties.h"
#include "../IAudioBound.h"
#include "../IAudioManager.h"
#include "StdDynArray.hpp"






















INSTANCE_IMPLEMENT(IAudioFermata, IAudio) // FUNCTION: SHH 0x104b5b40 // FUNCTION: SHH 0x104b5b50 // FUNCTION: SHH 0x104b5b60 // FUNCTION: SHH 0x104b5b70 // FUNCTION: SHH 0x104b5b80 // FUNCTION: SHH360 0x824f1388 // FUNCTION: SHH360 0x824f1398 // FUNCTION: SHH360 0x824f13a8 // FUNCTION: SHH360 0x824f13b0 // FUNCTION: SHH360 0x824f13c0



IAudioFermata::IAudioFermata() : m_fVelocity(0.001f) // FUNCTION: SHH 0x104b5bc0 // FUNCTION: SHH360 0x824f13f0
{
}


IAudioFermata::~IAudioFermata() // FUNCTION: SHH 0x104b5c00 // FUNCTION: SHH360 0x824f1460
{
}
bool IAudioFermata::Init() // FUNCTION: SHH 0x104b5c20 // FUNCTION: SHH360 0x824f1bf0
{
	if (IObject::Init())
	{
		IAudioManager::GetSingleton()->Register(this);
		if (m_triggerType == ATT_BOUND_TRIGGERED)
		{
			for (unsigned int i = 0; i < mBoundList.Length(); ++i)
			{
#ifdef _XBOX
				IAudioBound* pAudioBound = rtti_cast<IAudioBound>(mBoundList.At(i));
#else
				IAudioBound* pAudioBound = rtti_cast<IAudioBound>(mBoundList.At(i).GetPtr());
#endif
				if (pAudioBound)
				{
					mAudioBoundList.Add(pAudioBound);
				}
			}
		}
		return true;
	}
	return false;

}
void IAudioFermata::SlayEd_Init() // FUNCTION: SHH 0x104b5d40 // FUNCTION: SHH360 0x824f1470
{
#ifndef _XBOX
	Init();

	ILevelProperties::GetGlobalInstance()->GetSoundCategory(mSound.GetSoundBankName(), mSound.GetCueName(), m_soundCategory);

#endif
}


void IAudioFermata::Prop_Serialize() // FUNCTION: SHH 0x104b5d80 // FUNCTION: SHH360 0x824f1478
{
	TScriptDef* pDef = GetClassScriptDef();
	pDef->Prop_AddFlt("Velocity", m_fVelocity, 0, 0.0f, 0.1f)->SetHelpText("The speed at which attenuation occurs.  The higher the number, the faster the attenuation.");
	IAudio::Prop_Serialize();



}


void IAudioFermata::Trigger() // FUNCTION: SHH 0x104b5de0 // FUNCTION: SHH360 0x824f14e0
{
	if (!m_bIsTriggered)
	{
		m_bIsTriggered = true;
		TSoundAPI::GetSingleton()->StartFermata(m_fVelocity);
	}

}


void IAudioFermata::UnTrigger() // FUNCTION: SHH 0x104b5e20 // FUNCTION: SHH360 0x824f1528
{
	if (m_bIsTriggered)
	{
		m_bIsTriggered = false;
		TSoundAPI::GetSingleton()->StopFermata();
	}

}


void IAudioFermata::Ghost() // FUNCTION: SHH 0x104b5e50 // FUNCTION: SHH360 0x824f1560
{
	m_bDisabled = true;
}


void IAudioFermata::UnGhost() // FUNCTION: SHH 0x104b5e70 // FUNCTION: SHH360 0x824f1570
{
	m_bDisabled = false;
}


void IAudioFermata::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104b5e90 // FUNCTION: SHH360 0x824f1580
{
#ifndef _XBOX
	IAudio::SlayEd_QueryDrawInfo(dList);
#endif
}


void IAudioFermata::UpdateTriggers(float fElapsed) // FUNCTION: SHH 0x104b5eb0 // FUNCTION: SHH360 0x824f19e8
{
	if (m_triggerType != ATT_EVENT_TRIGGERED && !m_bDisabled)
	{



		bool bTrigger = false;
		switch (m_triggerType)
		{
		case ATT_BOUND_TRIGGERED:
			for (unsigned int i = 0; i < mAudioBoundList.Length(); ++i)
			{
				if (IAudioManager::GetSingleton()->IsBoundTriggered(mAudioBoundList.At(i).GetPtr()))
				{
					bTrigger = true;
					break;
				}
			}
			break;
		}

		if (bTrigger != m_bLastTriggerState)
		{
			if (bTrigger)
			{
				Trigger();
			}
			else
			{
				UnTrigger();
			}
			m_bLastTriggerState = bTrigger;
		}


	}
}

void IAudioFermata::DisplayDebugInfo() // FUNCTION: SHH 0x104b5fb0 // FUNCTION: SHH360 0x824f1ac8
{
	switch (m_triggerType)
	{
	case ATT_BOUND_TRIGGERED:
		for (unsigned int i = 0; i < mBoundList.Length(); ++i)
		{
			if (mBoundList.At(i) != NULL)
			{
				IAudioBound* pAudioBound = rtti_cast<IAudioBound>(mBoundList.At(i).GetPtr());
				if (pAudioBound)
				{
					pAudioBound->DisplayDebugInfo();
				}
			}
		}
		break;
	}
}


void IAudioFermata::SlayEd_Link(IInstance* pInstance) // FUNCTION: SHH 0x104b6080 // FUNCTION: SHH360 0x824f1588
{
#ifndef _XBOX
	IAudioBound* pAudioBound = rtti_cast<IAudioBound>(pInstance);
	if (pAudioBound)
	{
		if (!mBoundList.Contains(pAudioBound))
		{
			mBoundList.Add(pAudioBound);
		}
	}
#endif
}

void IAudioFermata::SetVolume(float fVolume) // FUNCTION: SHH 0x104b6180 // FUNCTION: SHH360 0x824f1590
{

}




// Compiler-generated in this object:
// FUNCTION: SHH 0x104b6470 ??_EIAudioFermata@@UAEPAXI@Z // FUNCTION: SHH360 0x824f1950
// FUNCTION: SHH 0x104b6800 ??_G?$TScriptDefTemplate@UIAudioFermata@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824f17c8





// FUNCTION: SHH 0x104b64b0 ?CreateInstance@?$TScriptDefTemplate@UIAudioFermata@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824f15e0
// FUNCTION: SHH 0x104b6630 ?GetTypeInfo@?$TScriptDefTemplate@UIAudioFermata@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824f19b0
// FUNCTION: SHH 0x104b6660 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudioFermata@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824f16b8

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x824f1380 ??1?$TScriptDefTemplate@UIAudioFermata@@@@UAA@XZ
// FUNCTION: SHH360 0x824f1438 ?GetRTTIName@IAudioFermata@@SAPBDXZ
// FUNCTION: SHH360 0x824f1598 ??0?$TScriptDefTemplate@UIAudioFermata@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x824f1818 ?GetRTTI@IAudioFermata@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83190568 static ??__E__s_IAudioFermataScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dea20 static ??__F__s_IAudioFermataScriptDef@@YAXXZ
