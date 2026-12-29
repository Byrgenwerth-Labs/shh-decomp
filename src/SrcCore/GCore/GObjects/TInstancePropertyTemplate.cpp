#include "TInstancePropertyTemplate.h"
#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "GO.h"

static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}


void TInstanceProperty_ResourceString::RemapResource(TString& strData) // FUNCTION: SHH 0x10325130 // FUNCTION: SHH360 0x823f0f00
{
	Parent::RemapResource(strData);
}






































void TInstanceProperty_Instance::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID) // FUNCTION: SHH 0x10325150 // FUNCTION: SHH360 0x823f2658
{
	aRuntimeIDList.Add(_aRuntimeIDList);
	bKeepID = _bKeepID;
}

void TInstanceProperty_Instance::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x10325180 // FUNCTION: SHH360 0x823f0f08
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Instance* pInstanceProperty = static_cast<const TInstanceProperty_Instance*>(pProperty);
	SetConstraints(pInstanceProperty->aRuntimeIDList, pInstanceProperty->bKeepID);
}

bool TInstanceProperty_Instance::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x103251c0 // FUNCTION: SHH360 0x823f1ab0
{


	bool bEqual = false;
	if (Parent::Equals(pProperty, bCompareDesc))
	{
		const TInstanceProperty_Instance* pInstanceProperty = static_cast<const TInstanceProperty_Instance*>(pProperty);
		if (bKeepID == pInstanceProperty->bKeepID)
		{
			if (aRuntimeIDList.Length() == pInstanceProperty->aRuntimeIDList.Length())
			{
				bEqual = true;
				for (int i = 0, n = aRuntimeIDList.Length(); i < n; ++i)
				{
					if (aRuntimeIDList[i] != pInstanceProperty->aRuntimeIDList[i])
					{
						bEqual = false;
						break;
					}
				}
			}
		}
	}
	return bEqual;
}

void TInstanceProperty_Instance::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10325290 // FUNCTION: SHH360 0x823f1668
{
	SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TInstanceProperty_Instance::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10325320 // FUNCTION: SHH360 0x823f1b70
{
	IInstance* pInstance = GetValue(pCurrent, nArrayIndex).GetPtr();
	return pInstance ? TString("%s (ID: %d)", pInstance->m_instanceName.ToCharPtr(), pInstance->GetID()) : TString("{ Undefined }");
}

TString TInstanceProperty_Instance::GetConstraintsString() const // FUNCTION: SHH 0x10325470 // FUNCTION: SHH360 0x823f1c48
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

void TInstanceProperty_Instance::SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x10325600 // FUNCTION: SHH360 0x823f2698
{
	TArray<IInstancePtr<IInstance> >& aInstanceList = GetList(aPropertyDataPtr);
	TArray<int> aIDList;

	if (!aArchive.IsReading())
	{
		for (int ii = 0, nTotal = aInstanceList.Length(); ii < nTotal; ++ii)
		{
			if (aInstanceList[ii])
			{
				aIDList.Add(aInstanceList[ii]->GetID());
			}
		}
	}

	aArchive << aIDList;
	if (aArchive.IsReading())
	{
		aInstanceList.Clear();

		for (int ii = 0, nTotal = aIDList.Length(); ii < nTotal; ++ii)
		{
			aInstanceList.Add(IInstancePtr<IInstance>(aIDList[ii]));
		}
	}
}

void TInstanceProperty_Instance::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x103257a0 // FUNCTION: SHH360 0x823f1dc0
{
	int nID;
	if (!aArchive.IsReading())
	{
		IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex).GetPtr();
		if (pInstance && !aRuntimeIDList.IsEmpty())
		{
			bool bFound = false;
			for (int ii = 0, iTotal = aRuntimeIDList.Length(); ii < iTotal; ++ii)
			{
				if (pInstance->IsTypeOf(aRuntimeIDList[ii]))
				{
					bFound = true;
					break;
				}
			}
			if (!bFound)
			{
				pInstance = 0;
			}
		}
		nID = pInstance ? pInstance->GetID() : -1;
	}

	aArchive << nID;
	if (aArchive.IsReading())
	{
		SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nID), nArrayIndex);
	}
}


















void TInstanceProperty_Instance::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) // FUNCTION: SHH 0x10325950 // FUNCTION: SHH360 0x823f2548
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

bool TInstanceProperty_Instance::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x10325aa0 // FUNCTION: SHH360 0x823f16d0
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

void TInstanceProperty_Instance::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x10325c40 // FUNCTION: SHH360 0x823f1f50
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




void TInstanceProperty_Instance::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) // FUNCTION: SHH 0x10326000 // FUNCTION: SHH360 0x823f2908
{
	if (nRefType == 1)
	{
		for (int i = 0, nCount = maxItem ? GetListLength(aPropertyDataPtr) : 1; i < nCount; ++i)
		{
			aRefArray.Add(reinterpret_cast<unsigned char*>(GetValue(aPropertyDataPtr, static_cast<short>(i)).GetPtr()));
		}
	}
}

void TInstanceProperty_Instance::ConstrainItem(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x103260e0 // FUNCTION: SHH360 0x823f0f60
{
#ifndef _XBOX
	IInstance* pInstance = GetValue(aPropertyDataPtr, nArrayIndex);
	if (pInstance)
	{
		if (aRuntimeIDList.Length())
		{
			int nFound = -1;
			for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
			{
				if (pInstance->IsTypeOf(aRuntimeIDList[ii]))
				{
					nFound = ii;
					break;
				}
			}
			if (nFound == -1)
			{
				Warning(WARNING_LevelDesign, TString("Unable to set %s property to id: %d.  Constraining to default id: -1", pszDesc, pInstance->id));
				SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(nFound), nArrayIndex);
			}
		}
	}
	else if (GetValue(aPropertyDataPtr, nArrayIndex).GetInternalData() != -1)
	{
		Warning(WARNING_LevelDesign, TString("Unable to set %s property to id: %d.  Constraining to default id: -1", pszDesc, GetValue(aPropertyDataPtr, nArrayIndex).GetInternalData()));
		SetValue(aPropertyDataPtr, IInstancePtr<IInstance>(-1), nArrayIndex);
	}
#endif
}


void TInstanceProperty_Class::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList) // FUNCTION: SHH 0x10326440 // FUNCTION: SHH360 0x823f29a8
{
	aRuntimeIDList.Add(_aRuntimeIDList);
}

void TInstanceProperty_Class::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x10326460 // FUNCTION: SHH360 0x823f0f68
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Class* pClassProperty = static_cast<const TInstanceProperty_Class*>(pProperty);
	SetConstraints(pClassProperty->aRuntimeIDList);
}

bool TInstanceProperty_Class::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x103264a0 // FUNCTION: SHH360 0x823f2230
{

	bool bEqual = false;

	if (Parent::Equals(pProperty, bCompareDesc))
	{

		const TInstanceProperty_Class* pClassProperty = static_cast<const TInstanceProperty_Class*>(pProperty);

		// Retail compares the constraint entries when the list lengths differ.
		if (aRuntimeIDList.Length() != pClassProperty->aRuntimeIDList.Length())
		{
			bEqual = true;
			for (int i = 0, n = aRuntimeIDList.Length(); i < n; ++i)
			{
				if (aRuntimeIDList[i] != pClassProperty->aRuntimeIDList[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}
void TInstanceProperty_Class::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10326560 // FUNCTION: SHH360 0x823f1800
{
	TTypeInfoPrim aTypeInfo;

	if (TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(*strValue))
	{
		aTypeInfo = pScriptDef->GetTypeInfo();


	}

	SetValue(aPropertyDataPtr, aTypeInfo, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
TString TInstanceProperty_Class::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x103265f0 // FUNCTION: SHH360 0x823f0fb8
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(GetValue(pCurrent, nArrayIndex));

	return TString(pDef ? pDef->m_szScript : "{ Undefined }");
}

TString TInstanceProperty_Class::GetConstraintsString() const // FUNCTION: SHH 0x10326670 // FUNCTION: SHH360 0x823f22e0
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

void TInstanceProperty_Class::SerializeList(TArchive& aArchive, TArray<TTypeInfoPrim>& aDataArray) // FUNCTION: SHH 0x10326800 // FUNCTION: SHH360 0x823f29b0
{
	if (aArchive.version < 0xa0041)
	{
		TArray<TString> aClassList;
		if (aArchive.IsReading())
		{
			aArchive << aClassList;
			int nTotal = aClassList.Length();
			aDataArray.Clear();
			aDataArray.Reserve(nTotal);
			for (int ii = 0; ii < nTotal; ++ii)
			{
				TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(*aClassList[ii]);
				if (pScriptDef)
				{
					aDataArray.Add(pScriptDef->GetTypeInfo());
				}
			}
		}
		else
		{
			int nTotal = aDataArray.Length();
			aClassList.Reserve(nTotal);
			for (int ii = 0; ii < nTotal; ++ii)
			{
				TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aDataArray[ii]);
				if (pScriptDef)
				{
					aClassList.Add(pScriptDef->m_szScript);
				}
			}
			aArchive << aClassList;
		}
	}
	else
	{
		aArchive << aDataArray;
	}
}

void TInstanceProperty_Class::ConstrainItemData(void* aPropertyDataPtr, TTypeInfoPrim& aTypeInfo) // FUNCTION: SHH 0x103269d0 // FUNCTION: SHH360 0x823f1020
{
#ifndef _XBOX
	if (!aRuntimeIDList.IsEmpty())
	{
		int nFound = -1;
		for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ++ii)
		{
			if (aRuntimeIDList[ii] == aTypeInfo)
			{
				nFound = ii;
				break;
			}
		}
		if (nFound == -1)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to class: %s.  Constraining to default class: %s", pszDesc, aTypeInfo.unk0, aRuntimeIDList[0].unk0));
			aTypeInfo = aRuntimeIDList[0];
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set %s property to class: %s.  Constraining to { Undefined } class", pszDesc, aTypeInfo.unk0));
		aTypeInfo = TTypeInfoPrim();
	}
#endif
}









void TInstanceProperty_Mesh::SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x10326c20 // FUNCTION: SHH360 0x823f1028
{
	GetData(aPropertyDataPtr, nArrayIndex).m_file.SetFile(GetValue(aPropertyDataPtrDefault, nArrayIndex));
}

TString TInstanceProperty_Mesh::GetValue(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x10326cb0 // FUNCTION: SHH360 0x823f1090
{
	TString str;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
		{
			str.SetSimple(GetData(aPropertyDataPtr, nArrayIndex).m_file.GetFilePath(KEEP_EXT));
		}
	}

	return str;
}


void TInstanceProperty_Mesh::SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex) // FUNCTION: SHH 0x10326d80 // FUNCTION: SHH360 0x823f1130
{
	GetData(aPropertyDataPtr, nArrayIndex).m_file.Set(strValue);
}

void TInstanceProperty_Mesh::SerializeList(TArchive& aArchive, TArray<TGMMeshSpec>& aDataArray) // FUNCTION: SHH 0x10326dc0 // FUNCTION: SHH360 0x823f2b88
{
	aArchive << aDataArray;

	if (aArchive.IsReading())
	{
		for (int i = 0, n = aDataArray.Length(); i < n; ++i)
		{
			RemapMesh(aDataArray[i]);
		}
	}
}

void TInstanceProperty_Mesh::SerializeItem(TArchive& aArchive, TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x10326e40 // FUNCTION: SHH360 0x823f1898
{
	aArchive << aMeshSpec;
	if (aArchive.IsReading())
		RemapMesh(aMeshSpec);
}

void TInstanceProperty_Mesh::RemapMesh(TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x10326e90 // FUNCTION: SHH360 0x823f1900
{
	if (IEngine()->Res())
	{
		TString message;
		TFileName originalName;
		TFileName newName;
		aMeshSpec.GetResourceLockName(originalName);
		if (IEngine()->Res()->QueryPath(originalName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, newName) && !newName.Compare(originalName, COMPARE_ALL))
		{
			if (!aMeshSpec.AcceptFileRemap(newName))
			{
				TString strOrig(originalName.GetFilePath(KEEP_EXT));
				TString strNew(newName.GetFilePath(KEEP_EXT));
				Warning(WARNING_Programming, TString("Could not remap mesh file '%s' to '%s', as this remap directory is out of range for this property base directory (%s)", *strOrig, *strNew, aMeshSpec.m_file.GetPath()));
			}
			else if (TGO::RunningEditor())
			{
				TString strOrig(originalName.GetFilePath(KEEP_EXT));
				TString strNew(newName.GetFilePath(KEEP_EXT));
				Log(TString("Mesh file '%s' successfully remapped to '%s'", *strOrig, *strNew));
			}
		}
	}
}










void TInstanceProperty_Mesh::ConstrainItemData(void* aPropertyDataPtr, TGMMeshSpec& aMeshSpec) // FUNCTION: SHH 0x10327260 // FUNCTION: SHH360 0x823f1178
{
	RemapMesh(aMeshSpec);
}





int TInstanceProperty_Sound::GetResourceManagerType() // FUNCTION: SHH 0x10327290 // FUNCTION: SHH360 0x823f1190
{
	return -1;
}






int TInstanceProperty_Music::GetResourceManagerType() // FUNCTION: SHH 0x103272a0 // FUNCTION: SHH360 0x823f1198
{
	return -1;
}





void TInstanceProperty_PathNodeGroups::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x103272b0 // FUNCTION: SHH360 0x823f11a0
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a PathNodeGroup", pszDesc));
}


TString TInstanceProperty_PathNodeGroups::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10327380 // The virtual call and formatted TString result need byte verification. // FUNCTION: SHH360 0x823f1240
{
	return TString("%X", GetValue(pCurrent, nArrayIndex));
}

void TInstanceProperty_PathNodeGroups::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x103273d0 // FUNCTION: SHH360 0x823f12a0
{
}




TFXModAttribute* TInstanceProperty_ModulatorGroup::GetModAttribute(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x103273e0 // FUNCTION: SHH360 0x823f2458
{
	TFXModAttribute* pAttribute = 0;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
		{
			if (maxItem)
			{
				pAttribute = (*static_cast<TArray<TFXModAttribute*>*>(GetPropertyDataPtr(aPropertyDataPtr)))[nArrayIndex];
			}
			else
			{
				pAttribute = static_cast<TFXModAttribute*>(GetPropertyDataPtr(aPropertyDataPtr));
			}
		}
	}

	return pAttribute;
}






void TInstanceProperty_Component::SetConstraints(ESceneComponentType eSceneComponentType) // FUNCTION: SHH 0x10327480 // FUNCTION: SHH360 0x823f12a8
{
	m_eSceneComponentType = eSceneComponentType;
}

void TInstanceProperty_Component::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x103274a0 // FUNCTION: SHH360 0x823f12b0
{
	Parent::InitProperty(pProperty);
	const TInstanceProperty_Component* pComponentProperty = static_cast<const TInstanceProperty_Component*>(pProperty);
	SetConstraints(pComponentProperty->m_eSceneComponentType);
}

bool TInstanceProperty_Component::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x103274e0 // FUNCTION: SHH360 0x823f1300
{

	bool bEqual = false;
	if (Parent::Equals(pProperty, bCompareDesc))
	{
		const TInstanceProperty_Component* pComponentProperty = static_cast<const TInstanceProperty_Component*>(pProperty);
		// Retail compares the scene component types for inequality after the base comparison succeeds.
		bEqual = m_eSceneComponentType != pComponentProperty->m_eSceneComponentType;
	}
	return bEqual;
}

void TInstanceProperty_Component::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x10327530 // FUNCTION: SHH360 0x823f1358
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

TString TInstanceProperty_Component::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x10327580 // FUNCTION: SHH360 0x823f13b0
{
	return GetValue(pCurrent, nArrayIndex);
}

TString TInstanceProperty_Component::GetConstraintsString() const // FUNCTION: SHH 0x103275c0 // FUNCTION: SHH360 0x823f13f0
{
	TString strReturn("{");
	switch (m_eSceneComponentType)
	{
	case esctBound:
		strReturn += "General Bound";
		break;
	case esctSectorBound:
		strReturn += "Sector Bound";
		break;
	case esctSector:
		strReturn += "Sector";
		break;
	case esctPortal:
		strReturn += "Portal";
		break;
	case esctCollision:
		strReturn += "Collision";
		break;
	case esctLight:
		strReturn += "Light";
		break;
	case esctModel:
		strReturn += "Model";
		break;
	default:
		strReturn += "Unknown";
		break;
	}
	strReturn += "} ";
	strReturn += Parent::GetConstraintsString();
	return strReturn;
}

















void TInstanceProperty_Component::SerializeList(TArchive& aArchive, TArray<TString>& aDataArray) // FUNCTION: SHH 0x10327830 // FUNCTION: SHH360 0x823f2b78
{
	aArchive << aDataArray;
}

void TInstanceProperty_Component::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x10327850 // FUNCTION: SHH360 0x823f15d8
{
}








// FUNCTION: SHH 0x10328230 ?Clear@?$TArray@UTTypeInfoPrim@@@@QAEXXZ // FUNCTION: SHH360 0x823f2500
// FUNCTION: SHH 0x103282d0 ?At@?$TArray@PAUTFXModAttribute@@@@QAEAAPAUTFXModAttribute@@H@Z // FUNCTION: SHH360 0x823f15e0

template void TArray<TTypeInfoPrim>::Clear();
template TFXModAttribute*& TArray<TFXModAttribute*>::At(int);

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x823f0ed8 ?AcceptFileRemap@TGMMeshSpec@@QAA_NAAUTFileName@@@Z
// FUNCTION: SHH360 0x823f1a88 ?IsEmpty@?$TArray@UTTypeInfoPrim@@@@QBA_NXZ
// FUNCTION: SHH360 0x823f1aa8 ??A?$TArray@PAUTFXModAttribute@@@@QAAAAPAUTFXModAttribute@@H@Z
