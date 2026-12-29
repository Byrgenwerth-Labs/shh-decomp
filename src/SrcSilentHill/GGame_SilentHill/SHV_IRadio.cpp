#include "SHV_IRadio.h"
#include "InstanceManager.h"
#include "GO.h"
#include "SHV_IType.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "StdSimple.h"
#include "StdMathInclude.h"
#include "StdTimer.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"

// Names for the radio proximity and volume constants are inferred from their use.
static const float RADIO_POLL_INTERVAL = 0.25f;
enum { RADIO_RADIUS = 1200, RADIO_HEIGHT = 72 };

#define RADIO_MIN_VOLUME 0.05f
#define RADIO_FADE_IN_RATE 4.0f
#define RADIO_FADE_OUT_RATE 2.0f
#define RADIO_MIN_DECIBELS -28.0f




















INSTANCE_IMPLEMENT(ISilentHillRadioControl, IEntity) // FUNCTION: SHH 0x10dd75c0 // FUNCTION: SHH 0x10dd75d0 // FUNCTION: SHH 0x10dd75e0 // FUNCTION: SHH 0x10dd75f0 // FUNCTION: SHH 0x10dd7600 // FUNCTION: SHH360 0x82aee710 // FUNCTION: SHH360 0x82aee720 // FUNCTION: SHH360 0x82aee730 // FUNCTION: SHH360 0x82aee738 // FUNCTION: SHH360 0x82aee748

ISilentHillRadioControl::ISilentHillRadioControl() // FUNCTION: SHH 0x10dd7640 // FUNCTION: SHH360 0x82aee778
{

}

bool ISilentHillRadioControl::Init() // FUNCTION: SHH 0x10dd7660 // FUNCTION: SHH360 0x82aee7e8
{
	if (!Parent::Init())
		return false;

	return true;
}

void ISilentHillRadioControl::Trigger() // FUNCTION: SHH 0x10dd7680 // FUNCTION: SHH360 0x82aee818
{
	Parent::Trigger();
	UnGhost();
}

void ISilentHillRadioControl::UnTrigger() // FUNCTION: SHH 0x10dd76b0 // FUNCTION: SHH360 0x82aee858
{
	Parent::UnTrigger();
	UnGhost();
}




INSTANCE_IMPLEMENT(ISilentHillRadio, IEntity) // FUNCTION: SHH 0x10dd76e0 // FUNCTION: SHH 0x10dd76f0 // FUNCTION: SHH 0x10dd7700 // FUNCTION: SHH 0x10dd7710 // FUNCTION: SHH 0x10dd7720 // FUNCTION: SHH360 0x82aee8a0 // FUNCTION: SHH360 0x82aee8b0 // FUNCTION: SHH360 0x82aee8c0 // FUNCTION: SHH360 0x82aee8c8 // FUNCTION: SHH360 0x82aee8d8
// GLOBAL: SHH 0x118f9998
float ISilentHillRadio::s_globalRadioVolume = 0.9f;
// GLOBAL: SHH 0x118f999c
bool ISilentHillRadio::s_bToggledOn = true;
ISilentHillRadio::ISilentHillRadio() : m_countdownUntilNextPoll(0.25f), m_currentVolume(0.0f), m_bInitialized(false) // FUNCTION: SHH 0x10dd7760 // FUNCTION: SHH360 0x82aee908
{
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_SINGLETON;
}

ISilentHillRadio::~ISilentHillRadio() // FUNCTION: SHH 0x10dd7800 // FUNCTION: SHH360 0x82aee9a0
{

}









bool ISilentHillRadio::Init() // FUNCTION: SHH 0x10dd7860 // FUNCTION: SHH360 0x82aee9e8
{
	if (!Parent::Init())
		return false;

	if (m_bInitialized)
		return true;

	m_radioSound.Set3D(false);
	m_radioSound.Init("static_lp");
	m_bInitialized = true;

	return true;

}

void ISilentHillRadio::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10dd7910 // FUNCTION: SHH360 0x82aef968
{
	TScopeTimer timer(__FILE__, __LINE__, "ISilentHillRadio");

	Parent::Tick(params);

	if (m_countdownUntilNextPoll > 0.0f)
	{

		m_countdownUntilNextPoll -= params.elapsed;
		return;
	}
	if (!CheckRadioVariable() || !s_bToggledOn)
	{
		if (m_radioSound.IsPlaying())
			m_radioSound.Stop();

		return;
	}



	m_countdownUntilNextPoll = RADIO_POLL_INTERVAL;

	TArray<IInstancePtr<IObject> > dNightmareCharacterList;
	GetNearbyNightmareCharacterList(dNightmareCharacterList);
	GetNearbyRadioControlList(dNightmareCharacterList);
	float volume = GetVolumeIntensity(dNightmareCharacterList);

	if (volume > m_currentVolume)
		m_currentVolume = MMin(volume, m_currentVolume + params.elapsed * RADIO_FADE_IN_RATE);
	else if (volume < m_currentVolume)
		m_currentVolume = MMax(volume, m_currentVolume - params.elapsed * RADIO_FADE_OUT_RATE);

	if (m_currentVolume < RADIO_MIN_VOLUME && m_radioSound.IsPlaying())
		m_radioSound.Stop();
	else if (!m_radioSound.IsPlaying() && m_currentVolume > RADIO_MIN_VOLUME)
		m_radioSound.Play();



	const float volumeDB = (1.0f - m_currentVolume) * RADIO_MIN_DECIBELS;
	TSoundAPI::GetSingleton()->SetSoundRPC(m_radioSound.GetSoundHandle(), "static_volume", volumeDB);
}

bool ISilentHillRadio::CheckRadioVariable() const // FUNCTION: SHH 0x10dd7c60 // FUNCTION: SHH360 0x82aef280
{
	TVariableDefinition variableDef;

	if (!TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("RadioEnabled"), variableDef))
	{
		Warning(WARNING_LevelDesign, TString("The radio enabled variable '%s' was not found in the Variables.xml file.", TIDStringLiteral("RadioEnabled").ToCharPtr()));
		return false;
	}

	return variableDef.m_bValue;
}


void ISilentHillRadio::GetNearbyNightmareCharacterList(TArray<IInstancePtr<IObject> >& dNightmareCharacterList) const // FUNCTION: SHH 0x10dd7e20 // FUNCTION: SHH360 0x82aef5e0
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
		return;

	TArray<IObject*> dObjectList;
	TProximity proximity(pPlayer->Mtx_GetPosition(), RADIO_RADIUS, RADIO_HEIGHT);
	TGO::List_GetNearObject(dObjectList, proximity, INightmareCharacter::GetClassScriptDef(), true, -1, false);

	for (int i = 0; i < dObjectList.Length(); ++i)
	{
		IObject* pObject = dObjectList.At(i);

		if (pObject->m_health.isDead || pObject->m_health.current <= 0.0f)
			continue;

		dNightmareCharacterList.Add(pObject);
	}
}

void ISilentHillRadio::GetNearbyRadioControlList(TArray<IInstancePtr<IObject> >& dRadioControlList) const // FUNCTION: SHH 0x10dd7fd0 // FUNCTION: SHH360 0x82aef7b0
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
		return;

	TArray<IObject*> dObjectList;
	TProximity proximity(pPlayer->Mtx_GetPosition(), RADIO_RADIUS, RADIO_HEIGHT);
	TGO::List_GetNearObject(dObjectList, proximity, ISilentHillRadioControl::GetClassScriptDef(), true, -1, false);

	for (int i = 0; i < dObjectList.Length(); ++i)
	{
		IObject* pObject = dObjectList.At(i);
		dRadioControlList.Add(pObject);
	}
}

float ISilentHillRadio::GetVolumeIntensity(const TArray<IInstancePtr<IObject> >& dMonsterList) const // FUNCTION: SHH 0x10dd8150 // FUNCTION: SHH360 0x82aef470
{
	IObject* pPlayer = TGO::GetPlayer();

	if (!pPlayer)
		return 0.0f;

	float volume = 0.0f;

	for (int i = 0; i < dMonsterList.Length(); ++i)
	{
		float distance = (pPlayer->Mtx_GetPosition() - dMonsterList.At(i)->Mtx_GetPosition()).Length();
		float intensity = 1.0f - distance / RADIO_RADIUS + RADIO_MIN_VOLUME;

		volume += intensity;
	}


	volume = MathMin(MathMax(volume, 0.0f), 1.0f) * s_globalRadioVolume;

	return volume;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd8730 ??_EISilentHillRadioControl@@UAEPAXI@Z // FUNCTION: SHH360 0x82aef1c8
// FUNCTION: SHH 0x10dd8890 ??_GISilentHillRadio@@UAEPAXI@Z // FUNCTION: SHH360 0x82aef218
// FUNCTION: SHH 0x10dd8c20 ??_E?$TScriptDefTemplate@UISilentHillRadioControl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aeeeb8
// FUNCTION: SHH 0x10dd8fc0 ??_E?$TScriptDefTemplate@UISilentHillRadio@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82aeef08

// FUNCTION: SHH 0x10dd88d0 // FUNCTION: SHH360 0x82aeeac8
// FUNCTION: SHH 0x10dd8a50 // FUNCTION: SHH360 0x82aef400
// FUNCTION: SHH 0x10dd8a80 // FUNCTION: SHH360 0x82aeeba0
// FUNCTION: SHH 0x10dd8c70 // FUNCTION: SHH360 0x82aeece8
// FUNCTION: SHH 0x10dd8df0 // FUNCTION: SHH360 0x82aef438
// FUNCTION: SHH 0x10dd8e20 // FUNCTION: SHH360 0x82aeedc0

// FUNCTION: SHH360 0x82aee708 ??1?$TScriptDefTemplate@UISilentHillRadioControl@@@@UAA@XZ
// FUNCTION: SHH360 0x82aee7b8 ?GetRTTIName@ISilentHillRadioControl@@SAPBDXZ
// FUNCTION: SHH360 0x82aee7e0 ??1ISilentHillRadioControl@@UAA@XZ
// FUNCTION: SHH360 0x82aee898 ??1?$TScriptDefTemplate@UISilentHillRadio@@@@UAA@XZ
// FUNCTION: SHH360 0x82aee978 ?GetRTTIName@ISilentHillRadio@@SAPBDXZ
// FUNCTION: SHH360 0x82aeea80 ??0?$TScriptDefTemplate@UISilentHillRadioControl@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82aeeca0 ??0?$TScriptDefTemplate@UISilentHillRadio@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82aeef58 ?GetRTTI@ISilentHillRadioControl@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82aef090 ?GetRTTI@ISilentHillRadio@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x831970e8 static ??__E__s_ISilentHillRadioControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83197158 static ??__E__s_ISilentHillRadioScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0610 static ??__F__s_ISilentHillRadioControlScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0620 static ??__F__s_ISilentHillRadioScriptDef@@YAXXZ
