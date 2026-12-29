#include "FXModulatorManager.h"
#include "StdDynArray.hpp"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "TModulatorTable.h"
#include "TModulatorCos.h"
#include "TModulatorCubic.h"
#include "TModulatorLinear.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "StdFile.h"
#include "StdFileName.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdOS/PC/pcStdFile.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
// flags-x360: /GS-

// GLOBAL: SHH 0x11dfd438
TFXModulatorManagerPersistent* TFXModulatorManager::sm_pData;





void TFXModulatorManager::Init() // FUNCTION: SHH 0x11022350 // FUNCTION: SHH360 0x8284b0f0
{
	TPersistentData<TFXModulatorManagerPersistent>::Init();
	sm_pData = &TPersistentData<TFXModulatorManagerPersistent>::Get();
}

void TFXModulatorManager::Deinit() // FUNCTION: SHH 0x11022390 // FUNCTION: SHH360 0x8284bc38
{
	TPersistentData<TFXModulatorManagerPersistent>::Deinit();
}

void TFXModulatorManager::Clear() // FUNCTION: SHH 0x110223a0 // FUNCTION: SHH360 0x8284b148
{
	TPersistentData<TFXModulatorManagerPersistent>::Get().Clear();
}

const char* TFXModulatorManager::GetLastError() // FUNCTION: SHH 0x110223e0 // FUNCTION: SHH360 0x8284b198
{
	return *TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError;
}

bool TFXModulatorManager::ImportDir(const char* dir) // FUNCTION: SHH 0x11022420 // FUNCTION: SHH360 0x8284bdc8
{
	TArray<TRefFile*> FileList;
	TString fPath("%s\\*.mod", dir);
	TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError.Set("No Error.");
	TFileName filePath(*fPath);
	TString StrippedFileName;
	Dir_Find(FileList, filePath, true, false, false);
	int fileListCount = FileList.Length();
	int nIndex;
	for (int i = 0; i < fileListCount; ++i)
	{
		FileList[i]->name = TString("%s\\%s", dir, *FileList[i]->name);
	}
	if (fileListCount + MF_LAST > MODULATOR_MAX)
	{
		fileListCount = MODULATOR_MAX - MF_LAST;
	}
	bool bSuccess = false;
	int nModulators = 0;
	if (fileListCount <= 0)
	{
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError.Set("No files in the directory '%s'!", *fPath);
	}
	for (int i = 0; i < fileListCount; ++i)
	{
		nIndex = nModulators + MF_LAST;
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, TFileName(FileList[i]->name, DONT_MODIFYCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveReadFile archive(fileHandle, false);
			TModulator* pModulator = 0;
			archive << pModulator;
			TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nIndex] = pModulator;
			if (TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nIndex])
			{
				StrippedFileName = FileList[i]->name;
				StrippedFileName.Path_GetName();
				TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nIndex]->SetName(StrippedFileName);
				if (FileList[i]->attr & TRefFile::ReadOnly)
				{
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nIndex] = 1;
				}
				else
				{
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nIndex] = 0;
				}
				bSuccess = true;
				++nModulators;
			}
			StdFile::Close(fileHandle);
		}
		if (!bSuccess)
		{
			TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError.Set("Failed to load '%s'!", *FileList[i]->name);
		}
	}
	ClearAndDelete(FileList);





















	return bSuccess;
}

bool TFXModulatorManager::ExportDir(const char* dir) // FUNCTION: SHH 0x110229a0 // FUNCTION: SHH360 0x8284b1e8
{
	bool bSuccess = true;
	TString fName;
	for (int i = MF_LAST; i < MODULATOR_MAX; ++i)
	{
		if (TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i] && !(TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[i] & 1))
		{
			fName = TString("%s%s.mod", dir, TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i]->GetName());
			const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
			if (StdFile::GetError(fileHandle) == 0)
			{
				TArchiveWriteFile archive(fileHandle, false);
				archive << TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i];
				StdFile::Close(fileHandle);
			}
			else
			{
				bSuccess = false;
			}
		}
		if (!bSuccess)
		{
			break;
		}
	}









	return bSuccess;
}

bool TFXModulatorManager::SaveCompiledTables(const char* dir, const char* fname) // FUNCTION: SHH 0x11022bf0 // FUNCTION: SHH360 0x8284c828
{
	bool bSuccess = false;
	TArray<TModulatorTableArchive> m_aModTableArray;
	TModulatorTableArchive m_aTmpModTable;
	TModulator* pMod;
	for (int i = MF_LAST; i < MODULATOR_MAX; ++i)
	{
		pMod = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i];
		if (pMod && (pMod->GetType() == emtCosine || pMod->GetType() == emtCubic || pMod->GetType() == emtLinear || pMod->GetType() == emtTable))
		{
			m_aTmpModTable.Copy(static_cast<TModulatorTable*>(pMod));
			m_aModTableArray.Add(m_aTmpModTable);
		}
	}
	int nTableVersion = 1;
	TString strOriginalPath;
	bool bChanged = Dir_GetCurrent(strOriginalPath);
	if (!Dir_Change(TFileName(dir, LOWERCASE)))
	{
		Dir_Create(TFileName(dir, LOWERCASE));
	}
	else if (bChanged)
	{
		Dir_Change(TFileName(*strOriginalPath, LOWERCASE));
	}
	TString fName("%s%s.cmf", dir, fname);
	const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(fileHandle) == 0)
	{
		TArchiveWriteFile archive(fileHandle, false);
		archive << nTableVersion;
		archive << m_aModTableArray;
		StdFile::Close(fileHandle);
		bSuccess = true;
	}
















	return bSuccess;
}

bool TFXModulatorManager::SaveCompiledTable(const char* pszPath, bool bMulti) // FUNCTION: SHH 0x11022f20 // FUNCTION: SHH360 0x8284cac0
{
	bool bSuccess = false;
	int nTableVersion = 2;
	int nTableSize = 64;
	TModulator* pMod;
	TString strOutputPath(pszPath);
	char cLast = (*strOutputPath)[strOutputPath.Length() - 1];
	if (cLast != '\\' && cLast != '/')
	{
		strOutputPath.Append('\\');
	}
	TArray<TModulatorTableArchive> m_aModTableArray;
	TModulatorTableArchive m_aTmpModTable;
	for (int i = MF_LAST; i < MODULATOR_MAX; ++i)
	{
		pMod = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i];
		if (pMod && (pMod->GetType() == emtCosine || pMod->GetType() == emtCubic || pMod->GetType() == emtLinear || pMod->GetType() == emtTable))
		{
			m_aTmpModTable.Copy(static_cast<TModulatorTable*>(pMod));
			if (bMulti)
			{
				TString fName("%s%s.cmf", *strOutputPath, pMod->GetName());
				const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
				if (StdFile::GetError(fileHandle) == 0)
				{
					TArchiveWriteFile aArchive(fileHandle, false);
					aArchive << nTableVersion;
					aArchive << nTableSize;
					for (int j = 0; j < nTableSize; ++j)
					{
						aArchive << m_aTmpModTable.m_LookupTable[j];
					}
					StdFile::Close(fileHandle);
					bSuccess = true;
				}
			}
			else
			{
				m_aModTableArray.Add(m_aTmpModTable);
			}
		}
	}
	if (!bMulti)
	{
		int nTableVersion = 1;
		TString fName("%stablemods.cmf", *strOutputPath);
		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveWriteFile archive(fileHandle, false);
			archive << nTableVersion;
			archive << m_aModTableArray;
			StdFile::Close(fileHandle);
			bSuccess = true;
		}
	}























	return bSuccess;
}

void* TFXModulatorManager::LoadCompiledTables(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData) // FUNCTION: SHH 0x11023340 // FUNCTION: SHH360 0x8284ce50
{
	TArray<TModulatorTableArchive> m_aModTableArray;
	int nTableVersion;
	aArchive << nTableVersion;
	aArchive << m_aModTableArray;
	int nCount = m_aModTableArray.Length();
	int index;
	for (int i = 0; i < nCount; ++i)
	{
		index = FindAvailableModulator();
		if (TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorTable)
		{
			static_cast<TModulatorTable*>(TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index])->CopyArchive(&m_aModTableArray[i]);
		}
	}

	return &TPersistentData<TFXModulatorManagerPersistent>::Get();
}







bool TFXModulatorManager::LoadModulator(const char* filename) // FUNCTION: SHH 0x110234c0 // FUNCTION: SHH360 0x8284b370
{
	bool bResult = false;
	int index = FindAvailableModulator();
	if (index != -1)
	{
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, TFileName(filename, DONT_MODIFYCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveReadFile archive(fileHandle, false);
			archive << TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index];
			if (GetModulatorByIndex(index))
			{
				bResult = true;
			}
			StdFile::Close(fileHandle);
		}
	}







	return bResult;
}

bool TFXModulatorManager::SaveModulator(int index, const char* dir) // FUNCTION: SHH 0x110235f0 // FUNCTION: SHH360 0x8284b440
{
	bool bResult = false;
	if (index >= MF_LAST && index < MODULATOR_MAX && GetModulatorByIndex(index))
	{
		char fName[256];
		StrCat(fName, dir);
		StrCat(fName, GetModulatorByIndex(index)->GetName());
		StrCat(fName, ".mod");
		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveWriteFile archive(fileHandle, false);
			archive << TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index];
			StdFile::Close(fileHandle);
			bResult = true;
		}
	}








	return bResult;
}

bool TFXModulatorManager::DeleteModulator(int index) // FUNCTION: SHH 0x11023790 // FUNCTION: SHH360 0x8284b540
{
	bool bResult = false;
	if (index >= MF_LAST && index < MODULATOR_MAX && GetModulatorByIndex(index))
	{
		delete TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index];
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = 0;
		bResult = true;
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[index] = 0;
	}

	return bResult;





}

int TFXModulatorManager::FindAvailableModulator() // FUNCTION: SHH 0x11023880 // FUNCTION: SHH360 0x8284a6e0
{
	int index;
	for (index = 0; index < MODULATOR_MAX; ++index)
	{
		if (!GetModulatorByIndex(index))
		{
			break;
		}
	}
	if (index == MODULATOR_MAX)
	{
		index = -1;
	}
	return index;
}




const char* TFXModulatorManager::GetModulatorName(int index) // FUNCTION: SHH 0x110238d0 // FUNCTION: SHH360 0x8284a738
{
	const char* pszName = 0;
	if (index >= 0 && index < MODULATOR_MAX && GetModulatorByIndex(index))
	{
		pszName = GetModulatorByIndex(index)->GetName();
	}
	return pszName;
}






int TFXModulatorManager::GetModulatorIndex(const char* pszName) // FUNCTION: SHH 0x11023930 // FUNCTION: SHH360 0x8284ab88
{
	int result = -1;
	if (pszName)
	{
		int index = -1;
		TModulator* pFirst = TPersistentData<TFXModulatorManagerPersistent>::FastGet().m_pModulatorList[0];
		for (int i = 0; i < MODULATOR_MAX; ++i)
		{
			TModulator* pMod = GetModulatorByIndex(i);
			if (pMod && pMod->IsName(pszName))
			{
				index = i;
				break;
			}
		}
		if (index == -1)
		{
			if (IEngine()->pStaticParams)
			{
				Abort(TErrorString("Could not find the correct modulator!  Ensure that '%s' exists and that you have the latest Modulators\\tablemods.cmf\nNOTE: Can be caused by multiple files sharing the same name in the path!", pszName));
			}
			else
			{
				index = 0;
			}
		}
		result = index;
	}
	else
	{





		ASSERTMSG(0, TErrorString("TModulatorManager::GetModulatorIndex() did not get passed a valid name. -DAM"));
	}
	return result;
}

int TFXModulatorManager::AddModulator(EModType modType) // FUNCTION: SHH 0x11023ac0 // FUNCTION: SHH360 0x8284b5d0
{
	int result = -1;
	if (modType != emtFunction)
	{
		int index = FindAvailableModulator();
		if (index != -1)
		{
			switch (modType)
			{
				case emtCosine:
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorCos;
					result = index;
					break;
				case emtCubic:
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorCubic;
					result = index;
					break;
				case emtLinear:
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorLinear;
					result = index;
					break;
			}
			if (result != -1)
			{
				TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[index] = 0;
			}
		}
	}
	return result;
}

int TFXModulatorManager::GetFirstCustomModulatorIndex() // FUNCTION: SHH 0x11023ce0 // FUNCTION: SHH360 0x8284a7a0
{
	return MF_LAST;
}

void TFXModulatorManager::SetFlags(int nModIndex, unsigned int dwRemove, unsigned int dwAdd) // FUNCTION: SHH 0x11023cf0 // FUNCTION: SHH360 0x8284b6d8
{
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX)
	{
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex] &= ~dwRemove;
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex] |= dwAdd;
	}
}

unsigned int TFXModulatorManager::GetFlags(int nModIndex) // FUNCTION: SHH 0x11023d90 // FUNCTION: SHH360 0x8284b768
{
	unsigned int dwFlags = 0;
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX)
	{
		dwFlags = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex];
	}

	return dwFlags;

}

bool TFXModulatorManager::ConvertModulator(int nModIndex, EModType typeConvertTo) // FUNCTION: SHH 0x11023df0 // FUNCTION: SHH360 0x8284b7d8
{
	bool bResult = false;
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX && TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex])
	{
		TModulator* pMod = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex];
		bool bCanConvert = false;
		switch (pMod->GetType())
		{
			case emtCosine:
				bCanConvert = true;
				break;
			case emtCubic:
				bCanConvert = true;
				break;
			case emtLinear:
				bCanConvert = true;
				break;
		}
		if (bCanConvert)
		{
			TModulatorTable* pOldMod = static_cast<TModulatorTable*>(pMod);
			TModulator* pNewMod;
			switch (typeConvertTo)
			{
				case emtCosine:
					pNewMod = new TModulatorCos;
					break;
				case emtCubic:
					pNewMod = new TModulatorCubic;
					break;
				case emtLinear:
					pNewMod = new TModulatorLinear;
					break;
			}
			if (pNewMod && pOldMod)
			{
				int nKnots = pOldMod->GetKnotCount();
				pNewMod->ClearKnots();
				for (int i = 0; i < nKnots; ++i)
				{
					TVector knotPos;
					if (pOldMod->GetKnotPos(i, knotPos))
					{
						pNewMod->AppendKnot(0, knotPos.x, knotPos.y);
					}
				}
				pNewMod->GenerateTable();
				pNewMod->SetName(pOldMod->GetName());
				delete TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex];
				TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex] = pNewMod;
				bResult = true;
			}
		}
	}


















	return bResult;
}

void TFXModulatorManager::SetProgrammableModulator(int nProgramModIndex, float fValue) // FUNCTION: SHH 0x11024180 // FUNCTION: SHH360 0x8284aca0
{
	TModulator* pMod = TPersistentData<TFXModulatorManagerPersistent>::FastGet().m_pModulatorList[MF_PROGRAM1 + nProgramModIndex];
	ASSERTMSG(pMod, TString("TModulatorManager::SetProgrammableModulator() failed to find a valid modulator"));
	pMod->SetProgramValue(fValue);

}

void TFXModulatorManager::Setup() // FUNCTION: SHH 0x11024270 // FUNCTION: SHH360 0x8284d080
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_PARTICLE_MODULATORTABLES, false, LoadCompiledTables, 0, 0, 0, 0, 0);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x11025220 ??_E?$TArray@UTModulatorTableArchive@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8284bb88
// FUNCTION: SHH 0x11025980 ??4TModulatorTableArchive@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8284aa58

inline TFXModulatorManagerPersistent::TFXModulatorManagerPersistent() // FUNCTION: SHH 0x11024be0 // FUNCTION: SHH360 0x8284a598
{
	m_nFuncCount = MF_LAST;
	for (int i = 0; i < m_nFuncCount; ++i)
	{
		m_pModulatorList[i] = new TModulatorFunction;
		m_pModulatorList[i]->SetFunction(static_cast<ModFunction>(i));
	}
	for (int i = m_nFuncCount; i < MODULATOR_MAX; ++i)
	{
		m_pModulatorList[i] = 0;
		m_pFlags[i] = 0;
	}
	m_nFuncCount = 0;
	m_nModCount = 0;
}

inline void TFXModulatorManagerPersistent::Clear() // FUNCTION: SHH 0x11024a60 // FUNCTION: SHH360 0x8284a668
{
	for (int i = m_nFuncCount; i < MODULATOR_MAX; ++i)
	{
		if (m_pModulatorList[i])
		{
			delete m_pModulatorList[i];
		}
		m_pModulatorList[i] = 0;
	}
}

// FUNCTION: SHH 0x11024b00 ?Init@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SA_NXZ // FUNCTION: SHH360 0x8284a7a8
// FUNCTION: SHH 0x11024d70 ?Deinit@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SA_NXZ // STUB: SHH360 0x8284ba38


// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11024e50 ??0?$TArray@UTModulatorTableArchive@@@@QAE@XZ // FUNCTION: SHH360 0x8284a898
// FUNCTION: SHH 0x11024ed0 ??1?$TArray@UTModulatorTableArchive@@@@UAE@XZ // FUNCTION: SHH360 0x8284baa8
// FUNCTION: SHH 0x11024fe0 ?OnHeapSwitch@?$TArray@UTModulatorTableArchive@@@@UAEXXZ // FUNCTION: SHH360 0x8284a8f0
// FUNCTION: SHH 0x11025020 ?OnHeapReset@?$TArray@UTModulatorTableArchive@@@@UAEXXZ // FUNCTION: SHH360 0x8284bb20
// FUNCTION: SHH 0x11025100 ??$?6UTModulatorTableArchive@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTModulatorTableArchive@@@@@Z // FUNCTION: SHH360 0x8284c618
// FUNCTION: SHH 0x11025260 ?SetLength@?$TArray@UTModulatorTableArchive@@@@QAEXHABUTModulatorTableArchive@@@Z // FUNCTION: SHH360 0x8284c3f0
// FUNCTION: SHH 0x110253b0 ?At@?$TArray@UTModulatorTableArchive@@@@QAEAAUTModulatorTableArchive@@H@Z // FUNCTION: SHH360 0x8284a938
// FUNCTION: SHH 0x110254a0 ?Add@?$TArray@UTModulatorTableArchive@@@@QAEHABUTModulatorTableArchive@@@Z // FUNCTION: SHH360 0x8284c4d0
template int TArray<TModulatorTableArchive>::Add(const TModulatorTableArchive&);
// FUNCTION: SHH 0x110256a0 ??$WriteArrayHeader@UTModulatorTableArchive@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTModulatorTableArchive@@@@@Z // FUNCTION: SHH360 0x8284ae20
// FUNCTION: SHH 0x11025760 ?Erase@?$TArray@UTModulatorTableArchive@@@@QAEXPAUTModulatorTableArchive@@0@Z // FUNCTION: SHH360 0x8284aee8
// FUNCTION: SHH 0x11025860 ?Expand@?$TArray@UTModulatorTableArchive@@@@AAEXH@Z // FUNCTION: SHH360 0x8284c348
// FUNCTION: SHH 0x11025900 ?MoveToNewBuffer@?$TArray@UTModulatorTableArchive@@@@AAEXXZ // FUNCTION: SHH360 0x8284bc40
template void TArray<TModulatorTableArchive>::MoveToNewBuffer();
// FUNCTION: SHH 0x11025a10 ?SetAllocLength@?$TArray@UTModulatorTableArchive@@@@QAEXH@Z // FUNCTION: SHH360 0x8284bcd0
// FUNCTION: SHH 0x11025b70 ?Allocate@?$TArray@UTModulatorTableArchive@@@@CAPAUTModulatorTableArchive@@H@Z // FUNCTION: SHH360 0x8284aaa0
// FUNCTION: SHH 0x11025bc0 ??$UninitializedCopy@PAUTModulatorTableArchive@@PAU1@@opt@@YAXPAUTModulatorTableArchive@@00@Z // FUNCTION: SHH360 0x8284bbd8
// FUNCTION: SHH 0x11025c90 ??$Move@PAUTModulatorTableArchive@@PAU1@@opt@@YAXPAUTModulatorTableArchive@@00@Z // FUNCTION: SHH360 0x8284bc08

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8284a6d0 ??0TModulatorTableArchive@@QAA@XZ
// FUNCTION: SHH360 0x8284a840 ?FastGet@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SAAAUTFXModulatorManagerPersistent@@XZ
// FUNCTION: SHH360 0x8284a850 ?Get_@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SAAAUTFXModulatorManagerPersistent@@PBDH@Z
// FUNCTION: SHH360 0x8284a910 ?Length@?$TArray@UTModulatorTableArchive@@@@QBAHXZ
// FUNCTION: SHH360 0x8284a918 ?Begin@?$TArray@UTModulatorTableArchive@@@@QAAPAUTModulatorTableArchive@@XZ
// FUNCTION: SHH360 0x8284a920 ?End@?$TArray@UTModulatorTableArchive@@@@QAAPAUTModulatorTableArchive@@XZ
// FUNCTION: SHH360 0x8284a9c0 ??0TModulatorTableArchive@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x8284aa38 ?IsPtrType@?$type_utils@UTModulatorTableArchive@@@@SA_NXZ
// FUNCTION: SHH360 0x8284aa40 ?IsInGlobalHeap@?$type_utils@UTModulatorTableArchive@@@@SA_NABUTModulatorTableArchive@@@Z
// FUNCTION: SHH360 0x8284aa48 ?Capacity@?$TArray@UTModulatorTableArchive@@@@QBAHXZ
// FUNCTION: SHH360 0x8284aa50 ??$DestroyOpt@PAUTModulatorTableArchive@@@detail@opt@@YAXPAUTModulatorTableArchive@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8284aac8 ??$placement_new@UTModulatorTableArchive@@U1@@@YAPAUTModulatorTableArchive@@PAXABU0@@Z
// FUNCTION: SHH360 0x8284ab50 ??1TFXModulatorManagerPersistent@@QAA@XZ
// FUNCTION: SHH360 0x8284ad70 ?Get@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SAAAUTFXModulatorManagerPersistent@@XZ
// FUNCTION: SHH360 0x8284adb8 ??_GTFXModulatorManagerPersistent@@QAAPAXI@Z
// FUNCTION: SHH360 0x8284ae10 ??A?$TArray@UTModulatorTableArchive@@@@QAAAAUTModulatorTableArchive@@H@Z
// FUNCTION: SHH360 0x8284ae18 ??$Destroy@PAUTModulatorTableArchive@@@opt@@YAXPAUTModulatorTableArchive@@0@Z
// FUNCTION: SHH360 0x8284afd0 ??$UninitializedCopyOpt@PAUTModulatorTableArchive@@PAU1@@detail@opt@@YAXPAUTModulatorTableArchive@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8284b060 ??$MoveOpt@PAUTModulatorTableArchive@@PAU1@@detail@opt@@YAXPAUTModulatorTableArchive@@00U?$IsPODTag@$0A@@01@@Z
