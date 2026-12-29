#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../system/RndMemory.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/StdTimer.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif

TRndProfile* TRndProfile::s_pCurrent;
TRndProfile* TRndProfile::s_pGPUNodes;
unsigned int TRndProfile::s_bIsGPU;














void TRndProfile::BeginGPUSampleCallback(unsigned int context) // FUNCTION: SHH 0x1102ebc0 // FUNCTION: SHH360 0x82851658
{
	QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&reinterpret_cast<TRndProfile*>(context)->m_ticks));
}



void TRndProfile::EndGPUSampleCallback(unsigned int context) // FUNCTION: SHH 0x1102ebe0 // FUNCTION: SHH360 0x82851660
{
	LARGE_INTEGER ticks;
	QueryPerformanceCounter(&ticks);
	reinterpret_cast<TRndProfile*>(context)->m_accumulatedTicks = ticks.QuadPart - reinterpret_cast<TRndProfile*>(context)->m_ticks;
}


void TRndProfile::SubtractChildTime(TRndProfile* pChild) // FUNCTION: SHH 0x1102ec10 // FUNCTION: SHH360 0x828516a0
{
	TRndProfile* pParent = pChild->m_pParent;
	if (pParent)
	{
		SubtractChildTime(pParent);
		pParent->m_pParent = 0;
		pParent->m_accumulatedTicks -= pChild->m_accumulatedTicks;
	}


}


void TRndProfile::OutputStats() // FUNCTION: SHH 0x1102ec60 // MATCH-PENDING: R17, the empty dead conditional stands in for the X360 GPU-profiler BlockUntilIdle; without it every register is off by one, and the PC text is unknown // FUNCTION: SHH360 0x82851700
{
#ifdef _XBOX
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_GPUPROFILER))
		gpD3DDevice->BlockUntilIdle();
#else
	if (false && TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_GPUPROFILER)) // X360 _d lines 55-57 block the GPU until idle here; the PC build compiles the test away
	{
	}
#endif

	TRndProfile* pNode = s_pGPUNodes;
	unsigned int numNodes = 0;
	while (pNode)
	{
		if (pNode->m_pParent)
			pNode->m_pParent->m_bHasChildren = true;
		++numNodes;
		pNode = pNode->m_pNext;
	}

	pNode = s_pGPUNodes;
	while (pNode)
	{
		if (!pNode->m_bHasChildren)
			SubtractChildTime(pNode);
		pNode = pNode->m_pNext;
	}

	TRndProfile* pTmpNodes = static_cast<TRndProfile*>(TRndStackPool::Push(numNodes * sizeof(TRndProfile), RND_MEM_ALIGN_16));
	if (pTmpNodes)
	{
		TRndProfile* pNode = s_pGPUNodes;
		unsigned int numUniqueNodes = 0;
		while (pNode)
		{
			TIDString name(pNode->m_name);
			bool foundOne = false;
			for (unsigned int i = 0; i < numUniqueNodes; ++i)
			{
				if (name == TIDString(pTmpNodes[i].m_name))
				{
					++pTmpNodes[i].m_hits;
					pTmpNodes[i].m_accumulatedTicks += pNode->m_accumulatedTicks;
					foundOne = true;
					break;
				}
			}

			if (!foundOne)
			{
				pTmpNodes[numUniqueNodes] = *pNode;
				++numUniqueNodes;
			}
			pNode = pNode->m_pNext;
		}

		for (unsigned int i = 0; i < numUniqueNodes; ++i)
		{
			ETimerGroup timeGroup = TIMERCAT_INVALID;
			if (pTmpNodes[i].m_bIsGPU)
#ifdef _XBOX
				timeGroup = TIMERCAT_GPUTHREAD;
#else
				timeGroup = TIMERCAT_RENDERTHREAD;
#endif
			TTimerManager::SetTimerExplicit(timeGroup, pTmpNodes[i].m_name, pTmpNodes[i].m_hits, pTmpNodes[i].m_accumulatedTicks, 0);
		}

		TRndStackPool::Pop();
		TTimerManager::Update(0);
	}
	s_pGPUNodes = 0;




























































































}

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x828515d0 ?BlockUntilIdle@D3DDevice@@QAAJXZ
