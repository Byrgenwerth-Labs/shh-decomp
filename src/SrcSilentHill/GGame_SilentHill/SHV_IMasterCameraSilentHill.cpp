#include "StdDynArray.hpp"
#include "SHV_IMasterCameraSilentHill.h"
#include "InstanceManager.h"
#include "SHV_CamComFocus.h"
#include "SHV_CamComBulletCamMode.h"
#include "SHV_CamComConstantBlur.h"
#include "SHV_CamComAlignedMelee.h"
#include "SHV_CamComAnchor.h"
#include "SHV_CamComAim.h"
#include "SHV_CamComNavigationSHV.h"
#include "SHV_CamComCombatSHV.h"
#include "SHV_CamComCombatFixed.h"
#include "SHV_CamComAnim.h"
#include "SHV_CamComInterpPosOverride.h"
#include "SHV_CamComPlayerOpacity.h"
#include "SHV_CamComCockpitHat.h"
#include "SHV_CamComGrapple.h"
#include "SHV_CamComUnroller.h"
#include "SHV_CamComRunBob.h"
#include "SHV_CamComConstPosFocOffset.h"
#include "SHV_CamComInvestigation.h"
#include "SHV_CamComFirstPerson.h"
#include "SHV_CamComSepulcherBossCam.h"
#include "SHV_CamComFlashlight.h"
#include "StdString.h"




























INSTANCE_IMPLEMENT(ICameraControlManagerSilentHill, ICameraControlManager) // FUNCTION: SHH 0x10d34fe0 // FUNCTION: SHH 0x10d34ff0 // FUNCTION: SHH 0x10d35000 // FUNCTION: SHH 0x10d35010 // FUNCTION: SHH 0x10d35020 // FUNCTION: SHH360 0x82a80f20 // FUNCTION: SHH360 0x82a80f30 // FUNCTION: SHH360 0x82a80f40 // FUNCTION: SHH360 0x82a80f48 // FUNCTION: SHH360 0x82a80f58













ICameraControlManagerSilentHill::ICameraControlManagerSilentHill() // FUNCTION: SHH 0x10d35060 // FUNCTION: SHH360 0x82a80f88
{

	m_inputSmoothing = 0.5f;
	m_bEnableTraceLineFading = false;
}




ICameraControlManagerSilentHill::~ICameraControlManagerSilentHill() // FUNCTION: SHH 0x10d350a0 // FUNCTION: SHH360 0x82a81008
{
}





void ICameraControlManagerSilentHill::Prop_SerializeControllerItems(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d350c0 // FUNCTION: SHH360 0x82a85360
{
	ICameraControlManager::Prop_SerializeControllerItems(pScriptDef);

	TCamComFocus tCamComFocus;
	TCamComBulletCamMode tCamComBulletCamMode;
	TCamComConstantBlur tCamComConstantBlur;
	TCamComAlignedMelee tCamComAlignedMelee;
	TCamComInterpPosOverride tCamComInterpPosOverride;
	TCamComPlayerOpacity tCamComPlayerOpacity;
	TCamComAnchor tCamComAnchor;
	TCamComCockpitHat tCamComCockpitHat;
	TCamComGrapple tCamComGrapple;
	TCamComUnroller tCamComUnroller;
	TCamComRunBob tCamComRunBob;
	TCamComConstPosFocOffset tCamComConstPosFocOffset;
	TCamComInvestigation tCamComInvestigation;
	TCamComNavigationSHV SHVNavigation;
	TCamComCombatSHV SHVCombat;
	TCamComAim SHVAim;
	TCamComAnim SHVAnim;
	TSHVCamComFirstPerson SHVFirstPerson;
	TSHVCamComSepulcherBossCam SHVSepulcherBossCam;
	TSHVCamComFlashlight SHVFlashlight;

	pScriptDef->Prop_Controller_Add_("Focus with blending", tCamComFocus, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Bullet Cam Mode", tCamComBulletCamMode, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Blur Camera", tCamComConstantBlur, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Aligned Melee Camera", tCamComAlignedMelee, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("_placeholder_1", tCamComAlignedMelee, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Anchor", tCamComAnchor, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Aim", SHVAim, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Navigation", SHVNavigation, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Combat", SHVCombat, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("_placeholder_2", tCamComAlignedMelee, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Anim", SHVAnim, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("InterpPosOverride", tCamComInterpPosOverride, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("PlayerOpacity", tCamComPlayerOpacity, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("CockPitHat", tCamComCockpitHat, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Grapple", tCamComGrapple, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Unroller", tCamComUnroller, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("RunBob", tCamComRunBob, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("ConstPosFocOffset", tCamComConstPosFocOffset, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("Investigation", tCamComInvestigation, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV First Person", SHVFirstPerson, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Sepulcher Boss Cam", SHVSepulcherBossCam, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_Add_("SHV Flashlight", SHVFlashlight, __FILE__, __LINE__);
}

// The trait switch macros are recovered from the repeated destruction and construction sequences.
#define DESTROY_CAMERA_TRAIT(Id, Component) case Id: if (TraitDestroy.GetData()) Component::Destructor(TraitDestroy.GetData()); TraitDestroy.SetData(0, 0); break;
#define CONSTRUCT_CAMERA_TRAIT(Id, Component) case Id: TraitConstruct.SetData(Id, Component::Constructor()); ASSERT(TraitConstruct.GetData()); break;

void ICameraControlManagerSilentHill::SetTrait(unsigned int nTrait, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10d357b0 // FUNCTION: SHH360 0x82a82c40
{
	if (nTrait < 18) return ICameraControlManager::SetTrait(nTrait, Dst);
	else if (Dst.GetTrait() < 18) ICameraControlManager::SetTrait(nTrait, Dst);
	TCameraControlComponentController& TraitDestroy = Dst; switch (TraitDestroy.GetTrait()) {
	case 0: TraitDestroy.SetData(0, 0); break;
		DESTROY_CAMERA_TRAIT(0x12, TCamComFocus)
		DESTROY_CAMERA_TRAIT(0x13, TCamComBulletCamMode)
		DESTROY_CAMERA_TRAIT(0x14, TCamComConstantBlur)
		DESTROY_CAMERA_TRAIT(0x15, TCamComAlignedMelee)
		DESTROY_CAMERA_TRAIT(0x1d, TCamComInterpPosOverride)
		DESTROY_CAMERA_TRAIT(0x1e, TCamComPlayerOpacity)
		DESTROY_CAMERA_TRAIT(0x17, TCamComAnchor)
		DESTROY_CAMERA_TRAIT(0x1f, TCamComCockpitHat)
		DESTROY_CAMERA_TRAIT(0x20, TCamComGrapple)
		DESTROY_CAMERA_TRAIT(0x21, TCamComUnroller)
		DESTROY_CAMERA_TRAIT(0x22, TCamComRunBob)
		DESTROY_CAMERA_TRAIT(0x23, TCamComConstPosFocOffset)
		DESTROY_CAMERA_TRAIT(0x24, TCamComInvestigation)
		DESTROY_CAMERA_TRAIT(0x19, TCamComNavigationSHV)
		DESTROY_CAMERA_TRAIT(0x1a, TCamComCombatSHV)
		DESTROY_CAMERA_TRAIT(0x1b, TCamComCombatFixed)
		DESTROY_CAMERA_TRAIT(0x18, TCamComAim)
		DESTROY_CAMERA_TRAIT(0x1c, TCamComAnim)
		DESTROY_CAMERA_TRAIT(0x25, TSHVCamComFirstPerson)
		DESTROY_CAMERA_TRAIT(0x26, TSHVCamComSepulcherBossCam)
		DESTROY_CAMERA_TRAIT(0x27, TSHVCamComFlashlight)
	default: TraitDestroy.SetData(0, 0); break;
	}
	TCameraControlComponentController& TraitConstruct = Dst;
	TraitConstruct.SetData(nTrait, 0);
	switch (TraitConstruct.GetTrait()) {
	case 0: TraitConstruct.SetData(0, 0); break;
		CONSTRUCT_CAMERA_TRAIT(0x12, TCamComFocus)
		CONSTRUCT_CAMERA_TRAIT(0x13, TCamComBulletCamMode)
		CONSTRUCT_CAMERA_TRAIT(0x14, TCamComConstantBlur)
		CONSTRUCT_CAMERA_TRAIT(0x15, TCamComAlignedMelee)
		CONSTRUCT_CAMERA_TRAIT(0x1d, TCamComInterpPosOverride)
		CONSTRUCT_CAMERA_TRAIT(0x1e, TCamComPlayerOpacity)
		CONSTRUCT_CAMERA_TRAIT(0x17, TCamComAnchor)
		CONSTRUCT_CAMERA_TRAIT(0x1f, TCamComCockpitHat)
		CONSTRUCT_CAMERA_TRAIT(0x20, TCamComGrapple)
		CONSTRUCT_CAMERA_TRAIT(0x21, TCamComUnroller)
		CONSTRUCT_CAMERA_TRAIT(0x22, TCamComRunBob)
		CONSTRUCT_CAMERA_TRAIT(0x23, TCamComConstPosFocOffset)
		CONSTRUCT_CAMERA_TRAIT(0x24, TCamComInvestigation)
		CONSTRUCT_CAMERA_TRAIT(0x19, TCamComNavigationSHV)
		CONSTRUCT_CAMERA_TRAIT(0x1a, TCamComCombatSHV)
		CONSTRUCT_CAMERA_TRAIT(0x1b, TCamComCombatFixed)
		CONSTRUCT_CAMERA_TRAIT(0x18, TCamComAim)
		CONSTRUCT_CAMERA_TRAIT(0x1c, TCamComAnim)
		CONSTRUCT_CAMERA_TRAIT(0x25, TSHVCamComFirstPerson)
		CONSTRUCT_CAMERA_TRAIT(0x26, TSHVCamComSepulcherBossCam)
		CONSTRUCT_CAMERA_TRAIT(0x27, TSHVCamComFlashlight)
	default: TraitConstruct.SetData(-1, 0); break;
	}
}
#undef CONSTRUCT_CAMERA_TRAIT
#undef DESTROY_CAMERA_TRAIT
// The copy cases repeat the same assertion and typed assignment.
#define COPY_CAMERA_TRAIT(Id, Component) case Id: { ASSERT(CopyTraitDst.GetData()); *static_cast<Component*>(CopyTraitDst.GetData()) = static_cast<const Component&>(CopyTraitSrc); } break;
void ICameraControlManagerSilentHill::CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10d369d0 // FUNCTION: SHH360 0x82a87370
{
	if (Trait < 18) return ICameraControlManager::CopyTrait(Trait, Src, Dst);
	// R36: the original has a lone break before the first case (X360 _d line 205 holds its one branch).
	const TCameraControlComponentBase& CopyTraitSrc = Src;
	TCameraControlComponentController& CopyTraitDst = Dst;
	SetTrait(Trait, CopyTraitDst); switch (Trait) { break;
		COPY_CAMERA_TRAIT(0x12, TCamComFocus)
		COPY_CAMERA_TRAIT(0x13, TCamComBulletCamMode)
		COPY_CAMERA_TRAIT(0x14, TCamComConstantBlur)
		COPY_CAMERA_TRAIT(0x15, TCamComAlignedMelee)
		COPY_CAMERA_TRAIT(0x1d, TCamComInterpPosOverride)
		COPY_CAMERA_TRAIT(0x1e, TCamComPlayerOpacity)
		COPY_CAMERA_TRAIT(0x17, TCamComAnchor)
		COPY_CAMERA_TRAIT(0x1f, TCamComCockpitHat)
		COPY_CAMERA_TRAIT(0x20, TCamComGrapple)
		COPY_CAMERA_TRAIT(0x21, TCamComUnroller)
		COPY_CAMERA_TRAIT(0x22, TCamComRunBob)
		COPY_CAMERA_TRAIT(0x23, TCamComConstPosFocOffset)
		COPY_CAMERA_TRAIT(0x24, TCamComInvestigation)
		COPY_CAMERA_TRAIT(0x19, TCamComNavigationSHV)
		COPY_CAMERA_TRAIT(0x1a, TCamComCombatSHV)
		COPY_CAMERA_TRAIT(0x1b, TCamComCombatFixed)
		COPY_CAMERA_TRAIT(0x18, TCamComAim)
		COPY_CAMERA_TRAIT(0x1c, TCamComAnim)
		COPY_CAMERA_TRAIT(0x25, TSHVCamComFirstPerson)
		COPY_CAMERA_TRAIT(0x26, TSHVCamComSepulcherBossCam)
		COPY_CAMERA_TRAIT(0x27, TSHVCamComFlashlight)


	}
}

#undef COPY_CAMERA_TRAIT
// Each component supplies its serialized name through XML_GetName.
#define READ_CAMERA_COMPONENT(Component) if (StrICmp(name, Component::XML_GetName()) == 0) { TCameraControlComponentBase* pComponent = new Component; pComponent->XML_Serialize(f); return pComponent; }
TCameraControlComponentBase* ICameraControlManagerSilentHill::SetupInstanceController(TXMLPropertyFormatter& f, const char* name) // FUNCTION: SHH 0x10d372a0 // FUNCTION: SHH360 0x82a81018
{
	TCameraControlComponentBase* pComponent = ICameraControlManager::SetupInstanceController(f, name);
	if (pComponent) return pComponent;

	READ_CAMERA_COMPONENT(TCamComFocus)
	READ_CAMERA_COMPONENT(TCamComBulletCamMode)

	READ_CAMERA_COMPONENT(TCamComConstantBlur)
	READ_CAMERA_COMPONENT(TCamComAlignedMelee)
	READ_CAMERA_COMPONENT(TCamComInterpPosOverride)
	READ_CAMERA_COMPONENT(TCamComPlayerOpacity)
	READ_CAMERA_COMPONENT(TCamComAnchor)
	READ_CAMERA_COMPONENT(TCamComCockpitHat)
	READ_CAMERA_COMPONENT(TCamComGrapple)
	READ_CAMERA_COMPONENT(TCamComUnroller)
	READ_CAMERA_COMPONENT(TCamComRunBob)
	READ_CAMERA_COMPONENT(TCamComConstPosFocOffset)
	READ_CAMERA_COMPONENT(TCamComNavigationSHV)
	READ_CAMERA_COMPONENT(TCamComCombatSHV)
	READ_CAMERA_COMPONENT(TCamComCombatFixed)
	READ_CAMERA_COMPONENT(TCamComInvestigation)
	READ_CAMERA_COMPONENT(TCamComAim)
	READ_CAMERA_COMPONENT(TCamComAnim)
	READ_CAMERA_COMPONENT(TSHVCamComFirstPerson)
	READ_CAMERA_COMPONENT(TSHVCamComSepulcherBossCam)
	READ_CAMERA_COMPONENT(TSHVCamComFlashlight)

	return 0;
}
#undef READ_CAMERA_COMPONENT




void ICameraControlManagerSilentHill::AddDefaultCameras() // FUNCTION: SHH 0x10d37ec0 // FUNCTION: SHH360 0x82a81618
{
	ICameraControlManager::AddDefaultCameras();
	TriggerDefaultCamera("Navigation", false, true);
	SetDefaultCamera(FindDefaultCamera("Navigation"));
}



















void ICameraControlManagerSilentHill::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10d37f00 // FUNCTION: SHH360 0x82a81680
{
	switch (eEvent)
	{
	case MAPEVENT_Unload:








		SendTrigger(FindDefaultCamera("Navigation"), true);
		TriggerDefaultCamera("Navigation", false, true);
		break;
	}

	ICameraControlManager::Singleton_OnMapEvent(szMapName, eEvent, flags);
}




// FUNCTION: SHH 0x10d38ca0 ??_GICameraControlManagerSilentHill@@UAEPAXI@Z // FUNCTION: SHH360 0x82a82be0
// FUNCTION: SHH 0x10d38ce0 ??1TCamComBulletCamMode@@UAE@XZ // The destructor needs emission from controller property registration.
// FUNCTION: SHH 0x10d38d70 ??4TCamComFocus@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84d28
// FUNCTION: SHH 0x10d38ed0 ??4TCamComBulletCamMode@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a85b00
// FUNCTION: SHH 0x10d390a0 ??4TCamComConstantBlur@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84458
// FUNCTION: SHH 0x10d39130 ??4TCamComAlignedMelee@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a844d0
// FUNCTION: SHH 0x10d39440 ??4TCamComCockpitHat@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84700
// FUNCTION: SHH 0x10d39620 ??4TCamComGrapple@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86828
// FUNCTION: SHH 0x10d39810 ??4TCamComRunBob@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84840
// FUNCTION: SHH 0x10d39880 ??4TCamComConstPosFocOffset@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84878
// FUNCTION: SHH 0x10d39970 ??4TCamComInvestigation@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84910
// FUNCTION: SHH 0x10d39c50 ??4TCamComNavigationSHV@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86450
// FUNCTION: SHH 0x10d3a0b0 ??4TCamComCombatSHV@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86ed0
// FUNCTION: SHH 0x10d3a4f0 ??4TCamComCombatFixed@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a87278
// FUNCTION: SHH 0x10d3a680 ??4TCamComAim@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a870c8
// FUNCTION: SHH 0x10d3a890 ??4TCamComAnim@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86680
// FUNCTION: SHH 0x10d3a9e0 ??4TSHVCamComFirstPerson@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84ab8
// FUNCTION: SHH 0x10d3aa80 ??4TSHVCamComSepulcherBossCam@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a84b00
// FUNCTION: SHH 0x10d3ab70 ??4TCameraControlComponentBase@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d3aba0 ?Constructor@?$TControllerItemInterface@UTCamComAim@@@@SAPAUTCamComAim@@XZ // FUNCTION: SHH360 0x82a81700
template TCamComAim* TControllerItemInterface<TCamComAim>::Constructor();
// FUNCTION: SHH 0x10d3ac30 ?Destructor@?$TControllerItemInterface@UTCamComAim@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81758
template void TControllerItemInterface<TCamComAim>::Destructor(void*);
// FUNCTION: SHH 0x10d3ac80 ?Constructor@?$TControllerItemInterface@UTCamComAnim@@@@SAPAUTCamComAnim@@XZ // FUNCTION: SHH360 0x82a81778
template TCamComAnim* TControllerItemInterface<TCamComAnim>::Constructor();
// FUNCTION: SHH 0x10d3ad10 ?Destructor@?$TControllerItemInterface@UTCamComAnim@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a817d0
template void TControllerItemInterface<TCamComAnim>::Destructor(void*);
// FUNCTION: SHH 0x10d3ad60 ?Constructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAPAUTCamComBulletCamMode@@XZ // FUNCTION: SHH360 0x82a817f0
template TCamComBulletCamMode* TControllerItemInterface<TCamComBulletCamMode>::Constructor();
// FUNCTION: SHH 0x10d3adf0 ?Destructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81848
template void TControllerItemInterface<TCamComBulletCamMode>::Destructor(void*);
// FUNCTION: SHH 0x10d3ae40 ?Constructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAPAUTCamComConstantBlur@@XZ // FUNCTION: SHH360 0x82a81868
template TCamComConstantBlur* TControllerItemInterface<TCamComConstantBlur>::Constructor();
// FUNCTION: SHH 0x10d3aed0 ?Destructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a818c0
template void TControllerItemInterface<TCamComConstantBlur>::Destructor(void*);
// FUNCTION: SHH 0x10d3af20 ?Constructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAPAUTCamComAlignedMelee@@XZ // FUNCTION: SHH360 0x82a818e0
template TCamComAlignedMelee* TControllerItemInterface<TCamComAlignedMelee>::Constructor();
// FUNCTION: SHH 0x10d3afb0 ?Destructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81938
template void TControllerItemInterface<TCamComAlignedMelee>::Destructor(void*);
// FUNCTION: SHH 0x10d3b000 ?Constructor@?$TControllerItemInterface@UTCamComFocus@@@@SAPAUTCamComFocus@@XZ // FUNCTION: SHH360 0x82a81958
template TCamComFocus* TControllerItemInterface<TCamComFocus>::Constructor();
// FUNCTION: SHH 0x10d3b090 ?Destructor@?$TControllerItemInterface@UTCamComFocus@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a819b0
template void TControllerItemInterface<TCamComFocus>::Destructor(void*);
// FUNCTION: SHH 0x10d3b0e0 ?Constructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAPAUTCamComInterpPosOverride@@XZ // FUNCTION: SHH360 0x82a819d0
template TCamComInterpPosOverride* TControllerItemInterface<TCamComInterpPosOverride>::Constructor();
// FUNCTION: SHH 0x10d3b170 ?Destructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81a28
template void TControllerItemInterface<TCamComInterpPosOverride>::Destructor(void*);
// FUNCTION: SHH 0x10d3b1c0 ?Constructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAPAUTCamComPlayerOpacity@@XZ // FUNCTION: SHH360 0x82a81a48
template TCamComPlayerOpacity* TControllerItemInterface<TCamComPlayerOpacity>::Constructor();
// FUNCTION: SHH 0x10d3b250 ?Destructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81aa0
template void TControllerItemInterface<TCamComPlayerOpacity>::Destructor(void*);
// FUNCTION: SHH 0x10d3b2a0 ?Constructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAPAUTCamComAnchor@@XZ // FUNCTION: SHH360 0x82a81ac0
template TCamComAnchor* TControllerItemInterface<TCamComAnchor>::Constructor();
// FUNCTION: SHH 0x10d3b330 ?Destructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81b18
template void TControllerItemInterface<TCamComAnchor>::Destructor(void*);
// FUNCTION: SHH 0x10d3b380 ?Constructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAPAUTCamComNavigationSHV@@XZ // FUNCTION: SHH360 0x82a81b38
template TCamComNavigationSHV* TControllerItemInterface<TCamComNavigationSHV>::Constructor();
// FUNCTION: SHH 0x10d3b410 ?Destructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81b90
template void TControllerItemInterface<TCamComNavigationSHV>::Destructor(void*);
// FUNCTION: SHH 0x10d3b460 ?Constructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAPAUTCamComCombatSHV@@XZ // FUNCTION: SHH360 0x82a81bb0
template TCamComCombatSHV* TControllerItemInterface<TCamComCombatSHV>::Constructor();
// FUNCTION: SHH 0x10d3b4f0 ?Destructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81c08
template void TControllerItemInterface<TCamComCombatSHV>::Destructor(void*);
// FUNCTION: SHH 0x10d3b540 ?Constructor@?$TControllerItemInterface@UTCamComCombatFixed@@@@SAPAUTCamComCombatFixed@@XZ // FUNCTION: SHH360 0x82a81c28
template TCamComCombatFixed* TControllerItemInterface<TCamComCombatFixed>::Constructor();
// FUNCTION: SHH 0x10d3b5d0 ?Constructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAPAUTCamComCockpitHat@@XZ // FUNCTION: SHH360 0x82a81ca0
template TCamComCockpitHat* TControllerItemInterface<TCamComCockpitHat>::Constructor();
// FUNCTION: SHH 0x10d3b660 ?Destructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81cf8
template void TControllerItemInterface<TCamComCockpitHat>::Destructor(void*);
// FUNCTION: SHH 0x10d3b6b0 ?Constructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAPAUTCamComGrapple@@XZ // FUNCTION: SHH360 0x82a81d18
template TCamComGrapple* TControllerItemInterface<TCamComGrapple>::Constructor();
// FUNCTION: SHH 0x10d3b740 ?Destructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81d70
template void TControllerItemInterface<TCamComGrapple>::Destructor(void*);
// FUNCTION: SHH 0x10d3b790 ?Constructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAPAUTCamComUnroller@@XZ // FUNCTION: SHH360 0x82a81d90
template TCamComUnroller* TControllerItemInterface<TCamComUnroller>::Constructor();
// FUNCTION: SHH 0x10d3b820 ?Destructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81de8
template void TControllerItemInterface<TCamComUnroller>::Destructor(void*);
// FUNCTION: SHH 0x10d3b870 ?Constructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAPAUTCamComRunBob@@XZ // FUNCTION: SHH360 0x82a81e08
template TCamComRunBob* TControllerItemInterface<TCamComRunBob>::Constructor();
// FUNCTION: SHH 0x10d3b900 ?Destructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81e60
template void TControllerItemInterface<TCamComRunBob>::Destructor(void*);
// FUNCTION: SHH 0x10d3b950 ?Constructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAPAUTCamComConstPosFocOffset@@XZ // FUNCTION: SHH360 0x82a81e80
template TCamComConstPosFocOffset* TControllerItemInterface<TCamComConstPosFocOffset>::Constructor();
// FUNCTION: SHH 0x10d3b9e0 ?Destructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81ed8
template void TControllerItemInterface<TCamComConstPosFocOffset>::Destructor(void*);
// FUNCTION: SHH 0x10d3ba30 ?Constructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAPAUTCamComInvestigation@@XZ // FUNCTION: SHH360 0x82a81ef8
template TCamComInvestigation* TControllerItemInterface<TCamComInvestigation>::Constructor();
// FUNCTION: SHH 0x10d3bac0 ?Destructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81f50
template void TControllerItemInterface<TCamComInvestigation>::Destructor(void*);
// FUNCTION: SHH 0x10d3bb10 ?Constructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAPAUTSHVCamComFirstPerson@@XZ // FUNCTION: SHH360 0x82a81f70
template TSHVCamComFirstPerson* TControllerItemInterface<TSHVCamComFirstPerson>::Constructor();
// FUNCTION: SHH 0x10d3bba0 ?Destructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a81fc8
template void TControllerItemInterface<TSHVCamComFirstPerson>::Destructor(void*);
// FUNCTION: SHH 0x10d3bbf0 ?Constructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAPAUTSHVCamComSepulcherBossCam@@XZ // FUNCTION: SHH360 0x82a81fe8
template TSHVCamComSepulcherBossCam* TControllerItemInterface<TSHVCamComSepulcherBossCam>::Constructor();
// FUNCTION: SHH 0x10d3bc80 ?Destructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a82040
template void TControllerItemInterface<TSHVCamComSepulcherBossCam>::Destructor(void*);
// FUNCTION: SHH 0x10d3bcd0 ?Constructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAPAUTSHVCamComFlashlight@@XZ // FUNCTION: SHH360 0x82a82060
template TSHVCamComFlashlight* TControllerItemInterface<TSHVCamComFlashlight>::Constructor();
// FUNCTION: SHH 0x10d3bd60 ?Destructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAXPAX@Z // FUNCTION: SHH360 0x82a820b8
template void TControllerItemInterface<TSHVCamComFlashlight>::Destructor(void*);
// FUNCTION: SHH 0x10d3bdb0 ??4?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86c28
template TArray<TCamComAim::TSHVCamComAimPath>& TArray<TCamComAim::TSHVCamComAimPath>::operator=(TArray<TCamComAim::TSHVCamComAimPath> const&);
// FUNCTION: SHH 0x10d3be90 ??4?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a860e8
template TArray<TCamComAim::TSHVCamComAimWaypoint>& TArray<TCamComAim::TSHVCamComAimWaypoint>::operator=(TArray<TCamComAim::TSHVCamComAimWaypoint> const&);
// FUNCTION: SHH 0x10d3bf70 ??4?$TArray@UTCameraAnim@TCamComAnim@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86188
template TArray<TCamComAnim::TCameraAnim>& TArray<TCamComAnim::TCameraAnim>::operator=(TArray<TCamComAnim::TCameraAnim> const&);
// FUNCTION: SHH 0x10d3c050 ??4?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a85958
template TArray<TCamComBulletCamMode::TDeathCamPos*>& TArray<TCamComBulletCamMode::TDeathCamPos*>::operator=(TArray<TCamComBulletCamMode::TDeathCamPos*> const&);
// FUNCTION: SHH 0x10d3c130 ??4?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86218
template TArray<TCamComNavigationSHV::TCameraMode>& TArray<TCamComNavigationSHV::TCameraMode>::operator=(TArray<TCamComNavigationSHV::TCameraMode> const&);
// FUNCTION: SHH 0x10d3c210 ??4?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a862b8
template TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint> const&);
// FUNCTION: SHH 0x10d3c2f0 ??4?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86cb8
template TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>& TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatPathSet> const&);
// FUNCTION: SHH 0x10d3c3d0 ??4?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86d48
template TArray<TCamComCombatSHV::TSHVCamComCombatPath>& TArray<TCamComCombatSHV::TSHVCamComCombatPath>::operator=(TArray<TCamComCombatSHV::TSHVCamComCombatPath> const&);
// FUNCTION: SHH 0x10d3c4b0 ??4?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86dd8
template TArray<TCamComCombatSHV::TCombatTarget>& TArray<TCamComCombatSHV::TCombatTarget>::operator=(TArray<TCamComCombatSHV::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3c590 ??4?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86358
template TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>& TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::operator=(TArray<TCamComCombatFixed::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d3c670 ??4?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a871e8
template TArray<TCamComCombatFixed::TCombatTarget>& TArray<TCamComCombatFixed::TCombatTarget>::operator=(TArray<TCamComCombatFixed::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3c750 ??4?$TArray@UTBehavior@TCamComGrapple@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a86798
// FUNCTION: SHH 0x10d3c830 ?PropConstructor@?$TControllerItemInterface@UTCamComAim@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82370
template void* TControllerItemInterface<TCamComAim>::PropConstructor();
// FUNCTION: SHH 0x10d3c850 ?PropConstructor@?$TControllerItemInterface@UTCamComAnim@@@@SAPAXXZ // FUNCTION: SHH360 0x82a823c8
template void* TControllerItemInterface<TCamComAnim>::PropConstructor();
// FUNCTION: SHH 0x10d3c870 ?PropConstructor@?$TControllerItemInterface@UTCamComBulletCamMode@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82420
template void* TControllerItemInterface<TCamComBulletCamMode>::PropConstructor();
// FUNCTION: SHH 0x10d3c890 ?PropConstructor@?$TControllerItemInterface@UTCamComConstantBlur@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82478
template void* TControllerItemInterface<TCamComConstantBlur>::PropConstructor();
// FUNCTION: SHH 0x10d3c8b0 ?PropConstructor@?$TControllerItemInterface@UTCamComAlignedMelee@@@@SAPAXXZ // FUNCTION: SHH360 0x82a824d0
template void* TControllerItemInterface<TCamComAlignedMelee>::PropConstructor();
// FUNCTION: SHH 0x10d3c8d0 ?PropConstructor@?$TControllerItemInterface@UTCamComFocus@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82528
template void* TControllerItemInterface<TCamComFocus>::PropConstructor();
// FUNCTION: SHH 0x10d3c8f0 ?PropConstructor@?$TControllerItemInterface@UTCamComInterpPosOverride@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82580
template void* TControllerItemInterface<TCamComInterpPosOverride>::PropConstructor();
// FUNCTION: SHH 0x10d3c910 ?PropConstructor@?$TControllerItemInterface@UTCamComPlayerOpacity@@@@SAPAXXZ // FUNCTION: SHH360 0x82a825d8
template void* TControllerItemInterface<TCamComPlayerOpacity>::PropConstructor();
// FUNCTION: SHH 0x10d3c930 ?PropConstructor@?$TControllerItemInterface@UTCamComAnchor@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82630
template void* TControllerItemInterface<TCamComAnchor>::PropConstructor();
// FUNCTION: SHH 0x10d3c950 ?PropConstructor@?$TControllerItemInterface@UTCamComNavigationSHV@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82688
template void* TControllerItemInterface<TCamComNavigationSHV>::PropConstructor();
// FUNCTION: SHH 0x10d3c970 ?PropConstructor@?$TControllerItemInterface@UTCamComCombatSHV@@@@SAPAXXZ // FUNCTION: SHH360 0x82a826e0
template void* TControllerItemInterface<TCamComCombatSHV>::PropConstructor();
// FUNCTION: SHH 0x10d3c990 ?PropConstructor@?$TControllerItemInterface@UTCamComCockpitHat@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82738
template void* TControllerItemInterface<TCamComCockpitHat>::PropConstructor();
// FUNCTION: SHH 0x10d3c9b0 ?PropConstructor@?$TControllerItemInterface@UTCamComGrapple@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82790
template void* TControllerItemInterface<TCamComGrapple>::PropConstructor();
// FUNCTION: SHH 0x10d3c9d0 ?PropConstructor@?$TControllerItemInterface@UTCamComUnroller@@@@SAPAXXZ // FUNCTION: SHH360 0x82a827e8
template void* TControllerItemInterface<TCamComUnroller>::PropConstructor();
// FUNCTION: SHH 0x10d3c9f0 ?PropConstructor@?$TControllerItemInterface@UTCamComRunBob@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82840
template void* TControllerItemInterface<TCamComRunBob>::PropConstructor();
// FUNCTION: SHH 0x10d3ca10 ?PropConstructor@?$TControllerItemInterface@UTCamComConstPosFocOffset@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82898
template void* TControllerItemInterface<TCamComConstPosFocOffset>::PropConstructor();
// FUNCTION: SHH 0x10d3ca30 ?PropConstructor@?$TControllerItemInterface@UTCamComInvestigation@@@@SAPAXXZ // FUNCTION: SHH360 0x82a828f0
template void* TControllerItemInterface<TCamComInvestigation>::PropConstructor();
// FUNCTION: SHH 0x10d3ca50 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComFirstPerson@@@@SAPAXXZ // FUNCTION: SHH360 0x82a82948
template void* TControllerItemInterface<TSHVCamComFirstPerson>::PropConstructor();
// FUNCTION: SHH 0x10d3ca70 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComSepulcherBossCam@@@@SAPAXXZ // FUNCTION: SHH360 0x82a829a0
template void* TControllerItemInterface<TSHVCamComSepulcherBossCam>::PropConstructor();
// FUNCTION: SHH 0x10d3ca90 ?PropConstructor@?$TControllerItemInterface@UTSHVCamComFlashlight@@@@SAPAXXZ // FUNCTION: SHH360 0x82a829f8
template void* TControllerItemInterface<TSHVCamComFlashlight>::PropConstructor();
// FUNCTION: SHH 0x10d3cab0 ?Reset@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXXZ // FUNCTION: SHH360 0x82a85c28
template void TArray<TCamComAim::TSHVCamComAimPath>::Reset();
// FUNCTION: SHH 0x10d3cb70 ?Add@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a86a48
template void TArray<TCamComAim::TSHVCamComAimPath>::Add(TArray<TCamComAim::TSHVCamComAimPath> const&);
// FUNCTION: SHH 0x10d3cc00 ?Reset@?$TArray@UTSHVCamComAimWaypoint@TCamComAim@@@@QAEXXZ // FUNCTION: SHH360 0x82a85060
template void TArray<TCamComAim::TSHVCamComAimWaypoint>::Reset();
// FUNCTION: SHH 0x10d3ccc0 ?Reset@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXXZ // FUNCTION: SHH360 0x82a850f8
template void TArray<TCamComAnim::TCameraAnim>::Reset();
// FUNCTION: SHH 0x10d3cd80 ?Add@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a85cb8
template void TArray<TCamComAnim::TCameraAnim>::Add(TArray<TCamComAnim::TCameraAnim> const&);
// FUNCTION: SHH 0x10d3ce10 ?Reset@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXXZ // FUNCTION: SHH360 0x82a84bb8
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Reset();
// FUNCTION: SHH 0x10d3cec0 ?Add@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a858f0
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Add(TArray<TCamComBulletCamMode::TDeathCamPos*> const&);
// FUNCTION: SHH 0x10d3cf50 ?Reset@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a85188
template void TArray<TCamComNavigationSHV::TCameraMode>::Reset();
// FUNCTION: SHH 0x10d3d010 ?Add@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a85d20
template void TArray<TCamComNavigationSHV::TCameraMode>::Add(TArray<TCamComNavigationSHV::TCameraMode> const&);
// FUNCTION: SHH 0x10d3d0a0 ?Reset@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a85220
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Reset();
// FUNCTION: SHH 0x10d3d160 ?Add@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a85d90
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint> const&);
// FUNCTION: SHH 0x10d3d1f0 ?Reset@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a85e00
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Reset();
// FUNCTION: SHH 0x10d3d2b0 ?Add@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a86ab0
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatPathSet> const&);
// FUNCTION: SHH 0x10d3d340 ?Reset@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a85e90
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Reset();
// FUNCTION: SHH 0x10d3d400 ?Add@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a86b18
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Add(TArray<TCamComCombatSHV::TSHVCamComCombatPath> const&);
// FUNCTION: SHH 0x10d3d490 ?Reset@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXXZ // FUNCTION: SHH360 0x82a85f20
template void TArray<TCamComCombatSHV::TCombatTarget>::Reset();
// FUNCTION: SHH 0x10d3d570 ?Add@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a86b80
template void TArray<TCamComCombatSHV::TCombatTarget>::Add(TArray<TCamComCombatSHV::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3d600 ?Reset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXXZ // FUNCTION: SHH360 0x82a852b8
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Reset();
// FUNCTION: SHH 0x10d3d6c0 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a85fb0
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Add(TArray<TCamComCombatFixed::TCombatTargetSequenceCategory> const&);
// FUNCTION: SHH 0x10d3d750 ?Reset@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXXZ // FUNCTION: SHH360 0x82a86018
template void TArray<TCamComCombatFixed::TCombatTarget>::Reset();
// FUNCTION: SHH 0x10d3d810 ?Add@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a86e68
template void TArray<TCamComCombatFixed::TCombatTarget>::Add(TArray<TCamComCombatFixed::TCombatTarget> const&);
// FUNCTION: SHH 0x10d3d8a0 ?Reset@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXXZ // FUNCTION: SHH360 0x82a84c20
// FUNCTION: SHH 0x10d3d970 ?Add@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a863e8
// FUNCTION: SHH 0x10d3da00 ??$Add@PBUTSHVCamComAimPath@TCamComAim@@@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QAEXPBUTSHVCamComAimPath@TCamComAim@@0@Z // FUNCTION: SHH360 0x82a86948
template void TArray<TCamComAim::TSHVCamComAimPath>::Add<TCamComAim::TSHVCamComAimPath const*>(TCamComAim::TSHVCamComAimPath const*, TCamComAim::TSHVCamComAimPath const*);
// FUNCTION: SHH 0x10d3da40 ??$Add@PBUTCameraAnim@TCamComAnim@@@?$TArray@UTCameraAnim@TCamComAnim@@@@QAEXPBUTCameraAnim@TCamComAnim@@0@Z // FUNCTION: SHH360 0x82a859e8
template void TArray<TCamComAnim::TCameraAnim>::Add<TCamComAnim::TCameraAnim const*>(TCamComAnim::TCameraAnim const*, TCamComAnim::TCameraAnim const*);
// FUNCTION: SHH 0x10d3da80 ??$Add@PBQAUTDeathCamPos@TCamComBulletCamMode@@@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXPBQAUTDeathCamPos@TCamComBulletCamMode@@0@Z // FUNCTION: SHH360 0x82a858b0
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Add<TCamComBulletCamMode::TDeathCamPos* const*>(TCamComBulletCamMode::TDeathCamPos* const*, TCamComBulletCamMode::TDeathCamPos* const*);
// FUNCTION: SHH 0x10d3dac0 ??$Add@PBUTCameraMode@TCamComNavigationSHV@@@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXPBUTCameraMode@TCamComNavigationSHV@@0@Z // FUNCTION: SHH360 0x82a85a28
template void TArray<TCamComNavigationSHV::TCameraMode>::Add<TCamComNavigationSHV::TCameraMode const*>(TCamComNavigationSHV::TCameraMode const*, TCamComNavigationSHV::TCameraMode const*);
// FUNCTION: SHH 0x10d3db00 ??$Add@PBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a85a68
template void TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>::Add<TCamComCombatSHV::TSHVCamComCombatWaypoint const*>(TCamComCombatSHV::TSHVCamComCombatWaypoint const*, TCamComCombatSHV::TSHVCamComCombatWaypoint const*);
// FUNCTION: SHH 0x10d3db40 ??$Add@PBUTSHVCamComCombatPathSet@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPathSet@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a86988
template void TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>::Add<TCamComCombatSHV::TSHVCamComCombatPathSet const*>(TCamComCombatSHV::TSHVCamComCombatPathSet const*, TCamComCombatSHV::TSHVCamComCombatPathSet const*);
// FUNCTION: SHH 0x10d3db80 ??$Add@PBUTSHVCamComCombatPath@TCamComCombatSHV@@@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QAEXPBUTSHVCamComCombatPath@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a869c8
template void TArray<TCamComCombatSHV::TSHVCamComCombatPath>::Add<TCamComCombatSHV::TSHVCamComCombatPath const*>(TCamComCombatSHV::TSHVCamComCombatPath const*, TCamComCombatSHV::TSHVCamComCombatPath const*);
// FUNCTION: SHH 0x10d3dbc0 ??$Add@PBUTCombatTarget@TCamComCombatSHV@@@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QAEXPBUTCombatTarget@TCamComCombatSHV@@0@Z // FUNCTION: SHH360 0x82a86a08
template void TArray<TCamComCombatSHV::TCombatTarget>::Add<TCamComCombatSHV::TCombatTarget const*>(TCamComCombatSHV::TCombatTarget const*, TCamComCombatSHV::TCombatTarget const*);
// FUNCTION: SHH 0x10d3dc00 ??$Add@PBUTCombatTargetSequenceCategory@TCamComCombatFixed@@@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXPBUTCombatTargetSequenceCategory@TCamComCombatFixed@@0@Z // FUNCTION: SHH360 0x82a85aa8
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Add<TCamComCombatFixed::TCombatTargetSequenceCategory const*>(TCamComCombatFixed::TCombatTargetSequenceCategory const*, TCamComCombatFixed::TCombatTargetSequenceCategory const*);
// FUNCTION: SHH 0x10d3dc40 ??$Add@PBUTCombatTarget@TCamComCombatFixed@@@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXPBUTCombatTarget@TCamComCombatFixed@@0@Z // FUNCTION: SHH360 0x82a86be8
template void TArray<TCamComCombatFixed::TCombatTarget>::Add<TCamComCombatFixed::TCombatTarget const*>(TCamComCombatFixed::TCombatTarget const*, TCamComCombatFixed::TCombatTarget const*);
// FUNCTION: SHH 0x10d3dc80 ??$Add@PBUTBehavior@TCamComGrapple@@@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXPBUTBehavior@TCamComGrapple@@0@Z // FUNCTION: SHH360 0x82a860a8
// FUNCTION: SHH 0x10d3f0c0 ?CreateInstance@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a82120
template IInstance* TScriptDefTemplate<ICameraControlManagerSilentHill>::CreateInstance();
// FUNCTION: SHH 0x10d3f240 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82a83368
template TTypeInfoPrim TScriptDefTemplate<ICameraControlManagerSilentHill>::GetTypeInfo();
// FUNCTION: SHH 0x10d3f270 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82a821f8
template IInstance* TScriptDefTemplate<ICameraControlManagerSilentHill>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d3f410 ??_E?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a82310
// FUNCTION: SHH 0x10d3dcc0 ??$Prop_Controller_Add__@UTCamComFocus@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFocus@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a834b8
// FUNCTION: SHH 0x10d3ddc0 ??$Prop_Controller_Add__@UTCamComBulletCamMode@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComBulletCamMode@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83580
// FUNCTION: SHH 0x10d3dec0 ??$Prop_Controller_Add__@UTCamComConstantBlur@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstantBlur@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83648
// FUNCTION: SHH 0x10d3dfc0 ??$Prop_Controller_Add__@UTCamComAlignedMelee@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAlignedMelee@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83710
// FUNCTION: SHH 0x10d3e0c0 ??$Prop_Controller_Add__@UTCamComAnchor@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAnchor@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a837d8
// FUNCTION: SHH 0x10d3e1c0 ??$Prop_Controller_Add__@UTCamComAim@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAim@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a838a0
// FUNCTION: SHH 0x10d3e2c0 ??$Prop_Controller_Add__@UTCamComNavigationSHV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComNavigationSHV@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83968
// FUNCTION: SHH 0x10d3e3c0 ??$Prop_Controller_Add__@UTCamComCombatSHV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComCombatSHV@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83a30
// FUNCTION: SHH 0x10d3e4c0 ??$Prop_Controller_Add__@UTCamComAnim@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAnim@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83af8
// FUNCTION: SHH 0x10d3e5c0 ??$Prop_Controller_Add__@UTCamComInterpPosOverride@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComInterpPosOverride@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83bc0
// FUNCTION: SHH 0x10d3e6c0 ??$Prop_Controller_Add__@UTCamComPlayerOpacity@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPlayerOpacity@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83c88
// FUNCTION: SHH 0x10d3e7c0 ??$Prop_Controller_Add__@UTCamComCockpitHat@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComCockpitHat@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83d50
// FUNCTION: SHH 0x10d3e8c0 ??$Prop_Controller_Add__@UTCamComGrapple@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComGrapple@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83e18
// FUNCTION: SHH 0x10d3e9c0 ??$Prop_Controller_Add__@UTCamComUnroller@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComUnroller@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83ee0
// FUNCTION: SHH 0x10d3eac0 ??$Prop_Controller_Add__@UTCamComRunBob@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComRunBob@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a83fa8
// FUNCTION: SHH 0x10d3ebc0 ??$Prop_Controller_Add__@UTCamComConstPosFocOffset@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstPosFocOffset@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a84070
// FUNCTION: SHH 0x10d3ecc0 ??$Prop_Controller_Add__@UTCamComInvestigation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComInvestigation@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a84138
// FUNCTION: SHH 0x10d3edc0 ??$Prop_Controller_Add__@UTSHVCamComFirstPerson@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSHVCamComFirstPerson@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a84200
// FUNCTION: SHH 0x10d3eec0 ??$Prop_Controller_Add__@UTSHVCamComSepulcherBossCam@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSHVCamComSepulcherBossCam@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a842c8
// FUNCTION: SHH 0x10d3efc0 ??$Prop_Controller_Add__@UTSHVCamComFlashlight@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSHVCamComFlashlight@@P6APAXXZP6AXPAX@Z0H@Z // FUNCTION: SHH360 0x82a84390

// FUNCTION: SHH360 0x82a80dc8 ?XML_GetName@TCamComAim@@SAPBDXZ
// FUNCTION: SHH360 0x82a80dd8 ?XML_GetName@TCamComAnim@@SAPBDXZ
// FUNCTION: SHH360 0x82a80de8 ?XML_GetName@TCamComBulletCamMode@@SAPBDXZ
// FUNCTION: SHH360 0x82a80df8 ?XML_GetName@TCamComConstantBlur@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e08 ?XML_GetName@TCamComAlignedMelee@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e18 ?XML_GetName@TCamComFocus@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e28 ?XML_GetName@TCamComInterpPosOverride@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e38 ?XML_GetName@TCamComPlayerOpacity@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e48 ?XML_GetName@TCamComAnchor@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e58 ?XML_GetName@TCamComNavigationSHV@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e68 ?XML_GetName@TCamComCombatSHV@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e78 ?XML_GetName@TCamComCombatFixed@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e88 ?XML_GetName@TCamComCockpitHat@@SAPBDXZ
// FUNCTION: SHH360 0x82a80e98 ?XML_GetName@TCamComGrapple@@SAPBDXZ
// FUNCTION: SHH360 0x82a80ea8 ?XML_GetName@TCamComUnroller@@SAPBDXZ
// FUNCTION: SHH360 0x82a80eb8 ?XML_GetName@TCamComRunBob@@SAPBDXZ
// FUNCTION: SHH360 0x82a80ec8 ?XML_GetName@TCamComConstPosFocOffset@@SAPBDXZ
// FUNCTION: SHH360 0x82a80ed8 ?XML_GetName@TCamComInvestigation@@SAPBDXZ
// FUNCTION: SHH360 0x82a80ee8 ?XML_GetName@TSHVCamComFirstPerson@@SAPBDXZ
// FUNCTION: SHH360 0x82a80ef8 ?XML_GetName@TSHVCamComSepulcherBossCam@@SAPBDXZ
// FUNCTION: SHH360 0x82a80f08 ?XML_GetName@TSHVCamComFlashlight@@SAPBDXZ
// FUNCTION: SHH360 0x82a80f18 ??1?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@UAA@XZ
// FUNCTION: SHH360 0x82a80fd8 ?GetRTTIName@ICameraControlManagerSilentHill@@SAPBDXZ
// FUNCTION: SHH360 0x82a81c80 ?Destructor@?$TControllerItemInterface@UTCamComCombatFixed@@@@SAXPAX@Z
// FUNCTION: SHH360 0x82a820d8 ??0?$TScriptDefTemplate@UICameraControlManagerSilentHill@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82a82360 ??4?$IInstancePtr@UIPoint@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a82a50 ?Begin@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QBAPBUTSHVCamComAimPath@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a82a58 ?Begin@?$TArray@UTCameraAnim@TCamComAnim@@@@QBAPBUTCameraAnim@TCamComAnim@@XZ
// FUNCTION: SHH360 0x82a82a60 ?Begin@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QBAPBQAUTDeathCamPos@TCamComBulletCamMode@@XZ
// FUNCTION: SHH360 0x82a82a68 ?Begin@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QBAPBUTCameraMode@TCamComNavigationSHV@@XZ
// FUNCTION: SHH360 0x82a82a70 ?Begin@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a82a78 ?Begin@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatPathSet@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a82a80 ?Begin@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatPath@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a82a88 ?Begin@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QBAPBUTCombatTarget@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a82a90 ?Begin@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QBAPBUTCombatTargetSequenceCategory@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a82a98 ?Begin@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QBAPBUTCombatTarget@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a82aa0 ?Begin@?$TArray@UTBehavior@TCamComGrapple@@@@QBAPBUTBehavior@TCamComGrapple@@XZ
// FUNCTION: SHH360 0x82a82aa8 ?GetRTTI@ICameraControlManagerSilentHill@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a833a0 ?End@?$TArray@UTSHVCamComAimPath@TCamComAim@@@@QBAPBUTSHVCamComAimPath@TCamComAim@@XZ
// FUNCTION: SHH360 0x82a833b8 ?End@?$TArray@UTCameraAnim@TCamComAnim@@@@QBAPBUTCameraAnim@TCamComAnim@@XZ
// FUNCTION: SHH360 0x82a833d0 ?End@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QBAPBQAUTDeathCamPos@TCamComBulletCamMode@@XZ
// FUNCTION: SHH360 0x82a833e8 ?End@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QBAPBUTCameraMode@TCamComNavigationSHV@@XZ
// FUNCTION: SHH360 0x82a83408 ?End@?$TArray@UTSHVCamComCombatWaypoint@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatWaypoint@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a83428 ?End@?$TArray@UTSHVCamComCombatPathSet@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatPathSet@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a83440 ?End@?$TArray@UTSHVCamComCombatPath@TCamComCombatSHV@@@@QBAPBUTSHVCamComCombatPath@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a83458 ?End@?$TArray@UTCombatTarget@TCamComCombatSHV@@@@QBAPBUTCombatTarget@TCamComCombatSHV@@XZ
// FUNCTION: SHH360 0x82a83470 ?End@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QBAPBUTCombatTargetSequenceCategory@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a83488 ?End@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QBAPBUTCombatTarget@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a834a0 ?End@?$TArray@UTBehavior@TCamComGrapple@@@@QBAPBUTBehavior@TCamComGrapple@@XZ
// FUNCTION: SHH360 0x82a84670 ??4TCamComInterpPosOverride@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a846b8 ??4TCamComPlayerOpacity@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a846d0 ??4TCamComAnchor@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a84820 ??4TCamComUnroller@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a84b98 ??4TSHVCamComFlashlight@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a84de0 ??$Prop_Controller_Add_@UTCamComFocus@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComFocus@@0H@Z
// FUNCTION: SHH360 0x82a84e00 ??$Prop_Controller_Add_@UTCamComBulletCamMode@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComBulletCamMode@@0H@Z
// FUNCTION: SHH360 0x82a84e20 ??$Prop_Controller_Add_@UTCamComConstantBlur@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstantBlur@@0H@Z
// FUNCTION: SHH360 0x82a84e40 ??$Prop_Controller_Add_@UTCamComAlignedMelee@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAlignedMelee@@0H@Z
// FUNCTION: SHH360 0x82a84e60 ??$Prop_Controller_Add_@UTCamComAnchor@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAnchor@@0H@Z
// FUNCTION: SHH360 0x82a84e80 ??$Prop_Controller_Add_@UTCamComAim@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAim@@0H@Z
// FUNCTION: SHH360 0x82a84ea0 ??$Prop_Controller_Add_@UTCamComNavigationSHV@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComNavigationSHV@@0H@Z
// FUNCTION: SHH360 0x82a84ec0 ??$Prop_Controller_Add_@UTCamComCombatSHV@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComCombatSHV@@0H@Z
// FUNCTION: SHH360 0x82a84ee0 ??$Prop_Controller_Add_@UTCamComAnim@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAnim@@0H@Z
// FUNCTION: SHH360 0x82a84f00 ??$Prop_Controller_Add_@UTCamComInterpPosOverride@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComInterpPosOverride@@0H@Z
// FUNCTION: SHH360 0x82a84f20 ??$Prop_Controller_Add_@UTCamComPlayerOpacity@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComPlayerOpacity@@0H@Z
// FUNCTION: SHH360 0x82a84f40 ??$Prop_Controller_Add_@UTCamComCockpitHat@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComCockpitHat@@0H@Z
// FUNCTION: SHH360 0x82a84f60 ??$Prop_Controller_Add_@UTCamComGrapple@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComGrapple@@0H@Z
// FUNCTION: SHH360 0x82a84f80 ??$Prop_Controller_Add_@UTCamComUnroller@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComUnroller@@0H@Z
// FUNCTION: SHH360 0x82a84fa0 ??$Prop_Controller_Add_@UTCamComRunBob@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComRunBob@@0H@Z
// FUNCTION: SHH360 0x82a84fc0 ??$Prop_Controller_Add_@UTCamComConstPosFocOffset@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstPosFocOffset@@0H@Z
// FUNCTION: SHH360 0x82a84fe0 ??$Prop_Controller_Add_@UTCamComInvestigation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComInvestigation@@0H@Z
// FUNCTION: SHH360 0x82a85000 ??$Prop_Controller_Add_@UTSHVCamComFirstPerson@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTSHVCamComFirstPerson@@0H@Z
// FUNCTION: SHH360 0x82a85020 ??$Prop_Controller_Add_@UTSHVCamComSepulcherBossCam@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTSHVCamComSepulcherBossCam@@0H@Z
// FUNCTION: SHH360 0x82a85040 ??$Prop_Controller_Add_@UTSHVCamComFlashlight@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTSHVCamComFlashlight@@0H@Z
// FUNCTION: SHH360 0x82a85348 ?Reserve@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a85ae8 ?Reserve@?$TArray@UTBehavior@TCamComGrapple@@@@QAAXH@Z

// FUNCTION: SHH360 0x83196668 static ??__E__s_ICameraControlManagerSilentHillScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0490 static ??__F__s_ICameraControlManagerSilentHillScriptDef@@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x82a84c88 ??$Prop_Controller_Add_@UTCamComFocus@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComFocus@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComFocus&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84c90 ??$Prop_Controller_Add_@UTCamComBulletCamMode@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComBulletCamMode@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComBulletCamMode&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84c98 ??$Prop_Controller_Add_@UTCamComConstantBlur@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstantBlur@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComConstantBlur&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84ca0 ??$Prop_Controller_Add_@UTCamComAlignedMelee@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAlignedMelee@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComAlignedMelee&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84ca8 ??$Prop_Controller_Add_@UTCamComAnchor@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAnchor@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComAnchor&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cb0 ??$Prop_Controller_Add_@UTCamComAim@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAim@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComAim&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cb8 ??$Prop_Controller_Add_@UTCamComNavigationSHV@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComNavigationSHV@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComNavigationSHV&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cc0 ??$Prop_Controller_Add_@UTCamComCombatSHV@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComCombatSHV@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComCombatSHV&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cc8 ??$Prop_Controller_Add_@UTCamComAnim@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComAnim@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComAnim&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cd0 ??$Prop_Controller_Add_@UTCamComInterpPosOverride@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComInterpPosOverride@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComInterpPosOverride&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cd8 ??$Prop_Controller_Add_@UTCamComPlayerOpacity@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComPlayerOpacity@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComPlayerOpacity&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84ce0 ??$Prop_Controller_Add_@UTCamComCockpitHat@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComCockpitHat@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComCockpitHat&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84ce8 ??$Prop_Controller_Add_@UTCamComGrapple@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComGrapple@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComGrapple&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cf0 ??$Prop_Controller_Add_@UTCamComUnroller@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComUnroller@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComUnroller&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84cf8 ??$Prop_Controller_Add_@UTCamComRunBob@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComRunBob@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComRunBob&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84d00 ??$Prop_Controller_Add_@UTCamComConstPosFocOffset@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComConstPosFocOffset@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComConstPosFocOffset&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84d08 ??$Prop_Controller_Add_@UTCamComInvestigation@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTCamComInvestigation@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TCamComInvestigation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84d10 ??$Prop_Controller_Add_@UTSHVCamComFirstPerson@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTSHVCamComFirstPerson@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TSHVCamComFirstPerson&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84d18 ??$Prop_Controller_Add_@UTSHVCamComSepulcherBossCam@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTSHVCamComSepulcherBossCam@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TSHVCamComSepulcherBossCam&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH360 0x82a84d20 ??$Prop_Controller_Add_@UTSHVCamComFlashlight@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTSHVCamComFlashlight@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TScriptDef::Prop_Controller_Add_(const char*, TSHVCamComFlashlight&, void* (*)(), void (*)(void*), const char*, int);
#endif
