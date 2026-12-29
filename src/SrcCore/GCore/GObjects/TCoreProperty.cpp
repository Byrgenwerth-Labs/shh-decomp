#include "TCoreProperty.h"
#include "IInstance.h"
#include "StdHash.h"
#include "InstanceManager.h"





void TCoreProperty_Object::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID) // FUNCTION: SHH 0x103223c0 // FUNCTION: SHH360 0x823ecc20
{
	aRuntimeIDList.Add(_aRuntimeIDList);
	bKeepID = _bKeepID;
}

void TCoreProperty_Object::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x103223f0 // FUNCTION: SHH360 0x823ea968
{
	Parent::InitProperty(pProperty);
	const TCoreProperty_Object* pObjectProperty = static_cast<const TCoreProperty_Object*>(pProperty);
	SetConstraints(pObjectProperty->aRuntimeIDList, pObjectProperty->bKeepID);
}

bool TCoreProperty_Object::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x10322430 // FUNCTION: SHH360 0x823eb3d0
{
	bool bEqual = false;
	if (Parent::Equals(pProperty, bCompareDesc))
	{
		const TCoreProperty_Object* pObjectProperty = static_cast<const TCoreProperty_Object*>(pProperty);

		// BUG: Retail compares the constraint entries when both metadata fields differ.
		if (bKeepID != pObjectProperty->bKeepID && aRuntimeIDList.Length() != pObjectProperty->aRuntimeIDList.Length())
		{
			bEqual = true;
			for (int i = 0, n = aRuntimeIDList.Length(); i < n; ++i)
			{
				if (aRuntimeIDList[i] != pObjectProperty->aRuntimeIDList[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}

	return bEqual;
}


void TCoreProperty_Object::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10322500 // FUNCTION: SHH360 0x823eae20
{
	SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TCoreProperty_Object::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10322590 // FUNCTION: SHH360 0x823eb490
{



	IInstance* pInstance = GetValue(pCurrent, nArrayIndex).GetPtr();
	return pInstance ? TString("%s (ID: %d)", pInstance->m_instanceName.ToCharPtr(), pInstance->GetID()) : TString("{ Undefined }");

}


TString TCoreProperty_Object::GetConstraintsString() const // FUNCTION: SHH 0x103226e0 // FUNCTION: SHH360 0x823eb568
{
	TString strReturn("{");
	bool bFirst = true;

	for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
	{
		TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aRuntimeIDList[ii]);
		if (pScriptDef)
		{
			if (bFirst)
				bFirst = false;
			else
				strReturn += " + ";

			strReturn += pScriptDef->m_szScript;
		}
	}

	strReturn += "} ";
	strReturn += Parent::GetConstraintsString();

	return strReturn;
}




void TCoreProperty_Object::SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x10322870 // FUNCTION: SHH360 0x823ec8a0
{
	TArray<IInstancePtr<IInstance> >& aDataList = GetList(aPropertyDataPtr);
	TArray<int> aIDList;

	if (!aArchive.IsReading())
	{
		for (int i = 0, n = aDataList.Length(); i < n; ++i)
		{
			if (aDataList[i])
			{
				aIDList.Add(aDataList[i]->GetID());
			}
		}
	}

	aArchive << aIDList;
	if (aArchive.IsReading())
	{
		aDataList.Clear();

		for (int i = 0, n = aIDList.Length(); i < n; ++i)
		{
			aDataList.Add(IInstancePtr<IInstance>(aIDList[i]));
		}
	}

}

void TCoreProperty_Object::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x10322a10 // FUNCTION: SHH360 0x823eb6e0
{


	int nID;
	if (!aArchive.IsReading())
	{
		IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex).GetPtr();
		nID = pInstance ? pInstance->GetID() : -1;
	}

	aArchive << nID;
	if (aArchive.IsReading())
	{
		SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nID), nArrayIndex);
	}

}

void TCoreProperty_Object::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x10322b20 // FUNCTION: SHH360 0x823ec728
{
	if (nRefType == 1)
	{
		for (int i = 0, nCount = maxItem ? GetListLength(aPropertyDataPtr) : 1; i < nCount; ++i)
		{







			ASSERT(!bKeepID);
			IInstancePtr<IInstance> pIIOld = GetValue(aPropertyDataPtr, static_cast<short>(i));
			int nNewId = reinterpret_cast<int>(aRefLinkHash.Find(pIIOld.GetInternalData()));
			IInstancePtr<IInstance> pIINew(nNewId);
			SetValue(aPropertyDataPtr, pIINew, static_cast<short>(i));





		}
		UpdateRef(aPropertyDataPtr, 0, 0, nRefType);
	}
}

bool TCoreProperty_Object::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x10322c70 // FUNCTION: SHH360 0x823eae88
{
	bool bReturn = false;

	if (nRefType == 1)
	{
		IInstance* pInstance = reinterpret_cast<IInstance*>(nRef);

		for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
		{
			if (bKeepID ? (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetPtr() == reinterpret_cast<IInstance*>(pInstance->GetID())) : (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetPtr() == pInstance))
			{
				bReturn = true;
				break;
			}
		}
	}

	return bReturn;
}

void TCoreProperty_Object::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x10322e10 // FUNCTION: SHH360 0x823eb7d8
{
	if (nRefType == 1)
	{
		IInstance* pInstanceOld = reinterpret_cast<IInstance*>(nRefOld);
		IInstance* pInstanceNew = reinterpret_cast<IInstance*>(nRefNew);
		int nID = pInstanceOld ? pInstanceOld->GetID() : -1;

		for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
		{
			if (bKeepID ? (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetInternalData() == nID) : (GetValue(aPropertyDataPtr, static_cast<short>(ii)).GetInternalData() == reinterpret_cast<int>(pInstanceOld)))
			{
				if (maxItem)
				{
					bool bDelete = true;
					if (pInstanceNew)
					{
						if (aRuntimeIDList.Length())
						{
							for (int jj = 0, nCount = aRuntimeIDList.Length(); jj < nCount; ++jj)
							{
								if (aRuntimeIDList[jj] == pInstanceNew->GetTypeInfo())
								{
									bDelete = false;
									break;
								}
							}
						}
						else
						{
							bDelete = false;
						}
					}

					if (bDelete)
					{
						RemoveItem(aPropertyDataPtr, static_cast<short>(ii));
						--nTotal;
						--ii;
					}
					else
					{
						SetValue(aPropertyDataPtr, bKeepID ? reinterpret_cast<IInstance*>(pInstanceNew ? pInstanceNew->GetID() : -1) : pInstanceNew, static_cast<short>(ii));
					}
				}
				else
				{
					SetValue(aPropertyDataPtr, bKeepID ? reinterpret_cast<IInstance*>(pInstanceNew ? pInstanceNew->GetID() : -1) : pInstanceNew, -1);
				}
			}
		}
	}
}



void TCoreProperty_Object::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) // FUNCTION: SHH 0x103231d0 // FUNCTION: SHH360 0x823ecb10
{
	if (nRefType == 1)
	{
		for (int i = 0, nCount = maxItem ? GetListLength(aPropertyDataPtr) : 1; i < nCount; ++i)
		{
			aRefArray.Add(reinterpret_cast<unsigned char*>(GetValue(aPropertyDataPtr, static_cast<short>(i)).GetPtr()));
		}
	}
}

void TCoreProperty_Object::ConstrainItem(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x103232b0 // FUNCTION: SHH360 0x823ebab8
{
	IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex);
	if (pInstance)
	{
		int nFound = -1;
		if (aRuntimeIDList.Length())
		{
			for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
			{
				if (aRuntimeIDList[ii] == pInstance->GetTypeInfo())
				{
					nFound = ii;
					break;
				}
			}
		}

		if (nFound == -1)
		{
			SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nFound), nArrayIndex);
		}
	}
}








TCoreProperty_Object* TCorePropertyHandler::Prop_AddInst__(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x103233e0 // FUNCTION: SHH360 0x823ec148
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TCoreProperty_Object aProperty;

	TCoreProperty_Object* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, 0);
	return pProperty;
}
TCoreProperty_Object* TCorePropertyHandler::Prop_AddInstList__(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10323570 // FUNCTION: SHH360 0x823ec270
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TCoreProperty_Object aProperty;

	TCoreProperty_Object* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(reinterpret_cast<TProperty*&>(pProperty), &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// FUNCTION: SHH 0x10324780 ?Clear@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXXZ // FUNCTION: SHH360 0x823ec3f8
// FUNCTION: SHH 0x10324940 ??0iterator@?$THash@PAE@@QAE@PBU1@@Z // FUNCTION: SHH360 0x823ebcf8
// FUNCTION: SHH 0x10324990 ??Eiterator@?$THash@PAE@@QAE?AU01@H@Z // FUNCTION: SHH360 0x823eb1d8
// FUNCTION: SHH 0x10324a00 ??Eiterator@?$THash@PAE@@QAEAAU01@XZ // FUNCTION: SHH360 0x823eac18
// FUNCTION: SHH 0x10324b90 ?Add@?$TArray@PAE@@QAEHABQAE@Z // FUNCTION: SHH360 0x823ec648
// FUNCTION: SHH 0x10324cf0 ?Expand@?$TArray@PAE@@AAEXH@Z // FUNCTION: SHH360 0x823ec510
// FUNCTION: SHH 0x10324d90 ?MoveToNewBuffer@?$TArray@PAE@@AAEXXZ // FUNCTION: SHH360 0x823ebd40
// FUNCTION: SHH 0x10324e40 ?SetAllocLength@?$TArray@PAE@@QAEXH@Z // FUNCTION: SHH360 0x823ebdd0
// FUNCTION: SHH 0x10324ff0 ?Allocate@?$TArray@PAE@@CAPAPAEH@Z // FUNCTION: SHH360 0x823eace0
// FUNCTION: SHH 0x10325040 ?Erase@?$TArray@PAE@@QAEXPAPAE0@Z // FUNCTION: SHH360 0x823eb270

template void TArray<IInstancePtr<IInstance> >::Clear();
template THash<unsigned char*>::iterator::iterator(THash<unsigned char*> const*);
template THash<unsigned char*>::iterator THash<unsigned char*>::iterator::operator++(int);
template THash<unsigned char*>::iterator& THash<unsigned char*>::iterator::operator++();
template int TArray<unsigned char*>::Add(unsigned char* const&);
template void TArray<unsigned char*>::Expand(int);
template void TArray<unsigned char*>::MoveToNewBuffer();
template void TArray<unsigned char*>::SetAllocLength(int);
template unsigned char** TArray<unsigned char*>::Allocate(int);
template void TArray<unsigned char*>::Erase(unsigned char**, unsigned char**);

// FUNCTION: SHH 0x10323fb0 ?GetValue@?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UBE?AU?$IInstancePtr@UIInstance@@@@QAXF@Z // FUNCTION: SHH360 0x823eafb8
template IInstancePtr<IInstance> TPropertyValueTemplate<TCoreProperty_Object, IInstancePtr<IInstance>, TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> > >::GetValue(void* const, short) const;
// FUNCTION: SHH 0x10324140 ?NewProperty@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x823ec3a0
template TProperty* TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::NewProperty() const;
// FUNCTION: SHH 0x10324220 ?AddItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x823ecbb0
template int TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::AddItem(void* const, void* const);
// FUNCTION: SHH 0x103242d0 ?RemoveItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x823ec838
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10324310 ?GetListLength@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEHQAX@Z // FUNCTION: SHH360 0x823eb0d0
template int TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetListLength(void* const) const;
// FUNCTION: SHH 0x10324350 ?SetToDefault@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x823eb100
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x103243f0 ?Serialize@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x823eaa10
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10324470 ?Constrain@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x823eaa48
template void TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::Constrain(void*, short);
// FUNCTION: SHH 0x10324520 ?GetList@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAX@Z // FUNCTION: SHH360 0x823eaae8
template TArray<IInstancePtr<IInstance> >& TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetList(void* const) const;
// FUNCTION: SHH 0x10324580 ?GetData@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$IInstancePtr@UIInstance@@@@QAXF@Z // FUNCTION: SHH360 0x823ebba8
template IInstancePtr<IInstance>& TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::GetData(void* const, short) const;
// FUNCTION: SHH 0x10324640 ?IsEqualItem@?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x823ebc28
template bool TPropertyTemplateBase<TCoreProperty_Object, IInstancePtr<IInstance>, TProperty, IInstancePtr<IInstance> >::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10324840 ?Find@?$THash@PAE@@QAEPAEI@Z // FUNCTION: SHH360 0x823ec5b8
template unsigned char* THash<unsigned char*>::Find(unsigned int);
// FUNCTION: SHH 0x103248d0 ??$rtti_cast@UTCoreProperty_Object@@@@YAPAUTCoreProperty_Object@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x823eb168
template TCoreProperty_Object* rtti_cast<TCoreProperty_Object>(TRTTI*);
// FUNCTION: SHH 0x10324ad0 ?FindItem@?$THash@PAE@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x823ec488
template THash<unsigned char*>::iterator THash<unsigned char*>::FindItem(unsigned int) const;
// FUNCTION: SHH 0x10323e80 ??_ETCoreProperty_Object@@UAEPAXI@Z // FUNCTION: SHH360 0x823ec0e0
// FUNCTION: SHH 0x10323f10 ??1?$TPropertyTemplateValue@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAE@XZ // FUNCTION: SHH360 0x823eb378
// FUNCTION: SHH 0x10323f30 ??_G?$TPropertyTemplateValue@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823eb380
// FUNCTION: SHH 0x10323f70 ??_G?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823eadd0
// FUNCTION: SHH 0x10324740 ??_E?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z // FUNCTION: SHH360 0x823eab58

// FUNCTION: SHH 0x103240f0 ?SetValue@?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEXPAXABU?$IInstancePtr@UIInstance@@@@F@Z // FUNCTION: SHH360 0x823eb088

// FUNCTION: SHH360 0x823ea960 ??1?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAA@XZ
// FUNCTION: SHH360 0x823ea9c0 ??0?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823eaa00 ?GetRTTIName@TCoreProperty_Object@@SAPBDXZ
// FUNCTION: SHH360 0x823eaba8 ??0?$IInstancePtr@UIInstance@@@@QAA@H@Z
// FUNCTION: SHH360 0x823eabb0 ?GetInternalData@?$IInstancePtr@UIInstance@@@@QAAHXZ
// FUNCTION: SHH360 0x823eabb8 ?second@iterator@?$THash@PAE@@QBAAAPAEXZ
// FUNCTION: SHH360 0x823eabc8 ??8iterator@?$THash@PAE@@QBA_NU01@@Z
// FUNCTION: SHH360 0x823eabf8 ??0iterator@?$THash@PAE@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x823eaca8 ?Begin@?$TArray@PAE@@QAAPAPAEXZ
// FUNCTION: SHH360 0x823eacb0 ??0iterator@?$THash@PAE@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x823eacc0 ?IsPtrType@?$type_utils@PAE@@SA_NXZ
// FUNCTION: SHH360 0x823eacc8 ?IsInGlobalHeap@?$type_utils@PAE@@SA_NPBE@Z
// FUNCTION: SHH360 0x823eacd0 ?Length@?$TArray@PAE@@QBAHXZ
// FUNCTION: SHH360 0x823eacd8 ??$DestroyOpt@PAPAE@detail@opt@@YAXPAPAE0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823ead08 ??$UninitializedCopyOpt@PAPAEPAPAE@detail@opt@@YAXPAPAE00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823ead30 ??$MoveOpt@PAE@detail@opt@@YAXPAPAE00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823ead50 ?GetRTTI@TCoreProperty_Object@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ead88 ??0?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@QAA@XZ
// FUNCTION: SHH360 0x823eadc8 ??1?$TPropertyValueTemplate@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAA@XZ
// FUNCTION: SHH360 0x823eb158 ??B?$IInstancePtr@UIInstance@@@@QBAPAUIInstance@@XZ
// FUNCTION: SHH360 0x823eb160 ??C?$IInstancePtr@UIInstance@@@@QBAPAUIInstance@@XZ
// FUNCTION: SHH360 0x823eb228 ?End@?$TArray@PAE@@QAAPAPAEXZ
// FUNCTION: SHH360 0x823eb240 ??$Destroy@PAPAE@opt@@YAXPAPAE0@Z
// FUNCTION: SHH360 0x823eb248 ??$UninitializedCopy@PAPAEPAPAE@opt@@YAXPAPAE00@Z
// FUNCTION: SHH360 0x823eb318 ??$Move@PAPAEPAPAE@opt@@YAXPAPAE00@Z
// FUNCTION: SHH360 0x823eb338 ??0?$TPropertyTemplateValue@UTCoreProperty_Object@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@QAA@XZ
// FUNCTION: SHH360 0x823ec440 ?end@?$THash@PAE@@QBA?AUiterator@1@XZ
