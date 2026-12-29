#include "StdAudioMemory.h"
#include "StdAudioRest.h"
#include "StdAudioMalloc.h"
#include "StdAudioDebug.h"
#include "../../../Standard/StdMemory.h"
#include "../../StdAudioFilter.h"
namespace StdAudio
{
namespace
{
// Inferred name for the PC audio mspace.
const int M_TRIM_THRESHOLD = -1;
// GLOBAL: SHH 0x11b7d49c
mspace s_AudioSpace;
// GLOBAL: SHH 0x11b7d4b4
StdAudioLock s_MemoryLock;
}
}


































































































































void StdAudio::StdAudioMemory::Initialize() // FUNCTION: SHH 0x10c7dab0 // FUNCTION: SHH360 0x82bed620
{
	Mem_PushCategory("StdAudio generic memory pool", MEMORYGROUP_AUDIO);
	dl_mspace_mallopt(M_TRIM_THRESHOLD, 1024 * 1024 * 1024);
#ifdef _XBOX
	s_AudioSpace = create_mspace(4 * 1024 * 1024, 0);
#else
	s_AudioSpace = create_mspace(32 * 1024 * 1024, 0);
#endif
	Mem_PopCategory("StdAudio generic memory pool");































}

void StdAudio::StdAudioMemory::ResetHeap() // FUNCTION: SHH 0x10c7db00 // FUNCTION: SHH360 0x82bed680
{
	s_bAudioSoftHeapReset = 1;
	dl_mspace_malloc_stats(s_AudioSpace);
	Initialize();


}

void StdAudio::StdAudioMemory::DisplayMemoryUsage() // FUNCTION: SHH 0x10c7db30 // FUNCTION: SHH360 0x82bed700
{
	dl_mspace_malloc_stats(s_AudioSpace);
}

void StdAudio::StdAudioMemory::Shutdown() // FUNCTION: SHH 0x10c7db50 // FUNCTION: SHH360 0x82bed710
{
	if (s_AudioSpace)
		destroy_mspace(s_AudioSpace);
}





void* StdAudio::StdAudioMemory::Malloc(unsigned int size) // FUNCTION: SHH 0x10c7db70 // FUNCTION: SHH360 0x82bed728
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_malloc(s_AudioSpace, size);
	s_MemoryLock.Unlock();
#ifndef _XBOX
	if (!p)
	{






		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_AudioSpace);
	}
#endif
	return p;


}

void* StdAudio::StdAudioMemory::Memalign(unsigned int alignment, unsigned int size) // FUNCTION: SHH 0x10c7dc10 // FUNCTION: SHH360 0x82bed7a0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_memalign(s_AudioSpace, alignment, size);
	s_MemoryLock.Unlock();
#ifndef _XBOX
	if (!p)
	{




		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_AudioSpace);
	}
#endif
	return p;


}

StdAudio::SA_ERROR StdAudio::StdAudioMemory::Free(void* p) // FUNCTION: SHH 0x10c7dcb0 // FUNCTION: SHH360 0x82bed820
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_AudioSpace, p);
	s_MemoryLock.Unlock();
	return SA_ERROR_OK;
}
bool StdAudio::StdAudioMemory::IsValid(void* p) // FUNCTION: SHH 0x10c7dd00
{
	char* pBase = static_cast<char*>(StdAudioGetMemoryBase());
	unsigned int nLength = StdAudioGetMemoryLength();
	if (p >= pBase && p <= pBase + nLength)
		return true;







	STDAUDIO_DEBUG("Invalid pointer discovered");
	return false;
}

void* StdAudio::StdAudioObject::operator new(unsigned int size) // FUNCTION: SHH 0x10c7dd70 // FUNCTION: SHH360 0x82bed890
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_malloc(s_AudioSpace, size);
	s_MemoryLock.Unlock();
#ifndef _XBOX
	if (!p)
	{





		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_AudioSpace);
	}
#endif
	return p;

}

void* StdAudio::StdAudioObject::operator new(unsigned int size, const char* file, int line) // FUNCTION: SHH 0x10c7de10 // FUNCTION: SHH360 0x82bed908
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	void* p = dl_mspace_malloc(s_AudioSpace, size);
	s_MemoryLock.Unlock();
#ifndef _XBOX
	if (!p)
	{




		STDAUDIO_DEBUG("Out of memory condition!");
		dl_mspace_malloc_stats(s_AudioSpace);
	}
#endif
	return p;

}

void StdAudio::StdAudioObject::operator delete(void* p) // FUNCTION: SHH 0x10c7deb0 // FUNCTION: SHH360 0x82bed980
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_AudioSpace, p);
	s_MemoryLock.Unlock();





}

void StdAudio::StdAudioObject::operator delete(void* p, const char* file, int line) // FUNCTION: SHH 0x10c7def0 // FUNCTION: SHH360 0x82bed9f0
{
	while (s_MemoryLock.Lock(reinterpret_cast<int>(&s_MemoryLock)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	dl_mspace_free(s_AudioSpace, p);
	s_MemoryLock.Unlock();






}

// FUNCTION: SHH360 0x8319e900 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319e940 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319e980 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319e9c0 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319ea00 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1968 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1978 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1988 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1998 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
