#include "TInstRenderData.h"




TInstRenderDataMesh::TInstRenderDataMesh(const TString& _path, const TString& _name, bool _nobackface, const char* _pTextureSetSuffix) // FUNCTION: SHH 0x103283c0 // FUNCTION: SHH360 0x823f2e28
	: TInstRenderData(RENDER_DEFAULT)
{
	path = _path;
	relName = _name;
	valid = false;
	nobackface = _nobackface;
	preTransform.Identity();
	pTextureSetSuffix = _pTextureSetSuffix;
	loadFromLevelDir = false;
	bCanBeBuffered = true;
	pRndModel = 0;
	pRndTemplate = 0;




































}

TInstRenderDataMesh::~TInstRenderDataMesh() // FUNCTION: SHH 0x103284f0 // FUNCTION: SHH360 0x823f2c78
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x103285d0 ?GetTypeInfo@TInstRenderDataMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823f2d28
// FUNCTION: SHH 0x10328600 ?IsTypeOf@TInstRenderDataMesh@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x823f2d60
// FUNCTION: SHH 0x10328680 ?GetParentTypeInfo@TInstRenderDataMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823f2df0
// FUNCTION: SHH 0x103286b0 ?GetTypeName@TInstRenderDataMesh@@UAEPBDXZ // FUNCTION: SHH360 0x823f2ce0
// FUNCTION: SHH 0x103286d0 ??_GTInstRenderDataMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x823f2f10

// FUNCTION: SHH360 0x823f2cd0 ?GetRTTIName@TInstRenderDataMesh@@SAPBDXZ
// FUNCTION: SHH360 0x823f2cf0 ?GetRTTI@TInstRenderDataMesh@@SA?AUTTypeInfoPrim@@XZ
