#include "IEntity.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "../../GMesh/GMMeshSpec.h"
#include "StdDynArray.hpp"








INSTANCE_IMPLEMENT(IEntity, IObject) // FUNCTION: SHH 0x10333dc0 // FUNCTION: SHH 0x10333dd0 // FUNCTION: SHH 0x10333de0 // FUNCTION: SHH 0x10333df0 // FUNCTION: SHH 0x10333e00 // FUNCTION: SHH360 0x823fab40 // FUNCTION: SHH360 0x823fab50 // FUNCTION: SHH360 0x823fab60 // FUNCTION: SHH360 0x823fab68 // FUNCTION: SHH360 0x823fab78

IEntity::IEntity() // FUNCTION: SHH 0x10333e40 // FUNCTION: SHH360 0x823faba8
{

}

IEntity::~IEntity() // FUNCTION: SHH 0x10333e60 // FUNCTION: SHH360 0x823fac00
{
}

// PC only (the editor build).
#ifndef _XBOX
void IEntity::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10333e80
{
	TGMMeshSpec* pSpec = 0;
	TGMMesh* pMesh;
	Mesh_Get(pSpec, pMesh);
	if (pSpec && *pSpec->m_file.GetFile(REMOVE_EXT))
	{
		TInstRenderDataMesh* pMeshData = new TInstRenderDataMesh(pSpec->m_file.GetPath(), pSpec->m_file.GetFile(REMOVE_EXT), false, 0);
		if (!pSpec->m_baseMeshName.IsEmpty())
			pMeshData->subName = pSpec->m_baseMeshName;
		dList.Add(pMeshData);
	}

	if (const char* pSpriteID = SlayEd_QueryDrawSpriteID())
		dList.Add(new TInstRenderDataSprite(pSpriteID, 32.0f));
	else if (dList.Length() == 0)
		dList.Add(new TInstRenderDataDefault());

	Parent::SlayEd_QueryDrawInfo(dList);
}
#endif

// Compiler-generated in this object:
// FUNCTION: SHH 0x10334450 ??_GTInstRenderDataDefault@@UAEPAXI@Z
// FUNCTION: SHH 0x10334310 ??_GIEntity@@UAEPAXI@Z // FUNCTION: SHH360 0x823faef0
// FUNCTION: SHH 0x103347f0 ??_G?$TScriptDefTemplate@UIEntity@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823fae30

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x823fab38 ??1?$TScriptDefTemplate@UIEntity@@@@UAA@XZ
// FUNCTION: SHH360 0x823fac10 ??0?$TScriptDefTemplate@UIEntity@@@@QAA@PBD0IH@Z

// FUNCTION: SHH360 0x8318f338 static ??__E__s_IEntityScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de640 static ??__F__s_IEntityScriptDef@@YAXXZ
