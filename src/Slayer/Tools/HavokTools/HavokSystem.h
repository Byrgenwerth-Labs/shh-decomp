#ifndef HAVOKSYSTEM_H
#define HAVOKSYSTEM_H

#include "HavokSystemApi.h"

class hkFixedMemoryBlockServer;

#ifdef _XBOX
class hkLargeBlockLimitedMemoryListener
{
public:
	virtual ~hkLargeBlockLimitedMemoryListener();
	virtual void cannotAllocate(unsigned int) = 0;
	virtual void allocationFailure(unsigned int) = 0;
};

class hkCriticalSection
{
	struct SectionList
	{
		int m_spinCount;
		hkCriticalSection* m_prev;
		hkCriticalSection* m_next;
	};

	_RTL_CRITICAL_SECTION m_section;
	unsigned __int64 m_currentThread;
	SectionList m_list;
};

struct hkMemChunk
{
	unsigned int prevFoot;
	unsigned int head;
};

struct hkMemPage
{
	hkMemPage* m_prev;
	hkMemPage* m_next;
	int m_numAllocs;
	unsigned int m_size;
	char* m_start;
	char* m_end;
};

struct hkMemTreeChunk;
class hkFreeList;

class hkLargeBlockAllocator
{
	hkLargeBlockLimitedMemoryListener* m_limitedListener;
	unsigned int m_treemap;
	char* m_leastAddr;
	hkMemChunk* m_top;
	unsigned int m_topsize;
	hkMemTreeChunk* m_treebins[32];
	hkMemoryBlockServer* m_server;
	hkMemChunk m_zeroChunk;
	hkMemPage m_pages;
	unsigned int m_used;
};

class hkFreeListMemory : public hkMemory, public hkLargeBlockLimitedMemoryListener
{
public:
	static void* operator new(unsigned int);
	static void operator delete(void*);
	hkFreeListMemory(hkMemoryBlockServer*);
	virtual ~hkFreeListMemory();
	virtual void cannotAllocate(unsigned int);
	virtual void allocationFailure(unsigned int);
	virtual void allocateChunkBatch(void**, int, int);
	virtual void deallocateChunkBatch(void**, int, int);
	virtual void* allocateChunk(int, HK_MEMORY_CLASS);
	virtual void deallocateChunk(void*, int, HK_MEMORY_CLASS);
	virtual void printStatistics(hkOstream*);
	virtual int getAllocatedSize(int);
	virtual void reservePagesFromSystemMemory(int);
	virtual void garbageCollect();
	virtual void optimize();
	virtual void setMemorySoftLimit(unsigned int);
	virtual unsigned int getMemorySoftLimit();
	virtual void setMemoryHardLimit(unsigned int);
	virtual unsigned int getMemoryHardLimit();
	virtual hkBool hasMemoryAvailable(unsigned int);
	virtual void releaseUnusedPagesToSystemMemory();
	virtual void preAllocateRuntimeBlock(int, HK_MEMORY_CLASS);
	virtual void* allocateRuntimeBlock(int, HK_MEMORY_CLASS);
	virtual void deallocateRuntimeBlock(void*, int, HK_MEMORY_CLASS);
	virtual void provideRuntimeBlock(void*, int, HK_MEMORY_CLASS);
	virtual void freeRuntimeBlocks();
	virtual void setLimitedMemoryListener(hkLimitedMemoryListener*);
	virtual hkLimitedMemoryListener* getLimitedMemoryListener();
	virtual hkBool isOk() const;
	virtual void calculateStatistics(hkMemoryStatistics&);
	virtual hkResult walkMemory(void (*)(void*, unsigned int, hkBool, int, void*), void*);

protected:
	hkCriticalSection m_criticalSection;
	hkMemoryBlockServer* m_server;
	hkLargeBlockAllocator m_largeAllocator;
	hkFreeList* m_sizeToFreeList[33];
	hkFreeList* m_freeLists[33];
	int m_numFreeLists;
	hkFreeList* m_topFreeList;
	hkFreeList* m_lastFreeList;
	hkFreeList* m_freeListMemory;
	hkLimitedMemoryListener* m_listener;
	unsigned int m_softLimit;
	unsigned int m_hardLimit;
};
#endif

namespace physics
{
#ifdef _XBOX
struct THavokMemoryManager : public hkFreeListMemory
{
	THavokMemoryManager(hkMemoryBlockServer* server) : hkFreeListMemory(server) {}
#else
struct THavokMemoryManager : public hkMemory
{
#endif
	virtual void allocateChunkBatch(void** blocksOut, int nblocks, int nbytes);
	virtual void deallocateChunkBatch(void** blocks, int nblocks, int nbytes);
	virtual void* allocateChunk(int nbytes, HK_MEMORY_CLASS cl);
	virtual void deallocateChunk(void* p, int nbytes, HK_MEMORY_CLASS cl);
#ifndef _XBOX
	virtual void* allocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl);
	virtual void deallocateRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl);
	virtual void preAllocateRuntimeBlock(int nbytes, HK_MEMORY_CLASS cl);
	virtual void provideRuntimeBlock(void* p, int nbytes, HK_MEMORY_CLASS cl);
	virtual void freeRuntimeBlocks();
	virtual void printStatistics(hkOstream* stream);
	virtual void calculateStatistics(hkMemoryStatistics& stats);
#endif
};

struct THavokMemoryListener : public hkLimitedMemoryListener
{
	virtual void cannotAllocate(hkMemory* mem, unsigned int size);
	virtual void allocationFailure(hkMemory* mem, unsigned int size);

	void (*m_pLowMemCallback)();
};

struct TErrorHandler : public hkDefaultError
{
	TErrorHandler();
	virtual int message(hkError::Message msg, int id, const char* description, const char* file, int line);
};

struct TPhysicsMemoryStats
{
	unsigned int nUsedBytes;
	unsigned int nFreeBytes;
	unsigned int nLargestBlockBytes;
	unsigned int nBytesPerCat[16];
	unsigned int nNumCategories;
	unsigned int nFixedMemSizeBytes;
	const char* aCategoryNames[16];

	TPhysicsMemoryStats() { for (unsigned int i = 0; i < 16; i++) nBytesPerCat[i] = 0; } // havoksystem.h:21
};

extern int g_nFinalPoolSizeMB;
extern void* g_pHavokStack;
extern void* g_pHavokFixedMem;
extern THavokMemoryManager* g_pHavokMemoryManager;
extern hkFixedMemoryBlockServer* g_pHavokMemoryBlockServer;
extern hkThreadMemory* g_pHavokThreadMemory;
extern THavokMemoryListener* g_pHavokLowMemoryListener;

void* HavokSystemMallocOverride(int size, int align);
void HavokSystemFreeOverride(void* p);
void CheckMemoryHealth();
void HavokOutput(const char* str, void* vargs);
void SetLowMemoryCallback(void (*callback)());
void OnMapUnload();
void InitializeBaseSystem();
unsigned int GetTotalMemInUse();
void GetFixedMemoryStats(TPhysicsMemoryStats& memStats, bool bLog);
void ReleaseBaseSystem();
void DebugDisplayCoordSystem(const hkMatrix3& coordsys, const hkVector4& pos);
void DebugOutput(const char* str, void* vargs);
void SetAllocationMark(int eMark);
void ClearAllocationMark();
}

#endif
