#include "ScriptBind.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../GCore/TGCoreInterface.h"
#include <limits.h>
#include "Scripting.h"
#include "XMLDataLoader.hpp"
#include "Style.h"
#include "../GCore/GObjects/TWeaponManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
// cwd-x360: SrcCore\GScriptCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\Standard\StdBitField.h>
#endif






TScriptBind::TScriptBind() // FUNCTION: SHH 0x1118ee00 // FUNCTION: SHH360 0x827e9238
{
	m_bExclude = false;
	m_bLoadSequence = true;
	m_lType = -1;
}


void TScriptBind::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1118ee80 // FUNCTION: SHH360 0x827eaec8
{
	formatter.XML_Attr("Name", m_strBindName);
	formatter.XML_Attr("BindType", m_strBindType);
	formatter.XML_Attr("BindString", m_strBindString);
	formatter.XML_Attr("Exclude", m_bExclude);
}




void TScriptBindList::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1118eee0 // FUNCTION: SHH360 0x827ec778
{
	formatter.XML_ElementList("ScriptBind", m_Binds, INT_MAX);
}


const TScriptBind* TScriptBindList::FindScriptBind(const char* pszBindName) const // FUNCTION: SHH 0x1118ef20 // FUNCTION: SHH360 0x827e9b30
{
	if (pszBindName)
	{

		const TScriptBind* pBind = m_Binds.Begin();
		const TScriptBind* pEnd = m_Binds.End();
		for (; pBind != pEnd; ++pBind)
		{
			if (StrICmp(pBind->m_strBindName.GetBufPtr(), pszBindName) == 0)

				return pBind;
		}
	}


	return 0;
}

void TScriptBindSystem::Deserialize() // FUNCTION: SHH 0x1118ef90 // FUNCTION: SHH360 0x827ef870
{
	TFileName IMSSequenceBindsFilename;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath("SequenceBindsIMS", RESOURCETYPE_BINARY_XML, IMSSequenceBindsFilename))
	{
		IStandard->base.pIF->pRes->PreCache(IMSSequenceBindsFilename, RESOURCETYPE_BINARY_XML, 0);
		TXMLDataLoader::XML_Deserialize("SequenceBindsIMS", m_bindsXML, IMSSequenceBindsFilename, true);
	}
	else if (IStandard->base.pIF->pRes->QueryPath("SequenceBindsIMS", RESOURCETYPE_XML, IMSSequenceBindsFilename))
	{
		IStandard->base.pIF->pRes->PreCache(IMSSequenceBindsFilename, RESOURCETYPE_XML, 0);
		TXMLDataLoader::XML_Deserialize("SequenceBindsIMS", m_bindsXML, IMSSequenceBindsFilename, true);
	}
	bool bBinarySerializeSucess = false; bool bCharacterBindsDeserialized = false; bool bIMSBindsDeserialized = false; bool bNeedsGen = false;
	TFileName GameBindsFilename("gameinfo\\ScriptBinds.xml");
	TFileName IMSBindsFileName("gameinfo\\ScriptBindsIMS.xml");
	TFileName finalFile("gameinfo\\FinalScriptBinds.xmb");
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		bNeedsGen = IStandard->base.pIF->pStaticParams->forceGenBinaryXML;
		if (!bNeedsGen && IStandard->base.pIF->pStaticParams->genBinaryXML)
		{
			unsigned int xmbTimestamp = 0;
			if (const TStdFileHandle* xmbfile = StdFile::Open(ReadAccess, finalFile.GetFullFilePath(), false)) { xmbTimestamp = StdFile::TimeAndDate(xmbfile); StdFile::Close(xmbfile); }
			unsigned int gameXmlTimestamp = 0;
			if (const TStdFileHandle* xmlfile = StdFile::Open(ReadAccess, GameBindsFilename.GetFullFilePath(), false)) { gameXmlTimestamp = StdFile::TimeAndDate(xmlfile); if (gameXmlTimestamp > xmbTimestamp) bNeedsGen = true; StdFile::Close(xmlfile); }
			unsigned int imsXmlTimestamp = 0;
			if (const TStdFileHandle* xmlfile = StdFile::Open(ReadAccess, IMSBindsFileName.GetFullFilePath(), false)) { imsXmlTimestamp = StdFile::TimeAndDate(xmlfile); if (imsXmlTimestamp > xmbTimestamp) bNeedsGen = true; StdFile::Close(xmlfile); }
		}
		if (!bNeedsGen && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(finalFile, RESOURCETYPE_BINARY_XML, 0);
			if (!TXMLDataLoader::XML_Deserialize("ScriptBindSystem", *this, finalFile, true))
				Warning(WARNING_Scripting, TString("ScriptBinds: Parse failed for %s file", finalFile));
			else { bBinarySerializeSucess = true; bCharacterBindsDeserialized = true; bIMSBindsDeserialized = true; }
		}
	}
	if (!bBinarySerializeSucess)
	{
		IStandard->base.pIF->pRes->PreCache(GameBindsFilename, RESOURCETYPE_XML, 0);
		bCharacterBindsDeserialized = TXMLDataLoader::XML_Deserialize("ScriptBindSystem", *this, GameBindsFilename, false);
		if (!bCharacterBindsDeserialized)
			Warning(WARNING_Scripting, TString("ScriptBinds: Parse failed for %s file", GameBindsFilename));
		IStandard->base.pIF->pRes->PreCache(IMSBindsFileName, RESOURCETYPE_XML, 0);
		bIMSBindsDeserialized = TXMLDataLoader::XML_Deserialize("ScriptBindSystem", *this, IMSBindsFileName, false);
		if (!bIMSBindsDeserialized)
			Warning(WARNING_Scripting, TString("ScriptBinds: Parse failed for %s file", IMSBindsFileName));
		if (bNeedsGen)
			TXMLDataLoader::XML_SerializeBinary(*this, finalFile);
	}
	if (bCharacterBindsDeserialized || bIMSBindsDeserialized)
	{
		const char** ppszTypeNames; int lNumTypes;
		TGCoreInterface::GetGCoreInterface()->GetScriptBindTypeNames(ppszTypeNames, lNumTypes);
		TScriptBind* itBind = m_BindList.m_Binds.Begin();
		TScriptBind* itEnd = m_BindList.m_Binds.End();
		for (; itBind != itEnd; ++itBind)
		{
			itBind->m_lType = -1;
			const char* pszTypeString = itBind->m_strBindType.GetBufPtr();
			for (int lType = 0; lType < lNumTypes; ++lType)
				if (StrICmp(ppszTypeNames[lType], pszTypeString) == 0) { itBind->m_lType = lType; break; }
			if (itBind->m_lType < 0)
				Warning(WARNING_Scripting, TString("ScriptBind \"%s\" has unrecognized type \"%s\"!", itBind->m_strBindName.GetBufPtr(), itBind->m_strBindType.GetBufPtr()));
		}
	}
}
void TScriptBindSystem::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1118f890 // FUNCTION: SHH360 0x827eca40
{
	formatter.XML_Element("ScriptBindListVersion1", m_BindList, 0, "id");
}



void TScriptBindSystem::LevelInit() // FUNCTION: SHH 0x1118f8c0 // FUNCTION: SHH360 0x827ea538
{
	TScriptBind* pBind = m_BindList.m_Binds.Begin();
	TScriptBind* pEnd = m_BindList.m_Binds.End();
	for (; pBind != pEnd; ++pBind)
	{
		if (pBind->m_lType >= 0)
		{

			if (pBind->m_lType < GlobalScriptBindType_Count)

				LevelInitScriptBind(*pBind);
			else
				TGCoreInterface::GetGCoreInterface()->LevelInitScriptBind(*pBind);
		}

	}
}

void TScriptBindSystem::FlagScriptBoundResources() // FUNCTION: SHH 0x1118f940
{
	if (!IStandard->base.pIF->pStaticParams || IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
		return;

	TArray<TString> animNames;
	IStandard->base.pIF->pRes->BeginDebugLock();
	int numSequences = scripting::TSequenceTable::GetNumSequences();
	scripting::TSequence** aSequences = scripting::TSequenceTable::GetSequences();
	for (int i = 0; i < numSequences; ++i)
	{
		scripting::TSequence* pSeq = aSequences[i];
		bool hasBind = pSeq->GetScriptBinds().Length() > 0;
		if (!hasBind)
		{
			hasBind = GetIMSScriptBind(pSeq->GetIdsName()) != 0;
		}
		if (!pSeq || !hasBind)
			continue;

		scripting::TStyle::GenerateNames(pSeq->GetAnimName(), animNames);
		for (unsigned int j = 0; j < animNames.Length(); ++j)
		{
			TIDString strAnim(animNames[j]);
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(strAnim, RESOURCETYPE_SKELETON_ANIM);
			if (pRes)
				pRes->m_flags |= 0x40;
		}
	}
	IStandard->base.pIF->pRes->EndDebugLock();
}















































































inline TAnimBind::TAnimBind()
{
	m_refCount = 0;
}

void TScriptBindSystem::ExcludeSequences(TArray<unsigned int>* pCategoryArray) // FUNCTION: SHH 0x1118fb70 // FUNCTION: SHH360 0x827eaf50
{
	TArray<TAnimBind> dAnimBind;
	TArray<TString> dAnimNames;
	int lNumSequences = scripting::TSequenceTable::GetNumSequences();
	scripting::TSequence** ppSeqTable = scripting::TSequenceTable::GetSequences();
	for (int lSeq = 0; lSeq < lNumSequences; ++lSeq)
	{
		scripting::TSequence* pSequence = ppSeqTable[lSeq];
		bool bExcluded = false;
		if (pCategoryArray)
		{
			int lNumCategories = pCategoryArray->Length();
			for (int lIndex = 0; lIndex < lNumCategories; ++lIndex)
			{
				if (pSequence->GetDefaultSequenceCategory().IsSet(pCategoryArray->At(lIndex)))
				{
					bExcluded = true;
					break;
				}
			}
		}
		if (!bExcluded)
			bExcluded = !CheckScriptBind(pSequence);
		dAnimNames.Clear();
		scripting::TStyle::GenerateNames(pSequence->GetAnimName(), dAnimNames);
		for (unsigned int iAnim = 0; iAnim < dAnimNames.Length(); ++iAnim)
		{
			TIDString idsAnimName(dAnimNames[iAnim]);
			bool bFound = false;
			for (unsigned int i = 0, num = dAnimBind.Length(); i < num; ++i)
			{
				if (idsAnimName == dAnimBind[i].m_idsAnimName)
				{
					bFound = true;
					if (!bExcluded)
						dAnimBind[i].m_refCount++;
				}
			}
			if (!bFound)
			{
				TAnimBind& animBind = dAnimBind.AddAndGet(TAnimBind());
				animBind.m_idsAnimName = idsAnimName;
				if (bExcluded)
					animBind.m_refCount = 0;
				else
					animBind.m_refCount = 1;
			}
		}
	}
	for (int lSeq = 0; lSeq < lNumSequences; ++lSeq)
	{
		scripting::TSequence* pSequence = ppSeqTable[lSeq];
		dAnimNames.Clear();
		scripting::TStyle::GenerateNames(pSequence->GetAnimName(), dAnimNames);
		bool bFound = false;
#ifdef _XBOX
		bool bWasExcluded = pSequence->IsExcluded(); // R36: the original reads the old flag before clearing it.
#else
		bool bWasExcluded = pSequence->m_bExcluded; // QUIRK: Original dead store preserved under /Od.
#endif
		pSequence->m_bExcluded = false;
		for (unsigned int iAnim = 0; iAnim < dAnimNames.Length(); ++iAnim)
		{
			TIDString idsAnimName(dAnimNames[iAnim]);
			bFound = false;
			for (unsigned int i = 0, num = dAnimBind.Length(); !bFound && i < num; ++i)
			{
				if (idsAnimName == dAnimBind[i].m_idsAnimName)
				{
					bFound = true;
					if (dAnimBind[i].m_refCount == 0)
					{
						IStandard->base.pIF->pRes->BeginDebugLock();
						TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(idsAnimName, RESOURCETYPE_SKELETON_ANIM);
						if (pRes)
							pRes->m_flags |= RESOURCEFLAG_DISABLED;
						IStandard->base.pIF->pRes->EndDebugLock();
						pSequence->m_bExcluded = true;
						break;
					}
				}
			}
		}
	}
}

void TScriptBindSystem::ExcludeAllScriptBindSequences() // FUNCTION: SHH 0x111901d0 // FUNCTION: SHH360 0x827e9988
{
	int numSequences = scripting::TSequenceTable::GetNumSequences();
	scripting::TSequence** aSequences = scripting::TSequenceTable::GetSequences();
	for (int i = 0; i < numSequences; ++i)
	{
		scripting::TSequence* sequence = aSequences[i];
		sequence->m_bExcluded = sequence->GetScriptBinds().Length() > 0;
	}
}

void TScriptBindSystem::LevelInitScriptBind(TScriptBind& rBind) // FUNCTION: SHH 0x11190230 // STUB: SHH360 0x827e9ed8
{
	bool bMatched = false;
	unsigned int ulWildcardLength = 0;
	bool bNotBind = false;
	TString bindString = rBind.m_strBindString;
	if (bindString.Length() != 0 && bindString[0] == '!')
	{
		bNotBind = true;
		bindString = rBind.m_strBindString.Mid(1, rBind.m_strBindString.Length() - 1);
	}
	if (bindString.GetLastChar() == '*')
		ulWildcardLength = bindString.Length() - 1;

	const char* bindPtr = bindString.GetBufPtr();
	switch (rBind.m_lType)
	{
	case ScriptBindType_Level:
		{
			const char* pszLevelName = IStandard->base.pIF->pStaticParams->levelName.GetBufPtr();
			bMatched = bNotBind
				? !((ulWildcardLength > 0 && StrNICmp(bindPtr, pszLevelName, ulWildcardLength) == 0) || StrICmp(bindPtr, pszLevelName) == 0)
				: ((ulWildcardLength > 0 && StrNICmp(bindPtr, pszLevelName, ulWildcardLength) == 0) || StrICmp(bindPtr, pszLevelName) == 0);

			TFileName mapFilename;
			if (IStandard->base.pIF->pRes->QueryPath(pszLevelName, RESOURCETYPE_SLAYEDSCENE, mapFilename))
			{
				const char* pFullPath = mapFilename.GetFullFilePath();
				if (!StrIStr(pFullPath, "shell") && StrIStr(pFullPath, "test_levels"))
					bMatched = true;
			}
		}
		break;
	case ScriptBindType_Character:
		{
			TScriptBindInstanceCounter* pCounter = m_pInstanceCounter;
			if (pCounter)
				bMatched = pCounter->m_CharacterNames.ContainsName(rBind.m_strBindString.GetBufPtr(), ulWildcardLength);
		}
		break;
	case ScriptBindType_IMS:
		if (ulWildcardLength > 0)
		{
			Warning(WARNING_Scripting, TString("'*' is not supported for IMS scriptbinds.  Bind \"%s\" will be ignored.", rBind.m_strBindName.GetBufPtr()));
			bMatched = !rBind.m_bExclude;
		}
		else
		{
			TScriptBindInstanceCounter* pCounter = m_pInstanceCounter;
			if (pCounter)
				bMatched = pCounter->m_IMSNames.ContainsName(TIDString(rBind.m_strBindString));
		}
		break;
	case ScriptBindType_Weapon:
		bMatched = TWeaponManager::GetInstance()->IsWeaponLoaded(rBind.m_strBindString);
		break;
	}
	rBind.m_bLoadSequence = bMatched ^ rBind.m_bExclude;
}

bool TScriptBindSystem::CheckScriptBind(scripting::TSequence* pSequence) // FUNCTION: SHH 0x11190670 // FUNCTION: SHH360 0x827ea5b8
{
	bool bLoadSequence = true;
	bool bHasSequenceBinds = false;
	bool bHasNegativeBind = false;
	bool bThisIsNegativeBind = false;
#ifdef _XBOX
	ASSERT(pSequence != NULL);
#else








































	ASSERT(pSequence != NULL);
#endif
	if (pSequence)
	{
		const TArray<TString>& ScriptBinds = pSequence->GetScriptBinds();
		if (StrICmp(pSequence->GetAnimName(), "lil_dialog_rockch_idle") == 0)
		{
			int a = 1; // QUIRK: Original debug breakpoint stub preserved under /Od.
		}
		const TString* itScriptBind = ScriptBinds.Begin();
		const TString* itScriptBindEnd = ScriptBinds.End();
		for (; itScriptBind != itScriptBindEnd; ++itScriptBind)
		{
			bHasSequenceBinds = true;
			bLoadSequence = true;
			bThisIsNegativeBind = false;

			TString strBindString(itScriptBind->GetBufPtr());
			strBindString.RemoveCharacter(' ');
			strBindString.RemoveCharacter('\t');

			TArray<TString> BindStringArray;
			strBindString.GetDelimited(BindStringArray, '&', false);

			TString* itSubString = BindStringArray.Begin();
			TString* itEndString = BindStringArray.End();
			for (; itSubString != itEndString; ++itSubString)
			{
				const TScriptBind* pBind = m_BindList.FindScriptBind(itSubString->GetBufPtr());
				if (pBind)
				{
					if (pBind->m_strBindString.Length() != 0 && pBind->m_strBindString.GetBufPtr()[0] == '!')
						bThisIsNegativeBind = true;

					if (!pBind->m_bLoadSequence || (bThisIsNegativeBind && bHasNegativeBind))
					{
						bLoadSequence = false;
						if (bThisIsNegativeBind)
							bHasNegativeBind = true;
						break;
					}
				}
				else
				{
					Warning(WARNING_Scripting, TString("scriptbind substring \"%s\" for sequence \"%s\" is not found in ScriptBinds.xml and will be ignored!", itSubString->GetBufPtr(), pSequence->GetName()));
				}
			}

			if (bLoadSequence && !bThisIsNegativeBind)
				break;
		}

		if (!bHasSequenceBinds || !bLoadSequence)
		{
			TInteractiveMeshScriptBind* pBindIMS = GetIMSScriptBind(pSequence->GetIdsName());
			if (pBindIMS)
			{
				const TString* itScriptBind = pBindIMS->m_dBindName.Begin();
				const TString* itScriptBindEnd = pBindIMS->m_dBindName.End();
				for (; itScriptBind != itScriptBindEnd; ++itScriptBind)
				{
					bLoadSequence = true;

					TString strBindString(itScriptBind->GetBufPtr());
					strBindString.RemoveCharacter(' ');
					strBindString.RemoveCharacter('\t');

					TArray<TString> BindStringArray;
					strBindString.GetDelimited(BindStringArray, '&', false);

					TString* itSubString = BindStringArray.Begin();
					TString* itEndString = BindStringArray.End();
					for (; itSubString != itEndString; ++itSubString)
					{
						const TScriptBind* pBind = m_BindList.FindScriptBind(itSubString->GetBufPtr());
						if (pBind)
						{
							if (!pBind->m_bLoadSequence)
							{
								bLoadSequence = false;
								break;
							}
						}
						else
						{
							Warning(WARNING_Scripting, TString("scriptbind substring \"%s\" for sequence \"%s\" is not found in ScriptBinds.xml and will be ignored!", itSubString->GetBufPtr(), pSequence->GetName()));
						}
					}

					if (bLoadSequence)
						break;
				}
			}
		}
	}

	return bLoadSequence;
}



















































































































































































































void TScriptBindNameList::AddName(const char* pszName) // FUNCTION: SHH 0x11190ca0 // FUNCTION: SHH360 0x827eb748
{
	TString strName(pszName);
	strName.ToLower();
	m_NameList.AddUnique(strName);
}


bool TScriptBindNameList::ContainsName(const char* pszName, unsigned int ulTestLength) const // FUNCTION: SHH 0x11190d30 // FUNCTION: SHH360 0x827e9ba0
{
	TString strName(pszName);
	strName.ToLower();


	if (ulTestLength > 0)
	{
		// BUG: The original treats a differing prefix as a match.
		for (const TString* pName = m_NameList.Begin(); pName != m_NameList.End(); ++pName)
		{
			if (StrNCmp(pName->GetBufPtr(), strName.GetBufPtr(), ulTestLength))
				return true;
		}
		return false;
	}
	else
		return m_NameList.Contains(strName);
}




void TScriptBindNameIDList::AddName(const TIDString& idName) // FUNCTION: SHH 0x11190e40 // FUNCTION: SHH360 0x827eb7b0
{
	m_NameList.AddUnique(idName);
}


bool TScriptBindNameIDList::ContainsName(const TIDString& idName) const // FUNCTION: SHH 0x11190e80 // FUNCTION: SHH360 0x827e99d0
{
	return m_NameList.Contains(idName);
}






TInteractiveMeshScriptBind::TInteractiveMeshScriptBind() // FUNCTION: SHH 0x11190ea0 // FUNCTION: SHH360 0x827eab28
{

}

void TInteractiveMeshScriptBind::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x11190ef0 // FUNCTION: SHH360 0x827eb800
{
	f.XML_Attr("SequenceName", m_idsSequenceName);
	f.XML_ChildValueList("BindName", m_dBindName);
}




TInteractiveMeshScriptBindsXML::TInteractiveMeshScriptBindsXML() // FUNCTION: SHH 0x11190f40 // FUNCTION: SHH360 0x827eb910
{

}

void TInteractiveMeshScriptBindsXML::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x11190f60 // FUNCTION: SHH360 0x827ed9c8
{
	f.XML_ElementList("SequenceBindsIMS", m_dBind, INT_MAX);
}

TInteractiveMeshScriptBind* TInteractiveMeshScriptBindsXML::FindScriptBind(const TIDString& idsSequence) // FUNCTION: SHH 0x11190fa0 // FUNCTION: SHH360 0x827ed3f8
{
	for (unsigned int i = 0, nBinds = m_dBind.Length(); i < nBinds; ++i)
	{
		if (m_dBind[i].m_idsSequenceName == idsSequence)
			return &m_dBind[i];
	}

	TInteractiveMeshScriptBind* pBind = &m_dBind.AddAndGet(TInteractiveMeshScriptBind());
	pBind->m_idsSequenceName = idsSequence;
	return pBind;
}

TInteractiveMeshScriptBind* TScriptBindSystem::GetIMSScriptBind(const TIDString& idsSequenceName) // FUNCTION: SHH 0x11191140 // FUNCTION: SHH360 0x827e9c68
{
	for (unsigned int i = 0, nBinds = m_bindsXML.m_dBind.Length(); i < nBinds; ++i)
	{
		TInteractiveMeshScriptBind* pBind = &m_bindsXML.m_dBind[i];

		if (pBind->m_idsSequenceName == idsSequenceName)
			return pBind;
	}

	return 0;
}


// FUNCTION: SHH 0x11191c90 ??0?$TArray@UTInteractiveMeshScriptBind@@@@QAE@XZ // FUNCTION: SHH360 0x827e92d8
template TArray<TInteractiveMeshScriptBind>::TArray();
// FUNCTION: SHH 0x11193c80 ??1?$TArray@UTAnimBind@@@@UAE@XZ // FUNCTION: SHH360 0x827ea1d0
template TArray<TAnimBind>::~TArray();
// FUNCTION: SHH 0x11193d80 ?OnHeapSwitch@?$TArray@UTAnimBind@@@@UAEXXZ // FUNCTION: SHH360 0x827e9388
template void TArray<TAnimBind>::OnHeapSwitch();
// FUNCTION: SHH 0x11193dc0 ?OnHeapReset@?$TArray@UTAnimBind@@@@UAEXXZ // FUNCTION: SHH360 0x827ea270
template void TArray<TAnimBind>::OnHeapReset();
// FUNCTION: SHH 0x111940d0 ?At@?$TArray@UTInteractiveMeshScriptBind@@@@QAEAAUTInteractiveMeshScriptBind@@H@Z // FUNCTION: SHH360 0x827e93b0
template TInteractiveMeshScriptBind& TArray<TInteractiveMeshScriptBind>::At(int);
// FUNCTION: SHH 0x111941c0 ?Add@?$TArray@UTInteractiveMeshScriptBind@@@@QAEHABUTInteractiveMeshScriptBind@@@Z // FUNCTION: SHH360 0x827eca60
template int TArray<TInteractiveMeshScriptBind>::Add(TInteractiveMeshScriptBind const&);
// FUNCTION: SHH 0x11195ec0 ?At@?$TArray@UTAnimBind@@@@QAEAAUTAnimBind@@H@Z // FUNCTION: SHH360 0x827e9718
template TAnimBind& TArray<TAnimBind>::At(int);
// FUNCTION: SHH 0x11195fb0 ?Add@?$TArray@UTAnimBind@@@@QAEHABUTAnimBind@@@Z // FUNCTION: SHH360 0x827ead18
template int TArray<TAnimBind>::Add(TAnimBind const&);
// FUNCTION: SHH 0x11196170 ??$Destroy@PAUTAnimBind@@@opt@@YAXPAUTAnimBind@@0@Z // FUNCTION: SHH360 0x827e9d58
template void opt::Destroy<TAnimBind*>(TAnimBind*, TAnimBind*);
// FUNCTION: SHH 0x11196770 ?SetLength@?$TArray@UTScriptBind@@@@QAEXHABUTScriptBind@@@Z // FUNCTION: SHH360 0x827eab98
template void TArray<TScriptBind>::SetLength(int, TScriptBind const&);
// FUNCTION: SHH 0x11196990 ?SetLength@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXHABUTInteractiveMeshScriptBind@@@Z // FUNCTION: SHH360 0x827ecb38
template void TArray<TInteractiveMeshScriptBind>::SetLength(int, TInteractiveMeshScriptBind const&);
// FUNCTION: SHH 0x11196b10 ?Expand@?$TArray@UTInteractiveMeshScriptBind@@@@AAEXH@Z // FUNCTION: SHH360 0x827ec998
template void TArray<TInteractiveMeshScriptBind>::Expand(int);
// FUNCTION: SHH 0x11196bb0 ?MoveToNewBuffer@?$TArray@UTInteractiveMeshScriptBind@@@@AAEXXZ // FUNCTION: SHH360 0x827ec7f8
template void TArray<TInteractiveMeshScriptBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x11197440 ?Expand@?$TArray@UTAnimBind@@@@AAEXH@Z // FUNCTION: SHH360 0x827eac70
template void TArray<TAnimBind>::Expand(int);
// FUNCTION: SHH 0x111974e0 ?MoveToNewBuffer@?$TArray@UTAnimBind@@@@AAEXXZ // FUNCTION: SHH360 0x827ea350
template void TArray<TAnimBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x111975d0 ?Reset@?$TArray@UTScriptBind@@@@QAEXXZ
template void TArray<TScriptBind>::Reset();
// FUNCTION: SHH 0x11197740 ?Reset@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXXZ
template void TArray<TInteractiveMeshScriptBind>::Reset();
// FUNCTION: SHH 0x11197890 ?Erase@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXPAUTInteractiveMeshScriptBind@@0@Z // FUNCTION: SHH360 0x827ec418
template void TArray<TInteractiveMeshScriptBind>::Erase(TInteractiveMeshScriptBind*, TInteractiveMeshScriptBind*);
// FUNCTION: SHH 0x11197990 ?SetAllocLength@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXH@Z // FUNCTION: SHH360 0x827ec888
template void TArray<TInteractiveMeshScriptBind>::SetAllocLength(int);
// FUNCTION: SHH 0x11197b00 ?Allocate@?$TArray@UTInteractiveMeshScriptBind@@@@CAPAUTInteractiveMeshScriptBind@@H@Z // FUNCTION: SHH360 0x827e9810
template TInteractiveMeshScriptBind* TArray<TInteractiveMeshScriptBind>::Allocate(int);
// FUNCTION: SHH 0x11197f80 ?SetAllocLength@?$TArray@UTAnimBind@@@@QAEXH@Z // FUNCTION: SHH360 0x827ea400
template void TArray<TAnimBind>::SetAllocLength(int);
// FUNCTION: SHH 0x11198160 ?Allocate@?$TArray@UTAnimBind@@@@CAPAUTAnimBind@@H@Z // FUNCTION: SHH360 0x827e9850
template TAnimBind* TArray<TAnimBind>::Allocate(int);
// FUNCTION: SHH 0x111981b0 ??$Add@PBUTScriptBind@@@?$TArray@UTScriptBind@@@@QAEXPBUTScriptBind@@0@Z
template void TArray<TScriptBind>::Add<TScriptBind const*>(TScriptBind const*, TScriptBind const*);
// FUNCTION: SHH 0x111981f0 ??$Add@PBUTInteractiveMeshScriptBind@@@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXPBUTInteractiveMeshScriptBind@@0@Z
template void TArray<TInteractiveMeshScriptBind>::Add<TInteractiveMeshScriptBind const*>(TInteractiveMeshScriptBind const*, TInteractiveMeshScriptBind const*);
// FUNCTION: SHH 0x111985f0 ?Erase@?$TArray@UTAnimBind@@@@QAEXPAUTAnimBind@@0@Z // FUNCTION: SHH360 0x827e9dd8
template void TArray<TAnimBind>::Erase(TAnimBind*, TAnimBind*);
// FUNCTION: SHH 0x11194090 ??_E?$TArray@UTAnimBind@@@@UAEPAXI@Z // FUNCTION: SHH360 0x827ea300
// FUNCTION: SHH 0x111976b0 ?Add@?$TArray@UTScriptBind@@@@QAEXABU1@@Z
template void TArray<TScriptBind>::Add(TArray<TScriptBind> const&);
// FUNCTION: SHH 0x11197800 ?Add@?$TArray@UTInteractiveMeshScriptBind@@@@QAEXABU1@@Z
template void TArray<TInteractiveMeshScriptBind>::Add(TArray<TInteractiveMeshScriptBind> const&);
// FUNCTION: SHH 0x11196690 ??4?$TArray@UTScriptBind@@@@QAEAAU0@ABU0@@Z
template TArray<TScriptBind>& TArray<TScriptBind>::operator=(TArray<TScriptBind> const&);
// FUNCTION: SHH 0x111968b0 ??4?$TArray@UTInteractiveMeshScriptBind@@@@QAEAAU0@ABU0@@Z
template TArray<TInteractiveMeshScriptBind>& TArray<TInteractiveMeshScriptBind>::operator=(TArray<TInteractiveMeshScriptBind> const&);
// FUNCTION: SHH 0x11194420 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z // FUNCTION: SHH360 0x827eb968
template void TXMLPropertyTextStreamReader::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x111945d0 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z // FUNCTION: SHH360 0x827ebb48
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x11194710 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z // FUNCTION: SHH360 0x827ebcf0
template void TXMLPropertyTextStreamWriter::XML_ElementList<TScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TScriptBind>&, int);
// FUNCTION: SHH 0x111961d0 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z // FUNCTION: SHH360 0x827ecdc8
template void TXMLPropertyTextStreamReader::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x11196390 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z // FUNCTION: SHH360 0x827ed008
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x111964c0 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z // FUNCTION: SHH360 0x827ebff8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TInteractiveMeshScriptBind>(TXMLPropertyFormatter&, char const*, TArray<TInteractiveMeshScriptBind>&, int);
// FUNCTION: SHH 0x11191c10 ??1TAnimBind@@QAE@XZ // FUNCTION: SHH360 0x827e92c8
// FUNCTION: SHH 0x11191c30 ??1TInteractiveMeshScriptBind@@QAE@XZ
// FUNCTION: SHH 0x11191d10 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTScriptBind@@@@H@Z // FUNCTION: SHH360 0x827ec508
// FUNCTION: SHH 0x11193e90 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z // FUNCTION: SHH360 0x827ed600






// FUNCTION: SHH 0x11194a80 ??$XML_DeserializeDelegate@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x827e9438
template bool TXMLDataLoader::XML_DeserializeDelegate<TInteractiveMeshScriptBindsXML>(const char*, TInteractiveMeshScriptBindsXML&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x11194fc0 ??$XML_SerializeBinaryOnlyIfNeeded@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SAXAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x827eeca0
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TInteractiveMeshScriptBindsXML>(TInteractiveMeshScriptBindsXML&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x111954d0 ??$XML_DeserializeDelegate@UTScriptBindSystem@@@TXMLDataLoader@@SA_NPBDAAUTScriptBindSystem@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x827e9598
template bool TXMLDataLoader::XML_DeserializeDelegate<TScriptBindSystem>(const char*, TScriptBindSystem&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x11195a50 ??$XML_SerializeBinaryOnlyIfNeeded@UTScriptBindSystem@@@TXMLDataLoader@@SAXAAUTScriptBindSystem@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x827edbe0
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TScriptBindSystem>(TScriptBindSystem&, const TFileName&, unsigned int);





// FUNCTION: SHH 0x11197330 ??$Serialize@UTScriptBindSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTScriptBindSystem@@AAUTArchive@@@Z // FUNCTION: SHH360 0x827ed218
// FUNCTION: SHH 0x11197b50 ??$UninitializedCopy@PAUTInteractiveMeshScriptBind@@PAU1@@opt@@YAXPAUTInteractiveMeshScriptBind@@00@Z // FUNCTION: SHH360 0x827ec798


// FUNCTION: SHH 0x11197e20 ??$Serialize@UTScriptBindSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@AAUTArchive@@@Z // FUNCTION: SHH360 0x827ecc00
// FUNCTION: SHH 0x11198230 ??$Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyFormatter@@AAEXPBDAAUTInteractiveMeshScriptBindsXML@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x827ee050
// FUNCTION: SHH 0x11198410 ??$Deserialize@UTScriptBindSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTScriptBindSystem@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x827ed2c8
// FUNCTION: SHH 0x111986e0 ??$Move@PAUTAnimBind@@PAU1@@opt@@YAXPAUTAnimBind@@00@Z // FUNCTION: SHH360 0x827e9ea8
// FUNCTION: SHH 0x111987a0 ??$MoveOpt@PAUTInteractiveMeshScriptBind@@PAU1@@detail@opt@@YAXPAUTInteractiveMeshScriptBind@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827ec688

// FUNCTION: SHH 0x11191f10 ??$XML_Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SA_NPBDAAUTInteractiveMeshScriptBindsXML@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x827ef098
template bool TXMLDataLoader::XML_Deserialize<TInteractiveMeshScriptBindsXML>(const char*, TInteractiveMeshScriptBindsXML&, const TFileName&, bool);
// FUNCTION: SHH 0x11192cd0 ??$XML_Deserialize@UTScriptBindSystem@@@TXMLDataLoader@@SA_NPBDAAUTScriptBindSystem@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x827ee180
template bool TXMLDataLoader::XML_Deserialize<TScriptBindSystem>(const char*, TScriptBindSystem&, const TFileName&, bool);
// FUNCTION: SHH 0x11193a90 ??$XML_SerializeBinary@UTScriptBindSystem@@@TXMLDataLoader@@SA_NAAUTScriptBindSystem@@ABUTFileName@@@Z // FUNCTION: SHH360 0x827ed9e8
template bool TXMLDataLoader::XML_SerializeBinary<TScriptBindSystem>(TScriptBindSystem&, const TFileName&);
// FUNCTION: SHH 0x111948e0 ??$Res_DeserializeBinary@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x827eeba0
template void* TXMLDataLoader::Res_DeserializeBinary<TInteractiveMeshScriptBindsXML>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x11194e00 ??$Res_DeserializeText@UTInteractiveMeshScriptBindsXML@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The current XML templates do not emit the retail symbol. // FUNCTION: SHH360 0x827eef78
template void* TXMLDataLoader::Res_DeserializeText<TInteractiveMeshScriptBindsXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x11195330 ??$Res_DeserializeBinary@UTScriptBindSystem@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x827edae0
template void* TXMLDataLoader::Res_DeserializeBinary<TScriptBindSystem>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x11195890 ??$Res_DeserializeText@UTScriptBindSystem@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The current XML templates do not emit the retail symbol. // FUNCTION: SHH360 0x827edf30
template void* TXMLDataLoader::Res_DeserializeText<TScriptBindSystem>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x11195dc0 ??$XML_SerializeBinary@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTScriptBindSystem@@AAUTArchive@@@Z // FUNCTION: SHH360 0x827ed6a0
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TScriptBindSystem>(TScriptBindSystem&, TArchive&);
// FUNCTION: SHH 0x11196c30 ??$XML_DeserializeBinary@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInteractiveMeshScriptBindsXML@@AAUTArchive@@@Z // FUNCTION: SHH360 0x827ee958
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TInteractiveMeshScriptBindsXML>(TInteractiveMeshScriptBindsXML&, TArchive&);
// FUNCTION: SHH 0x11196e80 ??$XML_DeserializeText@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInteractiveMeshScriptBindsXML@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // The current XML templates do not emit the retail symbol. // FUNCTION: SHH360 0x827eeeb0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TInteractiveMeshScriptBindsXML>(char const*, TInteractiveMeshScriptBindsXML&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x11196fb0 ??$XML_DeserializeBinary@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTScriptBindSystem@@AAUTArchive@@@Z // FUNCTION: SHH360 0x827ed780
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TScriptBindSystem>(TScriptBindSystem&, TArchive&);
// FUNCTION: SHH 0x11197200 ??$XML_DeserializeText@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTScriptBindSystem@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // The current XML templates do not emit the retail symbol. // FUNCTION: SHH360 0x827eddf0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TScriptBindSystem>(char const*, TScriptBindSystem&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x11197c40 ??$XML_DeserializeText@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInteractiveMeshScriptBindsXML@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // The shared XML template still differs in its inlined serialization and frame. // FUNCTION: SHH360 0x827eeae0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TInteractiveMeshScriptBindsXML>(const char*, TInteractiveMeshScriptBindsXML&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x11197d30 ??$XML_DeserializeText@UTScriptBindSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTScriptBindSystem@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x827ed908
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TScriptBindSystem>(const char*, TScriptBindSystem&, TTextReader&, TSaxParserInterface*);

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x827e9120 ?GetLastChar@TString@@QBADXZ
// FUNCTION: SHH360 0x827e9228 ?GetScriptBinds@TSequence@scripting@@QAAABU?$TArray@UTString@@@@XZ
// FUNCTION: SHH360 0x827e9290 ??0TAnimBind@@QAA@XZ
// FUNCTION: SHH360 0x827e92d0 ?Begin@?$TArray@UTScriptBind@@@@QBAPBUTScriptBind@@XZ
// FUNCTION: SHH360 0x827e9330 ??0?$TArray@UTAnimBind@@@@QAA@XZ
// FUNCTION: SHH360 0x827e93a8 ?Length@?$TArray@UTAnimBind@@@@QBAHXZ
// FUNCTION: SHH360 0x827e96f8 ?Begin@?$TArray@UTAnimBind@@@@QAAPAUTAnimBind@@XZ
// FUNCTION: SHH360 0x827e9700 ?End@?$TArray@UTAnimBind@@@@QAAPAUTAnimBind@@XZ
// FUNCTION: SHH360 0x827e97a0 ?IsPtrType@?$type_utils@UTInteractiveMeshScriptBind@@@@SA_NXZ
// FUNCTION: SHH360 0x827e97a8 ?IsInGlobalHeap@?$type_utils@UTInteractiveMeshScriptBind@@@@SA_NABUTInteractiveMeshScriptBind@@@Z
// FUNCTION: SHH360 0x827e97b0 ?IsPtrType@?$type_utils@UTAnimBind@@@@SA_NXZ
// FUNCTION: SHH360 0x827e97b8 ?IsInGlobalHeap@?$type_utils@UTAnimBind@@@@SA_NABUTAnimBind@@@Z
// FUNCTION: SHH360 0x827e97c0 ??_GTAnimBind@@QAAPAXI@Z
// FUNCTION: SHH360 0x827e9838 ??$Serialize@UTScriptBindSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x827e9878 ??4TAnimBind@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827e98c0 ??$Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveMeshScriptBindsXML@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x827e98d8 ??$Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveMeshScriptBindsXML@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x827e98f0 ??$Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveMeshScriptBindsXML@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x827e9908 ??$Deserialize@UTScriptBindSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x827e9920 ??$Deserialize@UTScriptBindSystem@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x827e9938 ??$Deserialize@UTScriptBindSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x827e9950 ??$placement_new@UTAnimBind@@U1@@@YAPAUTAnimBind@@PAXABU0@@Z
// FUNCTION: SHH360 0x827e99d8 ?End@?$TArray@UTScriptBind@@@@QBAPBUTScriptBind@@XZ
// FUNCTION: SHH360 0x827e99f8 ??A?$TArray@UTInteractiveMeshScriptBind@@@@QAAAAUTInteractiveMeshScriptBind@@H@Z
// FUNCTION: SHH360 0x827e9a00 ??A?$TArray@UTAnimBind@@@@QAAAAUTAnimBind@@H@Z
// FUNCTION: SHH360 0x827e9a08 ?Back@?$TArray@UTInteractiveMeshScriptBind@@@@QAAAAUTInteractiveMeshScriptBind@@XZ
// FUNCTION: SHH360 0x827e9a18 ?Back@?$TArray@UTAnimBind@@@@QAAAAUTAnimBind@@XZ
// FUNCTION: SHH360 0x827e9a28 ??A?$TArray@UTScriptBind@@@@QAAAAUTScriptBind@@H@Z
// FUNCTION: SHH360 0x827e9a30 ??$DestroyOpt@PAUTAnimBind@@@detail@opt@@YAXPAUTAnimBind@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827e9a80 ??$UninitializedCopyOpt@PAUTAnimBind@@PAU1@@detail@opt@@YAXPAUTAnimBind@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827e9ac8 ??$MoveOpt@PAUTAnimBind@@PAU1@@detail@opt@@YAXPAUTAnimBind@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827e9d88 ??$UninitializedCopy@PAUTAnimBind@@PAU1@@opt@@YAXPAUTAnimBind@@00@Z
// FUNCTION: SHH360 0x827eac58 ?Reserve@?$TArray@UTScriptBind@@@@QAAXH@Z
// FUNCTION: SHH360 0x827eae30 ?AddUnique@?$TArray@UTIDString@@@@QAAHABUTIDString@@@Z
// FUNCTION: SHH360 0x827eae88 ?AddAndGet@?$TArray@UTAnimBind@@@@QAAAAUTAnimBind@@ABU2@@Z
// FUNCTION: SHH360 0x827eb860 ??$XML_SerializationDelegate@UTScriptBind@@@@YAXAAUTScriptBind@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x827eb868 ??$XML_SerializationDelegate@UTInteractiveMeshScriptBind@@@@YAXAAUTInteractiveMeshScriptBind@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x827eb8c8 ??4TInteractiveMeshScriptBind@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x827ebec8 ??$XML_ElementList@UTScriptBind@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTScriptBind@@@@H@Z
// FUNCTION: SHH360 0x827ec208 ??$XML_ElementList@UTInteractiveMeshScriptBind@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTInteractiveMeshScriptBind@@@@H@Z
// FUNCTION: SHH360 0x827ec3a0 ??0TInteractiveMeshScriptBind@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x827ec4f0 ??$placement_new@UTInteractiveMeshScriptBind@@U1@@@YAPAUTInteractiveMeshScriptBind@@PAXABU0@@Z
// FUNCTION: SHH360 0x827ec5a8 ??$UninitializedCopyOpt@PAUTInteractiveMeshScriptBind@@PAU1@@detail@opt@@YAXPAUTInteractiveMeshScriptBind@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827ec7c8 ??$Move@PAUTInteractiveMeshScriptBind@@PAU1@@opt@@YAXPAUTInteractiveMeshScriptBind@@00@Z
// FUNCTION: SHH360 0x827ec980 ?Reserve@?$TArray@UTInteractiveMeshScriptBind@@@@QAAXH@Z
// FUNCTION: SHH360 0x827ecbe0 ??$Serialize@UTScriptBindSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x827eccf0 ??$Serialize@UTScriptBindSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x827ecd10 ??$Deserialize@UTScriptBindSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTScriptBindSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x827ecd88 ?AddAndGet@?$TArray@UTInteractiveMeshScriptBind@@@@QAAAAUTInteractiveMeshScriptBind@@ABU2@@Z
// FUNCTION: SHH360 0x827edeb8 ??$Deserialize@UTInteractiveMeshScriptBindsXML@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTInteractiveMeshScriptBindsXML@@PBUTXMLPropNodeLink@@@Z

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x827e9230 ?IsExcluded@TSequence@scripting@@QBA_NXZ
// FUNCTION: SHH360 0x827e9158 static ValidateName
