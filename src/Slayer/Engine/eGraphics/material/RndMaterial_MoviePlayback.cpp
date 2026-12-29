#include "RndMaterial_MoviePlayback.h"
#include "../MoviePlayer/RndMoviePlayer.h"
#include "../Geometry/RndRenderable.h"
#include "RndMaterialShaders_DX9.hpp"














TRndMaterial_MoviePlayback::TRndMaterial_MoviePlayback() // FUNCTION: SHH 0x110b9d10 // FUNCTION: SHH360 0x828e1120
{
	m_pMoviePlayer = 0;
	bIsDirty = false;
	m_type = RND_MATERIAL_MOVIEPLAYBACK;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_zTest = false;
	m_zWrite = false;

}


TRndMaterial_MoviePlayback::~TRndMaterial_MoviePlayback() // FUNCTION: SHH 0x110b9de0 // FUNCTION: SHH360 0x828e11b0
{
}



void TRndMaterial_MoviePlayback::LoadShaders() // FUNCTION: SHH 0x110b9e00 // FUNCTION: SHH360 0x828e11c0
{


}



void TRndMaterial_MoviePlayback::UnloadShaders() // FUNCTION: SHH 0x110b9e10 // FUNCTION: SHH360 0x828e11c8
{


}



void TRndMaterial_MoviePlayback::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b9e20 // FUNCTION: SHH360 0x828e11d0
{


}



void TRndMaterial_MoviePlayback::Enable() // FUNCTION: SHH 0x110b9e30 // FUNCTION: SHH360 0x828e11d8
{

	bIsDirty = true;
}



void TRndMaterial_MoviePlayback::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b9e50 // FUNCTION: SHH360 0x828e12b0
{
	AttachCommonToRenderable(pRenderable);


	pRenderable->DisableZPrePass();
}



void TRndMaterial_MoviePlayback::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b9e90 // FUNCTION: SHH360 0x828e11e8
{

}









void TRndMaterial_MoviePlayback::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b9ea0 // FUNCTION: SHH360 0x828e11f0
{
	if (bIsDirty && m_pMoviePlayer && pRenderable)
	{
		m_pMoviePlayer->RenderIntoBackBuffer();
		bIsDirty = false;
	}
}


// FUNCTION: SHH 0x110b9f90 ??_GTRndMaterial_MoviePlayback@@UAEPAXI@Z // FUNCTION: SHH360 0x828e1250
