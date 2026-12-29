#ifdef _XBOX
#include "../../system/RndRenderTargetGroup.h"
#include "StdAssert.h"
#include <xtl.h>
#include <xgraphics.h>

static unsigned int s_renderTargetMemorySize;
static unsigned char* s_pRenderTargetMemory;
static unsigned int s_renderTargetMemoryOffset;
static const DWORD renderTargetAttributes = 0xbc7f0000;
void TRndRenderTargetGroup::Enable() // STUB: SHH360 0x8298feb0 // The compiler groups the shared render target statics differently.
{

	ASSERTMSG(s_renderTargetMemoryOffset == 0, "Cannot have more than one group active at the moment!");

	for (unsigned int i = 0; i < m_numTextures; ++i)
	{
		TRndTexture* pTexture = m_ppTextures[i];
		TRndTextureResource* pResource = pTexture->GetPlatformSpecific().m_pDX9Handle[0];
		void* address = s_pRenderTargetMemory + s_renderTargetMemoryOffset;


		XGOffsetResourceAddress(pResource->GetResource(), address);

		pTexture->SetDiscardFlag();
		pResource->m_address = address;

		s_renderTargetMemoryOffset += pTexture->GetPlatformSpecific().m_memorySize;
		s_renderTargetMemoryOffset = (s_renderTargetMemoryOffset + 4095) & ~4095;
	}

}



void TRndRenderTargetGroup::Disable() // FUNCTION: SHH360 0x8298fdf8
{

	for (unsigned int i = 0; i < m_numTextures; ++i)
	{
		TRndTexture* pTexture = m_ppTextures[i];
		TRndTextureResource* pResource = pTexture->GetPlatformSpecific().m_pDX9Handle[0];

		pResource->GetResource()->Format.BaseAddress = 0;

		pResource->m_address = 0;

		pTexture->SetDiscardFlag();
	}

	s_renderTargetMemoryOffset = 0;

}



void TRndRenderTargetGroup::ConsolidateAndAllocate() // FUNCTION: SHH360 0x8298ffa0
{

	ASSERTMSG(s_pRenderTargetMemory==NULL, "Our render target memory has already been consolidated!");

	for (TRndRenderTargetGroup* group = s_pRenderTargetGroups; group; group = group->m_pNext)
	{
		unsigned int size = 0;

		for (unsigned int i = 0; i < group->m_numTextures; ++i)
		{
			unsigned int allocation = group->m_ppTextures[i]->GetPlatformSpecific().m_memorySize;

			size += (allocation + 4095) & ~4095;
		}

		if (size > s_renderTargetMemorySize)
			s_renderTargetMemorySize = size;
	}



	s_pRenderTargetMemory = static_cast<unsigned char*>(XMemAlloc(s_renderTargetMemorySize, renderTargetAttributes));


}



void TRndRenderTargetGroup::DeallocateSharedMemory() // STUB: SHH360 0x8298fe60 // The memory base and offset loads use a different static base.
{

	XMemFree(s_pRenderTargetMemory, renderTargetAttributes);

	s_pRenderTargetMemory = NULL;
	s_renderTargetMemorySize = 0;
	s_renderTargetMemoryOffset = 0;

}

// STUB: SHH360 0x8298fea8 // TRndTexture::GetAllocationSize needs the Xbox declaration in RndTexture.h.
#endif
