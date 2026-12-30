#include "IMorphObject.h"
#include "InstanceManager.h"
#include "IMaterialBlendControl.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"

INSTANCE_IMPLEMENT(IMorphObject, IAnimatedMesh) // FUNCTION: SHH 0x102affa0 // FUNCTION: SHH 0x102affb0 // FUNCTION: SHH 0x102affc0 // FUNCTION: SHH 0x102affd0 // FUNCTION: SHH 0x102affe0 // FUNCTION: SHH360 0x8238f730 // FUNCTION: SHH360 0x8238f740 // FUNCTION: SHH360 0x8238f750 // FUNCTION: SHH360 0x8238f758 // FUNCTION: SHH360 0x8238f768











IMorphObject::IMorphObject() : m_pMaterialBlendControl(0), m_pMorphedMesh(0), m_IsMaterialBlendAutomatic(true) // FUNCTION: SHH 0x102b0020 // FUNCTION: SHH360 0x8238f9f8
{

	m_MorphedMeshSpec.m_file.SetPath("");
}





IMorphObject::~IMorphObject() // FUNCTION: SHH 0x102b00d0 // FUNCTION: SHH360 0x8238fc30
{
}




void IMorphObject::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102b0140
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pMaterialBlendControl, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}







void IMorphObject::Prop_Serialize() // FUNCTION: SHH 0x102b02a0 // FUNCTION: SHH360 0x823902a0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;
	pProp = GetScriptDef()->Prop_AddMesh("Morphed Mesh", m_MorphedMeshSpec.m_pOverridePath ? m_MorphedMeshSpec.m_pOverridePath : m_MorphedMeshSpec.m_file.GetPath(), m_MorphedMeshSpec, 0);
	pProp = GetScriptDef()->Prop_AddInstPtr("Material Blend Control", m_pMaterialBlendControl, 0);
	pProp = GetScriptDef()->Prop_AddBool("Trigger Material Blend", m_IsMaterialBlendAutomatic, 0);

}





bool IMorphObject::Init() // FUNCTION: SHH 0x102b0380 // FUNCTION: SHH360 0x8238fc78
{
	if (!Parent::Init())
		return false;

	m_pMorphedMesh = new TGMMesh();
	if (!m_pMorphedMesh->Load(m_MorphedMeshSpec))
	{
		delete m_pMorphedMesh;
		m_pMorphedMesh = NULL;
		Warning(WARNING_LevelDesign, TString("IMorphObject %s does not have a MorphedMesh.", *m_instanceName.ToString()));
	}

	return true;
}





void IMorphObject::Tick(const TGTickParams& params) // FUNCTION: SHH 0x102b0550 // FUNCTION: SHH360 0x8238f7a0
{
	Parent::Tick(params);
}






void IMorphObject::Trigger() // FUNCTION: SHH 0x102b0570 // FUNCTION: SHH360 0x8238ff60
{
	Parent::Trigger();

	if (m_IsMaterialBlendAutomatic && m_pMaterialBlendControl)
		SendTrigger(m_pMaterialBlendControl, false);
}





void IMorphObject::UnTrigger() // FUNCTION: SHH 0x102b05e0 // FUNCTION: SHH360 0x8238ffd0
{
	Parent::UnTrigger();

	if (m_IsMaterialBlendAutomatic && m_pMaterialBlendControl)
		SendTrigger(m_pMaterialBlendControl, true);
}





void IMorphObject::Event_OnEnd() // FUNCTION: SHH 0x102b0650 // FUNCTION: SHH360 0x82390040
{
	if (!m_pMorphedMesh)
		return;
	if (m_pMesh && m_pMesh->m_pModel.IsPtrValid())
		m_pMesh->m_pModel->SetVisible(false);
	TGMMesh* pTemp = m_pMesh;
	m_pMesh = m_pMorphedMesh;
	m_pMorphedMesh = pTemp;
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x102b0bf0 ??_GIMorphObject@@UAEPAXI@Z // FUNCTION: SHH360 0x8238fef8
// FUNCTION: SHH 0x102b0c30 ??1TGMMeshSpec@@QAE@XZ // FUNCTION: SHH360 0x8238f798
// FUNCTION: SHH 0x102b10b0 ??_E?$TScriptDefTemplate@UIMorphObject@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8238f8d8

// FUNCTION: SHH360 0x8238f728 ??1?$TScriptDefTemplate@UIMorphObject@@@@UAA@XZ
// FUNCTION: SHH360 0x8238f7a8 ??0?$TScriptDefTemplate@UIMorphObject@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x8238f7f0 ?GetRTTIName@IMorphObject@@SAPBDXZ
// FUNCTION: SHH360 0x8238f928 ??0?$IInstancePtr@UIMaterialBlendControl@@@@QAA@H@Z
// FUNCTION: SHH360 0x8238f938 ??$?0UIMaterialBlendControl@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIMaterialBlendControl@@@@@Z
// FUNCTION: SHH360 0x8238f948 ?GetPtr@?$IInstancePtr@UIMaterialBlendControl@@@@QBAPAUIMaterialBlendControl@@XZ
// FUNCTION: SHH360 0x8238f9c0 ?GetRTTI@IMorphObject@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8238fee8 ??B?$IInstancePtr@UIMaterialBlendControl@@@@QBAPAUIMaterialBlendControl@@XZ
// FUNCTION: SHH360 0x82390128 ?SlayEd_QueryDrawInfo@IMorphObject@@QAAXAAU?$TArray@PAUTInstRenderData@@@@@Z

// FUNCTION: SHH360 0x8318dd28 static ??__E__s_IMorphObjectScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de0d0 static ??__F__s_IMorphObjectScriptDef@@YAXXZ
