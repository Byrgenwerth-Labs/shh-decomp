#include "RndDirectory.h"
#include "../../../Standard/StdString.h"
#include "Slayer/Standard/StdHashString.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdFile.h"
unsigned int TRndDirectory::m_numAddedDirectories;
unsigned int TRndDirectory::m_numAddedFilenames;
TString* TRndDirectory::m_pWorkingPath;
THashString<TString, 1000>* TRndDirectory::m_pDirectoryHash;
THashString<TRndDirectoryStatus, 1000>* TRndDirectory::m_pScannedDirectories;
void* TRndDirectory::m_pTree;
// flags-x360: /GS-
#include "StdDynArray.hpp"
#include "../../../StdOS/PC/pcStdFile.h"
#include "StdFileName.h"
// include: c:\slayer\PC
#include "../../../StdAssetManagement/AssetTree.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "../../../StdAssetManagement/PackageUtilities.h"
static bool gUseXMLFile = true; static bool gActuallyScanDirectories = true;
void TRndDirectory::Init() // FUNCTION: SHH 0x11149200 // FUNCTION: SHH360 0x82967258
{
	ASSERTMSG(!m_pDirectoryHash && !m_pScannedDirectories, "The TRndDirectory subsystem was attempted to be initialized more than once");
	m_numAddedDirectories = 0;

	m_pDirectoryHash = new THashString<TString, 1000>;
	m_numAddedFilenames = 0;
	m_pScannedDirectories = new THashString<TRndDirectoryStatus, 1000>;

}



void TRndDirectory::Shutdown() // FUNCTION: SHH 0x111493f0 // FUNCTION: SHH360 0x82967370
{
	delete m_pDirectoryHash;
	m_pDirectoryHash = 0;
	delete m_pScannedDirectories;
	m_pScannedDirectories = 0;
	delete m_pWorkingPath;
	m_pWorkingPath = 0;
	if (m_pTree)
	{
		delete m_pTree;
		m_pTree = 0;
	}



}



TRndDirectory::TRndDirectory() // FUNCTION: SHH 0x111494e0 // FUNCTION: SHH360 0x82966b40
{
}



TRndDirectory::~TRndDirectory() // FUNCTION: SHH 0x11149500 // FUNCTION: SHH360 0x82966b50
{
}






void TRndDirectory::SetScanningMethod(bool useXMLFile, bool actuallyScanDirectories) // FUNCTION: SHH 0x11149520 // FUNCTION: SHH360 0x82966b60
{
	gUseXMLFile = useXMLFile;
	gActuallyScanDirectories = actuallyScanDirectories;
}



bool AMostRecentThanB(SystemTimestamp& a, SystemTimestamp& b) // FUNCTION: SHH 0x11149540 // FUNCTION: SHH360 0x82966b78
{
	if (a.Year < b.Year)
	{
		return false;
	}
	if (a.Year > b.Year)
	{
		return true;
	}
	if (a.Month < b.Month)
	{
		return false;
	}
	if (a.Month > b.Month)
	{
		return true;
	}
	if (a.Day < b.Day)
	{
		return false;
	}
	if (a.Day > b.Day)
	{
		return true;
	}
	if (a.Hour < b.Hour)
	{
		return false;
	}
	if (a.Hour > b.Hour)
	{
		return true;
	}
	if (a.Minute < b.Minute)
	{
		return false;
	}
	if (a.Minute > b.Minute)
	{
		return true;
	}
	if (a.Second < b.Second)
	{
		return false;
	}
	if (a.Second > b.Second)
	{
		return true;
	}
	if (a.Milliseconds < b.Milliseconds)
	{
		return false;
	}
	if (a.Milliseconds > b.Milliseconds)
	{
		return true;
	}
	return false;
}



void TRndDirectory::SetWorkingPath(const TString& workingPath) // FUNCTION: SHH 0x11149690 // FUNCTION: SHH360 0x82969010
{
	char workingPathBuf[1024];
	StrCpy(workingPathBuf, *workingPath);

	if (workingPathBuf[strlen(workingPathBuf) - 1] == '\\' || workingPathBuf[strlen(workingPathBuf) - 1] == '/')
		workingPathBuf[strlen(workingPathBuf) - 1] = 0;

	if (m_pWorkingPath)
		delete m_pWorkingPath;
	m_pWorkingPath = new TString;
	*m_pWorkingPath = TString(workingPathBuf);

	if (m_pTree)
		delete m_pTree;
	m_pTree = 0;
#ifdef _XBOX
	m_pTree = new PackageSystem::TAssetTree;
	PackageSystem::Deserialize(*TString("%s\\assets_xenon.xml", workingPathBuf), "AssetTree", *static_cast<PackageSystem::TAssetTree*>(m_pTree), false);
#else

	unsigned char newestIndex = 0xff;
	SystemTimestamp newestTime;
	memset(&newestTime, 0, sizeof(newestTime));
	FileData assetFileData;

	if (StdFile::Exists(*TString("%s\\assets_pc.xml", workingPathBuf), false))
	{
		StdFile::TimeAndDate(*TString("%s\\assets_pc.xml", workingPathBuf), &assetFileData);
		if (AMostRecentThanB(assetFileData.write, newestTime))
		{
			newestTime = assetFileData.write;
			newestIndex = 0;
		}
	}

	if (StdFile::Exists(*TString("%s\\assets_xenon.xml", workingPathBuf), false))
	{
		StdFile::TimeAndDate(*TString("%s\\assets_xenon.xml", workingPathBuf), &assetFileData);
		if (AMostRecentThanB(assetFileData.write, newestTime))
		{
			newestTime = assetFileData.write;
			newestIndex = 1;
		}
	}

	if (StdFile::Exists(*TString("%s\\assets_ps3.xml", workingPathBuf), false))
	{
		StdFile::TimeAndDate(*TString("%s\\assets_ps3.xml", workingPathBuf), &assetFileData);
		if (AMostRecentThanB(assetFileData.write, newestTime))
		{
			newestTime = assetFileData.write;
			newestIndex = 2;
		}
	}

	if (newestIndex == 0)
	{
		m_pTree = new PackageSystem::TAssetTree;
		PackageSystem::Deserialize(*TString("%s\\assets_pc.xml", workingPathBuf), "AssetTree", *static_cast<PackageSystem::TAssetTree*>(m_pTree), false);
	}
	else if (newestIndex == 1)
	{
		m_pTree = new PackageSystem::TAssetTree;
		PackageSystem::Deserialize(*TString("%s\\assets_xenon.xml", workingPathBuf), "AssetTree", *static_cast<PackageSystem::TAssetTree*>(m_pTree), false);
	}
	else if (newestIndex == 2)
	{
		m_pTree = new PackageSystem::TAssetTree;
		PackageSystem::Deserialize(*TString("%s\\assets_ps3.xml", workingPathBuf), "AssetTree", *static_cast<PackageSystem::TAssetTree*>(m_pTree), false);
	}
#endif












}



void TRndDirectory::InvalidateDirectories() // FUNCTION: SHH 0x11149fc0 // FUNCTION: SHH360 0x82967ec8
{
	m_numAddedDirectories = 0;
	m_pScannedDirectories->Clear();
	m_numAddedFilenames = 0;
	m_pDirectoryHash->Clear();

}




bool TRndDirectory::FindIfFileExistsAndRescan(const TString& originalDirectoryPath, TString& foundDirectoryPath, const TString& filename) // FUNCTION: SHH 0x1114a000 // FUNCTION: SHH360 0x829685b0
{
	TString fullPath = foundDirectoryPath + filename;
	if (!StdFile::Exists(*fullPath, false))
	{
		InvalidateDirectories();
		if (ScanDirectoryForFilename(originalDirectoryPath, filename))
		{
			if (m_pDirectoryHash->Find(foundDirectoryPath, *filename))
			{
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	return true;
}



bool TRndDirectory::ScanDirectoryForFilename(const TString& directoryPath, const TString& filename) // FUNCTION: SHH 0x1114a100 // FUNCTION: SHH360 0x82968188
{
	TString modifiedPath;
	modifiedPath = directoryPath;
	modifiedPath.ReplaceCharacter('/', '\\');
	modifiedPath = modifiedPath + TString("\\");

	TRndDirectoryStatus directoryStatus = RND_DIRECTORY_NOT_SCANNED;
	m_pScannedDirectories->Find(directoryStatus, *modifiedPath);
	if (directoryStatus != RND_DIRECTORY_SCANNED_FILENAMES_AND_DIRECTORIES)
	{
		TArray<TRefFile*> destList;
		TString scanPath = modifiedPath + TString("*.*");
		Dir_Find(destList, scanPath, true, true, false);
		if (directoryStatus != RND_DIRECTORY_SCANNED_FILENAMES)
		{
			bool found = false;
			for (unsigned int i = 0; i < (unsigned int)destList.Length(); ++i)
			{
				if (!(destList[i]->attr & TRefFile::Directory))
				{
					m_pDirectoryHash->Replace(destList[i]->name.GetBufPtr(), modifiedPath);
					++m_numAddedFilenames;
					if (StrICmp(destList[i]->name.GetBufPtr(), filename.GetBufPtr()) == 0)
						found = true;
				}
			}
			m_pScannedDirectories->Replace(*modifiedPath, RND_DIRECTORY_SCANNED_FILENAMES);
			if (found)
			{
				ClearAndDelete(destList);
				return true;
			}
		}

		for (unsigned int i = 0; i < (unsigned int)destList.Length(); ++i)
		{
			if (destList[i]->attr & TRefFile::Directory)
			{
				bool bFound = ScanDirectoryForFilename(modifiedPath + destList[i]->name, filename);
				if (bFound == true)
				{
					ClearAndDelete(destList);
					return true;
				}
			}
		}
		m_pScannedDirectories->Replace(*modifiedPath, RND_DIRECTORY_SCANNED_FILENAMES_AND_DIRECTORIES);
		++m_numAddedDirectories;
		ClearAndDelete(destList);
	}
	return false;
}



bool TRndDirectory::GetPathOfFilename(TString& returnedPath, const TString& filenameWithoutPath) // FUNCTION: SHH 0x1114a580 // FUNCTION: SHH360 0x82968688
{
	if (m_pTree && gUseXMLFile)
	{
		TFileName filenameNoPath(filenameWithoutPath);
		TFileName returnedFilename;
		int resourceType = -1;
		if (StrICmp(filenameNoPath.GetExt(false), "syt") == 0 || StrICmp(filenameNoPath.GetExt(false), "x2_syt") == 0 || StrICmp(filenameNoPath.GetExt(false), "p3_syt") == 0)
			resourceType = 4;
		else if (StrICmp(filenameNoPath.GetExt(false), "mat") == 0)
			resourceType = 3;
		else if (StrICmp(filenameNoPath.GetExt(false), "mdl") == 0 || StrICmp(filenameNoPath.GetExt(false), "x2_mdl") == 0 || StrICmp(filenameNoPath.GetExt(false), "p3_mdl") == 0 || StrICmp(filenameNoPath.GetExt(false), "pc_mdl") == 0)
			resourceType = 2;
		else if (StrICmp(filenameNoPath.GetExt(false), "sct") == 0)
			resourceType = 1;
		else if (StrICmp(filenameNoPath.GetExt(false), "mys") == 0)
			resourceType = 0;

		if (resourceType != -1 && ((PackageSystem::TAssetTree*)m_pTree)->QueryAssetPath(filenameNoPath.GetFile(REMOVE_EXT), resourceType, returnedFilename))
		{
			TString fullFilename(returnedFilename.GetFullFilePath());
			if (resourceType == 2 && (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)))
#ifdef _XBOX
				fullFilename.Path_ReplaceExtension("x2_mdl");
#else
				fullFilename.Path_ReplaceExtension("pc_mdl");
#endif
			if (StdFile::Exists(fullFilename.GetBufPtr(), false))
			{
				const char* pPath = returnedFilename.GetFullPath(static_cast<AppendPathType>(0));
				returnedPath = TString(pPath);
				return true;
			}
		}
	}
	if (m_pTree && gUseXMLFile && !gActuallyScanDirectories)
		return false;

	TString path;
	if (m_pDirectoryHash->Find(path, filenameWithoutPath.GetBufPtr()))
	{
		returnedPath = path;
		return FindIfFileExistsAndRescan(*m_pWorkingPath, returnedPath, filenameWithoutPath);
	}





	ASSERT(m_pWorkingPath);
	if (ScanDirectoryForFilename(*m_pWorkingPath, filenameWithoutPath) == true)
	{
		if (m_pDirectoryHash->Find(path, filenameWithoutPath.GetBufPtr()))
		{
			returnedPath = path;
			return FindIfFileExistsAndRescan(*m_pWorkingPath, returnedPath, filenameWithoutPath);
		}
	}
	else
	{
		InvalidateDirectories();
		bool found = ScanDirectoryForFilename(*m_pWorkingPath, filenameWithoutPath);
		if (found)
		{
			if (m_pDirectoryHash->Find(path, filenameWithoutPath.GetBufPtr()))
			{
				returnedPath = path;
				return true;
			}
		}
	}
	return false;































































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1114b100 ??_ETRndDirectory@@UAEPAXI@Z // FUNCTION: SHH360 0x82967438
// FUNCTION: SHH 0x1114baa0 ??_G?$THashString@UTString@@$0DOI@@@UAEPAXI@Z // FUNCTION: SHH360 0x82967fa0
// FUNCTION: SHH 0x1114bba0 ??_G?$THashString@W4TRndDirectoryStatus@@$0DOI@@@UAEPAXI@Z // FUNCTION: SHH360 0x82967d48

// FUNCTION: SHH 0x1114b140 ?Find@?$THashString@UTString@@$0DOI@@@QBE_NAAUTString@@PBD@Z // FUNCTION: SHH360 0x82967480
// FUNCTION: SHH 0x1114b4c0 ?Clear@?$THashString@UTString@@$0DOI@@@QAEXXZ // FUNCTION: SHH360 0x82967b68
// FUNCTION: SHH 0x1114b950 ?Clear@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QAEXXZ // FUNCTION: SHH360 0x829678a8
// FUNCTION: SHH 0x1114bae0 ??1?$THashString@UTString@@$0DOI@@@UAE@XZ // FUNCTION: SHH360 0x82967f18
// FUNCTION: SHH 0x1114bbe0 ??1?$THashString@W4TRndDirectoryStatus@@$0DOI@@@UAE@XZ // FUNCTION: SHH360 0x82967c78
// FUNCTION: SHH 0x1114bca0 ?HashKey@?$THashString@UTString@@$0DOI@@@QBEIPBD@Z // FUNCTION: SHH360 0x82966d48
// FUNCTION: SHH 0x1114bd70 ?HashKey@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QBEIPBD@Z // FUNCTION: SHH360 0x82966e38
// FUNCTION: SHH 0x1114be40 ??1?$THashAllocator@W4TRndDirectoryStatus@@@@QAE@XZ // FUNCTION: SHH360 0x82967038
// FUNCTION: SHH 0x1114bf60 ?Free@?$THashAllocator@W4TRndDirectoryStatus@@@@IAE?AU?$THashNode@W4TRndDirectoryStatus@@@@PAU2@@Z // FUNCTION: SHH360 0x82967108

// FUNCTION: SHH 0x1114b200 ?Replace@?$THashString@UTString@@$0DOI@@@QAEXPBDUTString@@@Z // FUNCTION: SHH360 0x82967520
// FUNCTION: SHH 0x1114b640 ?Find@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QBE_NAAW4TRndDirectoryStatus@@PBD@Z // FUNCTION: SHH360 0x829676b0
// FUNCTION: SHH 0x1114b700 ?Replace@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QAEXPBDW4TRndDirectoryStatus@@@Z // FUNCTION: SHH360 0x82967748
// FUNCTION: SHH 0x1114bea0 ?Allocate@?$THashAllocator@W4TRndDirectoryStatus@@@@QAEPAU?$THashNode@W4TRndDirectoryStatus@@@@XZ // FUNCTION: SHH360 0x82967090

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82966c50 ??0?$THashString@UTString@@$0DOI@@@QAA@_NPAU?$THashAllocator@UTString@@@@@Z
// FUNCTION: SHH360 0x82966cc8 ??0?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QAA@_NPAU?$THashAllocator@W4TRndDirectoryStatus@@@@@Z
// FUNCTION: SHH360 0x82966d40 ??1?$THashNode@UTString@@@@QAA@XZ
// FUNCTION: SHH360 0x82966dd8 ?Compare@?$THashString@UTString@@$0DOI@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x82966ec8 ?Compare@?$THashString@W4TRndDirectoryStatus@@$0DOI@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x82966f28 ??0?$THashNode@UTString@@@@QAA@XZ
// FUNCTION: SHH360 0x82966f68 ?Allocate@?$THashAllocator@UTString@@@@QAAPAU?$THashNode@UTString@@@@XZ
// FUNCTION: SHH360 0x82966fe0 ?Free@?$THashAllocator@UTString@@@@QAAPAU?$THashNode@UTString@@@@PAU2@@Z
// FUNCTION: SHH360 0x82967020 ??0?$THashNode@W4TRndDirectoryStatus@@@@QAA@XZ
// FUNCTION: SHH360 0x82967148 ??_E?$THashNode@UTString@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x829671e8 ??$Serialize@UTAssetTree@PackageSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82967200 ??$Serialize@UTAssetTree@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82967208 ??$Serialize@UTAssetTree@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82967210 ??$Deserialize@UTAssetTree@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82967228 ??$Deserialize@UTAssetTree@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82967240 ??$Deserialize@UTAssetTree@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x829679b0 ??_G?$THashNode@UTString@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82967a00 ??_G?$THashAllocator@W4TRndDirectoryStatus@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82967a78 ??1?$THashAllocator@UTString@@@@QAA@XZ
// FUNCTION: SHH360 0x82967b00 ??$Deserialize@UTAssetTree@PackageSystem@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82967cf8 ??_G?$THashAllocator@UTString@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82967d98 ??$Deserialize@UTAssetTree@PackageSystem@@@TXMLPropertyFormatter@@AAAXPBDAAUTAssetTree@PackageSystem@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82967ff0 ??$XML_DeserializeText@UTAssetTree@PackageSystem@@@TXMLPropertyArchiveHandler@@QAA_NPBDAAUTAssetTree@PackageSystem@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH360 0x829680b0 ??$Serialize@UTAssetTree@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTAssetTree@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82968518 ??$Serialize@UTAssetTree@PackageSystem@@@TXMLPropertyFormatter@@AAAXPBDAAUTAssetTree@PackageSystem@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82968d70 ??$Deserialize@UTAssetTree@PackageSystem@@@PackageSystem@@YA_NPBD0AAUTAssetTree@0@_N@Z
