#ifdef _XBOX
#include "StdMem_CallstackHelper.h"
#include "StdMem_Helper.h"
#include "StdAssert.h"
#include "StdMemory.h"
#include <xtl.h>
#include <xbdm.h>
#include <stdio.h>
#include <algorithm>

TMemoryGroup Mem_GetCategoryGroup(short CategoryIndex);

// GLOBAL: SHH360 0x83657971
bool s_initialized = false;

// FUNCTION: SHH360 0x82c4ce10 ??$swap@E@std@@YAXAAE0@Z



// GLOBAL: SHH360 0x83657972
bool s_initTried = false;
static bool s_logCallstacks = true;































// FUNCTION: SHH360 0x82c4cfb8 ??$ByteReverse@K@@YAXAAK@Z
// FUNCTION: SHH360 0x82c4cfe0 ??$ByteReverse@G@@YAXAAG@Z
template <class T>
void ByteReverse(T& data)
{
	unsigned char* bytes = reinterpret_cast<unsigned char*>(&data);
	for (unsigned int i = 0; i < sizeof(data) / 2; ++i)
	{
		std::swap(bytes[i], bytes[sizeof(data) - i - 1]);
	}
}

void TStdMem_CallstackHelper::GetCurrentCallstackAsString(char* szBuffer, unsigned int nMaxLen, unsigned int nSkip) // FUNCTION: SHH360 0x82c4ce28
{
	void* pAddresses[15];
	SaveStackTrace(pAddresses, 15, nSkip);

	GetCallstackAsString(pAddresses, 15, szBuffer, nMaxLen);
}

void TStdMem_CallstackHelper::GetCallstackAsString(void** pAddresses, unsigned int nCallstackLevels, char* szBuffer, unsigned int nMaxLen) // FUNCTION: SHH360 0x82c4cbe8
{
	ASSERT(szBuffer);
	szBuffer[0] = 0;
	for (unsigned int i = 0; i < nCallstackLevels; ++i)
	{
		char szAddress[32];
		sprintf(szAddress, "%08X ", pAddresses[i]);
		StrCat(szBuffer, szAddress);
	}
}

void TStdMem_CallstackHelper::GetCurrentCallstackAddresses(unsigned int* pAddresses, unsigned int nCallstackLevels, unsigned int nSkip) // FUNCTION: SHH360 0x82c4ceb0
{
	SaveStackTrace(reinterpret_cast<void**>(pAddresses), nCallstackLevels, nSkip);
}

void TStdMem_CallstackHelper::SaveStackTrace(void** pAddresses, unsigned int nCallstackLevels, unsigned int nSkip) // FUNCTION: SHH360 0x82c4cc80
{
	// The original clears just the first pointer before copying the trace.
	MemSet(pAddresses, 0, sizeof(pAddresses));

	static void* addresses[64];

	MemSet(addresses, 0, sizeof(addresses));
	DmCaptureStackBackTrace(nCallstackLevels + nSkip, addresses);
	MemCpy(pAddresses, addresses + nSkip, nCallstackLevels * sizeof(void*));
}




void WriteModuleDetails(void* hFile) // STUB: SHH360 0x82c4cff8 // The debug signature byte swaps use a different register order.
{
	DWORD writeCount = 0;
	char buffer[1000];
	if (s_initialized || s_initTried)
		return;

	s_initTried = true;
	const char* header = "; List of loaded modules\r\n";




	WriteFile(hFile, header, StrLen(header), &writeCount, 0);

	DMN_MODLOAD modLoad;
	PDM_WALK_MODULES pWalkMod = 0;




	while (DmWalkLoadedModules(&pWalkMod, &modLoad) == XBDM_NOERR)
	{
		DM_PDB_SIGNATURE signature = { 0 };
		DmFindPdbSignature(modLoad.BaseAddress, &signature);








		sprintf_s(buffer, "%s\r\n", modLoad.Name);
		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);


		sprintf_s(buffer, "%s\r\n", signature.Path);
		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);



		sprintf_s(buffer, "%p, %08X, %08X, ", modLoad.BaseAddress, modLoad.Size, modLoad.TimeStamp);
		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);

		ByteReverse(signature.Age);
		ByteReverse(signature.Guid.Data1);
		ByteReverse(signature.Guid.Data2);
		ByteReverse(signature.Guid.Data3);

		sprintf_s(buffer, "{%08X-%04X-%04X-%02X %02X-%02X %02X %02X %02X %02X %02X}, %d\r\n",
			signature.Guid.Data1, signature.Guid.Data2, signature.Guid.Data3,
			signature.Guid.Data4[0], signature.Guid.Data4[1], signature.Guid.Data4[2], signature.Guid.Data4[3],
			signature.Guid.Data4[4], signature.Guid.Data4[5], signature.Guid.Data4[6], signature.Guid.Data4[7],
			signature.Age);



		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);
	}






	DmCloseLoadedModules(pWalkMod);

	const char* footer = "ModuleEnd\r\n\r\n; CallStacks:\r\n";
	WriteFile(hFile, footer, StrLen(footer), &writeCount, 0);


	s_initialized = true;

}

void WriteAddressData(void* hFile, int nTraceID, int nCatID, int nAddresses, int nStartAt, void** pAddresses) // FUNCTION: SHH360 0x82c4cf18
{
	if (hFile == INVALID_HANDLE_VALUE)
		return;

	DWORD writeCount = 0;
	char buffer[100];

	for (unsigned int i = nStartAt; i < nAddresses; ++i)
	{
		sprintf_s(buffer, "\t%08X\r\n", pAddresses[i]);
		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);
	}
}

void TStdMem_CallstackHelper::WriteNodeStackTrace(void* hFile, TMemCategoryNode* pNode) // STUB: SHH360 0x82c4d2a0 // The callstack logging flag and trace setup compile differently.
{
	if (hFile == INVALID_HANDLE_VALUE)
		return;


	if (!s_logCallstacks)
		return;

	void** addresses = pNode->GetCallstackData().callstackAddresses;
	unsigned int nAddresses = 0;
	for (unsigned int i = 0; i < 15; ++i)
	{
		if (!addresses[i])
			break;
		++nAddresses;
	}






	int nCatID = Mem_GetCategoryGroup(pNode->memoryCategory);
	unsigned int size = pNode->size;
	char buffer[2048];
	const int nStartAt = 2;
	const int nTraceID = 0;


	if (!s_initialized)
		WriteModuleDetails(hFile);

	DWORD writeCount = 0;
	sprintf_s(buffer, "Trace id %d, %u entries, category %d, size %d, address 0x%8x:\r\n", nTraceID, nAddresses - nStartAt, nCatID, size, &pNode->GetCallstackData() + 1);
	WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);

	WriteAddressData(hFile, nTraceID, nCatID, nAddresses, nStartAt, addresses);
}

void TStdMem_CallstackHelper::LogLoadedModules() // STUB: SHH360 0x82c4d3f0 // Module enumeration and signature conversion emit four extra instructions.
{
	DWORD writeCount = 0;
	char buffer[1000];
	DMN_MODLOAD modLoad;
	PDM_WALK_MODULES pWalkMod = 0;


	HANDLE hFile = CreateFile("e:\\modules.txt", GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
	if (hFile == INVALID_HANDLE_VALUE)
		return;
	while (DmWalkLoadedModules(&pWalkMod, &modLoad) == XBDM_NOERR)
	{
		DM_PDB_SIGNATURE signature = { 0 };
		DmFindPdbSignature(modLoad.BaseAddress, &signature);








		sprintf_s(buffer, "%s\r\n", modLoad.Name);
		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);


		sprintf_s(buffer, "%s\r\n", signature.Path);
		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);



		sprintf_s(buffer, "%p, %08X, %08X, ", modLoad.BaseAddress, modLoad.Size, modLoad.TimeStamp);
		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);

		ByteReverse(signature.Age);
		ByteReverse(signature.Guid.Data1);
		ByteReverse(signature.Guid.Data2);
		ByteReverse(signature.Guid.Data3);

		sprintf_s(buffer, "{%08X-%04X-%04X-%02X %02X-%02X %02X %02X %02X %02X %02X}, %d\r\n",
			signature.Guid.Data1, signature.Guid.Data2, signature.Guid.Data3,
			signature.Guid.Data4[0], signature.Guid.Data4[1], signature.Guid.Data4[2], signature.Guid.Data4[3],
			signature.Guid.Data4[4], signature.Guid.Data4[5], signature.Guid.Data4[6], signature.Guid.Data4[7],
			signature.Age);



		WriteFile(hFile, buffer, StrLen(buffer), &writeCount, 0);
	}



	CloseHandle(hFile);
}

TStdMem_CallstackHelper::TStdMem_CallstackHelper() // FUNCTION: SHH360 0x82c4cce8
{
	DmMapDevkitDrive();
}

TStdMem_CallstackHelper::~TStdMem_CallstackHelper() // FUNCTION: SHH360 0x82c4cd18
{
}

// FUNCTION: SHH360 0x82c4cd20 ??$sprintf_s@$0DOI@@@YAHAAY0DOI@DPBDZZ
// FUNCTION: SHH360 0x82c4cd70 ??$sprintf_s@$0GE@@@YAHAAY0GE@DPBDZZ
// FUNCTION: SHH360 0x82c4cdc0 ??$sprintf_s@$0IAA@@@YAHAAY0IAA@DPBDZZ
#endif
