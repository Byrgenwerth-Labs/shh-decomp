#include "SHV_TGSilentHillInterface.h"
// include: c:\slayer\PC\Slayer\StdOs
#ifdef _XBOX
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "GO.h"
#include "SHV_IType.h"

#include "SHV_IBound.h"
#include "SHV_ITriggerLookAt.h"
#include "SHV_IMasterCameraSilentHill.h"
#include "SHV_IDeathAnimCamManager.h"
#include "SHV_CamComAnim.h"
#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_IInvestigationPuzCtlrDigitLock.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "SHV_IInvestigationPuzCtlrObjPlace.h"
#include "SHV_IInvestigationPuzCtlrKeypad.h"
#include "SHV_IFlashlightControl.h"
#include "SHV_IPickupSilentHill.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_ControllerRemap.h"
#include "SHV_ITip.h"
#include "SHV_MapSystem.h"
#include "SHV_JournalSystem.h"
#include "SHV_ObjectiveSystem.h"
#include "SHV_AchievementSystem.h"
#include "SHV_IXboxPresence.h"
#include "SHV_DialogueTreeSystem.h"
#include "SHV_ISilentHillTextMessageBound.h"
#include "SHV_ISilentHillQuickInventoryBound.h"
#include "SHV_ISilentHillStreamTrigger.h"
#include "SHV_ISilentHillCheckpoint.h"
#include "SHV_IRadio.h"
#include "SHV_IPersistentData.h"
#include "SHV_IScreenFilterMgr.h"
#include "SHV_ITriggerAISound.h"
#include "SHV_IPointSpline.h"
#include "SHV_IVerminSystem.h"
#include "SHV_IWaterRippleTrigger.h"
#include "SHV_ILightFlickerController.h"
#include "SHV_IChangeClipPlane.h"
#include "IClothMesh.h"
#include "SHV_IBossBreakable.h"
#include "SHV_TBossGlass.h"
#include "SHV_IToggleAIEnabled.h"
#include "SHV_ITriggerDifficulty.h"
#include "SHV_ITriggerKillSwarmOnPlayer.h"
#include "SHV_ITriggerAIGoalEnabled.h"
#include "SHV_ITriggerCinematicLoad.h"

void TGSilentHillInterface::UnDeadstrip(bool bAlwaysTrue) // FUNCTION: SHH360 0x82afce78
{
	TGCoreInterface::UnDeadstrip(true);

	// The original macro leaves a separate scope and an i_ local per type. Its name is reconstructed.
#define UNDEADSTRIP(Class) if (!bAlwaysTrue) { Class i_##Class; }

	using namespace _UI;


	UNDEADSTRIP(ICharacterSilentHill)

	UNDEADSTRIP(IAlex)

	UNDEADSTRIP(IElle)
	UNDEADSTRIP(ISheriff)

	UNDEADSTRIP(IDoctor)
	UNDEADSTRIP(ICurtis)
	UNDEADSTRIP(IJoshua)
	UNDEADSTRIP(IAdam)
	UNDEADSTRIP(IMayor)
	UNDEADSTRIP(IJudge)
	UNDEADSTRIP(ILillian)

	UNDEADSTRIP(INightmareCharacter)
	UNDEADSTRIP(IFeral)
	UNDEADSTRIP(IAxeHead)
	UNDEADSTRIP(ILurker)
	UNDEADSTRIP(ISwarm)
	UNDEADSTRIP(ISmog)
	UNDEADSTRIP(INeedler)
	UNDEADSTRIP(INurse)
	UNDEADSTRIP(IOrder)
	UNDEADSTRIP(ISiam)

	UNDEADSTRIP(IPyramidHead)
	UNDEADSTRIP(ISepulcher)
	UNDEADSTRIP(IMeatsack)
	UNDEADSTRIP(IBloodBoss)
	UNDEADSTRIP(IAsphyxia)
	UNDEADSTRIP(IAmnion)

	UNDEADSTRIP(IBound)
	UNDEADSTRIP(ITriggerLookAt)
	UNDEADSTRIP(ICharHeadTracker)

	UNDEADSTRIP(ICameraControlManagerSilentHill)
	UNDEADSTRIP(IDeathCamAnimManager)
	UNDEADSTRIP(ITriggerCamComAnim)

	UNDEADSTRIP(IInvestigation)
	UNDEADSTRIP(IInvestigationFocusPoint)
	UNDEADSTRIP(IInvestigationPuzzleController)
	UNDEADSTRIP(IInvestigationPuzzle_DigitLock)
	UNDEADSTRIP(IInvestigationPuzzle_BlockSlider)
	UNDEADSTRIP(IInvestigationPuzzle_WireSwap)
	UNDEADSTRIP(IInvestigationPuzzle_ObjPlacement)
	UNDEADSTRIP(IInvestigationPuzzle_Keypad)
	UNDEADSTRIP(IInvestigationPuzzle_WireUnhide)

	UNDEADSTRIP(IFlashlightControl)


	UNDEADSTRIP(IPickupSilentHill)


	UNDEADSTRIP(ISilentHillUIManager)
	UNDEADSTRIP(ISilentHillShellManager)
	UNDEADSTRIP(ISilentHillLoadingScreenManager)
	UNDEADSTRIP(ISilentHillLoadSaveManager)
	UNDEADSTRIP(ISilentHillControllerRemapManager)
	UNDEADSTRIP(ITip)
	UNDEADSTRIP(IMapCorner)
	UNDEADSTRIP(ICurrentMap)
	UNDEADSTRIP(IMapPositionOffset)
	UNDEADSTRIP(IMapNotation)
	UNDEADSTRIP(ISilentHillMapEntryTrigger)
	UNDEADSTRIP(ISilentHillMapManager)
	UNDEADSTRIP(ISilentHillJournalManager)
	UNDEADSTRIP(ISilentHillJournalTrigger)
	UNDEADSTRIP(ISilentHillObjectiveManager)
	UNDEADSTRIP(ISilentHillObjectiveTrigger)
	UNDEADSTRIP(ISilentHillTriggerMapScreen)
	UNDEADSTRIP(ISilentHillTriggerJournalScreen)
	UNDEADSTRIP(ISilentHillAchievement)
	UNDEADSTRIP(ISilentHillRichPresence)
	UNDEADSTRIP(ISilentHillCostumeUnlockTrigger)
	UNDEADSTRIP(ISilentHillCreditsTrigger)
	UNDEADSTRIP(ISilentHillTriggerSavePrompt)
	UNDEADSTRIP(ISilentHillSubtitleTrigger)
	UNDEADSTRIP(IDialogueTree)
	UNDEADSTRIP(IDialogueTreePoint)
	UNDEADSTRIP(IDialogueTreeManager)
	UNDEADSTRIP(ISilentHillTextMessageBound)
	UNDEADSTRIP(ISHTextMessageBoundManager)
	UNDEADSTRIP(ISilentHillQuickInventoryBound)
	UNDEADSTRIP(ISilentHillStreamTrigger)

	UNDEADSTRIP(ISilentHillCheckpoint)
	UNDEADSTRIP(ISilentHillSavePoint)
	UNDEADSTRIP(ISilentHillGameOver)
	UNDEADSTRIP(ISilentHillRadio)
	UNDEADSTRIP(ISilentHillRadioControl)
	UNDEADSTRIP(ISilentHillPersistentData)


	UNDEADSTRIP(IScreenFilterMgr)

	UNDEADSTRIP(ITriggerAISound)





	UNDEADSTRIP(ISplineManager)

	UNDEADSTRIP(IVerminSystem)
	UNDEADSTRIP(IVerminManager)

	UNDEADSTRIP(IWaterRippleTrigger)
	UNDEADSTRIP(IWaterRipplePoint)

	UNDEADSTRIP(ILightFlickerController)
	UNDEADSTRIP(IChangeClipPlane)

	UNDEADSTRIP(IClothMesh)

	UNDEADSTRIP(IBossBreakable)
	UNDEADSTRIP(TBossGlass)
	UNDEADSTRIP(IToggleAIEnabled)
	UNDEADSTRIP(ITriggerDifficulty)
	UNDEADSTRIP(ITriggerKillSwarmOnPlayer)
	UNDEADSTRIP(ITriggerAIGoalEnabled)
	UNDEADSTRIP(ITriggerCinematicLoad)
}
#undef UNDEADSTRIP
#else
void TGSilentHillInterface::UnDeadstrip(bool bAlwaysTrue) // FUNCTION: SHH 0x10de7160
{
}
#endif
// FUNCTION: SHH360 0x82afa680 ??1IInvestigationPuzzle_ObjPlacement@@UAA@XZ
// FUNCTION: SHH360 0x82afa688 ??0ITriggerDifficulty@@QAA@XZ
// FUNCTION: SHH360 0x82afa6d0 ?GetRTTIName@ITriggerDifficulty@@SAPBDXZ
// FUNCTION: SHH360 0x82afa6f8 ??1ITriggerDifficulty@@UAA@XZ
// FUNCTION: SHH360 0x82afa700 ??0ITriggerKillSwarmOnPlayer@@QAA@XZ
// FUNCTION: SHH360 0x82afa740 ?GetRTTIName@ITriggerKillSwarmOnPlayer@@SAPBDXZ
// FUNCTION: SHH360 0x82afa768 ??1ITriggerKillSwarmOnPlayer@@UAA@XZ
// FUNCTION: SHH360 0x82afa770 ??1IFlashlightControl@@UAA@XZ
// FUNCTION: SHH360 0x82afa778 ??1ISilentHillLoadSaveManager@@UAA@XZ
// FUNCTION: SHH360 0x82afa780 ??1ISilentHillCostumeUnlockTrigger@@UAA@XZ
// FUNCTION: SHH360 0x82afa788 ??0ISilentHillGameOver@@QAA@XZ
// FUNCTION: SHH360 0x82afa7d0 ?GetRTTIName@ISilentHillGameOver@@SAPBDXZ
// FUNCTION: SHH360 0x82afa7e0 ?GetTypeName@ISilentHillGameOver@@UAAPBDXZ
// FUNCTION: SHH360 0x82afa7f0 ?IsEditorType@ISilentHillGameOver@@UBA_NXZ
// FUNCTION: SHH360 0x82afa7f8 ??1ISilentHillGameOver@@UAA@XZ
// FUNCTION: SHH360 0x82afa830 ??1IWaterRipplePoint@@UAA@XZ
// FUNCTION: SHH360 0x82afa838 ??1IChangeClipPlane@@UAA@XZ
// FUNCTION: SHH360 0x82afa840 ??_EISilentHillGameOver@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afa8a0 ??0?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAA@XZ
// FUNCTION: SHH360 0x82afa8f8 ??0?$IInstancePtr@UIInvestigation@@@@QAA@H@Z
// FUNCTION: SHH360 0x82afa900 ??1?$IInstancePtr@UIInvestigation@@@@QAA@XZ
// FUNCTION: SHH360 0x82afa908 ?Length@?$TArray@UTSilentHillControllerBinding@@@@QBAHXZ
// FUNCTION: SHH360 0x82afa910 ??0?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAA@XZ
// FUNCTION: SHH360 0x82afa968 ?OnHeapSwitch@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAAXXZ
// FUNCTION: SHH360 0x82afa988 ?Length@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QBAHXZ
// FUNCTION: SHH360 0x82afa990 ??0?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAA@XZ
// FUNCTION: SHH360 0x82afa9e8 ?OnHeapSwitch@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAAXXZ
// FUNCTION: SHH360 0x82afaa08 ?Length@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QBAHXZ
// FUNCTION: SHH360 0x82afaa10 ??0?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAA@XZ
// FUNCTION: SHH360 0x82afaa68 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAAXXZ
// FUNCTION: SHH360 0x82afaa88 ??1?$IInstancePtr@UIInvestigationPuzzle_WireSwap@@@@QAA@XZ
// FUNCTION: SHH360 0x82afaa90 ??1?$IInstancePtr@UIStreamedCinematicManager@@@@QAA@XZ
// FUNCTION: SHH360 0x82afaa98 ?Begin@?$TArray@UTSilentHillControllerBinding@@@@QAAPAUTSilentHillControllerBinding@@XZ
// FUNCTION: SHH360 0x82afaab8 ?Begin@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAAPAUTMeshMovementData@IInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82afaac0 ?End@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAAPAUTMeshMovementData@IInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82afaae0 ?Begin@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAAPAUTMeshFadeData@IInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82afaae8 ?End@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@QAAPAUTMeshFadeData@IInvestigationPuzzleController@@XZ
// FUNCTION: SHH360 0x82afab00 ?Begin@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAAPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@XZ
// FUNCTION: SHH360 0x82afab08 ?Begin@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAAPAUTMesh@TVermin@IVerminManager@@XZ
// FUNCTION: SHH360 0x82afab10 ?Begin@?$TArray@UTState@TVermin@IVerminManager@@@@QAAPAUTState@TVermin@IVerminManager@@XZ
// FUNCTION: SHH360 0x82afab18 ?Begin@?$TArray@UTVermin@IVerminManager@@@@QAAPAUTVermin@IVerminManager@@XZ
// FUNCTION: SHH360 0x82afab20 ??$DestroyOpt@PAUTSilentHillControllerBinding@@@detail@opt@@YAXPAUTSilentHillControllerBinding@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82afab28 ??$DestroyOpt@PAUTMeshMovementData@IInvestigationPuzzleController@@@detail@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82afab30 ??$DestroyOpt@PAUTMeshFadeData@IInvestigationPuzzleController@@@detail@opt@@YAXPAUTMeshFadeData@IInvestigationPuzzleController@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82afab38 ?Length@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QBAHXZ
// FUNCTION: SHH360 0x82afab40 ?Length@?$TArray@UTMesh@TVermin@IVerminManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82afab48 ?Length@?$TArray@UTState@TVermin@IVerminManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82afab50 ?Length@?$TArray@UTVermin@IVerminManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82afab58 ??1TMesh@TVermin@IVerminManager@@QAA@XZ
// FUNCTION: SHH360 0x82afab98 ??1?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAA@XZ
// FUNCTION: SHH360 0x82afaba0 ?GetRTTI@ISilentHillGameOver@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afabd8 ?GetTypeInfo@ISilentHillGameOver@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afac10 ?IsTypeOf@ISilentHillGameOver@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x82afaca0 ?GetParentTypeInfo@ISilentHillGameOver@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afacd8 ?GetRTTI@ITriggerDifficulty@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afae10 ??_GITriggerDifficulty@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afae60 ?GetRTTI@ITriggerKillSwarmOnPlayer@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afaf98 ??_EITriggerKillSwarmOnPlayer@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afafe8 ??1ITriggerLookAt@@UAA@XZ
// FUNCTION: SHH360 0x82afaff0 ??1ICharHeadTracker@@UAA@XZ
// FUNCTION: SHH360 0x82afaff8 ??1IInvestigationPuzzle_WireUnhide@@UAA@XZ
// FUNCTION: SHH360 0x82afb000 ??1ISilentHillCreditsTrigger@@UAA@XZ
// FUNCTION: SHH360 0x82afb008 ??1ISilentHillTriggerSavePrompt@@UAA@XZ
// FUNCTION: SHH360 0x82afb010 ??1ITriggerAISound@@UAA@XZ
// FUNCTION: SHH360 0x82afb018 ??1ITriggerCinematicLoad@@UAA@XZ
// FUNCTION: SHH360 0x82afb020 ??$Destroy@PAUTSilentHillControllerBinding@@@opt@@YAXPAUTSilentHillControllerBinding@@0@Z
// FUNCTION: SHH360 0x82afb028 ??$Destroy@PAUTMeshMovementData@IInvestigationPuzzleController@@@opt@@YAXPAUTMeshMovementData@IInvestigationPuzzleController@@0@Z
// FUNCTION: SHH360 0x82afb030 ??$Destroy@PAUTMeshFadeData@IInvestigationPuzzleController@@@opt@@YAXPAUTMeshFadeData@IInvestigationPuzzleController@@0@Z
// FUNCTION: SHH360 0x82afb038 ?End@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAAPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@XZ
// FUNCTION: SHH360 0x82afb050 ?End@?$TArray@UTMesh@TVermin@IVerminManager@@@@QAAPAUTMesh@TVermin@IVerminManager@@XZ
// FUNCTION: SHH360 0x82afb068 ?End@?$TArray@UTState@TVermin@IVerminManager@@@@QAAPAUTState@TVermin@IVerminManager@@XZ
// FUNCTION: SHH360 0x82afb080 ?End@?$TArray@UTVermin@IVerminManager@@@@QAAPAUTVermin@IVerminManager@@XZ
// FUNCTION: SHH360 0x82afb098 ??_G?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82afb0d8 ??_GTMesh@TVermin@IVerminManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82afb140 ??1?$TArray@UTSilentHillControllerBinding@@@@UAA@XZ
// FUNCTION: SHH360 0x82afb1b8 ?OnHeapSwitch@?$TArray@UTSilentHillControllerBinding@@@@UAAXXZ
// FUNCTION: SHH360 0x82afb1d8 ?OnHeapReset@?$TArray@UTSilentHillControllerBinding@@@@UAAXXZ
// FUNCTION: SHH360 0x82afb240 ??1?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAA@XZ
// FUNCTION: SHH360 0x82afb2b8 ?Clear@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@QAAXXZ
// FUNCTION: SHH360 0x82afb300 ?OnHeapReset@?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAAXXZ
// FUNCTION: SHH360 0x82afb368 ??1?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAA@XZ
// FUNCTION: SHH360 0x82afb3e0 ?OnHeapReset@?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAAXXZ
// FUNCTION: SHH360 0x82afb448 ??_E?$TArray@UTSilentHillControllerBinding@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afb498 ??_G?$TArray@UTMeshMovementData@IInvestigationPuzzleController@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afb4e8 ??_E?$TArray@UTMeshFadeData@IInvestigationPuzzleController@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afb538 ??$DestroyOpt@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@detail@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82afb540 ??$DestroyOpt@PAUTMesh@TVermin@IVerminManager@@@detail@opt@@YAXPAUTMesh@TVermin@IVerminManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82afb5a0 ??1ISilentHillControllerRemapManager@@UAA@XZ
// FUNCTION: SHH360 0x82afb5d8 ??$Destroy@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@0@Z
// FUNCTION: SHH360 0x82afb5e0 ??$Destroy@PAUTMesh@TVermin@IVerminManager@@@opt@@YAXPAUTMesh@TVermin@IVerminManager@@0@Z
// FUNCTION: SHH360 0x82afb610 ??1TState@TVermin@IVerminManager@@QAA@XZ
// FUNCTION: SHH360 0x82afb848 ?GetRTTIName@IInvestigationPuzzleController@@SAPBDXZ
// FUNCTION: SHH360 0x82afb8c0 ??_GIInvestigationPuzzleController@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afb910 ?GetRTTI@IInvestigationPuzzleController@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afba48 ??0IInvestigationPuzzle_ObjPlacement@@QAA@XZ
// FUNCTION: SHH360 0x82afba88 ?GetRTTIName@IInvestigationPuzzle_ObjPlacement@@SAPBDXZ
// FUNCTION: SHH360 0x82afbac8 ?GetRTTI@IInvestigationPuzzle_ObjPlacement@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afbc00 ??_GIInvestigationPuzzle_ObjPlacement@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afbc50 ??1ISilentHillStreamTrigger@@UAA@XZ
// FUNCTION: SHH360 0x82afbcb0 ??1ISilentHillPersistentData@@UAA@XZ
// FUNCTION: SHH360 0x82afbce8 ??1IToggleAIEnabled@@UAA@XZ
// FUNCTION: SHH360 0x82afbd20 ??1IInvestigationFocusState_Move@@QAA@XZ
// FUNCTION: SHH360 0x82afbd90 ??1IInvestigationFocusState_Take@@QAA@XZ
// FUNCTION: SHH360 0x82afbe00 ??1IInvestigationFocusState_Place@@QAA@XZ
// FUNCTION: SHH360 0x82afbea0 ??1IInvestigationFocusState_Examine@@QAA@XZ
// FUNCTION: SHH360 0x82afbf00 ??1TInvestigationFocusState_PuzzleKeyPad@@QAA@XZ
// FUNCTION: SHH360 0x82afbf60 ??1TInvestigationFocusState_PuzzleBlockSlider@@QAA@XZ
// FUNCTION: SHH360 0x82afbfc0 ??1TInvestigationFocusState_PuzzleDigitLock@@QAA@XZ
// FUNCTION: SHH360 0x82afc030 ??1TInvestigationFocusState_PuzzleWirePlacement@@QAA@XZ
// FUNCTION: SHH360 0x82afc090 ??1?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAA@XZ
// FUNCTION: SHH360 0x82afc108 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAAXXZ
// FUNCTION: SHH360 0x82afc170 ??1?$TArray@UTMesh@TVermin@IVerminManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82afc210 ?OnHeapSwitch@?$TArray@UTMesh@TVermin@IVerminManager@@@@UAAXXZ
// FUNCTION: SHH360 0x82afc230 ?OnHeapReset@?$TArray@UTMesh@TVermin@IVerminManager@@@@UAAXXZ
// FUNCTION: SHH360 0x82afc2c0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afc310 ??_E?$TArray@UTMesh@TVermin@IVerminManager@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afc360 ??_GTState@TVermin@IVerminManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82afc478 ?GetRTTIName@IInvestigationPuzzle_DigitLock@@SAPBDXZ
// FUNCTION: SHH360 0x82afc4a0 ?GetRTTI@IInvestigationPuzzle_DigitLock@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82afc5d8 ??1IInvestigationPuzzle_DigitLock@@UAA@XZ
// FUNCTION: SHH360 0x82afc618 ??1IInvestigationFocusPoint@@UAA@XZ
// FUNCTION: SHH360 0x82afc7a8 ??1ISilentHillSubtitleTrigger@@UAA@XZ
// FUNCTION: SHH360 0x82afc7e8 ??1ISilentHillCheckpoint@@UAA@XZ
// FUNCTION: SHH360 0x82afc828 ??1ISilentHillSavePoint@@UAA@XZ
// FUNCTION: SHH360 0x82afc868 ??$DestroyOpt@PAUTState@TVermin@IVerminManager@@@detail@opt@@YAXPAUTState@TVermin@IVerminManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82afc8d0 ??_EIInvestigationPuzzle_DigitLock@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afc938 ??$Destroy@PAUTState@TVermin@IVerminManager@@@opt@@YAXPAUTState@TVermin@IVerminManager@@0@Z
// FUNCTION: SHH360 0x82afc968 ??1?$TArray@UTState@TVermin@IVerminManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82afca08 ?OnHeapSwitch@?$TArray@UTState@TVermin@IVerminManager@@@@UAAXXZ
// FUNCTION: SHH360 0x82afca28 ?OnHeapReset@?$TArray@UTState@TVermin@IVerminManager@@@@UAAXXZ
// FUNCTION: SHH360 0x82afcab8 ??_G?$TArray@UTState@TVermin@IVerminManager@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afcb08 ??1TVermin@IVerminManager@@QAA@XZ
// FUNCTION: SHH360 0x82afcb68 ??_GTVermin@IVerminManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82afcbf0 ??$DestroyOpt@PAUTVermin@IVerminManager@@@detail@opt@@YAXPAUTVermin@IVerminManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82afcc70 ??$Destroy@PAUTVermin@IVerminManager@@@opt@@YAXPAUTVermin@IVerminManager@@0@Z
// FUNCTION: SHH360 0x82afcca0 ??1?$TArray@UTVermin@IVerminManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82afcd40 ?OnHeapSwitch@?$TArray@UTVermin@IVerminManager@@@@UAAXXZ
// FUNCTION: SHH360 0x82afcd60 ?OnHeapReset@?$TArray@UTVermin@IVerminManager@@@@UAAXXZ
// FUNCTION: SHH360 0x82afcdf0 ??_E?$TArray@UTVermin@IVerminManager@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x82afce40 ??1IVerminManager@@UAA@XZ

// FUNCTION: SHH360 0x82afaaa0 ?End@?$TArray@UTSilentHillControllerBinding@@@@QAAPAUTSilentHillControllerBinding@@XZ
