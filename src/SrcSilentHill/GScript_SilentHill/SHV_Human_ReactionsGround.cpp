// SHV_Human_ReactionsGround.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
















short sq_idx_OnBack_Idle;
SCRIPT_SEQUENCE(seq_OnBack_Idle, char_script_Human, "OnBack_Idle", sq_idx_OnBack_Idle) // FUNCTION: SHH 0x10b9b820 // FUNCTION: SHH360 0x82e6d630
SCRIPT_SEQUENCE_INIT(seq_OnBack_Idle) // FUNCTION: SHH 0x10b9b870 // FUNCTION: SHH360 0x82e6b328
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnBack";
SCRIPT_SEQUENCE_EVENTS(seq_OnBack_Idle) // FUNCTION: SHH 0x10b9b8a0 // FUNCTION: SHH360 0x82e6b350
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9ba00 // FUNCTION: SHH360 0x82e6a080
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_OnBack_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10b9ba20 // FUNCTION: SHH360 0x82e6a088



	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10b9ba70 // FUNCTION: SHH360 0x82e6a0f0

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b9baa0 // FUNCTION: SHH360 0x82e6a110
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) SCRIPT_SEQUENCE_EVENT(seq_OnBack_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10b9bac0 // FUNCTION: SHH 0x10b9bae0 // FUNCTION: SHH360 0x82e6a118 // FUNCTION: SHH360 0x82e6a120
SCRIPT_SEQUENCE_TICK(seq_OnBack_Idle, char_script_Human) // FUNCTION: SHH 0x10b9bb00 // FUNCTION: SHH360 0x82e6a128
	c.Melee_HandleGetUpSpeed();
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_OnBack_GetUp, 0, 10, false, 24); }

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_Idle) // FUNCTION: SHH360 0x82e6cbd0





short sq_idx_OnFront_Idle;
SCRIPT_SEQUENCE(seq_OnFront_Idle, char_script_Human, "OnFront_Idle", sq_idx_OnFront_Idle) // FUNCTION: SHH 0x10b9bc30 // FUNCTION: SHH360 0x82e6cc20
SCRIPT_SEQUENCE_INIT(seq_OnFront_Idle) // FUNCTION: SHH 0x10b9bc80 // FUNCTION: SHH360 0x82e6b498
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnFront";
SCRIPT_SEQUENCE_EVENTS(seq_OnFront_Idle) // FUNCTION: SHH 0x10b9bcb0 // FUNCTION: SHH360 0x82e6b4c0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9be10 // FUNCTION: SHH360 0x82e6a2a8
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!(c.Health_GetPoints() > 0.0f)) { c.Blend(sq_idx_OnFront_Dead, 0, 10, false); }) // FUNCTION: SHH 0x10b9be30 // FUNCTION: SHH360 0x82e6a2b0



	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_GetUp, 0, 10, false);) // FUNCTION: SHH 0x10b9be80 // FUNCTION: SHH360 0x82e6a318

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b9beb0 // FUNCTION: SHH360 0x82e6a338
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(0, 1, 65), ) SCRIPT_SEQUENCE_EVENT(seq_OnFront_Idle, char_script_Human, TFrameRangeCondition condition(1, 1, 0), ) // FUNCTION: SHH 0x10b9bed0 // FUNCTION: SHH 0x10b9bef0 // FUNCTION: SHH360 0x82e6a340 // FUNCTION: SHH360 0x82e6a348
SCRIPT_SEQUENCE_TICK(seq_OnFront_Idle, char_script_Human) // FUNCTION: SHH 0x10b9bf10 // FUNCTION: SHH360 0x82e6a350
	c.Melee_HandleGetUpSpeed();
	if (c.Player_Controlled()) { c.AI_Blend(c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min), sq_idx_OnFront_GetUp, 0, 10, false, 24); }

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_Idle) // FUNCTION: SHH360 0x82e6cc88







short sq_idx_OnBack_Death;
SCRIPT_SEQUENCE(seq_OnBack_Death, char_script_Human, "OnBack_Death", sq_idx_OnBack_Death) // FUNCTION: SHH 0x10b9c040 // FUNCTION: SHH360 0x82e6ccd8

SCRIPT_SEQUENCE_INIT(seq_OnBack_Death) // FUNCTION: SHH 0x10b9c090 // FUNCTION: SHH360 0x82e6b608
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_d_onback";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_Death) // FUNCTION: SHH 0x10b9c0c0 // FUNCTION: SHH360 0x82e6b630
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9c220 // FUNCTION: SHH360 0x82e6a4d0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { if (c.nLastCameraID != c.ALX_OnBack_Death_CAM) { if (c.nLastCameraPath == 1) { c.nLastCameraPath = 0; } else { if (c.nLastCameraPath == 0) { c.nLastCameraPath = 1; } } } c.AnimCam_PreferLastPath(c.ALX_OnBack_Death_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10b9c240 // FUNCTION: SHH360 0x82e6a4d8


















	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9c330 // FUNCTION: SHH360 0x82e6a5c8
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b9c350 // FUNCTION: SHH360 0x82e6a5d8
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TFrameRangeCondition condition(71, 71, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.AnimCam_Stop(); }) // FUNCTION: SHH 0x10b9c370 // FUNCTION: SHH360 0x82e6a5e0


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Death, char_script_Human, TFrameRangeCondition condition(72, -1, -1), ) // FUNCTION: SHH 0x10b9c3b0 // FUNCTION: SHH360 0x82e6a640
SCRIPT_SEQUENCE_TICK(seq_OnBack_Death, char_script_Human) // FUNCTION: SHH 0x10b9c3d0 // FUNCTION: SHH360 0x82e6a648

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_Death) // FUNCTION: SHH360 0x82e6cd40





short sq_idx_OnFront_Death;
SCRIPT_SEQUENCE(seq_OnFront_Death, char_script_Human, "OnFront_Death", sq_idx_OnFront_Death) // FUNCTION: SHH 0x10b9c400 // FUNCTION: SHH360 0x82e6cd90

SCRIPT_SEQUENCE_INIT(seq_OnFront_Death) // FUNCTION: SHH 0x10b9c450 // FUNCTION: SHH360 0x82e6b788
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_d_onfront";

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_Death) // FUNCTION: SHH 0x10b9c480 // FUNCTION: SHH360 0x82e6b7b0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9c5e0 // FUNCTION: SHH360 0x82e6a650
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.bDoNotSetDeathAnimation = true; if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f) && c.nLastCameraID != c.ALX_OnFront_Death_CAM) { if (c.nLastCameraPath == 1) { c.nLastCameraPath = 0; } else { if (c.nLastCameraPath == 0) { c.nLastCameraPath = 1; } } c.AnimCam_PreferLastPath(c.ALX_OnFront_Death_CAM, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); }) // FUNCTION: SHH 0x10b9c600 // FUNCTION: SHH360 0x82e6a658
















	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9c6f0 // FUNCTION: SHH360 0x82e6a748
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b9c710 // FUNCTION: SHH360 0x82e6a758
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TFrameRangeCondition condition(71, 71, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.AnimCam_Stop(); }) // FUNCTION: SHH 0x10b9c730 // FUNCTION: SHH360 0x82e6a760


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Death, char_script_Human, TFrameRangeCondition condition(72, -1, -1), ) // FUNCTION: SHH 0x10b9c770 // FUNCTION: SHH360 0x82e6a7c0
SCRIPT_SEQUENCE_TICK(seq_OnFront_Death, char_script_Human) // FUNCTION: SHH 0x10b9c790 // FUNCTION: SHH360 0x82e6a7c8

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_Death) // FUNCTION: SHH360 0x82e6cdf8










short sq_idx_OnBack_Dead;
SCRIPT_SEQUENCE(seq_OnBack_Dead, char_script_Human, "OnBack_Dead", sq_idx_OnBack_Dead) // FUNCTION: SHH 0x10b9c7c0 // FUNCTION: SHH360 0x82e6ce48

SCRIPT_SEQUENCE_INIT(seq_OnBack_Dead) // FUNCTION: SHH 0x10b9c810 // FUNCTION: SHH360 0x82e6b908
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_Dead) // FUNCTION: SHH 0x10b9c840 // FUNCTION: SHH360 0x82e6b930
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9c9a0 // FUNCTION: SHH360 0x82e6a7d0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9c9c0 // FUNCTION: SHH360 0x82e6a7d8
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9c9e0 // FUNCTION: SHH360 0x82e6a7e8
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b9ca00 // FUNCTION: SHH360 0x82e6a7f8
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10b9ca20 // FUNCTION: SHH360 0x82e6a800
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10b9ca40 // FUNCTION: SHH360 0x82e6a808

SCRIPT_SEQUENCE_TICK(seq_OnBack_Dead, char_script_Human) // FUNCTION: SHH 0x10b9ca70 // FUNCTION: SHH360 0x82e6a820

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_Dead) // FUNCTION: SHH360 0x82e6ceb0



short sq_idx_OnFront_Dead;
SCRIPT_SEQUENCE(seq_OnFront_Dead, char_script_Human, "OnFront_Dead", sq_idx_OnFront_Dead) // FUNCTION: SHH 0x10b9caa0 // FUNCTION: SHH360 0x82e6cf00

SCRIPT_SEQUENCE_INIT(seq_OnFront_Dead) // FUNCTION: SHH 0x10b9caf0 // FUNCTION: SHH360 0x82e6ba80
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnFront";

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_Dead) // FUNCTION: SHH 0x10b9cb20 // FUNCTION: SHH360 0x82e6baa8
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9cc80 // FUNCTION: SHH360 0x82e6a828
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9cca0 // FUNCTION: SHH360 0x82e6a830
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9ccc0 // FUNCTION: SHH360 0x82e6a840
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b9cce0 // FUNCTION: SHH360 0x82e6a850
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 120), ) // FUNCTION: SHH 0x10b9cd00 // FUNCTION: SHH360 0x82e6a858
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_Dead, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Anim_SetSpeed(0.0f, 0);) // FUNCTION: SHH 0x10b9cd20 // FUNCTION: SHH360 0x82e6a860

SCRIPT_SEQUENCE_TICK(seq_OnFront_Dead, char_script_Human) // FUNCTION: SHH 0x10b9cd50 // FUNCTION: SHH360 0x82e6a878

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_Dead) // FUNCTION: SHH360 0x82e6cf68








short sq_idx_R_OnBack;
SCRIPT_SEQUENCE(seq_R_OnBack, char_script_Human, "R_OnBack", sq_idx_R_OnBack) // FUNCTION: SHH 0x10b9cd80 // FUNCTION: SHH360 0x82e6cfb8

SCRIPT_SEQUENCE_INIT(seq_R_OnBack) // FUNCTION: SHH 0x10b9cdd0 // FUNCTION: SHH360 0x82e6bbf8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_r_onback_v2";
	m_speed = 1.45f;

SCRIPT_SEQUENCE_EVENTS(seq_R_OnBack) // FUNCTION: SHH 0x10b9ce20 // FUNCTION: SHH360 0x82e6bc38
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9d040 // FUNCTION: SHH360 0x82e6a880
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9d060 // FUNCTION: SHH360 0x82e6a888

	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9d080 // FUNCTION: SHH360 0x82e6a898
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.AI_GetCharClass() == 11) { c.Blend(sq_idx_OnBack_GetUp, 0, 10, false); } else { c.Blend(sq_idx_OnBack_GetUp_Fast, 0, 10, false); }) // FUNCTION: SHH 0x10b9d0a0 // FUNCTION: SHH360 0x82e6a8a8





	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b9d0f0 // FUNCTION: SHH360 0x82e6a908
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { int iCameraPath = 0; if (c.Target_Distance(-1, 0.0f, 0.0f, 0.0f) >= 130.0) { iCameraPath = 2; } c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_OnBack_Death_CAM, iCameraPath, 0.0f, 0.0f, false, ITP_NONE, false); c.nLastCameraID = c.ALX_OnBack_Death_CAM; }) // FUNCTION: SHH 0x10b9d110 // FUNCTION: SHH360 0x82e6a910











	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(12, 40, -1), ) // FUNCTION: SHH 0x10b9d1d0 // FUNCTION: SHH360 0x82e6a9d8
	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(41, 41, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnBack_Death, 0, 10, false); }) // FUNCTION: SHH 0x10b9d1f0 // FUNCTION: SHH360 0x82e6a9e0





	SCRIPT_SEQUENCE_EVENT(seq_R_OnBack, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b9d240 // FUNCTION: SHH360 0x82e6aa48
SCRIPT_SEQUENCE_TICK(seq_R_OnBack, char_script_Human) // FUNCTION: SHH 0x10b9d260 // FUNCTION: SHH360 0x82e6aa50

SCRIPT_SEQUENCE_INSTANCE(seq_R_OnBack) // FUNCTION: SHH360 0x82e6d020



short sq_idx_R_OnFront;
SCRIPT_SEQUENCE(seq_R_OnFront, char_script_Human, "R_OnFront", sq_idx_R_OnFront) // FUNCTION: SHH 0x10b9d290 // FUNCTION: SHH360 0x82e6d070

SCRIPT_SEQUENCE_INIT(seq_R_OnFront) // FUNCTION: SHH 0x10b9d2e0 // FUNCTION: SHH360 0x82e6be38
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "alx_r_onfront_v2";

SCRIPT_SEQUENCE_EVENTS(seq_R_OnFront) // FUNCTION: SHH 0x10b9d320 // FUNCTION: SHH360 0x82e6be70
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9d540 // FUNCTION: SHH360 0x82e6aa58
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bDoNotSetDeathAnimation = true;) // FUNCTION: SHH 0x10b9d560 // FUNCTION: SHH360 0x82e6aa60

	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.bDoNotSetDeathAnimation = false;) // FUNCTION: SHH 0x10b9d580 // FUNCTION: SHH360 0x82e6aa70
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.AI_GetCharClass() == 11) { c.Blend(sq_idx_OnFront_GetUp, 0, 10, false); } else { c.Blend(sq_idx_OnFront_GetUp_Fast, 0, 10, false); }) // FUNCTION: SHH 0x10b9d5a0 // FUNCTION: SHH360 0x82e6aa80





	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10b9d5f0 // FUNCTION: SHH360 0x82e6aae0
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(11, 11, 0), if (c.GetCharacterClass(0) == 5 && !(c.Health_GetPoints() > 0.0f)) { c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ALX_OnFront_Death_CAM, 0, 0.0f, 0.0f, false, ITP_NONE, false); c.nLastCameraID = c.ALX_OnFront_Death_CAM; }) // FUNCTION: SHH 0x10b9d610 // FUNCTION: SHH360 0x82e6aae8







	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(11, 40, -1), ) // FUNCTION: SHH 0x10b9d690 // FUNCTION: SHH360 0x82e6ab68
	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(41, 41, 0), if (!(c.Health_GetPoints() > 0.0f)) { c.bDoNotSetDeathAnimation = false; c.Blend(sq_idx_OnFront_Death, 0, 10, false); }) // FUNCTION: SHH 0x10b9d6b0 // FUNCTION: SHH360 0x82e6ab70





	SCRIPT_SEQUENCE_EVENT(seq_R_OnFront, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b9d700 // FUNCTION: SHH360 0x82e6abd8
SCRIPT_SEQUENCE_TICK(seq_R_OnFront, char_script_Human) // FUNCTION: SHH 0x10b9d720 // FUNCTION: SHH360 0x82e6abe0

SCRIPT_SEQUENCE_INSTANCE(seq_R_OnFront) // FUNCTION: SHH360 0x82e6d0d8








short sq_idx_OnBack_GetUp_180;
SCRIPT_SEQUENCE(seq_OnBack_GetUp_180, char_script_Human, "OnBack_GetUp_180", sq_idx_OnBack_GetUp_180) // FUNCTION: SHH 0x10b9d750 // FUNCTION: SHH360 0x82e6d128

SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp_180) // FUNCTION: SHH 0x10b9d7a0 // FUNCTION: SHH360 0x82e6c070
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack_Recovery_180";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp_180) // FUNCTION: SHH 0x10b9d7d0 // FUNCTION: SHH360 0x82e6c098
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9d8b0 // FUNCTION: SHH360 0x82e6abe8
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_PlayPath(c.CAM_ALX_OnBack_Recovery_180, 0, 0.5f, 0.0f, false, ITP_LINEAR); }) // FUNCTION: SHH 0x10b9d8d0 // FUNCTION: SHH360 0x82e6abf0




	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9d940 // FUNCTION: SHH360 0x82e6ac78


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x10b9d970 // FUNCTION: SHH360 0x82e6ac88


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_180, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b9d990 // FUNCTION: SHH360 0x82e6ac90
SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp_180, char_script_Human) // FUNCTION: SHH 0x10b9d9b0 // FUNCTION: SHH360 0x82e6ac98

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp_180) // FUNCTION: SHH360 0x82e6d190




short sq_idx_OnBack_GetUp;
SCRIPT_SEQUENCE(seq_OnBack_GetUp, char_script_Human, "OnBack_GetUp", sq_idx_OnBack_GetUp) // FUNCTION: SHH 0x10b9d9e0 // FUNCTION: SHH360 0x82e6d1e0

SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp) // FUNCTION: SHH 0x10b9da30 // FUNCTION: SHH360 0x82e6c188
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack_Recovery";

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp) // FUNCTION: SHH 0x10b9da60 // FUNCTION: SHH360 0x82e6c1b0

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9dc30 // FUNCTION: SHH360 0x82e6aca0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(0.5f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9dc50 // FUNCTION: SHH360 0x82e6aca8







	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),

		c.ClearImmunity(0);

		c.rGetUp_AnimSpeed = 1.0f; c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b9dd00 // FUNCTION: SHH360 0x82e6ad88
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9dd50 // FUNCTION: SHH360 0x82e6ade0



	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(0, 54, -1), ) // FUNCTION: SHH 0x10b9dd80 // FUNCTION: SHH360 0x82e6adf0
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(55, 79, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9dda0 // FUNCTION: SHH360 0x82e6adf8

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(80, 80, 0),
		c.Melee_OfferDefenses();
		c.SetSqCat(14, false);) // FUNCTION: SHH 0x10b9ddd0 // FUNCTION: SHH360 0x82e6ae10
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp, char_script_Human, TFrameRangeCondition condition(81, -1, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9de10 // FUNCTION: SHH360 0x82e6ae60

SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp, char_script_Human) // FUNCTION: SHH 0x10b9de40 // FUNCTION: SHH360 0x82e6ae78
	int iSeqTick = c.Sequence_GetTick(0); if (iSeqTick >= 0 && iSeqTick < 58) { c.Melee_HandleGetUpSpeed(); } else { c.Anim_SetSpeed(1.1f, 0); }




SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp) // FUNCTION: SHH360 0x82e6d248



short sq_idx_OnFront_GetUp;
SCRIPT_SEQUENCE(seq_OnFront_GetUp, char_script_Human, "OnFront_GetUp", sq_idx_OnFront_GetUp) // FUNCTION: SHH 0x10b9dea0 // FUNCTION: SHH360 0x82e6d298

SCRIPT_SEQUENCE_INIT(seq_OnFront_GetUp) // FUNCTION: SHH 0x10b9def0 // FUNCTION: SHH360 0x82e6c368
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnFront_Recovery";

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_GetUp) // FUNCTION: SHH 0x10b9df20 // FUNCTION: SHH360 0x82e6c390
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9e0a0 // FUNCTION: SHH360 0x82e6aee8
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(2.0f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9e0c0 // FUNCTION: SHH360 0x82e6aef0







	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b9e170 // FUNCTION: SHH360 0x82e6afd0


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9e190 // FUNCTION: SHH360 0x82e6afe0


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(0, 77, -1), ) // FUNCTION: SHH 0x10b9e1c0 // FUNCTION: SHH360 0x82e6aff0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(78, 78, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10b9e1e0 // FUNCTION: SHH360 0x82e6aff8

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp, char_script_Human, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x10b9e210 // FUNCTION: SHH360 0x82e6b008
SCRIPT_SEQUENCE_TICK(seq_OnFront_GetUp, char_script_Human) // FUNCTION: SHH 0x10b9e230 // FUNCTION: SHH360 0x82e6b010

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_GetUp) // FUNCTION: SHH360 0x82e6d300




short sq_idx_OnBack_GetUp_Fast;
SCRIPT_SEQUENCE(seq_OnBack_GetUp_Fast, char_script_Human, "OnBack_GetUp_Fast", sq_idx_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10b9e260 // FUNCTION: SHH360 0x82e6d350

SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10b9e2b0 // FUNCTION: SHH360 0x82e6c500
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnBack_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp_Fast) // FUNCTION: SHH 0x10b9e2f0 // FUNCTION: SHH360 0x82e6c538
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9e470 // FUNCTION: SHH360 0x82e6b018
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(2.0f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9e490 // FUNCTION: SHH360 0x82e6b020







	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9e540 // FUNCTION: SHH360 0x82e6b100


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b9e570 // FUNCTION: SHH360 0x82e6b110


	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, 64, -1), ) // FUNCTION: SHH 0x10b9e590 // FUNCTION: SHH360 0x82e6b120
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(65, 65, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10b9e5b0 // FUNCTION: SHH360 0x82e6b128

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(66, -1, -1), ) // FUNCTION: SHH 0x10b9e5e0 // FUNCTION: SHH360 0x82e6b138
SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10b9e600 // FUNCTION: SHH360 0x82e6b140

SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp_Fast) // FUNCTION: SHH360 0x82e6d3b8



short sq_idx_OnFront_GetUp_Fast;
SCRIPT_SEQUENCE(seq_OnFront_GetUp_Fast, char_script_Human, "OnFront_GetUp_Fast", sq_idx_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10b9e630 // FUNCTION: SHH360 0x82e6d408

SCRIPT_SEQUENCE_INIT(seq_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10b9e680 // FUNCTION: SHH360 0x82e6c6a8
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_OnFront_Recovery";
	m_speed = 1.5f;

SCRIPT_SEQUENCE_EVENTS(seq_OnFront_GetUp_Fast) // FUNCTION: SHH 0x10b9e6c0 // FUNCTION: SHH360 0x82e6c6e0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9e840 // FUNCTION: SHH360 0x82e6b148
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID()) { if (c.InReactionForAmountOfTime(2.0f)) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } } if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStart, 1.0f); }) // FUNCTION: SHH 0x10b9e860 // FUNCTION: SHH360 0x82e6b150








	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9e910 // FUNCTION: SHH360 0x82e6b230


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b9e940 // FUNCTION: SHH360 0x82e6b240


	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10b9e960 // FUNCTION: SHH360 0x82e6b250
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(54, 54, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10b9e980 // FUNCTION: SHH360 0x82e6b258

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Fast, char_script_Human, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x10b9e9b0 // FUNCTION: SHH360 0x82e6b268
SCRIPT_SEQUENCE_TICK(seq_OnFront_GetUp_Fast, char_script_Human) // FUNCTION: SHH 0x10b9e9d0 // FUNCTION: SHH360 0x82e6b270

SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_GetUp_Fast) // FUNCTION: SHH360 0x82e6d470




short sq_idx_OnBack_GetUp_Handspring;
SCRIPT_SEQUENCE(seq_OnBack_GetUp_Handspring, char_script_Human, "OnBack_GetUp_Handspring", sq_idx_OnBack_GetUp_Handspring) // FUNCTION: SHH 0x10b9ea00 // FUNCTION: SHH360 0x82e6d4c0
SCRIPT_SEQUENCE_INIT(seq_OnBack_GetUp_Handspring) // FUNCTION: SHH 0x10b9ea50 // FUNCTION: SHH360 0x82e6c850
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnBack_Recovery_Fast";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_OnBack_GetUp_Handspring) // FUNCTION: SHH 0x10b9ea90 // FUNCTION: SHH360 0x82e6c888
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9ec20 // FUNCTION: SHH360 0x82e6b278
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9ec40 // FUNCTION: SHH360 0x82e6b280

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b9ec70 // FUNCTION: SHH360 0x82e6b290
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(48, 48, 0), c.SetSqCat(14, false);) // FUNCTION: SHH 0x10b9ec90 // FUNCTION: SHH360 0x82e6b298

	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(49, 76, -1), ) // FUNCTION: SHH 0x10b9ecc0 // FUNCTION: SHH360 0x82e6b2a8
	SCRIPT_SEQUENCE_EVENT(seq_OnBack_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(77, -1, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9ece0 // FUNCTION: SHH360 0x82e6b2b0
SCRIPT_SEQUENCE_TICK(seq_OnBack_GetUp_Handspring, char_script_Human) // FUNCTION: SHH 0x10b9ed10 // FUNCTION: SHH360 0x82e6b2c8
SCRIPT_SEQUENCE_INSTANCE(seq_OnBack_GetUp_Handspring) // FUNCTION: SHH360 0x82e6d528




short sq_idx_OnFront_GetUp_Handspring;
SCRIPT_SEQUENCE(seq_OnFront_GetUp_Handspring, char_script_Human, "OnFront_GetUp_Handspring", sq_idx_OnFront_GetUp_Handspring) // FUNCTION: SHH 0x10b9ed40 // FUNCTION: SHH360 0x82e6d578
SCRIPT_SEQUENCE_INIT(seq_OnFront_GetUp_Handspring) // FUNCTION: SHH 0x10b9ed90 // FUNCTION: SHH360 0x82e6ca10
	m_defaultCategory.Set(_sqcat_knockedfacedown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ALX_OnFront_Recovery_Fast";
	m_speed = 1.0f;
SCRIPT_SEQUENCE_EVENTS(seq_OnFront_GetUp_Handspring) // FUNCTION: SHH 0x10b9edd0 // FUNCTION: SHH360 0x82e6ca48
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b9ef60 // FUNCTION: SHH360 0x82e6b2d0
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b9ef80 // FUNCTION: SHH360 0x82e6b2d8

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(0, 56, -1), ) // FUNCTION: SHH 0x10b9efb0 // FUNCTION: SHH360 0x82e6b2e8
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(57, 57, 0), c.SetSqCat(17, false);) // FUNCTION: SHH 0x10b9efd0 // FUNCTION: SHH360 0x82e6b2f0

	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(58, 76, -1), ) // FUNCTION: SHH 0x10b9f000 // FUNCTION: SHH360 0x82e6b300
	SCRIPT_SEQUENCE_EVENT(seq_OnFront_GetUp_Handspring, char_script_Human, TFrameRangeCondition condition(77, -1, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b9f020 // FUNCTION: SHH360 0x82e6b308
SCRIPT_SEQUENCE_TICK(seq_OnFront_GetUp_Handspring, char_script_Human) // FUNCTION: SHH 0x10b9f050 // FUNCTION: SHH360 0x82e6b320
SCRIPT_SEQUENCE_INSTANCE(seq_OnFront_GetUp_Handspring) // FUNCTION: SHH360 0x82e6d5e0

// FUNCTION: SHH360 0x831e0ac0 static ??__Eseq_OnBack_Idle_inst@seq_OnBack_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0b38 static ??__Eseq_OnFront_Idle_inst@seq_OnFront_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0bb0 static ??__Eseq_OnBack_Death_inst@seq_OnBack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0c28 static ??__Eseq_OnFront_Death_inst@seq_OnFront_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0ca0 static ??__Eseq_OnBack_Dead_inst@seq_OnBack_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0d18 static ??__Eseq_OnFront_Dead_inst@seq_OnFront_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0d90 static ??__Eseq_R_OnBack_inst@seq_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0e08 static ??__Eseq_R_OnFront_inst@seq_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0e80 static ??__Eseq_OnBack_GetUp_180_inst@seq_OnBack_GetUp_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0ef8 static ??__Eseq_OnBack_GetUp_inst@seq_OnBack_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0f70 static ??__Eseq_OnFront_GetUp_inst@seq_OnFront_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0fe8 static ??__Eseq_OnBack_GetUp_Fast_inst@seq_OnBack_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1060 static ??__Eseq_OnFront_GetUp_Fast_inst@seq_OnFront_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e10d8 static ??__Eseq_OnBack_GetUp_Handspring_inst@seq_OnBack_GetUp_Handspring_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e1150 static ??__Eseq_OnFront_GetUp_Handspring_inst@seq_OnFront_GetUp_Handspring_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311300 static ??__Fseq_OnBack_Idle_inst@seq_OnBack_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311358 static ??__Fseq_OnFront_Idle_inst@seq_OnFront_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833113b0 static ??__Fseq_OnBack_Death_inst@seq_OnBack_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311408 static ??__Fseq_OnFront_Death_inst@seq_OnFront_Death_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311460 static ??__Fseq_OnBack_Dead_inst@seq_OnBack_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x833114b8 static ??__Fseq_OnFront_Dead_inst@seq_OnFront_Dead_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311510 static ??__Fseq_R_OnBack_inst@seq_R_OnBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311568 static ??__Fseq_R_OnFront_inst@seq_R_OnFront_namespace@@YAXXZ
// FUNCTION: SHH360 0x833115c0 static ??__Fseq_OnBack_GetUp_180_inst@seq_OnBack_GetUp_180_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311618 static ??__Fseq_OnBack_GetUp_inst@seq_OnBack_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311670 static ??__Fseq_OnFront_GetUp_inst@seq_OnFront_GetUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x833116c8 static ??__Fseq_OnBack_GetUp_Fast_inst@seq_OnBack_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311720 static ??__Fseq_OnFront_GetUp_Fast_inst@seq_OnFront_GetUp_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311778 static ??__Fseq_OnBack_GetUp_Handspring_inst@seq_OnBack_GetUp_Handspring_namespace@@YAXXZ
// FUNCTION: SHH360 0x833117d0 static ??__Fseq_OnFront_GetUp_Handspring_inst@seq_OnFront_GetUp_Handspring_namespace@@YAXXZ
