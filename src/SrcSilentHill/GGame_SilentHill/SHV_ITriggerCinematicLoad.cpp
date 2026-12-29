#include "SHV_ITriggerCinematicLoad.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/ICinematicLoader.h"
INSTANCE_IMPLEMENT(ITriggerCinematicLoad, IEntity) // FUNCTION: SHH 0x10ee1ff0 // FUNCTION: SHH 0x10ee2000 // FUNCTION: SHH 0x10ee2010 // FUNCTION: SHH 0x10ee2020 // FUNCTION: SHH 0x10ee2030 // FUNCTION: SHH360 0x82ba4280 // FUNCTION: SHH360 0x82ba4290 // FUNCTION: SHH360 0x82ba42a0 // FUNCTION: SHH360 0x82ba42a8 // FUNCTION: SHH360 0x82ba42b8
#include "IStreamedCinematicManager.h"
#include "StdDynArray.hpp"
ITriggerCinematicLoad::ITriggerCinematicLoad() : m_pTriggerCinematic(0) // FUNCTION: SHH 0x10ee2070 // FUNCTION: SHH360 0x82ba4500
{

}

bool ITriggerCinematicLoad::Init() // FUNCTION: SHH 0x10ee20b0 // STUB: SHH360 0x82ba4830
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

void ITriggerCinematicLoad::Trigger() // FUNCTION: SHH 0x10ee2180 // STUB: SHH360 0x82ba48b0
{
	Parent::Trigger();

	if (m_pTriggerCinematic)
	{
		int cinematicOrder = m_pTriggerCinematic->GetCinematicOrder();
		LoadCinematicAtIndex(cinematicOrder - 1);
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
// FUNCTION: SHH 0x10ee24b0 // STUB: SHH360 0x82ba4390
// FUNCTION: SHH 0x10ee2630 // FUNCTION: SHH360 0x82ba4660
// FUNCTION: SHH 0x10ee2660 // STUB: SHH360 0x82ba4698
