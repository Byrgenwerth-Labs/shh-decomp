#include "RndTextureProcedure_Damage.h"
#include "RndDynamicTextureManager.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/TXMLPropertyFormatter.hpp"



























TRndTextureProcedure_Damage::TRndTextureProcedure_Damage()
	: TRndTextureProcedure(TYPE_DAMAGE, 1, TIDString("UnNamed")), readUint(0), m_BlitMethod(ALPHA_DAMAGE_METHOD), m_pOriginalDestinationTexture(0), m_pResultRenderTarget(0), m_NumOfSplatsRendered(0), m_NumOfSplatTextures(0), m_ppSplatTexturePalette(0) // FUNCTION: SHH 0x11077bf0 // FUNCTION: SHH360 0x8288ffb0
{

	m_pProcedureOutputData = new TRndTextureProcedureData;

}



TRndTextureProcedure_Damage::~TRndTextureProcedure_Damage() // FUNCTION: SHH 0x11077da0 // FUNCTION: SHH360 0x82890110
{
	if (m_ppSplatTexturePalette)
		delete[] m_ppSplatTexturePalette;

	if (m_pOriginalDestinationTexture)
		TRndDynamicTextureManager::ReleaseTexture(m_pOriginalDestinationTexture);

	if (m_pResultRenderTarget)
		TRndDynamicTextureManager::ReleaseTexture(m_pResultRenderTarget);
}



TRndTextureProcedure* TRndTextureProcedure_Damage::CreateInstance() const // FUNCTION: SHH 0x11077ea0 // FUNCTION: SHH360 0x828901b8
{
	TRndTextureProcedure_Damage* pNewProcedure = new TRndTextureProcedure_Damage;


	CopyBase(this, pNewProcedure);


	pNewProcedure->m_BlitMethod = m_BlitMethod;
	pNewProcedure->m_pOriginalDestinationTexture = m_pOriginalDestinationTexture;
	pNewProcedure->m_OriginalDestinationTextureChannel = m_OriginalDestinationTextureChannel;
	pNewProcedure->m_pResultRenderTarget = m_pResultRenderTarget;
	pNewProcedure->m_NumOfSplatsRendered = m_NumOfSplatsRendered;
	pNewProcedure->m_NumOfSplatTextures = m_NumOfSplatTextures;

	for (TSList<SplatState>::iterator iter = m_SplatData.begin(); iter != m_SplatData.end(); ++iter)
	{
		const SplatState* pSplatState = &*iter; // R36: The original takes the address of VC8's iterator temporary for the immediate copy.
		pNewProcedure->AddSplat(*pSplatState);
	}

	pNewProcedure->m_ppSplatTexturePalette = new TRndDynamicTexture*[m_NumOfSplatTextures];
	for (unsigned int i = 0; i < m_NumOfSplatTextures; ++i)
		pNewProcedure->m_ppSplatTexturePalette[i] = m_ppSplatTexturePalette[i];

	return pNewProcedure;
}











TRndTextureProcedure_Damage::BlitMethod TRndTextureProcedure_Damage::GetBlitTypeFromString(const char* pString) const // FUNCTION: SHH 0x110780a0 // FUNCTION: SHH360 0x8288f510
{

	static const char* pBlitStrings[] =
	{
		"ALPHA_DAMAGE_METHOD",
		"DIFFUSE_DAMAGE_METHOD",
		"$$NULL$$"
	};
	TString str(pString);
	for (unsigned int i = 0; i < DAMAGE_PROCEDURE_NUM_BLIT_TYPES; ++i)
	{
		if (str == pBlitStrings[i])
			return static_cast<BlitMethod>(i);
	}

	ASSERTMSG(FALSE, "Invalid blit type specified!");
	return DAMAGE_PROCEDURE_NUM_BLIT_TYPES;
}


void TRndTextureProcedure_Damage::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x110781b0 // FUNCTION: SHH360 0x82890510
{




	TRndTextureProcedure::XML_Serialize(f);








	f.XML_ChildValue("BlitMethod", readString1);
	if (f.XML_IsReading())
		m_BlitMethod = GetBlitTypeFromString(*readString1);

	f.XML_ChildValueList("SplatTexture", textureNames);



	if (f.XML_IsReading())
	{
		m_NumOfSplatTextures = textureNames.Length();
		m_ppSplatTexturePalette = new TRndDynamicTexture*[m_NumOfSplatTextures];
		for (unsigned int i = 0; i < m_NumOfSplatTextures; ++i)

			m_ppSplatTexturePalette[i] = TRndDynamicTextureManager::LoadExternalTexture(*textureNames[i]);
	}



	f.XML_ChildValue("DestinationTexture", readString2);
	if (f.XML_IsReading())
		m_pOriginalDestinationTexture = TRndDynamicTextureManager::LoadExternalTexture(*readString2);

	f.XML_ChildValue("DestinationMaskTextureChannelIndex", readUint);
	ASSERTMSG(( 0 <= readUint ) && ( readUint < 4 ), "Invalid channel index! This should be between 0 - 3, representing R=0 G=1 B=2 A=3");
	if (f.XML_IsReading())
	{
		m_OriginalDestinationTextureChannel = static_cast<TRndDynamicTextureMaskChannel>(readUint);
		m_pResultRenderTarget = m_pOriginalDestinationTexture;
		ClearSplats();
	}










}




void TRndTextureProcedure_Damage::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11078460 // STUB: SHH360 0x828904a0
{
#ifdef _XBOX
	m_SplatDataRenderBuffer.Clear();
	m_SplatDataRenderBuffer.Insert(m_SplatDataRenderBuffer.begin(), m_SplatData.begin(), m_SplatData.end());
#endif
}

unsigned int TRndTextureProcedure_Damage::GetSplatTextureIndex(unsigned int index) const // FUNCTION: SHH 0x11078470 // FUNCTION: SHH360 0x8288f5e0
{
	if (m_BlitMethod == ALPHA_DAMAGE_METHOD)

		return index / RND_PROCTEXTUREMASKCHANNEL_NUMTYPES;

	else

		return index;

}



void TRndTextureProcedure_Damage::AddSplat(const TRndTextureProcedure_Damage::SplatState& splat) // FUNCTION: SHH 0x110784a0 // FUNCTION: SHH360 0x8288faa8
{
	ASSERTMSG(GetSplatTextureIndex( splat.SplatTextureIndex )< m_NumOfSplatTextures, "Invalid splat texture index!");

	m_SplatData.PushBack(splat);
}



void TRndTextureProcedure_Damage::ClearSplats() // FUNCTION: SHH 0x11078560 // FUNCTION: SHH360 0x8288f7e0
{

	m_SplatData.Clear();


	m_NumOfSplatsRendered = 0;
}




void TRndTextureProcedure_Damage::ExecuteUpdate() // FUNCTION: SHH 0x11078590 // STUB: SHH360 0x8288fb40
{

#ifdef _XBOX
	TSList<SplatState>& splatData = m_SplatDataRenderBuffer;
#else
	TSList<SplatState>& splatData = m_SplatData;
#endif




	if (m_NumOfSplatsRendered == 0)
	{

		if (m_pResultRenderTarget)
		{
			TRndDynamicTextureManager::ReleaseTexture(m_pResultRenderTarget);
		}


		m_pResultRenderTarget = m_pOriginalDestinationTexture;
		m_pProcedureOutputData->SetTexture(m_pResultRenderTarget);
	}


	if (m_NumOfSplatsRendered < splatData.Length())
	{

		TSList<SplatState>::iterator iter = splatData.begin();
		for (unsigned int i = 0; i < m_NumOfSplatsRendered; ++i)
			++iter;


		for (; iter != splatData.end(); ++iter)
		{

			const SplatState& splat = *iter;



			TRndDynamicTexture* pResultTexture = TRndDynamicTextureManager::AcquireTextureExclusive(RND_PROCTEXTURE_FORMAT_8BITINTEGER_512x512, m_pResultRenderTarget);


			if (splat.DoGeometricSplat)
			{

				TRndTextureOperator_RenderImmToTexture::RenderImmToTextureBlitInfo blitInfo;
				blitInfo.PtrCamera = splat.PtrCamera;
				blitInfo.PtrImmGeometry = splat.PtrImmGeometry;
				blitInfo.PtrDiffuseTexture = m_ppSplatTexturePalette[GetSplatTextureIndex(splat.SplatTextureIndex)];
				blitInfo.PtrSourceTexture = m_pResultRenderTarget;
				blitInfo.PtrResultTexture = pResultTexture;
				blitInfo.BlendAmount = splat.BlendAmount;



				if (m_BlitMethod == ALPHA_DAMAGE_METHOD)
				{


					if (blitInfo.PtrSourceTexture == m_pOriginalDestinationTexture)
					{
						blitInfo.PtrSourceTexture->SetMaskChannel(m_OriginalDestinationTextureChannel);
					}


					blitInfo.AlphaMaskBlit = true;
					blitInfo.SourceReadMask = blitInfo.PtrSourceTexture->GetMaskChannel();
					blitInfo.ResultRenderWriteMask = blitInfo.PtrResultTexture->GetMaskChannel();


					MemCpy(blitInfo.DiffuseReadMask, splat.DiffuseMask, sizeof(blitInfo.DiffuseReadMask));
				}


				m_RenderImmToTextureOperator.SetupBlit(blitInfo);
				m_RenderImmToTextureOperator.Execute();
			}


			else
			{

				TRndTextureOperator_BlendBlit::BlitInfo blitInfo;
				blitInfo.PtrSrcReadTexture = m_ppSplatTexturePalette[GetSplatTextureIndex(splat.SplatTextureIndex)];
				blitInfo.PtrDestReadTexture = m_pResultRenderTarget;
				blitInfo.PtrResultRenderTarget = pResultTexture;
				blitInfo.Source = splat.Source;
				blitInfo.Destination = splat.Destination;
				blitInfo.BlendAmount = splat.BlendAmount;
				blitInfo.TextureFormat = RND_PROCTEXTURE_FORMAT_8BITINTEGER_512x512;


				if (m_BlitMethod == ALPHA_DAMAGE_METHOD)
				{


					if (blitInfo.PtrDestReadTexture == m_pOriginalDestinationTexture)
					{
						blitInfo.PtrDestReadTexture->SetMaskChannel(m_OriginalDestinationTextureChannel);
					}


					TRndDynamicTextureMaskChannel channel = (TRndDynamicTextureMaskChannel)(splat.SplatTextureIndex % RND_PROCTEXTUREMASKCHANNEL_NUMTYPES);
					blitInfo.PtrSrcReadTexture->SetMaskChannel(channel);


					blitInfo.AlphaMaskBlit = true;
					blitInfo.SourceReadMask = blitInfo.PtrSrcReadTexture->GetMaskChannel();
					blitInfo.DestinationReadMask = blitInfo.PtrDestReadTexture->GetMaskChannel();
					blitInfo.ResultRenderWriteMask = blitInfo.PtrResultRenderTarget->GetMaskChannel();
				}


				m_BlendBlitOperator.SetupBlit(blitInfo);
				m_BlendBlitOperator.Execute();
			}


			TRndDynamicTextureManager::ReleaseTexture(m_pResultRenderTarget);


			m_pResultRenderTarget = pResultTexture;
		}


		m_NumOfSplatsRendered = splatData.Length();
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11078f60 ??_GTRndTextureProcedureData@@UAEPAXI@Z // FUNCTION: SHH360 0x8288f480
// FUNCTION: SHH 0x11079020 ??_GTRndTextureProcedure_Damage@@UAEPAXI@Z // FUNCTION: SHH360 0x82890450
// FUNCTION: SHH 0x11079060 ??0SplatState@TRndTextureProcedure_Damage@@QAE@ABU01@@Z // FUNCTION: SHH360 0x8288f620

// FUNCTION: SHH 0x11079180 ??1?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAE@XZ // FUNCTION: SHH360 0x8288f8e8
// FUNCTION: SHH 0x110791a0 ?Clear@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAEXXZ // FUNCTION: SHH360 0x8288f6d8
// FUNCTION: SHH 0x11079210 ?PushBack@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAEXABUSplatState@TRndTextureProcedure_Damage@@@Z // FUNCTION: SHH360 0x8288f8f0

template TSList<TRndTextureProcedure_Damage::SplatState>::~TSList();
template void TSList<TRndTextureProcedure_Damage::SplatState>::Clear();
template void TSList<TRndTextureProcedure_Damage::SplatState>::PushBack(const TRndTextureProcedure_Damage::SplatState&);

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8288f430 ??0TRndTextureProcedureData@@QAA@XZ
// FUNCTION: SHH360 0x8288f450 ??1TRndTextureProcedureData@@UAA@XZ
// FUNCTION: SHH360 0x8288f4e8 ??0SplatState@TRndTextureProcedure_Damage@@QAA@XZ
// FUNCTION: SHH360 0x8288f600 ??9iterator@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x8288f6b0 ??0iterator@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x8288f6c0 ??0iterator@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAA@PAU?$TNodeS_@USplatState@TRndTextureProcedure_Damage@@@@@Z
// FUNCTION: SHH360 0x8288f6c8 ??0?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAA@XZ
// FUNCTION: SHH360 0x8288f740 ?Length@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QBAHXZ
// FUNCTION: SHH360 0x8288f768 ??0?$TNodeS_@USplatState@TRndTextureProcedure_Damage@@@@QAA@XZ
// FUNCTION: SHH360 0x8288f818 ?begin@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x8288f828 ?end@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x8288f838 ??Diterator@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QBA?AUSplatState@TRndTextureProcedure_Damage@@XZ
// FUNCTION: SHH360 0x8288f8d0 ??Eiterator@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAA?AU01@XZ
// FUNCTION: SHH360 0x8288f790 ??8iterator@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x8288f7a8 ?GetNodeOfPrev@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QBAPAU?$TNodeS_@USplatState@TRndTextureProcedure_Damage@@@@PAU2@@Z
// FUNCTION: SHH360 0x8288f990 ?Insert@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAA?AUiterator@1@U21@ABUSplatState@TRndTextureProcedure_Damage@@@Z
// FUNCTION: SHH360 0x8288fed8 ?Insert@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAA?AUiterator@1@U21@00@Z
