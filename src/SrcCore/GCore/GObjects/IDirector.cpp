// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TPropertySystem.h>
#else
#include "Slayer/standard/TPropertySystem.h"
#endif
// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "IDirector.h"
#include "StdHash.h"
#include "InstanceManager.h"
#include "StdTime.h"
#include "StdString.h"
#include "IObject.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include "GO.h"
#include "StdRTTI.h"
#include "ICutscene.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdMathTrig.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "ICinematicsManager.h"
#include "TInstRenderData.h"
int TDirectorItem::TItemList::ChildIdx(IObject* pObject, const char* pszName) // FUNCTION: SHH 0x10761b90 // FUNCTION: SHH360 0x826cb300
{
	int nReturn = -1;
	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		TDirectorItem* pItem = (*this)[ii];
		if (pItem->GetObject() == pObject && (!pszName || StrCmp(pItem->GetName(), pszName) == 0))
		{
			nReturn = ii;
			break;
		}
	}
#include "GCoreReal.h"
	return nReturn;
}

void TDirectorItem::TItemList::RemoveChild(int nIndex) // FUNCTION: SHH 0x10761c20 // FUNCTION: SHH360 0x826cd318
{
	delete (*this)[nIndex];
	Remove(nIndex);
}

void TDirectorItem::TItemList::Init(TDirectorItem::TItemList& aRuntimeList) // FUNCTION: SHH 0x10761c90 // FUNCTION: SHH360 0x826cd3a0
{
	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		TDirectorItem* pItem = (*this)[ii];

		if (pItem->GetObject())
		{
			aRuntimeList.Add(pItem);
		}
	}

	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		TDirectorItem* pItem = (*this)[ii];

		pItem->Init();
		pItem->GetItemList().Init(aRuntimeList);
	}
}

void TDirectorItem::TItemList::Reorder(TDirectorItem* pItemChild, TDirectorItem* pItemAfter) // FUNCTION: SHH 0x10761d50 // FUNCTION: SHH360 0x826ce8b8
{
#ifdef _XBOX
	RemoveItem(pItemChild);
#else
	Remove(Idx(pItemChild));
#endif
	InsertAtIndex(Idx(pItemAfter) + 1, pItemChild);
}



TDirectorItem::TDirectorItem(IObject* pObject, const char* pszName) // FUNCTION: SHH 0x10761d90 // FUNCTION: SHH360 0x826cccc0
{
	m_pObject = pObject;
	m_strName = pszName;
	m_nCinematicIndex = -1;
	m_pCinematic = 0;

}

TDirectorItem::TDirectorItem(const TDirectorItem& aItem) // FUNCTION: SHH 0x10761e80 // FUNCTION: SHH360 0x826cf3a0
{
	m_pObject = aItem.m_pObject;
	m_strName = aItem.m_strName;
	m_aItemList = aItem.m_aItemList;
	m_nCinematicIndex = -1;
	m_pCinematic = 0;


	Init();
}

TDirectorItem::~TDirectorItem() // FUNCTION: SHH 0x10761f70 // FUNCTION: SHH360 0x826cc950
{
	ClearAndDelete(m_aItemList);
}
void TDirectorItem::Init() // FUNCTION: SHH 0x10761ff0 // FUNCTION: SHH360 0x826cb3f0
{
	if (m_pObject && m_pObject->m_pCinematics)
	{
		m_nCinematicIndex = m_pObject->m_pCinematics->Find(*m_strName);
		ASSERTMSG(-1 != m_nCinematicIndex, TErrorString("IDirector %s could not find cinematic %s, or cinematic is unnamed.", *m_pObject->m_instanceName.ToString(), *m_strName));
		if (m_nCinematicIndex != -1)
			m_pCinematic = m_pObject->m_pCinematics->GetCinematic(m_nCinematicIndex);
	}
}

TCinematic* TDirectorItem::GetCinematic() // FUNCTION: SHH 0x10762180 // FUNCTION: SHH360 0x826cb4e0
{


	TCinematic* pCinematic = 0;

	if (m_pObject)
	{
		if (TGO::RunningEditor())
		{
			if (m_pObject->m_pCinematics)
			{



				pCinematic = m_pObject->m_pCinematics->GetCinematic(m_pObject->m_pCinematics->Find(*m_strName));
			}
		}
		else
			pCinematic = m_pCinematic;
	}
	return pCinematic;
}
void TDirectorItem::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10762240 // FUNCTION: SHH360 0x826ce940
{
	int nID;
	if (!aArchive.IsReading())
	{
		nID = m_pObject ? m_pObject->GetID() : -1;
	}

	aArchive << nID;

	if (aArchive.IsReading())
	{
		m_pObject = IInstancePtr<IObject>(nID);
	}

	aArchive << m_strName;

	if (aArchive.IsReading())
	{
		ClearAndDelete(m_aItemList);
	}

	aArchive << m_aItemList;
}

bool TDirectorItem::UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x10762340 // FUNCTION: SHH360 0x826cd4f8
{
	bool bReturn = false;

	if (nRefType == 1) // ertiInstance
	{


		bReturn = true;






		if (m_pObject.GetPtr() != reinterpret_cast<IObject*>(-1))
		{
			unsigned char* pRef = aRefLinkHash.Find(m_pObject.GetInternalData());







			if (pRef)
			{
				m_pObject = IInstancePtr<IObject>(reinterpret_cast<int>(pRef));
			}
			else
			{
				bReturn = false;
			}
		}
		else
		{
			m_pObject = NULL;
		}
		if (bReturn)
		{
			for (int ii = m_aItemList.Length() - 1; ii >= 0; --ii)
			{
				if (!m_aItemList[ii]->UpdateRefLinks(aRefLinkHash, nRefType))
					m_aItemList.RemoveChild(ii);
			}
		}
	}
	return bReturn;
}

bool TDirectorItem::IsRef(unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x10762470 // FUNCTION: SHH360 0x826cb580
{
	bool bReturn = false;

	if (nRefType == 1) // ertiInstance
	{


		IObject* pObject = reinterpret_cast<IObject*>(nRef);

		if (m_pObject.GetPtr() == pObject)
		{
			bReturn = true;
		}
		else
		{
			for (int ii = 0, nTotal = m_aItemList.Length(); ii < nTotal; ++ii)
			{
				if (m_aItemList[ii]->IsRef(nRef, nRefType))
				{
					bReturn = true;
					break;
				}
			}
		}
	}
	return bReturn;
}

bool TDirectorItem::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x10762520 // FUNCTION: SHH360 0x826cd5d0
{


	bool bReturn = false;





	if (nRefType == 1) // ertiInstance
	{
		bReturn = true;

		IObject* pObjectOld = reinterpret_cast<IObject*>(nRefOld);

		IInstance* pInstanceNew = reinterpret_cast<IInstance*>(nRefNew);

		if (m_pObject && GetObject() == pObjectOld)
		{



			m_pObject = rtti_cast<IObject>(pInstanceNew);

			if (!m_pObject)
			{
				bReturn = false;
			}
		}
		if (bReturn)
		{
			for (int ii = m_aItemList.Length() - 1; ii >= 0; --ii)
			{
				IObject* pChild = m_aItemList[ii]->m_pObject;
				if ((m_pObject && pChild && pObjectOld == pChild && !m_pObject->Hier_IsChild(rtti_cast<IObject>(pInstanceNew))) || !m_aItemList[ii]->UpdateRef(nRefOld, nRefNew, nRefType))
					m_aItemList.RemoveChild(ii);
			}
		}
	}
	return bReturn;
}


void TDirectorItem::AccumulateRef(TArray<unsigned char *>& aRefArray, int nRefType) // FUNCTION: SHH 0x107626f0 // FUNCTION: SHH360 0x826cea50
{
	if (nRefType == 1) // ertiInstance
	{
		if (m_pObject)
		{
			aRefArray.Add(reinterpret_cast<unsigned char*>(m_pObject.GetPtr()));
		}

		for (int ii = 0, nTotal = m_aItemList.Length(); ii < nTotal; ++ii)
		{
			aRefArray.Add(reinterpret_cast<unsigned char*>(m_aItemList[ii]->m_pObject.GetPtr()));
			m_aItemList[ii]->AccumulateRef(aRefArray, nRefType);
		}
	}
}

void TDirectorItem::UpdateCinematicTree() // FUNCTION: SHH 0x107627d0 // FUNCTION: SHH360 0x826cf0a8
{
	if (m_pObject)
	{
		TArray<IInstancePtr<IObject> > aObjectList;

		m_pObject->Hier_GetChildren(aObjectList);



		for (int ii = m_aItemList.Length() - 1; ii >= 0; --ii)
		{







			TDirectorItem* pItem = m_aItemList[ii];

			if (!pItem->m_pObject)
			{
				m_aItemList.RemoveChild(ii);
			}
		}

		if (TCinematics* pCinematics = m_pObject->m_pCinematics)
		{


			if (!m_strName.IsEmpty() && pCinematics->Find(*m_strName) < 0)
			{
				m_strName = "";
			}
		}
	}
	for (int ii = m_aItemList.Length() - 1; ii >= 0; --ii)
	{
		m_aItemList[ii]->UpdateCinematicTree();
	}
}



void TDirectorItem::Run(float fTime) // FUNCTION: SHH 0x107629b0 // FUNCTION: SHH360 0x826cb620
{
	IObject* pObject = m_pObject;
	float fCurrentTime = pObject->Cine_GetTime();
	float fLastEventTime = pObject->Cine_GetLastEventTime();

	if (pObject->m_pCinematics && pObject->m_pCinematics->GetCurrentCinematic() && pObject->m_pCinematics->GetCurrentCinematic()->IsLooping() && fTime >= fLastEventTime)
	{
		fTime = MathWrapFloat(fTime, fLastEventTime);

		if (fTime < fCurrentTime)
		{
			pObject->Cine_Tick(fLastEventTime - fCurrentTime);
			pObject->Cine_SetTime(0.0f);
			fCurrentTime = 0.0f;
		}
	}
	float fElapsed = fTime - fCurrentTime;

	if (fElapsed > 0.0f)
	{
		pObject->Cine_Tick(fElapsed);
	}
	else
	{
		pObject->Cine_SetTime(fTime);
	}
}




TArchive& operator<<(TArchive& aArchive, TDirectorItem*& pItem) // FUNCTION: SHH 0x10762b10 // FUNCTION: SHH360 0x826ccd78
{
	if (aArchive.IsReading())
	{
		pItem = new TDirectorItem(0, "");
	}

	pItem->Serialize(aArchive);

	return aArchive;
}








void TDirectorItemListImpl::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10762bc0 // FUNCTION: SHH360 0x826cebb0
{
	if (aArchive.IsReading())
	{
		ClearAndDelete(*this);
	}


	TArray<TDirectorItem*>& aList = *this;
	aArchive << aList;

}

void TDirectorItemListImpl::UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x10762c10 // FUNCTION: SHH360 0x826cd728
{
	for (int ii = Length() - 1; ii >= 0; --ii)
	{
		TDirectorItem* pItem = (*this)[ii];

		if (!pItem->UpdateRefLinks(aRefLinkHash, nRefType))
		{
			RemoveChild(ii);
		}
	}
}

bool TDirectorItemListImpl::IsRef(unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x10762c80 // FUNCTION: SHH360 0x826cb730
{
	bool bReturn = false;

	for (int ii = 0, nTotal = Length(); ii < nTotal; ++ii)
	{
		if ((*this)[ii]->IsRef(nRef, nRefType))
		{
			bReturn = true;
			break;
		}
	}

	return bReturn;
}

void TDirectorItemListImpl::UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x10762d00 // FUNCTION: SHH360 0x826cd8a8
{
	for (int ii = Length() - 1; ii >= 0; --ii)
	{
		if (!(*this)[ii]->UpdateRef(nRefOld, nRefNew, nRefType))
		{
			RemoveChild(ii);
		}
	}
}

void TDirectorItemListImpl::AccumulateRef(TArray<unsigned char *>& aRefArray, int nRefType) // FUNCTION: SHH 0x10762d80 // FUNCTION: SHH360 0x826cb818
{
	for (int ii = 0, iTotal = Length(); ii < iTotal; ++ii)
	{
		(*this)[ii]->AccumulateRef(aRefArray, nRefType);
	}
}







INSTANCE_IMPLEMENT(IDirector, IStreamedCinematicManager) // FUNCTION: SHH 0x10762de0 // FUNCTION: SHH 0x10762df0 // FUNCTION: SHH 0x10762e00 // FUNCTION: SHH 0x10762e10 // FUNCTION: SHH 0x10762e20 // FUNCTION: SHH360 0x826ca300 // FUNCTION: SHH360 0x826ca310 // FUNCTION: SHH360 0x826ca320 // FUNCTION: SHH360 0x826ca328 // FUNCTION: SHH360 0x826ca338

































IDirector::IDirector() // FUNCTION: SHH 0x10762e60 // FUNCTION: SHH360 0x826cda30
{
	m_bDirectChildren = true;
	m_bElapseToEndNextTick = false;
	m_playIfPlayerIsDead = true;
	m_eStateWhenTriggered = CINESTATE_PLAY;
	m_eStateWhenUntriggered = CINESTATE_STOP;
	m_timerGroup = 18;
	managerFlags |= MANAGERFLAG_UNK8;
	m_endFadeInTime = 0.5f;
	m_endFadeOutTime = 0.5f;
	m_bFadeOnEnd = true;
	m_startFadeInTime = 0.5f;
	m_startFadeOutTime = 0.5f;
	m_bFadeOnStart = false;
	m_bIsFadingOnStart = false;
	m_startFadeColor = TRGBA::Black();
	m_endFadeColor = TRGBA::Black();
	m_numHoldFadeInTicks = 1;
	m_numHoldFadeOutTicks = 1;
	m_fadingInTicks = -1;
	m_bIsFadingOnEnd = false;
	Sleep_Allow(false);
}

IDirector::~IDirector() // FUNCTION: SHH 0x107631e0 // FUNCTION: SHH360 0x826cde98
{
	ClearAndDelete(m_aItemList);
}

bool IDirector::Init() // FUNCTION: SHH 0x107632c0 // FUNCTION: SHH360 0x826cdf08
{
	UpdateCinematicTree();

	m_aRuntimeList.Clear();
	m_aItemList.Init(m_aRuntimeList);

	if (!IStreamedCinematicManager::Init())
		return false;


	if (!m_strCinematicStream.IsEmpty() && !ContainsCameraData())
		m_bFadeOnEnd = false;

	return true;
}





















































#ifndef _XBOX
void IDirector::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10763390
{
	dList.Add(new TInstRenderDataSprite("Director", 32.0f));

	for (int i = 0; i < m_dTriggerWhenDone.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dTriggerWhenDone[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
	IStreamedCinematicManager::SlayEd_QueryDrawInfo(dList);
}
#endif

static const char* s_aszCineStateNames[] = { "CINESTATE_STOP", "CINESTATE_PLAY", "CINESTATE_RESUME" };

void IDirector::Prop_Serialize() // FUNCTION: SHH 0x10763600 // FUNCTION: SHH360 0x826cec68
{
	IStreamedCinematicManager::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Play If Player Is Dead?", m_playIfPlayerIsDead, 0)->SetHelpText("If true, the cinematic will play even if the player is dead");
	GetClassScriptDef()->Prop_AddData("Director Item List", m_aItemList, 2);
	GetClassScriptDef()->Prop_AddBool("Direct Children", m_bDirectChildren, 0)->SetHelpText("If true, all children of the director will have their cinematics started when the director starts, and will be completely under the director's control while the director is running.");
	GetClassScriptDef()->Prop_AddBool("Fade On Start", m_bFadeOnStart, 0)->SetHelpText("Set to true if you want to fade out of the game and back into this cine");
	GetClassScriptDef()->Prop_AddClr("Start Fade Color", m_startFadeColor, 0)->SetHelpText("On Trigger, the color to fade to while the game is running");
	GetClassScriptDef()->Prop_AddFlt("Start Fade Out Time", m_startFadeOutTime, 0, -1e38f, 1e38f)->SetHelpText("On Trigger, the time it takes to reach the solid color");
	GetClassScriptDef()->Prop_AddInt("Hold Fade In Ticks", m_numHoldFadeInTicks, 0, 0, 0x7fffffff)->SetHelpText("On Trigger, the number of frames to hold the solid color");
	GetClassScriptDef()->Prop_AddFlt("Start Fade In Time", m_startFadeInTime, 0, -1e38f, 1e38f)->SetHelpText("On Trigger, once the solid color is done being held, the time it takes to fade into the cine");
	GetClassScriptDef()->Prop_AddBool("Fade On End", m_bFadeOnEnd, 0)->SetHelpText("Set to true if you want to fade out from the cine back into the game");
	GetClassScriptDef()->Prop_AddClr("End Fade Color", m_endFadeColor, 0)->SetHelpText("The color to fade to while the cine is ending");
	GetClassScriptDef()->Prop_AddFlt("End Fade Out Time", m_endFadeOutTime, 0, -1e38f, 1e38f)->SetHelpText("The time it takes to reach the solid color while the cine is ending");
	GetClassScriptDef()->Prop_AddInt("Hold Fade Out Ticks", m_numHoldFadeOutTicks, 0, 0, 0x7fffffff)->SetHelpText("The number of frames to hold the solid color before fading back into the game (We use this to hide ugly frames that are needed to get the player and world back in order before we see the game again)");
	GetClassScriptDef()->Prop_AddFlt("End Fade In Time", m_endFadeInTime, 0, -1e38f, 1e38f)->SetHelpText("Once the solid color is done being held, the time it takes to fade back into the game");
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger When Finished", m_dTriggerWhenDone, 12, 0);
	GetClassScriptDef()->Prop_AddDrp("State When Triggered", *(unsigned int*)&m_eStateWhenTriggered, 0, s_aszCineStateNames, 3);
	GetClassScriptDef()->Prop_AddDrp("State When UnTriggered", *(unsigned int*)&m_eStateWhenUntriggered, 0, s_aszCineStateNames, 3);
}

void IDirector::Trigger() // FUNCTION: SHH 0x10763a20 // FUNCTION: SHH360 0x826ca368
{
	if (!m_playIfPlayerIsDead && TGO::GetPlayer() && TGO::GetPlayer()->m_health.current <= 0.0f)
	{
		Log(TString("IDirector %d cannot play cinematic because player is dead and 'Play If Player Is Dead' property is marked as false", GetID()));
	}


	else if (m_pCinematics)
	{
		if (m_bFadeOnStart)
		{
			m_bIsFadingOnEnd = false;
			m_bIsFadingOnStart = true;
			m_fadingInTicks = m_numHoldFadeInTicks;

			TRGBA fadeColor(m_startFadeColor);
			static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_startFadeInTime, fadeColor);
		}
		else
		{


			CinematicsTrigger(TString(""), false, m_eStateWhenTriggered);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("IDirector triggered but it has no cinematics"));
	}
}
void IDirector::UnTrigger() // FUNCTION: SHH 0x10763cb0 // FUNCTION: SHH360 0x826ca530
{
	IObject::UnTrigger();
	Cine_Play(m_eStateWhenUntriggered, false);
}

void IDirector::StartRunning(TDirectorItem* pItem, float fSplitTime) // FUNCTION: SHH 0x10763ce0 // FUNCTION: SHH360 0x826cb8e0
{
	fSplitTime = MMax(pItem->GetObject()->Cine_GetTime(), fSplitTime);

	pItem->GetObject()->Cine_Select(pItem->m_nCinematicIndex);
	pItem->GetObject()->Cine_SetTime(fSplitTime);
}

void IDirector::StopRunning(TDirectorItem* pItem, float fSplitTime) // FUNCTION: SHH 0x10763d80 // FUNCTION: SHH360 0x826cb950
{
	pItem->Run(fSplitTime);
}

void IDirector::Cine_Tick(float fElapsed) // FUNCTION: SHH 0x10763da0 // FUNCTION: SHH360 0x826cb958
{
	if (m_bDirectChildren)
	{
		TGTickParams aParams;
		aParams.elapsed = fElapsed;

		if (m_bElapseToEndNextTick)
		{
			Pre_ElapseDirector();
			float fEndTime = 0.0f;
			for (int ii = 0, iTotal = m_aRuntimeList.Length(); ii < iTotal; ++ii)
			{
				if (m_aRuntimeList[ii]->GetCinematic())
				{
					float fLastEventTime = m_aRuntimeList[ii]->GetCinematic()->GetLastEventTime();
					fEndTime = (fLastEventTime > fEndTime) ? fLastEventTime : fEndTime;
				}
			}

			if (m_pCinematics->GetCurrentCinematic())
			{
				float fDirectorLastTime = m_pCinematics->GetCurrentCinematic()->GetLastEventTime();
				fEndTime = MMax(MMax(fDirectorLastTime, fEndTime), TTickTime::TicksToTime(GetStreamedCinematicLength()));
			}

			aParams.elapsed = (float)(fEndTime - Cine_GetTime() + GCORE_REAL(1.0));
			m_bElapseToEndNextTick = false;

			if (IStandard->base.pIF->pDynamicParams->bLogCinematics)
			{
				Log(TString("@C IDirector('%s')::Cine_Tick : Beginning elapse...", m_instanceName.ToCharPtr()));
			}
		}

		float fPreviousTime = Cine_GetTime();
		if (m_pCinematics->GetCurrentCinematic()->IsLooping() && fPreviousTime + aParams.elapsed > GetLastEventTime())
		{
			float fFirstHalf = GetLastEventTime() - fPreviousTime;
			IObject::Cine_Tick(fFirstHalf);
			Cine_SetTime(0.0f);
			for (int ii = 0, iTotal = m_aRuntimeList.Length(); ii < iTotal; ++ii)
			{
				m_aRuntimeList[ii]->Run(GetLastEventTime());
				m_aRuntimeList[ii]->Run(0.0f);
			}
			IObject::Cine_Tick(aParams.elapsed - fFirstHalf);
		}
		else
		{
			IObject::Cine_Tick(aParams.elapsed);
		}

		if (Cine_IsPlaying())
		{
			float fTime = Cine_GetTime();
			for (int ii = 0, iTotal = m_aRuntimeList.Length(); ii < iTotal; ++ii)
			{
				m_aRuntimeList[ii]->Run(fTime);
			}
		}
	}
	else
	{
		IObject::Cine_Tick(fElapsed);
	}
}




































































































float IDirector::GetLastEventTime() // FUNCTION: SHH 0x107642c0 (x87 divide operand order) // FUNCTION: SHH360 0x826ca578
{





















	return TTickTime::TicksToTime(GetStreamedCinematicLength());
}

void IDirector::ElapseToEnd() // FUNCTION: SHH 0x107642f0 // FUNCTION: SHH360 0x826ca5d8
{


	m_skipStream = true;

	if (m_bDirectChildren)
	{

		m_bElapseToEndNextTick = true;
	}
	if (m_pStreamingCinToSkipIfSkipped)
		m_pStreamingCinToSkipIfSkipped->m_abortedCinematicByPredecessor = true;
}

void IDirector::Event_CineStart(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x10764340 // FUNCTION: SHH360 0x826cdfd0
{
	if (m_bDirectChildren)
	{

		if (!PlayStreamedCinematic())
		{

			return;
		}
		if (!Cine_IsFinished())
		{
			m_aRuntimeList.Clear();
			m_aItemList.Init(m_aRuntimeList);



			if (ICutscene::GetCurrentSkipMode() == 5) // Elapse Director
			{
				m_bElapseToEndNextTick = true;



				if (IStandard->base.pIF->pDynamicParams->bLogCinematics)
					Log(TString("@C IDirector('%s')::Event_CineStart : Cutscene is elapsing, so we will elapse as well.", m_instanceName.ToCharPtr()));
			}
		}
		float fTime = Cine_GetTime();

		for (int ii = 0, nTotal = m_aRuntimeList.Length(); ii < nTotal; ++ii)
		{
			m_aRuntimeList[ii]->GetObject()->Cine_Play(CINESTATE_DIRECTOR_PLAYING, false);
			StartRunning(m_aRuntimeList[ii], fTime);
		}
	}

	m_isPlaying = true;
	m_played = true;
	IObject::Event_CineStart(cine);
}
void IDirector::Event_CineEnd() // FUNCTION: SHH 0x10764560 // FUNCTION: SHH360 0x826cbd18
{
	if (m_bDirectChildren)
	{
		StopStreamedCinematic(false, false, false);
		float fTime = Cine_GetTime(); // R36: the original reads the time here and never uses it

		if (!IStandard->base.pIF->pRes->IsGameReinitializing())
		{


			for (int ii = 0; ii < m_dTriggerWhenDone.Length(); ++ii)
			{
				SendTrigger(m_dTriggerWhenDone[ii], false);
			}
		}
		for (int ii = 0, nTotal = m_aRuntimeList.Length(); ii < nTotal; ++ii)
		{
			m_aRuntimeList[ii]->GetObject()->Cine_Play(CINESTATE_STOP, false);
		}


		IStreamedCinematicManager::Event_CineEnd();
	}

	m_isPlaying = false;
}

bool IDirector::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x107646a0 // FUNCTION: SHH360 0x826ca608
{
	bool bReturn = false;

	switch (nType)
	{
	case 1003:
	case 1004:
	case 1006:
	case 20001:
	case 20002:
	case 20005:

		bReturn = true;
		break;
	}



	return bReturn;
}

bool IDirector::Cine_IsFinished() // FUNCTION: SHH 0x10764700 // FUNCTION: SHH360 0x826cbe98
{


	bool bReturn = false;

	if (m_bDirectChildren)
	{
		if (!m_pCinematics->GetCurrentCinematic()->IsLooping() && GetLastEventTime() <= Cine_GetTime() && IObject::Cine_IsFinished())
		{
			for (int ii = 0, nTotal = m_aRuntimeList.Length(); ii < nTotal; ++ii)
			{
				StopRunning(m_aRuntimeList[ii], Cine_GetTime());
			}

			bReturn = true;
		}
	}
	else
	{


		bReturn = IObject::Cine_IsFinished();
	}

	return bReturn;
}



float IDirector::Cine_GetLastEventTime() // FUNCTION: SHH 0x10764800 // FUNCTION: SHH360 0x826ca648
{
	return GetLastEventTime();
}


void IDirector::UpdateCinematicTree() // FUNCTION: SHH 0x10764820 // FUNCTION: SHH360 0x826cf2f0
{
	for (int ii = 0, iTotal = m_aItemList.Length(); ii < iTotal; ++ii)
	{
		m_aItemList[ii]->UpdateCinematicTree();
	}
}

TDirectorItem::TItemList& IDirector::GetItemList(TDirectorItem* pItem) // FUNCTION: SHH 0x10764880 // FUNCTION: SHH360 0x826ca658
{
	return pItem ? pItem->GetItemList() : m_aItemList;
}

TDirectorItem* IDirector::AddCinematicItem(TDirectorItem* pItem, const char* pszName, IObject* pObject, TDirectorItem* pItemAfter) // FUNCTION: SHH 0x107648c0 // FUNCTION: SHH360 0x826cef28
{
	TDirectorItem* pReturn = new TDirectorItem(pObject, pszName);
	TDirectorItem::TItemList& aList = GetItemList(pItem);

	aList.InsertAtIndex(aList.Idx(pItemAfter) + 1, pReturn);

	return pReturn;
}

void IDirector::RemoveCinematicItem(TDirectorItem* pItemParent, TDirectorItem* pItem) // FUNCTION: SHH 0x10764980 // FUNCTION: SHH360 0x826ce158
{
	GetItemList(pItemParent).RemoveChild(GetItemList(pItemParent).Idx(pItem));
}

#ifndef _XBOX
void IDirector::SlayEd_Init() // FUNCTION: SHH 0x10763370
{
	UpdateCinematicTree();
}
#endif

void IDirector::Tick(const TGTickParams& params) // FUNCTION: SHH 0x107649d0 // FUNCTION: SHH360 0x826ce1e8
{
	if (m_bFadeOnEnd)
	{
		if (m_isPlaying)
		{
			float fTotalTime = m_pCinematics->GetCurrentCinematic()->GetLastEventTime();
			float fElapsedTime = m_pCinematics->GetCurrentCinematic()->GetTime();

			if (HasCinematic())
			{
				TStreamCinematicStatus status;
				GetPlayInfo(status);
				fTotalTime = status.totalTime;
				fElapsedTime = status.elapsed;
			}

			if (fTotalTime - fElapsedTime <= m_endFadeOutTime && !m_bIsFadingOnEnd && m_pCinematics && !m_pCinematics->IsLooping() && !m_looping)
			{
				TRGBA fadeColor(m_endFadeColor);
				static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeOutTime, fadeColor);
				m_bIsFadingOnEnd = true;
				m_fadingInTicks = m_numHoldFadeOutTicks;
			}
		}

		if (m_bIsFadingOnEnd && m_fadingInTicks >= 0 && !static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading())
		{
			if (m_fadingInTicks == 0)
			{
				TRGBA fadeColor(m_endFadeColor);
				fadeColor.a = 0.0f;
				static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeInTime, fadeColor);
				m_fadingInTicks = -1;
			}
			else
			{
				--m_fadingInTicks;
			}
		}
	}

	if (m_bIsFadingOnStart && m_fadingInTicks >= 0 && !static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading())
	{
		if (m_fadingInTicks == 0)
		{
			TRGBA fadeColor(m_startFadeColor);
			fadeColor.a = 0.0f;
			static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeInTime, fadeColor);
			m_fadingInTicks = -1;
			CinematicsTrigger(TString(""), false, m_eStateWhenTriggered);
			m_bIsFadingOnStart = false;
		}
		else
		{
			--m_fadingInTicks;
		}
	}

	IStreamedCinematicManager::Tick(params);
}

void IDirector::StopStreamedCinematic(bool skipAll, bool allowLoop, bool bDeleting) // FUNCTION: SHH 0x10764fc0 // FUNCTION: SHH360 0x826cbf90
{
	if (m_bFadeOnEnd && HasCinematic() && IsPlaying() && !m_bIsFadingOnEnd && !m_looping && !m_pCinematics->IsLooping() && !m_skipStream)
	{
		TRGBA color(TRGBA::Black());
		if (m_pCinematics && m_pCinematics->GetCurrentCinematic())
		{
			color = m_pCinematics->GetCurrentCinematic()->GetFade(Cine_GetTime());
		}
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(0.0f, color);
		TRGBA fadeColor(m_endFadeColor);
		fadeColor.a = 0.0f;
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeOutTime, fadeColor);
		m_bIsFadingOnEnd = true;
	}
	IStreamedCinematicManager::StopStreamedCinematic(skipAll, allowLoop, bDeleting);
}

// FUNCTION: SHH 0x107662c0 ??0?$TArray@PAUTDirectorItem@@@@QAE@XZ // FUNCTION: SHH360 0x826ca7e0
// FUNCTION: SHH 0x10766340 ??1?$TArray@PAUTDirectorItem@@@@UAE@XZ // FUNCTION: SHH360 0x826cc120
// FUNCTION: SHH 0x10766510 ?Clear@?$TArray@PAUTDirectorItem@@@@QAEXXZ // FUNCTION: SHH360 0x826cc198
// FUNCTION: SHH 0x10766590 ?OnHeapSwitch@?$TArray@PAUTDirectorItem@@@@UAEXXZ // FUNCTION: SHH360 0x826ca838
// FUNCTION: SHH 0x107665d0 ?OnHeapReset@?$TArray@PAUTDirectorItem@@@@UAEXXZ // FUNCTION: SHH360 0x826cc1e0
// FUNCTION: SHH 0x10766690 ?Add@?$TArray@PAUTDirectorItem@@@@QAEHABQAUTDirectorItem@@@Z // FUNCTION: SHH360 0x826cce88
// FUNCTION: SHH 0x107667f0 ?InsertAtIndex@?$TArray@PAUTDirectorItem@@@@QAEXHABQAUTDirectorItem@@@Z // FUNCTION: SHH360 0x826ce5b0
// FUNCTION: SHH 0x107668f0 ?Remove@?$TArray@PAUTDirectorItem@@@@QAE_NH@Z // FUNCTION: SHH360 0x826cca70
// FUNCTION: SHH 0x10766960 ?Idx@?$TArray@PAUTDirectorItem@@@@QBEHABQAUTDirectorItem@@@Z // FUNCTION: SHH360 0x826ca860
// FUNCTION: SHH 0x10766e40 ??_G?$TArray@PAUTDirectorItem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826cc490
// FUNCTION: SHH 0x10767630 ?Reset@?$TArray@PAUTDirectorItem@@@@QAEXXZ // FUNCTION: SHH360 0x826cc5a8
// FUNCTION: SHH 0x107676e0 ?SetLength@?$TArray@PAUTDirectorItem@@@@QAEXHABQAUTDirectorItem@@@Z // FUNCTION: SHH360 0x826cd0d0
// FUNCTION: SHH 0x107677e0 ?At@?$TArray@PAUTDirectorItem@@@@QAEAAPAUTDirectorItem@@H@Z // FUNCTION: SHH360 0x826ca920
// FUNCTION: SHH 0x10767c20 ?Erase@?$TArray@PAUTDirectorItem@@@@QAEXPAPAUTDirectorItem@@0@Z // FUNCTION: SHH360 0x826cc610
// FUNCTION: SHH 0x10767d00 ?Expand@?$TArray@PAUTDirectorItem@@@@AAEXH@Z // FUNCTION: SHH360 0x826ccba0
// FUNCTION: SHH 0x10767da0 ?MoveToNewBuffer@?$TArray@PAUTDirectorItem@@@@AAEXXZ // FUNCTION: SHH360 0x826cc6b8
// FUNCTION: SHH 0x10767f10 ?SetAllocLength@?$TArray@PAUTDirectorItem@@@@QAEXH@Z // FUNCTION: SHH360 0x826cc788
// FUNCTION: SHH 0x107680c0 ?Allocate@?$TArray@PAUTDirectorItem@@@@CAPAPAUTDirectorItem@@H@Z // FUNCTION: SHH360 0x826ca9b0
// FUNCTION: SHH 0x10768110 ??$Add@PBQAUTDirectorItem@@@?$TArray@PAUTDirectorItem@@@@QAEXPBQAUTDirectorItem@@0@Z // FUNCTION: SHH360 0x826cd2d8

template TArray<TDirectorItem*>::TArray();
template TArray<TDirectorItem*>::~TArray();
template void TArray<TDirectorItem*>::Clear();
template void TArray<TDirectorItem*>::OnHeapSwitch();
template void TArray<TDirectorItem*>::OnHeapReset();
template int TArray<TDirectorItem*>::Add(TDirectorItem* const&);
template void TArray<TDirectorItem*>::InsertAtIndex(int, TDirectorItem* const&);
template bool TArray<TDirectorItem*>::Remove(int);
template int TArray<TDirectorItem*>::Idx(TDirectorItem* const&)const ;
template void TArray<TDirectorItem*>::Reset();
template void TArray<TDirectorItem*>::SetLength(int, TDirectorItem* const&);
template TDirectorItem*& TArray<TDirectorItem*>::At(int);
template void TArray<TDirectorItem*>::Erase(TDirectorItem**, TDirectorItem**);
template void TArray<TDirectorItem*>::Expand(int);
template void TArray<TDirectorItem*>::MoveToNewBuffer();
template void TArray<TDirectorItem*>::SetAllocLength(int);
template TDirectorItem** TArray<TDirectorItem*>::Allocate(int);
template void TArray<TDirectorItem*>::Add<TDirectorItem* const*>(TDirectorItem* const*, TDirectorItem* const*);
// FUNCTION: SHH 0x10768150 ?Clear@?$THash@PAUTDirectorItem@@@@QAEXXZ // FUNCTION: SHH360 0x826cb210
template void THash<TDirectorItem*>::Clear();
// FUNCTION: SHH 0x107681f0 ?FreeNode@?$THash@PAUTDirectorItem@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x826caa30
template void THash<TDirectorItem*>::FreeNode(THash<TDirectorItem*>::THashNode*);
// FUNCTION: SHH 0x107678d0 ?Add@?$TArray@PAUTDirectorItem@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x826ce850
template void TArray<TDirectorItem*>::Add(TArray<TDirectorItem*> const&);
// FUNCTION: SHH 0x10766430 ??4?$TArray@PAUTDirectorItem@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x826cefe8
template TArray<TDirectorItem*>& TArray<TDirectorItem*>::operator=(TArray<TDirectorItem*> const&);

// FUNCTION: SHH 0x107669c0 ??$ClearAndDelete@UTItemList@TDirectorItem@@@@YAXAAUTItemList@TDirectorItem@@@Z // FUNCTION: SHH360 0x826cc248
template void ClearAndDelete<TDirectorItem::TItemList>(TDirectorItem::TItemList&);

// FUNCTION: SHH 0x10766bc0 ??$ClearAndDelete@UTDirectorItemListImpl@@@@YAXAAUTDirectorItemListImpl@@@Z // FUNCTION: SHH360 0x826ccf68
template void ClearAndDelete<TDirectorItemListImpl>(TDirectorItemListImpl&);
// FUNCTION: SHH 0x10768280 ?CreateInstance@?$TScriptDefTemplate@UIDirector@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826ca6b8
template IInstance* TScriptDefTemplate<IDirector>::CreateInstance();
// FUNCTION: SHH 0x10768400 ?GetTypeInfo@?$TScriptDefTemplate@UIDirector@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826caad8
template TTypeInfoPrim TScriptDefTemplate<IDirector>::GetTypeInfo();
// FUNCTION: SHH 0x10768430 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDirector@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826ce4b8
template IInstance* TScriptDefTemplate<IDirector>::CreateDefaultInstance();

// FUNCTION: SHH 0x10766ca0 ??$Prop_AddData@UTDirectorItemListImpl@@@TPropertySystem@@QAEPAUTProperty@@PBDAAUTDirectorItemListImpl@@G@Z // FUNCTION: SHH360 0x826cc390
template TProperty* TPropertySystem::Prop_AddData<TDirectorItemListImpl>(const char*, TDirectorItemListImpl&, unsigned short);
// FUNCTION: SHH 0x10766e80 ?GetTypeInfo@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826cc4e0
// FUNCTION: SHH 0x10766eb0 ?IsTypeOf@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826cc518
// FUNCTION: SHH 0x10766f30 ?GetParentTypeInfo@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826caf98
// FUNCTION: SHH 0x10766f60 ?GetTypeName@?$TProperty_Data@UTDirectorItemListImpl@@@@UAEPBDXZ // FUNCTION: SHH360 0x826cab58
// FUNCTION: SHH 0x10766f80 ??1?$TProperty_Data@UTDirectorItemListImpl@@@@UAE@XZ // FUNCTION: SHH360 0x826cafd0
// FUNCTION: SHH 0x10766fb0 ?NewProperty@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x826cafe0
// FUNCTION: SHH 0x10767060 ?GetPropType@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEIXZ // FUNCTION: SHH360 0x826cab68
// FUNCTION: SHH 0x10767080 ?GetPropTypeName@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEPBDXZ // FUNCTION: SHH360 0x826cab70

// FUNCTION: SHH 0x107671a0 ?GetString@?$TProperty_Data@UTDirectorItemListImpl@@@@UBE?AUTString@@QAXF@Z // FUNCTION: SHH360 0x826cac20
// FUNCTION: SHH 0x107671e0 ?GetListLength@?$TProperty_Data@UTDirectorItemListImpl@@@@UBEHQAX@Z // FUNCTION: SHH360 0x826cac58
// FUNCTION: SHH 0x107672f0 ?GetValue@?$TProperty_Data@UTDirectorItemListImpl@@@@MBEAAUTDirectorItemListImpl@@QAXF@Z // FUNCTION: SHH360 0x826cace8
// FUNCTION: SHH 0x10767410 ?Serialize@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x826cad90
// FUNCTION: SHH 0x10767480 ?Constrain@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x826cae10
// FUNCTION: SHH 0x10767490 ?UpdateRefLinks@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXQAXAAU?$THash@PAE@@H@Z // FUNCTION: SHH360 0x826cae18
// FUNCTION: SHH 0x107674e0 ?IsRef@?$TProperty_Data@UTDirectorItemListImpl@@@@MAE_NQAXPAEH@Z // FUNCTION: SHH360 0x826cae78
// FUNCTION: SHH 0x10767530 ?UpdateRef@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXQAXPAE1H@Z // FUNCTION: SHH360 0x826caed8
// FUNCTION: SHH 0x10767590 ?AccumulateRef@?$TProperty_Data@UTDirectorItemListImpl@@@@MAEXQAXAAU?$TArray@PAE@@H@Z // FUNCTION: SHH360 0x826caf28
// FUNCTION: SHH 0x107675e0 ??_G?$TProperty_Data@UTDirectorItemListImpl@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826cb058

// FUNCTION: SHH 0x10765f90 ??1TItemList@TDirectorItem@@UAE@XZ // FUNCTION: SHH360 0x826cc8f8
// FUNCTION: SHH 0x10765fb0 ??_ETItemList@TDirectorItem@@UAEPAXI@Z // FUNCTION: SHH360 0x826cc900
// FUNCTION: SHH 0x10765ff0 ?Played@IStreamedCinematicManager@@UAE_NXZ // FUNCTION: SHH360 0x826cdcb0
// FUNCTION: SHH 0x10766010 ?GetTypeInfo@IDirector@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826cdd98
// FUNCTION: SHH 0x10766040 ?IsTypeOf@IDirector@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826cddd0
// FUNCTION: SHH 0x107660e0 ?IsTypeOf@IStreamedCinematicManager@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x826cdd08
// FUNCTION: SHH 0x10766170 ?GetParentTypeInfo@IDirector@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826cde60
// FUNCTION: SHH 0x107661a0 ?GetTypeName@IDirector@@UAEPBDXZ // FUNCTION: SHH360 0x826cdcb8
// FUNCTION: SHH 0x107661c0 ?IsEditorType@IDirector@@UBE_NXZ // FUNCTION: SHH360 0x826cdcc8
// FUNCTION: SHH 0x107661d0 ??_EIDirector@@UAEPAXI@Z // FUNCTION: SHH360 0x826cec18
// FUNCTION: SHH 0x10766210 ??1TDirectorItemListImpl@@UAE@XZ // FUNCTION: SHH360 0x826cca18
// FUNCTION: SHH 0x10766230 ??1TDirectorItemHash@@QAE@XZ // FUNCTION: SHH360 0x826cce48
// FUNCTION: SHH 0x10766280 ??_ETDirectorItemListImpl@@UAEPAXI@Z // FUNCTION: SHH360 0x826cca20
// FUNCTION: SHH 0x10766aa0 ??$?6PAUTDirectorItem@@@@YAAAUTArchive@@AAU0@AAU?$TArray@PAUTDirectorItem@@@@@Z // FUNCTION: SHH360 0x826ce648
// FUNCTION: SHH 0x10767960 ?Insert@?$TArray@PAUTDirectorItem@@@@QAEPAPAUTDirectorItem@@PAPAU2@ABQAU2@@Z // FUNCTION: SHH360 0x826cd178
// FUNCTION: SHH 0x10767e50 ??$WriteArrayHeader@PAUTDirectorItem@@@detail@@YAXAAUTArchive@@ABU?$TArray@PAUTDirectorItem@@@@@Z // FUNCTION: SHH360 0x826cb0f8
// FUNCTION: SHH 0x107685d0 ??_E?$TScriptDefTemplate@UIDirector@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826ca790

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x826ca2e8 ?GetItemList@TDirectorItem@@QAAAAUTItemList@1@XZ
// FUNCTION: SHH360 0x826ca2f0 ?GetName@TDirectorItem@@QAAPBDXZ
// FUNCTION: SHH360 0x826ca2f8 ??1?$TScriptDefTemplate@UIDirector@@@@UAA@XZ
// FUNCTION: SHH360 0x826ca670 ??0?$TScriptDefTemplate@UIDirector@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826ca858 ?Length@?$TArray@PAUTDirectorItem@@@@QBAHXZ
// FUNCTION: SHH360 0x826ca8a8 ??0?$THash@PAUTDirectorItem@@@@QAA@XZ
// FUNCTION: SHH360 0x826ca8d0 ?IsPtrType@?$type_utils@PAUTDirectorItem@@@@SA_NXZ
// FUNCTION: SHH360 0x826ca8d8 ?IsInGlobalHeap@?$type_utils@PAUTDirectorItem@@@@SA_NPBUTDirectorItem@@@Z
// FUNCTION: SHH360 0x826ca8e0 ?Begin@?$TArray@PAUTDirectorItem@@@@QAAPAPAUTDirectorItem@@XZ
// FUNCTION: SHH360 0x826ca8e8 ?Begin@?$TArray@PAUTDirectorItem@@@@QBAPBQAUTDirectorItem@@XZ
// FUNCTION: SHH360 0x826ca8f0 ?End@?$TArray@PAUTDirectorItem@@@@QAAPAPAUTDirectorItem@@XZ
// FUNCTION: SHH360 0x826ca908 ?End@?$TArray@PAUTDirectorItem@@@@QBAPBQAUTDirectorItem@@XZ
// FUNCTION: SHH360 0x826ca9a8 ?Capacity@?$TArray@PAUTDirectorItem@@@@QBAHXZ
// FUNCTION: SHH360 0x826ca9d8 ??$DestroyOpt@PAPAUTDirectorItem@@@detail@opt@@YAXPAPAUTDirectorItem@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826ca9e0 ??$MoveBackwardsOpt@PAUTDirectorItem@@@detail@opt@@YAXPAPAUTDirectorItem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826caa08 ??$UninitializedCopyOpt@PAPAUTDirectorItem@@PAPAU1@@detail@opt@@YAXPAPAUTDirectorItem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826caab8 ??$MoveOpt@PAUTDirectorItem@@@detail@opt@@YAXPAPAUTDirectorItem@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x826cab10 ??A?$TArray@PAUTDirectorItem@@@@QAAAAPAUTDirectorItem@@H@Z
// FUNCTION: SHH360 0x826cab18 ??0?$TProperty_Data@UTDirectorItemListImpl@@@@QAA@XZ
// FUNCTION: SHH360 0x826caf88 ?GetRTTIName@?$TProperty_Data@UTDirectorItemListImpl@@@@SAPBDXZ
// FUNCTION: SHH360 0x826cb0b8 ?GetRTTI@?$TProperty_Data@UTDirectorItemListImpl@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826cb0f0 ??$Destroy@PAPAUTDirectorItem@@@opt@@YAXPAPAUTDirectorItem@@0@Z
// FUNCTION: SHH360 0x826cb1c0 ??$MoveBackwards@PAPAUTDirectorItem@@PAPAU1@@opt@@YAXPAPAUTDirectorItem@@00@Z
// FUNCTION: SHH360 0x826cb1e8 ??$UninitializedCopy@PAPAUTDirectorItem@@PAPAU1@@opt@@YAXPAPAUTDirectorItem@@00@Z
// FUNCTION: SHH360 0x826cb2d8 ??$Move@PAPAUTDirectorItem@@PAPAU1@@opt@@YAXPAPAUTDirectorItem@@00@Z
// FUNCTION: SHH360 0x826cb2f8 ?GetObject@TDirectorItem@@QAAPAUIObject@@XZ
// FUNCTION: SHH360 0x826cc748 ?Purge@?$THash@PAUTDirectorItem@@@@QAAXXZ
// FUNCTION: SHH360 0x826cc8a0 ??0TItemList@TDirectorItem@@QAA@XZ
// FUNCTION: SHH360 0x826cc9a8 ??0TDirectorItemListImpl@@QAA@XZ
// FUNCTION: SHH360 0x826ccb60 ??1?$THash@PAUTDirectorItem@@@@QAA@XZ
// FUNCTION: SHH360 0x826ccc48 ?Reserve@?$TArray@PAUTDirectorItem@@@@QAAXH@Z
// FUNCTION: SHH360 0x826ccc60 ??_GTDirectorItem@@QAAPAXI@Z
// FUNCTION: SHH360 0x826cce20 ??0TDirectorItemHash@@QAA@XZ
// FUNCTION: SHH360 0x826cdca0 ?GetRTTIName@IStreamedCinematicManager@@SAPBDXZ
// FUNCTION: SHH360 0x826cdcd0 ?GetRTTI@IStreamedCinematicManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826cf078 ??4TItemList@TDirectorItem@@QAAAAU01@ABU01@@Z

// FUNCTION: SHH360 0x832df4a0 static ??__F__s_IDirectorScriptDef@@YAXXZ

// FUNCTION: SHH360 0x831930b0 static ??__E__s_IDirectorScriptDef@@YAXXZ

// FUNCTION: SHH360 0x826ccad0 ?RemoveItem@?$TArray@PAUTDirectorItem@@@@QAA_NABQAUTDirectorItem@@@Z
