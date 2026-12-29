#include "AIAttributes.h"
#include "AIDatabase.h"
#include "AITools.h"
#include "AIXML.h"
#include "AIEnumValues.h"
#include "AIMovementControllerBase.h"
#include "AIConfidence.h"
#include "IInstancePtr.hpp"
#include "GObjects/InstanceManager.h"
#include "GObjects/TInstRenderData.h"
#include "StdDynArray.hpp"
#include "StdMap.h"
#include "StdSequenceOptimizers.hpp"
#include "StdSimple.h"
#include "StdAssert.h"
#include <float.h>

TAIAttributes::TAIAttributes_Data::TAIAttributes_Data() // FUNCTION: SHH 0x105edff0 // FUNCTION: SHH360 0x825c6c28
	: m_bAlwaysSeeEnemy(false),
	  m_fDefaultConfidence(0.0f),
	  m_fSightRadius(0.0f),
	  m_fAlertSightRadius(0.0f),
	  m_fHintSenseDist_Cover(1000.0f),
	  m_fHintSenseDist_InterestPoints(1000.0f),
	  m_fHintSenseDist_Other(1000.0f),
	  m_fUpdateRate(0.0f),
	  m_eCharClass((unsigned int)CHARCLASS_INVALID),
	  m_fEnemyRecoveryTime(0.0f),
	  m_bCanJoinSquads(false),
	  m_bCanLeadSquads(false),
	  m_fBlockProbability(0.0f),
	  m_nBlockMinCount(0),
	  m_nBlockMaxCount(0),
	  m_fGuardErosionTime(0.0f),
	  m_fGuardResetIncrementTime(0.0f),
	  m_fGuardErosionTimeCap(0.0f),
	  m_nHitCountBeforeBlowbackMin(0),
	  m_nHitCountBeforeBlowbackMax(0),
	  m_fOuterAttackZoneRadius(100.0f),
	  m_fInnerAttackZoneRadius(80.0f),
	  m_fOuterWaitRadius(220.0f),
	  m_fInnerWaitRadius(150.0f),
	  m_bCanAttackRanged(true),
	  m_fEncroachmentAggression(0.5f),
	  m_fBlockRange(0.0f),
	  m_fMinDistForRangedAttacks(250.0f),
	  m_fTargetRecentlyVisibleTime(10.0f),
	  m_fCarefulFriendlyShootAngle(15.0f),
	  m_fStalkMotionChangeTimeMin(0.5f),
	  m_fStalkMotionChangeTimeMax(1.5f),
	  m_fStalkIdlePercentage(0.3f),
	  m_fStalkAttackIdlePercentage(0.3f),
	  m_bCarefulWithRangedAttacks(false),
	  m_fSuppressionTime(5.0f),
	  m_bCanBeSuppressed(true),
	  m_fInitialAttackDelay(0.0f),
	  m_fInitialAlpha(0.0f),
	  m_fInitialBeta(0.0f),
	  m_fInitialGamma(0.0f),
	  m_fVerticalDisregardDistance(36.0f),
	  m_fAccuracy(0.0f),
	  m_fHearingRadius(1500.0f),
	  m_fSightFOV(180.0f),
	  m_fSightVerticalFOV(180.0f),
	  m_fMinBlockerWeight(20.0f),
	  m_fSplineGen_TanOffsetInchesPerFootPerSecond(3.0f),
	  m_fSplineGen_MaxTanDistance(80.0f),
	  m_fSplineGen_EndTangentLengthFraction(0.2f),
	  m_fSplineGen_StartTangentLengthFraction(0.0f),
	  m_fSplineNav_DotCompareForTBoost(0.5f),
	  m_fSplineNav_TBoostBySampleFactor(2.0f),
	  m_fSplineNav_SampleSizeInchesPerFoot(1.5f),
	  m_fNav_NoSplineTurnSpeedMin(80.0f),
	  m_fNav_NoSplineTurnSpeedMax(500.0f),
	  m_fNav_WithSplineTurnSpeedMin(200.0f),
	  m_fNav_WithSplineTurnSpeedMax(1000.0f),
	  m_fNav_IMSInteractDotCompare(0.7f),
	  m_nNav_StringPullIterations(2),
	  m_bNav_UseSplines(true),
	  m_fNav_AllowSplineElapsedMax(0.06f),
	  m_fRetreatCombatTime(0.0f),
	  m_bAllowRetreatRangeAttacks(false),
	  m_fMinEncroachment(0.0f),
	  m_fMinGroundEncroachment(0.0f),
	  m_bCanBlockWithWeapon(false),
	  m_bBreakFromContainmentAfterCombat(false),
	  m_bAttacksRequireWalkable(true),
	  m_optimizeFlags(0),
	  m_fAttackBias_Kill(2.0f),
	  m_pContainToRegion(0),
	  m_bAutoDecayAwareness(false),
	  m_fAwarenessDecayTimeAlert(0.0f),
	  m_fAwarenessDecayTimeSuspicious(0.0f)

















{


	for (int iChar = 0; iChar < TAITools::GetNumCharacterClasses(); iChar++)
	{
		m_dCharacterStances.Add(STANCE_Neutral);
	}
}

TAIAttributes::TAIAttributes_Data::~TAIAttributes_Data() // FUNCTION: SHH 0x105ee600 // FUNCTION: SHH360 0x825c6958
{

}


















TAIAttributes::TAIAttributes() : m_nCharacterSetHash(0) // FUNCTION: SHH 0x105ee700 // FUNCTION: SHH360 0x825c6f40
{

	m_tickFunctionName = "Tick";
}

TAIAttributes::~TAIAttributes() // FUNCTION: SHH 0x105ee7d0 // FUNCTION: SHH360 0x825c69c8
{

}









bool TAIAttributes::SynchToAttribRecord(TAIDB_AttributeSetRecord* pRecord) // FUNCTION: SHH 0x105ee880 // FUNCTION: SHH360 0x825c7888
{
	if (!pRecord)
	{
		Warning(WARNING_Programming, "TAIAttributes::SynchToAttribRecord(): Invalid attribute record (NULL).");
	}


	if (pRecord)
	{



		m_Data = pRecord->attributeData;

		return true;
	}


	return false;
}










void TAIAttributes::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105ee930 // FUNCTION: SHH360 0x825c3728
{





	pScriptDef->Prop_AddFlt("Sight Radius", m_Data.m_fSightRadius, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect visual stimuli.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Hint Range - Cover", m_Data.m_fHintSenseDist_Cover, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect COVER hints.");
	pScriptDef->Prop_AddFlt("Hint Range - Interest Points", m_Data.m_fHintSenseDist_InterestPoints, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect Interest Points.");
	pScriptDef->Prop_AddFlt("Hint Range - Other", m_Data.m_fHintSenseDist_Other, 0, 0.0f, 1.0e38f)->SetHelpText("How far we can detect hints.");
	pScriptDef->Prop_AddFlt("Update Rate", m_Data.m_fUpdateRate, 0, 0.0f, 1.0e38f)->SetHelpText("How often we ticks.");
	pScriptDef->Prop_AddFlt("Target-Recently-Visible Time.", m_Data.m_fTargetRecentlyVisibleTime, 0, 0.0f, 1.0e38f)->SetHelpText("Affects search and reacquire actions.  When the target is invisible for this amount of time, they're no longer considered 'recently' visible.");
	pScriptDef->Prop_AddFlt("Accuracy", m_Data.m_fAccuracy, 0, 0.0f, 1.0f)->SetHelpText("Accuracy factor for throwing / shooting.");
	pScriptDef->Prop_AddFlt("Min Ranged Distance", m_Data.m_fMinDistForRangedAttacks, 0, 0.0f, 1.0e38f)->SetHelpText("Within this distance to the target, AIs won't consider ranged attacks.");
	pScriptDef->Prop_AddFlt("Sight FOV", m_Data.m_fSightFOV, 0, 0.0f, 1.0e38f)->SetHelpText("Our field-of-view.");
	pScriptDef->Prop_AddFlt("Sight Vertical FOV", m_Data.m_fSightVerticalFOV, 0, 0.0f, 1.0e38f)->SetHelpText("Our vertical field-of-view.");
	pScriptDef->Prop_AddFlt("Hearing Radius", m_Data.m_fHearingRadius, 0, 0.0f, 1.0e38f)->SetHelpText("Our maximum hearing distance.");
	pScriptDef->Prop_AddBool("Can Join Squads", m_Data.m_bCanJoinSquads, 0)->SetHelpText("Whether or not the AI can join squads.");
	pScriptDef->Prop_AddBool("Can Lead Squads", m_Data.m_bCanLeadSquads, 0)->SetHelpText("Whether or not the AI can lead squads.");
	pScriptDef->Prop_AddFlt("Shoot Safety Angle", m_Data.m_fCarefulFriendlyShootAngle, 0, -1.0e38f, 1.0e38f)->SetHelpText("If a friendly is within this angle, we won't shoot.");
	pScriptDef->Prop_AddFlt("Initial Confidence", m_Data.m_fDefaultConfidence, 0, 0.0f, 200.0f)->SetHelpText("Starting confidence level for this character.");
	pScriptDef->Prop_AddBool("Can Attack Ranged", m_Data.m_bCanAttackRanged, 0)->SetHelpText("If FALSE, character cannot use ranged weapons.");

	pScriptDef->Prop_AddFlt("Min Blocker Weight", m_Data.m_fMinBlockerWeight, 0, 0.0f, 1.0e38f)->SetHelpText("Dynamic navmesh blockers lighter than this will be ignored during navigation.");
	pScriptDef->Prop_AddBool("Auto Decay Awareness", m_Data.m_bAutoDecayAwareness, 0)->SetHelpText("If TRUE, our alertness level with automatically decay when targets are no longer visible.");
	pScriptDef->Prop_AddFlt("Awareness Decay Time - Alert", m_Data.m_fAwarenessDecayTimeAlert, 0, -1.0e38f, 1.0e38f)->SetHelpText("Once this much time (in seconds) passes since the last time we saw a hostile target, we'll drop from Alert to Suspicious.");

	pScriptDef->Prop_AddFlt("Awareness Decay Time - Suspicious", m_Data.m_fAwarenessDecayTimeSuspicious, 0, -1.0e38f, 1.0e38f)->SetHelpText("Once this much time (in seconds) passes since the last time we saw a hostile target, we'll drop from Suspicious to Relaxed.");
	pScriptDef->Prop_AddFlt("Initial Alpha", m_Data.m_fInitialAlpha, 0, 0.0f, FLT_MAX)->SetHelpText("Initial \"Alpha Drive\" value for the character.");
	pScriptDef->Prop_AddFlt("Initial Beta", m_Data.m_fInitialBeta, 0, 0.0f, FLT_MAX)->SetHelpText("Initial \"Beta Drive\" value for the character.");

	pScriptDef->Prop_AddFlt("Initial Gamma", m_Data.m_fInitialGamma, 0, 0.0f, FLT_MAX)->SetHelpText("Initial \"Gamma Drive\" value for the character.");


	pScriptDef->Prop_AddStr("Tick Script Function", m_tickFunctionName, 0)->SetHelpText("The name of the script function within the AI namespace to execute each tick.");


	pScriptDef->Prop_AddBool("Always See Enemy", m_Data.m_bAlwaysSeeEnemy, 0)->SetHelpText("If TRUE, character can see the enemy through walls, collision, etc.");
	TAIDB_ConstantsRecord* pConstantsDB = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();
	ASSERT(pConstantsDB);
	if (pConstantsDB->m_dAggressionLevels.Length() > 0)
	{
		pScriptDef->Prop_AddDrpIDStr("Initial Aggression Level", m_Data.m_defaultAggressionLevel, 0, pConstantsDB->m_dAggressionLevels)->SetHelpText("Change the default aggression level for this character.");
	}


	pScriptDef->Prop_AddBool("No contain after Combat", m_Data.m_bBreakFromContainmentAfterCombat, 0)->SetHelpText("Ignore cover regions after engaging in combat.");
	pScriptDef->Prop_AddFlg_Begin_("Flags", m_Data.m_optimizeFlags, 0, __FILE__, __LINE__);

	pScriptDef->Prop_AddFlgBit("Ignore Block Speed Open", m_Data.m_optimizeFlags, 0, 1);

	pScriptDef->Prop_AddFlg_End();


}










void TAIAttributes::LoadSet(const char* attribSetName) // FUNCTION: SHH 0x105eef90 // FUNCTION: SHH360 0x825c2e88
{


	TAIDB_AttributeSetRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(attribSetName);
	if (!pRecord)
	{

		ASSERTMSG(0, TString("TAIAttributes::LoadSet(): Failed to load attribute set \"%s\".  If the associated XML file exists, you may need to run AssetScan.", attribSetName));
		return;
	}



	if (!m_actionSetName.Length() && !m_goalSetName.Length())
	{

		ASSERTMSG(0, "TAIAttributes::LoadSet(): The character's Action and Goal sets must be specified before the attribute set.");
	}


	SynchToAttribRecord(pRecord);



	m_nCharacterSetHash = TAITools::GetStringHash(attribSetName);
}









void TAIAttributes::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICharacter* pChar) // FUNCTION: SHH 0x105ef140 // FUNCTION: SHH360 0x825c2f88
{
#ifndef _XBOX
	TInstRenderDataSphere* pSightSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_Data.m_fSightRadius);
	pSightSphere->m_nFilter = RENDER_BOUND;
	pSightSphere->m_bUseOverrideColor = true;
	pSightSphere->m_rgbColor.Set(0.0f, 0.0f, 1.0f);
	dList.Add(pSightSphere);
	TInstRenderDataSphere* pHearingSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_Data.m_fHearingRadius);
	pHearingSphere->m_nFilter = RENDER_BOUND;
	pHearingSphere->m_bUseOverrideColor = true;
	pHearingSphere->m_rgbColor.Set(0.0f, 1.0f, 0.0f);
	dList.Add(pHearingSphere);
#endif
}
// FUNCTION: SHH 0x105ef920 ??1TEventConfidenceEffectList@@QAE@XZ // FUNCTION: SHH360 0x825c55a0
// FUNCTION: SHH 0x105ef940 ??1TMovementControllerEntryList@@QAE@XZ // FUNCTION: SHH360 0x825c6950
// FUNCTION: SHH 0x105ef960 ??_ETAIAttributes@@UAEPAXI@Z // FUNCTION: SHH360 0x825c6fd0
// FUNCTION: SHH 0x105ef9a0 ??4TAIAttributes_Data@TAIAttributes@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x825c7580

// FUNCTION: SHH 0x105f11d0 ??1?$IInstancePtr@UIAIHintRegion@@@@QAE@XZ // FUNCTION: SHH360 0x825c3238
template IInstancePtr<IAIHintRegion>::~IInstancePtr();

// FUNCTION: SHH 0x105f2780 ??1?$TArray@UTXMLCustomField@@@@UAE@XZ // FUNCTION: SHH360 0x825c4a70
template TArray<TXMLCustomField>::~TArray();
// FUNCTION: SHH 0x105f28a0 ?OnHeapSwitch@?$TArray@UTXMLCustomField@@@@UAEXXZ // FUNCTION: SHH360 0x825c30a0
template void TArray<TXMLCustomField>::OnHeapSwitch();
// FUNCTION: SHH 0x105f28e0 ?OnHeapReset@?$TArray@UTXMLCustomField@@@@UAEXXZ // FUNCTION: SHH360 0x825c4b10
template void TArray<TXMLCustomField>::OnHeapReset();
// FUNCTION: SHH 0x105f2c00 ?Clear@?$TArray@UTXMLCustomField@@@@QAEXXZ // FUNCTION: SHH360 0x825c4db8
template void TArray<TXMLCustomField>::Clear();
// FUNCTION: SHH 0x105f2cb0 ?Add@?$TArray@UTXMLCustomField@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825c5e68
template void TArray<TXMLCustomField>::Add(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f2ea0 ??0?$TArray@UTXMLCustomField@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825c5fa0
template TArray<TXMLCustomField>::TArray(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f2f70 ??4?$TArray@UTXMLCustomField@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c6010
template TArray<TXMLCustomField>& TArray<TXMLCustomField>::operator=(TArray<TXMLCustomField> const&);
// FUNCTION: SHH 0x105f3050 ?Add@?$TArray@UTXMLCustomField@@@@QAEHABUTXMLCustomField@@@Z // FUNCTION: SHH360 0x825c5b40
template int TArray<TXMLCustomField>::Add(TXMLCustomField const&);
// FUNCTION: SHH 0x105f3390 ?Expand@?$TArray@UTXMLCustomField@@@@AAEXH@Z // FUNCTION: SHH360 0x825c57d0
template void TArray<TXMLCustomField>::Expand(int);
// FUNCTION: SHH 0x105f3430 ?MoveToNewBuffer@?$TArray@UTXMLCustomField@@@@AAEXXZ // FUNCTION: SHH360 0x825c5000
template void TArray<TXMLCustomField>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f34b0 ??$Add@PBUTXMLCustomField@@@?$TArray@UTXMLCustomField@@@@QAEXPBUTXMLCustomField@@0@Z // FUNCTION: SHH360 0x825c5cd0
template void TArray<TXMLCustomField>::Add<TXMLCustomField const*>(TXMLCustomField const*, TXMLCustomField const*);
// FUNCTION: SHH 0x105f3c40 ??0?$TArray@UTXMLCustomField@@@@QAE@XZ // FUNCTION: SHH360 0x825c3048
template TArray<TXMLCustomField>::TArray();
// FUNCTION: SHH 0x105f3fd0 ?Reset@?$TArray@UTXMLCustomField@@@@QAEXXZ // FUNCTION: SHH360 0x825c46b8
template void TArray<TXMLCustomField>::Reset();
// FUNCTION: SHH 0x105f40b0 ?Erase@?$TArray@UTXMLCustomField@@@@QAEXPAUTXMLCustomField@@0@Z // FUNCTION: SHH360 0x825c4748
template void TArray<TXMLCustomField>::Erase(TXMLCustomField*, TXMLCustomField*);
// FUNCTION: SHH 0x105f41d0 ?SetAllocLength@?$TArray@UTXMLCustomField@@@@QAEXH@Z // FUNCTION: SHH360 0x825c53f8
template void TArray<TXMLCustomField>::SetAllocLength(int);
// FUNCTION: SHH 0x105f4330 ?Allocate@?$TArray@UTXMLCustomField@@@@CAPAUTXMLCustomField@@H@Z // FUNCTION: SHH360 0x825c35f0
template TXMLCustomField* TArray<TXMLCustomField>::Allocate(int);

// FUNCTION: SHH 0x105f29d0 ??_E?$TArray@UTXMLCustomField@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825c4bf0

// FUNCTION: SHH 0x105f0130 ??0?$TArray@UTEventConfidenceEffect@@@@QAE@XZ // FUNCTION: SHH360 0x825c2fd0
template TArray<TEventConfidenceEffect>::TArray();
// FUNCTION: SHH 0x105f01b0 ??1?$TArray@UTEventConfidenceEffect@@@@UAE@XZ // FUNCTION: SHH360 0x825c4940
template TArray<TEventConfidenceEffect>::~TArray();
// FUNCTION: SHH 0x105f02b0 ??4?$TArray@UTEventConfidenceEffect@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c61f0
template TArray<TEventConfidenceEffect>& TArray<TEventConfidenceEffect>::operator=(TArray<TEventConfidenceEffect> const&);
// FUNCTION: SHH 0x105f0390 ?OnHeapSwitch@?$TArray@UTEventConfidenceEffect@@@@UAEXXZ // FUNCTION: SHH360 0x825c3028
template void TArray<TEventConfidenceEffect>::OnHeapSwitch();
// FUNCTION: SHH 0x105f03d0 ?OnHeapReset@?$TArray@UTEventConfidenceEffect@@@@UAEXXZ // FUNCTION: SHH360 0x825c49e0
template void TArray<TEventConfidenceEffect>::OnHeapReset();
// FUNCTION: SHH 0x105f12e0 ?Reset@?$TArray@UTEventConfidenceEffect@@@@QAEXXZ // FUNCTION: SHH360 0x825c4c40
template void TArray<TEventConfidenceEffect>::Reset();
// FUNCTION: SHH 0x105f13a0 ?Add@?$TArray@UTEventConfidenceEffect@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825c5e00
template void TArray<TEventConfidenceEffect>::Add(TArray<TEventConfidenceEffect> const&);
// FUNCTION: SHH 0x105f1430 ?Add@?$TArray@UTEventConfidenceEffect@@@@QAEHABUTEventConfidenceEffect@@@Z // FUNCTION: SHH360 0x825c5a68
template int TArray<TEventConfidenceEffect>::Add(TEventConfidenceEffect const&);
// FUNCTION: SHH 0x105f1680 ?Erase@?$TArray@UTEventConfidenceEffect@@@@QAEXPAUTEventConfidenceEffect@@0@Z // FUNCTION: SHH360 0x825c4cd0
template void TArray<TEventConfidenceEffect>::Erase(TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f1770 ??$Destroy@PAUTEventConfidenceEffect@@@opt@@YAXPAUTEventConfidenceEffect@@0@Z // FUNCTION: SHH360 0x825c43a8
template void opt::Destroy<TEventConfidenceEffect*>(TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f2d40 ?Expand@?$TArray@UTEventConfidenceEffect@@@@AAEXH@Z // FUNCTION: SHH360 0x825c5710
template void TArray<TEventConfidenceEffect>::Expand(int);
// FUNCTION: SHH 0x105f2de0 ?MoveToNewBuffer@?$TArray@UTEventConfidenceEffect@@@@AAEXXZ // FUNCTION: SHH360 0x825c4f70
template void TArray<TEventConfidenceEffect>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f2e60 ??$Add@PBUTEventConfidenceEffect@@@?$TArray@UTEventConfidenceEffect@@@@QAEXPBUTEventConfidenceEffect@@0@Z // FUNCTION: SHH360 0x825c5c90
template void TArray<TEventConfidenceEffect>::Add<TEventConfidenceEffect const*>(TEventConfidenceEffect const*, TEventConfidenceEffect const*);
// FUNCTION: SHH 0x105f3d50 ?SetAllocLength@?$TArray@UTEventConfidenceEffect@@@@QAEXH@Z // FUNCTION: SHH360 0x825c5300
template void TArray<TEventConfidenceEffect>::SetAllocLength(int);
// FUNCTION: SHH 0x105f3ec0 ?Allocate@?$TArray@UTEventConfidenceEffect@@@@CAPAUTEventConfidenceEffect@@H@Z // FUNCTION: SHH360 0x825c35c8
template TEventConfidenceEffect* TArray<TEventConfidenceEffect>::Allocate(int);

// FUNCTION: SHH 0x105f11e0 ??_G?$TArray@UTEventConfidenceEffect@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825c4ba0

// FUNCTION: SHH 0x105f04a0 ??0?$TArray@UTMovementControllerEntry@@@@QAE@XZ // FUNCTION: SHH360 0x825c30c8
template TArray<TMovementControllerEntry>::TArray();
// FUNCTION: SHH 0x105f0520 ??1?$TArray@UTMovementControllerEntry@@@@UAE@XZ // FUNCTION: SHH360 0x825c6560
template TArray<TMovementControllerEntry>::~TArray();
// FUNCTION: SHH 0x105f0620 ??4?$TArray@UTMovementControllerEntry@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c74b8
template TArray<TMovementControllerEntry>& TArray<TMovementControllerEntry>::operator=(TArray<TMovementControllerEntry> const&);
// FUNCTION: SHH 0x105f0700 ?OnHeapSwitch@?$TArray@UTMovementControllerEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825c3120
template void TArray<TMovementControllerEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x105f0740 ?OnHeapReset@?$TArray@UTMovementControllerEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825c6600
template void TArray<TMovementControllerEntry>::OnHeapReset();
// FUNCTION: SHH 0x105f1220 ??_E?$TArray@UTMovementControllerEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825c6690
// FUNCTION: SHH 0x105f1820 ?Reset@?$TArray@UTMovementControllerEntry@@@@QAEXXZ // FUNCTION: SHH360 0x825c66e0
template void TArray<TMovementControllerEntry>::Reset();
// FUNCTION: SHH 0x105f18e0 ?Add@?$TArray@UTMovementControllerEntry@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825c7450
template void TArray<TMovementControllerEntry>::Add(TArray<TMovementControllerEntry> const&);
// FUNCTION: SHH 0x105f1970 ?Add@?$TArray@UTMovementControllerEntry@@@@QAEHABUTMovementControllerEntry@@@Z // FUNCTION: SHH360 0x825c7340
template int TArray<TMovementControllerEntry>::Add(TMovementControllerEntry const&);
// FUNCTION: SHH 0x105f1bd0 ?Erase@?$TArray@UTMovementControllerEntry@@@@QAEXPAUTMovementControllerEntry@@0@Z // FUNCTION: SHH360 0x825c6a30
template void TArray<TMovementControllerEntry>::Erase(TMovementControllerEntry*, TMovementControllerEntry*);
// FUNCTION: SHH 0x105f1ce0 ??$Destroy@PAUTMovementControllerEntry@@@opt@@YAXPAUTMovementControllerEntry@@0@Z // FUNCTION: SHH360 0x825c6408
template void opt::Destroy<TMovementControllerEntry*>(TMovementControllerEntry*, TMovementControllerEntry*);
// FUNCTION: SHH 0x105f34f0 ?Expand@?$TArray@UTMovementControllerEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x825c7298
template void TArray<TMovementControllerEntry>::Expand(int);
// FUNCTION: SHH 0x105f3590 ?MoveToNewBuffer@?$TArray@UTMovementControllerEntry@@@@AAEXXZ // FUNCTION: SHH360 0x825c70d8
template void TArray<TMovementControllerEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f3610 ??$Add@PBUTMovementControllerEntry@@@?$TArray@UTMovementControllerEntry@@@@QAEXPBUTMovementControllerEntry@@0@Z // FUNCTION: SHH360 0x825c7410
template void TArray<TMovementControllerEntry>::Add<TMovementControllerEntry const*>(TMovementControllerEntry const*, TMovementControllerEntry const*);
// FUNCTION: SHH 0x105f4440 ?SetAllocLength@?$TArray@UTMovementControllerEntry@@@@QAEXH@Z // MATCH-PENDING: R17, X360 _d MoveOpt line 51 discards the placement_new result but does not establish the explicit void cast. // FUNCTION: SHH360 0x825c7168
template void TArray<TMovementControllerEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x105f45b0 ?Allocate@?$TArray@UTMovementControllerEntry@@@@CAPAUTMovementControllerEntry@@H@Z // FUNCTION: SHH360 0x825c3618
template TMovementControllerEntry* TArray<TMovementControllerEntry>::Allocate(int);

// FUNCTION: SHH 0x105f0810 ??0?$TArray@W4EAIStance@@@@QAE@XZ // FUNCTION: SHH360 0x825c3140
template TArray<EAIStance>::TArray();
// FUNCTION: SHH 0x105f0890 ??1?$TArray@W4EAIStance@@@@UAE@XZ // FUNCTION: SHH360 0x825c4148
template TArray<EAIStance>::~TArray();
// FUNCTION: SHH 0x105f09a0 ??4?$TArray@W4EAIStance@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c62e8
template TArray<EAIStance>& TArray<EAIStance>::operator=(TArray<EAIStance> const&);
// FUNCTION: SHH 0x105f0a80 ?OnHeapSwitch@?$TArray@W4EAIStance@@@@UAEXXZ // FUNCTION: SHH360 0x825c3198
template void TArray<EAIStance>::OnHeapSwitch();
// FUNCTION: SHH 0x105f0ac0 ?OnHeapReset@?$TArray@W4EAIStance@@@@UAEXXZ // FUNCTION: SHH360 0x825c41c0
template void TArray<EAIStance>::OnHeapReset();
// FUNCTION: SHH 0x105f0ba0 ?Add@?$TArray@W4EAIStance@@@@QAEHABW4EAIStance@@@Z // FUNCTION: SHH360 0x825c58f8
template int TArray<EAIStance>::Add(EAIStance const&);
// FUNCTION: SHH 0x105f1260 ??_G?$TArray@W4EAIStance@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825c4308
// FUNCTION: SHH 0x105f1d40 ?Reset@?$TArray@W4EAIStance@@@@QAEXXZ // FUNCTION: SHH360 0x825c4408
template void TArray<EAIStance>::Reset();
// FUNCTION: SHH 0x105f1e10 ?Add@?$TArray@W4EAIStance@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825c5ed0
template void TArray<EAIStance>::Add(TArray<EAIStance> const&);
// FUNCTION: SHH 0x105f1ea0 ?Erase@?$TArray@W4EAIStance@@@@QAEXPAW4EAIStance@@0@Z // FUNCTION: SHH360 0x825c4470
template void TArray<EAIStance>::Erase(EAIStance*, EAIStance*);
// FUNCTION: SHH 0x105f1fa0 ?Expand@?$TArray@W4EAIStance@@@@AAEXH@Z // FUNCTION: SHH360 0x825c55a8
template void TArray<EAIStance>::Expand(int);
// FUNCTION: SHH 0x105f2040 ?MoveToNewBuffer@?$TArray@W4EAIStance@@@@AAEXXZ // FUNCTION: SHH360 0x825c4e40
template void TArray<EAIStance>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f3650 ?SetAllocLength@?$TArray@W4EAIStance@@@@QAEXH@Z // FUNCTION: SHH360 0x825c5090
template void TArray<EAIStance>::SetAllocLength(int);
// FUNCTION: SHH 0x105f3870 ?Allocate@?$TArray@W4EAIStance@@@@CAPAW4EAIStance@@H@Z // FUNCTION: SHH360 0x825c3498
template EAIStance* TArray<EAIStance>::Allocate(int);
// FUNCTION: SHH 0x105f38c0 ??$Add@PBW4EAIStance@@@?$TArray@W4EAIStance@@@@QAEXPBW4EAIStance@@0@Z // FUNCTION: SHH360 0x825c5d10
template void TArray<EAIStance>::Add<EAIStance const*>(EAIStance const*, EAIStance const*);

// FUNCTION: SHH 0x105f0cf0 ??0?$TArray@W4EAISensorType@@@@QAE@XZ // FUNCTION: SHH360 0x825c31b8
template TArray<EAISensorType>::TArray();
// FUNCTION: SHH 0x105f0d70 ??1?$TArray@W4EAISensorType@@@@UAE@XZ // FUNCTION: SHH360 0x825c4228
template TArray<EAISensorType>::~TArray();
// FUNCTION: SHH 0x105f0e80 ??4?$TArray@W4EAISensorType@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c6378
template TArray<EAISensorType>& TArray<EAISensorType>::operator=(TArray<EAISensorType> const&);
// FUNCTION: SHH 0x105f0f60 ?OnHeapSwitch@?$TArray@W4EAISensorType@@@@UAEXXZ // FUNCTION: SHH360 0x825c3210
template void TArray<EAISensorType>::OnHeapSwitch();
// FUNCTION: SHH 0x105f0fa0 ?OnHeapReset@?$TArray@W4EAISensorType@@@@UAEXXZ // FUNCTION: SHH360 0x825c42a0
template void TArray<EAISensorType>::OnHeapReset();
// FUNCTION: SHH 0x105f1080 ?Add@?$TArray@W4EAISensorType@@@@QAEHABW4EAISensorType@@@Z // FUNCTION: SHH360 0x825c59b0
template int TArray<EAISensorType>::Add(EAISensorType const&);
// FUNCTION: SHH 0x105f12a0 ??_G?$TArray@W4EAISensorType@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825c4358
// FUNCTION: SHH 0x105f2110 ?Reset@?$TArray@W4EAISensorType@@@@QAEXXZ // FUNCTION: SHH360 0x825c4518
template void TArray<EAISensorType>::Reset();
// FUNCTION: SHH 0x105f21e0 ?Add@?$TArray@W4EAISensorType@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825c5f38
template void TArray<EAISensorType>::Add(TArray<EAISensorType> const&);
// FUNCTION: SHH 0x105f2270 ?Erase@?$TArray@W4EAISensorType@@@@QAEXPAW4EAISensorType@@0@Z // FUNCTION: SHH360 0x825c4580
template void TArray<EAISensorType>::Erase(EAISensorType*, EAISensorType*);
// FUNCTION: SHH 0x105f2370 ?Expand@?$TArray@W4EAISensorType@@@@AAEXH@Z // FUNCTION: SHH360 0x825c5650
template void TArray<EAISensorType>::Expand(int);
// FUNCTION: SHH 0x105f2410 ?MoveToNewBuffer@?$TArray@W4EAISensorType@@@@AAEXXZ // FUNCTION: SHH360 0x825c4ed8
template void TArray<EAISensorType>::MoveToNewBuffer();
// FUNCTION: SHH 0x105f3900 ?SetAllocLength@?$TArray@W4EAISensorType@@@@QAEXH@Z // FUNCTION: SHH360 0x825c51c8
template void TArray<EAISensorType>::SetAllocLength(int);
// FUNCTION: SHH 0x105f3b20 ?Allocate@?$TArray@W4EAISensorType@@@@CAPAW4EAISensorType@@H@Z // FUNCTION: SHH360 0x825c34d0
template EAISensorType* TArray<EAISensorType>::Allocate(int);
// FUNCTION: SHH 0x105f3b70 ??$Add@PBW4EAISensorType@@@?$TArray@W4EAISensorType@@@@QAEXPBW4EAISensorType@@0@Z // FUNCTION: SHH360 0x825c5d50
template void TArray<EAISensorType>::Add<EAISensorType const*>(EAISensorType const*, EAISensorType const*);

// FUNCTION: SHH 0x105f2ba0 ??4?$TMap@IUTXMLCustomField@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c6280
template TMap<unsigned int, TXMLCustomField>& TMap<unsigned int, TXMLCustomField>::operator=(TMap<unsigned int, TXMLCustomField> const&);
// FUNCTION: SHH 0x105f3bb0 ??0?$TMap@IUTXMLCustomField@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825c6158
template TMap<unsigned int, TXMLCustomField>::TMap(TMap<unsigned int, TXMLCustomField> const&);

// FUNCTION: SHH 0x105f3f10 ??$UninitializedCopy@PAUTEventConfidenceEffect@@PAU1@@opt@@YAXPAUTEventConfidenceEffect@@00@Z // FUNCTION: SHH360 0x825c4688
template void opt::UninitializedCopy<TEventConfidenceEffect*, TEventConfidenceEffect*>(TEventConfidenceEffect*, TEventConfidenceEffect*, TEventConfidenceEffect*);
// FUNCTION: SHH 0x105f4380 ??$UninitializedCopy@PAUTXMLCustomField@@PAU1@@opt@@YAXPAUTXMLCustomField@@00@Z // FUNCTION: SHH360 0x825c4850
template void opt::UninitializedCopy<TXMLCustomField*, TXMLCustomField*>(TXMLCustomField*, TXMLCustomField*, TXMLCustomField*);
// FUNCTION: SHH 0x105f4600 ??$UninitializedCopy@PAUTMovementControllerEntry@@PAU1@@opt@@YAXPAUTMovementControllerEntry@@00@Z // FUNCTION: SHH360 0x825c7058
template void opt::UninitializedCopy<TMovementControllerEntry*, TMovementControllerEntry*>(TMovementControllerEntry*, TMovementControllerEntry*, TMovementControllerEntry*);
// FUNCTION: SHH 0x105f4750 ??$Move@PAUTXMLCustomField@@PAU1@@opt@@YAXPAUTXMLCustomField@@00@Z // FUNCTION: SHH360 0x825c4910
template void opt::Move<TXMLCustomField*, TXMLCustomField*>(TXMLCustomField*, TXMLCustomField*, TXMLCustomField*);
// FUNCTION: SHH 0x105f4820 ??$MoveOpt@PAUTEventConfidenceEffect@@PAU1@@detail@opt@@YAXPAUTEventConfidenceEffect@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825c4000
template void opt::detail::MoveOpt<TEventConfidenceEffect*, TEventConfidenceEffect*>(TEventConfidenceEffect*, TEventConfidenceEffect*, TEventConfidenceEffect*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x105f4910 ??$MoveOpt@PAUTMovementControllerEntry@@PAU1@@detail@opt@@YAXPAUTMovementControllerEntry@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825c6b50
template void opt::detail::MoveOpt<TMovementControllerEntry*, TMovementControllerEntry*>(TMovementControllerEntry*, TMovementControllerEntry*, TMovementControllerEntry*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x105f1610 ??1TEventConfidenceEffect@@QAE@XZ // FUNCTION: SHH360 0x825c2e50
// FUNCTION: SHH 0x105f2700 ??1TXMLCustomFieldContainer@@QAE@XZ // FUNCTION: SHH360 0x825c58a8
// FUNCTION: SHH 0x105f2a10 ??1TMovementControllerEntry@@QAE@XZ // FUNCTION: SHH360 0x825c5c20
// FUNCTION: SHH 0x105f3240 ??1TXMLCustomField@@QAE@XZ // FUNCTION: SHH360 0x825c2f90
// FUNCTION: SHH 0x105f3cc0 ??_GTXMLCustomField@@QAEPAXI@Z // FUNCTION: SHH360 0x825c3560

// Compiler-generated in this object (no PDB lines):
// FUNCTION: SHH 0x105f24e0 ??0TEventConfidenceEffect@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825c32d0
// FUNCTION: SHH 0x105f2590 ??4TEventConfidenceEffect@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c3348
// FUNCTION: SHH 0x105f25f0 ??0TMovementControllerEntry@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825c6770
// FUNCTION: SHH 0x105f2ae0 ??4TMovementControllerEntry@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c6800
// FUNCTION: SHH 0x105f32b0 ??0TXMLCustomField@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825c33a8
// FUNCTION: SHH 0x105f46c0 ??4TXMLCustomField@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x825c3640

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825c30c0 ?Length@?$TArray@UTXMLCustomField@@@@QBAHXZ
// FUNCTION: SHH360 0x825c3230 ??0?$IInstancePtr@UIAIHintRegion@@@@QAA@H@Z
// FUNCTION: SHH360 0x825c3240 ??4?$IInstancePtr@UIAIHintRegion@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825c3250 ?IsPtrType@?$type_utils@W4EAIStance@@@@SA_NXZ
// FUNCTION: SHH360 0x825c3258 ?IsInGlobalHeap@?$type_utils@W4EAIStance@@@@SA_NABW4EAIStance@@@Z
// FUNCTION: SHH360 0x825c3260 ?IsPtrType@?$type_utils@W4EAISensorType@@@@SA_NXZ
// FUNCTION: SHH360 0x825c3268 ?IsInGlobalHeap@?$type_utils@W4EAISensorType@@@@SA_NABW4EAISensorType@@@Z
// FUNCTION: SHH360 0x825c3270 ?Begin@?$TArray@UTEventConfidenceEffect@@@@QAAPAUTEventConfidenceEffect@@XZ
// FUNCTION: SHH360 0x825c3278 ?Begin@?$TArray@UTEventConfidenceEffect@@@@QBAPBUTEventConfidenceEffect@@XZ
// FUNCTION: SHH360 0x825c3280 ?Begin@?$TArray@UTXMLCustomField@@@@QAAPAUTXMLCustomField@@XZ
// FUNCTION: SHH360 0x825c3288 ?End@?$TArray@UTXMLCustomField@@@@QAAPAUTXMLCustomField@@XZ
// FUNCTION: SHH360 0x825c32a0 ?Begin@?$TArray@UTMovementControllerEntry@@@@QAAPAUTMovementControllerEntry@@XZ
// FUNCTION: SHH360 0x825c32a8 ?Begin@?$TArray@UTMovementControllerEntry@@@@QBAPBUTMovementControllerEntry@@XZ
// FUNCTION: SHH360 0x825c32b0 ?Begin@?$TArray@W4EAIStance@@@@QAAPAW4EAIStance@@XZ
// FUNCTION: SHH360 0x825c32b8 ?Begin@?$TArray@W4EAIStance@@@@QBAPBW4EAIStance@@XZ
// FUNCTION: SHH360 0x825c32c0 ?Begin@?$TArray@W4EAISensorType@@@@QAAPAW4EAISensorType@@XZ
// FUNCTION: SHH360 0x825c32c8 ?Begin@?$TArray@W4EAISensorType@@@@QBAPBW4EAISensorType@@XZ
// FUNCTION: SHH360 0x825c3430 ?IsPtrType@?$type_utils@UTEventConfidenceEffect@@@@SA_NXZ
// FUNCTION: SHH360 0x825c3438 ?IsInGlobalHeap@?$type_utils@UTEventConfidenceEffect@@@@SA_NABUTEventConfidenceEffect@@@Z
// FUNCTION: SHH360 0x825c3440 ?IsPtrType@?$type_utils@UTXMLCustomField@@@@SA_NXZ
// FUNCTION: SHH360 0x825c3448 ?IsInGlobalHeap@?$type_utils@UTXMLCustomField@@@@SA_NABUTXMLCustomField@@@Z
// FUNCTION: SHH360 0x825c3450 ?IsPtrType@?$type_utils@UTMovementControllerEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x825c3458 ?IsInGlobalHeap@?$type_utils@UTMovementControllerEntry@@@@SA_NABUTMovementControllerEntry@@@Z
// FUNCTION: SHH360 0x825c3460 ?Length@?$TArray@UTEventConfidenceEffect@@@@QBAHXZ
// FUNCTION: SHH360 0x825c3468 ?Begin@?$TArray@UTXMLCustomField@@@@QBAPBUTXMLCustomField@@XZ
// FUNCTION: SHH360 0x825c3470 ?End@?$TArray@UTXMLCustomField@@@@QBAPBUTXMLCustomField@@XZ
// FUNCTION: SHH360 0x825c3488 ?Length@?$TArray@UTMovementControllerEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x825c3490 ?Length@?$TArray@W4EAIStance@@@@QBAHXZ
// FUNCTION: SHH360 0x825c34c0 ??$DestroyOpt@PAW4EAIStance@@@detail@opt@@YAXPAW4EAIStance@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c34c8 ?Length@?$TArray@W4EAISensorType@@@@QBAHXZ
// FUNCTION: SHH360 0x825c34f8 ??$DestroyOpt@PAW4EAISensorType@@@detail@opt@@YAXPAW4EAISensorType@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3500 ??_GTEventConfidenceEffect@@QAAPAXI@Z
// FUNCTION: SHH360 0x825c36b8 ??$placement_new@W4EAIStance@@W41@@@YAPAW4EAIStance@@PAXABW40@@Z
// FUNCTION: SHH360 0x825c36d8 ??$placement_new@W4EAISensorType@@W41@@@YAPAW4EAISensorType@@PAXABW40@@Z
// FUNCTION: SHH360 0x825c36f8 ??$placement_new@UTEventConfidenceEffect@@U1@@@YAPAUTEventConfidenceEffect@@PAXABU0@@Z
// FUNCTION: SHH360 0x825c3710 ??$placement_new@UTXMLCustomField@@U1@@@YAPAUTXMLCustomField@@PAXABU0@@Z
// FUNCTION: SHH360 0x825c3ca0 ?End@?$TArray@UTEventConfidenceEffect@@@@QAAPAUTEventConfidenceEffect@@XZ
// FUNCTION: SHH360 0x825c3cb8 ?End@?$TArray@UTEventConfidenceEffect@@@@QBAPBUTEventConfidenceEffect@@XZ
// FUNCTION: SHH360 0x825c3cd0 ?End@?$TArray@UTMovementControllerEntry@@@@QAAPAUTMovementControllerEntry@@XZ
// FUNCTION: SHH360 0x825c3ce8 ?End@?$TArray@UTMovementControllerEntry@@@@QBAPBUTMovementControllerEntry@@XZ
// FUNCTION: SHH360 0x825c3d00 ?End@?$TArray@W4EAIStance@@@@QAAPAW4EAIStance@@XZ
// FUNCTION: SHH360 0x825c3d18 ?End@?$TArray@W4EAIStance@@@@QBAPBW4EAIStance@@XZ
// FUNCTION: SHH360 0x825c3d30 ??$Destroy@PAW4EAIStance@@@opt@@YAXPAW4EAIStance@@0@Z
// FUNCTION: SHH360 0x825c3d38 ?End@?$TArray@W4EAISensorType@@@@QAAPAW4EAISensorType@@XZ
// FUNCTION: SHH360 0x825c3d50 ?End@?$TArray@W4EAISensorType@@@@QBAPBW4EAISensorType@@XZ
// FUNCTION: SHH360 0x825c3d68 ??$Destroy@PAW4EAISensorType@@@opt@@YAXPAW4EAISensorType@@0@Z
// FUNCTION: SHH360 0x825c3d70 ??$DestroyOpt@PAUTEventConfidenceEffect@@@detail@opt@@YAXPAUTEventConfidenceEffect@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3dc8 ??$DestroyOpt@PAUTXMLCustomField@@@detail@opt@@YAXPAUTXMLCustomField@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3e28 ??$UninitializedCopyOpt@PAW4EAIStance@@PAW41@@detail@opt@@YAXPAW4EAIStance@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3e58 ??$UninitializedCopyOpt@PAW4EAISensorType@@PAW41@@detail@opt@@YAXPAW4EAISensorType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3e88 ??$UninitializedCopyOpt@PAUTEventConfidenceEffect@@PAU1@@detail@opt@@YAXPAUTEventConfidenceEffect@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3f10 ??$UninitializedCopyOpt@PAUTXMLCustomField@@PAU1@@detail@opt@@YAXPAUTXMLCustomField@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3fa0 ??$MoveOpt@PAW4EAIStance@@PAW41@@detail@opt@@YAXPAW4EAIStance@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c3fd0 ??$MoveOpt@PAW4EAISensorType@@PAW41@@detail@opt@@YAXPAW4EAISensorType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c40a0 ??$MoveOpt@PAUTXMLCustomField@@PAU1@@detail@opt@@YAXPAUTXMLCustomField@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c43d8 ??$Destroy@PAUTXMLCustomField@@@opt@@YAXPAUTXMLCustomField@@0@Z
// FUNCTION: SHH360 0x825c4628 ??$UninitializedCopy@PAW4EAIStance@@PAW41@@opt@@YAXPAW4EAIStance@@00@Z
// FUNCTION: SHH360 0x825c4658 ??$UninitializedCopy@PAW4EAISensorType@@PAW41@@opt@@YAXPAW4EAISensorType@@00@Z
// FUNCTION: SHH360 0x825c4880 ??$Move@PAW4EAIStance@@PAW41@@opt@@YAXPAW4EAIStance@@00@Z
// FUNCTION: SHH360 0x825c48b0 ??$Move@PAW4EAISensorType@@PAW41@@opt@@YAXPAW4EAISensorType@@00@Z
// FUNCTION: SHH360 0x825c48e0 ??$Move@PAUTEventConfidenceEffect@@PAU1@@opt@@YAXPAUTEventConfidenceEffect@@00@Z
// FUNCTION: SHH360 0x825c54f0 ??1?$TMap@IUTXMLCustomField@@@@QAA@XZ
// FUNCTION: SHH360 0x825c5528 ??0TEventConfidenceEffectList@@QAA@XZ
// FUNCTION: SHH360 0x825c56f8 ?Reserve@?$TArray@UTEventConfidenceEffect@@@@QAAXH@Z
// FUNCTION: SHH360 0x825c57b8 ?Reserve@?$TArray@UTXMLCustomField@@@@QAAXH@Z
// FUNCTION: SHH360 0x825c5878 ?Reserve@?$TArray@W4EAIStance@@@@QAAXH@Z
// FUNCTION: SHH360 0x825c5890 ?Reserve@?$TArray@W4EAISensorType@@@@QAAXH@Z
// FUNCTION: SHH360 0x825c5d90 ??_GTMovementControllerEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x825c60a0 ??$DestroyOpt@PAUTMovementControllerEntry@@@detail@opt@@YAXPAUTMovementControllerEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c6438 ??0TXMLCustomFieldContainer@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x825c64b8 ??4TXMLCustomFieldContainer@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825c6528 ??4TEventConfidenceEffectList@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x825c68c0 ??$placement_new@UTMovementControllerEntry@@U1@@@YAPAUTMovementControllerEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x825c68d8 ??0TMovementControllerEntryList@@QAA@XZ
// FUNCTION: SHH360 0x825c6b00 ??$UninitializedCopyOpt@PAUTMovementControllerEntry@@PAU1@@detail@opt@@YAXPAUTMovementControllerEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825c70a8 ??$Move@PAUTMovementControllerEntry@@PAU1@@opt@@YAXPAUTMovementControllerEntry@@00@Z
// FUNCTION: SHH360 0x825c7280 ?Reserve@?$TArray@UTMovementControllerEntry@@@@QAAXH@Z
// FUNCTION: SHH360 0x825c7548 ??4TMovementControllerEntryList@@QAAAAU0@ABU0@@Z
