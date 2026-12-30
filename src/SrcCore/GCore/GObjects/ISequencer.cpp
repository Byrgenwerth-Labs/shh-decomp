// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include <Slayer\standard\TPropertySystem.h>
#include "../../../Slayer/standard/TPropertySystem.h"
#include "ISequencer.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "GO.h"
#include <StdDynArray.hpp>
// include: c:\slayer\PC
static const char* s_szSequencerModes[2] =
{
	"Normal",
	"Single Random Event"
};
static void DrawSequencerLink(ISequencer_x* pFrom, IObject* pTo, TArray<TInstRenderData *>& dList);






INSTANCE_IMPLEMENT(ISequencer_x, IEntity) // FUNCTION: SHH 0x104dab90 // FUNCTION: SHH 0x104daba0 // FUNCTION: SHH 0x104dabb0 // FUNCTION: SHH 0x104dabc0 // FUNCTION: SHH 0x104dabd0 // FUNCTION: SHH360 0x82509710 // FUNCTION: SHH360 0x82509720 // FUNCTION: SHH360 0x82509730 // FUNCTION: SHH360 0x82509738 // FUNCTION: SHH360 0x82509748

ISequencer_x::ISequencer_x() // FUNCTION: SHH 0x104dac10 // FUNCTION: SHH360 0x8250b070
{
	managerFlags |= MANAGERFLAG_UNK8;
	m_timerGroup = 0xf;
	initiated = false;
	pPreservePreviousTrigger = 0;
	m_nMode = 0;




	Sleep_Allow(false);

	IObject::Ghost();

	m_bLoop = false;
}
ISequencer_x::~ISequencer_x() // FUNCTION: SHH 0x104dad20 // FUNCTION: SHH360 0x8250b228
{
}
void ISequencer_x::InitInLevel() // FUNCTION: SHH 0x104dad80 // FUNCTION: SHH360 0x8250b270
{
	Parent::InitInLevel();

	for (int i = 0; i < dReference.Length(); i++)
	{
		dReference[i].pId_safe = dReference[i].pId.GetPtr() ? dReference[i].pId.GetPtr()->id : 0;
		for (int j = 0; j < dReference[i].dObjects.Length(); j++)
		{
			IObject* pObj = dReference[i].dObjects[j].GetPtr();
			if (pObj)
				dReference[i].dObjects_safe.Add(pObj->GetID());
		}
	}



	for (int i = 0; i < dReference.Length() - 1; i++)
	{
		for (int j = i + 1; j < dReference.Length(); j++)
		{
			if (dReference[i].time > dReference[j].time)
			{
				TSeqReference ref = dReference[i];
				dReference[i] = dReference[j];
				dReference[j] = ref;
			}
		}
	}
}

void ISequencer_x::Prop_Serialize() // FUNCTION: SHH 0x104db0d0 // FUNCTION: SHH360 0x8250c478
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_Show(&m_health, false);
	GetClassScriptDef()->Prop_AddDrp("Mode", (unsigned int&)m_nMode, 0, s_szSequencerModes, 2);
	GetClassScriptDef()->Prop_AddBool("Loop", m_bLoop, 0);
	GetClassScriptDef()->Prop_AddGrpList_("Items", dReference, 32, 0, __FILE__, __LINE__);
}

void ISequencer_x::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104db1c0 // FUNCTION: SHH360 0x82509c08
{
	if (!initiated)
		return;

	int nCount = dReference.Length();
	TSeqReference* pRef = dReference.Data();
	elapsedSinceInit += params.elapsed;
	bool bDone = false;

	switch (m_nMode)
	{
	case 0:
		m_pPreviousTrigger = pPreservePreviousTrigger;
		while (iScanArray < nCount && elapsedSinceInit >= pRef[iScanArray].time)
		{
			TriggerSet(iScanArray);
			iScanArray++;
		}
		m_pPreviousTrigger = 0;
		if (iScanArray >= nCount)
		{
			if (m_bLoop)
			{
				elapsedSinceInit = 0.0f;
				iScanArray = 0;
			}
			else
			{
				bDone = true;
			}
		}
		break;

	case 1:
		if (elapsedSinceInit >= dReference[iScanArray].time)
		{
			TriggerSet(iScanArray);
			if (m_bLoop)
			{
				iScanArray = TGO::RandInt(dReference.Length());
				elapsedSinceInit = 0.0f;
			}
			else
			{
				bDone = true;
			}
		}
		break;
	}

	if (bDone)
	{
		initiated = false;
		Ghost();
	}
}

void ISequencer_x::TriggerSet(int iScan) // FUNCTION: SHH 0x104db410 // FUNCTION: SHH360 0x82509d78
{
	TArray<IInstancePtr<IObject> >& dObjects = dReference[iScan].dObjects;
	TArray<int>& dObjects_safe = dReference.At(iScan).dObjects_safe;
	for (int i = 0; i < dObjects_safe.Length(); i++)
	{
		IObject* pObj = TGO::GetObject(dObjects_safe[i], true);
		if (pObj)
			SendTrigger(pObj, dReference[iScan].unTrigger);
	}

	if (dReference[iScan].pId && TGO::GetObject(dReference[iScan].pId_safe, false))
		SendTrigger(dReference[iScan].pId, false);
}

void ISequencer_x::Trigger() // FUNCTION: SHH 0x104db560 // FUNCTION: SHH360 0x82509b58
{
	if (initiated)
		return;

	pPreservePreviousTrigger = m_pPreviousTrigger;
	initiated = true;
	iScanArray = 0;
	elapsedSinceInit = 0.0f;

	if (m_nMode == 1)
	{
		iScanArray = TGO::RandInt(dReference.Length());
	}
}

void ISequencer_x::UnTrigger() // FUNCTION: SHH 0x104db5f0 // FUNCTION: SHH360 0x82509778
{
	initiated = false;
	Ghost();
}








void ISequencer_x::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104db620 // The editor sprite's implicit string temporary awaits byte verification. // FUNCTION: SHH360 0x82509790
{
#ifndef _XBOX
	for (int i = 0; i < dReference.Length(); i++)
	{
		TSeqReference& ref = dReference.At(i);
		for (int j = 0; j < ref.dObjects.Length(); j++)
		{
			DrawSequencerLink(this, ref.dObjects.At(j), dList);
		}
		DrawSequencerLink(this, ref.pId, dList);
	}
	dList.Add(new TInstRenderDataSprite("Sequencer", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
#endif
}
static void DrawSequencerLink(ISequencer_x* pFrom, IObject* pTo, TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104db7f0 static DrawSequencerLink
{
	if (pTo)
	{
		dList.Add(new TInstRenderDataLink(pFrom, pTo, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x104dbe00 ??_GISequencer_x@@UAEPAXI@Z // FUNCTION: SHH360 0x8250bb60
// FUNCTION: SHH 0x104dbe40 ??0TSeqReference@ISequencer_x@@QAE@ABU01@@Z // FUNCTION: SHH360 0x8250abd0
// FUNCTION: SHH 0x104dbf10 ??1TSeqReference@ISequencer_x@@QAE@XZ // FUNCTION: SHH360 0x82509fe0
// FUNCTION: SHH 0x104dbf80 ??4TSeqReference@ISequencer_x@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x8250ac90
// FUNCTION: SHH 0x104dc010 ??0?$TArray@UTSeqReference@ISequencer_x@@@@QAE@XZ // FUNCTION: SHH360 0x82509918
template TArray<ISequencer_x::TSeqReference>::TArray();
// FUNCTION: SHH 0x104dc090 ??1?$TArray@UTSeqReference@ISequencer_x@@@@UAE@XZ // FUNCTION: SHH360 0x8250ad00
template TArray<ISequencer_x::TSeqReference>::~TArray();
// FUNCTION: SHH 0x104dc190 ?OnHeapSwitch@?$TArray@UTSeqReference@ISequencer_x@@@@UAEXXZ // FUNCTION: SHH360 0x82509970
template void TArray<ISequencer_x::TSeqReference>::OnHeapSwitch();
// FUNCTION: SHH 0x104dc1d0 ?OnHeapReset@?$TArray@UTSeqReference@ISequencer_x@@@@UAEXXZ // FUNCTION: SHH360 0x8250ada8
template void TArray<ISequencer_x::TSeqReference>::OnHeapReset();
// FUNCTION: SHH 0x104dc2a0 ??_E?$TArray@UTSeqReference@ISequencer_x@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8250ae40
// FUNCTION: SHH 0x104dc2e0 ?At@?$TArray@UTSeqReference@ISequencer_x@@@@QAEAAUTSeqReference@ISequencer_x@@H@Z // FUNCTION: SHH360 0x825099c8
template ISequencer_x::TSeqReference& TArray<ISequencer_x::TSeqReference>::At(int);
// FUNCTION: SHH 0x104dc3d0 ??$Destroy@PAUTSeqReference@ISequencer_x@@@opt@@YAXPAUTSeqReference@ISequencer_x@@0@Z // FUNCTION: SHH360 0x8250ab28
template void opt::Destroy<ISequencer_x::TSeqReference*>(ISequencer_x::TSeqReference*, ISequencer_x::TSeqReference*);
// FUNCTION: SHH 0x104dc480 ??$Prop_AddGrpList__@UTSeqReference@ISequencer_x@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSeqReference@ISequencer_x@@@@FG0H@Z // FUNCTION: SHH360 0x8250c0e0
// FUNCTION: SHH 0x104dc970 ??1?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAE@XZ // FUNCTION: SHH360 0x8250a550
template TProperty_GroupList<ISequencer_x::TSeqReference>::~TProperty_GroupList();
// FUNCTION: SHH 0x104dc990 ?GetTypeInfo@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8250a790
template TTypeInfoPrim TProperty_GroupList<ISequencer_x::TSeqReference>::GetTypeInfo() const;
// FUNCTION: SHH 0x104dc9c0 ?IsTypeOf@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8250a7c8
template bool TProperty_GroupList<ISequencer_x::TSeqReference>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x104dca40 ?GetParentTypeInfo@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8250a758
template TTypeInfoPrim TProperty_GroupList<ISequencer_x::TSeqReference>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x104dca70 ?GetTypeName@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEPBDXZ // FUNCTION: SHH360 0x8250a5e8
template char const* TProperty_GroupList<ISequencer_x::TSeqReference>::GetTypeName();
// FUNCTION: SHH 0x104dca90 ?NewProperty@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x8250a858
template TProperty* TProperty_GroupList<ISequencer_x::TSeqReference>::NewProperty() const;
// FUNCTION: SHH 0x104dcb70 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x8250a5f8
template void* TProperty_GroupList<ISequencer_x::TSeqReference>::GetPropertyDataPtrForItem(void* const, short) const;
// FUNCTION: SHH 0x104dcba0 ?GetValue@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAUTSeqReference@ISequencer_x@@QAXF@Z // FUNCTION: SHH360 0x8250a608
template ISequencer_x::TSeqReference* TProperty_GroupList<ISequencer_x::TSeqReference>::GetValue(void* const, short) const;
// FUNCTION: SHH 0x104dcc40 ?SetValue@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEXPAXABQAUTSeqReference@ISequencer_x@@F@Z // FUNCTION: SHH360 0x8250ae90
template void TProperty_GroupList<ISequencer_x::TSeqReference>::SetValue(void*, ISequencer_x::TSeqReference* const&, short);
// FUNCTION: SHH 0x104dcd70 ?SerializeList@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x8250c2e8
template void TProperty_GroupList<ISequencer_x::TSeqReference>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104dcee0 ?SerializeItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8250a6a0
template void TProperty_GroupList<ISequencer_x::TSeqReference>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104dcf40 ?ConstrainItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x8250a710
template void TProperty_GroupList<ISequencer_x::TSeqReference>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x104dcf80 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x8250ab58
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::NewProperty() const;
// FUNCTION: SHH 0x104dd030 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // FUNCTION: SHH360 0x8250c3e8
template int TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x104dd130 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // FUNCTION: SHH360 0x8250bbc8
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x104dd170 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // FUNCTION: SHH360 0x8250a0b0
template int TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::GetListLength(void* const) const;
// FUNCTION: SHH 0x104dd1b0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x8250a0e0
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x104dd210 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x8250a140
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104dd290 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // FUNCTION: SHH360 0x8250a178
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::Constrain(void*, short);
// FUNCTION: SHH 0x104dd340 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTSeqReference@ISequencer_x@@@@QAX@Z // FUNCTION: SHH360 0x8250a218
template TArray<ISequencer_x::TSeqReference>& TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::GetList(void* const) const;
// FUNCTION: SHH 0x104dd3a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTSeqReference@ISequencer_x@@QAXF@Z // FUNCTION: SHH360 0x8250a298
template ISequencer_x::TSeqReference& TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::GetData(void* const, short) const;
// FUNCTION: SHH 0x104dd460 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x8250a3c0
template bool TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x104dd4e0 ??_G?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8250a8c8
// FUNCTION: SHH 0x104dd520 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // FUNCTION: SHH360 0x8250a470
// FUNCTION: SHH 0x104dd560 ?SetLength@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXHABUTSeqReference@ISequencer_x@@@Z // FUNCTION: SHH360 0x8250bf38
template void TArray<ISequencer_x::TSeqReference>::SetLength(int, ISequencer_x::TSeqReference const&);
// FUNCTION: SHH 0x104dd6a0 ?Add@?$TArray@UTSeqReference@ISequencer_x@@@@QAEHABUTSeqReference@ISequencer_x@@@Z // FUNCTION: SHH360 0x8250bff8
template int TArray<ISequencer_x::TSeqReference>::Add(ISequencer_x::TSeqReference const&);
// FUNCTION: SHH 0x104dd8e0 ?Remove@?$TArray@UTSeqReference@ISequencer_x@@@@QAE_NH@Z // FUNCTION: SHH360 0x8250b9b0
template bool TArray<ISequencer_x::TSeqReference>::Remove(int);
// FUNCTION: SHH 0x104dd950 ??$rtti_cast@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@@@YAPAU?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x8250a350
template TProperty_GroupList<ISequencer_x::TSeqReference>* rtti_cast<TProperty_GroupList<ISequencer_x::TSeqReference> >(TRTTI*);
// FUNCTION: SHH 0x104dd9c0 ?Erase@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXPAUTSeqReference@ISequencer_x@@0@Z // FUNCTION: SHH360 0x8250af48
template void TArray<ISequencer_x::TSeqReference>::Erase(ISequencer_x::TSeqReference*, ISequencer_x::TSeqReference*);
// FUNCTION: SHH 0x104ddab0 ?Expand@?$TArray@UTSeqReference@ISequencer_x@@@@AAEXH@Z // FUNCTION: SHH360 0x8250be90
template void TArray<ISequencer_x::TSeqReference>::Expand(int);
// FUNCTION: SHH 0x104ddb50 ?MoveToNewBuffer@?$TArray@UTSeqReference@ISequencer_x@@@@AAEXXZ // FUNCTION: SHH360 0x8250bcb0
template void TArray<ISequencer_x::TSeqReference>::MoveToNewBuffer();
// FUNCTION: SHH 0x104ddbd0 ?SetAllocLength@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXH@Z // FUNCTION: SHH360 0x8250bd50
template void TArray<ISequencer_x::TSeqReference>::SetAllocLength(int);
// FUNCTION: SHH 0x104ddd40 ?Allocate@?$TArray@UTSeqReference@ISequencer_x@@@@CAPAUTSeqReference@ISequencer_x@@H@Z // FUNCTION: SHH360 0x82509af0
template ISequencer_x::TSeqReference* TArray<ISequencer_x::TSeqReference>::Allocate(int);
// FUNCTION: SHH 0x104ddd90 ??$UninitializedCopy@PAUTSeqReference@ISequencer_x@@PAU12@@opt@@YAXPAUTSeqReference@ISequencer_x@@00@Z // FUNCTION: SHH360 0x8250bc30
// FUNCTION: SHH 0x104dde50 ??$MoveOpt@PAUTSeqReference@ISequencer_x@@PAU12@@detail@opt@@YAXPAUTSeqReference@ISequencer_x@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8250ba68
// FUNCTION: SHH 0x104ddf40 ?CreateInstance@?$TScriptDefTemplate@UISequencer_x@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x825097f0
template IInstance* TScriptDefTemplate<ISequencer_x>::CreateInstance();
// FUNCTION: SHH 0x104de0c0 ?GetTypeInfo@?$TScriptDefTemplate@UISequencer_x@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82509bc8
template TTypeInfoPrim TScriptDefTemplate<ISequencer_x>::GetTypeInfo();
// FUNCTION: SHH 0x104de0f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISequencer_x@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8250b8b8
template IInstance* TScriptDefTemplate<ISequencer_x>::CreateDefaultInstance();
// FUNCTION: SHH 0x104de290 ??_E?$TScriptDefTemplate@UISequencer_x@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825098c8

// FUNCTION: SHH360 0x82509708 ??1?$TScriptDefTemplate@UISequencer_x@@@@UAA@XZ
// FUNCTION: SHH360 0x82509798 ??0?$TScriptDefTemplate@UISequencer_x@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x825097e0 ?GetRTTIName@ISequencer_x@@SAPBDXZ
// FUNCTION: SHH360 0x82509990 ?Length@?$TArray@UTSeqReference@ISequencer_x@@@@QBAHXZ
// FUNCTION: SHH360 0x82509998 ?Data@?$TArray@UTSeqReference@ISequencer_x@@@@QAAPAUTSeqReference@ISequencer_x@@XZ
// FUNCTION: SHH360 0x825099a0 ?Begin@?$TArray@UTSeqReference@ISequencer_x@@@@QAAPAUTSeqReference@ISequencer_x@@XZ
// FUNCTION: SHH360 0x825099a8 ?End@?$TArray@UTSeqReference@ISequencer_x@@@@QAAPAUTSeqReference@ISequencer_x@@XZ
// FUNCTION: SHH360 0x82509ae0 ?IsPtrType@?$type_utils@UTSeqReference@ISequencer_x@@@@SA_NXZ
// FUNCTION: SHH360 0x82509ae8 ?IsInGlobalHeap@?$type_utils@UTSeqReference@ISequencer_x@@@@SA_NABUTSeqReference@ISequencer_x@@@Z
// FUNCTION: SHH360 0x82509b20 ?GetRTTI@ISequencer_x@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82509c00 ??A?$TArray@UTSeqReference@ISequencer_x@@@@QAAAAUTSeqReference@ISequencer_x@@H@Z
// FUNCTION: SHH360 0x8250a018 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x8250a070 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x8250a288 ?GetRTTIName@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@SAPBDXZ
// FUNCTION: SHH360 0x8250a318 ?GetRTTI@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8250a4f0 ??_GTSeqReference@ISequencer_x@@QAAPAXI@Z
// FUNCTION: SHH360 0x8250a5a8 ??0?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x8250a948 ??0?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@QAA@XZ
// FUNCTION: SHH360 0x8250a988 ??$DestroyOpt@PAUTSeqReference@ISequencer_x@@@detail@opt@@YAXPAUTSeqReference@ISequencer_x@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8250b058 ??$placement_new@UTSeqReference@ISequencer_x@@U12@@@YAPAUTSeqReference@ISequencer_x@@PAXABU01@@Z
// FUNCTION: SHH360 0x8250ba18 ??$UninitializedCopyOpt@PAUTSeqReference@ISequencer_x@@PAU12@@detail@opt@@YAXPAUTSeqReference@ISequencer_x@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8250bc80 ??$Move@PAUTSeqReference@ISequencer_x@@PAU12@@opt@@YAXPAUTSeqReference@ISequencer_x@@00@Z
// FUNCTION: SHH360 0x8250c470 ??$Prop_AddGrpList_@UTSeqReference@ISequencer_x@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTSeqReference@ISequencer_x@@@@FG0H@Z

// FUNCTION: SHH360 0x83190a38 static ??__E__s_ISequencer_xScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dead0 static ??__F__s_ISequencer_xScriptDef@@YAXXZ
