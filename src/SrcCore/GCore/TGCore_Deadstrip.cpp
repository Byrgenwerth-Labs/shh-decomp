#include "TGCoreInterface.h"
#ifdef _XBOX
#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "GObjects/GO.h"
#include "GObjects/IObject.h"
#include "GObjects/IInstance.h"
#include "GObjects/ILevelProperties.h"
#include "GObjects/ICharacterCapsules.h"
#include "GObjects/IEntity.h"
#include "GObjects/ICameraAnim.h"
#include "GObjects/ICameraControl.h"
#include "GObjects/IDynamicMesh.h"
#include "GObjects/ICharacter.h"
#include "GObjects/ICharacterGoto.h"
#include "GObjects/IDynamicLight.h"
#include "GObjects/ICustomText.h"
#include "ICinematicLoader.h"
#include "GObjects/ICinematicsManager.h"
#include "GObjects/ICinematicsPlayer.h"
#include "GObjects/ICutscene.h"
#include "GObjects/IDialogCondition.h"
#include "GObjects/IEnabler.h"
#include "GObjects/ILetterBox.h"
#include "GObjects/IMapTrigger.h"
#include "GObjects/IMesh.h"
#include "GObjects/IAnimatedMesh.h"
#include "GObjects/IMovingProp.h"
#include "GObjects/IPickup.h"
#include "GObjects/IStatic.h"
#include "GObjects/IPain.h"
#include "GObjects/IObjectDeleter.h"
#include "GObjects/IFXGroup.h"
#include "GObjects/ILightEffectsManagerEntity.h"
#include "GObjects/IFXHandleManager.h"
#include "GObjects/IParticleSynthEffect.h"
#include "GObjects/IGroupEntity.h"
#include "GObjects/IPoint.h"
#include "GObjects/IRumbleRecorder.h"
#include "GObjects/IScreenShake.h"
#include "GObjects/IStreamBucket.h"
#include "GObjects/IStreamGroup.h"
#include "GObjects/IAudio.h"
#include "GObjects/IAudioFermata.h"
#include "IAudioBound.h"
#include "IAudioSetVolume.h"
#include "IAudioSpace.h"
#include "GObjects/IStreamedCinematicManager.h"
#include "GObjects/IDirector.h"
#include "GObjects/ITrigger.h"
#include "GObjects/ITriggerActivate.h"
#include "GObjects/ITriggerInteract.h"
#include "IMovieTrigger.h"
#include "GObjects/ITriggerRumble.h"
#include "GObjects/ITriggerSequence.h"
#include "ITriggerExecuteScript.h"
#include "GObjects/CommandManager.h"
#include "GObjects/ISequencer.h"
#include "GObjects/ITeleport.h"
#include "GObjects/IInfoBound.h"
#include "GObjects/IStripFX.h"
#include "GObjects/IMessenger.h"
#include "GObjects/XMLSpecialFXManager.h"
#include "GObjects/IXMLSpecialFXManager.h"
#include "GObjects/ICharacterProfile.h"
#include "GObjects/IBreakable.h"
#include "GObjects/IExplosion.h"
#include "GObjects/ICharacterManager.h"
#include "GObjects/GameDecalManager.h"
#include "GObjects/ICollisionPrimitive.h"
#include "GObjects/ILensFlare.h"
#include "GObjects/ILensGlow.h"
#include "GObjects/ILightProjector.h"
#include "GObjects/IMaterialBlendControl.h"
#include "GObjects/IUVScrollControl.h"
#include "GObjects/IMorphObject.h"
#include "GObjects/ILightControl.h"
#include "GObjects/ISectorInfo.h"
#include "GObjects/IGroundFogControl.h"
#include "GObjects/RigidBodyDynamics.h"
#include "IAIHint.h"
#include "IInterestPoint.h"
#include "ICoverHint.h"
#include "IAIHintRegion.h"
#include "IContainmentRegion.h"
#include "IAmbushHint.h"
#include "IFleeToRegion.h"
#include "IPatrolNode.h"
#include "IPatrolPath.h"
#include "IPartnerCheckpoint.h"
#include "IPartnerManager.h"
#include "GObjects/ITriggerForceTarget.h"
#include "ITriggerMonitorHealth.h"
#include "ISearchHint.h"
#include "INavMeshSwitch.h"
#include "IAttackOpportunity.h"
#include "GObjects/IEventDialogue.h"
#include "VariableOperations.h"
#include "GObjects/IVariableQuery.h"
#include "GObjects/IInventoryQuery.h"
#include "GObjects/IHealthQuery.h"
#include "GObjects/IWeapon.h"
#include "GObjects/IWeaponGlowControl.h"
#include "GObjects/IProjectileManager.h"
#include "GObjects/TWeaponProjectile.h"
#include "GObjects/IInteractiveMesh.h"
#include "GObjects/IWoundManager.h"
#include "GObjects/IPortalTrigger.h"
#include "IUIManager.h"
#include "GObjects/IShellCasingManager.h"
#include "GObjects/ICollisionSoundManager.h"
#include "GObjects/ITextureSwap.h"
#endif





#ifdef _XBOX
void TGCoreInterface::UnDeadstrip(bool bAlwaysTrue) // STUB: SHH360 0x823eff80 // IDynamicMesh attachment array starts four bytes later than on Xbox.
{
	if (!bAlwaysTrue) { IObject i_IObject; }
	if (!bAlwaysTrue) { IInstance i_IInstance; }
	if (!bAlwaysTrue) { ILevelProperties i_ILevelProperties; }
	if (!bAlwaysTrue) { ICharacterCapsules i_ICharacterCapsules; }
	if (!bAlwaysTrue) { IEntity i_IEntity; }


	if (!bAlwaysTrue) { IAnimCamManager i_IAnimCamManager; }

	if (!bAlwaysTrue) { ICameraControl i_ICameraControl; }
	if (!bAlwaysTrue) { ICameraControlHelper i_ICameraControlHelper; }
	if (!bAlwaysTrue) { ICameraControlManager i_ICameraControlManager; }
	if (!bAlwaysTrue) { ICameraControlTriggerBound i_ICameraControlTriggerBound; }

	if (!bAlwaysTrue) { IDynamicMesh i_IDynamicMesh; }

	if (!bAlwaysTrue) { ICharacter i_ICharacter; }
	if (!bAlwaysTrue) { ICharacterGoto i_ICharacterGoto; }
	if (!bAlwaysTrue) { IDynamicLight i_IDynamicLight; }
	if (!bAlwaysTrue) { IProjectorLight i_IProjectorLight; }
	if (!bAlwaysTrue) { IOmniLight i_IOmniLight; }





	if (!bAlwaysTrue) { ICustomTextManager i_ICustomTextManager; }

	if (!bAlwaysTrue) { ICinematicLoader i_ICinematicLoader; }
	if (!bAlwaysTrue) { ICinematicsManager i_ICinematicsManager; }
	if (!bAlwaysTrue) { ICinematicsPlayer i_ICinematicsPlayer; }


	if (!bAlwaysTrue) { ICutscene i_ICutscene; }

	if (!bAlwaysTrue) { IDialogCondition i_IDialogCondition; }
	if (!bAlwaysTrue) { IEnabler i_IEnabler; }
	if (!bAlwaysTrue) { ILetterBox i_ILetterBox; }



	if (!bAlwaysTrue) { IMapTrigger i_IMapTrigger; }

	if (!bAlwaysTrue) { IMeshVariationManager i_IMeshVariationManager; }
	if (!bAlwaysTrue) { IMesh i_IMesh; }
	if (!bAlwaysTrue) { IAnimatedMesh i_IAnimatedMesh; }

	if (!bAlwaysTrue) { IMovingProp i_IMovingProp; }
	if (!bAlwaysTrue) { IPickup i_IPickup; }
	if (!bAlwaysTrue) { IStatic i_IStatic; }
	if (!bAlwaysTrue) { IPain i_IPain; }
	if (!bAlwaysTrue) { IObjectDeleter i_IObjectDeleter; }
	if (!bAlwaysTrue) { IFXGroup i_IFXGroup; }
	if (!bAlwaysTrue) { ILightEffectsManager i_ILightEffectsManager; }
	if (!bAlwaysTrue) { ILightEffect i_ILightEffect; }
	if (!bAlwaysTrue) { IFXHandleManager i_IFXHandleManager; }
	if (!bAlwaysTrue) { IParticleSynthEffect i_IParticleSynthEffect; }
	if (!bAlwaysTrue) { IGroupEntity i_IGroupEntity; }






	if (!bAlwaysTrue) { IPoint i_IPoint; }
	if (!bAlwaysTrue) { IPointSpawnPlayer i_IPointSpawnPlayer; }


	if (!bAlwaysTrue) { IPointWarp i_IPointWarp; }


	if (!bAlwaysTrue) { IRumbleRecorder i_IRumbleRecorder; }
	if (!bAlwaysTrue) { IScreenShake i_IScreenShake; }
	if (!bAlwaysTrue) { IStreamBucket i_IStreamBucket; }
	if (!bAlwaysTrue) { IStreamGroup i_IStreamGroup; }
	if (!bAlwaysTrue) { IAudio i_IAudio; }
	if (!bAlwaysTrue) { IAudioFermata i_IAudioFermata; }
	if (!bAlwaysTrue) { IAudioBound i_IAudioBound; }
	if (!bAlwaysTrue) { IAudioSetVolume i_IAudioSetVolume; }
	if (!bAlwaysTrue) { IAudioSpace i_IAudioSpace; }
	if (!bAlwaysTrue) { IStreamedCinematicManager i_IStreamedCinematicManager; }
	if (!bAlwaysTrue) { IDirector i_IDirector; }
	if (!bAlwaysTrue) { ITrigger i_ITrigger; }
	if (!bAlwaysTrue) { IFilterCounter i_IFilterCounter; }
	if (!bAlwaysTrue) { ITriggerAnimChanger i_ITriggerAnimChanger; }
	if (!bAlwaysTrue) { ITriggerBound i_ITriggerBound; }
	if (!bAlwaysTrue) { IInventoryTrigger i_IInventoryTrigger; }
	if (!bAlwaysTrue) { ITriggerActivate i_ITriggerActivate; }
	if (!bAlwaysTrue) { ITriggerInteract i_ITriggerInteract; }
	if (!bAlwaysTrue) { IMovieTrigger i_IMovieTrigger; }
	if (!bAlwaysTrue) { ITriggerMessage i_ITriggerMessage; }

	if (!bAlwaysTrue) { ITriggerMulti i_ITriggerMulti; }
	if (!bAlwaysTrue) { ITriggerCinematics i_ITriggerCinematics; }
	if (!bAlwaysTrue) { ITriggerRumble i_ITriggerRumble; }
	if (!bAlwaysTrue) { ITriggerSequence i_ITriggerSequence; }
	if (!bAlwaysTrue) { ITriggerExecuteScript i_ITriggerExecuteScript; }

	if (!bAlwaysTrue) { TCommandManager i_TCommandManager; }
	if (!bAlwaysTrue) { IToggleCharacterInputDisable i_IToggleCharacterInputDisable; }
	if (!bAlwaysTrue) { ISequencer_x i_ISequencer_x; }
	if (!bAlwaysTrue) { ITeleportTarget i_ITeleportTarget; }
	if (!bAlwaysTrue) { IInfoBound i_IInfoBound; }
	if (!bAlwaysTrue) { IStripFX i_IStripFX; }







	if (!bAlwaysTrue) { IMessenger i_IMessenger; }

	if (!bAlwaysTrue) { TXMLSpecialFXManager i_TXMLSpecialFXManager; }
	if (!bAlwaysTrue) { IXMLSpecialFXTrigger i_IXMLSpecialFXTrigger; }

	if (!bAlwaysTrue) { IActiveCharacterProfileManager i_IActiveCharacterProfileManager; }

	if (!bAlwaysTrue) { IBreakable i_IBreakable; }
	if (!bAlwaysTrue) { IExplosion i_IExplosion; }

	if (!bAlwaysTrue) { ICharacterManager i_ICharacterManager; }
	if (!bAlwaysTrue) { ICharacterSpawnLocation i_ICharacterSpawnLocation; }
	if (!bAlwaysTrue) { IGameDecalManager i_IGameDecalManager; }
	if (!bAlwaysTrue) { ICollisionPrimitive i_ICollisionPrimitive; }

	if (!bAlwaysTrue) { ILensFlare i_ILensFlare; }


	if (!bAlwaysTrue) { ILensGlow i_ILensGlow; }



	if (!bAlwaysTrue) { ILightProjector i_ILightProjector; }

	if (!bAlwaysTrue) { IMaterialBlendControl i_IMaterialBlendControl; }
	if (!bAlwaysTrue) { IUVScrollControl i_IUVScrollControl; }
	if (!bAlwaysTrue) { IMorphObject i_IMorphObject; }
	if (!bAlwaysTrue) { ILightControl i_ILightControl; }
	if (!bAlwaysTrue) { ISectorInfo i_ISectorInfo; }
	if (!bAlwaysTrue) { ISectorControl i_ISectorControl; }
	if (!bAlwaysTrue) { IGroundFogControl i_IGroundFogControl; }


	if (!bAlwaysTrue) { IRigidBodyRadialImpulse i_IRigidBodyRadialImpulse; }
	if (!bAlwaysTrue) { IRigidBodyLineImpulse i_IRigidBodyLineImpulse; }
	if (!bAlwaysTrue) { IRigidBodyObjectImpulse i_IRigidBodyObjectImpulse; }
	if (!bAlwaysTrue) { IPhysicsEnabler i_IPhysicsEnabler; }



	if (!bAlwaysTrue) { IAIHint i_IAIHint; }
	if (!bAlwaysTrue) { IInterestPoint i_IInterestPoint; }
	if (!bAlwaysTrue) { ICoverHint i_ICoverHint; }
	if (!bAlwaysTrue) { IAIHintRegion i_IAIHintRegion; }
	if (!bAlwaysTrue) { IContainmentRegion i_IContainmentRegion; }
	if (!bAlwaysTrue) { IAmbushHint i_IAmbushHint; }
	if (!bAlwaysTrue) { IAmbushBound i_IAmbushBound; }
	if (!bAlwaysTrue) { IFleeToRegion i_IFleeToRegion; }
	if (!bAlwaysTrue) { IPatrolNode i_IPatrolNode; }
	if (!bAlwaysTrue) { IPatrolPath i_IPatrolPath; }
	if (!bAlwaysTrue) { IPartnerCheckpoint i_IPartnerCheckpoint; }
	if (!bAlwaysTrue) { IPartnerManager i_IPartnerManager; }
	if (!bAlwaysTrue) { ITriggerForceTarget i_ITriggerForceTarget; }
	if (!bAlwaysTrue) { ITriggerMonitorHealth i_ITriggerMonitorHealth; }
	if (!bAlwaysTrue) { ISearchHint i_ISearchHint; }
	if (!bAlwaysTrue) { INavMeshSwitch i_INavMeshSwitch; }
	if (!bAlwaysTrue) { IAttackOpportunity i_IAttackOpportunity; }

	if (!bAlwaysTrue) { IEventDialogue i_IEventDialogue; }

	if (!bAlwaysTrue) { IVariableTest i_IVariableTest; }
	if (!bAlwaysTrue) { IVariableUpdate i_IVariableUpdate; }
	if (!bAlwaysTrue) { IVariableQuery i_IVariableQuery; }




	if (!bAlwaysTrue) { IInventoryQuery i_IInventoryQuery; }
	if (!bAlwaysTrue) { IHealthQuery i_IHealthQuery; }
	if (!bAlwaysTrue) { IHealthChange i_IHealthChange; }
	if (!bAlwaysTrue) { IToggleCharacterInvincible i_IToggleCharacterInvincible; }


	if (!bAlwaysTrue) { IWeapon i_IWeapon; }
	if (!bAlwaysTrue) { IWeaponGlowControl i_IWeaponGlowControl; }
	if (!bAlwaysTrue) { TProjectileManager i_TProjectileManager; }
	if (!bAlwaysTrue) { IBulletTracerStripFX i_IBulletTracerStripFX; }


	if (!bAlwaysTrue) { IInteractiveMesh i_IInteractiveMesh; }
	if (!bAlwaysTrue) { IInteractiveMeshTrigger i_IInteractiveMeshTrigger; }

	if (!bAlwaysTrue) { IWoundManager i_IWoundManager; }
	if (!bAlwaysTrue) { ICharacterVariationManager i_ICharacterVariationManager; }
	if (!bAlwaysTrue) { IModifyCharacter i_IModifyCharacter; }

	if (!bAlwaysTrue) { IPortalTrigger i_IPortalTrigger; }



	if (!bAlwaysTrue) { _UI::IUIManager i_IUIManager; }
	if (!bAlwaysTrue) { _UI::ILoadingScreenManager i_ILoadingScreenManager; }

	if (!bAlwaysTrue) { IShellCasingManager i_IShellCasingManager; }
	if (!bAlwaysTrue) { ICollisionSoundManager i_ICollisionSoundManager; }

	if (!bAlwaysTrue) { ITextureSwap i_ITextureSwap; }


	if (!bAlwaysTrue) { ITriggerVisible i_ITriggerVisible; }
	if (!bAlwaysTrue) { IRagdollAttachment i_IRagdollAttachment; }
}
#else
void TGCoreInterface::UnDeadstrip(bool bAlwaysTrue) // FUNCTION: SHH 0x10325120
{
}
#endif

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x823ecc60 ??0ITriggerMulti@@QAA@XZ
// FUNCTION: SHH360 0x823ecca0 ?GetRTTIName@ITrigger@@SAPBDXZ
// FUNCTION: SHH360 0x823eccc8 ?WaitTriggerDelayEnded@ITrigger@@UAAXXZ
// FUNCTION: SHH360 0x823eccd0 ?GetRTTIName@ITriggerMulti@@SAPBDXZ
// FUNCTION: SHH360 0x823ecce0 ?GetTypeName@ITriggerMulti@@UAAPBDXZ
// FUNCTION: SHH360 0x823eccf0 ?IsEditorType@ITriggerMulti@@UBA_NXZ
// FUNCTION: SHH360 0x823eccf8 ??1ITriggerMulti@@UAA@XZ
// FUNCTION: SHH360 0x823ecd08 ??_EITriggerMulti@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ecd68 ??1IAudioBound@@UAA@XZ
// FUNCTION: SHH360 0x823ecd78 ?GetRTTIName@IAudioBound@@SAPBDXZ
// FUNCTION: SHH360 0x823ecd88 ?GetTypeName@IAudioBound@@UAAPBDXZ
// FUNCTION: SHH360 0x823ecd98 ?IsEditorType@IAudioBound@@UBA_NXZ
// FUNCTION: SHH360 0x823ecda0 ??_GIAudioBound@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ece00 ??1IDialogCondition@@UAA@XZ
// FUNCTION: SHH360 0x823ece38 ??1ILetterBox@@UAA@XZ
// FUNCTION: SHH360 0x823ece40 ??1ILightEffect@@UAA@XZ
// FUNCTION: SHH360 0x823ece48 ??1IAudioSpace@@UAA@XZ
// FUNCTION: SHH360 0x823ece80 ??1IInventoryTrigger@@UAA@XZ
// FUNCTION: SHH360 0x823ece88 ??1ITriggerMessage@@UAA@XZ
// FUNCTION: SHH360 0x823ecec0 ??1IInfoBound@@UAA@XZ
// FUNCTION: SHH360 0x823ecec8 ??0IXMLSpecialFXTrigger@@QAA@XZ
// FUNCTION: SHH360 0x823ecf18 ?GetRTTIName@IXMLSpecialFXTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x823ecf40 ??1IXMLSpecialFXTrigger@@UAA@XZ
// FUNCTION: SHH360 0x823ecf80 ??1IPartnerCheckpoint@@UAA@XZ
// FUNCTION: SHH360 0x823ecf88 ??1IBulletTracerStripFX@@UAA@XZ
// FUNCTION: SHH360 0x823ecf90 ??_GIXMLSpecialFXTrigger@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ecff0 ??1?$TControllerInterface@IUTSequenceControllerItem@@@@QAA@XZ
// FUNCTION: SHH360 0x823ecff8 ??0?$TResource@UTFXStripTracerTemplate@@@@QAA@PAUTResource_Base@@@Z
// FUNCTION: SHH360 0x823ed000 ??1?$IInstancePtr@UIInteractiveMesh@@@@QAA@XZ
// FUNCTION: SHH360 0x823ed008 ?Begin@?$TArray@UTNMFaceLocater@@@@QAAPAUTNMFaceLocater@@XZ
// FUNCTION: SHH360 0x823ed010 ?Begin@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAAPAUTCharacterModification@IModifyCharacter@@XZ
// FUNCTION: SHH360 0x823ed018 ?Begin@?$TArray@UTCineEventInfo@@@@QAAPAUTCineEventInfo@@XZ
// FUNCTION: SHH360 0x823ed020 ?Begin@?$TArray@UTRecordedRumble@@@@QAAPAUTRecordedRumble@@XZ
// FUNCTION: SHH360 0x823ed028 ?Begin@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAAPAUTLineEntry@TMovieSubtitleManager@@XZ
// FUNCTION: SHH360 0x823ed030 ?Begin@?$TArray@UTLightEffectTemplate@@@@QAAPAUTLightEffectTemplate@@XZ
// FUNCTION: SHH360 0x823ed038 ?Begin@?$TArray@UTLightEffectInstance@@@@QAAPAUTLightEffectInstance@@XZ
// FUNCTION: SHH360 0x823ed040 ?Begin@?$TArray@UTLensFlareStripped@@@@QAAPAUTLensFlareStripped@@XZ
// FUNCTION: SHH360 0x823ed048 ?Begin@?$TArray@PAUTCharacterProfile@@@@QAAPAPAUTCharacterProfile@@XZ
// FUNCTION: SHH360 0x823ed050 ?Begin@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@QAAPAU?$IInstancePtr@UIAmbushHint@@@@XZ
// FUNCTION: SHH360 0x823ed058 ?Begin@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAAPAUTNavMeshSwitchEvent@INavMeshSwitch@@XZ
// FUNCTION: SHH360 0x823ed060 ?Begin@?$TArray@UTMovieMesh@@@@QAAPAUTMovieMesh@@XZ
// FUNCTION: SHH360 0x823ed068 ?Begin@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAAPAU?$IInstancePtr@UIWeapon@@@@XZ
// FUNCTION: SHH360 0x823ed070 ?Length@?$TArray@UTNMFaceLocater@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed078 ??$DestroyOpt@PAUTNMFaceLocater@@@detail@opt@@YAXPAUTNMFaceLocater@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ed080 ?Length@?$TArray@UTCharacterModification@IModifyCharacter@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed088 ?Length@?$TArray@UTRecordedRumble@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed090 ?Length@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed098 ?Length@?$TArray@UTLightEffectTemplate@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed0a0 ?Length@?$TArray@UTLightEffectInstance@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed0a8 ??$DestroyOpt@PAUTLightEffectInstance@@@detail@opt@@YAXPAUTLightEffectInstance@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ed108 ?Length@?$TArray@UTLensFlareStripped@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed110 ??$DestroyOpt@PAPAUTCharacterProfile@@@detail@opt@@YAXPAPAUTCharacterProfile@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x823ed118 ?Length@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed120 ?Length@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed128 ?Length@?$TArray@UTMovieMesh@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed130 ?Length@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QBAHXZ
// FUNCTION: SHH360 0x823ed138 ??1TCharacterModification@IModifyCharacter@@QAA@XZ
// FUNCTION: SHH360 0x823ed140 ??1TCineEventInfo@@QAA@XZ
// FUNCTION: SHH360 0x823ed148 ??1TLineEntry@TMovieSubtitleManager@@QAA@XZ
// FUNCTION: SHH360 0x823ed150 ??1TLensFlareStripped@@QAA@XZ
// FUNCTION: SHH360 0x823ed158 ??1?$IInstancePtr@UIAmbushHint@@@@QAA@XZ
// FUNCTION: SHH360 0x823ed160 ??1?$IInstancePtr@UIWeapon@@@@QAA@XZ
// FUNCTION: SHH360 0x823ed168 ??1TSequenceController@@QAA@XZ
// FUNCTION: SHH360 0x823ed1a8 ?GetRTTI@ITrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed270 ?GetRTTI@ITriggerMulti@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed2a8 ?GetTypeInfo@ITriggerMulti@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed2e0 ?IsTypeOf@ITriggerMulti@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823ed370 ?GetParentTypeInfo@ITriggerMulti@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed3a8 ?GetRTTI@IXMLSpecialFXTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed4e0 ?GetRTTI@IAudioBound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed518 ?GetTypeInfo@IAudioBound@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed550 ?IsTypeOf@IAudioBound@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823ed5e0 ?GetParentTypeInfo@IAudioBound@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed618 ??1ITriggerRumble@@UAA@XZ
// FUNCTION: SHH360 0x823ed650 ??1ITriggerExecuteScript@@UAA@XZ
// FUNCTION: SHH360 0x823ed688 ??1ITriggerMonitorHealth@@UAA@XZ
// FUNCTION: SHH360 0x823ed690 ??1IHealthChange@@UAA@XZ
// FUNCTION: SHH360 0x823ed698 ??1IToggleCharacterInvincible@@UAA@XZ
// FUNCTION: SHH360 0x823ed6a0 ??0IBulletTracerStripFX@@QAA@XZ
// FUNCTION: SHH360 0x823ed6e8 ?GetRTTIName@IStripFX@@SAPBDXZ
// FUNCTION: SHH360 0x823ed6f8 ?GetRTTIName@IBulletTracerStripFX@@SAPBDXZ
// FUNCTION: SHH360 0x823ed728 ??_EIBulletTracerStripFX@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ed778 ?GetRTTI@IStripFX@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed7b0 ?IsTypeOf@IStripFX@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823ed840 ?GetRTTI@IBulletTracerStripFX@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ed978 ??1IInteractiveMeshTrigger@@UAA@XZ
// FUNCTION: SHH360 0x823ed9c0 ?End@?$TArray@UTNMFaceLocater@@@@QAAPAUTNMFaceLocater@@XZ
// FUNCTION: SHH360 0x823ed9d8 ??$Destroy@PAUTNMFaceLocater@@@opt@@YAXPAUTNMFaceLocater@@0@Z
// FUNCTION: SHH360 0x823ed9e0 ?End@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAAPAUTCharacterModification@IModifyCharacter@@XZ
// FUNCTION: SHH360 0x823eda00 ?End@?$TArray@UTCineEventInfo@@@@QAAPAUTCineEventInfo@@XZ
// FUNCTION: SHH360 0x823eda20 ?End@?$TArray@UTRecordedRumble@@@@QAAPAUTRecordedRumble@@XZ
// FUNCTION: SHH360 0x823eda38 ?End@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAAPAUTLineEntry@TMovieSubtitleManager@@XZ
// FUNCTION: SHH360 0x823eda50 ?End@?$TArray@UTLightEffectTemplate@@@@QAAPAUTLightEffectTemplate@@XZ
// FUNCTION: SHH360 0x823eda68 ?End@?$TArray@UTLightEffectInstance@@@@QAAPAUTLightEffectInstance@@XZ
// FUNCTION: SHH360 0x823eda80 ??$Destroy@PAUTLightEffectInstance@@@opt@@YAXPAUTLightEffectInstance@@0@Z
// FUNCTION: SHH360 0x823edab0 ?End@?$TArray@UTLensFlareStripped@@@@QAAPAUTLensFlareStripped@@XZ
// FUNCTION: SHH360 0x823edac8 ?End@?$TArray@PAUTCharacterProfile@@@@QAAPAPAUTCharacterProfile@@XZ
// FUNCTION: SHH360 0x823edae0 ??$Destroy@PAPAUTCharacterProfile@@@opt@@YAXPAPAUTCharacterProfile@@0@Z
// FUNCTION: SHH360 0x823edae8 ?End@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@QAAPAU?$IInstancePtr@UIAmbushHint@@@@XZ
// FUNCTION: SHH360 0x823edb00 ?End@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAAPAUTNavMeshSwitchEvent@INavMeshSwitch@@XZ
// FUNCTION: SHH360 0x823edb18 ?End@?$TArray@UTMovieMesh@@@@QAAPAUTMovieMesh@@XZ
// FUNCTION: SHH360 0x823edb30 ?End@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@QAAPAU?$IInstancePtr@UIWeapon@@@@XZ
// FUNCTION: SHH360 0x823edb48 ??_GTCharacterModification@IModifyCharacter@@QAAPAXI@Z
// FUNCTION: SHH360 0x823edba0 ??_GTCineEventInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x823edbf8 ??_GTLineEntry@TMovieSubtitleManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x823edc50 ??_GTLensFlareStripped@@QAAPAXI@Z
// FUNCTION: SHH360 0x823edca8 ??_G?$IInstancePtr@UIAmbushHint@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x823edce8 ??_G?$IInstancePtr@UIWeapon@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x823edd28 ??1TLightEffectTemplate@@QAA@XZ
// FUNCTION: SHH360 0x823edd68 ??1?$TArray@UTNMFaceLocater@@@@UAA@XZ
// FUNCTION: SHH360 0x823edde0 ?OnHeapSwitch@?$TArray@UTNMFaceLocater@@@@UAAXXZ
// FUNCTION: SHH360 0x823ede00 ?OnHeapReset@?$TArray@UTNMFaceLocater@@@@UAAXXZ
// FUNCTION: SHH360 0x823ede68 ??1?$TArray@UTLightEffectInstance@@@@UAA@XZ
// FUNCTION: SHH360 0x823edf08 ?OnHeapSwitch@?$TArray@UTLightEffectInstance@@@@UAAXXZ
// FUNCTION: SHH360 0x823edf28 ?OnHeapReset@?$TArray@UTLightEffectInstance@@@@UAAXXZ
// FUNCTION: SHH360 0x823edfb8 ??1?$TArray@PAUTCharacterProfile@@@@UAA@XZ
// FUNCTION: SHH360 0x823ee030 ?OnHeapSwitch@?$TArray@PAUTCharacterProfile@@@@UAAXXZ
// FUNCTION: SHH360 0x823ee050 ?OnHeapReset@?$TArray@PAUTCharacterProfile@@@@UAAXXZ
// FUNCTION: SHH360 0x823ee0b8 ??_G?$TArray@UTNMFaceLocater@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ee108 ??_E?$TArray@UTLightEffectInstance@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ee158 ??_E?$TArray@PAUTCharacterProfile@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ee1a8 ??$DestroyOpt@PAUTCharacterModification@IModifyCharacter@@@detail@opt@@YAXPAUTCharacterModification@IModifyCharacter@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ee1f8 ??$DestroyOpt@PAUTCineEventInfo@@@detail@opt@@YAXPAUTCineEventInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ee248 ??$DestroyOpt@PAUTLineEntry@TMovieSubtitleManager@@@detail@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ee298 ??$DestroyOpt@PAUTLensFlareStripped@@@detail@opt@@YAXPAUTLensFlareStripped@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ee2e8 ??$DestroyOpt@PAU?$IInstancePtr@UIAmbushHint@@@@@detail@opt@@YAXPAU?$IInstancePtr@UIAmbushHint@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ee2f0 ??$DestroyOpt@PAU?$IInstancePtr@UIWeapon@@@@@detail@opt@@YAXPAU?$IInstancePtr@UIWeapon@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ee2f8 ??_GTLightEffectTemplate@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ee360 ??1ICharacterGoto@@UAA@XZ
// FUNCTION: SHH360 0x823ee3e0 ??1IActiveCharacterProfileManager@@UAA@XZ
// FUNCTION: SHH360 0x823ee420 ??1TRecordedRumble@@QAA@XZ
// FUNCTION: SHH360 0x823ee460 ??$Destroy@PAUTCharacterModification@IModifyCharacter@@@opt@@YAXPAUTCharacterModification@IModifyCharacter@@0@Z
// FUNCTION: SHH360 0x823ee490 ??$Destroy@PAUTCineEventInfo@@@opt@@YAXPAUTCineEventInfo@@0@Z
// FUNCTION: SHH360 0x823ee4c0 ??$Destroy@PAUTLineEntry@TMovieSubtitleManager@@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@0@Z
// FUNCTION: SHH360 0x823ee4f0 ??$Destroy@PAUTLensFlareStripped@@@opt@@YAXPAUTLensFlareStripped@@0@Z
// FUNCTION: SHH360 0x823ee520 ??$Destroy@PAU?$IInstancePtr@UIAmbushHint@@@@@opt@@YAXPAU?$IInstancePtr@UIAmbushHint@@@@0@Z
// FUNCTION: SHH360 0x823ee528 ??$Destroy@PAU?$IInstancePtr@UIWeapon@@@@@opt@@YAXPAU?$IInstancePtr@UIWeapon@@@@0@Z
// FUNCTION: SHH360 0x823ee530 ??$DestroyOpt@PAUTLightEffectTemplate@@@detail@opt@@YAXPAUTLightEffectTemplate@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ee590 ??_GTRecordedRumble@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ee5f8 ??1TNavMeshSwitchEvent@INavMeshSwitch@@QAA@XZ
// FUNCTION: SHH360 0x823ee630 ??1TMovieMesh@@QAA@XZ
// FUNCTION: SHH360 0x823ee678 ??0IAudioSetVolume@@QAA@XZ
// FUNCTION: SHH360 0x823ee710 ?GetRTTIName@IAudioSetVolume@@SAPBDXZ
// FUNCTION: SHH360 0x823ee720 ?GetTypeName@IAudioSetVolume@@UAAPBDXZ
// FUNCTION: SHH360 0x823ee730 ?IsEditorType@IAudioSetVolume@@UBA_NXZ
// FUNCTION: SHH360 0x823ee738 ?GetRTTI@IAudioSetVolume@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ee770 ?GetTypeInfo@IAudioSetVolume@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ee7a8 ?IsTypeOf@IAudioSetVolume@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823ee838 ?GetParentTypeInfo@IAudioSetVolume@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823ee870 ??1IAudioSetVolume@@UAA@XZ
// FUNCTION: SHH360 0x823ee8b8 ??_GIAudioSetVolume@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ee920 ??1IEnabler@@UAA@XZ
// FUNCTION: SHH360 0x823ee958 ??1IPointSpawnPlayer@@UAA@XZ
// FUNCTION: SHH360 0x823ee998 ??1ITriggerForceTarget@@UAA@XZ
// FUNCTION: SHH360 0x823ee9d0 ??1IHealthQuery@@UAA@XZ
// FUNCTION: SHH360 0x823eea10 ??1?$TArray@UTCharacterModification@IModifyCharacter@@@@UAA@XZ
// FUNCTION: SHH360 0x823eeab8 ?OnHeapSwitch@?$TArray@UTCharacterModification@IModifyCharacter@@@@UAAXXZ
// FUNCTION: SHH360 0x823eead8 ?OnHeapReset@?$TArray@UTCharacterModification@IModifyCharacter@@@@UAAXXZ
// FUNCTION: SHH360 0x823eeb70 ??1?$TArray@UTCineEventInfo@@@@UAA@XZ
// FUNCTION: SHH360 0x823eec18 ?OnHeapSwitch@?$TArray@UTCineEventInfo@@@@UAAXXZ
// FUNCTION: SHH360 0x823eec38 ?OnHeapReset@?$TArray@UTCineEventInfo@@@@UAAXXZ
// FUNCTION: SHH360 0x823eecd0 ??1?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAA@XZ
// FUNCTION: SHH360 0x823eed70 ?OnHeapSwitch@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAAXXZ
// FUNCTION: SHH360 0x823eed90 ?OnHeapReset@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAAXXZ
// FUNCTION: SHH360 0x823eee20 ??1?$TArray@UTLensFlareStripped@@@@UAA@XZ
// FUNCTION: SHH360 0x823eeec0 ?OnHeapSwitch@?$TArray@UTLensFlareStripped@@@@UAAXXZ
// FUNCTION: SHH360 0x823eeee0 ?OnHeapReset@?$TArray@UTLensFlareStripped@@@@UAAXXZ
// FUNCTION: SHH360 0x823eef70 ??1?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAA@XZ
// FUNCTION: SHH360 0x823eefe8 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAAXXZ
// FUNCTION: SHH360 0x823ef008 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAAXXZ
// FUNCTION: SHH360 0x823ef070 ??1?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAA@XZ
// FUNCTION: SHH360 0x823ef0e8 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAAXXZ
// FUNCTION: SHH360 0x823ef108 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAAXXZ
// FUNCTION: SHH360 0x823ef170 ??_G?$TArray@UTCharacterModification@IModifyCharacter@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ef1c0 ??_G?$TArray@UTCineEventInfo@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ef210 ??_E?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ef260 ??_E?$TArray@UTLensFlareStripped@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ef2b0 ??_E?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ef300 ??_G?$TArray@U?$IInstancePtr@UIWeapon@@@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ef350 ??$Destroy@PAUTLightEffectTemplate@@@opt@@YAXPAUTLightEffectTemplate@@0@Z
// FUNCTION: SHH360 0x823ef380 ??$DestroyOpt@PAUTRecordedRumble@@@detail@opt@@YAXPAUTRecordedRumble@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ef460 ??_GTNavMeshSwitchEvent@INavMeshSwitch@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ef4c0 ??_GTMovieMesh@@QAAPAXI@Z
// FUNCTION: SHH360 0x823ef530 ??1ICinematicsManager@@UAA@XZ
// FUNCTION: SHH360 0x823ef588 ??1IAmbushBound@@UAA@XZ
// FUNCTION: SHH360 0x823ef5c0 ??1IWeaponGlowControl@@UAA@XZ
// FUNCTION: SHH360 0x823ef600 ??1IModifyCharacter@@UAA@XZ
// FUNCTION: SHH360 0x823ef638 ??1?$TArray@UTLightEffectTemplate@@@@UAA@XZ
// FUNCTION: SHH360 0x823ef6d8 ?OnHeapSwitch@?$TArray@UTLightEffectTemplate@@@@UAAXXZ
// FUNCTION: SHH360 0x823ef6f8 ?OnHeapReset@?$TArray@UTLightEffectTemplate@@@@UAAXXZ
// FUNCTION: SHH360 0x823ef788 ??_G?$TArray@UTLightEffectTemplate@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823ef7d8 ??$Destroy@PAUTRecordedRumble@@@opt@@YAXPAUTRecordedRumble@@0@Z
// FUNCTION: SHH360 0x823ef808 ??$DestroyOpt@PAUTNavMeshSwitchEvent@INavMeshSwitch@@@detail@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ef860 ??$DestroyOpt@PAUTMovieMesh@@@detail@opt@@YAXPAUTMovieMesh@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x823ef908 ??1ILightEffectsManager@@UAA@XZ
// FUNCTION: SHH360 0x823ef950 ??1?$TArray@UTRecordedRumble@@@@UAA@XZ
// FUNCTION: SHH360 0x823ef9f0 ?OnHeapSwitch@?$TArray@UTRecordedRumble@@@@UAAXXZ
// FUNCTION: SHH360 0x823efa10 ?OnHeapReset@?$TArray@UTRecordedRumble@@@@UAAXXZ
// FUNCTION: SHH360 0x823efaa0 ??_G?$TArray@UTRecordedRumble@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823efaf0 ??$Destroy@PAUTNavMeshSwitchEvent@INavMeshSwitch@@@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@0@Z
// FUNCTION: SHH360 0x823efb20 ??$Destroy@PAUTMovieMesh@@@opt@@YAXPAUTMovieMesh@@0@Z
// FUNCTION: SHH360 0x823efb50 ??1IRumbleRecorder@@UAA@XZ
// FUNCTION: SHH360 0x823efbb8 ??1?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAA@XZ
// FUNCTION: SHH360 0x823efc58 ?OnHeapSwitch@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAAXXZ
// FUNCTION: SHH360 0x823efc78 ?OnHeapReset@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAAXXZ
// FUNCTION: SHH360 0x823efd08 ??1?$TArray@UTMovieMesh@@@@UAA@XZ
// FUNCTION: SHH360 0x823efda8 ?OnHeapSwitch@?$TArray@UTMovieMesh@@@@UAAXXZ
// FUNCTION: SHH360 0x823efdc8 ?OnHeapReset@?$TArray@UTMovieMesh@@@@UAAXXZ
// FUNCTION: SHH360 0x823efe58 ??_G?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823efea8 ??_G?$TArray@UTMovieMesh@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x823efef8 ??1IMovieTrigger@@UAA@XZ
// FUNCTION: SHH360 0x823eff40 ??1INavMeshSwitch@@UAA@XZ
