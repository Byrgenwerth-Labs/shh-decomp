// SHV_Feral_SeqGrapple.cpp
#include "SHV_FeralCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"










short sq_idx_Feral_ArmMaul_Takedown_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, "Feral_ArmMaul_Takedown_GA", sq_idx_Feral_ArmMaul_Takedown_GA) // FUNCTION: SHH 0x1096ac00 // FUNCTION: SHH360 0x82ce4438

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Takedown_GA) // FUNCTION: SHH 0x1096ac50 // FUNCTION: SHH360 0x82ce1cf8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_Pounce";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Takedown_GA) // FUNCTION: SHH 0x1096aca0 // FUNCTION: SHH360 0x82ce1d38
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096aec0 // FUNCTION: SHH360 0x82cdfc50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Pounce_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096aee0 // FUNCTION: SHH360 0x82cdfc58





	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x1096af40 // FUNCTION: SHH360 0x82cdfcc8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.DisplayButtonPressPrompt(true, -1);

		c.Blend(sq_idx_Feral_ArmMaul_Shake_GA, 0, 0, false);) // FUNCTION: SHH 0x1096af60 // FUNCTION: SHH360 0x82cdfcd8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x1096afa0 // FUNCTION: SHH360 0x82cdfd30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(5, 5, 0), ) // FUNCTION: SHH 0x1096afc0 // FUNCTION: SHH360 0x82cdfd38
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(6, 9, -1), ) // FUNCTION: SHH 0x1096afe0 // FUNCTION: SHH360 0x82cdfd40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x1096b000 // FUNCTION: SHH360 0x82cdfd48

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(11, 51, -1), ) // FUNCTION: SHH 0x1096b030 // FUNCTION: SHH360 0x82cdfd60
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Takedown_GA, char_script_Feral) // FUNCTION: SHH 0x1096b050 // FUNCTION: SHH360 0x82cdfd68

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Takedown_GA) // FUNCTION: SHH360 0x82ce36f8



short sq_idx_Feral_ArmMaul_Shake_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, "Feral_ArmMaul_Shake_GA", sq_idx_Feral_ArmMaul_Shake_GA) // FUNCTION: SHH 0x1096b080 // FUNCTION: SHH360 0x82ce3748

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shake_GA) // FUNCTION: SHH 0x1096b0d0 // FUNCTION: SHH360 0x82ce1f40
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_ArmMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shake_GA) // FUNCTION: SHH 0x1096b130 // FUNCTION: SHH360 0x82ce1f90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096b210 // FUNCTION: SHH360 0x82cdfd70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Target_Trans("Feral_ArmMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1096b230 // FUNCTION: SHH360 0x82cdfd78
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096b270 // FUNCTION: SHH360 0x82cdfdc8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(1, 53, -1), ) // FUNCTION: SHH 0x1096b2c0 // FUNCTION: SHH360 0x82cdfe18
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shake_GA, char_script_Feral) // FUNCTION: SHH 0x1096b2e0 // FUNCTION: SHH360 0x82cdfe20
	if (c.iButtonPressCounter >= 3) { c.Trans(sq_idx_Feral_ArmMaul_React_GA, 0, 0, 0.0f, false); } else { if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1) { c.Trans(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, 0.0f, false); } }








SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shake_GA) // FUNCTION: SHH360 0x82ce37b0



short sq_idx_Feral_ArmMaul_Shake2_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, "Feral_ArmMaul_Shake2_GA", sq_idx_Feral_ArmMaul_Shake2_GA) // FUNCTION: SHH 0x1096b380 // FUNCTION: SHH360 0x82ce3800

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shake2_GA) // FUNCTION: SHH 0x1096b3d0 // FUNCTION: SHH360 0x82ce2080
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shake2_GA) // FUNCTION: SHH 0x1096b420 // FUNCTION: SHH360 0x82ce20c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096b4e0 // FUNCTION: SHH360 0x82cdfec8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Target_Trans("Feral_ArmMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096b500 // FUNCTION: SHH360 0x82cdfed0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);) // FUNCTION: SHH 0x1096b570 // FUNCTION: SHH360 0x82cdff60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096b5a0 // FUNCTION: SHH360 0x82cdff80
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shake2_GA, char_script_Feral) // FUNCTION: SHH 0x1096b5c0 // FUNCTION: SHH360 0x82cdff88
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shake2_GA) // FUNCTION: SHH360 0x82ce3868



short sq_idx_Feral_ArmMaul_React_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_React_GA, char_script_Feral, "Feral_ArmMaul_React_GA", sq_idx_Feral_ArmMaul_React_GA) // FUNCTION: SHH 0x1096b630 // FUNCTION: SHH360 0x82ce38b8

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_React_GA) // FUNCTION: SHH 0x1096b680 // FUNCTION: SHH360 0x82ce2198
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_ShakeHit_React";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_React_GA) // FUNCTION: SHH 0x1096b6d0 // FUNCTION: SHH360 0x82ce21d8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096b830 // FUNCTION: SHH360 0x82ce0000
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_ShakeHit_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L")); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Knife_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Pipe_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Shotgun_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_ArmMaul_Knife_Hit_GR", 0, 0, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096b850 // FUNCTION: SHH360 0x82ce0008























	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter >= 8) { c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false); } else { if (c.iButtonPressCounter >= 3) { c.Blend(sq_idx_Feral_ArmMaul_React2_GA, 0, 0, false); } else { c.Blend(sq_idx_Feral_ArmMaul_Shake_GA, 0, 0, false); } }) // FUNCTION: SHH 0x1096bac0 // FUNCTION: SHH360 0x82ce0278







	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x1096bb30 // FUNCTION: SHH360 0x82ce02c8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TFrameRangeCondition condition(15, 15, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L"));) // FUNCTION: SHH 0x1096bb50 // FUNCTION: SHH360 0x82ce02d0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React_GA, char_script_Feral, TFrameRangeCondition condition(16, 43, -1), ) // FUNCTION: SHH 0x1096bc40 // FUNCTION: SHH360 0x82ce0360
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_React_GA, char_script_Feral) // FUNCTION: SHH 0x1096bc60 // FUNCTION: SHH360 0x82ce0368
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_React_GA) // FUNCTION: SHH360 0x82ce3920




short sq_idx_Feral_ArmMaul_React2_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_React2_GA, char_script_Feral, "Feral_ArmMaul_React2_GA", sq_idx_Feral_ArmMaul_React2_GA) // FUNCTION: SHH 0x1096bcd0 // FUNCTION: SHH360 0x82ce3970

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_React2_GA) // FUNCTION: SHH 0x1096bd20 // FUNCTION: SHH360 0x82ce2330
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_ShakeHit_React";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_React2_GA) // FUNCTION: SHH 0x1096bd70 // FUNCTION: SHH360 0x82ce2370
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096bed0 // FUNCTION: SHH360 0x82ce03e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_ShakeHit_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Knife_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Pipe_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Shotgun_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_ArmMaul_Knife_Hit2_GR", 0, 12, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096bef0 // FUNCTION: SHH360 0x82ce03e8






















	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter >= 6) { c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false); } else { if (c.iButtonPressCounter >= 3) { c.Blend(sq_idx_Feral_ArmMaul_React3_GA, 0, 0, false); } else { c.Blend(sq_idx_Feral_ArmMaul_Shake_GA, 0, 0, false); } }) // FUNCTION: SHH 0x1096c080 // FUNCTION: SHH360 0x82ce05e0







	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x1096c0f0 // FUNCTION: SHH360 0x82ce0630
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TFrameRangeCondition condition(15, 15, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L"));) // FUNCTION: SHH 0x1096c110 // FUNCTION: SHH360 0x82ce0638

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React2_GA, char_script_Feral, TFrameRangeCondition condition(16, 43, -1), ) // FUNCTION: SHH 0x1096c200 // FUNCTION: SHH360 0x82ce06c8
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_React2_GA, char_script_Feral) // FUNCTION: SHH 0x1096c220 // FUNCTION: SHH360 0x82ce06d0
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_React2_GA) // FUNCTION: SHH360 0x82ce39d8



short sq_idx_Feral_ArmMaul_React3_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_React3_GA, char_script_Feral, "Feral_ArmMaul_React3_GA", sq_idx_Feral_ArmMaul_React3_GA) // FUNCTION: SHH 0x1096c290 // FUNCTION: SHH360 0x82ce3a28

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_React3_GA) // FUNCTION: SHH 0x1096c2e0 // FUNCTION: SHH360 0x82ce24c8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_ShakeHit_React";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_React3_GA) // FUNCTION: SHH 0x1096c330 // FUNCTION: SHH360 0x82ce2508
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096c490 // FUNCTION: SHH360 0x82ce0748
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_ShakeHit_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L")); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Knife_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Pipe_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_ArmMaul_Shotgun_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_ArmMaul_Knife_Hit3_GR", 0, 12, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096c4b0 // FUNCTION: SHH360 0x82ce0750
























	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false);) // FUNCTION: SHH 0x1096c720 // FUNCTION: SHH360 0x82ce09c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x1096c760 // FUNCTION: SHH360 0x82ce0a10
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TFrameRangeCondition condition(15, 15, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("NeckStab"), TIDStringLiteral("pect_L"));) // FUNCTION: SHH 0x1096c780 // FUNCTION: SHH360 0x82ce0a18


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_React3_GA, char_script_Feral, TFrameRangeCondition condition(16, 43, -1), ) // FUNCTION: SHH 0x1096c870 // FUNCTION: SHH360 0x82ce0aa8
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_React3_GA, char_script_Feral) // FUNCTION: SHH 0x1096c890 // FUNCTION: SHH360 0x82ce0ab0
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_ArmMaul_Finisher_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_React3_GA) // FUNCTION: SHH360 0x82ce3a90



short sq_idx_Feral_ArmMaul_Knockoff_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, "Feral_ArmMaul_Knockoff_GA", sq_idx_Feral_ArmMaul_Knockoff_GA) // FUNCTION: SHH 0x1096c900 // FUNCTION: SHH360 0x82ce3ae0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knockoff_GA) // FUNCTION: SHH 0x1096c950 // FUNCTION: SHH360 0x82ce2660
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GA_FRL_ArmMaul_KnockOff";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knockoff_GA) // FUNCTION: SHH 0x1096c9b0 // FUNCTION: SHH360 0x82ce26b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096ca90 // FUNCTION: SHH360 0x82ce0b28
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_KnockOff_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.Target_Trans("Feral_ArmMaul_Knockoff_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x1096cab0 // FUNCTION: SHH360 0x82ce0b30






	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x1096cb50 // FUNCTION: SHH360 0x82ce0bf0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 0, false);) // FUNCTION: SHH 0x1096cb80 // FUNCTION: SHH360 0x82ce0c08
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096cbc0 // FUNCTION: SHH360 0x82ce0c58
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knockoff_GA, char_script_Feral) // FUNCTION: SHH 0x1096cbe0 // FUNCTION: SHH360 0x82ce0c60
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knockoff_GA) // FUNCTION: SHH360 0x82ce3b48



short sq_idx_Feral_ArmMaul_Finisher_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, "Feral_ArmMaul_Finisher_GA", sq_idx_Feral_ArmMaul_Finisher_GA) // FUNCTION: SHH 0x1096cc30 // FUNCTION: SHH360 0x82ce3b98

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Finisher_GA) // FUNCTION: SHH 0x1096cc80 // FUNCTION: SHH360 0x82ce27a0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_ArmMaul_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Finisher_GA) // FUNCTION: SHH 0x1096ccd0 // FUNCTION: SHH360 0x82ce27e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096ce30 // FUNCTION: SHH360 0x82ce0cb8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.Target_Trans("Feral_ArmMaul_Finisher_Knife_GR", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x1096ce50 // FUNCTION: SHH360 0x82ce0cc0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.RemoveBoundFromWorld(c.combatBound);

		c.Blend(sq_idx_Feral_ArmMaul_Death_Idle_GA, 0, 0, false);) // FUNCTION: SHH 0x1096cec0 // FUNCTION: SHH360 0x82ce0d60
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(0, 60, -1), ) // FUNCTION: SHH 0x1096cf00 // FUNCTION: SHH360 0x82ce0db0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(61, 61, 0), c.Grapple_Release();) // FUNCTION: SHH 0x1096cf20 // FUNCTION: SHH360 0x82ce0db8

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(62, 125, -1), ) // FUNCTION: SHH 0x1096cf40 // FUNCTION: SHH360 0x82ce0dc0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Finisher_GA, char_script_Feral) // FUNCTION: SHH 0x1096cf60 // FUNCTION: SHH360 0x82ce0dc8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Finisher_GA) // FUNCTION: SHH360 0x82ce3c00



short sq_idx_Feral_ArmMaul_Death_Idle_GA;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, "Feral_ArmMaul_Death_Idle_GA", sq_idx_Feral_ArmMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096cf90 // FUNCTION: SHH360 0x82ce3c50

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096cfe0 // FUNCTION: SHH360 0x82ce2938
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_ArmMaul_DeathIdle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096d020 // FUNCTION: SHH360 0x82ce2970
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096d100 // FUNCTION: SHH360 0x82ce0dd0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.combatBound);) // FUNCTION: SHH 0x1096d120 // FUNCTION: SHH360 0x82ce0dd8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_ArmMaul_DeathIdle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096d150 // FUNCTION: SHH360 0x82ce0de8

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(1, 69, -1), ) // FUNCTION: SHH 0x1096d1a0 // FUNCTION: SHH360 0x82ce0e38
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Death_Idle_GA, char_script_Feral) // FUNCTION: SHH 0x1096d1c0 // FUNCTION: SHH360 0x82ce0e40

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Death_Idle_GA) // FUNCTION: SHH360 0x82ce3cb8











short sq_idx_Feral_FaceMaul_Takedown_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, "Feral_FaceMaul_Takedown_GA", sq_idx_Feral_FaceMaul_Takedown_GA) // FUNCTION: SHH 0x1096d1f0 // FUNCTION: SHH360 0x82ce3d08

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_GA) // FUNCTION: SHH 0x1096d240 // FUNCTION: SHH360 0x82ce2a60
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_FrontMaul_Pounce";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_GA) // FUNCTION: SHH 0x1096d290 // FUNCTION: SHH360 0x82ce2aa0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096d350 // FUNCTION: SHH360 0x82ce0e48
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.nFinisherCameraPath = -1; c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Pounce_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x1096d370 // FUNCTION: SHH360 0x82ce0e50






	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.DisplayButtonPressPrompt(true, -1);

		c.Blend(sq_idx_Feral_FaceMaul_Shake_GA, 0, 0, false);) // FUNCTION: SHH 0x1096d3e0 // FUNCTION: SHH360 0x82ce0ec8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096d420 // FUNCTION: SHH360 0x82ce0f20
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_GA, char_script_Feral) // FUNCTION: SHH 0x1096d440 // FUNCTION: SHH360 0x82ce0f28
	if (c.iButtonPressCounter >= 8) { c.Blend(sq_idx_Feral_ArmMaul_Knockoff_GA, 0, 0, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_GA) // FUNCTION: SHH360 0x82ce3d70



short sq_idx_Feral_FaceMaul_Shake_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, "Feral_FaceMaul_Shake_GA", sq_idx_Feral_FaceMaul_Shake_GA) // FUNCTION: SHH 0x1096d490 // FUNCTION: SHH360 0x82ce3dc0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_GA) // FUNCTION: SHH 0x1096d4e0 // FUNCTION: SHH360 0x82ce2b78
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_FrontMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_GA) // FUNCTION: SHH 0x1096d540 // FUNCTION: SHH360 0x82ce2bc8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096d640 // FUNCTION: SHH360 0x82ce0f80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Shake_Pipe_GR", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Shake_Shotgun_GR", 0, 0, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_FaceMaul_Shake_Knife_GR", 0, 0, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096d660 // FUNCTION: SHH360 0x82ce0f88





















	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x1096d800 // FUNCTION: SHH360 0x82ce1190


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096d820 // FUNCTION: SHH360 0x82ce11a0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_GA, char_script_Feral, TFrameRangeCondition condition(1, 53, -1), ) // FUNCTION: SHH 0x1096d870 // FUNCTION: SHH360 0x82ce11f0
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_GA, char_script_Feral) // FUNCTION: SHH 0x1096d890 // FUNCTION: SHH360 0x82ce11f8
	if (c.iButtonPressCounter >= 5) { if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Knockoff_Knife_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Knockoff_Pipe_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Knockoff_Shotgun_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } else { c.Target_Trans("Feral_FaceMaul_Knockoff_Knife_GR", 5, 8, false, 0, 0.0f, false, 0); c.Trans(sq_idx_Feral_FaceMaul_Knockoff_GA, 5, 8, 0.0f, false); c.iButtonPressCounter = 0; } } } } else { if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1) { c.Blend(sq_idx_Feral_FaceMaul_Finisher_GA, 0, 0, false); } }






































SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_GA) // FUNCTION: SHH360 0x82ce3e28



short sq_idx_Feral_FaceMaul_Knockoff_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, "Feral_FaceMaul_Knockoff_GA", sq_idx_Feral_FaceMaul_Knockoff_GA) // FUNCTION: SHH 0x1096daf0 // FUNCTION: SHH360 0x82ce3e78

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_GA) // FUNCTION: SHH 0x1096db40 // FUNCTION: SHH360 0x82ce2cd0
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);


	m_animName = "GA_FRL_FrontMaul_KnockOff";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_GA) // FUNCTION: SHH 0x1096dba0 // FUNCTION: SHH360 0x82ce2d20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096dc80 // FUNCTION: SHH360 0x82ce14e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_KnockOff_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x1096dca0 // FUNCTION: SHH360 0x82ce14e8




	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x1096dd10 // FUNCTION: SHH360 0x82ce1568


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_FRL_RightSide_Recovery, 0, 0, false);) // FUNCTION: SHH 0x1096dd40 // FUNCTION: SHH360 0x82ce1580


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096dd70 // FUNCTION: SHH360 0x82ce15a0
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_GA, char_script_Feral) // FUNCTION: SHH 0x1096dd90 // FUNCTION: SHH360 0x82ce15a8
	c.Anim_Translate(true, false, true);
	c.Anim_Translate(true, false, false);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_GA) // FUNCTION: SHH360 0x82ce3ee0



short sq_idx_Feral_FaceMaul_Finisher_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, "Feral_FaceMaul_Finisher_GA", sq_idx_Feral_FaceMaul_Finisher_GA) // FUNCTION: SHH 0x1096dde0 // FUNCTION: SHH360 0x82ce3f30

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GA) // FUNCTION: SHH 0x1096de30 // FUNCTION: SHH360 0x82ce2e10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_FrontMaul_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GA) // FUNCTION: SHH 0x1096de80 // FUNCTION: SHH360 0x82ce2e50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096df60 // FUNCTION: SHH360 0x82ce1600
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false); if (c.Item_IsWeaponInHand(2, c.stalkTarget) || c.Item_IsWeaponInHand(8, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Knife", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(4, c.stalkTarget) || c.Item_IsWeaponInHand(5, c.stalkTarget) || c.Item_IsWeaponInHand(7, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Pipe", 0, 0, false, 0, 0.0f, false, 0); } else { if (c.Item_IsWeaponInHand(10, c.stalkTarget) || c.Item_IsWeaponInHand(9, c.stalkTarget)) { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Shotgun", 0, 0, false, 0, 0.0f, false, 0); } else { c.Target_Trans("Feral_FaceMaul_Finisher_GR_Knife", 0, 0, false, 0, 0.0f, false, 0); } } }) // FUNCTION: SHH 0x1096df80 // FUNCTION: SHH360 0x82ce1608





















	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GA, 0, 0, false);) // FUNCTION: SHH 0x1096e120 // FUNCTION: SHH360 0x82ce1808


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release();) // FUNCTION: SHH 0x1096e150 // FUNCTION: SHH360 0x82ce1828


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral, TFrameRangeCondition condition(0, 127, -1), ) // FUNCTION: SHH 0x1096e170 // FUNCTION: SHH360 0x82ce1830
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GA, char_script_Feral) // FUNCTION: SHH 0x1096e190 // FUNCTION: SHH360 0x82ce1838

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GA) // FUNCTION: SHH360 0x82ce3f98




short sq_idx_Feral_FaceMaul_Death_Idle_GA;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, "Feral_FaceMaul_Death_Idle_GA", sq_idx_Feral_FaceMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096e1c0 // FUNCTION: SHH360 0x82ce3fe8

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096e210 // FUNCTION: SHH360 0x82ce2f48
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_FrontMaul_DeathIdle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096e250 // FUNCTION: SHH360 0x82ce2f80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096e330 // FUNCTION: SHH360 0x82ce1840
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.combatBound);) // FUNCTION: SHH 0x1096e350 // FUNCTION: SHH360 0x82ce1848


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_FrontMaul_DeathIdle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096e380 // FUNCTION: SHH360 0x82ce1858

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(1, -1, -1), ) // FUNCTION: SHH 0x1096e3d0 // FUNCTION: SHH360 0x82ce18a8
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Death_Idle_GA, char_script_Feral) // FUNCTION: SHH 0x1096e3f0 // FUNCTION: SHH360 0x82ce18b0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Death_Idle_GA) // FUNCTION: SHH360 0x82ce4050












short sq_idx_Feral_Back_Takedown_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Takedown_GA, char_script_Feral, "Feral_Back_Takedown_GA", sq_idx_Feral_Back_Takedown_GA) // FUNCTION: SHH 0x1096e420 // FUNCTION: SHH360 0x82ce40a0

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Takedown_GA) // FUNCTION: SHH 0x1096e470 // FUNCTION: SHH360 0x82ce3070
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Pounce";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Takedown_GA) // FUNCTION: SHH 0x1096e4c0 // FUNCTION: SHH360 0x82ce30b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096e620 // FUNCTION: SHH360 0x82ce18b8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Pounce_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096e640 // FUNCTION: SHH360 0x82ce18c0




	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Back_Shake_GA, 0, 0, false);) // FUNCTION: SHH 0x1096e6a0 // FUNCTION: SHH360 0x82ce1928


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(0, 9, -1), ) // FUNCTION: SHH 0x1096e6d0 // FUNCTION: SHH360 0x82ce1948
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(10, 10, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x1096e6f0 // FUNCTION: SHH360 0x82ce1950

	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GA, char_script_Feral, TFrameRangeCondition condition(11, -1, -1), ) // FUNCTION: SHH 0x1096e720 // FUNCTION: SHH360 0x82ce1968
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Takedown_GA, char_script_Feral) // FUNCTION: SHH 0x1096e740 // FUNCTION: SHH360 0x82ce1970

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Takedown_GA) // FUNCTION: SHH360 0x82ce4108




short sq_idx_Feral_Back_Shake_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Shake_GA, char_script_Feral, "Feral_Back_Shake_GA", sq_idx_Feral_Back_Shake_GA) // FUNCTION: SHH 0x1096e770 // FUNCTION: SHH360 0x82ce4158

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Shake_GA) // FUNCTION: SHH 0x1096e7c0 // FUNCTION: SHH360 0x82ce3208
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Shake";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Shake_GA) // FUNCTION: SHH 0x1096e810 // FUNCTION: SHH360 0x82ce3248
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096e8d0 // FUNCTION: SHH360 0x82ce1978
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Target_Trans("Feral_Back_Shake_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Shake_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096e8f0 // FUNCTION: SHH360 0x82ce1980



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_Back_Dismount_GA, 0, 0, false);) // FUNCTION: SHH 0x1096e960 // FUNCTION: SHH360 0x82ce1a10


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096e990 // FUNCTION: SHH360 0x82ce1a30
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Shake_GA, char_script_Feral) // FUNCTION: SHH 0x1096e9b0 // FUNCTION: SHH360 0x82ce1a38
	if (c.TargetHealth_GetPoints(c.stalkTarget) <= 1.0f && c.GetCharacterClass(c.stalkTarget) == 1)
	{
		c.Blend(sq_idx_Feral_Back_Finish_GA, 0, 0, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Shake_GA) // FUNCTION: SHH360 0x82ce41c0



short sq_idx_Feral_Back_Dismount_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Dismount_GA, char_script_Feral, "Feral_Back_Dismount_GA", sq_idx_Feral_Back_Dismount_GA) // FUNCTION: SHH 0x1096ea20 // FUNCTION: SHH360 0x82ce4210

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Dismount_GA) // FUNCTION: SHH 0x1096ea70 // FUNCTION: SHH360 0x82ce3320
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Dismount";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Dismount_GA) // FUNCTION: SHH 0x1096eac0 // FUNCTION: SHH360 0x82ce3360
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096ec20 // FUNCTION: SHH360 0x82ce1ab0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Target_Trans("Feral_Back_Dismount_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Dismount_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096ec40 // FUNCTION: SHH360 0x82ce1ab8



	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1096ecb0 // FUNCTION: SHH360 0x82ce1b48
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TFrameRangeCondition condition(0, 51, -1), ) // FUNCTION: SHH 0x1096ece0 // FUNCTION: SHH360 0x82ce1b88
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TFrameRangeCondition condition(52, 52, 0), ) // FUNCTION: SHH 0x1096ed00 // FUNCTION: SHH360 0x82ce1b90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GA, char_script_Feral, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x1096ed20 // FUNCTION: SHH360 0x82ce1b98
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Dismount_GA, char_script_Feral) // FUNCTION: SHH 0x1096ed40 // FUNCTION: SHH360 0x82ce1ba0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Dismount_GA) // FUNCTION: SHH360 0x82ce4278



short sq_idx_Feral_Back_Finish_GA;
SCRIPT_SEQUENCE(seq_Feral_Back_Finish_GA, char_script_Feral, "Feral_Back_Finish_GA", sq_idx_Feral_Back_Finish_GA) // FUNCTION: SHH 0x1096ed70 // FUNCTION: SHH360 0x82ce42c8

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Finish_GA) // FUNCTION: SHH 0x1096edc0 // FUNCTION: SHH360 0x82ce34b8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);

	m_animName = "GA_FRL_BackMaul_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Finish_GA) // FUNCTION: SHH 0x1096ee10 // FUNCTION: SHH360 0x82ce34f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096eed0 // FUNCTION: SHH360 0x82ce1ba8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false); c.Target_Trans("Feral_Back_Finisher_GR", 0, 0, false, 0, 0.0f, false, 0); c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_Finisher_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096eef0 // FUNCTION: SHH360 0x82ce1bb0




#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_BackMaul_Death_Idle_GA, 0, 0, false);) // FUNCTION: SHH360 0x82ce1c50
#else
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Grapple_Release(); c.Blend(sq_idx_Feral_BackMaul_Death_Idle_GA, 0, 0, false);) // FUNCTION: SHH 0x1096ef60
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finish_GA, char_script_Feral, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1096efa0 // FUNCTION: SHH360 0x82ce1c70
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Finish_GA, char_script_Feral) // FUNCTION: SHH 0x1096efc0 // FUNCTION: SHH360 0x82ce1c78
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Finish_GA) // FUNCTION: SHH360 0x82ce4330


short sq_idx_Feral_BackMaul_Death_Idle_GA;
SCRIPT_SEQUENCE(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, "Feral_BackMaul_Death_Idle_GA", sq_idx_Feral_BackMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096eff0 // FUNCTION: SHH360 0x82ce4380

SCRIPT_SEQUENCE_INIT(seq_Feral_BackMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096f040 // FUNCTION: SHH360 0x82ce35d0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "GA_FRL_BackMaul_DeathIdle";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Feral_BackMaul_Death_Idle_GA) // FUNCTION: SHH 0x1096f080 // FUNCTION: SHH360 0x82ce3608
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TDummyCondition condition, ) // FUNCTION: SHH 0x1096f160 // FUNCTION: SHH360 0x82ce1c80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TAnimEventCondition condition(TAnimEventCondition::Enter), c.RemoveBoundFromWorld(c.combatBound);) // FUNCTION: SHH 0x1096f180 // FUNCTION: SHH360 0x82ce1c88


	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(0, 0, 0), c.nLastCameraPath = c.AnimCam_RandomPlay(c.GA_FRL_BackMaul_DeathIdle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x1096f1b0 // FUNCTION: SHH360 0x82ce1c98

	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral, TFrameRangeCondition condition(1, -1, -1), ) // FUNCTION: SHH 0x1096f200 // FUNCTION: SHH360 0x82ce1ce8
SCRIPT_SEQUENCE_TICK(seq_Feral_BackMaul_Death_Idle_GA, char_script_Feral) // FUNCTION: SHH 0x1096f220 // FUNCTION: SHH360 0x82ce1cf0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_BackMaul_Death_Idle_GA) // FUNCTION: SHH360 0x82ce43e8

// FUNCTION: SHH360 0x831b1c90 static ??__Eseq_Feral_ArmMaul_Takedown_GA_inst@seq_Feral_ArmMaul_Takedown_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1d08 static ??__Eseq_Feral_ArmMaul_Shake_GA_inst@seq_Feral_ArmMaul_Shake_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1d80 static ??__Eseq_Feral_ArmMaul_Shake2_GA_inst@seq_Feral_ArmMaul_Shake2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1df8 static ??__Eseq_Feral_ArmMaul_React_GA_inst@seq_Feral_ArmMaul_React_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1e70 static ??__Eseq_Feral_ArmMaul_React2_GA_inst@seq_Feral_ArmMaul_React2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1ee8 static ??__Eseq_Feral_ArmMaul_React3_GA_inst@seq_Feral_ArmMaul_React3_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1f60 static ??__Eseq_Feral_ArmMaul_Knockoff_GA_inst@seq_Feral_ArmMaul_Knockoff_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b1fd8 static ??__Eseq_Feral_ArmMaul_Finisher_GA_inst@seq_Feral_ArmMaul_Finisher_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2050 static ??__Eseq_Feral_ArmMaul_Death_Idle_GA_inst@seq_Feral_ArmMaul_Death_Idle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b20c8 static ??__Eseq_Feral_FaceMaul_Takedown_GA_inst@seq_Feral_FaceMaul_Takedown_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2140 static ??__Eseq_Feral_FaceMaul_Shake_GA_inst@seq_Feral_FaceMaul_Shake_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b21b8 static ??__Eseq_Feral_FaceMaul_Knockoff_GA_inst@seq_Feral_FaceMaul_Knockoff_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2230 static ??__Eseq_Feral_FaceMaul_Finisher_GA_inst@seq_Feral_FaceMaul_Finisher_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b22a8 static ??__Eseq_Feral_FaceMaul_Death_Idle_GA_inst@seq_Feral_FaceMaul_Death_Idle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2320 static ??__Eseq_Feral_Back_Takedown_GA_inst@seq_Feral_Back_Takedown_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2398 static ??__Eseq_Feral_Back_Shake_GA_inst@seq_Feral_Back_Shake_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2410 static ??__Eseq_Feral_Back_Dismount_GA_inst@seq_Feral_Back_Dismount_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2488 static ??__Eseq_Feral_Back_Finish_GA_inst@seq_Feral_Back_Finish_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b2500 static ??__Eseq_Feral_BackMaul_Death_Idle_GA_inst@seq_Feral_BackMaul_Death_Idle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eeec0 static ??__Fseq_Feral_ArmMaul_Takedown_GA_inst@seq_Feral_ArmMaul_Takedown_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eef18 static ??__Fseq_Feral_ArmMaul_Shake_GA_inst@seq_Feral_ArmMaul_Shake_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eef70 static ??__Fseq_Feral_ArmMaul_Shake2_GA_inst@seq_Feral_ArmMaul_Shake2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eefc8 static ??__Fseq_Feral_ArmMaul_React_GA_inst@seq_Feral_ArmMaul_React_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef020 static ??__Fseq_Feral_ArmMaul_React2_GA_inst@seq_Feral_ArmMaul_React2_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef078 static ??__Fseq_Feral_ArmMaul_React3_GA_inst@seq_Feral_ArmMaul_React3_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef0d0 static ??__Fseq_Feral_ArmMaul_Knockoff_GA_inst@seq_Feral_ArmMaul_Knockoff_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef128 static ??__Fseq_Feral_ArmMaul_Finisher_GA_inst@seq_Feral_ArmMaul_Finisher_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef180 static ??__Fseq_Feral_ArmMaul_Death_Idle_GA_inst@seq_Feral_ArmMaul_Death_Idle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef1d8 static ??__Fseq_Feral_FaceMaul_Takedown_GA_inst@seq_Feral_FaceMaul_Takedown_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef230 static ??__Fseq_Feral_FaceMaul_Shake_GA_inst@seq_Feral_FaceMaul_Shake_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef288 static ??__Fseq_Feral_FaceMaul_Knockoff_GA_inst@seq_Feral_FaceMaul_Knockoff_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef2e0 static ??__Fseq_Feral_FaceMaul_Finisher_GA_inst@seq_Feral_FaceMaul_Finisher_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef338 static ??__Fseq_Feral_FaceMaul_Death_Idle_GA_inst@seq_Feral_FaceMaul_Death_Idle_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef390 static ??__Fseq_Feral_Back_Takedown_GA_inst@seq_Feral_Back_Takedown_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef3e8 static ??__Fseq_Feral_Back_Shake_GA_inst@seq_Feral_Back_Shake_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef440 static ??__Fseq_Feral_Back_Dismount_GA_inst@seq_Feral_Back_Dismount_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef498 static ??__Fseq_Feral_Back_Finish_GA_inst@seq_Feral_Back_Finish_GA_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ef4f0 static ??__Fseq_Feral_BackMaul_Death_Idle_GA_inst@seq_Feral_BackMaul_Death_Idle_GA_namespace@@YAXXZ
