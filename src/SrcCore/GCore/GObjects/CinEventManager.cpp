// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
// CinEventManager.cpp -- streamed cinematic event tree and playback
#include "CinEvents.h"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "GO.h"
#include "../TGCoreInterface.h"
#include "TXMLPropertyBinaryStream.hpp"
#include "XMLDataLoader.h"
// The macro expands one event type per line in the controller.
#define CIN_EVENT(Name) \
	if (!StrICmp(name, TCinEvent_##Name::XML_GetName())) \
	{ \
		TCinEventNode* p = new TCinEvent_##Name; \
		p->XML_Serialize(f); \
		return p; \
	}
#include "ICharacter.h"
#include "../GCoreTimers.h"
#include "StdTime.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
TCinEventTree::~TCinEventTree() // FUNCTION: SHH 0x10742820 // FUNCTION: SHH360 0x826b5bf8
{
	for (int i = 0; i < m_events.Length(); ++i)
		delete m_events[i];
	m_events.Clear();
}
void TCinEventTree::Init(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x107428e0 // FUNCTION: SHH360 0x826b4d80
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->Init(pCine);
}



void TCinEventTree::PreCache(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10742940 // FUNCTION: SHH360 0x826b4e48
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->PreCache(pCine);
}



void TCinEventTree::InitInLevel(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x107429a0 // FUNCTION: SHH360 0x826b4f10
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->InitInLevel(pCine);
}



void TCinEventTree::FrameTick(int tick, IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10742a00 // FUNCTION: SHH360 0x826b4fd8
{
	for (int i = 0; i < m_events.Length(); ++i)
	{
		m_events[i]->FrameTick(tick, pCine);
	}
}



void TCinEventTree::Event_StartPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10742a70 // FUNCTION: SHH360 0x826b50a8
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->Event_StartPlaying(pCine);
}



void TCinEventTree::Event_StopPlaying(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10742ad0 // FUNCTION: SHH360 0x826b5170
{
	for (int iEvent = 0, nEvents = m_events.Length(); iEvent < nEvents; ++iEvent)
	{
		TCinEventNode* pEvent = m_events[iEvent];

		pEvent->Event_StopPlaying(pCine);

		if (pEvent->m_TriggerAtExit && !TGO::IsMapUnloading())
			pEvent->Event_Trigger(pCine);
	}
}
struct TCinEventController
{
	TCinEventNode* operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10744b10 // FUNCTION: SHH360 0x826b6560
	{
		CIN_EVENT(LoadMesh)
		CIN_EVENT(LinkInstance)
		CIN_EVENT(ControlWeapon)
		CIN_EVENT(LoadFX)
		CIN_EVENT(GhostObject)
		CIN_EVENT(PlaySound)
		CIN_EVENT(TriggerFX)
		CIN_EVENT(HideMaterial)
		CIN_EVENT(TriggerIObject)
		CIN_EVENT(TriggerHUDMesh)
		CIN_EVENT(GhostPlayer)
		CIN_EVENT(GhostLevelObject)
		CIN_EVENT(LetterBoxControl)
		CIN_EVENT(ShowMaterial)
		CIN_EVENT(TextureSwap)
		CIN_EVENT(ShowSubMesh)
		CIN_EVENT(EnableCulling)
		CIN_EVENT(TriggerFacialSequence)
		CIN_EVENT(SetFacialMood)
		CIN_EVENT(TriggerDepthOfField)
		CIN_EVENT(PlayFootStep)

		return TGCoreInterface::GetGCoreInterface()->ConstructCustomCinEvents(f, name);
	}
};



#undef CIN_EVENT
void TCinEventTree::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10742b60 // FUNCTION: SHH360 0x826b6e78
{
	formatter.XML_ElementInstanceList(TCinEventController(), m_events, INT_MAX);
}



TCinEventTree* TCinEventTreeSerializer::Lock(const TFileName& resource) // FUNCTION: SHH 0x10742ba0 // FUNCTION: SHH360 0x826b8318
{
	TCinEventTree* pTree = new TCinEventTree;
	if (!TXMLDataLoader::XML_Deserialize("AnimEventTree", *pTree, resource, true))
	{
		delete pTree;
		return 0;
	}

	return pTree;
}




TCinEventManager* TCinEventManager::Create(const TFileName& resource, IStreamedCinematicManager* pParent) // FUNCTION: SHH 0x10742c80 // FUNCTION: SHH360 0x826b83c8
{
	Mem_PushCategory("CinEventSystem", MEMORYGROUP_PROGRAMMING);

	TCinEventTree* pTree = TCinEventTreeSerializer::Lock(resource);
	if (pTree)
	{
		if (IStandard->base.pIF->pRes->IsPreCaching() || TGO::RunningEditor())
			pTree->PreCache(pParent);

		Mem_PopCategory("CinEventSystem");
		return new TCinEventManager(pTree, pParent);
	}

	Mem_PopCategory("CinEventSystem");
	return 0;
}







TCinEventManager::TCinEventManager(TCinEventTree* pEventTree, IStreamedCinematicManager* pParent) // FUNCTION: SHH 0x10742d80 // FUNCTION: SHH360 0x826b2e90
	: m_elapsed(0.0f), m_lastTick(-1), m_pEventTree(pEventTree), m_pParent(pParent)
{}




TCinEventManager::~TCinEventManager() // FUNCTION: SHH 0x10742dc0 // FUNCTION: SHH360 0x826b2eb0
{
	if (m_pEventTree)
	{
		delete m_pEventTree;
		m_pEventTree = 0;
	}
}




void TCinEventManager::Init() // FUNCTION: SHH 0x10742e10 // FUNCTION: SHH360 0x826b5268
{ m_pEventTree->Init(m_pParent); }





void TCinEventManager::InitInLevel() // FUNCTION: SHH 0x10742e30 // FUNCTION: SHH360 0x826b5278
{ m_pEventTree->InitInLevel(m_pParent); }





void TCinEventManager::Tick(float elapsed) // FUNCTION: SHH 0x10742e50 // FUNCTION: SHH360 0x826b5288
{
	GCORE_PUSH_TIMER("CinEventManager");
	m_elapsed += elapsed;


	int tick = TTickTime::TimeToTicks(m_elapsed);
	for (int i = m_lastTick + 1; i <= tick; ++i)
		m_pEventTree->FrameTick(i, m_pParent);


	m_lastTick = tick;
	GCORE_POP_TIMER();
}



void TCinEventManager::Event_StartPlaying() // FUNCTION: SHH 0x10742f10 // FUNCTION: SHH360 0x826b5340
{
	m_pEventTree->Event_StartPlaying(m_pParent);

	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer && (pPlayer->managerFlags & 0x100))
	{
		static_cast<ICharacter*>(pPlayer)->ExecuteScript(TIDStringLiteral("CinematicStart"), 0.0f, 0);
	}
}



void TCinEventManager::Event_StopPlaying() // FUNCTION: SHH 0x10742fb0 // FUNCTION: SHH360 0x826b53d0
{
	m_pEventTree->Event_StopPlaying(m_pParent);

	m_elapsed = 0.0f;
	m_lastTick = -1;
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer && (pPlayer->managerFlags & 0x100))
	{
		static_cast<ICharacter*>(pPlayer)->ExecuteScript(TIDStringLiteral("CinematicStop"), 0.0f, 0);
	}
}



void TCinEventManager::OnLoopBackToBeginning() // FUNCTION: SHH 0x10743070 // FUNCTION: SHH360 0x826b2f00
{




	m_elapsed = 0.0f; m_lastTick = -1;
}



































TCinEventNode::TCinEventNode() : m_TriggerAtExit(false) // FUNCTION: SHH 0x107430a0 // FUNCTION: SHH360 0x826b2f18
{}



void TCinEventNode::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x107430d0 // Needs the original XML formatter expansion and property call sequence. // FUNCTION: SHH360 0x826b6ec0
{ formatter.XML_Attr("TriggerAtExit", m_TriggerAtExit); }

// FUNCTION: SHH 0x107434f0 ?GetTypeInfo@TCinEventNode@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b34a8
// FUNCTION: SHH 0x10743520 ?IsTypeOf@TCinEventNode@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b34e0
// FUNCTION: SHH 0x107435c0 ?GetParentTypeInfo@TCinEventNode@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3578
// FUNCTION: SHH 0x107435f0 ?GetTypeName@TCinEventNode@@UAEPBDXZ // FUNCTION: SHH360 0x826b2f40
// FUNCTION: SHH 0x10743610 ?XML_GetInstName@TCinEventNode@@UBEPBDXZ // FUNCTION: SHH360 0x826b2f50
// FUNCTION: SHH 0x10743630 ?PreCache@TCinEventNode@@UAEXPAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826b2f60
// FUNCTION: SHH 0x10743640 ?Init@TCinEventNode@@UAEXPAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826b2f68
// FUNCTION: SHH 0x10743650 ?InitInLevel@TCinEventNode@@UAEXPAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826b2f70
// FUNCTION: SHH 0x10743660 ?FrameTick@TCinEventNode@@UAEXHPAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826b2f78
// FUNCTION: SHH 0x10743670 ?Event_StartPlaying@TCinEventNode@@UAEXPAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826b2f80
// FUNCTION: SHH 0x10743680 ?Event_StopPlaying@TCinEventNode@@UAEXPAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826b2f88
// FUNCTION: SHH 0x10743690 ?Event_Trigger@TCinEventNode@@UAEXPAUIStreamedCinematicManager@@@Z // FUNCTION: SHH360 0x826b2f90
// FUNCTION: SHH 0x10745a90 ??0TCinEvent_LoadMesh@@QAE@XZ // FUNCTION: SHH360 0x826b62e0
// FUNCTION: SHH 0x10745b90 ?GetTypeInfo@TCinEvent_LoadMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b63f0
// FUNCTION: SHH 0x10745bc0 ?IsTypeOf@TCinEvent_LoadMesh@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b6428
// FUNCTION: SHH 0x10745c40 ?GetParentTypeInfo@TCinEvent_LoadMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b64b8
// FUNCTION: SHH 0x10745c70 ?GetTypeName@TCinEvent_LoadMesh@@UAEPBDXZ // FUNCTION: SHH360 0x826b6398
// FUNCTION: SHH 0x10745c90 ?XML_GetInstName@TCinEvent_LoadMesh@@UBEPBDXZ // FUNCTION: SHH360 0x826b63a8
// FUNCTION: SHH 0x10745d10 ??1TCinEvent_LoadMesh@@UAE@XZ // FUNCTION: SHH360 0x826b64f0
// FUNCTION: SHH 0x10745df0 ??0TCinEvent_LoadFX@@QAE@XZ // FUNCTION: SHH360 0x826b35b0
// FUNCTION: SHH 0x10745f40 ?GetTypeInfo@TCinEvent_LoadFX@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3708
// FUNCTION: SHH 0x10745f70 ?IsTypeOf@TCinEvent_LoadFX@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b3740
// FUNCTION: SHH 0x10745ff0 ?GetParentTypeInfo@TCinEvent_LoadFX@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b37d0
// FUNCTION: SHH 0x10746020 ?GetTypeName@TCinEvent_LoadFX@@UAEPBDXZ // FUNCTION: SHH360 0x826b3658
// FUNCTION: SHH 0x10746040 ?XML_GetInstName@TCinEvent_LoadFX@@UBEPBDXZ // FUNCTION: SHH360 0x826b3668
// FUNCTION: SHH 0x107460a0 ??1TCinEvent_LoadFX@@UAE@XZ // FUNCTION: SHH360 0x826b3678
// FUNCTION: SHH 0x10746140 ?GetTypeInfo@TCinEvent_ControlWeapon@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3980
// FUNCTION: SHH 0x10746170 ?IsTypeOf@TCinEvent_ControlWeapon@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b39b8
// FUNCTION: SHH 0x107461f0 ?GetParentTypeInfo@TCinEvent_ControlWeapon@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3a48
// FUNCTION: SHH 0x10746220 ?GetTypeName@TCinEvent_ControlWeapon@@UAEPBDXZ // FUNCTION: SHH360 0x826b38e0
// FUNCTION: SHH 0x10746240 ?XML_GetInstName@TCinEvent_ControlWeapon@@UBEPBDXZ // FUNCTION: SHH360 0x826b38f0
// FUNCTION: SHH 0x10746300 ?GetTypeInfo@TCinEvent_TickEvent@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3b60
// FUNCTION: SHH 0x10746330 ?IsTypeOf@TCinEvent_TickEvent@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b3b98
// FUNCTION: SHH 0x107463b0 ?GetParentTypeInfo@TCinEvent_TickEvent@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3c28
// FUNCTION: SHH 0x107463e0 ?GetTypeName@TCinEvent_TickEvent@@UAEPBDXZ // FUNCTION: SHH360 0x826b3b18
// FUNCTION: SHH 0x10746440 ??0TCinEvent_GhostObject@@QAE@XZ // FUNCTION: SHH360 0x826b3ca8
// FUNCTION: SHH 0x107464d0 ??1TCinEvent_TickEvent@@UAE@XZ // FUNCTION: SHH360 0x826b2d70
// FUNCTION: SHH 0x107464f0 ?GetTypeInfo@TCinEvent_GhostObject@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3da0
// FUNCTION: SHH 0x10746520 ?IsTypeOf@TCinEvent_GhostObject@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b3dd8
// FUNCTION: SHH 0x107465a0 ?GetParentTypeInfo@TCinEvent_GhostObject@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b3e68
// FUNCTION: SHH 0x107465d0 ?GetTypeName@TCinEvent_GhostObject@@UAEPBDXZ // FUNCTION: SHH360 0x826b3d08
// FUNCTION: SHH 0x107465f0 ?XML_GetInstName@TCinEvent_GhostObject@@UBEPBDXZ // FUNCTION: SHH360 0x826b3d18
// FUNCTION: SHH 0x10746690 ??0TCinEvent_HideMaterial@@QAE@XZ // FUNCTION: SHH360 0x826b3f00
// FUNCTION: SHH 0x10746730 ?GetTypeInfo@TCinEvent_HideMaterial@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b4008
// FUNCTION: SHH 0x10746760 ?IsTypeOf@TCinEvent_HideMaterial@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b4040
// FUNCTION: SHH 0x107467e0 ?GetParentTypeInfo@TCinEvent_HideMaterial@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b40d0
// FUNCTION: SHH 0x10746810 ?GetTypeName@TCinEvent_HideMaterial@@UAEPBDXZ // FUNCTION: SHH360 0x826b3f68
// FUNCTION: SHH 0x10746830 ?XML_GetInstName@TCinEvent_HideMaterial@@UBEPBDXZ // FUNCTION: SHH360 0x826b3f78
// FUNCTION: SHH 0x107468f0 ??0TCinEvent_PlaySound@@QAE@XZ // FUNCTION: SHH360 0x826b4170
// FUNCTION: SHH 0x107469d0 ?GetTypeInfo@TCinEvent_PlaySound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b4298
// FUNCTION: SHH 0x10746a00 ?IsTypeOf@TCinEvent_PlaySound@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b42d0
// FUNCTION: SHH 0x10746a80 ?GetParentTypeInfo@TCinEvent_PlaySound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b4360
// FUNCTION: SHH 0x10746ab0 ?GetTypeName@TCinEvent_PlaySound@@UAEPBDXZ // FUNCTION: SHH360 0x826b41f8
// FUNCTION: SHH 0x10746ad0 ?XML_GetInstName@TCinEvent_PlaySound@@UBEPBDXZ // FUNCTION: SHH360 0x826b4208
// FUNCTION: SHH 0x10746b90 ??0TCinEvent_PlayFootStep@@QAE@XZ // FUNCTION: SHH360 0x826b5988
// FUNCTION: SHH 0x10746cc0 ?GetTypeInfo@TCinEvent_PlayFootStep@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b5af8
// FUNCTION: SHH 0x10746cf0 ?IsTypeOf@TCinEvent_PlayFootStep@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b5b30
// FUNCTION: SHH 0x10746d70 ?GetParentTypeInfo@TCinEvent_PlayFootStep@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b5bc0
// FUNCTION: SHH 0x10746da0 ?GetTypeName@TCinEvent_PlayFootStep@@UAEPBDXZ // FUNCTION: SHH360 0x826b5a50
// FUNCTION: SHH 0x10746dc0 ?XML_GetInstName@TCinEvent_PlayFootStep@@UBEPBDXZ // FUNCTION: SHH360 0x826b5a60
// FUNCTION: SHH 0x10746e20 ??0TCinEvent_TriggerFX@@QAE@XZ // FUNCTION: SHH360 0x826b4400
// FUNCTION: SHH 0x10746ed0 ?GetTypeInfo@TCinEvent_TriggerFX@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b4518
// FUNCTION: SHH 0x10746f00 ?IsTypeOf@TCinEvent_TriggerFX@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b4550
// FUNCTION: SHH 0x10746f80 ?GetParentTypeInfo@TCinEvent_TriggerFX@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b45e0
// FUNCTION: SHH 0x10746fb0 ?GetTypeName@TCinEvent_TriggerFX@@UAEPBDXZ // FUNCTION: SHH360 0x826b4470
// FUNCTION: SHH 0x10746fd0 ?XML_GetInstName@TCinEvent_TriggerFX@@UBEPBDXZ // FUNCTION: SHH360 0x826b4480
// FUNCTION: SHH 0x10747030 ??1TCinEvent_TriggerFX@@UAE@XZ // FUNCTION: SHH360 0x826b4490
// FUNCTION: SHH 0x107470c0 ?GetTypeInfo@TCinEvent_TriggerIObject@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b4728
// FUNCTION: SHH 0x107470f0 ?IsTypeOf@TCinEvent_TriggerIObject@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b4760
// FUNCTION: SHH 0x10747170 ?GetParentTypeInfo@TCinEvent_TriggerIObject@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b47f0
// FUNCTION: SHH 0x107471a0 ?GetTypeName@TCinEvent_TriggerIObject@@UAEPBDXZ // FUNCTION: SHH360 0x826b46c0
// FUNCTION: SHH 0x107471c0 ?XML_GetInstName@TCinEvent_TriggerIObject@@UBEPBDXZ // FUNCTION: SHH360 0x826b46d0
// FUNCTION: SHH 0x10747220 ??0TCinEvent_TriggerDepthOfField@@QAE@XZ // FUNCTION: SHH360 0x826b4870
// FUNCTION: SHH 0x107472d0 ?GetTypeInfo@TCinEvent_TriggerDepthOfField@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b4940
// FUNCTION: SHH 0x10747300 ?IsTypeOf@TCinEvent_TriggerDepthOfField@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826b4978
// FUNCTION: SHH 0x10747380 ?GetParentTypeInfo@TCinEvent_TriggerDepthOfField@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826b4a08
// FUNCTION: SHH 0x107473b0 ?GetTypeName@TCinEvent_TriggerDepthOfField@@UAEPBDXZ // FUNCTION: SHH360 0x826b48d8
// FUNCTION: SHH 0x107473d0 ?XML_GetInstName@TCinEvent_TriggerDepthOfField@@UBEPBDXZ // FUNCTION: SHH360 0x826b48e8

// FUNCTION: SHH 0x107436e0 ??0?$TArray@PAUTCinEventNode@@@@QAE@XZ // FUNCTION: SHH360 0x826b2fe0
// FUNCTION: SHH 0x10743760 ??1?$TArray@PAUTCinEventNode@@@@UAE@XZ // FUNCTION: SHH360 0x826b5470
// FUNCTION: SHH 0x10743850 ?Clear@?$TArray@PAUTCinEventNode@@@@QAEXXZ // FUNCTION: SHH360 0x826b54e8
// FUNCTION: SHH 0x107438d0 ?OnHeapSwitch@?$TArray@PAUTCinEventNode@@@@UAEXXZ // FUNCTION: SHH360 0x826b3038
// FUNCTION: SHH 0x10743910 ?OnHeapReset@?$TArray@PAUTCinEventNode@@@@UAEXXZ // FUNCTION: SHH360 0x826b5530
// FUNCTION: SHH 0x107448f0 ??_E?$TArray@PAUTCinEventNode@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826b5678
// FUNCTION: SHH 0x10744930 ?At@?$TArray@PAUTCinEventNode@@@@QAEAAPAUTCinEventNode@@H@Z // FUNCTION: SHH360 0x826b3170
// FUNCTION: SHH 0x107489e0 ?Add@?$TArray@PAUTCinEventNode@@@@QAEHABQAUTCinEventNode@@@Z // FUNCTION: SHH360 0x826b6200
// FUNCTION: SHH 0x10748fc0 ?Reset@?$TArray@PAUTCinEventNode@@@@QAEXXZ
// FUNCTION: SHH 0x10749100 ?Erase@?$TArray@PAUTCinEventNode@@@@QAEXPAPAUTCinEventNode@@0@Z // FUNCTION: SHH360 0x826b4cb8
// FUNCTION: SHH 0x107491e0 ?Expand@?$TArray@PAUTCinEventNode@@@@AAEXH@Z // FUNCTION: SHH360 0x826b5f88
// FUNCTION: SHH 0x10749280 ?MoveToNewBuffer@?$TArray@PAUTCinEventNode@@@@AAEXXZ // FUNCTION: SHH360 0x826b5768
// FUNCTION: SHH 0x10749530 ?SetAllocLength@?$TArray@PAUTCinEventNode@@@@QAEXH@Z // FUNCTION: SHH360 0x826b57f8
// FUNCTION: SHH 0x107496e0 ?Allocate@?$TArray@PAUTCinEventNode@@@@CAPAPAUTCinEventNode@@H@Z // FUNCTION: SHH360 0x826b33a0
// FUNCTION: SHH 0x10749730 ??$Add@PBQAUTCinEventNode@@@?$TArray@PAUTCinEventNode@@@@QAEXPBQAUTCinEventNode@@0@Z

template TArray<TCinEventNode*>::TArray();
template TArray<TCinEventNode*>::~TArray();
template void TArray<TCinEventNode*>::Clear();
template void TArray<TCinEventNode*>::OnHeapSwitch();
template void TArray<TCinEventNode*>::OnHeapReset();
template TCinEventNode*& TArray<TCinEventNode*>::At(int);
template int TArray<TCinEventNode*>::Add(TCinEventNode* const&);
template void TArray<TCinEventNode*>::Reset();
template void TArray<TCinEventNode*>::Erase(TCinEventNode**, TCinEventNode**);
template void TArray<TCinEventNode*>::Expand(int);
template void TArray<TCinEventNode*>::MoveToNewBuffer();
template void TArray<TCinEventNode*>::SetAllocLength(int);
template TCinEventNode** TArray<TCinEventNode*>::Allocate(int);
template void TArray<TCinEventNode*>::Add<TCinEventNode* const*>(TCinEventNode* const*, TCinEventNode* const*);
// FUNCTION: SHH 0x10749070 ?Add@?$TArray@PAUTCinEventNode@@@@QAEXABU1@@Z
template void TArray<TCinEventNode*>::Add(TArray<TCinEventNode*> const&);
// FUNCTION: SHH 0x10748900 ??4?$TArray@PAUTCinEventNode@@@@QAEAAU0@ABU0@@Z
template TArray<TCinEventNode*>& TArray<TCinEventNode*>::operator=(TArray<TCinEventNode*> const&);

// FUNCTION: SHH 0x10747430 ??0?$TArray@UTCinMeshRenderLink@@@@QAE@XZ // FUNCTION: SHH360 0x826b3060
template TArray<TCinMeshRenderLink>::TArray();
// FUNCTION: SHH 0x107474b0 ??1?$TArray@UTCinMeshRenderLink@@@@UAE@XZ // FUNCTION: SHH360 0x826b6080
template TArray<TCinMeshRenderLink>::~TArray();
// FUNCTION: SHH 0x107475b0 ?OnHeapSwitch@?$TArray@UTCinMeshRenderLink@@@@UAEXXZ // FUNCTION: SHH360 0x826b30b8
template void TArray<TCinMeshRenderLink>::OnHeapSwitch();
// FUNCTION: SHH 0x107475f0 ?OnHeapReset@?$TArray@UTCinMeshRenderLink@@@@UAEXXZ // FUNCTION: SHH360 0x826b6120
template void TArray<TCinMeshRenderLink>::OnHeapReset();
// FUNCTION: SHH 0x107476c0 ??0?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAE@XZ // FUNCTION: SHH360 0x826b30d8
template TArray<TCinEvent_PlayFootStep::TFootstepFrame>::TArray();
// FUNCTION: SHH 0x10747740 ?OnHeapSwitch@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@UAEXXZ // FUNCTION: SHH360 0x826b3130
template void TArray<TCinEvent_PlayFootStep::TFootstepFrame>::OnHeapSwitch();
// FUNCTION: SHH 0x10747780 ?OnHeapReset@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@UAEXXZ // FUNCTION: SHH360 0x826b5610
template void TArray<TCinEvent_PlayFootStep::TFootstepFrame>::OnHeapReset();
// FUNCTION: SHH 0x107478e0 ??1?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@UAE@XZ // FUNCTION: SHH360 0x826b5598
template TArray<TCinEvent_PlayFootStep::TFootstepFrame>::~TArray();
// FUNCTION: SHH 0x107479f0 ??$Destroy@PAUTCinMeshRenderLink@@@opt@@YAXPAUTCinMeshRenderLink@@0@Z // FUNCTION: SHH360 0x826b5d48
template void opt::Destroy<TCinMeshRenderLink*>(TCinMeshRenderLink*, TCinMeshRenderLink*);
// FUNCTION: SHH 0x10747860 ??_G?$TArray@UTCinMeshRenderLink@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826b61b0
// FUNCTION: SHH 0x107478a0 ??_E?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826b56c8


// FUNCTION: SHH 0x107439d0 ??$XML_ElementInstanceList@UTCinEventNode@@UTCinEventController@@@TXMLPropertyFormatter@@QAEXABUTCinEventController@@AAU?$TArray@PAUTCinEventNode@@@@H@Z // FUNCTION: SHH360 0x826b6dd8
// FUNCTION: SHH 0x10744a20 ??$XML_ElementInstanceList@UTCinEventNode@@UTCinEventController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCinEventController@@AAU?$TArray@PAUTCinEventNode@@@@H@Z // FUNCTION: SHH360 0x826b6be0
// FUNCTION: SHH 0x10747a50 ??$XML_ElementInstanceList@UTCinEventNode@@UTCinEventController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCinEventController@@AAU?$TArray@PAUTCinEventNode@@@@H@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b6c90
// FUNCTION: SHH 0x10747b70 ??$XML_ElementInstanceList@UTCinEventNode@@UTCinEventController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCinEventController@@AAU?$TArray@PAUTCinEventNode@@@@H@Z // FUNCTION: SHH360 0x826b5d78
// FUNCTION: SHH 0x10747d70 ??$XML_ElementInstanceList@UTCinEventNode@@UTCinEventController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCinEventController@@AAU?$TArray@PAUTCinEventNode@@@@H@Z // FUNCTION: SHH360 0x826b4ad0



// FUNCTION: SHH 0x107434b0 ??_ETCinEventTree@@UAEPAXI@Z // FUNCTION: SHH360 0x826b6030
// FUNCTION: SHH 0x107436a0 ??_GTCinEventNode@@UAEPAXI@Z // FUNCTION: SHH360 0x826b2f98
// FUNCTION: SHH 0x10743b30 ??$XML_Deserialize@UTCinEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCinEventTree@@ABUTFileName@@_N@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b7b40
// FUNCTION: SHH 0x10745cb0 ??_ETCinEvent_LoadMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x826b6d48
// FUNCTION: SHH 0x10745cf0 ??1TCinEventNode@@UAE@XZ // FUNCTION: SHH360 0x826b2d30
// FUNCTION: SHH 0x10746060 ??_ETCinEvent_LoadFX@@UAEPAXI@Z // FUNCTION: SHH360 0x826b3808
// FUNCTION: SHH 0x10746260 ??_ETCinEvent_ControlWeapon@@UAEPAXI@Z // FUNCTION: SHH360 0x826b3a80
// FUNCTION: SHH 0x10746400 ??_ETCinEvent_TickEvent@@UAEPAXI@Z // FUNCTION: SHH360 0x826b3c60
// FUNCTION: SHH 0x10746610 ??_ETCinEvent_GhostObject@@UAEPAXI@Z // FUNCTION: SHH360 0x826b3ea0
// FUNCTION: SHH 0x10746850 ??_ETCinEvent_HideMaterial@@UAEPAXI@Z // FUNCTION: SHH360 0x826b4108
// FUNCTION: SHH 0x10746af0 ??_ETCinEvent_PlaySound@@UAEPAXI@Z // FUNCTION: SHH360 0x826b4398
// FUNCTION: SHH 0x10746de0 ??_ETCinEvent_PlayFootStep@@UAEPAXI@Z // FUNCTION: SHH360 0x826b5a70
// FUNCTION: SHH 0x10746ff0 ??_GTCinEvent_TriggerFX@@UAEPAXI@Z // FUNCTION: SHH360 0x826b4618
// FUNCTION: SHH 0x107471e0 ??_ETCinEvent_TriggerIObject@@UAEPAXI@Z // FUNCTION: SHH360 0x826b4828
// FUNCTION: SHH 0x107473f0 ??_ETCinEvent_TriggerDepthOfField@@UAEPAXI@Z // FUNCTION: SHH360 0x826b4a40
// FUNCTION: SHH 0x10747ea0 ??$Res_DeserializeBinary@UTCinEventTree@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x826b7648
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TCinEventTree>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10748040 ??$XML_DeserializeDelegate@UTCinEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCinEventTree@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b3208
// FUNCTION: SHH 0x107483d0 ??$Res_DeserializeText@UTCinEventTree@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b7a20
template void* TXMLDataLoader::Res_DeserializeText<TCinEventTree>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10748590 ??$XML_SerializeBinaryOnlyIfNeeded@UTCinEventTree@@@TXMLDataLoader@@SAXAAUTCinEventTree@@ABUTFileName@@I@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b7748
// FUNCTION: SHH 0x10748b40 ??$XML_DeserializeBinary@UTCinEventTree@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCinEventTree@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826b7320
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TCinEventTree>(TCinEventTree&, TArchive&);
// FUNCTION: SHH 0x10748d90 ??$XML_DeserializeText@UTCinEventTree@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCinEventTree@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b7958
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCinEventTree>(char const*, TCinEventTree&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10748ec0 ??$XML_SerializeBinary@UTCinEventTree@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCinEventTree@@AAUTArchive@@@Z // FUNCTION: SHH360 0x826b74a8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TCinEventTree>(TCinEventTree&, TArchive&);
// FUNCTION: SHH 0x10749330 ??$Serialize@UTCinEventTree@@@TXMLPropertyFormatter@@AAEXPBDAAUTCinEventTree@@AAUTArchive@@@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b70d8
template void TXMLPropertyFormatter::Serialize<TCinEventTree>(char const*, TCinEventTree&, TArchive&);
// FUNCTION: SHH 0x10749440 ??$XML_DeserializeText@UTCinEventTree@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCinEventTree@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b7588
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCinEventTree>(char const*, TCinEventTree&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10749770 ??$Serialize@UTCinEventTree@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@AAUTArchive@@@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b6f20
template void TXMLPropertyTextStreamWriter::Serialize<TCinEventTree>(TXMLPropertyFormatter&, char const*, TCinEventTree&, TArchive&);
// FUNCTION: SHH 0x107498d0 ??$Deserialize@UTCinEventTree@@@TXMLPropertyFormatter@@AAEXPBDAAUTCinEventTree@@PBUTXMLPropNodeLink@@@Z // Needs the original template body or its instantiating caller. // FUNCTION: SHH360 0x826b71f0
template void TXMLPropertyFormatter::Deserialize<TCinEventTree>(char const*, TCinEventTree&, TXMLPropNodeLink const*);

// FUNCTION: SHH360 0x826b2d20 ?XML_GetName@TCinEvent_LoadMesh@@SAPBDXZ
// FUNCTION: SHH360 0x826b2d40 ?XML_GetName@TCinEvent_LinkInstance@@SAPBDXZ
// FUNCTION: SHH360 0x826b2d50 ?XML_GetName@TCinEvent_LoadFX@@SAPBDXZ
// FUNCTION: SHH360 0x826b2d60 ?XML_GetName@TCinEvent_ControlWeapon@@SAPBDXZ
// FUNCTION: SHH360 0x826b2d80 ?XML_GetName@TCinEvent_GhostObject@@SAPBDXZ
// FUNCTION: SHH360 0x826b2d90 ?XML_GetName@TCinEvent_HideMaterial@@SAPBDXZ
// FUNCTION: SHH360 0x826b2da0 ?XML_GetName@TCinEvent_PlaySound@@SAPBDXZ
// FUNCTION: SHH360 0x826b2db0 ?XML_GetName@TCinEvent_PlayFootStep@@SAPBDXZ
// FUNCTION: SHH360 0x826b2dc0 ?XML_GetName@TCinEvent_TriggerFX@@SAPBDXZ
// FUNCTION: SHH360 0x826b2dd0 ?XML_GetName@TCinEvent_TriggerIObject@@SAPBDXZ
// FUNCTION: SHH360 0x826b2de0 ?XML_GetName@TCinEvent_TriggerHUDMesh@@SAPBDXZ
// FUNCTION: SHH360 0x826b2df0 ?XML_GetName@TCinEvent_GhostPlayer@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e00 ?XML_GetName@TCinEvent_GhostLevelObject@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e10 ?XML_GetName@TCinEvent_LetterBoxControl@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e20 ?XML_GetName@TCinEvent_ShowMaterial@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e30 ?XML_GetName@TCinEvent_TextureSwap@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e40 ?XML_GetName@TCinEvent_ShowSubMesh@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e50 ?XML_GetName@TCinEvent_EnableCulling@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e60 ?XML_GetName@TCinEvent_TriggerFacialSequence@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e70 ?XML_GetName@TCinEvent_SetFacialMood@@SAPBDXZ
// FUNCTION: SHH360 0x826b2e80 ?XML_GetName@TCinEvent_TriggerDepthOfField@@SAPBDXZ
// FUNCTION: SHH360 0x826b2f30 ?GetRTTIName@TCinEventNode@@SAPBDXZ
// FUNCTION: SHH360 0x826b3058 ?Length@?$TArray@PAUTCinEventNode@@@@QBAHXZ
// FUNCTION: SHH360 0x826b3150 ?Begin@?$TArray@PAUTCinEventNode@@@@QAAPAPAUTCinEventNode@@XZ
// FUNCTION: SHH360 0x826b3158 ?End@?$TArray@PAUTCinEventNode@@@@QAAPAPAUTCinEventNode@@XZ
// FUNCTION: SHH360 0x826b31f8 ?Begin@?$TArray@UTCinMeshRenderLink@@@@QAAPAUTCinMeshRenderLink@@XZ
// FUNCTION: SHH360 0x826b3200 ?Begin@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAAPAUTFootstepFrame@TCinEvent_PlayFootStep@@XZ
// FUNCTION: SHH360 0x826b3368 ??$DestroyOpt@PAPAUTCinEventNode@@@detail@opt@@YAXPAPAUTCinEventNode@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826b3370 ?Length@?$TArray@UTCinMeshRenderLink@@@@QBAHXZ
// FUNCTION: SHH360 0x826b3378 ?Length@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QBAHXZ
// FUNCTION: SHH360 0x826b3380 ??$DestroyOpt@PAUTFootstepFrame@TCinEvent_PlayFootStep@@@detail@opt@@YAXPAUTFootstepFrame@TCinEvent_PlayFootStep@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826b3388 ??1TCinMeshRenderLink@@QAA@XZ
// FUNCTION: SHH360 0x826b3390 ?IsPtrType@?$type_utils@PAUTCinEventNode@@@@SA_NXZ
// FUNCTION: SHH360 0x826b3398 ?IsInGlobalHeap@?$type_utils@PAUTCinEventNode@@@@SA_NPBUTCinEventNode@@@Z
// FUNCTION: SHH360 0x826b33c8 ??$Serialize@UTCinEventTree@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x826b33e0 ??$UninitializedCopyOpt@PAPAUTCinEventNode@@PAPAU1@@detail@opt@@YAXPAPAUTCinEventNode@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826b3408 ??$Deserialize@UTCinEventTree@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x826b3420 ??$Deserialize@UTCinEventTree@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x826b3438 ??$Deserialize@UTCinEventTree@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x826b3450 ??$MoveOpt@PAUTCinEventNode@@@detail@opt@@YAXPAPAUTCinEventNode@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826b3470 ?GetRTTI@TCinEventNode@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b3648 ?GetRTTIName@TCinEvent_LoadFX@@SAPBDXZ
// FUNCTION: SHH360 0x826b36d0 ?GetRTTI@TCinEvent_LoadFX@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b3880 ??0TCinEvent_ControlWeapon@@QAA@XZ
// FUNCTION: SHH360 0x826b38d0 ?GetRTTIName@TCinEvent_ControlWeapon@@SAPBDXZ
// FUNCTION: SHH360 0x826b3900 ??1TCinEvent_ControlWeapon@@UAA@XZ
// FUNCTION: SHH360 0x826b3948 ?GetRTTI@TCinEvent_ControlWeapon@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b3ae8 ??0TCinEvent_TickEvent@@QAA@XZ
// FUNCTION: SHH360 0x826b3b08 ?GetRTTIName@TCinEvent_TickEvent@@SAPBDXZ
// FUNCTION: SHH360 0x826b3b28 ?GetRTTI@TCinEvent_TickEvent@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b3cf8 ?GetRTTIName@TCinEvent_GhostObject@@SAPBDXZ
// FUNCTION: SHH360 0x826b3d28 ??1TCinEvent_GhostObject@@UAA@XZ
// FUNCTION: SHH360 0x826b3d68 ?GetRTTI@TCinEvent_GhostObject@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b3f58 ?GetRTTIName@TCinEvent_HideMaterial@@SAPBDXZ
// FUNCTION: SHH360 0x826b3f88 ??1TCinEvent_HideMaterial@@UAA@XZ
// FUNCTION: SHH360 0x826b3fd0 ?GetRTTI@TCinEvent_HideMaterial@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b41e8 ?GetRTTIName@TCinEvent_PlaySound@@SAPBDXZ
// FUNCTION: SHH360 0x826b4218 ??1TCinEvent_PlaySound@@UAA@XZ
// FUNCTION: SHH360 0x826b4260 ?GetRTTI@TCinEvent_PlaySound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b4460 ?GetRTTIName@TCinEvent_TriggerFX@@SAPBDXZ
// FUNCTION: SHH360 0x826b44e0 ?GetRTTI@TCinEvent_TriggerFX@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b4688 ??0TCinEvent_TriggerIObject@@QAA@XZ
// FUNCTION: SHH360 0x826b46b0 ?GetRTTIName@TCinEvent_TriggerIObject@@SAPBDXZ
// FUNCTION: SHH360 0x826b46e0 ??1TCinEvent_TriggerIObject@@UAA@XZ
// FUNCTION: SHH360 0x826b46f0 ?GetRTTI@TCinEvent_TriggerIObject@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b48c8 ?GetRTTIName@TCinEvent_TriggerDepthOfField@@SAPBDXZ
// FUNCTION: SHH360 0x826b48f8 ??1TCinEvent_TriggerDepthOfField@@UAA@XZ
// FUNCTION: SHH360 0x826b4908 ?GetRTTI@TCinEvent_TriggerDepthOfField@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b4a88 ??A?$TArray@PAUTCinEventNode@@@@QAAAAPAUTCinEventNode@@H@Z
// FUNCTION: SHH360 0x826b4a90 ??$Destroy@PAPAUTCinEventNode@@@opt@@YAXPAPAUTCinEventNode@@0@Z
// FUNCTION: SHH360 0x826b4a98 ?End@?$TArray@UTCinMeshRenderLink@@@@QAAPAUTCinMeshRenderLink@@XZ
// FUNCTION: SHH360 0x826b4ab0 ?End@?$TArray@UTFootstepFrame@TCinEvent_PlayFootStep@@@@QAAPAUTFootstepFrame@TCinEvent_PlayFootStep@@XZ
// FUNCTION: SHH360 0x826b4ac8 ??$Destroy@PAUTFootstepFrame@TCinEvent_PlayFootStep@@@opt@@YAXPAUTFootstepFrame@TCinEvent_PlayFootStep@@0@Z
// FUNCTION: SHH360 0x826b4c40 ??_GTCinMeshRenderLink@@QAAPAXI@Z
// FUNCTION: SHH360 0x826b4c90 ??$UninitializedCopy@PAPAUTCinEventNode@@PAPAU1@@opt@@YAXPAPAUTCinEventNode@@00@Z
// FUNCTION: SHH360 0x826b4d60 ??$Move@PAPAUTCinEventNode@@PAPAU1@@opt@@YAXPAPAUTCinEventNode@@00@Z
// FUNCTION: SHH360 0x826b5718 ??$DestroyOpt@PAUTCinMeshRenderLink@@@detail@opt@@YAXPAUTCinMeshRenderLink@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x826b5910 ??0TCinEventTree@@QAA@XZ
// FUNCTION: SHH360 0x826b5a40 ?GetRTTIName@TCinEvent_PlayFootStep@@SAPBDXZ
// FUNCTION: SHH360 0x826b5ac0 ?GetRTTI@TCinEvent_PlayFootStep@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b6388 ?GetRTTIName@TCinEvent_LoadMesh@@SAPBDXZ
// FUNCTION: SHH360 0x826b63b8 ?GetRTTI@TCinEvent_LoadMesh@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826b6ed8 ??$Serialize@UTCinEventTree@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x826b7010 ??$Serialize@UTCinEventTree@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x826b7058 ??$Deserialize@UTCinEventTree@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCinEventTree@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x826b2c50 static ValidateName
