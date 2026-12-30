#include "RndShaderLib_DX9.h"
#include "RndDriver_DX9.hpp"
#include "../../../../Standard/StdMathVector.h"
#include "../../system/rndDeviceManager.h"
#include "../../RndTimers.h"
#include "../../../../Standard/StdSimple.h"
#include <d3d9.h>
#include "../../../../Standard/StdAssert.h"
#include "../../../../Standard/StdFile.h"
#include "../../../../Standard/StdMemory.h"
#include "../../../../Standard/StdMem_Track.h"
#include "../../../../StdGlobal/EGInterface.h"
#include "../../../../StdGlobal/StdGlobalParams.h"
#include "../../system/RndShaderPak.h"
// flags-x360: /GS-
enum
{
	RNDDX9_SHADERLIB_MAX_VSHADERS = 1024,
	RNDDX9_SHADERLIB_MAX_PSHADERS = 8192
};

unsigned short TRndShaderLib::m_maxDynamicVShaderIdx;
unsigned short TRndShaderLib::m_maxDynamicPShaderIdx;
TRndVShader TRndShaderLib::m_pVShaders[1024];
TRndPShader TRndShaderLib::m_pPShaders[8192];
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#ifndef _XBOX
static __forceinline const TStdFileHandle* OpenPixelShaderFile(char* pFilenameAndFunctionEntryName, const char* pFullFilename, const char* pFunctionName)
{
	StrCpy(pFilenameAndFunctionEntryName, pFullFilename);
	StrCat(pFilenameAndFunctionEntryName, "_");
	StrCat(pFilenameAndFunctionEntryName, pFunctionName);
	StrCat(pFilenameAndFunctionEntryName, ".pso");
	return StdFile::Open(ReadAccess, pFilenameAndFunctionEntryName, false);
}
#endif

void TRndShaderLib::Init() // FUNCTION: SHH 0x1116fd10 // FUNCTION: SHH360 0x82982ec8
{
	m_maxDynamicVShaderIdx = 0;
	m_maxDynamicPShaderIdx = 0;
	for (unsigned short i = 0; i < RNDDX9_SHADERLIB_MAX_VSHADERS; ++i)
	{
		m_pVShaders[i].m_pFilename = 0;
		m_pVShaders[i].m_pFunctionName = 0;
		m_pVShaders[i].m_numRefs = 0;
		m_pVShaders[i].m_pDX9Handle = 0;
		m_pVShaders[i].m_pVtxFormat = 0;
	}
	for (unsigned short j = 0; j < RNDDX9_SHADERLIB_MAX_PSHADERS; ++j)
	{
		m_pPShaders[j].m_pFilename = 0;
		m_pPShaders[j].m_pFunctionName = 0;
		m_pPShaders[j].m_numRefs = 0;
		m_pPShaders[j].m_pDX9Handle = 0;
	}

#ifdef _XBOX
	StrCpy(TRndDeviceManager::s_shaderPath, "d:\\Shaders\\");
#else
	StrCpy(TRndDeviceManager::s_shaderPath, "..\\Engine\\Shaders\\");
#endif
	TVector4 dummyFogCoeff(0.0f, 0.0f, 0.0f, 0.0f);
	TVector4 dummyFogCol(0.0f, 0.0f, 0.0f, 0.0f);
	TVector4 dummyFogConstants(1.0f, 1.0f, 1.0f, 1.0f);
	enum { VS_FOG_COEFFICIENTS = 211, PS_FOG_COLOR = 93, PS_FOG_CONSTANTS = 94 };
	TRndDriver::SetVertexShaderConstant(VS_FOG_COEFFICIENTS, &dummyFogCoeff.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_FOG_COLOR, &dummyFogCol.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_FOG_CONSTANTS, &dummyFogConstants.x, 0, 1, 1);


















}
void TRndShaderLib::Shutdown() // FUNCTION: SHH 0x1116ff90 // FUNCTION: SHH360 0x82982300
{
	for (unsigned short i = 0; i < RNDDX9_SHADERLIB_MAX_VSHADERS; ++i)
	{
		if (m_pVShaders[i].m_numRefs)
			Warning(WARNING_Programming, TString("Cannot delete vertex shader. Its still referenced"));
		if (!m_pVShaders[i].m_numRefs && m_pVShaders[i].m_pDX9Handle)
		{
			m_pVShaders[i].m_pDX9Handle->Release();
			m_pVShaders[i].m_pDX9Handle = 0;
		}
	}
	for (unsigned short j = 0; j < RNDDX9_SHADERLIB_MAX_PSHADERS; ++j)
	{
		if (m_pPShaders[j].m_numRefs)
			Warning(WARNING_Programming, TString("Cannot delete pixel shader. Its still referenced"));
		if (!m_pPShaders[j].m_numRefs && m_pPShaders[j].m_pDX9Handle)
		{
			m_pPShaders[j].m_pDX9Handle->Release();
			m_pPShaders[j].m_pDX9Handle = 0;
		}
	}
}
void TRndShaderLib::CleanupUnusedVShaders() // FUNCTION: SHH 0x11170200 // FUNCTION: SHH360 0x829824b0
{
	for (unsigned short i = 0; i < 1024; ++i)
	{
		if (m_pVShaders[i].m_pDX9Handle && !m_pVShaders[i].m_numRefs)
		{
			m_pVShaders[i].m_pDX9Handle->Release();
			m_pVShaders[i].m_pDX9Handle = 0;
		}
	}
}
void TRndShaderLib::CleanupUnusedPShaders() // FUNCTION: SHH 0x11170280 // FUNCTION: SHH360 0x82982518
{
	for (unsigned short i = 0; i < 8192; ++i)
	{
		if (m_pPShaders[i].m_pDX9Handle && !m_pPShaders[i].m_numRefs)
		{
			m_pPShaders[i].m_pDX9Handle->Release();
			m_pPShaders[i].m_pDX9Handle = 0;
		}
	}
}
TRndVShader* TRndShaderLib::GetVShaderByName(const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x11170300 // FUNCTION: SHH360 0x82983078
{
	unsigned short firstUnusedShaderSlot = 0;
	for (unsigned short i = 0; i < m_maxDynamicVShaderIdx; ++i)
	{
		if (StrICmp(m_pVShaders[i].m_pFilename, pFilename) == 0
			&& StrICmp(m_pVShaders[i].m_pFunctionName, pFunctionName) == 0)
		{
			++m_pVShaders[i].m_numRefs;
			return &m_pVShaders[i];
		}
		if (i < firstUnusedShaderSlot && !m_pVShaders[i].m_numRefs)
			firstUnusedShaderSlot = i;
	}
	RND_PUSH_TIMER("LoadAndCompileShader");
	if (!firstUnusedShaderSlot)
	{
		firstUnusedShaderSlot = m_maxDynamicVShaderIdx;
		++m_maxDynamicVShaderIdx;
	}


	ASSERTMSG(firstUnusedShaderSlot<RNDDX9_SHADERLIB_MAX_VSHADERS, TString("Too many vertex shaders loaded. Increase RNDDX9_SHADERLIB_MAX_VSHADERS"));
	LoadVertexShaderIntoSlot(firstUnusedShaderSlot, pFilename, pFunctionName);

	if (firstUnusedShaderSlot > m_maxDynamicVShaderIdx)
		m_maxDynamicVShaderIdx = firstUnusedShaderSlot;
	++m_pVShaders[firstUnusedShaderSlot].m_numRefs;


	RND_POP_TIMER();
	return &m_pVShaders[firstUnusedShaderSlot];



}
void TRndShaderLib::ReleaseVShader(TRndVShader* pVShader) // FUNCTION: SHH 0x11170540 // FUNCTION: SHH360 0x82982578
{
	ASSERTMSG(pVShader, TString("Trying to release NULL vertex shader"));
	ASSERTMSG(pVShader->m_numRefs, TString("Trying to release vertex shader with num refs=0"));
	--pVShader->m_numRefs;
}



TRndPShader* TRndShaderLib::GetPShaderByName(const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x111706d0 // FUNCTION: SHH360 0x82983248
{
	unsigned short firstUnusedShaderSlot = 0;
	for (unsigned short i = 0; i < m_maxDynamicPShaderIdx; ++i)
	{
		if (StrICmp(m_pPShaders[i].m_pFilename, pFilename) == 0
			&& StrICmp(m_pPShaders[i].m_pFunctionName, pFunctionName) == 0)
		{
			++m_pPShaders[i].m_numRefs;
			return &m_pPShaders[i];
		}
		if (i < firstUnusedShaderSlot && !m_pVShaders[i].m_numRefs)
			firstUnusedShaderSlot = i;
	}
	if (!firstUnusedShaderSlot)
	{
		firstUnusedShaderSlot = m_maxDynamicPShaderIdx;
		++m_maxDynamicPShaderIdx;
	}








	ASSERTMSG(firstUnusedShaderSlot<RNDDX9_SHADERLIB_MAX_PSHADERS, TString("Too many pixel shaders loaded. Increase RNDDX9_SHADERLIB_MAX_PSHADERS"));
	LoadPixelShaderIntoSlot(firstUnusedShaderSlot, pFilename, pFunctionName);

	if (firstUnusedShaderSlot > m_maxDynamicPShaderIdx)
		m_maxDynamicPShaderIdx = firstUnusedShaderSlot;
	++m_pPShaders[firstUnusedShaderSlot].m_numRefs;
	return &m_pPShaders[firstUnusedShaderSlot];
}










#ifdef _XBOX
static inline HRESULT CreatePixelShader(char* pShaderData, TRndPShader& shader)
{
	Mem_PushCategory("Shaders", (TMemoryGroup)8);
	HRESULT res = gpD3DDevice->CreatePixelShader((const DWORD*)pShaderData, &shader.m_pDX9Handle);
	Mem_PopCategory("Shaders");
	return res;
}
#endif

void TRndShaderLib::LoadPixelShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x111708f0 // FUNCTION: SHH360 0x82982680
{
	m_pPShaders[slot].m_pFilename = pFilename;
	m_pPShaders[slot].m_pFunctionName = pFunctionName;
	char pFullFilename[512];
	pFullFilename[0] = 0;
	if (TRndDeviceManager::s_shaderPath[0])
		StrCat(pFullFilename, TRndDeviceManager::s_shaderPath);
#ifdef _XBOX
	StrCat(pFullFilename, "XBOX360\\");
#else
	bool bLowQualityShaders = false;
	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pDynamicParams)
		bLowQualityShaders = IStandard->base.pIF->pDynamicParams->LowQualityShaders;
	if (IStandard->base.pIF->pStaticParams->relaunch)
		bLowQualityShaders = IStandard->base.pIF->pStaticParams->reloadLowQualityShaders;
	if (bLowQualityShaders)
		StrCat(pFullFilename, "DX9_Low\\");
	else
		StrCat(pFullFilename, "DX9\\");
#endif
	StrCat(pFullFilename, pFilename);
	char pFilenameAndFunctionEntryName[512];
	char* pShaderData;
	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
	{
		StrCpy(pFilenameAndFunctionEntryName, pFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);
		unsigned int fileSize = TRndShaderPak::GetEntrySize(pFilenameAndFunctionEntryName);
#ifdef _XBOX


		ASSERTMSG(fileSize, TString("Could not open pixel shader file from pak: %s", pFilenameAndFunctionEntryName));
		pShaderData = new char[fileSize];
		TRndShaderPak::ReadEntry(pFilenameAndFunctionEntryName, pShaderData);
	}
	else
	{
		StrCpy(pFilenameAndFunctionEntryName, pFullFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);
		StrCat(pFilenameAndFunctionEntryName, ".pso");
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, pFilenameAndFunctionEntryName, false);



		ASSERTMSG(fileHandle, TString("Could not open pixel shader file: %s!", pFilenameAndFunctionEntryName));
#else
		ASSERTMSG(fileSize, TString("Could not open pixel shader file from pak: %s", pFilenameAndFunctionEntryName));
		pShaderData = new char[fileSize]; TRndShaderPak::ReadEntry(pFilenameAndFunctionEntryName, pShaderData);
	} else {
#endif
#ifdef _XBOX
		TArchiveReadFile shaderArchive(fileHandle, false);
		unsigned int fileSize = shaderArchive.Length(); pShaderData = new char[fileSize];
		shaderArchive.Serialize(pShaderData, fileSize);
		StdFile::Close(fileHandle);
	}
	HRESULT res = CreatePixelShader(pShaderData, m_pPShaders[slot]);
	ASSERTMSG(res == D3D_OK, TString("Couldnt create pixel shader"));
#else
		const TStdFileHandle* fileHandle = OpenPixelShaderFile(pFilenameAndFunctionEntryName, pFullFilename, pFunctionName);
		ASSERTMSG(fileHandle, TString("Could not open pixel shader file: %s!", pFilenameAndFunctionEntryName));
		TArchiveReadFile shaderArchive(fileHandle, false);
		unsigned int fileSize = shaderArchive.Length();
		pShaderData = new char[fileSize];
		shaderArchive.Serialize(pShaderData, fileSize);
		StdFile::Close(fileHandle);
	}
	Mem_PushCategory("Shaders", (TMemoryGroup)8);
	HRESULT res = gpD3DDevice->CreatePixelShader((const DWORD*)pShaderData, &m_pPShaders[slot].m_pDX9Handle);
	Mem_PopCategory("Shaders");



	ASSERTMSG(res == D3D_OK, TString("Couldnt create pixel shader"));
	if (res != D3D_OK)
		Abort(TErrorString("Failed to create pixel shader because we ran out of video memory. Try decreasing the quality settings."));
#endif
	delete[] pShaderData;
}
void TRndShaderLib::LoadVertexShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName) // FUNCTION: SHH 0x11170f80 // FUNCTION: SHH360 0x829829a8
{
	m_pVShaders[slot].m_pFilename = pFilename;
	m_pVShaders[slot].m_pFunctionName = pFunctionName;

	char pFullFilename[512];
	pFullFilename[0] = 0;
	if (TRndDeviceManager::s_shaderPath[0])
		StrCat(pFullFilename, TRndDeviceManager::s_shaderPath);

#ifdef _XBOX
	StrCat(pFullFilename, "XBOX360\\");
#else
	bool bLowQualityShaders = false;
	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pDynamicParams)
		bLowQualityShaders = IStandard->base.pIF->pDynamicParams->LowQualityShaders;
	if (IStandard->base.pIF->pStaticParams->relaunch)
		bLowQualityShaders = IStandard->base.pIF->pStaticParams->reloadLowQualityShaders;

	if (bLowQualityShaders)
		StrCat(pFullFilename, "DX9_Low\\");
	else
		StrCat(pFullFilename, "DX9\\");
#endif
	StrCat(pFullFilename, pFilename);

	char pFilenameAndFunctionEntryName[512];
	char* pShaderData;

	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
	{
		StrCpy(pFilenameAndFunctionEntryName, pFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);

		unsigned int fileSize = TRndShaderPak::GetEntrySize(pFilenameAndFunctionEntryName);
#ifdef _XBOX


		ASSERTMSG(fileSize, TString("Could not open vertex shader file from pak: %s", pFilenameAndFunctionEntryName));
		pShaderData = new char[fileSize];
		TRndShaderPak::ReadEntry(pFilenameAndFunctionEntryName, pShaderData);
	}
	else
	{
		StrCpy(pFilenameAndFunctionEntryName, pFullFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);
		StrCat(pFilenameAndFunctionEntryName, ".vso");
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, pFilenameAndFunctionEntryName, false);


		ASSERTMSG(fileHandle, TString("Could not open vertex shader file %s!", pFilenameAndFunctionEntryName));
		TArchiveReadFile shaderArchive(fileHandle, false);
		unsigned int fileSize = shaderArchive.Length();
		pShaderData = new char[fileSize];
		shaderArchive.Serialize(pShaderData, fileSize);
		StdFile::Close(fileHandle);
	}
	Mem_PushCategory("Shaders", (TMemoryGroup)8);
	HRESULT res = gpD3DDevice->CreateVertexShader((const DWORD*)pShaderData, &m_pVShaders[slot].m_pDX9Handle);
	Mem_PopCategory("Shaders");



	ASSERTMSG(res == D3D_OK, TString("Couldnt create vertex shader"));
#else






		ASSERTMSG(fileSize, TString("Could not open vertex shader file from pak: %s", pFilenameAndFunctionEntryName));
		pShaderData = new char[fileSize];
		TRndShaderPak::ReadEntry(pFilenameAndFunctionEntryName, pShaderData);
	}
	else
	{
		StrCpy(pFilenameAndFunctionEntryName, pFullFilename);
		StrCat(pFilenameAndFunctionEntryName, "_");
		StrCat(pFilenameAndFunctionEntryName, pFunctionName);
		StrCat(pFilenameAndFunctionEntryName, ".vso");
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, pFilenameAndFunctionEntryName, false);


		ASSERTMSG(fileHandle, TString("Could not open vertex shader file %s!", pFilenameAndFunctionEntryName));
		TArchiveReadFile shaderArchive(fileHandle, false);
		unsigned int fileSize = shaderArchive.Length();
		pShaderData = new char[fileSize];
		shaderArchive.Serialize(pShaderData, fileSize);
		StdFile::Close(fileHandle);
	}
	Mem_PushCategory("Shaders", (TMemoryGroup)8);
	HRESULT res = gpD3DDevice->CreateVertexShader((const DWORD*)pShaderData, &m_pVShaders[slot].m_pDX9Handle);
	Mem_PopCategory("Shaders");



	ASSERTMSG(res == D3D_OK, TString("Couldnt create vertex shader"));
	if (res != D3D_OK)
		Abort(TErrorString("Failed to create vertex shader because we ran out of video memory. Try decreasing the quality settings."));
#endif
	delete[] pShaderData;
}








void TRndShaderLib::ReleasePShader(TRndPShader* pPShader) // FUNCTION: SHH 0x11171610 // STUB: SHH360 0x82982cd8
{
	ASSERTMSG(pPShader, TString("Trying to release NULL pixel shader"));
	ASSERTMSG(pPShader->m_numRefs, TString("Trying to release pixel shader with num refs=0"));
	--pPShader->m_numRefs;
}




void TRndShaderLib::Reload() // FUNCTION: SHH 0x111717a0 // FUNCTION: SHH360 0x82982de0
{
#ifdef _XBOX
	gpD3DDevice->BlockUntilIdle();
#endif
	CleanupUnusedVShaders();
	CleanupUnusedPShaders();

	for (unsigned short i = 0; i < m_maxDynamicVShaderIdx; ++i)
	{
		if (m_pVShaders[i].m_numRefs)
			LoadVertexShaderIntoSlot(i, m_pVShaders[i].m_pFilename, m_pVShaders[i].m_pFunctionName);
	}
	for (unsigned short j = 0; j < m_maxDynamicPShaderIdx; ++j)
	{
		if (m_pPShaders[j].m_numRefs)
			LoadPixelShaderIntoSlot(j, m_pPShaders[j].m_pFilename, m_pPShaders[j].m_pFunctionName);
	}










}

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82982220 ?CreateVertexShader@D3DDevice@@QAAJPBKPAPAUD3DVertexShader@@@Z
// FUNCTION: SHH360 0x82982280 ?CreatePixelShader@D3DDevice@@QAAJPBKPAPAUD3DPixelShader@@@Z

// FUNCTION: SHH360 0x82982088 static D3DTag_Index
// FUNCTION: SHH360 0x829820e8 static D3DTagCollection_Set
// FUNCTION: SHH360 0x82982100 static D3DDevice_SetVertexShaderConstantF1
// FUNCTION: SHH360 0x82982160 static D3DDevice_SetPixelShaderConstantF1
// FUNCTION: SHH360 0x829821c0 static D3DDevice_SetVertexShaderConstantF
// FUNCTION: SHH360 0x829821f0 static D3DDevice_SetPixelShaderConstantF
