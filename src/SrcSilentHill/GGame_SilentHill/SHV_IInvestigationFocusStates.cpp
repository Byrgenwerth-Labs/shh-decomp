#include "SHV_IInvestigationFocusStates.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_IInvestigationFocus.h"
#include "IPickup.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#undef GetObject








TIDString IInvestigationFocusState_Inspect::m_idsAddToInventoryMsg = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE"); // GLOBAL: SHH 0x11def3a4
TIDString IInvestigationFocusState_Inspect::m_idsAddToInventoryMsg2 = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE_NOBACK"); // GLOBAL: SHH 0x11def38c
TIDString IInvestigationFocusState_Inspect::m_idsBackMsg = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE_BACK"); // GLOBAL: SHH 0x11def398


void IInvestigationFocusState::Init() // FUNCTION: SHH 0x10e74420 // FUNCTION: SHH360 0x82b5dac0
{
	if (m_pObject && m_pFP)
	{
		TMatrix4 mat = m_pObject->Mtx_GetWorld();
		mat.rl = m_pFP->Mtx_GetWorld().rl;
		m_pObject->Mtx_SetWorld(mat, true);
#ifdef _XBOX
		IPickup* pPickup = rtti_cast<IPickup>(m_pObject);
#else
		IPickup* pPickup = rtti_cast<IPickup>(m_pObject.GetPtr());
#endif
		if (pPickup)
			pPickup->SetCanPickup(false);
	}
}
#ifndef _XBOX
void IInvestigationFocusState::SetObject(IObject* pObj) // FUNCTION: SHH 0x10e74510
{
	if (pObj && (pObj->id & 0x40000000))
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pObj);
		if (pWeapon)
		{
			TString strName = pWeapon->m_name;
			TArray<IObject*> dList;
			TProximity prox;
			TGO::List_GetNearObject(dList, prox, IWeapon::GetClassScriptDef(), false, -1, true);
			for (int i = 0; i < dList.Length(); ++i)
			{
				IWeapon* pOther = rtti_cast<IWeapon>(dList[i]);
				if (pOther && pOther != pWeapon && strName == pOther->m_name)
					pObj = pOther;
			}
		}
	}
	m_pObject = pObj;
}
#endif
void IInvestigationFocusState::SendActivateFPTriggers() // FUNCTION: SHH 0x10e74720 // FUNCTION: SHH360 0x82b5d518
{

	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		m_dSuccessActivateFPList.At(i)->Activate();
}

void IInvestigationFocusState::SendDeactivateFPTriggers() // FUNCTION: SHH 0x10e74780 // FUNCTION: SHH360 0x82b5d5d0
{

	bool bDeactivateSelf = false;

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
	{
		if (m_dSuccessDeactivateFPList[i] == m_pFP)
			bDeactivateSelf = true;
		m_dSuccessDeactivateFPList.At(i)->Deactivate();
	}
	if ((m_bDeactivateSelf && !bDeactivateSelf) || (m_dSuccessTriggerList.Length() == 0 && m_dSuccessDeactivateFPList.Length() == 0 && m_dSuccessActivateFPList.Length() == 0))
		m_pFP->Deactivate();
}

void IInvestigationFocusState::SendSuccessTriggers() // FUNCTION: SHH 0x10e74880 // FUNCTION: SHH360 0x82b5d738
{

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		if (m_dSuccessTriggerList.At(i) == m_pFP)
			m_pFP->Trigger();
		else
			m_pFP->SendTrigger(m_dSuccessTriggerList.At(i), false);
}

void IInvestigationFocusState::SendAllTriggers() // FUNCTION: SHH 0x10e74950 // FUNCTION: SHH360 0x82b5d098
{
	SendActivateFPTriggers();
	SendDeactivateFPTriggers();
	SendSuccessTriggers();
}






void IInvestigationFocusState::HighlightAdditionalObjects(float elapsed, const TRGB& color) // FUNCTION: SHH 0x10e74990 // FUNCTION: SHH360 0x82b5e638
{
	if (m_dBlurJitters.Length() != m_dAdditionalHighlightObjects.Length())

		for (int i = 0; i < m_dAdditionalHighlightObjects.Length(); ++i)

			m_dBlurJitters.Add(TBlurJitter());



	for (int i = 0; i < m_dAdditionalHighlightObjects.Length(); ++i)
	{
		TGMMesh* pMesh = m_dAdditionalHighlightObjects.At(i)->Mesh();
		if (pMesh)
		{

			if (!m_dBlurJitters[i].IsRunning())
			{
				m_dBlurJitters[i].Start(pMesh);
				m_dBlurJitters[i].AxisDepth(0.26f);
				if (i > 0)
				{
					TOnOffCycle onOffCycle = m_dBlurJitters[0].BlurOnOff();
					m_dBlurJitters[i].BlurOnOff(onOffCycle);
				}
			}

			m_dBlurJitters[i].Tick(elapsed);
		}
	}

}

void IInvestigationFocusState::Display_InvitationTID() // FUNCTION: SHH 0x10e74c00 // FUNCTION: SHH360 0x82b5d0f8
{
}








void IInvestigationFocusState::Remove_InvitationTID() // FUNCTION: SHH 0x10e74c10 // FUNCTION: SHH360 0x82b5d100
{
}








void IInvestigationFocusState::Remove_AllMessageTIDs() // FUNCTION: SHH 0x10e74c20 // FUNCTION: SHH360 0x82b5d108
{
}

void IInvestigationFocusState::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e74c30
{
	for (int i = 0; i < m_dSuccessActivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(m_pFP, m_dSuccessActivateFPList[i].GetPtr(), TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));

	for (int i = 0; i < m_dSuccessDeactivateFPList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(m_pFP, m_dSuccessDeactivateFPList[i].GetPtr(), TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));

	for (int i = 0; i < m_dSuccessTriggerList.Length(); ++i)
		dList.Add(new TInstRenderDataLink(m_pFP, m_dSuccessTriggerList[i].GetPtr(), TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));

	dList.Add(new TInstRenderDataLink(m_pFP, m_pObject.GetPtr(), TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_pObject.GetPtr());
	if (pWeapon)
		pWeapon->SetCanPickup(false);
}


















void IInvestigationFocusState::ProcessActionDelay(float elapsed) // FUNCTION: SHH 0x10e75490 // FUNCTION: SHH360 0x82b5d110
{
	if (m_fDelayTimer > 0.0 && !m_bDelayPaused)
		m_fDelayTimer -= elapsed;
}



void IInvestigationFocusState::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e754e0 // FUNCTION: SHH360 0x82b5d888
{
	TFocusPointGridLocationMessage* pLocation = rtti_cast<TFocusPointGridLocationMessage>(pMessage);
	if (pLocation)
		m_location = pLocation->m_location;
}

// FUNCTION: SHH 0x10e75e60 ??$rtti_cast@UTFocusPointGridLocationMessage@@@@YAPAUTFocusPointGridLocationMessage@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b5d328

void IInvestigationFocusState::ReplicateTriggerList(TArray<IInstancePtr<IObject> >& dSrcTriggerList) // FUNCTION: SHH 0x10e75530 // FUNCTION: SHH360 0x82b5e498
{
	m_dSuccessTriggerList.Clear();

	for (int i = 0; i < dSrcTriggerList.Length(); ++i)
		m_dSuccessTriggerList.Add(dSrcTriggerList.At(i));
}

#include "SHV_TBlurJitter.h"

bool IInvestigationFocusState::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e75590 // FUNCTION: SHH360 0x82b5d908
{
	if (!aArchive.IsReading())
	{
		int objid = 0;
		if (m_pObject)
			objid = m_pObject->GetID();
		aArchive << objid;
	}
	else
	{
		int objid;
		aArchive << objid;
		m_pObject = TGO::GetObject(objid, true);
	}

	aArchive << m_bDeactivateSelf;
	aArchive << m_location;

	return !aArchive.errorMessage;
}

#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e75c10 ?Add@?$TArray@UTBlurJitter@@@@QAEHABUTBlurJitter@@@Z // FUNCTION: SHH360 0x82b5e568
template int TArray<TBlurJitter>::Add(TBlurJitter const&);
// FUNCTION: SHH 0x10e76050 ?At@?$TArray@UTBlurJitter@@@@QAEAAUTBlurJitter@@H@Z // FUNCTION: SHH360 0x82b5d150
template TBlurJitter& TArray<TBlurJitter>::At(int);
// FUNCTION: SHH 0x10e76150 ?Expand@?$TArray@UTBlurJitter@@@@AAEXH@Z // FUNCTION: SHH360 0x82b5e3f0
template void TArray<TBlurJitter>::Expand(int);
// FUNCTION: SHH 0x10e761f0 ?MoveToNewBuffer@?$TArray@UTBlurJitter@@@@AAEXXZ // FUNCTION: SHH360 0x82b5dc80
template void TArray<TBlurJitter>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e76270 ?SetAllocLength@?$TArray@UTBlurJitter@@@@QAEXH@Z // FUNCTION: SHH360 0x82b5dd20
template void TArray<TBlurJitter>::SetAllocLength(int);
// FUNCTION: SHH 0x10e763e0 ?Allocate@?$TArray@UTBlurJitter@@@@CAPAUTBlurJitter@@H@Z // FUNCTION: SHH360 0x82b5d1e0
template TBlurJitter* TArray<TBlurJitter>::Allocate(int);
// FUNCTION: SHH 0x10e76500 ?Erase@?$TArray@UTBlurJitter@@@@QAEXPAUTBlurJitter@@0@Z // FUNCTION: SHH360 0x82b5d458
template void TArray<TBlurJitter>::Erase(TBlurJitter*, TBlurJitter*);

// FUNCTION: SHH 0x10e75ed0 ??0TBlurJitter@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82b5d398
// FUNCTION: SHH 0x10e76430 ??$UninitializedCopy@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z // FUNCTION: SHH360 0x82b5dbe0
// FUNCTION: SHH 0x10e76610 ??$Move@PAUTBlurJitter@@PAU1@@opt@@YAXPAUTBlurJitter@@00@Z // FUNCTION: SHH360 0x82b5dc30
// FUNCTION: SHH 0x10e766e0 ??4TBlurJitter@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b5d210

// FUNCTION: SHH360 0x82b5d008 ?AxisDepth@TBlurJitter@@QAAXM@Z
// FUNCTION: SHH360 0x82b5d018 ?Start@TBlurJitter@@QAAXPAUTGMMesh@@@Z
// FUNCTION: SHH360 0x82b5d028 ?BlurOnOff@TBlurJitter@@QAAABUTOnOffCycle@@XZ
// FUNCTION: SHH360 0x82b5d030 ?BlurOnOff@TBlurJitter@@QAAXABUTOnOffCycle@@@Z
// FUNCTION: SHH360 0x82b5d140 ?IsPtrType@?$type_utils@UTBlurJitter@@@@SA_NXZ
// FUNCTION: SHH360 0x82b5d148 ?IsInGlobalHeap@?$type_utils@UTBlurJitter@@@@SA_NABUTBlurJitter@@@Z
// FUNCTION: SHH360 0x82b5d2e0 ??A?$TArray@UTBlurJitter@@@@QAAAAUTBlurJitter@@H@Z
// FUNCTION: SHH360 0x82b5d2e8 ??$?8UIInvestigationFocusPoint@@@@YA_NABU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAUIInvestigationFocusPoint@@@Z
// FUNCTION: SHH360 0x82b5d500 ??$placement_new@UTBlurJitter@@U1@@@YAPAUTBlurJitter@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b5da20 ??$UninitializedCopyOpt@PAUTBlurJitter@@PAU1@@detail@opt@@YAXPAUTBlurJitter@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b5da70 ??$MoveOpt@PAUTBlurJitter@@PAU1@@detail@opt@@YAXPAUTBlurJitter@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b5de78 ?SlayEd_QueryDrawInfo@IInvestigationFocusState@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x83198160 static ??__E?m_idsAddToInventoryMsg@IInvestigationFocusState_Inspect@@0UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x831981a0 static ??__E?m_idsAddToInventoryMsg2@IInvestigationFocusState_Inspect@@0UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x831981e0 static ??__E?m_idsBackMsg@IInvestigationFocusState_Inspect@@0UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0a08 static ??__F?m_idsAddToInventoryMsg@IInvestigationFocusState_Inspect@@0UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0a18 static ??__F?m_idsAddToInventoryMsg2@IInvestigationFocusState_Inspect@@0UTIDString@@A@@YAXXZ
// FUNCTION: SHH360 0x832e0a28 static ??__F?m_idsBackMsg@IInvestigationFocusState_Inspect@@0UTIDString@@A@@YAXXZ
