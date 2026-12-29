// StdCriticalSection.h -- the engine's critical sections and their scoped lock.
// guess: this header's name (stdcriticalsection.h is among the Standard headers the X360 PDB lists). The PDB
// places TCriticalSection's methods in stdos\pc\stdcriticalsection_pcxbox.cpp and records no home for
// TCriticalSectionLocker.
#ifndef STDCRITICALSECTION_H
#define STDCRITICALSECTION_H

enum STD_CRITSEC_CATEGORY {
	STD_CRITSEC_GLOBAL = 0,
	STD_CRITSEC_MEMORYMANAGER = 1,
	STD_CRITSEC_SHELLTREECTRL = 2,
	STD_CRITSEC_TSTRING_REGISTERY = 3,
	STD_CRITSEC_TSTRING_VSPRINTF = 4,
	STD_CRITSEC_ERRORSTRING = 5,
	STD_CRITSEC_STDTIMER_THREAD_START = 6,
	STD_CRITSEC_STDTIMER_THREAD1 = 7,
	STD_CRITSEC_STDTIMER_THREAD2 = 8,
	STD_CRITSEC_STDTIMER_THREAD3 = 9,
	STD_CRITSEC_STDTIMER_THREAD4 = 10,
	STD_CRITSEC_STDTIMER_THREAD5 = 11,
	STD_CRITSEC_STDTIMER_THREAD6 = 12,
	STD_CRITSEC_STDTIMER_THREAD7 = 13,
	STD_CRITSEC_STDTIMER_THREAD8 = 14,
	STD_CRITSEC_STDTIMER_THREAD9 = 15,
	STD_CRITSEC_STDTIMER_THREAD10 = 16,
	STD_CRITSEC_STDTIMER_THREAD11 = 17,
	STD_CRITSEC_STDTIMER_THREAD12 = 18,
	STD_CRITSEC_STDTIMER_THREAD13 = 19,
	STD_CRITSEC_STDTIMER_THREAD14 = 20,
	STD_CRITSEC_STDTIMER_THREAD_END = 21,
#ifndef _XBOX
	STD_CRITSEC_unk16 = 22, // PC only, no name evidence: the DX9 device, buffer, texture and Present paths lock it
#endif
	STD_CRITSEC_IMMEDIATEMODE_HANDLE,
	STD_CRITSEC_IMMEDIATEMODE_MATERIAL,
	STD_CRITSEC_RENDERABLEDEADLIST,
	STD_CRITSEC_PROJECTORREGISTRY,
	STD_CRITSEC_STREAMINGUPDATE,
	STD_CRITSEC_PROCEDURALTEXTURESYSTEM,
	STD_CRITSEC_PS3TILINGALLOCATION,
	STD_CRITSEC_ACTIVESTREAMGROUP,
	STD_CRITSEC_STRINGHASHNODEMODIFY,
	STD_CRITSEC_HEAPSWITCH_RENDER,
	STD_CRITSEC_HEAPSWITCH_AUDIO,
	STD_CRITSEC_HEAPSWITCH_LOADING,
	STD_CRITSEC_STREAMGROUPTRIGGERLIST,
	STD_CRITSEC_NUMCATEGORIES,
}; // sizeof 0x4

class TCriticalSection {
public:
	TCriticalSection(int spinCount = 0); // stdcriticalsection_pcxbox.cpp:35
	~TCriticalSection(); // stdcriticalsection_pcxbox.cpp:44
	void Enter(); // stdcriticalsection_pcxbox.cpp:53
	int TryEnter(); // stdcriticalsection_pcxbox.cpp:61
	void Exit(); // stdcriticalsection_pcxbox.cpp:66
	unsigned int m_bCriticalSectionData[15]; /* +0x000 */
	bool m_bValid; /* +0x03C */
	static TCriticalSection& StdCriticalSection(STD_CRITSEC_CATEGORY eCategory); // stdcriticalsection_pcxbox.cpp:76
}; // sizeof 0x40

// Holds a critical section for the lifetime of the object.
class TCriticalSectionLocker {
public:
	TCriticalSectionLocker(TCriticalSection& aCriticalSection) : m_aCriticalSection(aCriticalSection) { m_aCriticalSection.Enter(); }
	~TCriticalSectionLocker() { m_aCriticalSection.Exit(); }
protected:
	TCriticalSection& m_aCriticalSection; /* +0x000 */
}; // sizeof 0x4

#endif
