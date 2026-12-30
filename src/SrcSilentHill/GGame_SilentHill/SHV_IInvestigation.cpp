// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
// include-x360: ..\..\Slayer
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#endif
#include <standard\TPropertySystem.h>
#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "StdIDString.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
#include "ICameraControl.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "SHV_IAlex.h"
// FUNCTION: SHH 0x10e5c5e0 ??0?$TArray@PAUIInvestigationFocusPoint@@@@QAE@XZ // FUNCTION: SHH360 0x82b47558
// FUNCTION: SHH 0x10e5c660 ??1?$TArray@PAUIInvestigationFocusPoint@@@@UAE@XZ // FUNCTION: SHH360 0x82b4a008
// FUNCTION: SHH 0x10e5c750 ?OnHeapSwitch@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ // FUNCTION: SHH360 0x82b475b0
// FUNCTION: SHH 0x10e5c790 ?OnHeapReset@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ // FUNCTION: SHH360 0x82b4a080
// FUNCTION: SHH 0x10e5c850 ?Add@?$TArray@PAUIInvestigationFocusPoint@@@@QAEHABQAUIInvestigationFocusPoint@@@Z // FUNCTION: SHH360 0x82b4ae68
// FUNCTION: SHH 0x10e5c9f0 ??_E?$TArray@PAUIInvestigationFocusPoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b4a0e8
// FUNCTION: SHH 0x10e5d220 ?At@?$TArray@PAUIInvestigationFocusPoint@@@@QAEAAPAUIInvestigationFocusPoint@@H@Z // FUNCTION: SHH360 0x82b477f0
// FUNCTION: SHH 0x10e5d310 ?Expand@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXH@Z // FUNCTION: SHH360 0x82b4a9f0
// FUNCTION: SHH 0x10e5d3b0 ?MoveToNewBuffer@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXXZ // FUNCTION: SHH360 0x82b4a138
// FUNCTION: SHH 0x10e5e6c0 ?SetAllocLength@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXH@Z // FUNCTION: SHH360 0x82b4a260
// FUNCTION: SHH 0x10e5e870 ?Allocate@?$TArray@PAUIInvestigationFocusPoint@@@@CAPAPAUIInvestigationFocusPoint@@H@Z // FUNCTION: SHH360 0x82b479a8
// FUNCTION: SHH 0x10e5ed60 ?Erase@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXPAPAUIInvestigationFocusPoint@@0@Z // FUNCTION: SHH360 0x82b483f8
// include: c:\slayer\PC\Slayer
template TArray<IInvestigationFocusPoint*>::TArray();
template TArray<IInvestigationFocusPoint*>::~TArray();
template void TArray<IInvestigationFocusPoint*>::OnHeapSwitch();
template void TArray<IInvestigationFocusPoint*>::OnHeapReset();
template int TArray<IInvestigationFocusPoint*>::Add(IInvestigationFocusPoint* const&);
template IInvestigationFocusPoint*& TArray<IInvestigationFocusPoint*>::At(int);
template void TArray<IInvestigationFocusPoint*>::Expand(int);
template void TArray<IInvestigationFocusPoint*>::MoveToNewBuffer();
template void TArray<IInvestigationFocusPoint*>::SetAllocLength(int);
template IInvestigationFocusPoint** TArray<IInvestigationFocusPoint*>::Allocate(int);
template void TArray<IInvestigationFocusPoint*>::Erase(IInvestigationFocusPoint**, IInvestigationFocusPoint**);
template TArray<IInstancePtr<IInvestigationFocusPoint> >::TArray(); // FUNCTION: SHH 0x10e5bdb0 ??0?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAE@XZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Clear(); // FUNCTION: SHH 0x10e5be30 ?Clear@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXXZ // FUNCTION: SHH360 0x82b4a8e0
template IInstancePtr<IInvestigationFocusPoint>::~IInstancePtr(); // FUNCTION: SHH 0x10e5c090 ??1?$IInstancePtr@UIInvestigationFocusPoint@@@@QAE@XZ
template IInstancePtr<IInvestigation>::~IInstancePtr(); // FUNCTION: SHH 0x10e5c0a0 ??1?$IInstancePtr@UIInvestigation@@@@QAE@XZ
template IInstancePtr<IInvestigationPuzzleController>::~IInstancePtr(); // FUNCTION: SHH 0x10e5c450 ??1?$IInstancePtr@UIInvestigationPuzzleController@@@@QAE@XZ // FUNCTION: SHH360 0x82b47530
// FUNCTION: SHH 0x10e5ca30 ?At@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEAAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z // FUNCTION: SHH360 0x82b47608
template IInstancePtr<IInvestigationFocusPoint>& TArray<IInstancePtr<IInvestigationFocusPoint> >::At(int);
// FUNCTION: SHH 0x10e5cb20 ?Expand@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXH@Z // FUNCTION: SHH360 0x82b4af98
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Expand(int);
// FUNCTION: SHH 0x10e5e210 ?Allocate@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@CAPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z // FUNCTION: SHH360 0x82b478b8
template IInstancePtr<IInvestigationFocusPoint>* TArray<IInstancePtr<IInvestigationFocusPoint> >::Allocate(int);
// FUNCTION: SHH 0x10e5e930 ?Erase@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@0@Z // FUNCTION: SHH360 0x82b4a378
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Erase(IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*);
#include "StdMathTrig.h"
// FUNCTION: SHH 0x10e5bef0 ?Add@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEHABU?$IInstancePtr@UIInvestigationFocusPoint@@@@@Z // FUNCTION: SHH360 0x82b4c488
template int TArray<IInstancePtr<IInvestigationFocusPoint> >::Add(IInstancePtr<IInvestigationFocusPoint> const&);
// FUNCTION: SHH 0x10e5cbc0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXXZ // FUNCTION: SHH360 0x82b4a928
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10e5e040 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXH@Z // FUNCTION: SHH360 0x82b4aa98
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::SetAllocLength(int);
#include "../../Slayer/StdGlobal/EGInterface.h"
// FUNCTION: SHH 0x10e5ea50 ??$Move@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@00@Z // FUNCTION: SHH360 0x82b4a420
template void opt::Move<IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*>(IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*);
#include "SHV_Swarm.h"
#include "TInstRenderData.h"
#include <float.h>
#include "../../SrcCore/GMesh/GMAttachment.h"
struct TRTTI;
// FUNCTION: SHH 0x10e5c1c0 ??0?$TArray@UTInvestigationAnimationEvent@@@@QAE@XZ // FUNCTION: SHH360 0x82b474a8
template TArray<TInvestigationAnimationEvent>::TArray();
// FUNCTION: SHH 0x10e5c240 ??1?$TArray@UTInvestigationAnimationEvent@@@@UAE@XZ // FUNCTION: SHH360 0x82b4ad38
template TArray<TInvestigationAnimationEvent>::~TArray();
// FUNCTION: SHH 0x10e5c340 ?OnHeapSwitch@?$TArray@UTInvestigationAnimationEvent@@@@UAEXXZ // FUNCTION: SHH360 0x82b47500
template void TArray<TInvestigationAnimationEvent>::OnHeapSwitch();
// FUNCTION: SHH 0x10e5c380 ?OnHeapReset@?$TArray@UTInvestigationAnimationEvent@@@@UAEXXZ // FUNCTION: SHH360 0x82b4add8
template void TArray<TInvestigationAnimationEvent>::OnHeapReset();
// FUNCTION: SHH 0x10e5cdb0 ?At@?$TArray@UTInvestigationAnimationEvent@@@@QAEAAUTInvestigationAnimationEvent@@H@Z // FUNCTION: SHH360 0x82b47748
template TInvestigationAnimationEvent& TArray<TInvestigationAnimationEvent>::At(int);
// FUNCTION: SHH 0x10e5cea0 ??$Destroy@PAUTInvestigationAnimationEvent@@@opt@@YAXPAUTInvestigationAnimationEvent@@0@Z // FUNCTION: SHH360 0x82b4a9c0
template void opt::Destroy<TInvestigationAnimationEvent*>(TInvestigationAnimationEvent*, TInvestigationAnimationEvent*);
// FUNCTION: SHH 0x10e5d460 ??1?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAE@XZ // FUNCTION: SHH360 0x82b4c698
template TProperty_GroupList<TInvestigationAnimationEvent>::~TProperty_GroupList();
// FUNCTION: SHH 0x10e5d510 ?GetTypeInfo@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b4c8d8
template TTypeInfoPrim TProperty_GroupList<TInvestigationAnimationEvent>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10e5d540 ?IsTypeOf@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b4c910
template bool TProperty_GroupList<TInvestigationAnimationEvent>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10e5d5c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b4c8a0
template TTypeInfoPrim TProperty_GroupList<TInvestigationAnimationEvent>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10e5d5f0 ?GetTypeName@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEPBDXZ // FUNCTION: SHH360 0x82b4c730
template char const* TProperty_GroupList<TInvestigationAnimationEvent>::GetTypeName();
// FUNCTION: SHH 0x10e5d610 ?NewProperty@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b4ca40
template TProperty* TProperty_GroupList<TInvestigationAnimationEvent>::NewProperty()const ;
// FUNCTION: SHH 0x10e5d6f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82b4c740
template void* TProperty_GroupList<TInvestigationAnimationEvent>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10e5d720 ?GetValue@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAUTInvestigationAnimationEvent@@QAXF@Z // FUNCTION: SHH360 0x82b4c750
template TInvestigationAnimationEvent* TProperty_GroupList<TInvestigationAnimationEvent>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10e5d7c0 ?SetValue@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEXPAXABQAUTInvestigationAnimationEvent@@F@Z // FUNCTION: SHH360 0x82b4c9a0
template void TProperty_GroupList<TInvestigationAnimationEvent>::SetValue(void*, TInvestigationAnimationEvent* const&, short);
// FUNCTION: SHH 0x10e5d8d0 ?SerializeList@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82b4f118
template void TProperty_GroupList<TInvestigationAnimationEvent>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10e5da00 ?SerializeItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b4c7e8
template void TProperty_GroupList<TInvestigationAnimationEvent>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e5da60 ?ConstrainItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82b4c858
template void TProperty_GroupList<TInvestigationAnimationEvent>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10e5daa0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82b4e0b8
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::NewProperty()const ;
// FUNCTION: SHH 0x10e5db50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82b4f228
template int TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10e5dc10 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82b4cab0
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10e5dc50 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x82b4b0d8
template int TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10e5dc90 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82b4b108
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10e5dcf0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82b4b168
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e5dd70 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82b4b1a0
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::Constrain(void*, short);
// FUNCTION: SHH 0x10e5de20 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInvestigationAnimationEvent@@@@QAX@Z // FUNCTION: SHH360 0x82b4b240
template TArray<TInvestigationAnimationEvent>& TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10e5de80 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInvestigationAnimationEvent@@QAXF@Z // FUNCTION: SHH360 0x82b4b2c0
template TInvestigationAnimationEvent& TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10e5df40 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82b4b3e8
template bool TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10e5e260 ?SetLength@?$TArray@UTInvestigationAnimationEvent@@@@QAEXHABUTInvestigationAnimationEvent@@@Z // FUNCTION: SHH360 0x82b4e130
template void TArray<TInvestigationAnimationEvent>::SetLength(int, TInvestigationAnimationEvent const&);
// FUNCTION: SHH 0x10e5e3e0 ?Add@?$TArray@UTInvestigationAnimationEvent@@@@QAEHABUTInvestigationAnimationEvent@@@Z // FUNCTION: SHH360 0x82b4e1d8
template int TArray<TInvestigationAnimationEvent>::Add(TInvestigationAnimationEvent const&);
// FUNCTION: SHH 0x10e5e650 ?Remove@?$TArray@UTInvestigationAnimationEvent@@@@QAE_NH@Z // FUNCTION: SHH360 0x82b4b518
template bool TArray<TInvestigationAnimationEvent>::Remove(int);
// FUNCTION: SHH 0x10e5e8c0 ??$rtti_cast@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@@@YAPAU?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b4b378
template TProperty_GroupList<TInvestigationAnimationEvent>* rtti_cast<TProperty_GroupList<TInvestigationAnimationEvent> >(TRTTI*);
// FUNCTION: SHH 0x10e5eaf0 ?Erase@?$TArray@UTInvestigationAnimationEvent@@@@QAEXPAUTInvestigationAnimationEvent@@0@Z // FUNCTION: SHH360 0x82b4abd0
template void TArray<TInvestigationAnimationEvent>::Erase(TInvestigationAnimationEvent*, TInvestigationAnimationEvent*);
// FUNCTION: SHH 0x10e5ec00 ?Expand@?$TArray@UTInvestigationAnimationEvent@@@@AAEXH@Z // FUNCTION: SHH360 0x82b4cbd0
template void TArray<TInvestigationAnimationEvent>::Expand(int);
// FUNCTION: SHH 0x10e5eca0 ?MoveToNewBuffer@?$TArray@UTInvestigationAnimationEvent@@@@AAEXXZ // FUNCTION: SHH360 0x82b4b578
template void TArray<TInvestigationAnimationEvent>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e5ee40 ?SetAllocLength@?$TArray@UTInvestigationAnimationEvent@@@@QAEXH@Z // FUNCTION: SHH360 0x82b4b608
template void TArray<TInvestigationAnimationEvent>::SetAllocLength(int);
// FUNCTION: SHH 0x10e5efe0 ?Allocate@?$TArray@UTInvestigationAnimationEvent@@@@CAPAUTInvestigationAnimationEvent@@H@Z // FUNCTION: SHH360 0x82b47a40
template TInvestigationAnimationEvent* TArray<TInvestigationAnimationEvent>::Allocate(int);
// FUNCTION: SHH 0x10e5c9b0 ??_E?$TArray@UTInvestigationAnimationEvent@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b4af48
// FUNCTION: SHH 0x10e5dfc0 ??_E?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b4cb10

TInvestigationAnimationEvent::TInvestigationAnimationEvent() : m_TweenValue(12.0f), m_LimitToChar("Alex") // FUNCTION: SHH 0x10e59ae0 // FUNCTION: SHH360 0x82b49ed8
{
	m_controller.LimitToSpecificCharacter(*m_LimitToChar);
	m_controller.LimitToSpecificAnimations("Alex_Investigation_Enter_");
}
void TInvestigationAnimationEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e59b80 // FUNCTION: SHH360 0x82b470e0
{
	m_controller.Prop_SerializeSequenceController(pScriptDef, "Animation", "m_controller");
	pScriptDef->Prop_AddFlt("Tween", m_TweenValue, 0, -1e38f, 1e38f);
}
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
bool IInvestigation::m_bShowRig = false; // GLOBAL: SHH 0x11deebe8
#undef GetObject
INSTANCE_IMPLEMENT(IInvestigation, ITriggerBound) // FUNCTION: SHH 0x10e51ce0 // FUNCTION: SHH 0x10e51cf0 // FUNCTION: SHH 0x10e51d00 // FUNCTION: SHH 0x10e51d10 // FUNCTION: SHH 0x10e51d20 // FUNCTION: SHH360 0x82b46570 // FUNCTION: SHH360 0x82b46580 // FUNCTION: SHH360 0x82b46590 // FUNCTION: SHH360 0x82b46598 // FUNCTION: SHH360 0x82b465a8
TIDString IInvestigation::m_idsScriptFn_Start = TIDStringLiteral("InvestigationActivate"); /* GLOBAL: SHH 0x11deebec */ TSList<IInvestigation*> IInvestigation::s_m_dActiveInvestigations;
IInvestigation* IInvestigation::GetActiveInvestigation() // FUNCTION: SHH 0x10e51d60 // FUNCTION: SHH360 0x82b47ba0
{
	TNodeS_<IInvestigation*>* pHead = s_m_dActiveInvestigations.GetHead();
	if (!pHead)
		return 0;
	return pHead->item;
}

void IInvestigation::SetActiveInvestigation(IInvestigation* pInvestigation) // FUNCTION: SHH 0x10e51d80 // FUNCTION: SHH360 0x82b48540
{
	if (!s_m_dActiveInvestigations.Contains(pInvestigation))
		s_m_dActiveInvestigations.PushBack(pInvestigation);
}

void IInvestigation::RemoveActiveInvestigation(IInvestigation* pInvestigation) // FUNCTION: SHH 0x10e51de0 // FUNCTION: SHH360 0x82b4a588
{
	s_m_dActiveInvestigations.Remove(pInvestigation);
}

IInvestigation::IInvestigation() // FUNCTION: SHH 0x10e51e00 // FUNCTION: SHH360 0x82b4b700
	: m_eState(INVESTIGATION_STATE_OFF)
	, m_bInterrupted(false)
	, m_highlightedAction(IInvestigationFocusPoint::TYPE_NONE)
	, m_lastHighlightedAction(IInvestigationFocusPoint::TYPE_NONE)
	, m_pActiveFocusPoint(0)
	, m_pLastFP(0)
	, m_input(INPUT_NONE)
	, m_idsInvitationMsg(TIDStringLiteral("IDS_INVESTIGATION_INVITE"))
	, m_fFocusAngleCOS(0.0f)
#ifndef _XBOX
	, m_bPrevFlashlightState(false)
#endif
	, m_bFlashlightStateSaved(false)
	, m_fSelectionLockoutTimer(0.0f)
	, m_FocusPointSelectionMode(FP_SELECTION_MODE_LOOK)
	, m_bFixedCameraView(true)
	, m_CurrentIndex(0)
	, m_bTransSeq(false)
	, m_bPlayerPositioned(false)
	, m_bAllowStand(true)
	, m_bAllowCrouch(false)
	, m_bAllowKneel(false)
	, m_fFocusAngle(12.0f)
	, m_nLightBrightness(0)
	, m_nAcceptanceAngle(60)
	, m_PuzzleController(0)
#ifndef _XBOX
	, m_nCountDown(0)
#endif
	, m_pItemQueuedForFP(0)
	, m_pRigMesh(0)
{
	m_RiggingMeshSpec.m_file.SetPath("");
	m_dPointsOfFocus.Clear();
	m_dSurpriseTriggerList.Clear();
	m_dExitTriggerList.Clear();
	m_triggerOnlyOnce = false;
	m_NoTriggerWhenOccupied = false;
	m_untriggerUponExit = true;
	m_timerGroup = 0x10;
}

IInvestigation::~IInvestigation() // FUNCTION: SHH 0x10e520a0 // FUNCTION: SHH360 0x82b4ba80
{
	RemoveActiveInvestigation(this);
	delete m_pRigMesh;
	m_pRigMesh = 0;
}

void IInvestigation::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e52e60 // FUNCTION: SHH360 0x82b46658
{
	IObject::Serialize(aArchive);
}

void IInvestigation::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10e52e80 // FUNCTION: SHH360 0x82b48d28
{
	for (int i = 0; i < m_dSequences.Length(); ++i)
		m_dSequences.At(i).m_controller.Serialize();
	IObject::SerializeProperties(aArchive);
}

bool IInvestigation::CanUseItemNow() // FUNCTION: SHH 0x10e52220 // FUNCTION: SHH360 0x82b47bc0
{
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (!pInvestigation)
		return false;
	if (pInvestigation->m_eState != INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS && pInvestigation->m_eState != INVESTIGATION_STATE_INVITE_TO_ACTION_POINT
		&& pInvestigation->m_eState != INVESTIGATION_STATE_WAIT_FOR_ACTION && pInvestigation->m_eState != INVESTIGATION_STATE_INVITATION_STANDS)
		return false;
	IInvestigationFocusPoint* pFP = pInvestigation->GetActiveFocusPoint();
	if (!pFP)
		return false;
	if (pInvestigation->m_highlightedAction == IInvestigationFocusPoint::TYPE_PLACE)
		return !pFP->GetState()->HasObjectAttached();
	return false;
}

bool IInvestigation::UseItemExternally(IWeapon* pItem) // FUNCTION: SHH 0x10e522d0 // FUNCTION: SHH360 0x82b4a5c0
{
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (pInvestigation)
	{
		if (!pInvestigation->IsInvitingToFocusPoint())
			return pInvestigation->UseItemOnAllFP(pItem);
		else
		{
			if (pInvestigation->GetActiveFocusPoint()->GetAction() != IInvestigationFocusPoint::TYPE_PLACE)
				return false;
			IInvestigationFocusState_Place* pPlaceState = static_cast<IInvestigationFocusState_Place*>(pInvestigation->GetActiveFocusPoint()->GetState());
			if (pPlaceState->m_pObject.GetPtr())
				return false;
			return pPlaceState->PlaceItemImmediate(pItem);
		}
	}
	return false;
}
bool IInvestigation::PlaceItem(IWeapon* pItem) // FUNCTION: SHH 0x10e52810 // FUNCTION: SHH360 0x82b48818
{
#ifdef _XBOX // Keep the assertion on its recorded line in each build.
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (pInvestigation && !pInvestigation->m_pItemQueuedForFP)
	{
		IInvestigationFocusPoint* pFP = pInvestigation->GetActiveFocusPoint();
		ASSERT(pFP);
#else
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (pInvestigation && !pInvestigation->m_pItemQueuedForFP)
	{
		IInvestigationFocusPoint* pFP = pInvestigation->GetActiveFocusPoint();
		ASSERT(pFP);
#endif
		if (CanUseItemNow() && pInvestigation->CharWithinAcceptableAngle())
		{
			IInvestigationFocusState_Place* pPlaceState = static_cast<IInvestigationFocusState_Place*>(pFP->GetState());
			bool bPlaced = pPlaceState->PlaceItem(pItem);
			if (!bPlaced && pInvestigation->m_pItemQueuedForFP)
			{
				pInvestigation->m_eState = INVESTIGATION_STATE_PERFORM_ACTION;
				ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
				if (pPlayer)
				{
					pInvestigation->m_pItemQueuedForFP->SetOwner(0);
					pPlayer->Inventory()->Pack(pInvestigation->m_pItemQueuedForFP);
				}
				pInvestigation->m_pItemQueuedForFP = 0;
			}
			return bPlaced;
		}
	}
	return false;
}
bool IInvestigation::UseItem(IWeapon* pItem) // FUNCTION: SHH 0x10e526a0 // FUNCTION: SHH360 0x82b4e2c0
{
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (pInvestigation && !pInvestigation->m_pItemQueuedForFP)
	{
		IInvestigationFocusPoint* pFP = pInvestigation->GetActiveFocusPoint();
		if (pFP)
		{
			if (CanUseItemNow() && pInvestigation->CharWithinAcceptableAngle())
			{
				if (pInvestigation->m_eState == INVESTIGATION_STATE_INVITATION_STANDS || (pInvestigation->m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS && !pInvestigation->m_pItemQueuedForFP))
				{
					pInvestigation->QueueItemForFP(pItem);
					return true;
				}
				return PlaceItem(pItem);
			}
		}
		else if (pInvestigation->FindActiveFocusPoint(false))
		{
			pFP = pInvestigation->GetActiveFocusPoint();
			if (pFP && pFP->GetAction() == IInvestigationFocusPoint::TYPE_PLACE && CanUseItemNow())
			{
				return UseItem(pItem);
			}
			else if (pInvestigation->PreInvitationActive() && pInvestigation->CharWithinAcceptableAngle())
			{
				pInvestigation->QueueItemForFP(pItem);
				return true;
			}
			else if (pInvestigation->InvitationActive() && pInvestigation->CharWithinAcceptableAngle())
			{
				pInvestigation->QueueItemForFP(pItem);
				return true;
			}
		}
	}
	return false;
}


































void IInvestigation::Prop_Serialize() // FUNCTION: SHH 0x10e52ee0 // FUNCTION: SHH360 0x82b4f4d0
{
	ITriggerBound::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProp;
	pProp = pDef->Prop_AddInstPtrList("Focus Points", m_dPointsOfFocus, 100, 0);
	pProp->SetHelpText("List of focus points involved in this Investigation Area.");
	pProp->nSlayEdPropType = 2;
	pProp = pDef->Prop_AddFlt("Focus Angle", m_fFocusAngle, 0, -1e38f, 1e38f);
	pProp->SetHelpText("Make this angle smaller to require the camera to face the focus points more before the action is availbable.");
	pProp = pDef->Prop_AddInstPtrList("Trigger Surpise", m_dSurpriseTriggerList, 256, 0);
	pProp->SetHelpText("List of objects to trigger for a surprise.  Sent just as investigation is entered.");
	pProp = pDef->Prop_AddInstPtrList("Exit Triggers", m_dExitTriggerList, 256, 0);
	pProp->SetHelpText("List of object to trigger when this investigation is exited");
	pProp = pDef->Prop_AddBool("Stand", m_bAllowStand, 0);
	pProp->SetHelpText("Is Alex allowed to stand during this investigation.");
	pProp = pDef->Prop_AddBool("Crouch", m_bAllowCrouch, 0);
	pProp->SetHelpText("Is Alex allowed to crouch during this investigation.");
	pProp = pDef->Prop_AddBool("Kneel", m_bAllowKneel, 0);
	pProp->SetHelpText("Is Alex allowed to kneel during this investigation.");
	pProp = pDef->Prop_AddInt("Flashlight Brightness", m_nLightBrightness, 0, 0, 100);
	pProp->SetHelpText("Integer value: 0 means the flashlight is off.  100 means fully on flashlight.");
	pProp = pDef->Prop_AddInt("Acceptance Angle", m_nAcceptanceAngle, 0, 0, 180);
	pProp->SetHelpText("The character must be in the investigation bound and facing less that this integer angle before investigation will be offered.  0 to 180, angle is both right and left from investigation facing.  180 means any direction is acceptable. greater than 90 is facing away.");
	pProp = pDef->Prop_AddIDStr("TID Normal Invitation", m_idsInvitationMsg, 0);
	pProp->SetHelpText("TIDString tag for invitation to enter this investigation.");
	pProp = pDef->Prop_AddMesh("Setup Rig", m_RiggingMeshSpec.m_file.GetPath(), m_RiggingMeshSpec, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Alignment Rigging for setup");
#ifdef _XBOX // The two builds record different source lines for the property.
	pProp = pDef->Prop_AddGrpList_("Animations", m_dSequences, 256, 0, __FILE__, __LINE__);
#else
	pProp = pDef->Prop_AddGrpList_("Animations",
		m_dSequences,
		256,
		0,
		__FILE__, __LINE__);
#endif
	pProp->SetHelpText("Add each animation sequences that you want to use for this investigation");
	pProp = pDef->Prop_AddInstPtr("Puzzle Controller", m_PuzzleController, 0);
	pProp->SetHelpText("Puzzle Controller if there are any focus points that are for a puzzle.");
	pProp->nSlayEdPropType = 2;
	m_triggerOnlyOnce = false;
	m_NoTriggerWhenOccupied = false;
	m_untriggerUponExit = true;
}
void IInvestigation::HasBeenUnTriggered() // FUNCTION: SHH 0x10e53900 // FUNCTION: SHH360 0x82b4a750
{
	RemoveActiveInvestigation(this);
	Character_ClearInvestigationBound();
	RemoveInvitation();
	m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
	if (m_eState != INVESTIGATION_STATE_EXIT)
	{
		RestoreCamera();
		StopFlashlight();
	}
	m_eState = INVESTIGATION_STATE_OFF;
	DeactivateTick();
	Character_EndTween();
}

void IInvestigation::Ghost() // FUNCTION: SHH 0x10e54900 // FUNCTION: SHH360 0x82b466f8
{
	IObject::Ghost();
}

void IInvestigation::ActivateTick() // FUNCTION: SHH 0x10e549e0 // FUNCTION: SHH360 0x82b46700
{
	SetManagerFlags(managerFlags | 8);
}

void IInvestigation::DeactivateTick() // FUNCTION: SHH 0x10e54a00 // FUNCTION: SHH360 0x82b46710
{
	SetManagerFlags(managerFlags & ~8);
}

void IInvestigation::SetNewActiveFP(IInvestigationFocusPoint* pNewFP) // FUNCTION: SHH 0x10e55750 // FUNCTION: SHH360 0x82b469f8
{
	m_pLastFP = m_pActiveFocusPoint;
	if (!m_pActiveFocusPoint)
		m_highlightedAction = IInvestigationFocusPoint::TYPE_NONE;
	m_pActiveFocusPoint = pNewFP;
}

bool IInvestigation::UpdateActiveFPAction() // FUNCTION: SHH 0x10e557a0 // FUNCTION: SHH360 0x82b46a18
{
	IInvestigationFocusPoint::TIPActionEnum eSavedLastAction = m_lastHighlightedAction;
	m_lastHighlightedAction = m_highlightedAction;
	if (m_pActiveFocusPoint)
		m_highlightedAction = m_pActiveFocusPoint->GetAction();
	return m_highlightedAction != eSavedLastAction;
}

void IInvestigation::PlayerInput_Action() // FUNCTION: SHH 0x10e55aa0 // FUNCTION: SHH360 0x82b46a50
{
	if (m_pItemQueuedForFP)
		return;
#ifndef _XBOX
	if (m_fSelectionLockoutTimer > 0.0f)
		return;
#endif
	m_input = INPUT_ACTION;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->PlayerInput(m_input);
}

void IInvestigation::PlayerInput_Action2() // FUNCTION: SHH 0x10e55b20 // FUNCTION: SHH360 0x82b46a90
{
	if (m_pItemQueuedForFP)
		return;
#ifndef _XBOX
	if (m_fSelectionLockoutTimer > 0.0f)
		return;
#endif
	m_input = INPUT_ACTION2;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->PlayerInput(m_input);
}

void IInvestigation::PlayerInput_Back() // FUNCTION: SHH 0x10e55ba0 // FUNCTION: SHH360 0x82b46ad0
{
	if (m_pItemQueuedForFP)
		return;
#ifndef _XBOX
	if (m_fSelectionLockoutTimer > 0.0f)
		return;
#endif
	m_input = INPUT_BACK;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->PlayerInput(m_input);
}

void IInvestigation::PlayerInput_SetLStickInputFromDirection(E_DIRECTION dir) // FUNCTION: SHH 0x10e55c20 // FUNCTION: SHH360 0x82b46b10
{
	if (m_pItemQueuedForFP)
		return;
	switch (dir)
	{
	case UP:
		m_input = INPUT_LSTICK_UP;
		break;
	case DOWN:
		m_input = INPUT_LSTICK_DN;
		break;
	case LEFT:
		m_input = INPUT_LSTICK_LT;
		break;
	case RIGHT:
		m_input = INPUT_LSTICK_RT;
		break;
	}
}

void IInvestigation::PlayerInput_SetRStickInputFromDirection(E_DIRECTION dir) // FUNCTION: SHH 0x10e55cb0 // FUNCTION: SHH360 0x82b46b80
{
	if (m_pItemQueuedForFP)
		return;
	switch (dir)
	{
	case UP:
		m_input = INPUT_RSTICK_UP;
		break;
	case DOWN:
		m_input = INPUT_RSTICK_DN;
		break;
	case LEFT:
		m_input = INPUT_RSTICK_LT;
		break;
	case RIGHT:
		m_input = INPUT_RSTICK_RT;
		break;
	}
}

void IInvestigation::PlayerInput_LDPadInputFromDirection(E_DIRECTION dir) // FUNCTION: SHH 0x10e55d40 // FUNCTION: SHH360 0x82b46bf0
{
	if (m_pItemQueuedForFP)
		return;
	switch (dir)
	{
	case UP:
		m_input = INPUT_LDPAD_UP;
		break;
	case DOWN:
		m_input = INPUT_LDPAD_DN;
		break;
	case LEFT:
		m_input = INPUT_LDPAD_LT;
		break;
	case RIGHT:
		m_input = INPUT_LDPAD_RT;
		break;
	}
}

void IInvestigation::PlayerInput_RStick(E_DIRECTION dir) // FUNCTION: SHH 0x10e55f20 // FUNCTION: SHH360 0x82b46c60
{
	if (m_pItemQueuedForFP)
		return;
#ifdef _XBOX
	if (m_fSelectionLockoutTimer != 0.0f || dir == NONE)
#else
	if (m_fSelectionLockoutTimer > 0.0 || dir == NONE)
#endif
		return;
	PlayerInput_SetRStickInputFromDirection(dir);
}

void IInvestigation::WakeAllFocusPoints() // FUNCTION: SHH 0x10e57fd0 // FUNCTION: SHH360 0x82b49298
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		pFP->WakeUp();
	}
}

void IInvestigation::SleepAllFocusPoints() // FUNCTION: SHH 0x10e58040 // FUNCTION: SHH360 0x82b49358
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		pFP->Sleep();
	}
}

void IInvestigation::DisableAllFocusPoints() // FUNCTION: SHH 0x10e580b0 // FUNCTION: SHH360 0x82b49418
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		pFP->Deactivate();
	}
}

IInvestigationFocusPoint::TIPActionEnum IInvestigation::GetActiveFocusPointAction() // FUNCTION: SHH 0x10e58120 // FUNCTION: SHH360 0x82b46d68
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		return pFocusPoint->GetAction();
	return IInvestigationFocusPoint::TYPE_NONE;
}

bool IInvestigation::IsGrabDone() // FUNCTION: SHH 0x10e581f0 // FUNCTION: SHH360 0x82b46dd8
{
	bool bGrabDone = false; // The original writes this initial value before assigning the result.
	bGrabDone = m_eState == INVESTIGATION_STATE_INVITE_TO_ACTION_POINT &&
		(m_highlightedAction == IInvestigationFocusPoint::TYPE_INSPECT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PLACE ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_WIRE_SWAP ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_BLOCK_SLIDER);
	return bGrabDone;
}

bool IInvestigation::IsSwipeInitiated() // FUNCTION: SHH 0x10e58270 // FUNCTION: SHH360 0x82b46e28
{
	return m_eState == INVESTIGATION_STATE_PERFORM_ACTION &&
		(m_highlightedAction == IInvestigationFocusPoint::TYPE_TAKE ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_MOVE);
}
void IInvestigation::SendSurpriseTriggers() // FUNCTION: SHH 0x10e582c0 // FUNCTION: SHH360 0x82b494d0
{
	for (int i = 0; i < m_dSurpriseTriggerList.Length(); ++i)
	{
		if (m_dSurpriseTriggerList.At(i).GetPtr() == this)
			Trigger();
		else
			SendTrigger(m_dSurpriseTriggerList.At(i).GetPtr(), false);
	}
}
void IInvestigation::SendExitTriggers() // FUNCTION: SHH 0x10e58370 // FUNCTION: SHH360 0x82b49618
{
	for (int i = 0; i < m_dExitTriggerList.Length(); ++i)
	{
		if (m_dExitTriggerList.At(i).GetPtr() == this)
			Trigger();
		else
			SendTrigger(m_dExitTriggerList.At(i).GetPtr(), false);
	}
}
void IInvestigation::HideInactiveInvitations() // FUNCTION: SHH 0x10e58420 // FUNCTION: SHH360 0x82b46e60
{
}
void IInvestigation::HideAllInvitations() // FUNCTION: SHH 0x10e58430 // FUNCTION: SHH360 0x82b46e68
{
}
void IInvestigation::RemoveInvitation() // FUNCTION: SHH 0x10e58500 // FUNCTION: SHH360 0x82b46ed8
{
	m_InvitationMgr.Pop();
}
void IInvestigation::RestoreCamera() // FUNCTION: SHH 0x10e58520 // FUNCTION: SHH360 0x82b46ee0
{
	TGO::GetCameraManager()->UnTriggerDefaultCamera("Investigation");
}
void IInvestigation::StartFirstPersonCamera() // FUNCTION: SHH 0x10e58540 // FUNCTION: SHH360 0x82b46f18
{
	// The original looks up the camera before triggering it by name.
	ICameraControl* pCamera = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
	TGO::GetCameraManager()->TriggerDefaultCamera("Investigation", false, true);
}
unsigned int IInvestigation::NumActiveFocusPoints() // FUNCTION: SHH 0x10e58760 // FUNCTION: SHH360 0x82b49760
{
	unsigned int nCount = 0;
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		if (pFP->IsActive())
			++nCount;
	}
	return nCount;
}
bool IInvestigation::PerformAction() // FUNCTION: SHH 0x10e58a00 // FUNCTION: SHH360 0x82b47018
{
	if (GetActiveFocusPoint() && !GetActiveFocusPoint()->IsPerformingAction())
	{
		GetActiveFocusPoint()->PerformAction();
		return true;
	}
	return false;
}
void IInvestigation::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e53970 // FUNCTION: SHH360 0x82b4f2f8
{
#ifdef _XBOX
	TScopeTimer st_IInvestigation_Tick(__FILE__, __LINE__, "IInvestigation_Tick");

	if (CurrentlyActive() && !InvitingOrOff() && TGO::Cine_IsCutsceneRunning())
	{

		DisableAllFocusPoints();

		Character_EndTween();
#else
	TScopeTimer st_IInvestigation_Tick(__FILE__, __LINE__, "IInvestigation_Tick");
	if (CurrentlyActive() && !InvitingOrOff() && TGO::Cine_IsCutsceneRunning())
	{
		DisableAllFocusPoints();
		Character_EndTween();
#endif
		RemoveInvitation();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		StopFlashlight();
		RestoreCamera();
		SendExitTriggers();
		Character_StartHeadTracking();
		Ghost();
		m_eState = INVESTIGATION_STATE_EXIT;
	}
#ifndef _XBOX
	else if (CurrentlyActive() && TGO::GetPlayer()->IsDeathInitiated())
	{
		DisableAllFocusPoints();
		Character_EndTween();
		m_InvitationMgr.RemoveAll();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		StopFlashlight();
		RestoreCamera();
		Character_StartHeadTracking();
		Ghost();
		m_eState = INVESTIGATION_STATE_EXIT;
	}
#endif
	if (m_fSelectionLockoutTimer > 0.0f)
		m_fSelectionLockoutTimer -= params.elapsed;
	else
		m_fSelectionLockoutTimer = 0.0f;

	ITrigger::Tick(params);
	CheckForCharacterNotTouchingBound();
	if (!m_bAllowStand && !m_bAllowCrouch)
		m_bAllowStand = true;

	if (GetActiveInvestigation() == this && m_eState != INVESTIGATION_STATE_OFF)
		ProcessState(params.elapsed);

	if (GetActiveFocusPoint())
		GetActiveFocusPoint()->HighlightFocusPoint();
}

void IInvestigation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e53c60
{
	if (*m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT))
	{
		TInstRenderDataMesh* pMesh = new TInstRenderDataMesh(m_RiggingMeshSpec.m_file.GetPath(), m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT), false, 0);
		if (!m_RiggingMeshSpec.m_baseMeshName.IsEmpty())
			pMesh->subName = m_RiggingMeshSpec.m_baseMeshName;
		dList.Add(pMesh);
	}

	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dPointsOfFocus[i].GetPtr(), g_colorBlue, true, 1.0f, false));
	}

	for (unsigned int i = 0; i < (unsigned int)m_dSurpriseTriggerList.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dSurpriseTriggerList[i], g_colorRed, true, 1.0f, false));
	}

	for (unsigned int i = 0; i < (unsigned int)m_dExitTriggerList.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dExitTriggerList[i], TRGB(0.8f, 0.8f, 0.0f), true, 1.0f, false));
	}

	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	dList.Add(new TInstRenderDataLink(this, m_PuzzleController, g_colorBlack, true, 1.0f, false));

	for (int i = 0; i < m_dSequences.Length(); ++i)
	{
		m_dSequences[i].m_controller.Update();
	}

	Parent::SlayEd_QueryDrawInfo(dList);

	if (m_PuzzleController.GetPtr())
	{
		m_PuzzleController.GetPtr()->SetInvestigationObject(this);
		m_PuzzleController.GetPtr()->SetFocusPoints(m_dPointsOfFocus);
	}
}

bool IInvestigation::CheckForExternalActions() // FUNCTION: SHH 0x10e58a60 // FUNCTION: SHH360 0x82b47080
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		return GetActiveFocusPoint()->CheckForExternalActions();
	return false;
}

bool IInvestigation::CheckForInterruption() // FUNCTION: SHH 0x10e58aa0 // FUNCTION: SHH360 0x82b47098
{
	// Original quirk: assignment instead of comparison.
	if (m_input = INPUT_INTERRUPT)
		return true;
	return false;
}

int IInvestigation::GetSequenceTweenTicks(int index) // FUNCTION: SHH 0x10e58c50 // FUNCTION: SHH360 0x82b49c08
{
	// Original quirk: unused local pChar kept under /Od.
	ICharacter* pChar = (ICharacter*)TGO::GetPlayer();
	if (m_dSequences.Length() == 0 || index >= m_dSequences.Length())
		return 0;
	return (int)m_dSequences[index].m_TweenValue;
}

void IInvestigation::SetSequenceTweenTicks(int index, int tween) // FUNCTION: SHH 0x10e58cb0 // FUNCTION: SHH360 0x82b49c80
{
	// Original quirk: unused local pChar kept under /Od.
	ICharacter* pChar = (ICharacter*)TGO::GetPlayer();
	if (m_dSequences.Length() == 0)
		return;
	m_dSequences.At(index).m_TweenValue = (float)tween;
}

void IInvestigation::SetPerformAction(bool bPerformAction) // FUNCTION: SHH 0x10e58d10 // FUNCTION: SHH360 0x82b49ce0
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		m_dPointsOfFocus.At(i).GetPtr()->SetPerformAction(bPerformAction);
	}
}

void IInvestigation::SetActionDelay(float actionDelay) // FUNCTION: SHH 0x10e593a0 // FUNCTION: SHH360 0x82b470b0
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		GetActiveFocusPoint()->SetActionDelay(actionDelay);
}

void IInvestigation::SetExitDelay(float exitDelay) // FUNCTION: SHH 0x10e593e0 // FUNCTION: SHH360 0x82b470c8
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		GetActiveFocusPoint()->SetExitDelay(exitDelay);
}

// FUNCTION: SHH 0x10e5bb90 ?GetTypeInfo@IInvestigation@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b4b950
// FUNCTION: SHH 0x10e5bbc0 ?IsTypeOf@IInvestigation@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b4b988
// FUNCTION: SHH 0x10e5bc60 ?GetParentTypeInfo@IInvestigation@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b4ba18
// FUNCTION: SHH 0x10e5bc90 ?GetTypeName@IInvestigation@@UAEPBDXZ // FUNCTION: SHH360 0x82b4b938
// FUNCTION: SHH 0x10e5bcb0 ?IsEditorType@IInvestigation@@UBE_NXZ // FUNCTION: SHH360 0x82b4b948
// FUNCTION: SHH 0x10e5bcf0 ??_GIInvestigation@@UAEPAXI@Z // FUNCTION: SHH360 0x82b4cc78
// FUNCTION: SHH 0x10e5f170 ?CreateInstance@?$TScriptDefTemplate@UIInvestigation@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b471b8
// FUNCTION: SHH 0x10e5f2f0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigation@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b47f18
// FUNCTION: SHH 0x10e5f320 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigation@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b4c390
// FUNCTION: SHH 0x10e5f4c0 ??_G?$TScriptDefTemplate@UIInvestigation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b47290

// FUNCTION: SHH 0x10e5c0b0 ?Remove@?$TSList@PAUIInvestigation@@@@QAE?AUiterator@1@ABQAUIInvestigation@@@Z // FUNCTION: SHH360 0x82b49fa0
template TSList<IInvestigation*>::iterator TSList<IInvestigation*>::Remove(IInvestigation* const&);
// FUNCTION: SHH 0x10e5c130 ?PushBack@?$TSList@PAUIInvestigation@@@@QAEXABQAUIInvestigation@@@Z // FUNCTION: SHH360 0x82b47430
template void TSList<IInvestigation*>::PushBack(IInvestigation* const&);
// FUNCTION: SHH 0x10e5cca0 ?Remove@?$TSList@PAUIInvestigation@@@@QAE?AUiterator@1@U21@@Z // FUNCTION: SHH360 0x82b48148
template TSList<IInvestigation*>::iterator TSList<IInvestigation*>::Remove(TSList<IInvestigation*>::iterator);
// FUNCTION: SHH 0x10e5f510 ?Clear@?$TSList@PAUIInvestigation@@@@QAEXXZ // FUNCTION: SHH360 0x82b47690
template void TSList<IInvestigation*>::Clear();
// FUNCTION: SHH 0x10e5c460 ??$Prop_AddInstPtrList@UIInvestigationFocusPoint@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@FG@Z // FUNCTION: SHH360 0x82b4c540
// FUNCTION: SHH 0x10e5c520 ??$Prop_AddInstPtr@UIInvestigationPuzzleController@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInvestigationPuzzleController@@@@G@Z // FUNCTION: SHH360 0x82b4c5f0
// FUNCTION: SHH 0x10e5cf00 ??$Prop_AddGrpList__@UTInvestigationAnimationEvent@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInvestigationAnimationEvent@@@@FG0H@Z // FUNCTION: SHH360 0x82b4ef00
// FUNCTION: SHH 0x10e5e000 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b4b498
// FUNCTION: SHH 0x10e5f030 ??$Move@PAUTInvestigationAnimationEvent@@PAU1@@opt@@YAXPAUTInvestigationAnimationEvent@@00@Z // FUNCTION: SHH360 0x82b4ad08
// FUNCTION: SHH 0x10e5f0c0 ??$placement_new@UTInvestigationAnimationEvent@@U1@@@YAPAUTInvestigationAnimationEvent@@PAXABU0@@Z // FUNCTION: SHH360 0x82b484f0

// FUNCTION: SHH 0x10e5d480 ??1TInvestigationAnimationEvent@@QAE@XZ // FUNCTION: SHH360 0x82b481e8

void IInvestigation::UnGhost() // FUNCTION: SHH 0x10e54920 // FUNCTION: SHH360 0x82b49138
{
	if (Ghosted())
		IObject::UnGhost();

	if (!(managerFlags & MANAGERFLAG_UNK8))
	{
		ActivateTick();

		IObject* pPlayer = TGO::GetPlayer();
		bool bInBound = false;

		for (int i = 0; i < pPlayer->m_dTouching.Length(); i++)
		{
			TOverlapData& overlap = pPlayer->m_dTouching.At(i);
			if (overlap.objectId == id)
				bInBound = true;
		}

		if (bInBound)
		{
			SetActiveInvestigation(this);
			m_eState = INVESTIGATION_STATE_INVITE;
		}
	}
}inline bool IInvestigation::Camera_IsTweenDone() { return true; }
inline bool IInvestigation::ActiveFPHasChanged() { return m_pLastFP != m_pActiveFocusPoint; }
inline void IInvestigation::AcceptNewFP() { m_pLastFP = m_pActiveFocusPoint; m_lastHighlightedAction = m_pActiveFocusPoint->GetAction(); }

void IInvestigation::ProcessState(float elapsed) // FUNCTION: SHH 0x10e54a20 // FUNCTION: SHH360 0x82b4e3f8
{
	bool bDone = false;
	if (CheckForExternalActions())
	{
		if (GetActiveFocusPoint())
		{
			GetActiveFocusPoint()->RemoveAllMessages();
			GetActiveFocusPoint()->Deactivate();
		}
		RemoveInvitation();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		m_eState = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
	}

	m_bInterrupted |= HandleInterrupt();

	while (!bDone)
	{
		if (m_pItemQueuedForFP)
		{
			if (m_eState == INVESTIGATION_STATE_INVITATION_STANDS)
			{
				m_eState = INVESTIGATION_STATE_ITEM_PLACED_EXTERNALLY;
				m_nCountDown = 5;
			}
			if (m_eState == INVESTIGATION_STATE_INVITE)
			{
				PlayerInput_Action();
			}
			else if (m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS)
			{
				IWeapon* pItem = m_pItemQueuedForFP;
				m_pItemQueuedForFP = 0;
				bool bPlaced = PlaceItem(pItem);
				m_pItemQueuedForFP = pItem;
				if (!bPlaced)
				{
					ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
					if (pPlayer)
					{
						m_pItemQueuedForFP->SetOwner(0);
						pPlayer->Inventory()->Pack(m_pItemQueuedForFP);
					}
				}
			}
		}

		switch (m_eState)
		{
		case INVESTIGATION_STATE_INVITE:
			if (CharacterStatePreventsEntry())
			{
				bDone = true;
				break;
			}
			m_bInterrupted = false;
			m_highlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			SetNewActiveFP(0);
			if (!CharWithinAcceptableAngle())
			{
				bDone = true;
				break;
			}
			if (FindActiveFocusPoint(false))
			{
				DisplayInvitation(INVITE_TO_INVESTIGATE);
				Character_SetInvestigationBound(this);
				Character_InformOfInvitation();
				m_eState = NextState();
			}
			else
			{
				m_eState = INVESTIGATION_STATE_EXIT;
			}
			break;

		case INVESTIGATION_STATE_ITEM_PLACED_EXTERNALLY:
			--m_nCountDown;
			if (m_nCountDown != 0)
				break;
			{
				ICharacter* pPlayer = (ICharacter*)TGO::GetPlayer();
				if (pPlayer->m_script)
					pPlayer->m_script->SwitchState(9, true);
				m_eState = INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION;
			}
			break;

		case INVESTIGATION_STATE_INVITATION_STANDS:
			if (!CharWithinAcceptableAngle())
			{
				RemoveInvitation();
				m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
				Character_SetInvestigationBound(0);
				Character_ClearInvestigationBound();
				m_eState = INVESTIGATION_STATE_INVITE;
				bDone = false;
			}
			else
			{
				m_eState = NextState();
				if (m_eState == INVESTIGATION_STATE_INVITATION_STANDS)
					bDone = true;
				else
					bDone = false;
			}
			break;

		case INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION:
			Character_BeginTween();
			Character_StopHeadTracking();
#ifndef _XBOX
			SetInputLockoutTimer();
#endif
			m_eState = NextState();
			break;

		case INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION:
			m_eState = NextState();
			bDone = false;
			break;

		case INVESTIGATION_STATE_INVITATION_EXIT:
			RemoveInvitation();
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			if (m_dSurpriseTriggerList.Length() != 0)
				m_eState = INVESTIGATION_STATE_SURPRISE;
			else
				m_eState = NextState();
			bDone = false;
			break;

		case INVESTIGATION_STATE_SURPRISE:
			SendSurpriseTriggers();
			m_eState = NextState();
			bDone = false;
			break;

		case INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END:
			bDone = true;
			break;

		case INVESTIGATION_STATE_BEGIN_FIRST_PERSON:
			StartFirstPersonCamera();
			StartFlashlight();
			WakeAllFocusPoints();
			m_eState = NextState();
			bDone = true;
			break;

		case INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON:
			bDone = true;
			{
				ICameraControl* pInvCam = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
				TCameraControlComponentBase* pCamCom = pInvCam->FindComponent(0x24); // R36: unused local kept by /Od
				m_eState = NextState();
				if (m_PuzzleController.GetPtr())
					m_PuzzleController.GetPtr()->Start();
			}
			break;

		case INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS:
			bDone = true;
			if (Camera_IsTweenDone())
			{
				if (FindActiveFocusPoint(!m_bFixedCameraView))
				{
					if (m_input != INPUT_NONE && m_input != INPUT_ACTION)
					{
						m_eState = NextState();
					}
					else if (m_highlightedAction != IInvestigationFocusPoint::TYPE_NONE)
					{
						m_eState = INVESTIGATION_STATE_INVITE_TO_ACTION_POINT;
						bDone = false;
					}
				}
				else
				{
					m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
				}
			}
			break;

		case INVESTIGATION_STATE_INVITE_TO_ACTION_POINT:
			if (ActiveFPHasChanged())
			{
				if (m_pLastFP)
				{
					m_pLastFP->RemoveAllMessages();
					RemoveInvitation();
				}
				AcceptNewFP();
				bDone = false;
			}
			bDone = false;
			DisplayInvitation(INVITE_TO_ACTION);
			m_eState = NextState();
			break;

		case INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS:
			bDone = true;
			if (m_PuzzleController.GetPtr())
				m_PuzzleController.GetPtr()->Tick();
			if (FindActiveFocusPoint(!m_bFixedCameraView))
			{
				if (m_highlightedAction == IInvestigationFocusPoint::TYPE_NONE)
				{
					RemoveInvitation();
					m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
					m_eState = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
				}
				else
				{
					if (m_lastHighlightedAction != m_highlightedAction || m_pLastFP != m_pActiveFocusPoint)
					{
						if (m_pLastFP)
							RemoveInvitation();
						AcceptNewFP();
						bDone = false;
						m_eState = INVESTIGATION_STATE_INVITE_TO_ACTION_POINT;
						break;
					}
					m_eState = NextState();
#ifndef _XBOX
					if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) ||
						static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) &&
						m_highlightedAction != IInvestigationFocusPoint::TYPE_PUZZLE_BLOCK_SLIDER)
					{
						_UI::IUIManager::Instance()->EnableCursor();
					}
#endif
					if (m_eState == INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION)
						bDone = false;
				}
			}
			else
			{
				m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			}
			break;

		case INVESTIGATION_STATE_PERFORM_ACTION:
			RemoveInvitation();
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			if (PerformAction())
				m_eState = NextState();
			else
				m_eState = INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS;
			break;

		case INVESTIGATION_STATE_WAIT_FOR_ACTION:
			bDone = true;
			if (!m_pActiveFocusPoint->IsPreformingAction())
			{
				HideInactiveInvitations();
				m_eState = NextState();
			}
			break;

		case INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION:
			if (m_PuzzleController.GetPtr())
				m_PuzzleController.GetPtr()->ActionStart();
			m_eState = NextState();
			break;

		case INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION:
			bDone = true;
			if (m_PuzzleController.GetPtr())
			{
				if (!m_PuzzleController.GetPtr()->ActionTick(elapsed))
					m_eState = NextState();
			}
			else
			{
				m_eState = NextState();
			}
			break;

		case INVESTIGATION_STATE_END_FIRST_PERSON:
#ifdef _XBOX
			Log(TString("IInvestigation::INVESTIGATION_STATE_END_FIRST_PERSON"));
#endif
			Character_EndTween();
			RemoveInvitation();
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			StopFlashlight();
			RestoreCamera();
			SendExitTriggers();
			Character_StartHeadTracking();
			if (FindActiveFocusPoint(false))
				m_eState = NextState();
			else
				m_eState = INVESTIGATION_STATE_EXIT;
			break;

		case INVESTIGATION_STATE_EXIT:
#ifdef _XBOX
			Log(TString("IInvestigation::INVESTIGATION_STATE_EXIT"));
#endif
			bDone = true;
			Character_EndTween();
			HasBeenUnTriggered();
			SleepAllFocusPoints();
			if (Ghosted())
				DeactivateTick();
			break;

		default:
			bDone = true;
			break;
		}

		if (m_pItemQueuedForFP)
			bDone = true;
	}

	m_input = INPUT_NONE;
}

















































bool IInvestigation::CharWithinAcceptableAngle() // FUNCTION: SHH 0x10e55440 // FUNCTION: SHH360 0x82b46720
{
	IObject* pPlayer = TGO::GetPlayer();

	float angle = MACos(pPlayer->Mtx_GetWorld().rz ^ Mtx_GetWorld().rz) * static_cast<float>(180.0 / 3.14159265358979323846);
	if (angle < m_nAcceptanceAngle)
		return true;

	return false;
}

void IInvestigation::Character_InformOfInvitation() // FUNCTION: SHH 0x10e554b0 // FUNCTION: SHH360 0x82b467e0
{
	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());
	pChar->ExecuteScript(m_idsScriptFn_Start, 0.0f, 0);
}

void IInvestigation::Character_SetInvestigationBound(IInvestigation* ptr) // FUNCTION: SHH 0x10e554e0 // FUNCTION: SHH360 0x82b46818
{
	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());
	pAlex->SetInvestigationBound(ptr);
}

void IInvestigation::Character_ClearInvestigationBound() // FUNCTION: SHH 0x10e55510 // FUNCTION: SHH360 0x82b46848
{
	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());
	if (pAlex->GetInvestigationBound() == this)
		pAlex->SetInvestigationBound(0);
}








void IInvestigation::Character_StopHeadTracking() // FUNCTION: SHH 0x10e55550 // FUNCTION: SHH360 0x82b46888
{
	IAlex* pChar = static_cast<IAlex*>(TGO::GetPlayer());

	pChar->m_headtrackmgr.GetController_BlockAllTargeting().Block();

	pChar->ExecuteScript(TIDString("Investigation_SaveHeldItem"), 0.0f, 0);
}








void IInvestigation::Character_StartHeadTracking() // FUNCTION: SHH 0x10e555d0 // FUNCTION: SHH360 0x82b468f8
{
	IAlex* pChar = static_cast<IAlex*>(TGO::GetPlayer());

	pChar->m_headtrackmgr.GetController_BlockAllTargeting().Unblock();
	pChar->ExecuteScript(TIDString("Investigation_RestoreOriginalHeldItem"), 0.0f, 0);


}





void IInvestigation::Character_BeginTween() // FUNCTION: SHH 0x10e55650 // FUNCTION: SHH360 0x82b47c60
{
	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	m_SavePlayerMtx = pChar->Mtx_GetWorld();
	TMatrix4 DstMtx(Mtx_GetWorld());

	pChar->SetRigidBodiesKeyframed(true);

	pChar->Teleport(DstMtx, true, false, false, true, false, false);


	m_bPlayerPositioned = true;
}





void IInvestigation::Character_EndTween() // FUNCTION: SHH 0x10e556e0 // FUNCTION: SHH360 0x82b46968
{
	if (!m_bPlayerPositioned)


		return;

	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	pChar->SetRigidBodiesKeyframed(false);
	pChar->Teleport(m_SavePlayerMtx, true, false, true, true, false, false);

	pChar->m_bStrickToGround = true;

	m_bPlayerPositioned = false;
}

bool IInvestigation::UseItemOnAllFP(IWeapon* pItem) // FUNCTION: SHH 0x10e523e0 // FUNCTION: SHH360 0x82b48598
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		if (m_dPointsOfFocus[i]->GetAction() == IInvestigationFocusPoint::TYPE_PLACE)
		{
			TString mapName;
			TGO::Map_QueryName(mapName);
			int nLevel = 0;
			if (StrICmp(*mapName, "M13_Church") == 0)
				nLevel = 13;
			else if (StrICmp(*mapName, "M04_SGTown2") == 0)
				nLevel = 4;

			IInvestigationFocusState_Place* pPlaceState = static_cast<IInvestigationFocusState_Place*>(m_dPointsOfFocus.At(i)->GetState());
			switch (nLevel)
			{
			case 4:
				if (pPlaceState->ExpectedItem(pItem))
				{
					return pPlaceState->PlaceItemImmediate(pItem);
				}
				break;
			default:
				if (!pPlaceState->HasObjectAttached())
				{
					return pPlaceState->PlaceItemImmediate(pItem);
				}
				break;
			}
		}
	}
	return false;
}

bool IInvestigation::FindActiveFocusPoint(bool bSelectClosestToCamera) // FUNCTION: SHH 0x10e55810 // FUNCTION: SHH360 0x82b4ccc8
{
	if (m_FocusPointSelectionMode != FP_SELECTION_MODE_LOOK)
	{
		IInvestigationFocusPoint* pNewFP = 0;
		if (HasActiveFocusPoint())
		{
			if (!UpdateActiveFPAction())
				return true;
		}
		else
		{
			TArray<IInvestigationFocusPoint*> active;
			GetActiveFocusPoints(active);
			if (active.Length() != 0)
			{
				if (bSelectClosestToCamera)
					pNewFP = GetNearestToCameraAim(active);
				else
#ifdef _XBOX
					pNewFP = active[0];
#else
					pNewFP = active.At(0);
#endif
			}
			SetNewActiveFP(pNewFP);
		}
		UpdateActiveFPAction();
		return m_pActiveFocusPoint != 0;
	}

	TArray<IInvestigationFocusPoint*> active;
	IInvestigationFocusPoint* pNewFP = 0;
	if (GetActiveFocusPoints(active) > 0)
	{
		if (!InvitingOrOff())
		{
			if (bSelectClosestToCamera)
				pNewFP = GetNearestToCameraAim(active);
			else
#ifdef _XBOX
				pNewFP = active[0];
#else
				pNewFP = active.At(0);
#endif
		}
		SetNewActiveFP(pNewFP);
		UpdateActiveFPAction();
		return true;
	}
	SetNewActiveFP(pNewFP);
	return false;
}

IInvestigation::TInvestigationStateEnum IInvestigation::NextState() // FUNCTION: SHH 0x10e53470 // FUNCTION: SHH360 0x82b48eb8
{
	TInvestigationStateEnum eNext = m_eState;
	switch (m_eState)
	{
	case INVESTIGATION_STATE_OFF:
		eNext = INVESTIGATION_STATE_INVITE;
		break;
	case INVESTIGATION_STATE_INVITE:
		eNext = INVESTIGATION_STATE_INVITATION_STANDS;
		break;
	case INVESTIGATION_STATE_INVITATION_STANDS:
		if (m_input == INPUT_ACTION)
			eNext = INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION;
		break;
	case INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION:
		if (m_input == INPUT_INTERRUPT)
			eNext = INVESTIGATION_STATE_INVITATION_STANDS;
		else
			eNext = INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION;
		break;
	case INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION:
		eNext = INVESTIGATION_STATE_INVITATION_EXIT;
		break;
	case INVESTIGATION_STATE_INVITATION_EXIT:
		eNext = INVESTIGATION_STATE_BEGIN_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_SURPRISE:
		eNext = INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END:
		eNext = INVESTIGATION_STATE_BEGIN_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_BEGIN_FIRST_PERSON:
		eNext = INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON:
		eNext = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
		break;
	case INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS:
		if (m_PuzzleController && m_PuzzleController->IsThisInputConsumed(m_input))
		{
			if (m_PuzzleController && m_PuzzleController->DoesThisInputCauseAction(m_input))
				eNext = INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION;
		}
		else if (m_input == INPUT_BACK)
			eNext = INVESTIGATION_STATE_END_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_INVITE_TO_ACTION_POINT:
		eNext = INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS;
		break;
	case INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS:
		if (m_pItemQueuedForFP)
		{
			eNext = INVESTIGATION_STATE_PERFORM_ACTION;
			m_pItemQueuedForFP = 0;
			break;
		}
		if (m_input == INPUT_NONE)
			break;
		if (m_PuzzleController && !m_PuzzleController->IsSolved() && m_PuzzleController->IsThisInputConsumed(m_input))
		{
			if (m_PuzzleController->DoesThisInputCauseAction(m_input))
				eNext = INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION;
		}
		else if (GetActiveFocusPoint() && GetActiveFocusPoint()->IsThisInputConsumed(m_input))
		{
			if (GetActiveFocusPoint()->DoesThisInputActivateThisFocusPoint())
				eNext = INVESTIGATION_STATE_PERFORM_ACTION;
		}
		else if (m_input == INPUT_ACTION)
			eNext = INVESTIGATION_STATE_PERFORM_ACTION;
		else if (m_input == INPUT_BACK)
			eNext = INVESTIGATION_STATE_END_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_FP_CONSUME_ACTION:
		eNext = INVESTIGATION_STATE_WAIT_FOR_ACTION;
		break;
	case INVESTIGATION_STATE_PERFORM_ACTION:
		eNext = INVESTIGATION_STATE_WAIT_FOR_ACTION;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_ACTION:
		eNext = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
		break;
	case INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION:
		eNext = INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION:
		eNext = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
		break;
	case INVESTIGATION_STATE_END_FIRST_PERSON:
		eNext = INVESTIGATION_STATE_INVITE;
		break;
	}
	return eNext;
}

#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.h"

bool IInvestigation::Init() // FUNCTION: SHH 0x10e52990 // FUNCTION: SHH360 0x82b48958
{
	Mem_PushCategory("IInvestigation", MEMORYGROUP_LEVEL_DESIGN);
	if (TGO::RunningEditor() && StrLen(m_RiggingMeshSpec.m_file.GetFilePath(KEEP_EXT)))
	{
		m_pRigMesh = new TGMMesh();
		if (!m_pRigMesh->Load(m_RiggingMeshSpec))
		{
			Warning(WARNING_LevelDesign, TString("IInvestigation could not load specified mesh '%s'", m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT)));
			delete m_pRigMesh;
			m_pRigMesh = 0;
		}
	}
	TMatrix4 saveMatrix(Mtx_GetWorld());
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
		m_dPointsOfFocus.At(i)->SetInvestigationObject(this);
	if (ITriggerBound::Init())
	{
		Mtx_SetWorld(saveMatrix, true);
		Mem_PopCategory("IInvestigation");
		BoundDescriptor PreventDynamicsInterferenceBound;
		PreventDynamicsInterferenceBound.m_matrix.Set(Mtx_GetWorld());
		PreventDynamicsInterferenceBound.m_physclass = PHYSICS_CLASS_DYNAMICS_ONLY;
		PreventDynamicsInterferenceBound.m_boundType = 1;
		PreventDynamicsInterferenceBound.m_boundShape = 2;
		PreventDynamicsInterferenceBound.m_length = 54.0f;
		PreventDynamicsInterferenceBound.CreateBounds(this);
		return true;
	}
	Mem_PopCategory("IInvestigation");
	return false;
}

bool IInvestigation::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e59650
{
	bool bInBounds = false;
	if (m_PuzzleController)
	{
		if (m_PuzzleController->IsCursorInBounds(pFocusPoint))
			bInBounds = true;
	}
	else
	{
		TGMMesh* pMesh = 0;
		if (pFocusPoint->GetState()->HasObjectAttached())
			pMesh = pFocusPoint->GetState()->m_pObject->Mesh();
		else if (pFocusPoint->GetState()->m_dAdditionalHighlightObjects.Length() > 0)
			pMesh = pFocusPoint->GetState()->m_dAdditionalHighlightObjects[0]->Mesh();

		if (pMesh)
		{
			TBoundBox bounds;
			pMesh->GetLocalBounds(0, bounds);
			bounds.m_vMin = pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMin);
			bounds.m_vMax = pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMax);
			TVector2 min;
			TVector2 max;
			IInvestigationPuzzleController::ConvertToScreenBounds(bounds, min, max);
			float x, y;
			static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPosScreenSpace(x, y);
			if (x >= min.x && x < max.x && y >= min.y && y < max.y)
				bInBounds = true;
		}
	}
	return bInBounds;
}

#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"

static const unsigned char COMMAND_MOUSE_LEFT_CLICK = 79;
static const unsigned char COMMAND_MOUSE_RIGHT_CLICK = 80;

static void ExtractDirection(unsigned int input, E_DIRECTION& dir, int shift);

void IInvestigation::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10e58d90 // FUNCTION: SHH360 0x82b4ed50
{
	switch (MessageId)
	{
	case SCRIPT_MESSAGE_INVESTIGATION_EVENT_INPUT:
#ifndef _XBOX
		if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(IStandard->base.pIF->pDynamicParams->inputstream, COMMAND_MOUSE_LEFT_CLICK, false, 0);
			if (m_pActiveFocusPoint && m_pActiveFocusPoint->GetID() == 0x350e && state.m_Info.m_FirstOn)
			{
				if (static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsInBounds(TRectangle(839.0f, 366.0f, 46.0f, 75.0f)))
					PlayerInput_Action();
			}
			if (state.m_Info.m_FirstOn && (IsCursorInBounds(m_pActiveFocusPoint) || m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_WIRE_SWAP || m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT))
				PlayerInput_Action();
			else if (TGO::GetButton(COMMAND_MOUSE_RIGHT_CLICK, 0xff, false))
				PlayerInput_Action2();
			else if (TGO::GetButton(0x31, 0xff, false))
				PlayerInput_Back();

			if (!state.m_Info.m_on && m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS)
				SelectNewFocusBasedOnCursor();

			if (state.m_Info.m_on && !state.m_Info.m_FirstOn && m_highlightedAction != IInvestigationFocusPoint::TYPE_TAKE && m_highlightedAction != IInvestigationFocusPoint::TYPE_PLACE)
			{
				float dragX, dragY;
				static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorDrag(dragX, dragY);
				E_DIRECTION dir = NONE;
				if (dragX > 0.008f)
				{
					dir = RIGHT;
					dragX -= 0.008f;
				}
				else if (dragX < -0.008f)
				{
					dir = LEFT;
					dragX += 0.008f;
				}
				else if (dragY > 0.008f * (9.0f / 16.0f))
				{
					dir = DOWN;
					dragY -= 0.008f * (9.0f / 16.0f);
				}
				else if (dragY < -(0.008f * (9.0f / 16.0f)))
				{
					dir = UP;
					dragY += 0.008f * (9.0f / 16.0f);
				}
				if (dir != NONE)
				{
					PlayerInput_LStick(dir);
					static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->SetCursorDrag(dragX, dragY);
				}
			}
		}
		else
#endif
		{
			TDualUlongMessage* pMsg = static_cast<TDualUlongMessage*>(pScriptMessage);
			if (pMsg)
			{
				E_DIRECTION LStickDir = NONE;
				E_DIRECTION RStickDir = NONE;
				E_DIRECTION DPadDir = NONE;
				unsigned int LStickAndDPad = (pMsg->m_Value1 & 0xf0) | (pMsg->m_Value2 & 0xf0);
				unsigned int RStickInput = (pMsg->m_Value1 & 0xf) << 4;
				E_DIRECTION LStickAndDPadDir = NONE;
				ExtractDirection(pMsg->m_Value1, LStickDir, 4);
				ExtractDirection(pMsg->m_Value1, RStickDir, 0);
				ExtractDirection(pMsg->m_Value2, DPadDir, 4);
				ExtractDirection(LStickAndDPad, LStickAndDPadDir, 4);
				switch (m_FocusPointSelectionMode)
				{
				case FP_SELECTION_MODE_LOOK:
					if (LStickAndDPadDir != NONE)
						PlayerInput_LStick(LStickAndDPadDir);
					break;
				case FP_SELECTION_MODE_LEFT_STICK_GRID:
				case FP_SELECTION_MODE_LEFT_STICK_DIRECTION:
					LStickAndDPad |= RStickInput;
					ExtractDirection(LStickAndDPad, LStickAndDPadDir, 4);
					if (LStickAndDPadDir != NONE)
						PlayerInput_LStick(LStickAndDPadDir);
					break;
				case FP_SELECTION_MODE_RIGHT_STICK:
					if (RStickDir != NONE)
						PlayerInput_RStick(RStickDir);
					else if (LStickAndDPadDir != NONE)
						PlayerInput_LStick(LStickAndDPadDir);
					break;
				}
			}
		}
		break;
	case SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_LT_STICK_GRID:
		m_FocusPointSelectionMode = FP_SELECTION_MODE_LEFT_STICK_GRID;
		break;
	case SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_LT_STICK_DIR:
		m_FocusPointSelectionMode = FP_SELECTION_MODE_LEFT_STICK_DIRECTION;
		break;
	case SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_RT_STICK:
		m_FocusPointSelectionMode = FP_SELECTION_MODE_RIGHT_STICK;
		break;
	}
}

static void ExtractDirection(unsigned int input, E_DIRECTION& dir, int shift) // FUNCTION: SHH 0x10e59250 static ExtractDirection // FUNCTION: SHH360 0x82b465d8 static ExtractDirection
{
	dir = NONE;
	if (input & (1 << (shift + 3)))
		dir = UP;
	else if (input & (1 << (shift + 2)))
		dir = DOWN;
	else if (input & (1 << (shift + 1)))
		dir = LEFT;
	else if (input & (1 << shift))
		dir = RIGHT;
}










































































































































































































void IInvestigation::PlayerInput_DPad(E_DIRECTION dir) // FUNCTION: SHH 0x10e55f70 // FUNCTION: SHH360 0x82b46c90
{
	if (m_pItemQueuedForFP)
		return;

	PlayerInput_LDPadInputFromDirection(dir);


	if (GetActiveFocusPoint() && GetActiveFocusPoint()->IsPuzzle() &&
		(m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION || m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS))
		GetActiveFocusPoint()->PlayerInput(m_input);

}


void IInvestigation::SystemInput_Interrupt() // FUNCTION: SHH 0x10e56000 // FUNCTION: SHH360 0x82b491e8
{

	m_input = INPUT_INTERRUPT;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->SystemInput_Interrupt();

	if (GetActiveFocusPoint() && GetActiveFocusPoint()->IsPuzzle() && (m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION || m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS))
	{
		GetActiveFocusPoint()->SystemInput_Interrupt();
		if (GetPuzzleController())
			GetPuzzleController()->ProcessInterrupt();
	}
}





















































































































































































































































void IInvestigation::SelectNewFocus(IInvestigationFocusPoint* pObj) // FUNCTION: SHH 0x10e57ee0 // FUNCTION: SHH360 0x82b46d08
{
#ifndef _XBOX
	if (m_pActiveFocusPoint == pObj)
		return;
#endif
	if (m_pLastFP)
	{
		m_pLastFP = m_pActiveFocusPoint;
		m_lastHighlightedAction = m_pActiveFocusPoint->GetAction();
	}
	m_pActiveFocusPoint = pObj;
	if (m_pActiveFocusPoint)
		m_highlightedAction = m_pActiveFocusPoint->GetAction();
	if (!m_pLastFP)
	{
		m_pLastFP = m_pActiveFocusPoint;
		if (m_pActiveFocusPoint)
			m_lastHighlightedAction = m_pActiveFocusPoint->GetAction();
	}
	SetInputLockoutTimer();
}







































bool IInvestigation::IsGrabInitiated() // FUNCTION: SHH 0x10e58160 // FUNCTION: SHH360 0x82b46d88
{
	if (m_eState == INVESTIGATION_STATE_PERFORM_ACTION)
	{
		int i = 0; // Original quirk: the grab check leaves this index unused.
	}

	bool bGrab = false;
	bGrab = m_eState == INVESTIGATION_STATE_PERFORM_ACTION &&
		(m_highlightedAction == IInvestigationFocusPoint::TYPE_INSPECT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PLACE ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_WIRE_SWAP ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_BLOCK_SLIDER);
	return bGrab;
}







































































void IInvestigation::DisplayInvitation(IInvestigation::TInvestigationMessageEnum eMsg) // FUNCTION: SHH 0x10e58440 // FUNCTION: SHH360 0x82b46e70
{
	switch (eMsg)
	{
	case INVITE_TO_INVESTIGATE:
		m_InvitationMgr.Push(m_idsInvitationMsg, 0.0f);
		break;
	case INVITE_TO_ACTION:
		m_InvitationMgr.Push(*GetActiveFocusPoint()->GetInvitationTID(), 0.0f);
		break;
	}


}













































void IInvestigation::StartFlashlight() // FUNCTION: SHH 0x10e58580 // STUB: SHH360 0x82b47d70
{
	if (m_bFlashlightStateSaved)
		return;

	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());

	m_bPrevFlashlightState = TFlashlight::m_bOn;
	TFlashlightProperties* pLightProps = pAlex->m_LightFlashlight.GetProperties();
	m_SavedLightProps = *pLightProps;

	if (m_nLightBrightness > 0 && !m_bPrevFlashlightState)
	{
		TFlashlight::m_bOn = true;
		pAlex->m_LightFlashlight.SnapInterpToTarget();
	}
	else if (m_nLightBrightness == 0 && m_bPrevFlashlightState)
	{
		TFlashlight::m_bOn = false;
	}

	if (m_nLightBrightness > 0 && m_nLightBrightness <= 100)
	{
		pLightProps->m_rgbColor *= static_cast<float>(m_nLightBrightness) * 0.01;
		pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}
	m_bFlashlightStateSaved = true;
}



void IInvestigation::StopFlashlight() // FUNCTION: SHH 0x10e58690 // FUNCTION: SHH360 0x82b46f68
{
	if (!m_bFlashlightStateSaved)
		return;

	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());

	if (m_nLightBrightness > 0 && m_nLightBrightness <= 100)
	{
		TFlashlightProperties* pProps = pAlex->m_LightFlashlight.GetProperties();
		*pProps = m_SavedLightProps;
		pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}

	if (m_nLightBrightness > 0 && !m_bPrevFlashlightState)
		TFlashlight::m_bOn = false;
	else if (m_bPrevFlashlightState)
	{
		TFlashlight::m_bOn = true;
		pAlex->m_LightFlashlight.SnapInterpToTarget();
	}
	m_bFlashlightStateSaved = false;
}


















unsigned int IInvestigation::GetActiveFocusPoints(TArray<IInvestigationFocusPoint *>& active) // FUNCTION: SHH 0x10e587e0 // FUNCTION: SHH360 0x82b4c2a0
{
	unsigned int nActive = 0;

	for (int i = 0; i < m_dPointsOfFocus.Length(); i++)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus[i];
		if (pFP->IsActive())
		{
			unsigned int nPrev = active.Length();
			active.Add(pFP);
			if (nPrev != active.Length())
				nActive++;
		}
	}

	return nActive;
}




































































void IInvestigation::CheckForCharacterNotTouchingBound() // FUNCTION: SHH 0x10e58ad0 // FUNCTION: SHH360 0x82b49a78
{
	IObject* pPlayer = TGO::GetPlayer();
	bool bFound = false;

	for (int i = 0; i < pPlayer->m_dTouching.Length(); i++)
	{
		TOverlapData& overlap = pPlayer->m_dTouching.At(i);
		if (overlap.objectId == id)
			bFound = true;
	}



	if (!bFound && (m_eState == INVESTIGATION_STATE_INVITATION_STANDS || m_eState == INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS) && !s_m_dActiveInvestigations.IsEmpty())
	{
		HasBeenUnTriggered();
	}

}

short IInvestigation::GetSequenceIndex(int index) // FUNCTION: SHH 0x10e58b80 // FUNCTION: SHH360 0x82b49b88
{
	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	if (m_dSequences.Length() == 0 || index >= m_dSequences.Length())
		return -1;

	return pChar->m_script->FindSequenceIndex(m_dSequences[index].m_controller.GetSequence().GetBufPtr());
}


































































































































void IInvestigation::AddFocusPoint(IInvestigationFocusPoint* pFP) // FUNCTION: SHH 0x10e592d0 // FUNCTION: SHH360 0x82b4e020
{
	m_dPointsOfFocus.Add(pFP);
	if (GetPuzzleController())
	{
		GetPuzzleController()->SetFocusPoints(m_dPointsOfFocus);
	}
}











void IInvestigation::PreCache() // FUNCTION: SHH 0x10e59420 // FUNCTION: SHH360 0x82b47e78
{


	if (StrLen(m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT)))
	{

		TFileName lockName;
		m_RiggingMeshSpec.GetResourceLockName(lockName);
		StdGetInterface()->base.pIF->pRes->PreCache(lockName, RESOURCETYPE_MODEL, 0);
	}
}

bool IInvestigation::CharacterStatePreventsEntry() // FUNCTION: SHH 0x10e594c0 // FUNCTION: SHH360 0x82b4a7f0
{
	ICharacterSilentHill* pChar = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (pChar)
	{
		if (pChar->GetSwarmAttachmentManager()->IsAnyAttachmentPointOccupied())
			return true;
#ifdef _XBOX
		TBitField<96> categories(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter);
#else
		TBitField<96> categories;
		categories.Set(_sqcat_attack); categories.Set(_sqcat_reaction);
		categories.Set(_sqcat_grab); categories.Set(_sqcat_grabreact);
		categories.Set(_sqcat_block); categories.Set(_sqcat_counter);
#endif
		if (pChar->m_script->CurSequence_IsCategories(categories, 0))
			return true;
	}
	return false;
}

void IInvestigation::GhostAllPlacedItems() // FUNCTION: SHH 0x10e59570 // FUNCTION: SHH360 0x82b49da0
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); i++)
		if (m_dPointsOfFocus.At(i)->GetState()->HasObjectAttached())
			m_dPointsOfFocus.At(i)->GetState()->GetObject()->Ghost();
}

#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"

#ifdef _XBOX
static const float DEGREES_TO_RADIANS = 0.017453292f;
#else
static const double DEGREES_TO_RADIANS = 0.017453292f;
#endif

void IInvestigation::InitInLevel() // FUNCTION: SHH 0x10e53200 // FUNCTION: SHH360 0x82b48de8
{
#ifndef _XBOX
	m_pItemQueuedForFP = 0;
	m_fSelectionLockoutTimer = 0.0f;
#endif
	m_fFocusAngleCOS = MCos(static_cast<float>(m_fFocusAngle * DEGREES_TO_RADIANS));

	if (m_pRigMesh && m_pRigMesh->m_pModel != 0)
	{
		m_pRigMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
		m_pRigMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
		float fAlpha = 0.0f;
		if (m_bShowRig)
			fAlpha = 0.5f;
	}

	DeactivateTick();
}

bool IInvestigation::HandleInterrupt() // FUNCTION: SHH 0x10e53340 // FUNCTION: SHH360 0x82b46660
{
	bool bInterrupt = false;
	if (m_input == INPUT_INTERRUPT)
		bInterrupt = true;

	if (bInterrupt)
	{
		switch (m_eState)
		{
		case INVESTIGATION_STATE_SURPRISE:
			break;
		case INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_INVITATION_EXIT:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END:
			break;
		case INVESTIGATION_STATE_BEGIN_FIRST_PERSON:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_INVITE_TO_ACTION_POINT:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_FP_CONSUME_ACTION:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_PERFORM_ACTION:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		}
	}
	return bInterrupt;
}

void IInvestigation::HasBeenTriggered() // FUNCTION: SHH 0x10e53810 // FUNCTION: SHH360 0x82b4a688
{
	SetActiveInvestigation(this);
	if (m_eState == INVESTIGATION_STATE_INVITATION_STANDS)
	{
		RemoveInvitation();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		m_eState = INVESTIGATION_STATE_OFF;
	}
	if (NumActiveFocusPoints() > 0 && m_eState == INVESTIGATION_STATE_EXIT)
		m_eState = INVESTIGATION_STATE_OFF;

	m_input = INPUT_NONE;
	TInvestigationStateEnum ePrevState = m_eState;
	m_eState = NextState();
	if (ePrevState == INVESTIGATION_STATE_WAIT_FOR_ACTION && m_eState == INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS && GetSequenceIndex(m_CurrentIndex + 1) != -1)
	{
		m_CurrentIndex++;
		m_bTransSeq = true;
	}
	ActivateTick();
}

void IInvestigation::SelectNewFocusBasedOnLocation() // FUNCTION: SHH 0x10e560f0 // FUNCTION: SHH360 0x82b4cfc8
{
	IInvestigationFocusPoint* pFP = GetActiveFocusPoint();
	IObject* pObj = pFP->GetState()->m_pObject.GetPtr();
	bool bAttach = (pFP->GetState()->m_pAttachTo.GetPtr() != 0);
	TMatrix4 objMtx;
	if (pObj && !bAttach)
	{
		objMtx = Mtx_GetWorld();
		objMtx.rl = pObj->Mtx_GetWorld().rl;
	}
	else if (bAttach)
	{
		pObj = pFP->GetState()->m_pAttachTo.GetPtr();
		TGMAttachment* pAttach = pObj->Attachment_Get(pFP->GetState()->m_idsAttachPntName, false);
		if (pAttach)
		{
			TMatrix4 tmp(pFP->Mtx_GetWorld()); // R36: unused local kept by /Od
			objMtx = pAttach->GetWorld();
		}
		else
		{
			objMtx = pFP->Mtx_GetWorld();
		}
	}
	else
	{
		objMtx = pFP->Mtx_GetWorld();
	}

	TVector vRt(objMtx.rx);
	TVector vUp(objMtx.ry);

	TVector vAxis, vDir, vAxisAbs;
	switch (m_input)
	{
	case INPUT_LSTICK_UP:
	case INPUT_LDPAD_UP:
		vAxis = vUp;
		vDir = vAxis;
		break;
	case INPUT_LSTICK_DN:
	case INPUT_LDPAD_DN:
		vAxis = vUp;
		vDir = vUp * -1.0f;
		break;
	case INPUT_LSTICK_LT:
	case INPUT_LDPAD_LT:
		vAxis = vRt;
		vDir = vRt * -1.0f;
		break;
	case INPUT_LSTICK_RT:
	case INPUT_LDPAD_RT:
		vAxis = vRt;
		vDir = vAxis;
		break;
	}

	vAxisAbs = vAxis.Abs();
	TArray<IInvestigationFocusPoint*> dActive;
	GetActiveFocusPoints(dActive);
	int numActive = dActive.Length();
	TArray<TVector> dPos;
	int activeIdx = -1;
	for (int i = 0; i < numActive; ++i)
	{
		if (dActive[i] == GetActiveFocusPoint())
			activeIdx = i;
		dPos.Add(dActive[i]->Mtx_GetPosition() * vAxisAbs);
	}
	if (activeIdx == -1)
		return;

	int bestWrapIdx = -1; // R36: unused local kept by /Od
	int bestIdx = -1;
	TVector vDirMax(10000.0f, 10000.0f, 10000.0f);
	vDirMax *= vDir;
	float fBestWrap = FLT_MAX; // R36: unused local kept by /Od
	float fBestDist = FLT_MAX;
	float fActiveDist = FLT_MAX;
	TVector vActivePos = dPos[activeIdx];
	if (activeIdx != -1)
		fActiveDist = (vDirMax - vActivePos).LengthSquared();

	for (int i = 0; i < numActive; ++i)
	{
		float fDistToMax = (vDirMax - dPos[i]).LengthSquared();
		if (activeIdx != -1 && fDistToMax < fActiveDist)
		{
			float fDistToActive = (vActivePos - dPos[i]).LengthSquared();
			if (fDistToActive < fBestDist)
			{
				fBestDist = fDistToActive;
				bestIdx = i;
			}
		}
	}
	if (bestIdx > -1)
		SelectNewFocus(dActive[bestIdx]);
}

void IInvestigation::SelectNewFocusBasedOnStick() // FUNCTION: SHH 0x10e56df0 // FUNCTION: SHH360 0x82b4d730
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	TVector vStick(pPlayer->pState->pLocals->replicatedControls.ctrlX, pPlayer->pState->pLocals->replicatedControls.ctrlZ, 0.0f);
	if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_GRID || m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_DIRECTION)
	{
		vStick.x = MathAbs(vStick.x) > MathAbs(pPlayer->pState->pLocals->replicatedControls.ctrlCameraX) ? vStick.x : pPlayer->pState->pLocals->replicatedControls.ctrlCameraX;
		vStick.y = MathAbs(vStick.y) > MathAbs(pPlayer->pState->pLocals->replicatedControls.ctrlCameraY) ? vStick.y : pPlayer->pState->pLocals->replicatedControls.ctrlCameraY;
		if (MathAbs(vStick.x) < 0.05f && MathAbs(vStick.y) < 0.05f)
		{
			switch (m_input)
			{
			case INPUT_LSTICK_RT:
				vStick.x = 1.0f;
				break;
			case INPUT_LSTICK_LT:
				vStick.x = -1.0f;
				break;
			case INPUT_LSTICK_UP:
				vStick.y = 1.0f;
				break;
			case INPUT_LSTICK_DN:
				vStick.y = -1.0f;
				break;
			}
		}
	}

	IInvestigationFocusPoint* pFP = GetActiveFocusPoint();
	IObject* pObj = pFP->GetState()->m_pObject.GetPtr();
	bool bAttach = (pFP->GetState()->m_pAttachTo.GetPtr() != 0);
	TMatrix4 objMtx;
	if (pObj && !bAttach)
	{
		objMtx = Mtx_GetWorld();
		objMtx.rl = pObj->Mtx_GetWorld().rl;
	}
	else if (bAttach)
	{
		pObj = pFP->GetState()->m_pAttachTo.GetPtr();
		TGMAttachment* pAttach = pObj->Attachment_Get(pFP->GetState()->m_idsAttachPntName, false);
		if (pAttach)
		{
			TMatrix4 FPMat(pFP->Mtx_GetWorld());
			objMtx = FPMat;
		}
		else
		{
			objMtx = pFP->GetInvestigationObject()->Mtx_GetWorld();
			objMtx = pFP->Mtx_GetWorld();
		}
	}
	else
	{
		objMtx = pFP->GetInvestigationObject()->Mtx_GetWorld();
		objMtx.rl = pFP->Mtx_GetWorld().rl;
	}

	TVector vStickDir;
	Matrix3Transform(&vStickDir, objMtx.Get_Matrix3(), &vStick);
	// R36: vRt, vUp, vAxis, vDir and vAxisAbs are never read here; the block repeats SelectNewFocusBasedOnLocation.
	TVector vRt(objMtx.rx);
	TVector vUp(objMtx.ry);
	TVector vAxis, vDir, vAxisAbs;
	vAxis = vStickDir;
	vDir = vAxis;
	vAxisAbs = vAxis.Abs();

	TArray<IInvestigationFocusPoint*> dActive;
	GetActiveFocusPoints(dActive);
	int numActive = dActive.Length();
	if (numActive == 0)
		return;

	TArray<TVector> dPos;
	int activeIdx = -1;
	TVector vCenter(0.0f, 0.0f, 0.0f);
	for (int i = 0; i < numActive; ++i)
	{
		if (dActive[i] == GetActiveFocusPoint())
			activeIdx = i;
		TVector pos = dActive[i]->Mtx_GetPosition();
		dPos.Add(pos);
		vCenter += pos;
	}
	vCenter /= numActive;

	int bestWrapIdx = -1; // R36: unused local kept by /Od
	int bestIdx = -1;
	TVector vDirMax(100.0f, 100.0f, 100.0f);
	vDirMax *= vStickDir;
	vDirMax += vCenter;
	float fBestWrap = FLT_MAX; // R36: unused local kept by /Od
	float fBestDist = FLT_MAX;
	float fActiveDist = FLT_MAX;
	TVector vActivePos = dPos[activeIdx];
	if (activeIdx != -1)
		fActiveDist = (vDirMax - vActivePos).LengthSquared();

	for (int i = 0; i < numActive; ++i)
	{
		float fDistToMax = (vDirMax - dPos[i]).LengthSquared();
		if (activeIdx != -1 && fDistToMax < fActiveDist)
		{
			float fDistToActive = (vActivePos - dPos[i]).LengthSquared();
			if (fDistToActive < fBestDist)
			{
				fBestDist = fDistToActive;
				bestIdx = i;
			}
		}
	}
	if (bestIdx > -1 && pFP != dActive[bestIdx])
		SelectNewFocus(dActive[bestIdx]);
}

void IInvestigation::SelectNewFocusBasedOnCursor() // FUNCTION: SHH 0x10e57de0
{
	IInvestigationFocusPoint* pCursorFocus = 0;
	TArray<IInvestigationFocusPoint*> dActiveFPs;
	GetActiveFocusPoints(dActiveFPs);
	int numActiveFPs = dActiveFPs.Length();
	for (int i = 0; i < numActiveFPs; ++i)
	{
		IInvestigationFocusPoint* pFP = dActiveFPs.At(i);
		if (pFP->GetAction() == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT)
		{
			if (pFP->GetState()->IsCursorInBounds(i))
			{
				pCursorFocus = pFP;
				break;
			}
		}
		else if (IsCursorInBounds(pFP))
		{
			pCursorFocus = pFP;
			break;
		}
	}
	if (pCursorFocus)
		SelectNewFocus(pCursorFocus);
}
void IInvestigation::PlayerInput_LStick(E_DIRECTION dir) // FUNCTION: SHH 0x10e55dd0 // FUNCTION: SHH360 0x82b4ec28
{
	if (m_pItemQueuedForFP)
		return;
#ifdef _XBOX
	if (m_fSelectionLockoutTimer != 0.0f || dir == NONE)
#else
	if (m_fSelectionLockoutTimer > 0.0 || dir == NONE)
#endif
		return;
	PlayerInput_SetLStickInputFromDirection(dir);
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS)
	{
		if (GetActiveFocusPoint()->IsPuzzle() && GetActiveFocusPoint()->IsThisInputConsumed(m_input))
			GetActiveFocusPoint()->PlayerInput(m_input);
		else if (!m_PuzzleController.GetPtr() || !m_PuzzleController->IsThisInputConsumed(m_input))
		{
			if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_GRID)
				SelectNewFocusBasedOnLocation();
			else if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_DIRECTION)
				SelectNewFocusBasedOnStick();
		}
	}
}
#include <float.h>
#include "../../SrcCore/GMesh/GMAttachment.h"
#include "SHV_CamComInvestigation.h"
IInvestigationFocusPoint* IInvestigation::GetNearestToCameraAim(TArray<IInvestigationFocusPoint *>& active) // FUNCTION: SHH 0x10e58890 // FUNCTION: SHH360 0x82b49830
{
	enum { INVESTIGATION_COMPONENT_ID = 0x24 };
	ICameraControl* pDefaultCamera = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
	TCamComInvestigation* pInvestigationCam = static_cast<TCamComInvestigation*>(pDefaultCamera->FindComponent(INVESTIGATION_COMPONENT_ID));
	TVector vCameraSource = pInvestigationCam->GetAimSource();
	TVector vCameraFocus = pInvestigationCam->GetAimFocus();
	TVector vCameraDir = vCameraFocus - vCameraSource;
	vCameraDir.Normalize();
	IInvestigationFocusPoint* pNearest = 0;
	float fBestDot = FLT_MIN;
	for (int i = 0; i < active.Length(); ++i)
	{
		TVector vToFocus = active[i]->Mtx_GetPosition() - vCameraSource;
		vToFocus.Normalize();
		float fDot = vToFocus ^ vCameraDir;
		if (fDot > fBestDot)
		{
			pNearest = active.At(i);
			fBestDot = fDot;
		}
	}
	if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LOOK && fBestDot < m_fFocusAngleCOS)
		pNearest = 0;
	return pNearest;
}

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82b46440 ?GetInvitationTID@IInvestigationFocusState@@QAAPAUTIDString@@XZ
// FUNCTION: SHH360 0x82b46448 ?SetPerformAction@IInvestigationFocusState@@QAAX_N@Z
// FUNCTION: SHH360 0x82b46450 ?GetRTTIName@IInvestigationFocusPoint@@SAPBDXZ
// FUNCTION: SHH360 0x82b46460 ?GetInvitationTID@IInvestigationFocusPoint@@QAAPAUTIDString@@XZ
// FUNCTION: SHH360 0x82b46478 ?GetAction@IInvestigationFocusPoint@@QAA?AW4TIPActionEnum@1@XZ
// FUNCTION: SHH360 0x82b46480 ?SetPerformAction@IInvestigationFocusPoint@@QAAX_N@Z
// FUNCTION: SHH360 0x82b464a8 ?LimitToSpecificCharacter@TSequenceController@@QAAXPBD@Z
// FUNCTION: SHH360 0x82b464b0 ?LimitToSpecificAnimations@TSequenceController@@QAAXPBD@Z
// FUNCTION: SHH360 0x82b464b8 ?GetActiveFocusPoint@IInvestigation@@QAAPAUIInvestigationFocusPoint@@XZ
// FUNCTION: SHH360 0x82b464c0 ?HasActiveFocusPoint@IInvestigation@@QAA_NXZ
// FUNCTION: SHH360 0x82b46508 ?SetInputLockoutTimer@IInvestigation@@QAAXXZ
// FUNCTION: SHH360 0x82b46518 ?Camera_IsTweenDone@IInvestigation@@AAA_NXZ
// FUNCTION: SHH360 0x82b46520 ?QueueItemForFP@IInvestigation@@AAAXPAUIWeapon@@@Z
// FUNCTION: SHH360 0x82b46528 ?ActiveFPHasChanged@IInvestigation@@AAA_NXZ
// FUNCTION: SHH360 0x82b46548 ?AcceptNewFP@IInvestigation@@AAAXXZ
// FUNCTION: SHH360 0x82b46560 ?SetInvestigationBound@IAlex@@QAAXPAUIInvestigation@@@Z
// FUNCTION: SHH360 0x82b46568 ??1?$TScriptDefTemplate@UIInvestigation@@@@UAA@XZ
// FUNCTION: SHH360 0x82b47160 ??0?$TScriptDefTemplate@UIInvestigation@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b471a8 ?GetRTTIName@IInvestigation@@SAPBDXZ
// FUNCTION: SHH360 0x82b472e0 ??0?$IInstancePtr@UIInvestigationFocusPoint@@@@QAA@PAUIInvestigationFocusPoint@@@Z
// FUNCTION: SHH360 0x82b47338 ??0?$IInstancePtr@UIInvestigationFocusPoint@@@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b47348 ?GetPtr@?$IInstancePtr@UIInvestigationFocusPoint@@@@QBAPAUIInvestigationFocusPoint@@XZ
// FUNCTION: SHH360 0x82b47350 ??0?$IInstancePtr@UIInvestigation@@@@QAA@PAUIInvestigation@@@Z
// FUNCTION: SHH360 0x82b473a8 ??4?$IInstancePtr@UIInvestigation@@@@QAAAAU0@PAUIInvestigation@@@Z
// FUNCTION: SHH360 0x82b47400 ?GetPtr@?$IInstancePtr@UIInvestigation@@@@QBAPAUIInvestigation@@XZ
// FUNCTION: SHH360 0x82b47408 ??0?$TSList@PAUIInvestigation@@@@QAA@XZ
// FUNCTION: SHH360 0x82b47418 ?IsEmpty@?$TSList@PAUIInvestigation@@@@QBA_NXZ
// FUNCTION: SHH360 0x82b47428 ?GetHead@?$TSList@PAUIInvestigation@@@@QBAPAU?$TNodeS_@PAUIInvestigation@@@@XZ
// FUNCTION: SHH360 0x82b47520 ?Length@?$TArray@UTInvestigationAnimationEvent@@@@QBAHXZ
// FUNCTION: SHH360 0x82b47528 ??0?$IInstancePtr@UIInvestigationPuzzleController@@@@QAA@H@Z
// FUNCTION: SHH360 0x82b47538 ?GetPtr@?$IInstancePtr@UIInvestigationPuzzleController@@@@QBAPAUIInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82b47548 ??$?0UIInvestigationPuzzleController@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIInvestigationPuzzleController@@@@@Z
// FUNCTION: SHH360 0x82b475d0 ?Length@?$TArray@PAUIInvestigationFocusPoint@@@@QBAHXZ
// FUNCTION: SHH360 0x82b475e0 ??0iterator@?$TSList@PAUIInvestigation@@@@QAA@PAU?$TNodeS_@PAUIInvestigation@@@@@Z
// FUNCTION: SHH360 0x82b475e8 ?IsPtrType@?$type_utils@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@SA_NXZ
// FUNCTION: SHH360 0x82b475f0 ?IsInGlobalHeap@?$type_utils@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@SA_NABU?$IInstancePtr@UIInvestigationFocusPoint@@@@@Z
// FUNCTION: SHH360 0x82b475f8 ?IsPtrType@?$type_utils@PAUIInvestigationFocusPoint@@@@SA_NXZ
// FUNCTION: SHH360 0x82b47600 ?IsInGlobalHeap@?$type_utils@PAUIInvestigationFocusPoint@@@@SA_NPBUIInvestigationFocusPoint@@@Z
// FUNCTION: SHH360 0x82b476f8 ?GetNodeOf@?$TSList@PAUIInvestigation@@@@QBAPAU?$TNodeS_@PAUIInvestigation@@@@ABQAUIInvestigation@@@Z
// FUNCTION: SHH360 0x82b47728 ?Begin@?$TArray@UTInvestigationAnimationEvent@@@@QAAPAUTInvestigationAnimationEvent@@XZ
// FUNCTION: SHH360 0x82b47730 ?End@?$TArray@UTInvestigationAnimationEvent@@@@QAAPAUTInvestigationAnimationEvent@@XZ
// FUNCTION: SHH360 0x82b477d0 ?Begin@?$TArray@PAUIInvestigationFocusPoint@@@@QAAPAPAUIInvestigationFocusPoint@@XZ
// FUNCTION: SHH360 0x82b477d8 ?End@?$TArray@PAUIInvestigationFocusPoint@@@@QAAPAPAUIInvestigationFocusPoint@@XZ
// FUNCTION: SHH360 0x82b47888 ??0iterator@?$TSList@PAUIInvestigation@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82b47898 ??9iterator@?$TSList@PAUIInvestigation@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x82b478e0 ?GetNodeOfPrev@?$TSList@PAUIInvestigation@@@@QBAPAU?$TNodeS_@PAUIInvestigation@@@@PAU2@@Z
// FUNCTION: SHH360 0x82b479d0 ??$DestroyOpt@PAPAUIInvestigationFocusPoint@@@detail@opt@@YAXPAPAUIInvestigationFocusPoint@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b479d8 ?IsPtrType@?$type_utils@UTInvestigationAnimationEvent@@@@SA_NXZ
// FUNCTION: SHH360 0x82b479e0 ?IsInGlobalHeap@?$type_utils@UTInvestigationAnimationEvent@@@@SA_NABUTInvestigationAnimationEvent@@@Z
// FUNCTION: SHH360 0x82b479e8 ??$UninitializedCopyOpt@PAPAUIInvestigationFocusPoint@@PAPAU1@@detail@opt@@YAXPAPAUIInvestigationFocusPoint@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b47a10 ??4?$IInstancePtr@UIInvestigationFocusPoint@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b47a20 ??$placement_new@U?$IInstancePtr@UIInvestigationFocusPoint@@@@U1@@@YAPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b47a68 ??$MoveOpt@PAUIInvestigationFocusPoint@@@detail@opt@@YAXPAPAUIInvestigationFocusPoint@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82b47a88 ?GetObject@IInvestigationFocusState@@QAAPAUIObject@@XZ
// FUNCTION: SHH360 0x82b47a90 ?HasObjectAttached@IInvestigationFocusState@@QAA_NXZ
// FUNCTION: SHH360 0x82b47ac0 ?GetRTTI@IInvestigationFocusPoint@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b47af8 ?SetInvestigationObject@IInvestigationFocusPoint@@QAAXPAUIInvestigation@@@Z
// FUNCTION: SHH360 0x82b47b60 ?GetInvestigationObject@IInvestigationFocusPoint@@QAAPAUIInvestigation@@XZ
// FUNCTION: SHH360 0x82b47b68 ?GetRTTI@IInvestigation@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b480d0 ??A?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAAAAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
// FUNCTION: SHH360 0x82b480d8 ??C?$IInstancePtr@UIInvestigationFocusPoint@@@@QBAPAUIInvestigationFocusPoint@@XZ
// FUNCTION: SHH360 0x82b480e0 ??1?$TSList@PAUIInvestigation@@@@QAA@XZ
// FUNCTION: SHH360 0x82b480e8 ?Contains@?$TSList@PAUIInvestigation@@@@QBA_NABQAUIInvestigation@@@Z
// FUNCTION: SHH360 0x82b48128 ??A?$TArray@UTInvestigationAnimationEvent@@@@QAAAAUTInvestigationAnimationEvent@@H@Z
// FUNCTION: SHH360 0x82b48130 ??B?$IInstancePtr@UIInvestigationPuzzleController@@@@QBAPAUIInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82b48138 ??C?$IInstancePtr@UIInvestigationPuzzleController@@@@QBAPAUIInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82b48140 ??A?$TArray@PAUIInvestigationFocusPoint@@@@QAAAAPAUIInvestigationFocusPoint@@H@Z
// FUNCTION: SHH360 0x82b481e0 ??$Destroy@PAPAUIInvestigationFocusPoint@@@opt@@YAXPAPAUIInvestigationFocusPoint@@0@Z
// FUNCTION: SHH360 0x82b48230 ??4TInvestigationAnimationEvent@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b482b0 ??$UninitializedCopy@PAPAUIInvestigationFocusPoint@@PAPAU1@@opt@@YAXPAPAUIInvestigationFocusPoint@@00@Z
// FUNCTION: SHH360 0x82b482d8 ??0TInvestigationAnimationEvent@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82b48358 ??_GTInvestigationAnimationEvent@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b483c8 ??$UninitializedCopyOpt@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b484a0 ??$Move@PAPAUIInvestigationFocusPoint@@PAPAU1@@opt@@YAXPAPAUIInvestigationFocusPoint@@00@Z
// FUNCTION: SHH360 0x82b484c0 ??$MoveOpt@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAU1@@detail@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b48508 ?CurrentlyActive@IInvestigation@@AAA_NXZ
// FUNCTION: SHH360 0x82b4a1c8 ??$UninitializedCopy@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@00@Z
// FUNCTION: SHH360 0x82b4a1f8 ??$DestroyOpt@PAUTInvestigationAnimationEvent@@@detail@opt@@YAXPAUTInvestigationAnimationEvent@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b4a450 ??$UninitializedCopyOpt@PAUTInvestigationAnimationEvent@@PAU1@@detail@opt@@YAXPAUTInvestigationAnimationEvent@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b4a4d8 ??$MoveOpt@PAUTInvestigationAnimationEvent@@PAU1@@detail@opt@@YAXPAUTInvestigationAnimationEvent@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b4acd8 ??$UninitializedCopy@PAUTInvestigationAnimationEvent@@PAU1@@opt@@YAXPAUTInvestigationAnimationEvent@@00@Z
// FUNCTION: SHH360 0x82b4b040 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x82b4b098 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x82b4b2b0 ?GetRTTIName@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@SAPBDXZ
// FUNCTION: SHH360 0x82b4b340 ?GetRTTI@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b4c6f0 ??0?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82b4cb90 ??0?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@QAA@XZ
// FUNCTION: SHH360 0x82b4f4c8 ??$Prop_AddGrpList_@UTInvestigationAnimationEvent@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTInvestigationAnimationEvent@@@@FG0H@Z
// FUNCTION: SHH360 0x82b46490 ?HighlightFocusPoint@IInvestigationFocusPoint@@QAAXXZ
// FUNCTION: SHH360 0x82b4bb40 ?SlayEd_QueryDrawInfo@IInvestigation@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x83198030 static ??__E__s_IInvestigationScriptDef@@YAXXZ
// FUNCTION: SHH360 0x831980a0 static ??__E?m_idsScriptFn_Start@IInvestigation@@0UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x831980e0 static ??__E?s_m_dActiveInvestigations@IInvestigation@@0U?$TSList@PAUIInvestigation@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832e09c8 static ??__F?m_idsScriptFn_Start@IInvestigation@@0UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x832e09d8 static ??__F__s_IInvestigationScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e09e8 static ??__F?s_m_dActiveInvestigations@IInvestigation@@0U?$TSList@PAUIInvestigation@@@@A@@YAXXZ
// FUNCTION: SHH360 0x82b47f50 ?Set@?$TBitField@$0GA@@@QAAXIIIIII@Z
// FUNCTION: SHH360 0x82b49f40 ??0?$TBitField@$0GA@@@QAA@IIIIII@Z

#ifdef _XBOX
// FUNCTION: SHH360 0x82b47878 ?end@?$TSList@PAUIInvestigation@@@@QBA?AUiterator@1@XZ
template TSList<IInvestigation*>::iterator TSList<IInvestigation*>::end()const ;
#endif
