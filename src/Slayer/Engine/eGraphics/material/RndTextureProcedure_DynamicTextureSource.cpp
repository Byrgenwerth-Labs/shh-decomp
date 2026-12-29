#include <rndtextureprocedure.h>
#include "../../../Standard/StdDynArray.hpp"
#include "RndDynamicTexture.h"
#include "../Geometry/RndRenderable.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "RndTextureProcedure_DynamicTextureSource.h"
// include: c:\slayer\pc\slayer\engine\egraphics\material













TRndTextureProcedure_DynamicTextureSource::TRndTextureProcedure_DynamicTextureSource(): // FUNCTION: SHH 0x11079320 // FUNCTION: SHH360 0x82890890
	TRndTextureProcedure(TYPE_DYNAMICTEXTURESOURCE, 1, TIDString("UnNamed")),
	m_SamplerIndex(0)
{
}

TRndTextureProcedure_DynamicTextureSource::TRndTextureProcedure_DynamicTextureSource(TResource<TRndMaterial>& material, unsigned int samplerIndex): // FUNCTION: SHH 0x110793d0 // FUNCTION: SHH360 0x82890970
	TRndTextureProcedure(TYPE_DYNAMICTEXTURESOURCE, 1, TIDString("UnNamed")),
	m_SamplerIndex(samplerIndex)
{
	m_Material = material;
}

TRndTextureProcedure_DynamicTextureSource::~TRndTextureProcedure_DynamicTextureSource() // FUNCTION: SHH 0x11079490 // FUNCTION: SHH360 0x828907d0
{
}

void TRndTextureProcedure_DynamicTextureSource::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x110794b0 // FUNCTION: SHH360 0x828907e8
{
	TRndTextureProcedure::XML_Serialize(formatter);
}

void TRndTextureProcedure_DynamicTextureSource::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x110794d0 // FUNCTION: SHH360 0x828907f0
{
}

void TRndTextureProcedure_DynamicTextureSource::ExecuteUpdate() // FUNCTION: SHH 0x110794e0 // FUNCTION: SHH360 0x828907f8
{
}

void TRndTextureProcedure_DynamicTextureSource::ExecuteVisible(TRndRenderable* renderable) { // FUNCTION: SHH 0x110794f0 // FUNCTION: SHH360 0x82890ac0
	TRndDynamicTexture* pTexture = GetInputMapping(0).GetTexture();
	if (pTexture) {
		renderable->AddVisualHintToMaterial(m_Material,
			new TRndVisualHintT_Texture(pTexture->GetTextureResourceHandle(), m_SamplerIndex, false));
	}
}
TRndTextureProcedure* TRndTextureProcedure_DynamicTextureSource::CreateInstance() const { // FUNCTION: SHH 0x11079600 // FUNCTION: SHH360 0x82890800
	ASSERTMSG(FALSE, "These cannot be instanced!");
	return 0;
}

TRndDynamicTexture* TRndTextureProcedure_DynamicTextureSource::GetOutputTextureInternal(int slotIndex) // FUNCTION: SHH 0x110796a0 // FUNCTION: SHH360 0x82890bb8
{
	return GetInputMapping(0).GetTexture();
}

// FUNCTION: SHH 0x11079800 ??_GTRndTextureProcedure_DynamicTextureSource@@UAEPAXI@Z // FUNCTION: SHH360 0x82890910

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x828907a0 ?GetTexture@InputMapping@TRndTextureProcedure@@QAAPAUTRndDynamicTexture@@XZ
