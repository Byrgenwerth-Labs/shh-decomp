#include "SHV_ITriggerCinematicLoad.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/ICinematicLoader.h"
INSTANCE_IMPLEMENT(ITriggerCinematicLoad, IEntity) // FUNCTION: SHH 0x10ee1ff0 // FUNCTION: SHH 0x10ee2000 // FUNCTION: SHH 0x10ee2010 // FUNCTION: SHH 0x10ee2020 // FUNCTION: SHH 0x10ee2030 // FUNCTION: SHH360 0x82ba4280 // FUNCTION: SHH360 0x82ba4290 // FUNCTION: SHH360 0x82ba42a0 // FUNCTION: SHH360 0x82ba42a8 // FUNCTION: SHH360 0x82ba42b8
#include "IStreamedCinematicManager.h"
#include "StdDynArray.hpp"
ITriggerCinematicLoad::ITriggerCinematicLoad() : m_pTriggerCinematic(0) // FUNCTION: SHH 0x10ee2070 // FUNCTION: SHH360 0x82ba4500
{

}

bool ITriggerCinematicLoad::Init() // FUNCTION: SHH 0x10ee20b0 // FUNCTION: SHH360 0x82ba4830
{
	if (!Parent::Init())
		return false;

	if (!m_pTriggerCinematic)
		return false;

	if (m_pTriggerCinematic->GetCinematicOrder() <= 0)
		return false;

	return true;
}

void ITriggerCinematicLoad::Prop_Serialize() // FUNCTION: SHH 0x10ee2130 // FUNCTION: SHH360 0x82ba49c8
{
	Parent::Prop_Serialize();

	TProperty* pProp = GetClassScriptDef()->Prop_AddInstPtr("Cinematic", m_pTriggerCinematic, 0);
	pProp->SetHelpText("Attach to a streamed IStreamedCinematicManager (w/ 'CinematicOrder' != 0).  When this ITriggerCinematicLoad is triggered, the attached cinematic will be loaded asynchronously and made ready to play.");
}

void ITriggerCinematicLoad::Trigger() // FUNCTION: SHH 0x10ee2180 // FUNCTION: SHH360 0x82ba48b0
{
	Parent::Trigger();
	if (m_pTriggerCinematic)
	{
		int cinematicOrder = m_pTriggerCinematic->GetCinematicOrder();
#ifdef _XBOX
		LoadCinematicAtIndex(cinematicOrder);
#else
		LoadCinematicAtIndex(cinematicOrder - 1);
#endif
	}
}

void ITriggerCinematicLoad::LoadCinematicAtIndex(int index) // FUNCTION: SHH 0x10ee21e0 // FUNCTION: SHH360 0x82ba42e8
{
	if (index && GetCinematicLoader())
		GetCinematicLoader()->LoadNext(index, true);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee23b0 ??_EITriggerCinematicLoad@@UAEPAXI@Z // FUNCTION: SHH360 0x82ba47e0
// FUNCTION: SHH 0x10ee2800 ??_E?$TScriptDefTemplate@UITriggerCinematicLoad@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ba4468
// FUNCTION: SHH 0x10ee23f0 // FUNCTION: SHH360 0x82ba4920
// FUNCTION: SHH 0x10ee24b0 // FUNCTION: SHH360 0x82ba4390
// FUNCTION: SHH 0x10ee2630 // FUNCTION: SHH360 0x82ba4660
// FUNCTION: SHH 0x10ee2660 // FUNCTION: SHH360 0x82ba4698

// FUNCTION: SHH360 0x82ba4278 ??1?$TScriptDefTemplate@UITriggerCinematicLoad@@@@UAA@XZ
// FUNCTION: SHH360 0x82ba4338 ??0?$TScriptDefTemplate@UITriggerCinematicLoad@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ba4380 ?GetRTTIName@ITriggerCinematicLoad@@SAPBDXZ
// FUNCTION: SHH360 0x82ba44b8 ??0?$IInstancePtr@UIStreamedCinematicManager@@@@QAA@H@Z
// FUNCTION: SHH360 0x82ba44c0 ?GetPtr@?$IInstancePtr@UIStreamedCinematicManager@@@@QBAPAUIStreamedCinematicManager@@XZ
// FUNCTION: SHH360 0x82ba44c8 ?GetRTTI@ITriggerCinematicLoad@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ba47a0 ??B?$IInstancePtr@UIStreamedCinematicManager@@@@QBAPAUIStreamedCinematicManager@@XZ
// FUNCTION: SHH360 0x82ba47d8 ??C?$IInstancePtr@UIStreamedCinematicManager@@@@QBAPAUIStreamedCinematicManager@@XZ

// FUNCTION: SHH360 0x83198840 static ??__E__s_ITriggerCinematicLoadScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0b18 static ??__F__s_ITriggerCinematicLoadScriptDef@@YAXXZ
