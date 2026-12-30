#include "VariableSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "StdFileName.h"

#include "XMLDataLoader.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

TVariableSystem* TVariableSystem::s_pVariableSystem;

#include "GObjects/GO.h"
#include "GObjects/ICharacter.h"
#include "AITools.h"

#include "../GScriptCore/ScriptAPIDefs.h"























TVariableSystem::TVariableSystem() : m_bDataLoaded(false) // FUNCTION: SHH 0x10257400 // FUNCTION: SHH360 0x8234de68
{


}
TVariableSystem::~TVariableSystem() // FUNCTION: SHH 0x102574e0 // FUNCTION: SHH360 0x8234d280
{


}
void TVariableSystem::Destroy() // FUNCTION: SHH 0x102575f0 // FUNCTION: SHH360 0x8234e840
{
	ClearAllVariables();
}

void TVariableSystem::ClearAllVariables() // FUNCTION: SHH 0x10257610 // FUNCTION: SHH360 0x8234dec0
{

	m_dVariableDefinitions.Clear();


	const TArray<unsigned int>& dKeys = m_dCharacterVariables.EnumerateKeys();
	for (unsigned int i = 0; i < dKeys.Length(); ++i)
	{
		unsigned int hCharacter = dKeys.At(i);

		TMap<unsigned __int64, TVariableDefinition>* pCharMap = 0;

		if (m_dCharacterVariables.Get(hCharacter, pCharMap))
			delete pCharMap;
	}

	m_dCharacterVariables.Clear();
}










void TVariableSystem::PreCache(const char* pFilename) // FUNCTION: SHH 0x10257760 // FUNCTION: SHH360 0x8234b3c0
{

	TFileName fileName;
	if (pFilename)
		fileName.SetFile(pFilename);
	else
		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables.xml"));


	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);
}









bool TVariableSystem::LoadVariableDefinitions(const char* pFilename) // FUNCTION: SHH 0x10257880 // FUNCTION: SHH360 0x82350788
{
	TXMLVariableList variableList;


	TFileName fileName;
	if (pFilename)
		fileName.SetFile(pFilename);
	else

		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables.xml"));



	m_bDataLoaded = false;
	if (TXMLDataLoader::XML_Deserialize("VariableDefinitions", variableList, fileName, true))
	{
		CreateVariableMapFromXMLData(variableList);
		m_bDataLoaded = true;
	}

	return m_bDataLoaded;
}









void TVariableSystem::CreateVariableMapFromXMLData(TXMLVariableList& xmlVarList) // FUNCTION: SHH 0x102579b0 // FUNCTION: SHH360 0x8234f5c8
{
	m_dVariableDefinitions.Clear();

	for (unsigned int i = 0; i < xmlVarList.m_dVariables.Length(); ++i)
	{
		TVariableDefinition& varDef = xmlVarList.m_dVariables[i];
		m_dVariableDefinitions.Add(varDef.m_name.ToUlong(), varDef);
	}
}









bool TVariableSystem::ReloadVariableDefinitions(const char* pFilename) // FUNCTION: SHH 0x10257a70 // FUNCTION: SHH360 0x82350f58
{
	TXMLVariableList variableList;


	TFileName fileName;
	if (pFilename)
		fileName.SetFile(pFilename);
	else

		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables.xml"));



	m_bDataLoaded = false;
	if (TXMLDataLoader::XML_Deserialize("VariableDefinitions", variableList, fileName, true))
	{
		RestoreVariableMapFromXMLData(variableList);
		m_bDataLoaded = true;
	}

	return m_bDataLoaded;
}









void TVariableSystem::RestoreVariableMapFromXMLData(TXMLVariableList& xmlVarList) // FUNCTION: SHH 0x10257ba0 // FUNCTION: SHH360 0x82350878
{
	for (unsigned int i = 0; i < xmlVarList.m_dVariables.Length(); ++i)
	{
		TVariableDefinition& varDef = xmlVarList.m_dVariables.At(i);
		UpdateGlobalVariable(varDef);
	}
}









void TVariableSystem::UpdateGlobalVariable(const TVariableDefinition& varDef) // FUNCTION: SHH 0x10257c00 // FUNCTION: SHH360 0x8234f6d0
{
	ASSERTMSG(varDef.IsValid(), "Invalid variable definition.");



	TVariableDefinition globalVarDef;
	if (!m_dVariableDefinitions.Get(varDef.m_name.ToUlong(), globalVarDef))
	{
		ASSERTMSG(0, TErrorString("The variable %s is not in the definition list.", varDef.m_name.ToCharPtr()));
		return;
	}

	TVariableDefinition varOrig(globalVarDef);
	m_dVariableDefinitions.Set(varDef.m_name.ToUlong(), varDef);



	void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&);
	if (m_dCallbacks.Get(varDef.m_name.ToUlong(), pfnCallback) && pfnCallback)
	{
		pfnCallback(varDef.m_name, 0, varOrig, varDef);
	}



	TIDString scriptName;
	if (m_dScripts.Get(varDef.m_name.ToUlong(), scriptName))
	{
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
		if (pPlayer)
		{
			TScriptData_VarChange varChangeInfo;
			varChangeInfo.pNewVar = &varDef;
			varChangeInfo.pOldVar = &varOrig;
			pPlayer->m_script->Script_ExecuteScript(scriptName, &varChangeInfo);
		}
	}
}








bool TVariableSystem::GetVariableDefinition(const TIDString& idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10257fb0 // FUNCTION: SHH360 0x8234ba90
{
	if (m_dVariableDefinitions.Get(idString.ToUlong(), varDef))
		return true;

	return false;

}

















bool TVariableSystem::GetVariableDefinition(unsigned __int64 idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10258010 // FUNCTION: SHH360 0x8234bae0
{
	if (m_dVariableDefinitions.Get(idString, varDef))
		return true;

	return false;

}










bool TVariableSystem::GetCharacterVariable(unsigned int hCharacter, const TIDString& idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10258040 // FUNCTION: SHH360 0x82350930
{

	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;

	TVariableDefinition globalVarDef;

	if (!m_dVariableDefinitions.Get(idString.ToUlong(), globalVarDef))
	{
		ASSERTMSG(0, TErrorString("The variable %s is not in the definition list.", idString.ToCharPtr()));
		return false;
	}
	ASSERTMSG(!varDef.m_bGlobal, TErrorString("The variable %s is global, but is being associated with a character.", idString.ToCharPtr()));

	if (!m_dCharacterVariables.Get(hCharacter, pCharacterVars))
	{
		CreateCharacterVariableMap(hCharacter);
		SetCharacterVariable(hCharacter, varDef);
		return true;
	}

	if (!pCharacterVars->Get(idString.ToUlong(), varDef))
	{
		SetCharacterVariable(hCharacter, varDef);
	}

	return true;
}





void TVariableSystem::CreateCharacterVariableMap(unsigned int hCharacter) // FUNCTION: SHH 0x102582f0 // FUNCTION: SHH360 0x8234e848
{
	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	bool bExists = m_dCharacterVariables.Get(hCharacter, pCharacterVars);
	ASSERTMSG(!bExists, "The character's variable map already exists.");

	pCharacterVars = new TMap<unsigned __int64, TVariableDefinition>;

	m_dCharacterVariables.Set(hCharacter, pCharacterVars);
}

void TVariableSystem::SetCharacterVariable(unsigned int hCharacter, const TVariableDefinition& varDef) // FUNCTION: SHH 0x10258430 // FUNCTION: SHH360 0x8234f900
{
	ASSERTMSG(varDef.IsValid(), "Invalid variable definition.");
	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	bool bExists = m_dCharacterVariables.Get(hCharacter, pCharacterVars);
	ASSERTMSG(bExists, "The character's variable map doesn't exist.");

	pCharacterVars->Set(varDef.m_name.ToUlong(), varDef);
}



void TVariableSystem::UpdateCharacterVariable(unsigned int hCharacter, const TVariableDefinition& varDef) // FUNCTION: SHH 0x102585b0 // FUNCTION: SHH360 0x82350ae0
{
	TVariableDefinition globalVarDef;
	if (!m_dVariableDefinitions.Get(varDef.m_name.ToUlong(), globalVarDef))
	{
		ASSERTMSG(0, TErrorString("The variable %s is not in the definition list.", varDef.m_name.ToCharPtr()));
		return;
	}
	ASSERTMSG(!varDef.m_bGlobal, TErrorString("The variable %s is global, but is being associated with a character.", varDef.m_name.ToCharPtr()));

	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	if (!m_dCharacterVariables.Get(hCharacter, pCharacterVars))
		CreateCharacterVariableMap(hCharacter);

	TVariableDefinition varOrig;
	TVariableDefinition varNew;
	GetCharacterVariable(hCharacter, varDef.m_name, varOrig);
	SetCharacterVariable(hCharacter, varDef);
	GetCharacterVariable(hCharacter, varDef.m_name, varNew);

	void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&);
	if (m_dCallbacks.Get(varDef.m_name.ToUlong(), pfnCallback) && pfnCallback)
		pfnCallback(varDef.m_name, hCharacter, varOrig, varNew);

	TIDString scriptName;
	if (m_dScripts.Get(varDef.m_name.ToUlong(), scriptName))
	{
		ICharacter* pChar = TAITools::FastCharacterCast(hCharacter);
		if (pChar)
		{
			TScriptData_VarChange varChangeInfo;
			varChangeInfo.pNewVar = &varNew;
			varChangeInfo.pOldVar = &varOrig;
			pChar->m_script->Script_ExecuteScript(scriptName, &varChangeInfo);
		}
	}
}























const TArray<TVariableDefinition>& TVariableSystem::GetDefinitionList() // FUNCTION: SHH 0x102589e0 // FUNCTION: SHH360 0x8234b4c8
{
	return m_dVariableDefinitions.EnumerateData();
}










bool TVariableSystem::SaveVariableDefinitions(const char* pFilename) // FUNCTION: SHH 0x10258a00 // FUNCTION: SHH360 0x82350d70
{
	TXMLVariableList variableList;



	TFileName fileName;
	if (pFilename)
		fileName.SetFile(TString("%s/%s.xml", "GameInfo", pFilename));
	else
		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables_Current.xml"));

	const TArray<TVariableDefinition>& dVariables = GetInstance()->GetDefinitionList();
	for (int i = 0, Count = dVariables.Length(); i < Count; ++i)
		variableList.m_dVariables.Add(dVariables.At(i));




	bool bSuccess = TXMLDataLoader::XML_Serialize("VariableDefinitions", variableList, fileName, 0);

	return bSuccess;
}













void TVariableSystem::RegisterVariableCallback(const TIDString& idString, void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)) // FUNCTION: SHH 0x10258b90 // FUNCTION: SHH360 0x8234fa18
{
	m_dCallbacks.Set(idString.ToUlong(), pfnCallback);
}










void TVariableSystem::RegisterVariableScript(const TIDString& idString, const TIDString& scriptName) // FUNCTION: SHH 0x10258be0 // FUNCTION: SHH360 0x8234fa60
{
	m_dScripts.Set(idString.ToUlong(), scriptName);
}










template <class T>
void IToA(T number, char* pOutputBuffer) // FUNCTION: SHH 0x1025cd00 // FUNCTION: SHH360 0x8234aa08
{
	char* p;
	T n = number;
	char* pEnd = pOutputBuffer;
	*pEnd = '0';
	while (n)
	{
		T s = n / 10;
		T q = s * 10;
		T r = n - q;
		n = s;
		*pEnd = static_cast<char>(r + '0');
		pEnd++;
	}
	*pEnd = '\0';
	p = pOutputBuffer;
	pEnd--;
	while (p < pEnd)
	{
		char tmp = *p;
		*p = *pEnd;
		*pEnd = tmp;
		p++;
		pEnd--;
	}
}











































template <class T>
void AToI(const char* pInputBuffer, T& result) // FUNCTION: SHH 0x1025ce20 // FUNCTION: SHH360 0x8234aa90
{
	const char* p = pInputBuffer;
	while (*p)
	{
		if (*p >= '0' && *p <= '9')
			break;
		p++;
	}
	T sign = 1;
	if (*p == '-')
	{
		sign = static_cast<T>(-1);
		p++;
	}
	else if (*p == '+')
	{
		sign = 1;
		p++;
	}
	result = 0;
	while (*p)
	{
		if (*p >= '0' && *p <= '9')
		{
			result = result * 10 + *p - '0';
		}
		else if (*p != ' ')
		{
			result *= sign;
			return;
		}
		p++;
	}
	result *= sign;
}























































void TVariableSystem::SaveVariablesForRelaunch(TString& SaveData) // FUNCTION: SHH 0x10258c40 // STUB: SHH360 0x8234e918
{
	char szId[256];
	const TArray<TVariableDefinition>& dVariables = GetInstance()->GetDefinitionList();
	for (int i = 0, Count = dVariables.Length(); i < Count; ++i)
	{
		const TVariableDefinition& varDef = dVariables[i];
		if (varDef.m_bGlobal)
		{
			IToA(varDef.m_name.ToUlong(), szId);

			switch (varDef.m_eType)
			{
			case VARTYPE_Bool:
				SaveData.Append(TString("%s%c%d,", szId, ':', varDef.m_bValue));
				Log(TString("TVariableSystem: Saving %s value %s.", *varDef.m_name.ToString(), varDef.m_bValue ? "TRUE" : "FALSE"));
				break;
			case VARTYPE_Int:
				SaveData.Append(TString("%s%c%d,", szId, ':', varDef.m_nValue));
				Log(TString("TVariableSystem: Saving %s value %d.", *varDef.m_name.ToString(), varDef.m_nValue));
				break;
			case VARTYPE_Float:
				SaveData.Append(TString("%s%c%f,", szId, ':', varDef.m_fValue));
				Log(TString("TVariableSystem: Saving %s value %.3f.", *varDef.m_name.ToString(), varDef.m_fValue));
				break;
			case VARTYPE_String:
				SaveData.Append(TString("%s%c%s,", szId, ':', *varDef.m_sValue));
				Log(TString("TVariableSystem: Saving %s value \"%s\".", *varDef.m_name.ToString(), *varDef.m_sValue));
				break;
			case VARTYPE_InstanceID:
				SaveData.Append(TString("%s%c%d,", szId, ':', varDef.m_nInstanceIDValue));
				Log(TString("TVariableSystem: Saving %s value %d.", *varDef.m_name.ToString(), varDef.m_nInstanceIDValue));
				break;
			}
		}
	}
}










































































void TVariableSystem::LoadVariablesFromRelaunch(const TString& SaveData) // FUNCTION: SHH 0x102594d0 // STUB: SHH360 0x8234faa0
{
	if (SaveData.IsEmpty())
		return;

	char szBuffer[256];
	const char* szCur = *SaveData;
	TVariableDefinition def;

	while (szCur)
	{
		const char* pStart = szCur;
		pStart = strpbrk(szCur, "0123456789");
		if (!pStart)
			break;

		const char* pColon = StrChr(szCur, ':');
		if (!pColon)
		{
			Warning(WARNING_Programming, TString("VariableSystem: Variable %s was not saved properly and is missing a '%c'.", pStart, ':'));
			break;
		}

		int len = pColon - pStart;
		StrNCpy(szBuffer, pStart, len);
		szBuffer[len] = '\0';

		unsigned __int64 idString = 0;
		AToI(szBuffer, idString);

		const char* pVal = pColon + 1;
		if (!pVal)
		{
			Warning(WARNING_Programming, TString("VariableSystem: Variable %s was not saved properly and is missing a value.", pStart));
			break;
		}

		const char* pComma = StrChr(szCur, ',');
		if (!pComma)
		{
			StrCpy(szBuffer, pVal);
			szCur = 0;
		}
		else
		{
			len = pComma - pVal;
			StrNCpy(szBuffer, pVal, len);
			szBuffer[len] = '\0';
			szCur = pComma + 1;
		}

		if (GetInstance()->GetVariableDefinition(idString, def))
		{
			switch (def.m_eType)
			{
			case VARTYPE_Bool:
				def.m_bValue = AToI(szBuffer) != 0;
				Log(TString("TVariableSystem: Loading %s value %s.", *def.m_name.ToString(), def.m_bValue ? "TRUE" : "FALSE"));
				break;
			case VARTYPE_Int:
				def.m_nValue = AToI(szBuffer);
				Log(TString("TVariableSystem: Loading %s value %d.", *def.m_name.ToString(), def.m_nValue));
				break;
			case VARTYPE_Float:
				def.m_fValue = AToF(szBuffer);
				Log(TString("TVariableSystem: Loading %s value %.3f.", *def.m_name.ToString(), def.m_fValue));
				break;
			case VARTYPE_String:
				def.m_sValue = szBuffer;
				Log(TString("TVariableSystem: Loading %s value \"%s\".", *def.m_name.ToString(), *def.m_sValue));
				break;
			case VARTYPE_InstanceID:
				def.m_nInstanceIDValue = AToI(szBuffer);
				Log(TString("TVariableSystem: Loading %s value %d.", *def.m_name.ToString(), def.m_nInstanceIDValue));
				break;
			}
			GetInstance()->UpdateGlobalVariable(def);
		}
		else
		{
			Warning(WARNING_Programming, TString("VariableSystem: Variable %s was not found during LoadVariablesFromRelaunch.", pStart));
		}
	}
}















































































































































// Compiler-generated in this object:
// FUNCTION: SHH 0x1025aa50 ??1?$TMap@_KUTVariableDefinition@@@@QAE@XZ // FUNCTION: SHH360 0x8234d210
// FUNCTION: SHH 0x1025aab0 ??1?$TMap@_KP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAE@XZ // FUNCTION: SHH360 0x8234c7c8
// FUNCTION: SHH 0x1025ab10 ??1?$TMap@_KUTIDString@@@@QAE@XZ // FUNCTION: SHH360 0x8234d248

// FUNCTION: SHH 0x1025abe0 ??0TVariableDefinition@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8234a778

// FUNCTION: SHH 0x1025cfd0 ??_G?$TArray@UTVariableDefinition@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8234cac8
// FUNCTION: SHH 0x1025d010 ??4TVariableDefinition@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8234ab70

// FUNCTION: SHH 0x1025d110 ??_G?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8234c090
// FUNCTION: SHH 0x1025faf0 ??_GTVariableDefinition@@QAEPAXI@Z // FUNCTION: SHH360 0x8234b188









// FUNCTION: SHH 0x1025abc0 ??1TXMLVariableList@@QAE@XZ // FUNCTION: SHH360 0x8234d6b0

// FUNCTION: SHH 0x1025acf0 ??0TXMLVariableList@@QAE@XZ // The original caller or body that emits this symbol remains open. // FUNCTION: SHH360 0x8234d360



// FUNCTION: SHH 0x1025b1e0 ?Get@?$TMap@_KUTVariableDefinition@@@@QBE_NAB_KAAUTVariableDefinition@@@Z // FUNCTION: SHH360 0x8234b4d8
template bool TMap<unsigned __int64, TVariableDefinition>::Get(const unsigned __int64&, TVariableDefinition&) const;
// FUNCTION: SHH 0x1025b2a0 ?Set@?$TMap@_KUTVariableDefinition@@@@QAEXAB_KABUTVariableDefinition@@@Z // FUNCTION: SHH360 0x8234ebb8
template void TMap<unsigned __int64, TVariableDefinition>::Set(const unsigned __int64&, const TVariableDefinition&);

// FUNCTION: SHH 0x1025b370 ??0?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAE@XZ // FUNCTION: SHH360 0x8234a910
// FUNCTION: SHH 0x1025b3f0 ??1?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAE@XZ // FUNCTION: SHH360 0x8234bc00
// FUNCTION: SHH 0x1025b4e0 ?OnHeapSwitch@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ // FUNCTION: SHH360 0x8234a968
// FUNCTION: SHH 0x1025b520 ?OnHeapReset@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ // FUNCTION: SHH360 0x8234bc78
// FUNCTION: SHH 0x1025d0d0 ??_G?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEPAXI@Z // FUNCTION: SHH360 0x8234c040
// FUNCTION: SHH 0x1025d150 ?Clear@?$TArray@_K@@QAEXXZ // FUNCTION: SHH360 0x8234c0e0
// FUNCTION: SHH 0x1025f1f0 ?Expand@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXH@Z // FUNCTION: SHH360 0x8234cde0
// FUNCTION: SHH 0x1025f290 ?MoveToNewBuffer@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXXZ // FUNCTION: SHH360 0x8234c1f0
// FUNCTION: SHH 0x1025fed0 ?SetAllocLength@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEXH@Z // FUNCTION: SHH360 0x8234c438
template TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::TArray();
template TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::~TArray();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::OnHeapSwitch();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::OnHeapReset();
template void TArray<unsigned __int64>::Clear();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::Expand(int);
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::MoveToNewBuffer();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::SetAllocLength(int);

// FUNCTION: SHH 0x1025ad20 ??0?$TArray@UTVariableDefinition@@@@QAE@XZ // FUNCTION: SHH360 0x8234a890
template TArray<TVariableDefinition>::TArray();
// FUNCTION: SHH 0x1025ada0 ??1?$TArray@UTVariableDefinition@@@@UAE@XZ // FUNCTION: SHH360 0x8234c928
template TArray<TVariableDefinition>::~TArray();
// FUNCTION: SHH 0x1025aec0 ?OnHeapSwitch@?$TArray@UTVariableDefinition@@@@UAEXXZ // FUNCTION: SHH360 0x8234a8e8
template void TArray<TVariableDefinition>::OnHeapSwitch();
// FUNCTION: SHH 0x1025af00 ?OnHeapReset@?$TArray@UTVariableDefinition@@@@UAEXXZ // FUNCTION: SHH360 0x8234c9c8
template void TArray<TVariableDefinition>::OnHeapReset();
// FUNCTION: SHH 0x1025aff0 ?Add@?$TArray@UTVariableDefinition@@@@QAEHABUTVariableDefinition@@@Z // FUNCTION: SHH360 0x8234e018
template int TArray<TVariableDefinition>::Add(TVariableDefinition const&);
// FUNCTION: SHH 0x1025b900 ??0?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAE@XZ // FUNCTION: SHH360 0x8234a988
template TArray<TMap<unsigned __int64, TVariableDefinition>*>::TArray();
// FUNCTION: SHH 0x1025b980 ??1?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAE@XZ // FUNCTION: SHH360 0x8234be40
template TArray<TMap<unsigned __int64, TVariableDefinition>*>::~TArray();
// FUNCTION: SHH 0x1025ba70 ?OnHeapSwitch@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEXXZ // FUNCTION: SHH360 0x8234a9e0
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::OnHeapSwitch();
// FUNCTION: SHH 0x1025bab0 ?OnHeapReset@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEXXZ // FUNCTION: SHH360 0x8234beb8
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::OnHeapReset();
// FUNCTION: SHH 0x1025d1f0 ?Clear@?$TArray@UTVariableDefinition@@@@QAEXXZ // FUNCTION: SHH360 0x8234cb18
template void TArray<TVariableDefinition>::Clear();
// FUNCTION: SHH 0x1025d2a0 ?At@?$TArray@UTVariableDefinition@@@@QAEAAUTVariableDefinition@@H@Z // FUNCTION: SHH360 0x8234ac68
template TVariableDefinition& TArray<TVariableDefinition>::At(int);
// FUNCTION: SHH 0x1025d390 ?Expand@?$TArray@UTVariableDefinition@@@@AAEXH@Z // FUNCTION: SHH360 0x8234d7f8
template void TArray<TVariableDefinition>::Expand(int);
// FUNCTION: SHH 0x1025d430 ?MoveToNewBuffer@?$TArray@UTVariableDefinition@@@@AAEXXZ // FUNCTION: SHH360 0x8234cba0
template void TArray<TVariableDefinition>::MoveToNewBuffer();
// FUNCTION: SHH 0x1025d610 ?Clear@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXXZ // FUNCTION: SHH360 0x8234c158
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::Clear();
// FUNCTION: SHH 0x1025d690 ?Add@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEHABQAU?$TMap@_KUTVariableDefinition@@@@@Z // FUNCTION: SHH360 0x8234d980
template int TArray<TMap<unsigned __int64, TVariableDefinition>*>::Add(TMap<unsigned __int64, TVariableDefinition>* const&);
// FUNCTION: SHH 0x1025d7f0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z // FUNCTION: SHH360 0x8234ef18
template void TXMLPropertyTextStreamReader::XML_ElementList<TVariableDefinition>(TXMLPropertyFormatter&, char const*, TArray<TVariableDefinition>&, int);
// FUNCTION: SHH 0x1025d9a0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z // FUNCTION: SHH360 0x8234e2e8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TVariableDefinition>(TXMLPropertyFormatter&, char const*, TArray<TVariableDefinition>&, int);
// FUNCTION: SHH 0x1025dae0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z // FUNCTION: SHH360 0x8234d4c8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TVariableDefinition>(TXMLPropertyFormatter&, char const*, TArray<TVariableDefinition>&, int);
// FUNCTION: SHH 0x1025eb80 ??4?$TArray@UTVariableDefinition@@@@QAEAAU0@ABU0@@Z
template TArray<TVariableDefinition>& TArray<TVariableDefinition>::operator=(TArray<TVariableDefinition> const&);
// FUNCTION: SHH 0x1025ec60 ?SetLength@?$TArray@UTVariableDefinition@@@@QAEXHABUTVariableDefinition@@@Z // FUNCTION: SHH360 0x8234db08
template void TArray<TVariableDefinition>::SetLength(int, TVariableDefinition const&);
// FUNCTION: SHH 0x1025eda0 ?SetAllocLength@?$TArray@UTVariableDefinition@@@@QAEXH@Z // FUNCTION: SHH360 0x8234ccc8
template void TArray<TVariableDefinition>::SetAllocLength(int);
// FUNCTION: SHH 0x1025ef00 ?Allocate@?$TArray@UTVariableDefinition@@@@CAPAUTVariableDefinition@@H@Z // FUNCTION: SHH360 0x8234af20
template TVariableDefinition* TArray<TVariableDefinition>::Allocate(int);
// FUNCTION: SHH 0x1025f340 ?At@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEAAPAU?$TMap@_KUTVariableDefinition@@@@H@Z // FUNCTION: SHH360 0x8234b070
template TMap<unsigned __int64, TVariableDefinition>*& TArray<TMap<unsigned __int64, TVariableDefinition>*>::At(int);
// FUNCTION: SHH 0x1025f430 ?At@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QBEABQAU?$TMap@_KUTVariableDefinition@@@@H@Z // FUNCTION: SHH360 0x8234b0f8
template TMap<unsigned __int64, TVariableDefinition>* const& TArray<TMap<unsigned __int64, TVariableDefinition>*>::At(int)const ;
// FUNCTION: SHH 0x1025f520 ?Expand@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@AAEXH@Z // FUNCTION: SHH360 0x8234ce88
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::Expand(int);
// FUNCTION: SHH 0x1025f5c0 ?MoveToNewBuffer@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@AAEXXZ // FUNCTION: SHH360 0x8234c280
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::MoveToNewBuffer();
// FUNCTION: SHH 0x1025fb80 ?Reset@?$TArray@UTVariableDefinition@@@@QAEXXZ
template void TArray<TVariableDefinition>::Reset();
// FUNCTION: SHH 0x1025fc60 ?Add@?$TArray@UTVariableDefinition@@@@QAEXABU1@@Z
template void TArray<TVariableDefinition>::Add(TArray<TVariableDefinition> const&);
// FUNCTION: SHH 0x1025fcf0 ?Erase@?$TArray@UTVariableDefinition@@@@QAEXPAUTVariableDefinition@@0@Z // FUNCTION: SHH360 0x8234c340
template void TArray<TVariableDefinition>::Erase(TVariableDefinition*, TVariableDefinition*);
// FUNCTION: SHH 0x102600d0 ?SetAllocLength@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXH@Z // FUNCTION: SHH360 0x8234c550
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::SetAllocLength(int);
// FUNCTION: SHH 0x10260280 ?Allocate@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@CAPAPAU?$TMap@_KUTVariableDefinition@@@@H@Z // FUNCTION: SHH360 0x8234b240
template TMap<unsigned __int64, TVariableDefinition>** TArray<TMap<unsigned __int64, TVariableDefinition>*>::Allocate(int);
// FUNCTION: SHH 0x102606e0 ??$Add@PBUTVariableDefinition@@@?$TArray@UTVariableDefinition@@@@QAEXPBUTVariableDefinition@@0@Z
template void TArray<TVariableDefinition>::Add<TVariableDefinition const*>(TVariableDefinition const*, TVariableDefinition const*);
// FUNCTION: SHH 0x10260800 ?Erase@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXPAPAU?$TMap@_KUTVariableDefinition@@@@0@Z // FUNCTION: SHH360 0x8234b928
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::Erase(TMap<unsigned __int64, TVariableDefinition>**, TMap<unsigned __int64, TVariableDefinition>**);



// FUNCTION: SHH 0x1025b5e0 ?Get@?$TMap@_KP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBE_NAB_KAAP6AXABUTIDString@@HABUTVariableDefinition@@2@Z@Z // FUNCTION: SHH360 0x8234bce0
template bool TMap<unsigned __int64, void (*)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)>::Get(const unsigned __int64&, void (*&)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)) const;
// FUNCTION: SHH 0x1025b6a0 // FUNCTION: SHH360 0x8234ecf0
template void TMap<unsigned __int64, void (*)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)>::Set(const unsigned __int64&, void (*const&)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&));
// FUNCTION: SHH 0x1025b770 ?Get@?$TMap@_KUTIDString@@@@QBE_NAB_KAAUTIDString@@@Z // FUNCTION: SHH360 0x8234bdb0
template bool TMap<unsigned __int64, TIDString>::Get(const unsigned __int64&, TIDString&) const;
// FUNCTION: SHH 0x1025b830 // FUNCTION: SHH360 0x8234ee28
template void TMap<unsigned __int64, TIDString>::Set(const unsigned __int64&, const TIDString&);
// FUNCTION: SHH 0x1025bb70 ?Get@?$TMap@IPAU?$TMap@_KUTVariableDefinition@@@@@@QBE_NABIAAPAU?$TMap@_KUTVariableDefinition@@@@@Z // FUNCTION: SHH360 0x8234bf20
template bool TMap<unsigned int, TMap<unsigned __int64, TVariableDefinition>*>::Get(const unsigned int&, TMap<unsigned __int64, TVariableDefinition>*&) const;
// FUNCTION: SHH 0x1025bc00 // FUNCTION: SHH360 0x8234e0f8
template void TMap<unsigned int, TMap<unsigned __int64, TVariableDefinition>*>::Set(const unsigned int&, TMap<unsigned __int64, TVariableDefinition>* const&);

// FUNCTION: SHH 0x1025bcb0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTVariableDefinition@@@@H@Z // FUNCTION: SHH360 0x8234fea8
// FUNCTION: SHH 0x1025d4b0 ?Add@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEHABQ6AXABUTIDString@@HABUTVariableDefinition@@1@Z@Z // FUNCTION: SHH360 0x8234d8a0
// FUNCTION: SHH 0x1025ef50 ??$UninitializedCopy@PAUTVariableDefinition@@PAU1@@opt@@YAXPAUTVariableDefinition@@00@Z // FUNCTION: SHH360 0x8234c1a0
// FUNCTION: SHH 0x1025f010 ?At@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEAAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z // FUNCTION: SHH360 0x8234af50
// FUNCTION: SHH 0x1025f100 ?At@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBEABQ6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z // FUNCTION: SHH360 0x8234afd8
// FUNCTION: SHH 0x1025fe00 ??$Move@PAUTVariableDefinition@@PAU1@@opt@@YAXPAUTVariableDefinition@@00@Z // FUNCTION: SHH360 0x8234c408
// FUNCTION: SHH 0x10260080 ?Allocate@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@CAPAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z // FUNCTION: SHH360 0x8234b218
// FUNCTION: SHH 0x10260720 ?Erase@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z2@Z // FUNCTION: SHH360 0x8234b860

template void (__cdecl* const& TArray<void (__cdecl*)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)>::At(int) const)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&);

// FUNCTION: SHH 0x102608e0 ??$Serialize@UTXMLVariableList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8234d128
template void TXMLPropertyTextStreamWriter::Serialize<TXMLVariableList>(TXMLPropertyFormatter&, const char*, TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x1025dcb0 ??$Res_DeserializeBinary@UTXMLVariableList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8234f070
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLVariableList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1025e1e0 ??$Res_DeserializeText@UTXMLVariableList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8234e410
template void* TXMLDataLoader::Res_DeserializeText<TXMLVariableList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1025e710 ??$XML_SerializeBinary@UTXMLVariableList@@@TXMLDataLoader@@SA_NAAUTXMLVariableList@@ABUTFileName@@@Z // FUNCTION: SHH360 0x8234f380
template bool TXMLDataLoader::XML_SerializeBinary<TXMLVariableList>(TXMLVariableList&, TFileName const&);
// FUNCTION: SHH 0x1025e900 ??$XML_SerializeText@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8234f478
template bool TXMLDataLoader::XML_SerializeText<TXMLVariableList>(char const*, TXMLVariableList&, TFileName const&, void*);
// FUNCTION: SHH 0x1025f670 ??$XML_DeserializeBinary@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLVariableList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8234e570
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLVariableList>(TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x1025f8c0 ??$XML_DeserializeText@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLVariableList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8234dbc8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLVariableList>(char const*, TXMLVariableList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x1025f9f0 ??$XML_SerializeBinary@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLVariableList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8234e6f8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLVariableList>(TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x102602d0 ??$Serialize@UTXMLVariableList@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLVariableList@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8234dc90
template void TXMLPropertyFormatter::Serialize<TXMLVariableList>(char const*, TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x102603f0 ??$XML_DeserializeText@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLVariableList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8234d068
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLVariableList>(char const*, TXMLVariableList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x102604e0 ??$SerializeMain@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTXMLVariableList@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8234dd40
template bool TXMLPropertyArchiveHandler::SerializeMain<TXMLVariableList>(char const*, TXMLVariableList&, TString const&, TFileName const&, TSaxParserInterface*);
// FUNCTION: SHH 0x10260a40 ??$Deserialize@UTXMLVariableList@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLVariableList@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x8234c698
template void TXMLPropertyFormatter::Deserialize<TXMLVariableList>(char const*, TXMLVariableList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1025beb0 ??$XML_Deserialize@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8234ff48
// FUNCTION: SHH 0x1025cc70 ??$XML_Serialize@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82350720
// FUNCTION: SHH 0x1025de50 ??$XML_DeserializeDelegate@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x8234ad00
// FUNCTION: SHH 0x1025e3a0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLVariableList@@@TXMLDataLoader@@SAXAAUTXMLVariableList@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x8234f170

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8234a818 ??0?$TArray@_K@@QAA@XZ
// FUNCTION: SHH360 0x8234a870 ?OnHeapSwitch@?$TArray@_K@@UAAXXZ
// FUNCTION: SHH360 0x8234a908 ?EnumerateData@?$TMap@_KUTVariableDefinition@@@@QBAABU?$TArray@UTVariableDefinition@@@@XZ
// FUNCTION: SHH360 0x8234aa00 ?EnumerateKeys@?$TMap@IPAU?$TMap@_KUTVariableDefinition@@@@@@QBAABU?$TArray@I@@XZ
// FUNCTION: SHH360 0x8234ac00 ?IsPtrType@?$type_utils@UTVariableDefinition@@@@SA_NXZ
// FUNCTION: SHH360 0x8234ac08 ?IsInGlobalHeap@?$type_utils@UTVariableDefinition@@@@SA_NABUTVariableDefinition@@@Z
// FUNCTION: SHH360 0x8234ac18 ?Length@?$TArray@_K@@QBAHXZ
// FUNCTION: SHH360 0x8234ac20 ?Begin@?$TArray@_K@@QAAPA_KXZ
// FUNCTION: SHH360 0x8234ac28 ?End@?$TArray@_K@@QAAPA_KXZ
// FUNCTION: SHH360 0x8234ac48 ?Begin@?$TArray@UTVariableDefinition@@@@QAAPAUTVariableDefinition@@XZ
// FUNCTION: SHH360 0x8234ac50 ?End@?$TArray@UTVariableDefinition@@@@QAAPAUTVariableDefinition@@XZ
// FUNCTION: SHH360 0x8234acf0 ?Begin@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAAPAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZXZ
// FUNCTION: SHH360 0x8234acf8 ?Begin@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAAPAPAU?$TMap@_KUTVariableDefinition@@@@XZ
// FUNCTION: SHH360 0x8234ae60 ?IsPtrType@?$type_utils@_K@@SA_NXZ
// FUNCTION: SHH360 0x8234ae68 ?IsInGlobalHeap@?$type_utils@_K@@SA_NAB_K@Z
// FUNCTION: SHH360 0x8234ae70 ?IsPtrType@?$type_utils@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@SA_NXZ
// FUNCTION: SHH360 0x8234ae78 ?IsInGlobalHeap@?$type_utils@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@SA_NP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@Z
// FUNCTION: SHH360 0x8234ae80 ?IsPtrType@?$type_utils@PAU?$TMap@_KUTVariableDefinition@@@@@@SA_NXZ
// FUNCTION: SHH360 0x8234ae88 ?IsInGlobalHeap@?$type_utils@PAU?$TMap@_KUTVariableDefinition@@@@@@SA_NPBU?$TMap@_KUTVariableDefinition@@@@@Z
// FUNCTION: SHH360 0x8234ae90 ?At@?$TArray@_K@@QAAAA_KH@Z
// FUNCTION: SHH360 0x8234af18 ??$DestroyOpt@PA_K@detail@opt@@YAXPA_K0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8234af48 ?Length@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBAHXZ
// FUNCTION: SHH360 0x8234b060 ??$DestroyOpt@PAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@detail@opt@@YAXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z2U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8234b068 ?Length@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QBAHXZ
// FUNCTION: SHH360 0x8234b180 ??$DestroyOpt@PAPAU?$TMap@_KUTVariableDefinition@@@@@detail@opt@@YAXPAPAU?$TMap@_KUTVariableDefinition@@@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8234b1f0 ?Allocate@?$TArray@_K@@CAPA_KH@Z
// FUNCTION: SHH360 0x8234b268 ??$placement_new@UTVariableDefinition@@U1@@@YAPAUTVariableDefinition@@PAXABU0@@Z
// FUNCTION: SHH360 0x8234b280 ??$UninitializedCopyOpt@PAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZPAP6AX0H11@Z@detail@opt@@YAXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z22U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8234b2a8 ??$UninitializedCopyOpt@PAPAU?$TMap@_KUTVariableDefinition@@@@PAPAU1@@detail@opt@@YAXPAPAU?$TMap@_KUTVariableDefinition@@@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8234b2d0 ??$Serialize@UTXMLVariableList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8234b2e8 ??$Serialize@UTXMLVariableList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8234b300 ??$Serialize@UTXMLVariableList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8234b318 ??$placement_new@_K_K@@YAPA_KPAXAB_K@Z
// FUNCTION: SHH360 0x8234b338 ??$MoveOpt@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@detail@opt@@YAXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z22U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8234b358 ??$MoveOpt@PAU?$TMap@_KUTVariableDefinition@@@@@detail@opt@@YAXPAPAU?$TMap@_KUTVariableDefinition@@@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8234b378 ??$Deserialize@UTXMLVariableList@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8234b390 ??$Deserialize@UTXMLVariableList@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8234b3a8 ??$Deserialize@UTXMLVariableList@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8234b4d0 ??A?$TArray@UTVariableDefinition@@@@QAAAAUTVariableDefinition@@H@Z
// FUNCTION: SHH360 0x8234b5b0 ??A?$TArray@_K@@QAAAA_KH@Z
// FUNCTION: SHH360 0x8234b5b8 ??$Destroy@PA_K@opt@@YAXPA_K0@Z
// FUNCTION: SHH360 0x8234b5c0 ?End@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAAPAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZXZ
// FUNCTION: SHH360 0x8234b5d8 ??A?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAAAAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH360 0x8234b5e0 ??A?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBAABQ6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH360 0x8234b5e8 ??$Destroy@PAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@opt@@YAXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z2@Z
// FUNCTION: SHH360 0x8234b5f0 ?End@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAAPAPAU?$TMap@_KUTVariableDefinition@@@@XZ
// FUNCTION: SHH360 0x8234b608 ??A?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAAAAPAU?$TMap@_KUTVariableDefinition@@@@H@Z
// FUNCTION: SHH360 0x8234b610 ??A?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QBAABQAU?$TMap@_KUTVariableDefinition@@@@H@Z
// FUNCTION: SHH360 0x8234b618 ??$Destroy@PAPAU?$TMap@_KUTVariableDefinition@@@@@opt@@YAXPAPAU?$TMap@_KUTVariableDefinition@@@@0@Z
// FUNCTION: SHH360 0x8234b620 ??$DestroyOpt@PAUTVariableDefinition@@@detail@opt@@YAXPAUTVariableDefinition@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8234b680 ??$UninitializedCopyOpt@PAUTVariableDefinition@@PAU1@@detail@opt@@YAXPAUTVariableDefinition@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8234b6d0 ??$UninitializedCopy@PAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZPAP6AX0H11@Z@opt@@YAXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z22@Z
// FUNCTION: SHH360 0x8234b6f8 ??$UninitializedCopy@PAPAU?$TMap@_KUTVariableDefinition@@@@PAPAU1@@opt@@YAXPAPAU?$TMap@_KUTVariableDefinition@@@@00@Z
// FUNCTION: SHH360 0x8234b720 ?Erase@?$TArray@_K@@QAAXPA_K0@Z
// FUNCTION: SHH360 0x8234b7c8 ??$UninitializedCopyOpt@PA_KPA_K@detail@opt@@YAXPA_K00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8234b7f8 ??$MoveOpt@PAUTVariableDefinition@@PAU1@@detail@opt@@YAXPAUTVariableDefinition@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8234b908 ??$Move@PAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZPAP6AX0H11@Z@opt@@YAXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z22@Z
// FUNCTION: SHH360 0x8234b9d0 ??$Move@PAPAU?$TMap@_KUTVariableDefinition@@@@PAPAU1@@opt@@YAXPAPAU?$TMap@_KUTVariableDefinition@@@@00@Z
// FUNCTION: SHH360 0x8234b9f0 ??$MoveOpt@PA_KPA_K@detail@opt@@YAXPA_K00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8234ba20 ??$Deserialize@UTXMLVariableList@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8234bb20 ??1?$TArray@_K@@UAA@XZ
// FUNCTION: SHH360 0x8234bb98 ?OnHeapReset@?$TArray@_K@@UAAXXZ
// FUNCTION: SHH360 0x8234bff0 ??_G?$TArray@_K@@UAAPAXI@Z
// FUNCTION: SHH360 0x8234c128 ??$Destroy@PAUTVariableDefinition@@@opt@@YAXPAUTVariableDefinition@@0@Z
// FUNCTION: SHH360 0x8234c310 ??$UninitializedCopy@PA_KPA_K@opt@@YAXPA_K00@Z
// FUNCTION: SHH360 0x8234c668 ??$Move@PA_KPA_K@opt@@YAXPA_K00@Z
// FUNCTION: SHH360 0x8234c800 ??1?$TMap@IPAU?$TMap@_KUTVariableDefinition@@@@@@QAA@XZ
// FUNCTION: SHH360 0x8234c838 ??0?$TMap@_KP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAA@XZ
// FUNCTION: SHH360 0x8234c8b0 ??0?$TMap@IPAU?$TMap@_KUTVariableDefinition@@@@@@QAA@XZ
// FUNCTION: SHH360 0x8234ca58 ?Clear@?$TMap@IPAU?$TMap@_KUTVariableDefinition@@@@@@QAAXXZ
// FUNCTION: SHH360 0x8234cc30 ?MoveToNewBuffer@?$TArray@_K@@AAAXXZ
// FUNCTION: SHH360 0x8234cf30 ?SetAllocLength@?$TArray@_K@@QAAXH@Z
// FUNCTION: SHH360 0x8234d300 ??_G?$TMap@_KUTVariableDefinition@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x8234d3d8 ??$XML_SerializationDelegate@UTVariableDefinition@@@@YAXAAUTVariableDefinition@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8234d3e0 ?Back@?$TArray@UTVariableDefinition@@@@QAAAAUTVariableDefinition@@XZ
// FUNCTION: SHH360 0x8234d3f0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z
// FUNCTION: SHH360 0x8234d6b8 ??0?$TMap@_KUTVariableDefinition@@@@QAA@XZ
// FUNCTION: SHH360 0x8234d730 ??0?$TMap@_KUTIDString@@@@QAA@XZ
// FUNCTION: SHH360 0x8234d7a8 ?Clear@?$TMap@_KUTVariableDefinition@@@@QAAXXZ
// FUNCTION: SHH360 0x8234da60 ?Expand@?$TArray@_K@@AAAXH@Z
// FUNCTION: SHH360 0x8234dbb0 ?Reserve@?$TArray@UTVariableDefinition@@@@QAAXH@Z
// FUNCTION: SHH360 0x8234e230 ?Add@?$TArray@_K@@QAAHAB_K@Z
// FUNCTION: SHH360 0x8234e530 ?AddAndGet@?$TArray@UTVariableDefinition@@@@QAAAAUTVariableDefinition@@ABU2@@Z
// FUNCTION: SHH360 0x8234e7d8 ??$XML_SerializeText@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAA_NPBDAAUTXMLVariableList@@ABUTFileName@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH360 0x8234eb70 ?Add@?$TMap@_KUTVariableDefinition@@@@QAAXAB_KABUTVariableDefinition@@@Z
