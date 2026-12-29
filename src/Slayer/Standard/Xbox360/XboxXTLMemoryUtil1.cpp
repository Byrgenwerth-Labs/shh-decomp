// path: Slayer\Standard\xbox360\XboxXTLMemoryUtil1.cpp
#ifdef _XBOX
#include "XboxXTLMemoryUtil.h"
#include "../../Engine/eGraphics/platform_specific/dx9/RndDriver_DX9.h"
#include "../../Engine/eGraphics/system/RndMemory.h"
#include "../../StdOS/StdThreading.h"
#include "StdTrivialMemoryPool.h"
#include "StdMem_util.h"
#include "StdMem_Helper.h"
#include "StdSimple.h"

// GLOBAL: SHH360 0x835635d4
void* g_SpecialD3DAllocation = 0;
// GLOBAL: SHH360 0x835635d8
bool g_bAllocatingSurface[16];
static TRndStructPool<D3DSurface> s_surfacePool;

// GLOBAL: SHH360 0x833431cc
const char* gXboxResourceLog_type = 0;


void InitSurfacePool(unsigned int numSurfaces) // FUNCTION: SHH360 0x827e1170
{

	s_surfacePool.Init(numSurfaces, RND_STRUCTPOOLFLAG_DEFER_CONSTRUCTION | RND_STRUCTPOOLFLAG_SKIP_DESTRUCTION);

	for (int i = 0; i < 16; ++i)
		g_bAllocatingSurface[i] = false;
}

void ShutdownSurfacePool() // FUNCTION: SHH360 0x827e1240
{
	s_surfacePool.Shutdown();
}

// GLOBAL: SHH360 0x833431d0
_XboxAllocatorIDHelper g_XboxXTLAllocatorNames[] =
{
	{ eXALLOCAllocatorId_D3D, "XMemAlloc (D3D)" },
	{ eXALLOCAllocatorId_D3DX, "XMemAlloc (D3DX)" },
	{ eXALLOCAllocatorId_XAUDIO, "XMemAlloc (XAUDIO)" },
	{ eXALLOCAllocatorId_XAPI, "XMemAlloc (XAPI)" },
	{ eXALLOCAllocatorId_XACT, "XMemAlloc (XACT)" },
	{ eXALLOCAllocatorId_XBOXKERNEL, "XMemAlloc (XBOXKERNEL)" },
	{ eXALLOCAllocatorId_XBDM, "XMemAlloc (XBDM)" },
	{ eXALLOCAllocatorId_XGRAPHICS, "XMemAlloc (XGRAPHICS)" },
	{ eXALLOCAllocatorId_XONLINE, "XMemAlloc (XONLINE)" },
	{ eXALLOCAllocatorId_XVOICE, "XMemAlloc (XVOICE)" },
	{ eXALLOCAllocatorId_XHV, "XMemAlloc (XHV)" },
	{ eXALLOCAllocatorId_USB, "XMemAlloc (USB)" },
	{ eXALLOCAllocatorId_XMV, "XMemAlloc (XMV)" },
	{ eXALLOCAllocatorId_SHADERCOMPILER, "XMemAlloc (SHADERCOMPILER)" },
	{ eXALLOCAllocatorId_XUI, "XMemAlloc (XUI)" },
	{ eXALLOCAllocatorId_XASYNC, "XMemAlloc (XASYNC)" },
	{ eXALLOCAllocatorId_XCAM, "XMemAlloc (XCAM)" },
};

static const DWORD memoryProtect[] =
{
	PAGE_READWRITE | PAGE_WRITECOMBINE,
	PAGE_READWRITE | PAGE_NOCACHE,
	PAGE_READWRITE,
	PAGE_READWRITE | PAGE_WRITECOMBINE
};












unsigned long Slayer_XMemSize(void* pAddress, unsigned long dwAllocAttributes) // FUNCTION: SHH360 0x827e0918
{

	const XALLOC_ATTRIBUTES& attributes = reinterpret_cast<const XALLOC_ATTRIBUTES&>(dwAllocAttributes);


	if (attributes.dwMemoryProtect == XALLOC_MEMPROTECT_WRITECOMBINE_LARGE_PAGES)
	{
		return XMemSizeDefault(pAddress, dwAllocAttributes);
	}

	return Mem_GetAllocationSize(pAddress);
}





void* Slayer_XMemAlloc(unsigned long dwSize, unsigned long dwAllocAttributes) // STUB: SHH360 0x827e0be8 // The allocator source path still contains the object suffix 1.
{
	void* pAddress = 0;

	if (!g_bAllocatingSurface[Threading_GetCurrentThreadIndex()])
	{
		XALLOC_ATTRIBUTES& attributes = reinterpret_cast<XALLOC_ATTRIBUTES&>(dwAllocAttributes);
		int alignment = 4096;



		if (attributes.dwAlignment >= XALLOC_PHYSICAL_ALIGNMENT_4 && attributes.dwAlignment <= XALLOC_PHYSICAL_ALIGNMENT_32K)
		{
			alignment = 1 << attributes.dwAlignment;
		}

		if (attributes.dwMemoryType == XALLOC_MEMTYPE_PHYSICAL)
			gXboxResourceLog_type = "PHS STND";
		else
			gXboxResourceLog_type = "UAL STND";


		TMemoryGroup group = Mem_GetCurrentCategory()->group;


		const char* category = "XMemAlloc <Unknown>";

		if (group == MEMORYGROUP_UNCATEGORIZED)
		{
			if (attributes.dwAllocatorId <= eXALLOCAllocatorId_GameMax)
			{
				category = "XMemAlloc <Game>";
			}
			else if (attributes.dwAllocatorId >= eXALLOCAllocatorId_MiddlewareReservedMin)
			{
				category = "XMemAlloc <Middleware>";
			}
			else
			{
				category = g_XboxXTLAllocatorNames[attributes.dwAllocatorId - eXALLOCAllocatorId_MsReservedMin].m_pName;
			}

			Mem_PushCategory(category, group);
		}





		if (attributes.dwMemoryProtect == XALLOC_MEMPROTECT_WRITECOMBINE_LARGE_PAGES)
		{

			if (g_SpecialD3DAllocation)
				return g_SpecialD3DAllocation;









			if (attributes.dwAlignment < XALLOC_PHYSICAL_ALIGNMENT_4K)
				attributes.dwAlignment = XALLOC_PHYSICAL_ALIGNMENT_4K;
			DWORD extra = dwSize % 4096;
			if (extra)
				extra = 4096 - extra;
			pAddress = XMemAllocDefault(dwSize + extra, dwAllocAttributes);
			if (!pAddress)
			{
				MEMORYSTATUS status;
				GlobalMemoryStatus(&status);
				Abort(TErrorString("Could not allocate resource of %d bytes (%.3f MB allocated, %d KB avail)",
					dwSize, (status.dwTotalPhys - status.dwAvailPhys) / (1024.0f * 1024.0f), status.dwAvailPhys / 1024));
			}

			StdSystemMemTracker::Register(pAddress, XMemSizeDefault(pAddress, dwAllocAttributes));
		}
		else
		{
			DWORD size = dwSize;











			if (attributes.dwMemoryType == XALLOC_MEMTYPE_PHYSICAL && attributes.dwMemoryProtect != XALLOC_MEMPROTECT_READWRITE)
			{
				DWORD extra = size % 4096;
				if (extra)
					extra = 4096 - extra;
				if (alignment < 4096)
					alignment = 4096;

				size += extra;
			}


			if (TTrivialMemoryPool::GetActiveMemoryPool())
			{


				pAddress = TTrivialMemoryPool::Allocate(size, alignment);


				if (!pAddress)
					pAddress = __Mem_Allocate(size, alignment, __FILE__, __LINE__);
			}
			else
			{
				pAddress = __Mem_Allocate(size, alignment, __FILE__, __LINE__);
			}
		}


		if (group == MEMORYGROUP_UNCATEGORIZED)
		{
			Mem_PopCategory(category);
		}


		if (pAddress)
		{
			if (attributes.dwMemoryType == XALLOC_MEMTYPE_PHYSICAL)
			{
				XPhysicalProtect(pAddress, dwSize, memoryProtect[attributes.dwMemoryProtect]);
			}









			if (attributes.dwZeroInitialize)
			{

				MemSet(pAddress, 0, dwSize);
			}
		}
	}
	else
	{
		pAddress = s_surfacePool.Alloc();
	}

	return pAddress;
}


void Slayer_XMemFree(void* pBaseAddress, unsigned long dwAllocAttributes) // STUB: SHH360 0x827e0ee8 // The surface pool release stays out of line.
{
	if (!pBaseAddress)
		return;
	if (!g_bAllocatingSurface[Threading_GetCurrentThreadIndex()])
	{

		if (TTrivialMemoryPool::IsAllocationManaged(reinterpret_cast<unsigned int>(pBaseAddress), 0))
			return;

		const XALLOC_ATTRIBUTES& attributes = reinterpret_cast<const XALLOC_ATTRIBUTES&>(dwAllocAttributes);


		if (pBaseAddress == g_SpecialD3DAllocation)
		{
			g_SpecialD3DAllocation = 0;
			XMemFreeDefault(pBaseAddress, dwAllocAttributes);
			XPhysicalProtect(pBaseAddress, 2 * 1024 * 1024, PAGE_READWRITE);
			return;
		}

		if (attributes.dwMemoryType == XALLOC_MEMTYPE_PHYSICAL)
		{
			DWORD size = Slayer_XMemSize(pBaseAddress, dwAllocAttributes);
			XPhysicalProtect(pBaseAddress, size, PAGE_READWRITE);
		}

		if (attributes.dwMemoryProtect == XALLOC_MEMPROTECT_WRITECOMBINE_LARGE_PAGES)
		{

			XMemFreeDefault(pBaseAddress, dwAllocAttributes);
			StdSystemMemTracker::UnRegister(pBaseAddress);
		}
		else
		{

			Mem_Free(pBaseAddress);
		}
	}
	else
		s_surfacePool.Free(static_cast<D3DSurface*>(pBaseAddress));

}


int _PhysicalMem_Alignment(int alignment, bool bSet) // FUNCTION: SHH360 0x827e0930
{
	static int s_alignment = 4096;
	if (bSet)
	{
		s_alignment = alignment;
	}
	return s_alignment;
}


void* _PhysicalMem_Allocate(int size, char* pFile, int line, EPhysicalMemoryType type) // FUNCTION: SHH360 0x827e0950
{




	if (TTrivialMemoryPool::GetActiveMemoryPool())
	{
		gXboxResourceLog_type = "PHS POOL";




		return TTrivialMemoryPool::Allocate(size, 4096);
	}

	gXboxResourceLog_type = "PHS STND";
	void* pData = 0;
	switch (type)
	{
	case EPHYSICALMEM_VERTEXBUFFER:
		pData = XPhysicalAlloc(size, MAXULONG_PTR, 4, PAGE_READWRITE);
		break;

	case EPHYSICALMEM_AUDIO:
		pData = XPhysicalAlloc(size, MAXULONG_PTR, _PhysicalMem_Alignment(0, false), PAGE_READWRITE);
		break;
	case EPHYSICALMEM_POOL:
	case EPHYSICALMEM_TEXTURE:
	case EPHYSICALMEM_MISC:
		pData = XPhysicalAlloc(size, MAXULONG_PTR, 4096, PAGE_READWRITE);
		break;
	}



	if (pData)
	{
		Mem_TrackForHidden(size);

		StdSystemMemTracker::Register(pData, size);
	}
	return pData;

}


void _PhysicalMem_Protect(int size, void* pData) // FUNCTION: SHH360 0x827e0a30
{

	XPhysicalProtect(pData, size, PAGE_READONLY | PAGE_NOCACHE | PAGE_WRITECOMBINE);
}



void _PhysicalMem_Free(void* pData) // FUNCTION: SHH360 0x827e0a48
{
	if (!pData)
		return;


	if (TTrivialMemoryPool::IsAllocationManaged(reinterpret_cast<unsigned int>(pData), 0))
		return;


	StdSystemMemTracker::UnRegister(pData);
	XPhysicalFree(pData);
}



// FUNCTION: SHH360 0x827e0aa0 ?Alloc@?$TRndStructPool@UD3DSurface@@@@QAAPAUD3DSurface@@XZ
// FUNCTION: SHH360 0x827e0ad8 ?Free@?$TRndStructPool@UD3DSurface@@@@QAAXPAUD3DSurface@@@Z
// FUNCTION: SHH360 0x827e0bb0 ??0?$TRndStructPool@UD3DSurface@@@@QAA@XZ
// FUNCTION: SHH360 0x827e0bc8 ??0TRndElement@?$TRndStructPool@UD3DSurface@@@@QAA@XZ
// FUNCTION: SHH360 0x827e0bd0 ??1TRndElement@?$TRndStructPool@UD3DSurface@@@@QAA@XZ
// FUNCTION: SHH360 0x827e0bd8 ??2TRndElement@?$TRndStructPool@UD3DSurface@@@@SAPAXIPAU01@@Z
// FUNCTION: SHH360 0x827e0be0 ??3TRndElement@?$TRndStructPool@UD3DSurface@@@@SAXPAX@Z
// FUNCTION: SHH360 0x827e10a8 ?Init@?$TRndStructPool@UD3DSurface@@@@QAAXII@Z
// FUNCTION: SHH360 0x827e1168 ??_GTRndElement@?$TRndStructPool@UD3DSurface@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x827e11c0 ?Shutdown@?$TRndStructPool@UD3DSurface@@@@QAAXXZ
// FUNCTION: SHH360 0x827e1200 ??1?$TRndStructPool@UD3DSurface@@@@QAA@XZ
#endif

// FUNCTION: SHH360 0x832df798 static ??__Fs_surfacePool@@YAXXZ
