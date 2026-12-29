// include-x360: c:\slayer\main
#ifdef _XBOX
#include <Slayer\Standard\StdHash.h>
#endif
#include "StdMemory.h"
#include "RndDynamicTextureManager.hpp"
#include "StdIDString.hpp"
#include "StdHash.h"
// GLOBAL: SHH 0x11dfed98
TRndDynamicTexturePool* TRndDynamicTextureManager::m_pTexturePool[RND_PROCTEXTURE_FORMAT_NUMTYPES];
// GLOBAL: SHH 0x11dfee10
bool TRndDynamicTextureManager::m_bInitialized;
// GLOBAL: SHH 0x11dfee11
bool TRndDynamicTextureManager::m_bPoolsInitialized;
// GLOBAL: SHH 0x11dfee14
THash<TRndDynamicTexture*>* TRndDynamicTextureManager::m_pExternalTextureHash;
inline unsigned int TRndDynamicTextureManager::GetHashKey(const void* pData)
{
	return reinterpret_cast<unsigned int>(pData) >> 2;
}
enum { EXTERNAL_TEXTURE_HASH_DIVISOR = 1001 };















void TRndDynamicTextureManager::Initialize() // FUNCTION: SHH 0x1106ae40 // FUNCTION: SHH360 0x82882748
{

	ASSERT(m_bInitialized == FALSE);

	m_pExternalTextureHash = new THash<TRndDynamicTexture*>;
	m_pExternalTextureHash->SetDivisor(EXTERNAL_TEXTURE_HASH_DIVISOR);
	AllocatePools();
	m_bInitialized = true;
}









void TRndDynamicTextureManager::Deinitialize() // FUNCTION: SHH 0x1106af20 // FUNCTION: SHH360 0x82882c78
{

	ASSERT(m_bInitialized == TRUE);

	DeallocatePools();
	for (THash<TRndDynamicTexture*>::iterator iter = m_pExternalTextureHash->begin();
		iter != m_pExternalTextureHash->end(); ++iter)
	{
		TRndDynamicTexture* pTexture = iter.second();
		delete pTexture;
	}
	m_pExternalTextureHash->Clear();
	delete m_pExternalTextureHash;
	m_pExternalTextureHash = 0;
	m_bInitialized = false;
}












void TRndDynamicTextureManager::AllocatePools() // FUNCTION: SHH 0x1106b080 // FUNCTION: SHH360 0x828821e0
{

	ASSERT(m_bPoolsInitialized == FALSE);

	for (unsigned int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
	{
		TRndDynamicTextureFormat format = static_cast<TRndDynamicTextureFormat>(i);
		m_pTexturePool[i] = new TRndDynamicTexturePool(format, TRndDynamicTexture::IsInternallySharedFormat(format),
			TRndDynamicTexture::GetNumberOfTextureChannels(format));
	}
	m_bPoolsInitialized = true;
}







void TRndDynamicTextureManager::DeallocatePools() // FUNCTION: SHH 0x1106b180 // FUNCTION: SHH360 0x82882be8
{

	ASSERT(m_bPoolsInitialized == TRUE);

	for (unsigned int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
		delete m_pTexturePool[i];
	m_bPoolsInitialized = false;
}









TRndDynamicTexture* TRndDynamicTextureManager::LoadExternalTexture(const char* pFilename) // FUNCTION: SHH 0x1106b220 // FUNCTION: SHH360 0x82882800
{

	ASSERT(pFilename != NULL);
	ASSERT(m_pExternalTextureHash != NULL);

	TIDString tid(pFilename);
	unsigned int key = static_cast<unsigned int>(tid.ToUlong());
	if (m_pExternalTextureHash->Contains(key))
		return m_pExternalTextureHash->Find(key);
	TResource<TRndTexture> resourceTexture = TRndTexture::CreateFromAsset(pFilename);
	TRndDynamicTexture* pExternalTexture = new TRndDynamicTexture(resourceTexture.GetPtr(), RND_PROCTEXTURETYPE_EXTERNAL);
	pExternalTexture->IncrementReferenceCount();
	pExternalTexture->__ExternalTextureHashKey = key;
	m_pExternalTextureHash->Insert(key, pExternalTexture);
	return pExternalTexture;
}



















void TRndDynamicTextureManager::DeleteExternalTexture(TRndDynamicTexture* pExternalTexture) // FUNCTION: SHH 0x1106b410 // FUNCTION: SHH360 0x82882960
{

	ASSERT(pExternalTexture != NULL);
	ASSERT(m_pExternalTextureHash != NULL);

	unsigned int key = pExternalTexture->__ExternalTextureHashKey;
	if (!m_pExternalTextureHash->Contains(key))
	{

		ASSERTMSG(FALSE, "You tried to release an external texture that is not in the hash!");

	}
	m_pExternalTextureHash->Remove(key);
	delete pExternalTexture;
}












TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndDynamicTexture* pExistingProcTexture) // FUNCTION: SHH 0x1106b580 // FUNCTION: SHH360 0x82881110
{

	ASSERT(pExistingProcTexture->GetReferenceCount() > 0);

	++pExistingProcTexture->m_ReferenceCounter;
	return pExistingProcTexture;
}






TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106b5e0 // FUNCTION: SHH360 0x82881e88
{
	TRndDynamicTexturePool* pPool = m_pTexturePool[format];
	TRndDynamicTexture* pTexture = pPool->AcquireTexture(0);
	pTexture->__pProcTexturePool = pPool;
	++pTexture->m_ReferenceCounter;
	return pTexture;
}









TRndDynamicTexture* TRndDynamicTextureManager::AcquireTexture(TRndTexture* pInternalTexture) // FUNCTION: SHH 0x1106b620 // FUNCTION: SHH360 0x82882a48
{
	unsigned int key = GetHashKey(pInternalTexture);
	if (m_pExternalTextureHash->Contains(key))
		return m_pExternalTextureHash->Find(key);
	TRndDynamicTexture* pNew = new TRndDynamicTexture(pInternalTexture, RND_PROCTEXTURETYPE_EXTERNAL);
	pNew->IncrementReferenceCount();
	pNew->__ExternalTextureHashKey = key;
	m_pExternalTextureHash->Insert(key, pNew);
	return pNew;
}

















TRndDynamicTexture* TRndDynamicTextureManager::AcquireTextureExclusive(TRndDynamicTextureFormat format, TRndDynamicTexture* pInternalTextureToExclude) // FUNCTION: SHH 0x1106b710 // FUNCTION: SHH360 0x82881ed8
{
	TRndDynamicTexturePool* pPool = m_pTexturePool[format];
	TRndDynamicTexture* pTexture = pPool->AcquireTexture(pInternalTextureToExclude);
	pTexture->__pProcTexturePool = pPool;
	++pTexture->m_ReferenceCounter;
	return pTexture;
}












void TRndDynamicTextureManager::ReleaseTexture(TRndDynamicTexture* pProcTexture) // FUNCTION: SHH 0x1106b760 // FUNCTION: SHH360 0x82881598
{

	ASSERT(pProcTexture != NULL);

	if (pProcTexture->GetType() == RND_PROCTEXTURETYPE_EXTERNAL)
		return;
	--pProcTexture->m_ReferenceCounter;
	if (pProcTexture->GetReferenceCount() > 0)
		return;
	TRndDynamicTexturePool* pPool = pProcTexture->__pProcTexturePool;
	pPool->ReleaseTexture(pProcTexture);
}








void TRndDynamicTextureManager::OnMapUnload() // FUNCTION: SHH 0x1106b7e0 // FUNCTION: SHH360 0x82882af0
{
	for (int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
	{
		TRndDynamicTexturePool* pPool = m_pTexturePool[i];
		if (pPool)
			pPool->OnMapUnload();
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1106bb00 ??_G?$THash@PAUTRndDynamicTexture@@@@QAEPAXI@Z // FUNCTION: SHH360 0x82881e20
// FUNCTION: SHH 0x1106bde0 ??_GTRndDynamicTexturePool@@QAEPAXI@Z // FUNCTION: SHH360 0x82882b88
// FUNCTION: SHH 0x1106baa0 ??1TRndDynamicTexture@@AAE@XZ // FUNCTION: SHH360 0x82881b08
// FUNCTION: SHH 0x1106bb70 ??0TRndDynamicTexturePool@@QAE@W4TRndDynamicTextureFormat@@_NI@Z // FUNCTION: SHH360 0x828820d0
// FUNCTION: SHH 0x1106bd20 ??1TProcTextureNode@@QAE@XZ // FUNCTION: SHH360 0x82882040
// FUNCTION: SHH 0x1106bea0 ?Deallocate@TRndDynamicTexturePool@@QAEXXZ // FUNCTION: SHH360 0x828823b0
// FUNCTION: SHH 0x1106c0a0 ?RemoveFromFreeList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z // FUNCTION: SHH360 0x82881020
// FUNCTION: SHH 0x1106c120 ?RemoveFromList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z // FUNCTION: SHH360 0x82880ee8
// FUNCTION: SHH 0x1106c250 ?RemoveFromUsedList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@@Z // FUNCTION: SHH360 0x82881090
// FUNCTION: SHH 0x1106c2d0 ??0TRndDynamicTexture@@AAE@PAUTRndTexture@@W4TRndDynamicTextureType@@@Z // Recover the constructor's resource ownership initialization frame. // FUNCTION: SHH360 0x828818d0
// FUNCTION: SHH 0x1106c3d0 ?AcquireTexture@TRndDynamicTexturePool@@QAEPAUTRndDynamicTexture@@PAU2@@Z // FUNCTION: SHH360 0x82881bc8
// FUNCTION: SHH 0x1106c590 ?CreateInternalTexture@TRndDynamicTexturePool@@AAEPAUTRndTexture@@W4TRndDynamicTextureFormat@@@Z // FUNCTION: SHH360 0x82880d30
// FUNCTION: SHH 0x1106c760 ?CreateNewNode@TRndDynamicTexturePool@@AAEPAUTProcTextureNode@@PAUTRndTexture@@_NW4TRndDynamicTextureMaskChannel@@@Z // FUNCTION: SHH360 0x82881a00
// FUNCTION: SHH 0x1106c840 ??0TProcTextureNode@@QAE@PAUTRndTexture@@_NW4TRndDynamicTextureMaskChannel@@@Z // FUNCTION: SHH360 0x82881960
// FUNCTION: SHH 0x1106c970 ?AddToList@TRndDynamicTexturePool@@AAEXPAUTProcTextureNode@@0@Z // FUNCTION: SHH360 0x82880e68
// FUNCTION: SHH 0x1106ca40 ?ReleaseTexture@TRndDynamicTexturePool@@QAEXPAUTRndDynamicTexture@@@Z // FUNCTION: SHH360 0x828814d8
// FUNCTION: SHH 0x1106cb30 ?OnMapUnload@TRndDynamicTexturePool@@QAEXXZ // FUNCTION: SHH360 0x828825c8
// FUNCTION: SHH 0x1106cd50 ??Eiterator@?$THash@PAUTRndDynamicTexture@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x82881180
// FUNCTION: SHH 0x1106ce20 ??0iterator@?$THash@PAUTRndDynamicTexture@@@@QAE@PBU1@@Z // FUNCTION: SHH360 0x82881a80
// FUNCTION: SHH 0x1106ce70 ??Eiterator@?$THash@PAUTRndDynamicTexture@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x82881608
// FUNCTION: SHH 0x1106cee0 ?SetDivisor@?$THash@PAUTRndDynamicTexture@@@@QAEXI@Z // FUNCTION: SHH360 0x82881288
// FUNCTION: SHH 0x1106d0c0 ?Insert@?$THash@PAUTRndDynamicTexture@@@@QAE_NIPAUTRndDynamicTexture@@@Z // FUNCTION: SHH360 0x82881658
// FUNCTION: SHH 0x1106d150 ?Contains@?$THash@PAUTRndDynamicTexture@@@@QAE_NI@Z // FUNCTION: SHH360 0x828822a0
// FUNCTION: SHH 0x1106d1d0 ?Find@?$THash@PAUTRndDynamicTexture@@@@QAEPAUTRndDynamicTexture@@I@Z // FUNCTION: SHH360 0x82882320
// FUNCTION: SHH 0x1106d260 ?Remove@?$THash@PAUTRndDynamicTexture@@@@QAE_NI@Z // FUNCTION: SHH360 0x82881708
// FUNCTION: SHH 0x1106d320 ?Clear@?$THash@PAUTRndDynamicTexture@@@@QAEXXZ // FUNCTION: SHH360 0x828817c8
// FUNCTION: SHH 0x1106d3c0 ?FindItem@?$THash@PAUTRndDynamicTexture@@@@QBE?AUiterator@1@I@Z // FUNCTION: SHH360 0x82881fb8
// FUNCTION: SHH 0x1106d480 ?AllocNode@?$THash@PAUTRndDynamicTexture@@@@IAEPAUTHashNode@1@XZ // FUNCTION: SHH360 0x828813e0
// FUNCTION: SHH 0x1106d500 ?FreeNode@?$THash@PAUTRndDynamicTexture@@@@IAEXPAUTHashNode@1@@Z // FUNCTION: SHH360 0x82881428

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82880ce8 ?GetHashKey@TRndDynamicTextureManager@@CAIPBX@Z
// FUNCTION: SHH360 0x82880cf0 ??0TProcTextureNode@@QAA@XZ
// FUNCTION: SHH360 0x82880d08 ?GetTRndTexture@TProcTextureNode@@QAAPAUTRndTexture@@XZ
// FUNCTION: SHH360 0x82880d28 ?GetDynamicTexture@TProcTextureNode@@QAAPAUTRndDynamicTexture@@XZ
// FUNCTION: SHH360 0x82881170 ?second@iterator@?$THash@PAUTRndDynamicTexture@@@@QBAAAPAUTRndDynamicTexture@@XZ
// FUNCTION: SHH360 0x82881210 ??9iterator@?$THash@PAUTRndDynamicTexture@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x82881240 ??0iterator@?$THash@PAUTRndDynamicTexture@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82881260 ??0?$THash@PAUTRndDynamicTexture@@@@QAA@XZ
// FUNCTION: SHH360 0x828813b0 ??8iterator@?$THash@PAUTRndDynamicTexture@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x828814b0 ??0iterator@?$THash@PAUTRndDynamicTexture@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x82881890 ?Purge@?$THash@PAUTRndDynamicTexture@@@@QAAXXZ
// FUNCTION: SHH360 0x82881ac8 ??1?$THash@PAUTRndDynamicTexture@@@@QAA@XZ
// FUNCTION: SHH360 0x82881b58 ??_GTRndDynamicTexture@@AAAPAXI@Z
// FUNCTION: SHH360 0x82881f28 ?begin@?$THash@PAUTRndDynamicTexture@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82881f70 ?end@?$THash@PAUTRndDynamicTexture@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82882190 ??_GTProcTextureNode@@QAAPAXI@Z
// FUNCTION: SHH360 0x82882b48 ??1TRndDynamicTexturePool@@QAA@XZ
