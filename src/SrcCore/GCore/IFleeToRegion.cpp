#include "IFleeToRegion.h"
#include "GObjects/InstanceManager.h"
#include "AIHintDefines.h"






















INSTANCE_IMPLEMENT(IFleeToRegion, IAIHintRegion) // FUNCTION: SHH 0x106c4550 // FUNCTION: SHH 0x106c4560 // FUNCTION: SHH 0x106c4570 // FUNCTION: SHH 0x106c4580 // FUNCTION: SHH 0x106c4590 // FUNCTION: SHH360 0x82659508 // FUNCTION: SHH360 0x82659518 // FUNCTION: SHH360 0x82659528 // FUNCTION: SHH360 0x82659530 // FUNCTION: SHH360 0x82659540






IFleeToRegion::IFleeToRegion() // FUNCTION: SHH 0x106c45d0 // FUNCTION: SHH360 0x82659570
{
	m_eHintType = HINTTYPE_FleeToRegion;
	m_eUrgency = MOVEURGENCY_Run;
	m_fOffset = 8.0f;
	m_fWidth = 60.0f;
	m_fHeight = 36.0f;
	m_fDepth = 60.0f;
	m_bObeyFacing = true;

}

IFleeToRegion::~IFleeToRegion() // FUNCTION: SHH 0x106c4660 // FUNCTION: SHH360 0x82659618
{

}






bool IFleeToRegion::Init() // FUNCTION: SHH 0x106c4680 // FUNCTION: SHH360 0x82659628
{
	if (!Parent::Init())
		return false;
	return true;



}







void IFleeToRegion::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106c46a0 // FUNCTION: SHH360 0x82659658
{
	Parent::HandleArrival(pAI);
}







void IFleeToRegion::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106c46c0 // FUNCTION: SHH360 0x82659660
{
	Parent::HandleDeparture(pAI);
}






void IFleeToRegion::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106c46e0 // FUNCTION: SHH360 0x82659668
{
	Parent::HandleUseComplete(pAI);
}







void IFleeToRegion::Prop_Serialize() // FUNCTION: SHH 0x106c4700 // FUNCTION: SHH360 0x82659670
{
	Parent::Prop_Serialize();
}







bool IFleeToRegion::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106c4720 // FUNCTION: SHH360 0x82659678
{
	if (!Parent::IsTacticallyValid(pAI, pRequest, pResponse, TACTICS_Standard))
		return false;
	return true;







}








bool IFleeToRegion::GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response) // FUNCTION: SHH 0x106c4750 // FUNCTION: SHH360 0x82659b10
{
	response.m_coverFlags = 0;
	response.m_coverSlot = 0;
	GetRandomPosition(response.m_vPosition);
	response.m_fOffset = GetOffset();
	return true;

}








bool IFleeToRegion::GetRandomPosition(TVector& vPosition) // FUNCTION: SHH 0x106c47a0 // FUNCTION: SHH360 0x826596b0
{
	vPosition = Mtx_GetWorld().rl;
	return true;



}






void IFleeToRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106c47e0 // FUNCTION: SHH360 0x826596f8
{
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IFleeToRegion::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c4800 // FUNCTION: SHH360 0x82659700
{
	return "Cover";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106c49f0 ??_GIFleeToRegion@@UAEPAXI@Z // FUNCTION: SHH360 0x82659ab0
// FUNCTION: SHH 0x106c4d80 ??_E?$TScriptDefTemplate@UIFleeToRegion@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82659928
// FUNCTION: SHH 0x106c4a30 ?CreateInstance@?$TScriptDefTemplate@UIFleeToRegion@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82659758
// FUNCTION: SHH 0x106c4bb0 ?GetTypeInfo@?$TScriptDefTemplate@UIFleeToRegion@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82659b78
// FUNCTION: SHH 0x106c4be0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFleeToRegion@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82659830

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82659500 ??1?$TScriptDefTemplate@UIFleeToRegion@@@@UAA@XZ
// FUNCTION: SHH360 0x826595f0 ?GetRTTIName@IFleeToRegion@@SAPBDXZ
// FUNCTION: SHH360 0x82659710 ??0?$TScriptDefTemplate@UIFleeToRegion@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82659978 ?GetRTTI@IFleeToRegion@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83191cf0 static ??__E__s_IFleeToRegionScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df0d0 static ??__F__s_IFleeToRegionScriptDef@@YAXXZ
