// SHV_Alex_SeqGrappleReact.cpp
#include "SHV_AlexCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"


short sq_idx_BloodBoss_Quad_CeilingGrab_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, "BloodBoss_Quad_CeilingGrab_GR", sq_idx_BloodBoss_Quad_CeilingGrab_GR) // FUNCTION: SHH 0x108f1ff0 // FUNCTION: SHH360 0x82c88d60

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_CeilingGrab_GR) // FUNCTION: SHH 0x108f2040 // FUNCTION: SHH360 0x82c88dc8
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_BB_Struggle_Into";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_CeilingGrab_GR) // FUNCTION: SHH 0x108f20e0 // FUNCTION: SHH360 0x82c87410
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f21a0 // FUNCTION: SHH360 0x82c861d8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.05f);) // FUNCTION: SHH 0x108f21c0 // FUNCTION: SHH360 0x82c861e0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iGrappleTimer = (int)TGO::GetTotalElapsedGameTime(); c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x108f2200 // FUNCTION: SHH360 0x82c861f8





	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f2240 // FUNCTION: SHH360 0x82c86250
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_CeilingGrab_GR, char_script_Alex) // FUNCTION: SHH 0x108f2260 // FUNCTION: SHH360 0x82c86258

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_CeilingGrab_GR) // FUNCTION: SHH360 0x82c883b8
short sq_idx_BloodBoss_Quad_Struggle_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, "BloodBoss_Quad_Struggle_GR", sq_idx_BloodBoss_Quad_Struggle_GR) // FUNCTION: SHH 0x108f2290 // FUNCTION: SHH360 0x82c88408

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_Struggle_GR) // FUNCTION: SHH 0x108f22e0 // FUNCTION: SHH360 0x82c88e48
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_speed = 0.6f;
	m_animName = "GR_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_Struggle_GR) // FUNCTION: SHH 0x108f2390 // FUNCTION: SHH360 0x82c874e8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f2450 // FUNCTION: SHH360 0x82c86260
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f2470 // FUNCTION: SHH360 0x82c86268


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f2490 // FUNCTION: SHH360 0x82c86278


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f24b0 // FUNCTION: SHH360 0x82c86288
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_Struggle_GR, char_script_Alex) // FUNCTION: SHH 0x108f24d0 // FUNCTION: SHH360 0x82c86290
	float t = TGO::GetTotalElapsedGameTime();
	if (t - c.iGrappleTimer < 2.7f)
		return;
	if (c.gbCommand_WasOn(5, 2, 0, 2))
		c.iButtonPressCounter++;
	float rSpeed = c.Anim_GetSpeed(0) + 0.03f;
	if (c.iButtonPressCounter > 0)
		rSpeed -= 0.15f;
	if (rSpeed < 0.3f)
		rSpeed = 0.3f;
	else if (rSpeed > 1.0f)
		rSpeed = 1.0f;
	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);
	c.iButtonPressCounter = 0;















SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_Struggle_GR) // FUNCTION: SHH360 0x82c88470
short sq_idx_BloodBoss_Quad_ReverseStruggle_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, "BloodBoss_Quad_ReverseStruggle_GR", sq_idx_BloodBoss_Quad_ReverseStruggle_GR) // FUNCTION: SHH 0x108f25f0 // FUNCTION: SHH360 0x82c884c0

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_ReverseStruggle_GR) // FUNCTION: SHH 0x108f2640 // FUNCTION: SHH360 0x82c88ed0
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_speed = 0.6f;
	m_animName = "GR_BB_OnTopStruggle";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_ReverseStruggle_GR) // FUNCTION: SHH 0x108f26f0 // FUNCTION: SHH360 0x82c875c0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f27b0 // FUNCTION: SHH360 0x82c863a8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f27d0 // FUNCTION: SHH360 0x82c863b0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f27f0 // FUNCTION: SHH360 0x82c863c0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x108f2810 // FUNCTION: SHH360 0x82c863d0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_ReverseStruggle_GR, char_script_Alex) // FUNCTION: SHH 0x108f2830 // FUNCTION: SHH360 0x82c863d8
	if (c.gbCommand_WasOn(5, 0, 0, 2))
		c.iButtonPressCounter++;
	float rSpeed = c.Anim_GetSpeed(0) - 0.03f;
	if (c.iButtonPressCounter > 0)
	{
		float rPerc = (float)(c.Sequence_GetTick(0) / c.Sequence_GetLength(0));
		if (rPerc < 0.4f)
			rPerc = 0.4f;
		rSpeed += rPerc * 0.2f;
	}
	if (rSpeed < 0.3f)
		rSpeed = 0.3f;
	else if (rSpeed > 1.0f)
		rSpeed = 1.0f;
	if (rSpeed >= 0.0f)
		c.Anim_SetSpeed(rSpeed, 0);
	c.iButtonPressCounter = 0;












SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_ReverseStruggle_GR) // FUNCTION: SHH360 0x82c88528
short sq_idx_BloodBoss_Quad_StruggleFail_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, "BloodBoss_Quad_StruggleFail_GR", sq_idx_BloodBoss_Quad_StruggleFail_GR) // FUNCTION: SHH 0x108f2970 // FUNCTION: SHH360 0x82c88578

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleFail_GR) // FUNCTION: SHH 0x108f29c0 // FUNCTION: SHH360 0x82c88f58
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_BB_Struggle_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleFail_GR) // FUNCTION: SHH 0x108f2a60 // FUNCTION: SHH360 0x82c87698
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f2c70 // FUNCTION: SHH360 0x82c86510
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Decapitate"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x108f2c90 // FUNCTION: SHH360 0x82c86518


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x108f2d80 // FUNCTION: SHH360 0x82c865a8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(0, 50, -1), ) // FUNCTION: SHH 0x108f2da0 // FUNCTION: SHH360 0x82c865b8
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(51, 51, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckBloodSpurt"), TIDStringLiteral("bind_neck2"));) // FUNCTION: SHH 0x108f2dc0 // FUNCTION: SHH360 0x82c865c0

	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(52, 67, -1), ) // FUNCTION: SHH 0x108f2eb0 // FUNCTION: SHH360 0x82c86650
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(68, 68, 0), int iCostumeIndex = c.GetAlexCostumeIndex(); switch (iCostumeIndex) { case 0: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Dismember"), TIDStringLiteral("bind_head")); break; case 1: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("YoungAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 2: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("SheriffAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 3: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("TruckerAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 4: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NurseAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 5: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("OrderAlex_Dismember"), TIDStringLiteral("bind_head")); break; case 6: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PyramidHeadAlex_Dismember"), TIDStringLiteral("bind_head")); break; default: GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Dismember"), TIDStringLiteral("bind_head")); break; }) // FUNCTION: SHH 0x108f2ed0 // FUNCTION: SHH360 0x82c86658































	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex, TFrameRangeCondition condition(69, -1, -1), ) // FUNCTION: SHH 0x108f3690 // FUNCTION: SHH360 0x82c86ab0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleFail_GR, char_script_Alex) // FUNCTION: SHH 0x108f36b0 // FUNCTION: SHH360 0x82c86ab8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleFail_GR) // FUNCTION: SHH360 0x82c885e0
short sq_idx_BloodBoss_Quad_StruggleSucceed_GR;
SCRIPT_SEQUENCE(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, "BloodBoss_Quad_StruggleSucceed_GR", sq_idx_BloodBoss_Quad_StruggleSucceed_GR) // FUNCTION: SHH 0x108f36e0 // FUNCTION: SHH360 0x82c88630

SCRIPT_SEQUENCE_INIT(seq_BloodBoss_Quad_StruggleSucceed_GR) // FUNCTION: SHH 0x108f3730 // FUNCTION: SHH360 0x82c88fd8
	m_ScriptBinds.Add(TString("charBloodBoss"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_BB_Struggle_Suc";

SCRIPT_SEQUENCE_EVENTS(seq_BloodBoss_Quad_StruggleSucceed_GR) // FUNCTION: SHH 0x108f37d0 // FUNCTION: SHH360 0x82c87880
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f3890 // FUNCTION: SHH360 0x82c86ac0
	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AnimCam_Stop();) // FUNCTION: SHH 0x108f38b0 // FUNCTION: SHH360 0x82c86ac8


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f38d0 // FUNCTION: SHH360 0x82c86ad0


	SCRIPT_SEQUENCE_EVENT(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex, TFrameRangeCondition condition(0, 95, -1), ) // FUNCTION: SHH 0x108f3900 // FUNCTION: SHH360 0x82c86ae0
SCRIPT_SEQUENCE_TICK(seq_BloodBoss_Quad_StruggleSucceed_GR, char_script_Alex) // FUNCTION: SHH 0x108f3920 // FUNCTION: SHH360 0x82c86ae8

SCRIPT_SEQUENCE_INSTANCE(seq_BloodBoss_Quad_StruggleSucceed_GR) // FUNCTION: SHH360 0x82c88698



short sq_idx_GR_Asph_Grapple;
SCRIPT_SEQUENCE(seq_GR_Asph_Grapple, char_script_Alex, "GR_Asph_Grapple", sq_idx_GR_Asph_Grapple) // FUNCTION: SHH 0x108f3950 // FUNCTION: SHH360 0x82c886e8

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_Grapple) // FUNCTION: SHH 0x108f39a0 // FUNCTION: SHH360 0x82c89058
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug";

SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_Grapple) // FUNCTION: SHH 0x108f3a50 // FUNCTION: SHH360 0x82c87960
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f3b10 // FUNCTION: SHH360 0x82c86af0
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f3b30 // FUNCTION: SHH360 0x82c86af8


	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Trans(sq_idx_GR_Asph_GrappleP2, 0, 0, 0.0f, false);

		c.Target_Trans("GA_Asph_GrappleP2", 0, 0, false, 0, 0.0f, false, 0);) SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Grapple, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f3b50 // FUNCTION: SHH 0x108f3bb0 // FUNCTION: SHH360 0x82c86b08 // FUNCTION: SHH360 0x82c86b90
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_Grapple, char_script_Alex) // FUNCTION: SHH 0x108f3bd0 // FUNCTION: SHH360 0x82c86b98
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_Grapple) // FUNCTION: SHH360 0x82c88750



short sq_idx_GR_Asph_GrappleP2;
SCRIPT_SEQUENCE(seq_GR_Asph_GrappleP2, char_script_Alex, "GR_Asph_GrappleP2", sq_idx_GR_Asph_GrappleP2) // FUNCTION: SHH 0x108f3c30 // FUNCTION: SHH360 0x82c887a0

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_GrappleP2) // FUNCTION: SHH 0x108f3c80 // FUNCTION: SHH360 0x82c890e0
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug_P2";


SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_GrappleP2) // FUNCTION: SHH 0x108f3d30 // FUNCTION: SHH360 0x82c87a38
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f3e10 // FUNCTION: SHH360 0x82c86c00
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x108f3e30 // FUNCTION: SHH360 0x82c86c08

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x108f3e60 // FUNCTION: SHH360 0x82c86c18

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 7) { c.Trans(sq_idx_GR_Asph_Strug_Win, 0, 0, 0.0f, false); c.Target_Trans("GA_Asph_Strug_Win", 0, 0, false, 0, 0.0f, false, 0); } else { c.Trans(sq_idx_GR_Asph_Strug_Lose, 0, 0, 0.0f, false); c.Target_Trans("GA_Asph_Strug_Lose", 0, 0, false, 0, 0.0f, false, 0); }) // FUNCTION: SHH 0x108f3e90 // FUNCTION: SHH360 0x82c86c28











	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_GrappleP2, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f3f30 // FUNCTION: SHH360 0x82c86d00
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_GrappleP2, char_script_Alex) // FUNCTION: SHH 0x108f3f50 // FUNCTION: SHH360 0x82c86d08
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_GrappleP2) // FUNCTION: SHH360 0x82c88808




short sq_idx_GR_Asph_Strug_Win;
SCRIPT_SEQUENCE(seq_GR_Asph_Strug_Win, char_script_Alex, "GR_Asph_Strug_Win", sq_idx_GR_Asph_Strug_Win) // FUNCTION: SHH 0x108f3fb0 // FUNCTION: SHH360 0x82c88858

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_Strug_Win) // FUNCTION: SHH 0x108f4000 // FUNCTION: SHH360 0x82c89168
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug_Win";


SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_Strug_Win) // FUNCTION: SHH 0x108f40b0 // FUNCTION: SHH360 0x82c87b28
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f4230 // FUNCTION: SHH360 0x82c86d70
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x108f4250 // FUNCTION: SHH360 0x82c86d78

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x108f4280 // FUNCTION: SHH360 0x82c86d88


	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f42b0 // FUNCTION: SHH360 0x82c86d98
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TFrameRangeCondition condition(0, 28, -1), ) // FUNCTION: SHH 0x108f42e0 // FUNCTION: SHH360 0x82c86dd8
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TFrameRangeCondition condition(29, 29, 0), c.BlendFromCommittedState(-1, -1); c.Phys_ScaleMyGravity(1.0f); c.Grapple_Release();) // FUNCTION: SHH 0x108f4300 // FUNCTION: SHH360 0x82c86de0




	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Win, char_script_Alex, TFrameRangeCondition condition(30, -1, -1), ) // FUNCTION: SHH 0x108f4340 // FUNCTION: SHH360 0x82c86e30
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_Strug_Win, char_script_Alex) // FUNCTION: SHH 0x108f4360 // FUNCTION: SHH360 0x82c86e38
SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_Strug_Win) // FUNCTION: SHH360 0x82c888c0



short sq_idx_GR_Asph_Strug_Lose;
SCRIPT_SEQUENCE(seq_GR_Asph_Strug_Lose, char_script_Alex, "GR_Asph_Strug_Lose", sq_idx_GR_Asph_Strug_Lose) // FUNCTION: SHH 0x108f4390 // FUNCTION: SHH360 0x82c88910

SCRIPT_SEQUENCE_INIT(seq_GR_Asph_Strug_Lose) // FUNCTION: SHH 0x108f43e0 // FUNCTION: SHH360 0x82c891f0
	m_ScriptBinds.Add(TString("charAsphyxia"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_suspended);
	m_animName = "GR_Asph_Strug_Lose";


SCRIPT_SEQUENCE_EVENTS(seq_GR_Asph_Strug_Lose) // FUNCTION: SHH 0x108f4490 // FUNCTION: SHH360 0x82c87c98
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f4610 // FUNCTION: SHH360 0x82c86e40
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Phys_ScaleMyGravity(0.0f);) // FUNCTION: SHH 0x108f4630 // FUNCTION: SHH360 0x82c86e48

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Phys_ScaleMyGravity(1.0f);) // FUNCTION: SHH 0x108f4660 // FUNCTION: SHH360 0x82c86e58

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x108f4690 // FUNCTION: SHH360 0x82c86e68
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x108f46c0 // FUNCTION: SHH360 0x82c86ea8
	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TFrameRangeCondition condition(30, 30, 0), c.Health_SetAmount(1.0f);) // FUNCTION: SHH 0x108f46e0 // FUNCTION: SHH360 0x82c86eb0

	SCRIPT_SEQUENCE_EVENT(seq_GR_Asph_Strug_Lose, char_script_Alex, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x108f4710 // FUNCTION: SHH360 0x82c86ec0
SCRIPT_SEQUENCE_TICK(seq_GR_Asph_Strug_Lose, char_script_Alex) // FUNCTION: SHH 0x108f4730 // FUNCTION: SHH360 0x82c86ec8
SCRIPT_SEQUENCE_INSTANCE(seq_GR_Asph_Strug_Lose) // FUNCTION: SHH360 0x82c88978





short sq_idx_GA_Sepul_GrappleLift;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleLift, char_script_Alex, "GA_Sepul_GrappleLift", sq_idx_GA_Sepul_GrappleLift) // FUNCTION: SHH 0x108f4760 // FUNCTION: SHH360 0x82c889c8

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleLift) // FUNCTION: SHH 0x108f47b0 // FUNCTION: SHH360 0x82c89278
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_SP_GrappleLift";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleLift) // FUNCTION: SHH 0x108f4850 // FUNCTION: SHH360 0x82c87e08
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f49b0 // FUNCTION: SHH360 0x82c86ed0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), c.TriggerCamera("Navigation", true, false); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x108f49d0 // FUNCTION: SHH360 0x82c86ed8



	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Trans(sq_idx_GA_Sepul_GrappleStruggleLoop, 0, 0, 0.0f, false);

		c.Target_Trans("GR_Sepul_GrappleStruggleLoop", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x108f4a10 // FUNCTION: SHH360 0x82c86f18
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TFrameRangeCondition condition(0, 58, -1), ) // FUNCTION: SHH 0x108f4a70 // FUNCTION: SHH360 0x82c86fa0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TFrameRangeCondition condition(59, 59, 0), c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x108f4a90 // FUNCTION: SHH360 0x82c86fa8

	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleLift, char_script_Alex, TFrameRangeCondition condition(60, -1, -1), ) // FUNCTION: SHH 0x108f4ab0 // FUNCTION: SHH360 0x82c86fb8
SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleLift, char_script_Alex) // FUNCTION: SHH 0x108f4ad0 // FUNCTION: SHH360 0x82c86fc0
	if (c.Anim_GetTick(0) > 58 && (c.gbCommand_WasOn(5, 0, 0, 2) || c.gbCommand_WasOn(4, 0, 0, 2)))
	{
		c.iButtonPressCounter = c.iButtonPressCounter + 1;
	}
SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleLift) // FUNCTION: SHH360 0x82c88a30



short sq_idx_GA_Sepul_GrappleStruggleLoop;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, "GA_Sepul_GrappleStruggleLoop", sq_idx_GA_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x108f4b50 // FUNCTION: SHH360 0x82c88a80

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x108f4ba0 // FUNCTION: SHH360 0x82c892f8
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "Gr_SP_GrappleStruggleLoop";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleStruggleLoop) // FUNCTION: SHH 0x108f4c40 // FUNCTION: SHH360 0x82c87f60
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f4d00 // FUNCTION: SHH360 0x82c87058
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x108f4d20 // FUNCTION: SHH360 0x82c87060


	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 7) { c.Trans(sq_idx_GA_Sepul_GrappleRelease, 0, 0, 0.0f, false); c.Target_Trans("GR_Sepul_GrappleRelease", 0, 0, false, 0, 0.0f, false, 0); } else { c.Trans(sq_idx_GA_Sepul_GrappleFinisher, 0, 0, 0.0f, false); c.Target_Trans("GR_Sepul_GrappleFinisher", 0, 0, false, 0, 0.0f, false, 0); }) // FUNCTION: SHH 0x108f4d40 // FUNCTION: SHH360 0x82c87068











	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x108f4de0 // FUNCTION: SHH360 0x82c87140
SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleStruggleLoop, char_script_Alex) // FUNCTION: SHH 0x108f4e00 // FUNCTION: SHH360 0x82c87148
	if (c.gbCommand_WasOn(5, 0, 0, 2) || c.gbCommand_WasOn(4, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }

SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleStruggleLoop) // FUNCTION: SHH360 0x82c88ae8




short sq_idx_GA_Sepul_GrappleFinisher;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleFinisher, char_script_Alex, "GA_Sepul_GrappleFinisher", sq_idx_GA_Sepul_GrappleFinisher) // FUNCTION: SHH 0x108f4e70 // FUNCTION: SHH360 0x82c88b38

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleFinisher) // FUNCTION: SHH 0x108f4ec0 // FUNCTION: SHH360 0x82c89378
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "Gr_SP_GrappleFinisher";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleFinisher) // FUNCTION: SHH 0x108f4f60 // FUNCTION: SHH360 0x82c88038
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f5130 // FUNCTION: SHH360 0x82c871d0

	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x108f5150 // FUNCTION: SHH360 0x82c871d8
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f5170 // FUNCTION: SHH360 0x82c871e0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.TriggerCamera("SepulcherBossCam", true, true);) // FUNCTION: SHH 0x108f51a0 // FUNCTION: SHH360 0x82c87220


	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(0, 49, -1), ) // FUNCTION: SHH 0x108f51d0 // FUNCTION: SHH360 0x82c87238
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(50, 50, 0), c.FX_SpawnTransient(c.fxBodyFallDust, TIDStringLiteral("IDS_FX_DUST_HUMAN_BODY_FALL")); c.FX_AttachBone(c.fxBodyFallDust, TIDStringLiteral("bind_root"), false, 0); c.FX_SendEvent(c.fxBodyFallDust, PEM_TRIGGER); c.Damage(25.0f, 0);) // FUNCTION: SHH 0x108f51f0 // FUNCTION: SHH360 0x82c87240


	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(51, 92, -1), ) // FUNCTION: SHH 0x108f52e0 // FUNCTION: SHH360 0x82c872f0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleFinisher, char_script_Alex, TFrameRangeCondition condition(93, 93, 0), c.Grapple_Release(); c.Blend(sq_idx_OnBack_GetUp, 0, 10, false);) // FUNCTION: SHH 0x108f5300 // FUNCTION: SHH360 0x82c872f8


SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleFinisher, char_script_Alex) // FUNCTION: SHH 0x108f5340 // FUNCTION: SHH360 0x82c87348
SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleFinisher) // FUNCTION: SHH360 0x82c88ba0



short sq_idx_GA_Sepul_GrappleRelease;
SCRIPT_SEQUENCE(seq_GA_Sepul_GrappleRelease, char_script_Alex, "GA_Sepul_GrappleRelease", sq_idx_GA_Sepul_GrappleRelease) // FUNCTION: SHH 0x108f5370 // FUNCTION: SHH360 0x82c88bf0

SCRIPT_SEQUENCE_INIT(seq_GA_Sepul_GrappleRelease) // FUNCTION: SHH 0x108f53c0 // FUNCTION: SHH360 0x82c893f8
	m_ScriptBinds.Add(TString("charSepulcher"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_SP_GrappleRelease";

SCRIPT_SEQUENCE_EVENTS(seq_GA_Sepul_GrappleRelease) // FUNCTION: SHH 0x108f5460 // FUNCTION: SHH360 0x82c881f0
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleRelease, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f54e0 // FUNCTION: SHH360 0x82c87350
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleRelease, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x108f5500 // FUNCTION: SHH360 0x82c87358
	SCRIPT_SEQUENCE_EVENT(seq_GA_Sepul_GrappleRelease, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::Exit), c.TriggerCamera("SepulcherBossCam", true, true);) // FUNCTION: SHH 0x108f5530 // FUNCTION: SHH360 0x82c87398


SCRIPT_SEQUENCE_TICK(seq_GA_Sepul_GrappleRelease, char_script_Alex) // FUNCTION: SHH 0x108f5560 // FUNCTION: SHH360 0x82c873b0
SCRIPT_SEQUENCE_INSTANCE(seq_GA_Sepul_GrappleRelease) // FUNCTION: SHH360 0x82c88c58




short sq_idx_Amnion_BF_Throw_GR;
SCRIPT_SEQUENCE(seq_Amnion_BF_Throw_GR, char_script_Alex, "Amnion_BF_Throw_GR", sq_idx_Amnion_BF_Throw_GR) // FUNCTION: SHH 0x108f5590 // FUNCTION: SHH360 0x82c88ca8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_Throw_GR) // FUNCTION: SHH 0x108f55e0 // FUNCTION: SHH360 0x82c89478
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_AMN_BF_Throw";
	m_ScriptBinds.Add(TString("charAmnion"));

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_Throw_GR) // FUNCTION: SHH 0x108f5680 // FUNCTION: SHH360 0x82c88278
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TDummyCondition condition, ) // FUNCTION: SHH 0x108f57c0 // FUNCTION: SHH360 0x82c873b8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_Idle, 0, 10, false);) // FUNCTION: SHH 0x108f57e0 // FUNCTION: SHH360 0x82c873c0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TFrameRangeCondition condition(0, 110, -1), ) // FUNCTION: SHH 0x108f5810 // FUNCTION: SHH360 0x82c873e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TFrameRangeCondition condition(111, 111, 0), c.Damage(20.0f, 0);) // FUNCTION: SHH 0x108f5830 // FUNCTION: SHH360 0x82c873e8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_Throw_GR, char_script_Alex, TFrameRangeCondition condition(112, -1, -1), ) // FUNCTION: SHH 0x108f5860 // FUNCTION: SHH360 0x82c87400
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_Throw_GR, char_script_Alex) // FUNCTION: SHH 0x108f5880 // FUNCTION: SHH360 0x82c87408

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_Throw_GR) // FUNCTION: SHH360 0x82c88d10

// FUNCTION: SHH360 0x831a4730 static ??__Eseq_BloodBoss_Quad_CeilingGrab_GR_inst@seq_BloodBoss_Quad_CeilingGrab_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a47a8 static ??__Eseq_BloodBoss_Quad_Struggle_GR_inst@seq_BloodBoss_Quad_Struggle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4820 static ??__Eseq_BloodBoss_Quad_ReverseStruggle_GR_inst@seq_BloodBoss_Quad_ReverseStruggle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4898 static ??__Eseq_BloodBoss_Quad_StruggleFail_GR_inst@seq_BloodBoss_Quad_StruggleFail_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4910 static ??__Eseq_BloodBoss_Quad_StruggleSucceed_GR_inst@seq_BloodBoss_Quad_StruggleSucceed_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4988 static ??__Eseq_GR_Asph_Grapple_inst@seq_GR_Asph_Grapple_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4a00 static ??__Eseq_GR_Asph_GrappleP2_inst@seq_GR_Asph_GrappleP2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4a78 static ??__Eseq_GR_Asph_Strug_Win_inst@seq_GR_Asph_Strug_Win_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4af0 static ??__Eseq_GR_Asph_Strug_Lose_inst@seq_GR_Asph_Strug_Lose_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4b68 static ??__Eseq_GA_Sepul_GrappleLift_inst@seq_GA_Sepul_GrappleLift_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4be0 static ??__Eseq_GA_Sepul_GrappleStruggleLoop_inst@seq_GA_Sepul_GrappleStruggleLoop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4c58 static ??__Eseq_GA_Sepul_GrappleFinisher_inst@seq_GA_Sepul_GrappleFinisher_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4cd0 static ??__Eseq_GA_Sepul_GrappleRelease_inst@seq_GA_Sepul_GrappleRelease_namespace@@YAXXZ
// FUNCTION: SHH360 0x831a4d48 static ??__Eseq_Amnion_BF_Throw_GR_inst@seq_Amnion_BF_Throw_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5400 static ??__Fseq_BloodBoss_Quad_CeilingGrab_GR_inst@seq_BloodBoss_Quad_CeilingGrab_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5458 static ??__Fseq_BloodBoss_Quad_Struggle_GR_inst@seq_BloodBoss_Quad_Struggle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e54b0 static ??__Fseq_BloodBoss_Quad_ReverseStruggle_GR_inst@seq_BloodBoss_Quad_ReverseStruggle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5508 static ??__Fseq_BloodBoss_Quad_StruggleFail_GR_inst@seq_BloodBoss_Quad_StruggleFail_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5560 static ??__Fseq_BloodBoss_Quad_StruggleSucceed_GR_inst@seq_BloodBoss_Quad_StruggleSucceed_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e55b8 static ??__Fseq_GR_Asph_Grapple_inst@seq_GR_Asph_Grapple_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5610 static ??__Fseq_GR_Asph_GrappleP2_inst@seq_GR_Asph_GrappleP2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5668 static ??__Fseq_GR_Asph_Strug_Win_inst@seq_GR_Asph_Strug_Win_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e56c0 static ??__Fseq_GR_Asph_Strug_Lose_inst@seq_GR_Asph_Strug_Lose_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5718 static ??__Fseq_GA_Sepul_GrappleLift_inst@seq_GA_Sepul_GrappleLift_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5770 static ??__Fseq_GA_Sepul_GrappleStruggleLoop_inst@seq_GA_Sepul_GrappleStruggleLoop_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e57c8 static ??__Fseq_GA_Sepul_GrappleFinisher_inst@seq_GA_Sepul_GrappleFinisher_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5820 static ??__Fseq_GA_Sepul_GrappleRelease_inst@seq_GA_Sepul_GrappleRelease_namespace@@YAXXZ
// FUNCTION: SHH360 0x832e5878 static ??__Fseq_Amnion_BF_Throw_GR_inst@seq_Amnion_BF_Throw_GR_namespace@@YAXXZ
