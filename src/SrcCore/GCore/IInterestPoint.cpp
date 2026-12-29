#include "IInterestPoint.h"
#include "GObjects/InstanceManager.h"
#include "AIDatabase.h"























INSTANCE_IMPLEMENT(IInterestPoint, IAIHint) // FUNCTION: SHH 0x106c4dd0 // FUNCTION: SHH 0x106c4de0 // FUNCTION: SHH 0x106c4df0 // FUNCTION: SHH 0x106c4e00 // FUNCTION: SHH 0x106c4e10 // FUNCTION: SHH360 0x82659bc0 // FUNCTION: SHH360 0x82659bd0 // FUNCTION: SHH360 0x82659be0 // FUNCTION: SHH360 0x82659be8 // FUNCTION: SHH360 0x82659bf8










IInterestPoint::IInterestPoint() // FUNCTION: SHH 0x106c4e50 // FUNCTION: SHH360 0x82659c28
{
	m_eHintType = HINTTYPE_InterestPoint;
	m_bObeyFacing = true;
}

IInterestPoint::~IInterestPoint() // FUNCTION: SHH 0x106c4ed0 // FUNCTION: SHH360 0x82659ca0
{

}

void IInterestPoint::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106c4f30 // FUNCTION: SHH360 0x82659ce8
{
	Parent::HandleUseComplete(pAI);
}

void IInterestPoint::Prop_Serialize() // FUNCTION: SHH 0x106c4f50 // FUNCTION: SHH360 0x82659cf0
{
	Parent::Prop_Serialize();
	const TArray<TIDString>& types = TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->GetInterestPointTypes();
	GetClassScriptDef()->Prop_AddDrpIDStr("Interest Point Type", m_interestPointType, 0x40, types);

}









void IInterestPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106c4fb0 // FUNCTION: SHH360 0x82659d58
{
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IInterestPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c4fd0 // FUNCTION: SHH360 0x82659d60
{
	return "InterestPoints";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106c51a0 ??_EIInterestPoint@@UAEPAXI@Z // FUNCTION: SHH360 0x8265a130
// FUNCTION: SHH 0x106c5530 ??_E?$TScriptDefTemplate@UIInterestPoint@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82659fa8
// FUNCTION: SHH 0x106c51e0 ?CreateInstance@?$TScriptDefTemplate@UIInterestPoint@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82659db8
// FUNCTION: SHH 0x106c5360 ?GetTypeInfo@?$TScriptDefTemplate@UIInterestPoint@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8265a198
// FUNCTION: SHH 0x106c5390 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInterestPoint@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82659e90

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82659bb0 ?GetInterestPointTypes@TAIDB_ConstantsRecord@@QAAABU?$TArray@UTIDString@@@@XZ
// FUNCTION: SHH360 0x82659bb8 ??1?$TScriptDefTemplate@UIInterestPoint@@@@UAA@XZ
// FUNCTION: SHH360 0x82659c78 ?GetRTTIName@IInterestPoint@@SAPBDXZ
// FUNCTION: SHH360 0x82659d70 ??0?$TScriptDefTemplate@UIInterestPoint@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82659ff8 ?GetRTTI@IInterestPoint@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83191d60 static ??__E__s_IInterestPointScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df0e0 static ??__F__s_IInterestPointScriptDef@@YAXXZ
