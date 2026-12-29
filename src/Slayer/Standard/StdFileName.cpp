// flags: /O2 /Ob2


#include <stdio.h>
#include "StdFileName.h"
#include "StdSimple.h"
#include "StdString.h"
#include "StdAssert.h"
#include "StdMem_Helper.h"
#include "StdMem_Track.h"
#include "StdCrcPathList.h"
#include "StdArchive.h"
#include "../StdOS/StdThreading.h"

// The names are from the asserts' condition text; the values from the code.
#define MAX_ROOT_LEN 64
#define MAX_PATH_LEN 160
#define MAX_FILE_LEN 48
#define MAX_EXT_LEN 10































// The names of the constant and of the buffers are not recorded, except MAX_THREAD_BULLSHIT in the assert.
#define MAX_THREAD_BULLSHIT 10

static char s_threadPathBuffer[MAX_THREAD_BULLSHIT][272];

static char* GetThreadPathBuffer() // FUNCTION: SHH360 0x827d4d50 static GetThreadPathBuffer
{
	int threadIndex = Threading_GetCurrentThreadIndex();

	ASSERTMSG(threadIndex < MAX_THREAD_BULLSHIT, "Cheers");

	return s_threadPathBuffer[threadIndex];
}




























void L_ConvertSeparators_MakeLowerCase(char* buffer) // FUNCTION: SHH 0x100b6c00 // STUB: SHH360 0x827d4de8
{
	while (*buffer)
	{

		if (*buffer == '/')
		{

			*buffer = '\\';
		}
		else if (*buffer >= 'A' && *buffer <= 'Z')
			*buffer += 'a' - 'A';

		buffer++;
	}
}

void L_ConvertSeparators(char* buffer) // FUNCTION: SHH 0x100b6c40 // FUNCTION: SHH360 0x827d4e40
{
	while (*buffer)
	{

		if (*buffer == '/')
			*buffer = '\\';
		buffer++;
	}
}









TFileName::TFileName(const TString& path, CaseType eLowerCase) // FUNCTION: SHH 0x100b96b0 // FUNCTION: SHH360 0x827d7098
{
	useCase = eLowerCase;



	Set(path);
}

TFileName::TFileName(const char* path, CaseType eLowerCase) // FUNCTION: SHH 0x100b96e0 // FUNCTION: SHH360 0x827d70d0
{
	useCase = eLowerCase;



	Set(path);
}





void TFileName::InitRoot(const TString& root, bool ignoreCase) // FUNCTION: SHH 0x100b7da0 // FUNCTION: SHH360 0x827d5c20
{
	char temp[256];

	ASSERTMSG(root.Length()!=0, TString("FILENAME ERROR: root not specified"));



	ASSERT(root.Length() < 256);
	StrCpy(temp, *root);

	if (ignoreCase)
		L_ConvertSeparators_MakeLowerCase(temp);
	else
		L_ConvertSeparators(temp);

	IStandard->base.SetRoot(temp);

	Log(TString("Root dir is now : %s", GetRoot()));
}

void TFileName::_ConvertSeparators_and_Lowercase(char* buffer) // FUNCTION: SHH 0x100b6c70 // FUNCTION: SHH360 0x827d4e78
{
	if (!useCase) L_ConvertSeparators(buffer);
	else L_ConvertSeparators_MakeLowerCase(buffer);

}


void TFileName::LowerCase(char* buffer) // FUNCTION: SHH 0x100b6cb0 // FUNCTION: SHH360 0x827d4ec8
{

	if (useCase)
	{
		while (*buffer)
		{
			if (*buffer >= 'A' && *buffer <= 'Z')
			{
				*buffer += 'a' - 'A';
			}
			buffer++;
		}
	}
}
const char* TFileName::GetRoot() // FUNCTION: SHH 0x100b6cf0 // FUNCTION: SHH360 0x827d4f18
{
	return IStandard->base.GetRoot();
}

int TFileName::GetRootLength() // FUNCTION: SHH 0x100b6d00 // FUNCTION: SHH360 0x827d4f30
{
	return IStandard->base.GetRootLength();
}

bool TFileName::RootParent() // FUNCTION: SHH 0x100b6d10 // FUNCTION: SHH360 0x827d4f48
{
	bool restore = false;
	int len = GetRootLength();

	ASSERTMSG(len!=0, TString("FILENAME ERROR: root has no content specified"));

	char tmpRoot[256];

	StrCpy(tmpRoot, GetRoot());

	if (len && tmpRoot[len - 1] == '\\')
	{
		tmpRoot[len - 1] = 0;
		restore = true;
	}

	char* p = StrRChr(tmpRoot, '\\');
	if (p) p[1] = 0;
	else
	{
		Log(TString("No Root Found in %s", tmpRoot));
		if (restore == true) tmpRoot[len - 1] = '\\';
		return false;
	}

	IStandard->base.SetRoot(tmpRoot);

	Log(TString("Root dir is now : %s", GetRoot()));

	return true;
}

bool TFileName::RootChild(const TString& child) // FUNCTION: SHH 0x100b7020 // FUNCTION: SHH360 0x827d5158
{
	ASSERTMSG(child.Length()!=0, TString("FILENAME ERROR: child has no content specified"));
	char tmpBuffer[256];
	char tmpRoot[256];
	ASSERT(child.Length() < 256);
	StrCpy(tmpBuffer, *child);



	L_ConvertSeparators_MakeLowerCase(tmpBuffer);

	StrCpy(tmpRoot, GetRoot());
	StrCat(tmpRoot, tmpBuffer);

	int len = StrLen(tmpRoot);

	if (len && tmpRoot[len - 1] != '\\')
	{
		tmpRoot[len++] = '\\';
		tmpRoot[len] = 0;
	}

	IStandard->base.SetRoot(tmpRoot);

	Log(TString("Root dir is now : %s", GetRoot()));

	return true;
}




void TFileName::Set(const char* path) // FUNCTION: SHH 0x100b9330 // FUNCTION: SHH360 0x827d6d18
{
	char workpath[272];
	StrCpy(workpath, path);

	_ConvertSeparators_and_Lowercase(workpath);

	Clear();


	char* file = StrRChr(workpath, '\\');
	if (file)
	{





		*file = 0;
		file++;


		SetFile(file);

		SetPath(workpath);
	}
	else
		SetFile(workpath);
}

void TFileName::SetPath(const char* path) // FUNCTION: SHH 0x100b8010 // FUNCTION: SHH360 0x827d5de0
{
	ASSERTMSG((path!=NULL) && (StrLen(path)<MAX_PATH_LEN), TString("FILEERROR: path <%s> overflows buffer", path));
	char pathComponent[MAX_PATH_LEN];

	StrNCpy(pathComponent, path, MAX_PATH_LEN - 1);

	_ConvertSeparators_and_Lowercase(pathComponent);


	AppendPathSeparator(pathComponent);
	if (StrChr(path, ':'))


		bAbsolutePath = true;








	pathIndex = AddToPathList(pathComponent);
}


void TFileName::SetFile(const char* file) // FUNCTION: SHH 0x100b8e80 // FUNCTION: SHH360 0x827d6990
{
	ASSERTMSG((file!=NULL) && (StrLen(file)<MAX_FILE_LEN), TString("FILEERROR: filename <%s> overflows buffer", file));

	char workpath[272];

	StrCpy(workpath, file);

	_ConvertSeparators_and_Lowercase(workpath);



	char* tmp = StrChr(workpath, ':');
	ASSERTMSG(!tmp, TString("Incoming path '%s' contains legacy ':' character!", file));

	tmp = StrRChr(workpath, '\\');
	if (tmp)
	{

		*tmp = 0;
		ChildPath(workpath);


		tmp++;
		StrCpy(workpath, tmp);
	}


	tmp = StrRChr(workpath, '.');
	if (tmp)
	{
		StrNCpy(extComponent, tmp, MAX_EXT_LEN);
		extComponent[MAX_EXT_LEN - 1] = 0;
		*tmp = 0;
	}
	StrCpy(fileComponent, workpath);
}

void TFileName::SetFileOnly(const char* file) // FUNCTION: SHH 0x100b72c0 // FUNCTION: SHH360 0x827d5338
{
	StrCpy(fileComponent, file);
	LowerCase(fileComponent);
}

void TFileName::SetExt(const char* ext) // FUNCTION: SHH 0x100b7310 // FUNCTION: SHH360 0x827d5380
{
	ASSERTMSG((ext!=NULL) && (StrLen(ext)<MAX_EXT_LEN), TString("FILEERROR: extension name <%s> overflows buffer", ext));

	if (ext[0] == 0)
	{
		extComponent[0] = 0;
		return;
	}

	if (ext[0] == '.')
	{

		StrNCpy(extComponent, ext, MAX_EXT_LEN);
		extComponent[MAX_EXT_LEN - 1] = 0;
	}
	else
	{

		extComponent[0] = '.';
		StrNCpy(extComponent + 1, ext, MAX_EXT_LEN - 1);
		extComponent[MAX_EXT_LEN - 1] = 0;
	}

	LowerCase(extComponent);
}




void TFileName::SetRoot(const TString& root) // FUNCTION: SHH 0x100b7470 // FUNCTION: SHH360 0x827d5480
{
	char buffer[256];

	ASSERTMSG(root.Length()!=0, TString("FILENAME ERROR: root not specified"));

	ASSERTMSG(root.Length()<MAX_ROOT_LEN, TString("FILEERROR: rootname overflows buffer"));


	StrCpy(buffer, *root);
	_ConvertSeparators_and_Lowercase(buffer);

	IStandard->base.SetRoot(buffer);
}

void TFileName::Set(const TString& path) // FUNCTION: SHH 0x100b9410 // FUNCTION: SHH360 0x827d6e08
{
	Set(*path);
}

void TFileName::SetPath(const TString& path) // FUNCTION: SHH 0x100b8200 // FUNCTION: SHH360 0x827d5f60
{
	SetPath(*path);
}

void TFileName::SetFile(const TString& file) // FUNCTION: SHH 0x100b9160 // FUNCTION: SHH360 0x827d6b88
{
	SetFile(*file);
}

void TFileName::SetFileOnly(const TString& file) // FUNCTION: SHH 0x100b76e0 // FUNCTION: SHH360 0x827d5608
{
	SetFileOnly(*file);
}

void TFileName::SetExt(const TString& ext) // FUNCTION: SHH 0x100b7700 // FUNCTION: SHH360 0x827d5658
{	SetExt(*ext);
}




void TFileName::Set(const TFileName& filename) // FUNCTION: SHH 0x100b9180 // FUNCTION: SHH360 0x827d6b90
{
	SetPath(filename);
	SetFileOnly(filename);
	SetExt(filename);
}

void TFileName::SetPath(const TFileName& newPath) // FUNCTION: SHH 0x100b7720 // FUNCTION: SHH360 0x827d5660
{
	pathIndex = newPath.pathIndex;
	bAbsolutePath = newPath.bAbsolutePath;
}

void TFileName::SetFile(const TFileName& newFile) // FUNCTION: SHH 0x100b8220 // FUNCTION: SHH360 0x827d5f68
{
	StrCpy(fileComponent, newFile.fileComponent);
	StrCpy(extComponent, newFile.extComponent);
}

void TFileName::SetFileOnly(const TFileName& newFile) // FUNCTION: SHH 0x100b8260 // FUNCTION: SHH360 0x827d5fb8
{
	StrCpy(fileComponent, newFile.fileComponent);
}

void TFileName::SetExt(const TFileName& newExt) // FUNCTION: SHH 0x100b8280 // FUNCTION: SHH360 0x827d5fc8
{
	StrNCpy(extComponent, newExt.extComponent, sizeof(extComponent) - 1);
	extComponent[sizeof(extComponent) - 1] = 0;
}





void TFileName::GetFullFilePath(char* pOutput) const // FUNCTION: SHH 0x100b91d0 // FUNCTION: SHH360 0x827d6bf8
{
	_GetFullFilePath_OptionalErrors(pOutput, true);
}


const char* TFileName::GetFullFilePath() const // FUNCTION: SHH 0x100b91f0 // FUNCTION: SHH360 0x827d6c00
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, true);
	return buffer;
}






void TFileName::_GetFullFilePath_OptionalErrors(char* fullPathName, bool bLogErrors) const // FUNCTION: SHH 0x100b82b0 // FUNCTION: SHH360 0x827d6008
{
	if (bAbsolutePath)
	{

		StrCpy(fullPathName, GetPath());
		StrCat(fullPathName, fileComponent);
		StrCat(fullPathName, extComponent);

		return;
	}
	if (bLogErrors && fileComponent[0] == 0)
	{
		Warning(WARNING_Programming, TString("FILENAME ERROR: no file name specified"));
	}

	StrCpy(fullPathName, GetRoot());
	const char* path = GetPath();

	int len = StrLen(fullPathName);
	if (len == 0)
	{
		if (bLogErrors)
			Log(TString("FILENAME ERROR: no root directory specified, forced to using relative for this file operation: %s", fullPathName));
	}
	else
	{


		bool rootSeparator = fullPathName[len - 1] == '\\';


		bool pathSeparator = path[0] == '\\';


		if (rootSeparator && pathSeparator)
		{
			fullPathName[len - 1] = 0;
		}
		else if (!rootSeparator && !pathSeparator)
		{

			fullPathName[len] = '\\';
			fullPathName[len + 1] = 0;
		}
	}

	StrCat(fullPathName, path);
	StrCat(fullPathName, fileComponent);
	StrCat(fullPathName, extComponent);

}


const char* TFileName::GetFullPath(AppendPathType appendSeparator) const // FUNCTION: SHH 0x100b8550 // FUNCTION: SHH360 0x827d61f0
{
	char* buffer = GetThreadPathBuffer();

	if (bAbsolutePath)
	{
		return GetPath();
	}



	ASSERTMSG(GetRootLength()!=0, TString("FILENAME ERROR: no root directory"));

	StrCpy(buffer, GetRoot());

	StrCat(buffer, GetPath());
	if (appendSeparator == DONT_APPEND_SEPARATOR)
	{
		int len = StrLen(buffer);


		if (len)
			buffer[len - 1] = 0;
	}


	return buffer;
}

const char* TFileName::GetLastDirName() const // FUNCTION: SHH 0x100b8700 // FUNCTION: SHH360 0x827d6310
{
	char* buffer = GetThreadPathBuffer();


	char* path = (char*)GetPath();





	int len = StrLen(path);
	if (len && path[len - 1] == '\\')
		path[len - 1] = 0;


	char* dir = StrRChr(path, '\\');
	if (dir == NULL)
		StrCpy(buffer, path);
	else
		StrCpy(buffer, dir + 1);


	if (len && path[len - 1] == 0)
		path[len - 1] = '\\';

	return buffer;
}

char TFileName::WrongSeparator() // FUNCTION: SHH 0x100b7740 // FUNCTION: SHH360 0x827d5678
{
	return '/';
}

char TFileName::CorrectSeparator() // FUNCTION: SHH 0x100b7750 // FUNCTION: SHH360 0x827d5680
{
	return '\\';
}


const char* TFileName::ErrorPath() const // FUNCTION: SHH 0x100b87a0 // FUNCTION: SHH360 0x827d63c0
{
	char* buffer = GetThreadPathBuffer();

	_GetFullFilePath_OptionalErrors(buffer, false);
	return buffer;
}



const char* TFileName::GetFilePath(AppendFileType appendExt) const // FUNCTION: SHH 0x100b9210 // FUNCTION: SHH360 0x827d6c50
{
	char* buffer = GetThreadPathBuffer();


	if (!bAbsolutePath)
	{
		StrCpy(buffer, GetPath());
		StrCat(buffer, fileComponent);

		if (appendExt == KEEP_EXT)
			StrCat(buffer, extComponent);
	}
	else
	{
		GetFullFilePath();
	}

	return buffer;
}


const char* TFileName::GetFile(AppendFileType appendExt) const // FUNCTION: SHH 0x100b7760 // FUNCTION: SHH360 0x827d5688
{
	if (appendExt == REMOVE_EXT)
		return fileComponent;

	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}

const char* TFileName::GetPath() const // FUNCTION: SHH 0x100b87c0 // FUNCTION: SHH360 0x827d6410
{
	return GetPathFromIndex();
}

const char* TFileName::GetExt(bool addExtSeparator) const // FUNCTION: SHH 0x100b77b0 // FUNCTION: SHH360 0x827d56e8
{
	if (addExtSeparator != true)
		if (extComponent[0])
			return extComponent + 1;
	return extComponent;
}





const char* TFileName::GetAllComponents() const // FUNCTION: SHH 0x100b87f0 // FUNCTION: SHH360 0x827d6458
{
	char* buffer = GetThreadPathBuffer();

	StrCpy(buffer, GetPath());
	StrCat(buffer, fileComponent);
	StrCat(buffer, extComponent);
	return buffer;
}








int TFileName::GetExtLen(bool addExtSeparator) const // FUNCTION: SHH 0x100b77d0 // FUNCTION: SHH360 0x827d5710
{
	int len = StrLen(extComponent);


	if (!addExtSeparator && len)
		len--;

	return len;
}
int TFileName::GetFileLen() const // FUNCTION: SHH 0x100b7800 // FUNCTION: SHH360 0x827d5758
{
	return StrLen(fileComponent);
}

int TFileName::GetPathLen() const // FUNCTION: SHH 0x100b8850 // FUNCTION: SHH360 0x827d64d8
{
	return StrLen(GetPath());
}

int TFileName::GetFilePathLen() const // FUNCTION: SHH 0x100b92a0 // FUNCTION: SHH360 0x827d6cf0
{

	return StrLen(GetFilePath(KEEP_EXT));
}






bool TFileName::ParentPath() // FUNCTION: SHH 0x100b8880 // FUNCTION: SHH360 0x827d6520
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char pathComponent[MAX_PATH_LEN];

	StrCpy(pathComponent, GetPath());

	if (pathComponent[0] == 0) return false;

	RemovePathSeparator(pathComponent);
	char* p = StrRChr(pathComponent, '\\');

	if (p)
		p[1] = 0;
	else pathComponent[0] = 0;


	pathIndex = AddToPathList(pathComponent);

	return true;
}

bool TFileName::ChildPath(const char* child) // FUNCTION: SHH 0x100b8a50 // FUNCTION: SHH360 0x827d6678
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char pathComponent[MAX_PATH_LEN];

	if (child[0] == '\\') child++;


	StrCpy(pathComponent, GetPath());

	AppendPathSeparator(pathComponent);

	StrCat(pathComponent, child);

	LowerCase(pathComponent);

	AppendPathSeparator(pathComponent);

	pathIndex = AddToPathList(pathComponent);

	return true;
}

bool TFileName::ChildPath(const TString& child) // FUNCTION: SHH 0x100b8c60 // FUNCTION: SHH360 0x827d67f8
{
	return ChildPath(*child);
}

void TFileName::PathAppend(int number) // FUNCTION: SHH 0x100b8c80 // FUNCTION: SHH360 0x827d6800
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char pathComponent[MAX_PATH_LEN];


	sprintf(pathComponent, "%s%d", GetPath(), number);

	pathIndex = AddToPathList(pathComponent);
}

void TFileName::FileAppend(const TString& appendText) // FUNCTION: SHH 0x100b7810 // FUNCTION: SHH360 0x827d5760
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));

	StrCat(fileComponent, *appendText);

}

void TFileName::FileAppend(const char* appendText) // FUNCTION: SHH 0x100b7920 // FUNCTION: SHH360 0x827d57f8
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));

	StrCat(fileComponent, appendText);
}

void TFileName::FileAppend(int number) // FUNCTION: SHH 0x100b7a30 // FUNCTION: SHH360 0x827d5890
{
	ASSERTMSG(!bAbsolutePath, TString("FILEERROR: path is absolute, cannot modify"));
	char tmpStr[32];


	sprintf(tmpStr, "%d", number);

	StrCat(fileComponent, tmpStr);
}

bool TFileName::isFileType(const char* compare) const // FUNCTION: SHH 0x100b7b50 // FUNCTION: SHH360 0x827d5950
{

	if (compare[0] == '.')
	{
		return StrICmp(extComponent, compare) == 0;
	}
	else
	{
		return StrICmp(extComponent + 1, compare) == 0;
	}
}

bool TFileName::CompareFile(const TFileName& test) const // FUNCTION: SHH 0x100b7ba0 // FUNCTION: SHH360 0x827d5990
{
	return StrCmp(fileComponent, test.fileComponent) == 0;
}

bool TFileName::ComparePath(const TFileName& test) const // FUNCTION: SHH 0x100b7bd0 // FUNCTION: SHH360 0x827d59c0
{
	return pathIndex == test.pathIndex;
}

bool TFileName::ComparePathFile(const TFileName& test) const // FUNCTION: SHH 0x100b8e00 // FUNCTION: SHH360 0x827d68f8
{
	return Compare(test, COMPARE_PATH | COMPARE_FILE | COMPARE_EXT);
}

bool TFileName::Compare(const TFileName& test, int with) const // FUNCTION: SHH 0x100b7bf0 // FUNCTION: SHH360 0x827d59e0
{
	if ((with & COMPARE_PATH) && !ComparePath(test))
		return false;
	if ((with & COMPARE_FILE) && !CompareFile(test))
		return false;
	if ((with & COMPARE_EXT) && StrCmp(GetExt(false), test.GetExt(false)) != 0)
		return false;

	return true;
}
void TFileName::AppendPathSeparator(char* pathComponent) // FUNCTION: SHH 0x100b7c80 // FUNCTION: SHH360 0x827d5a98
{
	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] != '\\')
	{
		pathComponent[len] = '\\';

		pathComponent[len + 1] = 0;
	}
}

void TFileName::RemovePathSeparator(char* pathComponent) // FUNCTION: SHH 0x100b7cb0 // FUNCTION: SHH360 0x827d5af0
{
	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] == '\\')
	{
		pathComponent[len - 1] = 0;
	}
}


bool TFileName::ErrorCheckFile() // FUNCTION: SHH 0x100b7ce0 // FUNCTION: SHH360 0x827d5b40
{





































	return false;
}





short TFileName::AddToPathList(char* path) // FUNCTION: SHH 0x100b7cf0 // FUNCTION: SHH360 0x827d5b48
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->AddString(path);
}

const char* TFileName::GetPathFromIndex() const // FUNCTION: SHH 0x100b7d10 // FUNCTION: SHH360 0x827d5b90
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetString(pathIndex);
}

unsigned int TFileName::GetCrc32FromIndex() const // FUNCTION: SHH 0x100b7d40 // FUNCTION: SHH360 0x827d5bd8
{
	TCrcPathList* pPathList = IStandard->base.GetPathList();
	return pPathList->GetCrc32(pathIndex);
}








TArchive& operator<<(TArchive& archive, TFileName& fileName) // FUNCTION: SHH 0x100b9430 // FUNCTION: SHH360 0x827d6e10
{
	archive.LabelBegin("TFileName");

	if (archive.IsReading())
	{
		int len;
		archive << len;
		if (len == 0)
		{
			fileName.Clear();
		}
		else
		{
			char buffer[1024];

			ASSERTMSG(len < 1024, TString("Filename length > 1024 characters: probably corrupt pack file!"));
			archive.Serialize(buffer, len);



			buffer[len] = 0;

			fileName.Clear();
			fileName.Set(buffer);
		}
	}
	else
	{
		const char* path = fileName.GetAllComponents();
		int len = StrLen(path);
		archive << len;
		if (len)
			archive.Serialize((void*)path, len);
	}
	archive.LabelEnd();

	return archive;
}

TArchive& operator<<(TArchive& archive, TFileName*& pFilename) // FUNCTION: SHH 0x100b9620 // FUNCTION: SHH360 0x827d6fd8
{
	if (archive.IsReading())
	{
		if (pFilename == NULL)
			pFilename = new TFileName;
	}

	archive << *pFilename;

	return archive;
}
