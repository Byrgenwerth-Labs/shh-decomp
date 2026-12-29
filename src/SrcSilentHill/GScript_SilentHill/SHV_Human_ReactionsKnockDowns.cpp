// SHV_Human_ReactionsKnockDowns.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"






short sq_idx_R4_Hit_High_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_High_Front, char_script_Human, "R4_Hit_High_Front", sq_idx_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9fe90 // FUNCTION: SHH360 0x82e72678

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9fee0 // FUNCTION: SHH360 0x82e70020
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_High_Front) // FUNCTION: SHH 0x10b9ff30 // FUNCTION: SHH360 0x82e70060
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba0340 // FUNCTION: SHH360 0x82e6d698
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();) // FUNCTION: SHH360 0x82e6d6a0
#else
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.GetCharacterClass(0) == 5) { c.Reticule_Disable(); } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();) // FUNCTION: SHH 0x10ba0360
#endif












#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH360 0x82e6d768
#else
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Reticule_Enable();
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba0420
#endif
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba0460 // FUNCTION: SHH360 0x82e6d7b0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba0490 // FUNCTION: SHH360 0x82e6d7d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(1, 1, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.CharEventManager_OverrideSequence("Curtis_Slow_Death_Fall", 0); }) // FUNCTION: SHH 0x10ba04b0 // FUNCTION: SHH360 0x82e6d7d8





	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba0500 // FUNCTION: SHH360 0x82e6d840
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.bDoNotPlayDeathDialog = true; int iCameraPath = 1; if (c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) >= 130.0) { iCameraPath = 2; } c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_R4_High_Front_CAM, iCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10ba0520 // FUNCTION: SHH360 0x82e6d848












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(10, 28, -1), ) // FUNCTION: SHH 0x10ba05d0 // FUNCTION: SHH360 0x82e6d908
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.GroundEffect(TString("bind_root"), true, 4); c.SetSqCat(14, true);) // FUNCTION: SHH 0x10ba05f0 // FUNCTION: SHH360 0x82e6d910



	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(30, 35, -1), ) // FUNCTION: SHH 0x10ba0640 // FUNCTION: SHH360 0x82e6d970
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(36, 36, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba0660 // FUNCTION: SHH360 0x82e6d978


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(37, 40, -1), ) // FUNCTION: SHH 0x10ba0730 // FUNCTION: SHH360 0x82e6daa8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(41, 51, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba0750 // FUNCTION: SHH360 0x82e6dab0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Front, char_script_Human, TFrameRangeCondition condition(52, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 53) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba0860 // FUNCTION: SHH360 0x82e6dc28







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_High_Front, char_script_Human) // FUNCTION: SHH 0x10ba08c0 // FUNCTION: SHH360 0x82e6dcb8

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_High_Front)




short sq_idx_R4_Hit_High_Back;
SCRIPT_SEQUENCE(seq_R4_Hit_High_Back, char_script_Human, "R4_Hit_High_Back", sq_idx_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba08f0 // FUNCTION: SHH360 0x82e71f48

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba0940 // FUNCTION: SHH360 0x82e70418
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighB";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_High_Back) // FUNCTION: SHH 0x10ba0980 // FUNCTION: SHH360 0x82e70450
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba0e30 // FUNCTION: SHH360 0x82e6dcc0
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.SnapFriction();) // FUNCTION: SHH360 0x82e6dcc8
#else
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.GetCharacterClass(0) == 5) { c.Reticule_Disable(); } if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.SnapFriction();) // FUNCTION: SHH 0x10ba0e50
#endif










#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH360 0x82e6dd78
#else
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.Reticule_Enable();
		c.bDoNotSetDeathAnimation = false;

		c.Phys_DisableMomentum(); c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba0ef0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba0f30 // FUNCTION: SHH360 0x82e6ddc0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba0f60 // FUNCTION: SHH360 0x82e6dde0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(1, 1, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.CharEventManager_OverrideSequence("Curtis_Slow_Death_Fall", 0); }) // FUNCTION: SHH 0x10ba0f80 // FUNCTION: SHH360 0x82e6dde8




	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba0fd0 // FUNCTION: SHH360 0x82e6de50
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.bDoNotPlayDeathDialog = true; c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_R4_High_Front_CAM, 1, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10ba0ff0 // FUNCTION: SHH360 0x82e6de58







	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(10, 34, -1), ) // FUNCTION: SHH 0x10ba1060 // FUNCTION: SHH360 0x82e6ded8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.SetSqCat(17, true);) // FUNCTION: SHH 0x10ba1080 // FUNCTION: SHH360 0x82e6dee0

	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(36, 37, -1), ) // FUNCTION: SHH 0x10ba10b0 // FUNCTION: SHH360 0x82e6def0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(38, 38, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba10d0 // FUNCTION: SHH360 0x82e6def8


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(39, 41, -1), ) // FUNCTION: SHH 0x10ba11a0 // FUNCTION: SHH360 0x82e6e028
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(42, 42, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba11c0 // FUNCTION: SHH360 0x82e6e030


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(43, 51, -1), ) // FUNCTION: SHH 0x10ba1200 // FUNCTION: SHH360 0x82e6e080
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(52, 62, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnFront_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba1220 // FUNCTION: SHH360 0x82e6e088


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_High_Back, char_script_Human, TFrameRangeCondition condition(62, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 73) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnFront_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba1330 // FUNCTION: SHH360 0x82e6e200







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_High_Back, char_script_Human) // FUNCTION: SHH 0x10ba1390 // FUNCTION: SHH360 0x82e6e290

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_High_Back)



short sq_idx_R4_Hit_Mid_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_Mid_Front, char_script_Human, "R4_Hit_Mid_Front", sq_idx_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba13c0 // FUNCTION: SHH360 0x82e72000

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba1410 // FUNCTION: SHH360 0x82e70898
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Mid_Front";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Mid_Front) // FUNCTION: SHH 0x10ba1460 // FUNCTION: SHH360 0x82e708d8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba1730 // FUNCTION: SHH360 0x82e6e298
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();) // FUNCTION: SHH 0x10ba1750 // FUNCTION: SHH360 0x82e6e2a0












	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba1800 // FUNCTION: SHH360 0x82e6e368
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba1840 // FUNCTION: SHH360 0x82e6e3b0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10ba1870 // FUNCTION: SHH360 0x82e6e3d0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.SetSqCat(14, true);) // FUNCTION: SHH 0x10ba1890 // FUNCTION: SHH360 0x82e6e3d8


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(22, 27, -1), ) // FUNCTION: SHH 0x10ba18c0 // FUNCTION: SHH360 0x82e6e3e8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(28, 28, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; } c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba18e0 // FUNCTION: SHH360 0x82e6e3f0




	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(29, 80, -1), ) // FUNCTION: SHH 0x10ba19d0 // FUNCTION: SHH360 0x82e6e540
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(81, 91, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba19f0 // FUNCTION: SHH360 0x82e6e548


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Mid_Front, char_script_Human, TFrameRangeCondition condition(92, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 93) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba1b00 // FUNCTION: SHH360 0x82e6e6c0







SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Mid_Front, char_script_Human) // FUNCTION: SHH 0x10ba1b60 // FUNCTION: SHH360 0x82e6e750

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Mid_Front)




short sq_idx_R4_Hit_Low_Front;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Front, char_script_Human, "R4_Hit_Low_Front", sq_idx_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1b90 // FUNCTION: SHH360 0x82e720b8

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1be0 // FUNCTION: SHH360 0x82e70b70
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Front";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Front) // FUNCTION: SHH 0x10ba1c20 // FUNCTION: SHH360 0x82e70ba8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba1ef0 // FUNCTION: SHH360 0x82e6e758
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.SnapFriction();) // FUNCTION: SHH 0x10ba1f10 // FUNCTION: SHH360 0x82e6e760










	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba1fa0 // FUNCTION: SHH360 0x82e6e810
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba1fe0 // FUNCTION: SHH360 0x82e6e858


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10ba2010 // FUNCTION: SHH360 0x82e6e878
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(37, 37, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba2030 // FUNCTION: SHH360 0x82e6e880


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(38, 40, -1), ) // FUNCTION: SHH 0x10ba2100 // FUNCTION: SHH360 0x82e6e9b0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba2120 // FUNCTION: SHH360 0x82e6e9b8


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(42, 50, -1), ) // FUNCTION: SHH 0x10ba2160 // FUNCTION: SHH360 0x82e6ea08
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(51, 61, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnFront_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba2180 // FUNCTION: SHH360 0x82e6ea10


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Front, char_script_Human, TFrameRangeCondition condition(62, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 73) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnFront_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba2290 // FUNCTION: SHH360 0x82e6eb88








SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Front, char_script_Human) // FUNCTION: SHH 0x10ba22f0 // FUNCTION: SHH360 0x82e6ec18

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Front)



short sq_idx_R4_Hit_Low_Back;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Back, char_script_Human, "R4_Hit_Low_Back", sq_idx_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba2320 // FUNCTION: SHH360 0x82e72170

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba2370 // FUNCTION: SHH360 0x82e70e40
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Back";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Back) // FUNCTION: SHH 0x10ba23b0 // FUNCTION: SHH360 0x82e70e78
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba2680 // FUNCTION: SHH360 0x82e6ec20
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.SnapFriction();) // FUNCTION: SHH 0x10ba26a0 // FUNCTION: SHH360 0x82e6ec28









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba2730 // FUNCTION: SHH360 0x82e6ecd8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba2770 // FUNCTION: SHH360 0x82e6ed20


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(0, 33, -1), ) // FUNCTION: SHH 0x10ba27a0 // FUNCTION: SHH360 0x82e6ed40
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(34, 34, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba27c0 // FUNCTION: SHH360 0x82e6ed48


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(35, 37, -1), ) // FUNCTION: SHH 0x10ba2890 // FUNCTION: SHH360 0x82e6ee78
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(38, 38, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba28b0 // FUNCTION: SHH360 0x82e6ee80


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(39, 47, -1), ) // FUNCTION: SHH 0x10ba28f0 // FUNCTION: SHH360 0x82e6eed0
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(48, 58, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 25, 10, false); } }) // FUNCTION: SHH 0x10ba2910 // FUNCTION: SHH360 0x82e6eed8


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Back, char_script_Human, TFrameRangeCondition condition(59, -1, -1), if (c.Health_GetPoints() > 0.0) { c.Melee_HandleGetUpSpeed(); } else { if (c.Sequence_GetTick(0) >= 113) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); } }) // FUNCTION: SHH 0x10ba2a20 // FUNCTION: SHH360 0x82e6f050








SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Back, char_script_Human) // FUNCTION: SHH 0x10ba2a80 // FUNCTION: SHH360 0x82e6f0e0

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Back)



short sq_idx_R4_Hit_Low_Left;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Left, char_script_Human, "R4_Hit_Low_Left", sq_idx_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2ab0 // FUNCTION: SHH360 0x82e72228

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2b00 // FUNCTION: SHH360 0x82e71110
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Left";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Left) // FUNCTION: SHH 0x10ba2b40 // FUNCTION: SHH360 0x82e71148
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba2e10 // FUNCTION: SHH360 0x82e6f0e8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10ba2e30 // FUNCTION: SHH360 0x82e6f0f0









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_DisableMomentum();
		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba2ec0 // FUNCTION: SHH360 0x82e6f1a0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba2ef0 // FUNCTION: SHH360 0x82e6f1d8


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10ba2f20 // FUNCTION: SHH360 0x82e6f1f8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(25, 25, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba2f40 // FUNCTION: SHH360 0x82e6f200


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(26, 28, -1), ) // FUNCTION: SHH 0x10ba3010 // FUNCTION: SHH360 0x82e6f330
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba3030 // FUNCTION: SHH360 0x82e6f338


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(30, 38, -1), ) // FUNCTION: SHH 0x10ba3070 // FUNCTION: SHH360 0x82e6f388
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(39, 49, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba3090 // FUNCTION: SHH360 0x82e6f390


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Left, char_script_Human, TFrameRangeCondition condition(50, -1, -1), c.Melee_HandleGetUpSpeed();) // FUNCTION: SHH 0x10ba31a0 // FUNCTION: SHH360 0x82e6f508

SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Left, char_script_Human) // FUNCTION: SHH 0x10ba31c0 // FUNCTION: SHH360 0x82e6f510

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Left)



short sq_idx_R4_Hit_Low_Right;
SCRIPT_SEQUENCE(seq_R4_Hit_Low_Right, char_script_Human, "R4_Hit_Low_Right", sq_idx_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba31f0 // FUNCTION: SHH360 0x82e722e0

SCRIPT_SEQUENCE_INIT(seq_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba3240 // FUNCTION: SHH360 0x82e713e0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_Low_Right";

SCRIPT_SEQUENCE_EVENTS(seq_R4_Hit_Low_Right) // FUNCTION: SHH 0x10ba3280 // FUNCTION: SHH360 0x82e71418
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3550 // FUNCTION: SHH360 0x82e6f518
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bDoNotSetDeathAnimation = true; c.SnapFriction();) // FUNCTION: SHH 0x10ba3570 // FUNCTION: SHH360 0x82e6f520









	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Phys_DisableMomentum();) // FUNCTION: SHH 0x10ba3600 // FUNCTION: SHH360 0x82e6f5d0


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x10ba3620 // FUNCTION: SHH360 0x82e6f5d8


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(0, 28, -1), ) // FUNCTION: SHH 0x10ba3650 // FUNCTION: SHH360 0x82e6f5f8
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(29, 29, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba3670 // FUNCTION: SHH360 0x82e6f600


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(30, 32, -1), ) // FUNCTION: SHH 0x10ba3740 // FUNCTION: SHH360 0x82e6f730
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.GroundEffect(TString("bind_root"), true, 4);) // FUNCTION: SHH 0x10ba3760 // FUNCTION: SHH360 0x82e6f738


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(34, 42, -1), ) // FUNCTION: SHH 0x10ba37a0 // FUNCTION: SHH360 0x82e6f788
	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(43, 53, -1), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 15, 0, 2) || c.gbCommand_WasOn(6, 15, 0, 2) || c.gbCommand_WasOn(5, 15, 0, 2) || c.gbCommand_WasOn(4, 15, 0, 2) || c.gbCommand_WasOn(24, 15, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 15, 0, 2) || c.gbCommand_WasOn(7, 15, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnFront_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10ba37c0 // FUNCTION: SHH360 0x82e6f790


	SCRIPT_SEQUENCE_EVENT(seq_R4_Hit_Low_Right, char_script_Human, TFrameRangeCondition condition(54, -1, -1), c.Melee_HandleGetUpSpeed();) // FUNCTION: SHH 0x10ba38d0 // FUNCTION: SHH360 0x82e6f908

SCRIPT_SEQUENCE_TICK(seq_R4_Hit_Low_Right, char_script_Human) // FUNCTION: SHH 0x10ba38f0 // FUNCTION: SHH360 0x82e6f910

SCRIPT_SEQUENCE_INSTANCE(seq_R4_Hit_Low_Right)







short sq_idx_Death;
SCRIPT_SEQUENCE(seq_Death, char_script_Human, "Death", sq_idx_Death) // FUNCTION: SHH 0x10ba3920 // FUNCTION: SHH360 0x82e72398

SCRIPT_SEQUENCE_INIT(seq_Death) // FUNCTION: SHH 0x10ba3970 // FUNCTION: SHH360 0x82e716b0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Saw_KneesToFront_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Death) // FUNCTION: SHH 0x10ba39b0 // FUNCTION: SHH360 0x82e716e8
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3b10 // FUNCTION: SHH360 0x82e6f918
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10ba3b30 // FUNCTION: SHH360 0x82e6f920



	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba3b90 // FUNCTION: SHH360 0x82e6f990
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10ba3bb0 // FUNCTION: SHH360 0x82e6f9a0
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba3bd0 // FUNCTION: SHH360 0x82e6f9a8
	SCRIPT_SEQUENCE_EVENT(seq_Death, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba3bf0 // FUNCTION: SHH360 0x82e6f9b0





SCRIPT_SEQUENCE_TICK(seq_Death, char_script_Human) // FUNCTION: SHH 0x10ba3c20 // FUNCTION: SHH360 0x82e6f9c8

SCRIPT_SEQUENCE_INSTANCE(seq_Death)



short sq_idx_Death_FlopFront;
SCRIPT_SEQUENCE(seq_Death_FlopFront, char_script_Human, "Death_FlopFront", sq_idx_Death_FlopFront) // FUNCTION: SHH 0x10ba3c50 // FUNCTION: SHH360 0x82e72450

SCRIPT_SEQUENCE_INIT(seq_Death_FlopFront) // FUNCTION: SHH 0x10ba3ca0 // FUNCTION: SHH360 0x82e71838
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Saw_FlopBack";

SCRIPT_SEQUENCE_EVENTS(seq_Death_FlopFront) // FUNCTION: SHH 0x10ba3ce0 // FUNCTION: SHH360 0x82e71870
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba3e40 // FUNCTION: SHH360 0x82e6f9d0
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10ba3e60 // FUNCTION: SHH360 0x82e6f9d8



	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba3ec0 // FUNCTION: SHH360 0x82e6fa48
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x10ba3ee0 // FUNCTION: SHH360 0x82e6fa58
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba3f00 // FUNCTION: SHH360 0x82e6fa60
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopFront, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba3f20 // FUNCTION: SHH360 0x82e6fa68

SCRIPT_SEQUENCE_TICK(seq_Death_FlopFront, char_script_Human) // FUNCTION: SHH 0x10ba3f50 // FUNCTION: SHH360 0x82e6fa80

SCRIPT_SEQUENCE_INSTANCE(seq_Death_FlopFront)



short sq_idx_Death_FlopBack;
SCRIPT_SEQUENCE(seq_Death_FlopBack, char_script_Human, "Death_FlopBack", sq_idx_Death_FlopBack) // FUNCTION: SHH 0x10ba3f80 // FUNCTION: SHH360 0x82e72508

SCRIPT_SEQUENCE_INIT(seq_Death_FlopBack) // FUNCTION: SHH 0x10ba3fd0 // FUNCTION: SHH360 0x82e719c0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_D_Gen_KneesToFront";

SCRIPT_SEQUENCE_EVENTS(seq_Death_FlopBack) // FUNCTION: SHH 0x10ba4010 // FUNCTION: SHH360 0x82e719f8
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba4170 // FUNCTION: SHH360 0x82e6fa88
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10ba4190 // FUNCTION: SHH360 0x82e6fa90



	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10ba41f0 // FUNCTION: SHH360 0x82e6fb00
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(10, -1, -1), ) // FUNCTION: SHH 0x10ba4210 // FUNCTION: SHH360 0x82e6fb10
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(-1, -1, 120), ) // FUNCTION: SHH 0x10ba4230 // FUNCTION: SHH360 0x82e6fb18
	SCRIPT_SEQUENCE_EVENT(seq_Death_FlopBack, char_script_Human, TFrameRangeCondition condition(-1, -1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10ba4250 // FUNCTION: SHH360 0x82e6fb20


SCRIPT_SEQUENCE_TICK(seq_Death_FlopBack, char_script_Human) // FUNCTION: SHH 0x10ba4280 // FUNCTION: SHH360 0x82e6fb38

SCRIPT_SEQUENCE_INSTANCE(seq_Death_FlopBack)



short sq_idx_R4_ElectricFence_Front;
SCRIPT_SEQUENCE(seq_R4_ElectricFence_Front, char_script_Human, "R4_ElectricFence_Front", sq_idx_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba42b0 // FUNCTION: SHH360 0x82e725c0

SCRIPT_SEQUENCE_INIT(seq_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba4300 // FUNCTION: SHH360 0x82e71b48
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R4_HighFU";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_R4_ElectricFence_Front) // FUNCTION: SHH 0x10ba4350 // FUNCTION: SHH360 0x82e71b88
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10ba4710 // FUNCTION: SHH360 0x82e6fb40
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();)
#else
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		if ((c.unk12C4 < 7.0f)) { c.BlendFromCommittedState(-1, -1); } else { c.unk12C4 = 0; }
		if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.AI_GetTargetCharClass() == 14) { c.Phys_EnableMomentumDistance(true, false, 7, 3.0f, 1.0f); } c.bGetUp_InputInvalid = false; c.rGetUp_AnimSpeed = c.Anim_GetSpeed(0); c.SnapFriction();) // FUNCTION: SHH 0x10ba4730 // FUNCTION: SHH360 0x82e6fb48
#endif












	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;
		c.Phys_DisableMomentum();

		c.bGetUp_InputInvalid = false;) // FUNCTION: SHH 0x10ba4820 // FUNCTION: SHH360 0x82e6fc10
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_R_OnBack, 0, 10, false);) // FUNCTION: SHH 0x10ba4860 // FUNCTION: SHH360 0x82e6fc58


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10ba4890 // FUNCTION: SHH360 0x82e6fc78
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(1, 1, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("ElectricFence"), TIDStringLiteral("bind_spine4")); c.PlayRumble("ElectricFence", 0.0f, 0.0f, 0.0f, false, 60.0f);) // FUNCTION: SHH 0x10ba48b0 // FUNCTION: SHH360 0x82e6fc80


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(2, 8, -1), ) // FUNCTION: SHH 0x10ba49d0 // FUNCTION: SHH360 0x82e6fd40
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(9, 9, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.bDoNotPlayDeathDialog = true; int iCameraPath = 1; if (c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) >= 130.0) { iCameraPath = 2; } c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_R4_High_Front_CAM, iCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10ba49f0 // FUNCTION: SHH360 0x82e6fd48












	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(10, 28, -1), ) // FUNCTION: SHH 0x10ba4aa0 // FUNCTION: SHH360 0x82e6fe08
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(29, 29, 0), c.GroundEffect(TString("bind_root"), true, 4); c.SetSqCat(14, true);) // FUNCTION: SHH 0x10ba4ac0 // FUNCTION: SHH360 0x82e6fe10



	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(30, 35, -1), ) // FUNCTION: SHH 0x10ba4b10 // FUNCTION: SHH360 0x82e6fe70
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(36, 36, 0), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10ba4b30 // FUNCTION: SHH360 0x82e6fe78


	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(37, 52, -1), ) // FUNCTION: SHH 0x10ba4c00 // FUNCTION: SHH360 0x82e6ffa8
	SCRIPT_SEQUENCE_EVENT(seq_R4_ElectricFence_Front, char_script_Human, TFrameRangeCondition condition(53, -1, -1), if (!(c.Health_GetPoints() > 0.0f)) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x10ba4c20 // FUNCTION: SHH360 0x82e6ffb0





SCRIPT_SEQUENCE_TICK(seq_R4_ElectricFence_Front, char_script_Human) // FUNCTION: SHH 0x10ba4c70 // FUNCTION: SHH360 0x82e70018

SCRIPT_SEQUENCE_INSTANCE(seq_R4_ElectricFence_Front)

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82e71ef8 ??1seq_R4_Hit_High_Front@seq_R4_Hit_High_Front_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e71fb0 ??1seq_R4_Hit_High_Back@seq_R4_Hit_High_Back_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e72068 ??1seq_R4_Hit_Mid_Front@seq_R4_Hit_Mid_Front_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e72120 ??1seq_R4_Hit_Low_Front@seq_R4_Hit_Low_Front_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e721d8 ??1seq_R4_Hit_Low_Back@seq_R4_Hit_Low_Back_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e72290 ??1seq_R4_Hit_Low_Left@seq_R4_Hit_Low_Left_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e72348 ??1seq_R4_Hit_Low_Right@seq_R4_Hit_Low_Right_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e72400 ??1seq_Death@seq_Death_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e724b8 ??1seq_Death_FlopFront@seq_Death_FlopFront_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e72570 ??1seq_Death_FlopBack@seq_Death_FlopBack_namespace@@QAA@XZ
// FUNCTION: SHH360 0x82e72628 ??1seq_R4_ElectricFence_Front@seq_R4_ElectricFence_Front_namespace@@QAA@XZ

// FUNCTION: SHH360 0x831e11c8 static ??__Eseq_R4_Hit_High_Front_inst@seq_R4_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1240 static ??__Eseq_R4_Hit_High_Back_inst@seq_R4_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e12b8 static ??__Eseq_R4_Hit_Mid_Front_inst@seq_R4_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1330 static ??__Eseq_R4_Hit_Low_Front_inst@seq_R4_Hit_Low_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e13a8 static ??__Eseq_R4_Hit_Low_Back_inst@seq_R4_Hit_Low_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1420 static ??__Eseq_R4_Hit_Low_Left_inst@seq_R4_Hit_Low_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1498 static ??__Eseq_R4_Hit_Low_Right_inst@seq_R4_Hit_Low_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1510 static ??__Eseq_Death_inst@seq_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1588 static ??__Eseq_Death_FlopFront_inst@seq_Death_FlopFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1600 static ??__Eseq_Death_FlopBack_inst@seq_Death_FlopBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1678 static ??__Eseq_R4_ElectricFence_Front_inst@seq_R4_ElectricFence_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311828 static ??__Fseq_R4_Hit_High_Front_inst@seq_R4_Hit_High_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311880 static ??__Fseq_R4_Hit_High_Back_inst@seq_R4_Hit_High_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x833118d8 static ??__Fseq_R4_Hit_Mid_Front_inst@seq_R4_Hit_Mid_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311930 static ??__Fseq_R4_Hit_Low_Front_inst@seq_R4_Hit_Low_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311988 static ??__Fseq_R4_Hit_Low_Back_inst@seq_R4_Hit_Low_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x833119e0 static ??__Fseq_R4_Hit_Low_Left_inst@seq_R4_Hit_Low_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311a38 static ??__Fseq_R4_Hit_Low_Right_inst@seq_R4_Hit_Low_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311a90 static ??__Fseq_Death_inst@seq_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311ae8 static ??__Fseq_Death_FlopFront_inst@seq_Death_FlopFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311b40 static ??__Fseq_Death_FlopBack_inst@seq_Death_FlopBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311b98 static ??__Fseq_R4_ElectricFence_Front_inst@seq_R4_ElectricFence_Front_namespace@@YAXXZ
