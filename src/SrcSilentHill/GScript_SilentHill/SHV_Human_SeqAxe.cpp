// SHV_Human_SeqAxe.cpp
#include "SHV_HumanCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "StdDynArray.hpp"






















short sq_idx_Axe_Ground_QuickChop;
SCRIPT_SEQUENCE(seq_Axe_Ground_QuickChop, char_script_Human, "Axe_Ground_QuickChop", sq_idx_Axe_Ground_QuickChop) // FUNCTION: SHH 0x10afdac0 // FUNCTION: SHH360 0x82df6758

SCRIPT_SEQUENCE_INIT(seq_Axe_Ground_QuickChop) // FUNCTION: SHH 0x10afdb10 // FUNCTION: SHH360 0x82df67c0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Ground_QuickChop) // FUNCTION: SHH 0x10afdc00 // FUNCTION: SHH360 0x82df2fb8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afded0 // FUNCTION: SHH360 0x82df0b00
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10afdef0 // FUNCTION: SHH360 0x82df0b08


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afdf60 // FUNCTION: SHH360 0x82df0b58


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10afdf90 // FUNCTION: SHH360 0x82df0b68


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10afdfc0 // FUNCTION: SHH360 0x82df0b78
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10afdfe0 // FUNCTION: SHH360 0x82df0b80


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10afe020 // FUNCTION: SHH360 0x82df0be0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10afe040 // FUNCTION: SHH360 0x82df0be8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10afe070 // FUNCTION: SHH360 0x82df0bf8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afe090 // FUNCTION: SHH360 0x82df0c00


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10afe0c0 // FUNCTION: SHH360 0x82df0c10
SCRIPT_SEQUENCE_TICK(seq_Axe_Ground_QuickChop, char_script_Human) // FUNCTION: SHH 0x10afe0e0 // FUNCTION: SHH360 0x82df0c18

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Ground_QuickChop) // FUNCTION: SHH360 0x82df5960



short sq_idx_Axe_Ground_QuickChop_Heavy;
SCRIPT_SEQUENCE(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, "Axe_Ground_QuickChop_Heavy", sq_idx_Axe_Ground_QuickChop_Heavy) // FUNCTION: SHH 0x10afe110 // FUNCTION: SHH360 0x82df59b0

SCRIPT_SEQUENCE_INIT(seq_Axe_Ground_QuickChop_Heavy) // FUNCTION: SHH 0x10afe160 // FUNCTION: SHH360 0x82df6888
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Ground_QuickChop_Heavy) // FUNCTION: SHH 0x10afe250 // FUNCTION: SHH360 0x82df3250
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afe330 // FUNCTION: SHH360 0x82df0c20
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10afe350 // FUNCTION: SHH360 0x82df0c28


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afe3c0 // FUNCTION: SHH360 0x82df0c78
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10afe3f0 // FUNCTION: SHH360 0x82df0cb8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_QuickChop_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Axe_Ground_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10afe420 // FUNCTION: SHH360 0x82df0cf8









SCRIPT_SEQUENCE_TICK(seq_Axe_Ground_QuickChop_Heavy, char_script_Human) // FUNCTION: SHH 0x10afe4d0 // FUNCTION: SHH360 0x82df0df8
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Ground_QuickChop_Heavy) // FUNCTION: SHH360 0x82df5a18




short sq_idx_Axe_Ground_HardChop;
SCRIPT_SEQUENCE(seq_Axe_Ground_HardChop, char_script_Human, "Axe_Ground_HardChop", sq_idx_Axe_Ground_HardChop) // FUNCTION: SHH 0x10afe560 // FUNCTION: SHH360 0x82df5a68

SCRIPT_SEQUENCE_INIT(seq_Axe_Ground_HardChop) // FUNCTION: SHH 0x10afe5b0 // FUNCTION: SHH360 0x82df6950
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_OverHeadSmash";
	m_speed = 0.93f;



SCRIPT_SEQUENCE_EVENTS(seq_Axe_Ground_HardChop) // FUNCTION: SHH 0x10afe6a0 // FUNCTION: SHH360 0x82df3340
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10afe970 // FUNCTION: SHH360 0x82df0ea8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10afe990 // FUNCTION: SHH360 0x82df0eb0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afea00 // FUNCTION: SHH360 0x82df0f00


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10afea30 // FUNCTION: SHH360 0x82df0f10


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10afea60 // FUNCTION: SHH360 0x82df0f20
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10afea80 // FUNCTION: SHH360 0x82df0f28


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(14, 34, -1), ) // FUNCTION: SHH 0x10afeac0 // FUNCTION: SHH360 0x82df0f88
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(35, 35, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10afeae0 // FUNCTION: SHH360 0x82df0f90


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(36, 39, -1), ) // FUNCTION: SHH 0x10afeb10 // FUNCTION: SHH360 0x82df0fa0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.FX_ScreenShake(0, 0.5f, 7.0f, 25.0f, 0.2f); c.FX_SpawnTransient(c.fxGroundAttackDust, TIDStringLiteral("IDS_FX_DUST_BODY_FALL-LG")); c.FX_AttachBone(c.fxGroundAttackDust, TIDStringLiteral("bind_rightHand"), false, 0); c.FX_SendEvent(c.fxGroundAttackDust, PEM_TRIGGER); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10afeb30 // FUNCTION: SHH360 0x82df0fa8



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Ground_HardChop, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10afec50 // FUNCTION: SHH360 0x82df1080
SCRIPT_SEQUENCE_TICK(seq_Axe_Ground_HardChop, char_script_Human) // FUNCTION: SHH 0x10afec70 // FUNCTION: SHH360 0x82df1088

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Ground_HardChop) // FUNCTION: SHH360 0x82df5ad0







short sq_idx_Axe_Tail_QuickChop;
SCRIPT_SEQUENCE(seq_Axe_Tail_QuickChop, char_script_Human, "Axe_Tail_QuickChop", sq_idx_Axe_Tail_QuickChop) // FUNCTION: SHH 0x10afeca0 // FUNCTION: SHH360 0x82df5b20

SCRIPT_SEQUENCE_INIT(seq_Axe_Tail_QuickChop) // FUNCTION: SHH 0x10afecf0 // FUNCTION: SHH360 0x82df6a10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Tail_QuickChop) // FUNCTION: SHH 0x10afede0 // FUNCTION: SHH360 0x82df35d8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10aff0b0 // FUNCTION: SHH360 0x82df1090
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10aff0d0 // FUNCTION: SHH360 0x82df1098


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10aff140 // FUNCTION: SHH360 0x82df10e8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aff170 // FUNCTION: SHH360 0x82df10f8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10aff1a0 // FUNCTION: SHH360 0x82df1108
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(13, 13, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10aff1c0 // FUNCTION: SHH360 0x82df1110


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(14, 25, -1), ) // FUNCTION: SHH 0x10aff200 // FUNCTION: SHH360 0x82df1170
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(26, 26, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10aff220 // FUNCTION: SHH360 0x82df1178


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(27, 32, -1), ) // FUNCTION: SHH 0x10aff250 // FUNCTION: SHH360 0x82df1188
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(33, 33, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10aff270 // FUNCTION: SHH360 0x82df1190


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop, char_script_Human, TFrameRangeCondition condition(40, -1, -1), ) // FUNCTION: SHH 0x10aff2a0 // FUNCTION: SHH360 0x82df11a0
SCRIPT_SEQUENCE_TICK(seq_Axe_Tail_QuickChop, char_script_Human) // FUNCTION: SHH 0x10aff2c0 // FUNCTION: SHH360 0x82df11a8

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Tail_QuickChop) // FUNCTION: SHH360 0x82df5b88



short sq_idx_Axe_Tail_QuickChop_Heavy;
SCRIPT_SEQUENCE(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, "Axe_Tail_QuickChop_Heavy", sq_idx_Axe_Tail_QuickChop_Heavy) // FUNCTION: SHH 0x10aff2f0 // FUNCTION: SHH360 0x82df5bd8

SCRIPT_SEQUENCE_INIT(seq_Axe_Tail_QuickChop_Heavy) // FUNCTION: SHH 0x10aff340 // FUNCTION: SHH360 0x82df6ad8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_groundAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Ground_Crush";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Tail_QuickChop_Heavy) // FUNCTION: SHH 0x10aff430 // FUNCTION: SHH360 0x82df3870
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10aff510 // FUNCTION: SHH360 0x82df11b0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10aff530 // FUNCTION: SHH360 0x82df11b8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearLabel();

		c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10aff5a0 // FUNCTION: SHH360 0x82df1208
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearLabel();

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10aff5d0 // FUNCTION: SHH360 0x82df1248
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Tail_QuickChop_Heavy, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.Melee_ChargeUpAttack("Charged_Axe_Tail_Heavy", 3, 10, 35, 0.075f, 0.75f, 0.1f); const int iAnimTick = c.Anim_GetTick(0); switch (iAnimTick) { case 13: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 26: c.Inventory_EnableOffensive(true, false); break; case 33: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10aff600 // FUNCTION: SHH360 0x82df1288









SCRIPT_SEQUENCE_TICK(seq_Axe_Tail_QuickChop_Heavy, char_script_Human) // FUNCTION: SHH 0x10aff6b0 // FUNCTION: SHH360 0x82df1388
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Tail_QuickChop_Heavy) // FUNCTION: SHH360 0x82df5c40











short sq_idx_Axe_Light_1;
SCRIPT_SEQUENCE(seq_Axe_Light_1, char_script_Human, "Axe_Light_1", sq_idx_Axe_Light_1) // FUNCTION: SHH 0x10aff740 // FUNCTION: SHH360 0x82df5c90

SCRIPT_SEQUENCE_INIT(seq_Axe_Light_1) // FUNCTION: SHH 0x10aff790 // FUNCTION: SHH360 0x82df6ba0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Light_Atk1";
	m_speed = 1.2f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Light_1) // FUNCTION: SHH 0x10aff890 // FUNCTION: SHH360 0x82df3960
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10affbb0 // FUNCTION: SHH360 0x82df1438
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10affbd0 // FUNCTION: SHH360 0x82df1440


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10affc40 // FUNCTION: SHH360 0x82df1490


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10affc70 // FUNCTION: SHH360 0x82df14a0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10affca0 // FUNCTION: SHH360 0x82df14b0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(33, 33, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10affcc0 // FUNCTION: SHH360 0x82df14b8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(34, 37, -1), ) // FUNCTION: SHH 0x10affd00 // FUNCTION: SHH360 0x82df1518
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(38, 38, 0),
		c.Anim_SetSpeed(1.0f, 0);

		c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10affd20 // FUNCTION: SHH360 0x82df1520
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10affd60 // FUNCTION: SHH360 0x82df1570
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(45, 45, 0), c.GroundEffect(TString("Attachment_R"), false, 6); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10affd80 // FUNCTION: SHH360 0x82df1578



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(46, 49, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(5, 2)) { c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Axe_Light_2, 0, 10, false, 24); } if (c.Melee_IsMoveUnlocked(5, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Axe_Heavy_2, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10affdd0 // FUNCTION: SHH360 0x82df15d8












	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_1, char_script_Human, TFrameRangeCondition condition(50, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10affea0 // FUNCTION: SHH360 0x82df1700

SCRIPT_SEQUENCE_TICK(seq_Axe_Light_1, char_script_Human) // FUNCTION: SHH 0x10affed0 // FUNCTION: SHH360 0x82df1718
	c.Melee_OfferPerfectDefense("Dodge_L", 36, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Light_1) // FUNCTION: SHH360 0x82df5cf8



short sq_idx_Axe_Light_2;
SCRIPT_SEQUENCE(seq_Axe_Light_2, char_script_Human, "Axe_Light_2", sq_idx_Axe_Light_2) // FUNCTION: SHH 0x10afff10 // FUNCTION: SHH360 0x82df5d48

SCRIPT_SEQUENCE_INIT(seq_Axe_Light_2) // FUNCTION: SHH 0x10afff60 // FUNCTION: SHH360 0x82df6c78
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_lightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Light_Atk2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Light_2) // FUNCTION: SHH 0x10b00050 // FUNCTION: SHH360 0x82df3c40
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b003c0 // FUNCTION: SHH360 0x82df1760
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b003e0 // FUNCTION: SHH360 0x82df1768


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b00450 // FUNCTION: SHH360 0x82df17b8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b00480 // FUNCTION: SHH360 0x82df17c8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(0, 34, -1), ) // FUNCTION: SHH 0x10b004b0 // FUNCTION: SHH360 0x82df17d8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(35, 35, 0), if (c.giRandom(1, 10) <= 2) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b004d0 // FUNCTION: SHH360 0x82df17e0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(36, 37, -1), ) // FUNCTION: SHH 0x10b00510 // FUNCTION: SHH360 0x82df1840
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(38, 38, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b00530 // FUNCTION: SHH360 0x82df1848


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(39, 42, -1), ) // FUNCTION: SHH 0x10b00560 // FUNCTION: SHH360 0x82df1858
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.GroundEffect(TString("Attachment_R"), false, 6); c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b00580 // FUNCTION: SHH360 0x82df1860



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(44, 59, -1), ) // FUNCTION: SHH 0x10b005d0 // FUNCTION: SHH360 0x82df18c0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(60, 63, -1), c.Anim_SetSpeed(0.2f, 0); c.Melee_OfferFinishers(); if (c.Melee_IsMoveUnlocked(5, 1)) { c.AI_Blend(c.gbCommand_WasOn(4, 20, 0, 2), sq_idx_Axe_Heavy_3, 0, 10, false, 24); } c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b005f0 // FUNCTION: SHH360 0x82df18c8









	SCRIPT_SEQUENCE_EVENT(seq_Axe_Light_2, char_script_Human, TFrameRangeCondition condition(64, -1, -1), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b00680 // FUNCTION: SHH360 0x82df1990

SCRIPT_SEQUENCE_TICK(seq_Axe_Light_2, char_script_Human) // FUNCTION: SHH 0x10b006b0 // FUNCTION: SHH360 0x82df19a8
	c.Melee_OfferPerfectDefense("Dodge_R", 36, -1, 15);

SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Light_2) // FUNCTION: SHH360 0x82df5db0




short sq_idx_Axe_Heavy_1;
SCRIPT_SEQUENCE(seq_Axe_Heavy_1, char_script_Human, "Axe_Heavy_1", sq_idx_Axe_Heavy_1) // FUNCTION: SHH 0x10b006f0 // FUNCTION: SHH360 0x82df5e00

SCRIPT_SEQUENCE_INIT(seq_Axe_Heavy_1) // FUNCTION: SHH 0x10b00740 // FUNCTION: SHH360 0x82df6d40
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_openerAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Swing";
	m_speed = 1.1f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Heavy_1) // FUNCTION: SHH 0x10b00840 // FUNCTION: SHH360 0x82df3f70
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b00ca0 // FUNCTION: SHH360 0x82df19f0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b00cc0 // FUNCTION: SHH360 0x82df19f8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b00d30 // FUNCTION: SHH360 0x82df1a48
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b00d60 // FUNCTION: SHH360 0x82df1a88


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(0, 25, -1), ) // FUNCTION: SHH 0x10b00d90 // FUNCTION: SHH360 0x82df1a98
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(26, 50, -1), c.Melee_ChargeUpAttack("Charged_Axe_Heavy", 38, 50, 50, 0.075f, 1.0f, 0.1f);) // FUNCTION: SHH 0x10b00db0 // FUNCTION: SHH360 0x82df1aa0

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(51, 51, 0), c.Anim_SetSpeed(1.3f, 0);) // FUNCTION: SHH 0x10b00e00 // FUNCTION: SHH360 0x82df1ad8

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(52, 56, -1), ) // FUNCTION: SHH 0x10b00e30 // FUNCTION: SHH360 0x82df1af0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(57, 57, 0), if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); }) // FUNCTION: SHH 0x10b00e50 // FUNCTION: SHH360 0x82df1af8

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(58, 59, -1), ) // FUNCTION: SHH 0x10b00e90 // FUNCTION: SHH360 0x82df1b58
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b00eb0 // FUNCTION: SHH360 0x82df1b60

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(61, 66, -1), ) // FUNCTION: SHH 0x10b00ee0 // FUNCTION: SHH360 0x82df1b70
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(67, 67, 0), c.GroundEffect(TString("Attachment_R"), false, 6);) // FUNCTION: SHH 0x10b00f00 // FUNCTION: SHH360 0x82df1b78

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(68, 68, 0), ) // FUNCTION: SHH 0x10b00f40 // FUNCTION: SHH360 0x82df1bc8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(69, 69, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b00f60 // FUNCTION: SHH360 0x82df1bd0

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_1, char_script_Human, TFrameRangeCondition condition(70, -1, -1), ) // FUNCTION: SHH 0x10b00f90 // FUNCTION: SHH360 0x82df1be0
SCRIPT_SEQUENCE_TICK(seq_Axe_Heavy_1, char_script_Human) // FUNCTION: SHH 0x10b00fb0 // FUNCTION: SHH360 0x82df1be8
	c.Melee_OfferPerfectDefense("Dodge_BLR", 30, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Heavy_1) // FUNCTION: SHH360 0x82df5e68



short sq_idx_Axe_Heavy_2;
SCRIPT_SEQUENCE(seq_Axe_Heavy_2, char_script_Human, "Axe_Heavy_2", sq_idx_Axe_Heavy_2) // FUNCTION: SHH 0x10b01050 // FUNCTION: SHH360 0x82df5eb8

SCRIPT_SEQUENCE_INIT(seq_Axe_Heavy_2) // FUNCTION: SHH 0x10b010a0 // FUNCTION: SHH360 0x82df6e18
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Atk1";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Heavy_2) // FUNCTION: SHH 0x10b01190 // FUNCTION: SHH360 0x82df4378
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b013b0 // FUNCTION: SHH360 0x82df1cb0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b013d0 // FUNCTION: SHH360 0x82df1cb8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b01440 // FUNCTION: SHH360 0x82df1d08
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b01470 // FUNCTION: SHH360 0x82df1d48


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(0, 49, -1), c.Melee_ChargeUpAttack("Charged_Axe_Heavy", 22, 32, 50, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 33: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 35: c.Inventory_EnableOffensive(true, false); break; case 42: c.Inventory_EnableOffensive(false, false); break; }) // FUNCTION: SHH 0x10b014a0 // FUNCTION: SHH360 0x82df1d58









	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b01550 // FUNCTION: SHH360 0x82df1e58


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(51, 52, -1), ) // FUNCTION: SHH 0x10b01580 // FUNCTION: SHH360 0x82df1e70
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(53, 53, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b015a0 // FUNCTION: SHH360 0x82df1e78


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_2, char_script_Human, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10b015d0 // FUNCTION: SHH360 0x82df1e90
SCRIPT_SEQUENCE_TICK(seq_Axe_Heavy_2, char_script_Human) // FUNCTION: SHH 0x10b015f0 // FUNCTION: SHH360 0x82df1e98
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 22 && c.Sequence_GetTick(0) <= 32)
	{
		c.Anim_SetSpeed(0.93f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_L", 31, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Heavy_2) // FUNCTION: SHH360 0x82df5f20



short sq_idx_Axe_Heavy_3;
SCRIPT_SEQUENCE(seq_Axe_Heavy_3, char_script_Human, "Axe_Heavy_3", sq_idx_Axe_Heavy_3) // FUNCTION: SHH 0x10b016d0 // FUNCTION: SHH360 0x82df5f70

SCRIPT_SEQUENCE_INIT(seq_Axe_Heavy_3) // FUNCTION: SHH 0x10b01720 // FUNCTION: SHH360 0x82df6ee0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_heavyAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_Heavy_Atk2";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Heavy_3) // FUNCTION: SHH 0x10b01810 // FUNCTION: SHH360 0x82df4578
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b01a30 // FUNCTION: SHH360 0x82df1fb8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("OnAxeHit_ScreenShake"), 0);) // FUNCTION: SHH 0x10b01a50 // FUNCTION: SHH360 0x82df1fc0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_EnableOffensive(false, false);

		c.ClearLabel();) // FUNCTION: SHH 0x10b01ac0 // FUNCTION: SHH360 0x82df2010
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b01af0 // FUNCTION: SHH360 0x82df2050


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(0, 49, -1), c.Melee_ChargeUpAttack("Charged_Axe_Heavy", 7, 16, 50, 0.075f, 1.0f, 0.1f); switch (c.Sequence_GetTick(0)) { case 20: if (c.giRandom(1, 10) <= 4) { c.PlayDialogLine("ATL", 0, true, true, 0); } break; case 40: c.Inventory_EnableOffensive(true, false); break; case 48: c.Inventory_EnableOffensive(false, false); c.GroundEffect(TString("Attachment_R"), false, 6); break; }) // FUNCTION: SHH 0x10b01b20 // FUNCTION: SHH360 0x82df2060









	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(0.2f, 0);) // FUNCTION: SHH 0x10b01bf0 // FUNCTION: SHH360 0x82df2188


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(51, 52, -1), ) // FUNCTION: SHH 0x10b01c20 // FUNCTION: SHH360 0x82df21a0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(53, 53, 0), c.Anim_SetSpeed(1.5f, 0);) // FUNCTION: SHH 0x10b01c40 // FUNCTION: SHH360 0x82df21a8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Heavy_3, char_script_Human, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10b01c70 // FUNCTION: SHH360 0x82df21c0
SCRIPT_SEQUENCE_TICK(seq_Axe_Heavy_3, char_script_Human) // FUNCTION: SHH 0x10b01c90 // FUNCTION: SHH360 0x82df21c8
	if (c.giCommand_On(4, 0) <= 0 && c.Sequence_GetTick(0) >= 7 && c.Sequence_GetTick(0) <= 16)
	{
		c.Anim_SetSpeed(0.93f, 0);
	}
	c.Melee_OfferPerfectDefense("Dodge_B", 25, -1, 15);
	if (c.GetHomingTarget())
	{
		const bool bTargIsSwarm = (c.GetCharacterClass(c.GetHomingTarget()) == 15);
		if (!bTargIsSwarm && c.Sequence_GetTick(0) >= 15)
		{
			c.Rotate_FaceTarget(c.GetHomingTarget(), 1000.0f, 0, 0.0f);
		}
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Heavy_3) // FUNCTION: SHH360 0x82df5fd8








short sq_idx_Axe_Dodge_Duck;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Duck, char_script_Human, "Axe_Dodge_Duck", sq_idx_Axe_Dodge_Duck) // FUNCTION: SHH 0x10b01d70 // FUNCTION: SHH360 0x82df6028

SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Duck) // FUNCTION: SHH 0x10b01dc0 // FUNCTION: SHH360 0x82df6fa8
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_Duck";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Duck) // FUNCTION: SHH 0x10b01eb0 // FUNCTION: SHH360 0x82df57a8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b02080 // FUNCTION: SHH360 0x82df22e8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.bAllowBlockingDuckTest) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) // FUNCTION: SHH 0x10b020a0 // FUNCTION: SHH360 0x82df22f0



	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b020e0 // FUNCTION: SHH360 0x82df2318


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b02100 // FUNCTION: SHH360 0x82df2320


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b02130 // FUNCTION: SHH360 0x82df2330
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) // FUNCTION: SHH 0x10b02150 // FUNCTION: SHH360 0x82df2338

	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(17, 39, -1), ) // FUNCTION: SHH 0x10b02180 // FUNCTION: SHH360 0x82df2350
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Duck, char_script_Human, TFrameRangeCondition condition(40, -1, -1), if (c.GetCurrentState() == 0 || c.GetCurrentState()->GetScore() != 8) { c.BlendFromCommittedState(-1, 20); }) // FUNCTION: SHH 0x10b021a0 // FUNCTION: SHH360 0x82df5648


SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Duck, char_script_Human) // FUNCTION: SHH 0x10b02240 // FUNCTION: SHH360 0x82df56d8
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	if (c.stalkTarget != 0 && c.GetCurrentState() != 0 && c.GetCurrentState()->GetScore() == 8)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 1000.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Duck) // FUNCTION: SHH360 0x82df6090



short sq_idx_Axe_Dodge_Omni;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Omni, char_script_Human, "Axe_Dodge_Omni", sq_idx_Axe_Dodge_Omni) // FUNCTION: SHH 0x10b02330 // FUNCTION: SHH360 0x82df60e0

SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Omni) // FUNCTION: SHH 0x10b02380 // FUNCTION: SHH360 0x82df7070
	m_defaultCategory.Set(_sqcat_dodge);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Pipe_DodgeF";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Omni) // FUNCTION: SHH 0x10b02470 // FUNCTION: SHH360 0x82df4778
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b025f0 // FUNCTION: SHH360 0x82df2358
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.rDodgeNavAngle = 0.0f; const int iDodgeDir = c.Melee_SelectDodgeDirection(); c.bDirTransFromOmniDodge = (iDodgeDir != 1); if (c.bDirTransFromOmniDodge) { c.bUsingAutoDodge = true; if (iDodgeDir == 2) { c.Blend(sq_idx_Axe_Dodge_Back, 0, 10, false); } else if (iDodgeDir == 3) { c.Blend(sq_idx_Axe_Dodge_Left, 0, 10, false); } else { c.Blend(sq_idx_Axe_Dodge_Right, 0, 10, false); } }) // FUNCTION: SHH 0x10b02610 // FUNCTION: SHH360 0x82df2360


















	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.Melee_DefenseHandleExit();) // FUNCTION: SHH 0x10b026c0 // FUNCTION: SHH360 0x82df2408


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b02700 // FUNCTION: SHH360 0x82df2420


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));) // FUNCTION: SHH360 0x82df2430
#else
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(0, 9, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));) // FUNCTION: SHH 0x10b02730
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(10, 34, -1), ) // FUNCTION: SHH 0x10b027b0 // FUNCTION: SHH360 0x82df24c0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Omni, char_script_Human, TFrameRangeCondition condition(35, -1, -1), ) // FUNCTION: SHH 0x10b027d0 // FUNCTION: SHH360 0x82df24c8
SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Omni, char_script_Human) // FUNCTION: SHH 0x10b027f0 // FUNCTION: SHH360 0x82df24d0
	c.Melee_DefenseOfferAttacks(15, 45, 4);
	c.Melee_DefenseOfferEarlyExit(-1);
	c.Melee_DefenseRotateScaled(false);
SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Omni) // FUNCTION: SHH360 0x82df6148



































short sq_idx_Axe_Dodge_Left;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Left, char_script_Human, "Axe_Dodge_Left", sq_idx_Axe_Dodge_Left) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Left) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_leftAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeL"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Left) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Left", 0); c.rDodgeNavAngle = -90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(-((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Left, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Left, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Left) // FUNCTION: SHH 0x10b02840 // FUNCTION: SHH 0x10b02890 // FUNCTION: SHH 0x10b02970 // FUNCTION: SHH 0x10b02af0 // FUNCTION: SHH 0x10b02b10 // FUNCTION: SHH 0x10b02b80 // FUNCTION: SHH 0x10b02bc0 // FUNCTION: SHH 0x10b02bf0 // FUNCTION: SHH 0x10b02cd0 // FUNCTION: SHH 0x10b02d00 // FUNCTION: SHH 0x10b02d20 // FUNCTION: SHH360 0x82df6198 // FUNCTION: SHH360 0x82df7138 // FUNCTION: SHH360 0x82df48e8 // FUNCTION: SHH360 0x82df2528 // FUNCTION: SHH360 0x82df2530 // FUNCTION: SHH360 0x82df25a8 // FUNCTION: SHH360 0x82df25c8 // FUNCTION: SHH360 0x82df25d8 // FUNCTION: SHH360 0x82df26a0 // FUNCTION: SHH360 0x82df26b8 // FUNCTION: SHH360 0x82df26c0 // FUNCTION: SHH360 0x82df6200
short sq_idx_Axe_Dodge_Right;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Right, char_script_Human, "Axe_Dodge_Right", sq_idx_Axe_Dodge_Right) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Right) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_rightAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeR"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Right) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Right", 0); c.rDodgeNavAngle = 90.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 0.0f));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0), 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0 && 1) ? 1.0f : 0.0f) + 0.0));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Right, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Right, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Right) // FUNCTION: SHH 0x10b02d70 // FUNCTION: SHH 0x10b02dc0 // FUNCTION: SHH 0x10b02ea0 // FUNCTION: SHH 0x10b03020 // FUNCTION: SHH 0x10b03040 // FUNCTION: SHH 0x10b030b0 // FUNCTION: SHH 0x10b030f0 // FUNCTION: SHH 0x10b03120 // FUNCTION: SHH 0x10b031f0 // FUNCTION: SHH 0x10b03220 // FUNCTION: SHH 0x10b03240 // FUNCTION: SHH360 0x82df6250 // FUNCTION: SHH360 0x82df71f8 // FUNCTION: SHH360 0x82df4a58 // FUNCTION: SHH360 0x82df2718 // FUNCTION: SHH360 0x82df2720 // FUNCTION: SHH360 0x82df2798 // FUNCTION: SHH360 0x82df27b8 // FUNCTION: SHH360 0x82df27c8 // FUNCTION: SHH360 0x82df2890 // FUNCTION: SHH360 0x82df28a8 // FUNCTION: SHH360 0x82df28b0 // FUNCTION: SHH360 0x82df62b8
short sq_idx_Axe_Dodge_Forward;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Forward, char_script_Human, "Axe_Dodge_Forward", sq_idx_Axe_Dodge_Forward) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Forward) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_upAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeF"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Forward) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Forward", 0); c.rDodgeNavAngle = 0.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, (((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Forward, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Forward, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Forward) // FUNCTION: SHH 0x10b03290 // FUNCTION: SHH 0x10b032e0 // FUNCTION: SHH 0x10b033c0 // FUNCTION: SHH 0x10b03540 // FUNCTION: SHH 0x10b03560 // FUNCTION: SHH 0x10b035d0 // FUNCTION: SHH 0x10b03610 // FUNCTION: SHH 0x10b03640 // FUNCTION: SHH 0x10b036c0 // FUNCTION: SHH 0x10b036f0 // FUNCTION: SHH 0x10b03710 // FUNCTION: SHH360 0x82df6308 // FUNCTION: SHH360 0x82df72b8 // FUNCTION: SHH360 0x82df4bc8 // FUNCTION: SHH360 0x82df2908 // FUNCTION: SHH360 0x82df2910 // FUNCTION: SHH360 0x82df2988 // FUNCTION: SHH360 0x82df29a8 // FUNCTION: SHH360 0x82df29b8 // FUNCTION: SHH360 0x82df2a48 // FUNCTION: SHH360 0x82df2a60 // FUNCTION: SHH360 0x82df2a68 // FUNCTION: SHH360 0x82df6370
short sq_idx_Axe_Dodge_Back;
SCRIPT_SEQUENCE(seq_Axe_Dodge_Back, char_script_Human, "Axe_Dodge_Back", sq_idx_Axe_Dodge_Back) SCRIPT_SEQUENCE_INIT(seq_Axe_Dodge_Back) m_defaultCategory.Set(_sqcat_dodge); m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_downAttack); m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("wpnAxe")); m_ScriptBinds.Add(TString("wpnAxeUpg")); m_animName = "ALX_Pipe_DodgeB"; SCRIPT_SEQUENCE_EVENTS(seq_Axe_Dodge_Back) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CharEventManager_OverrideSequence("Dodge_Back", 0); c.rDodgeNavAngle = 180.0f; if (c.bAllowBlockingDuckTest && !c.bUsingAutoDodge) { c.CurSequence_SetCategory(_sqcat_block, true, -1); }) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rDodgeNavAngle = 0.0f; c.bUsingAutoDodge = false; c.Melee_DefenseHandleExit();) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);)
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0f)));)
#else
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.Phys_Nudge(0.0f, 0.0f, -((((c.stalkTarget != 0 && c.giCommand_On(7, 0) > 0) ? 1.0f : 0.0f) + 1.0)));)
#endif
SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Axe_Dodge_Back, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Axe_Dodge_Back, char_script_Human) c.Melee_DefenseOfferAttacks(15, 45, 4); c.Melee_DefenseOfferEarlyExit(-1); c.Melee_DefenseRotateScaled(false); SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Dodge_Back) // FUNCTION: SHH 0x10b03760 // FUNCTION: SHH 0x10b037b0 // FUNCTION: SHH 0x10b03890 // FUNCTION: SHH 0x10b03a10 // FUNCTION: SHH 0x10b03a30 // FUNCTION: SHH 0x10b03aa0 // FUNCTION: SHH 0x10b03ae0 // FUNCTION: SHH 0x10b03b10 // FUNCTION: SHH 0x10b03ba0 // FUNCTION: SHH 0x10b03bd0 // FUNCTION: SHH 0x10b03bf0 // FUNCTION: SHH360 0x82df63c0 // FUNCTION: SHH360 0x82df7378 // FUNCTION: SHH360 0x82df4d38 // FUNCTION: SHH360 0x82df2ac0 // FUNCTION: SHH360 0x82df2ac8 // FUNCTION: SHH360 0x82df2b40 // FUNCTION: SHH360 0x82df2b60 // FUNCTION: SHH360 0x82df2b70 // FUNCTION: SHH360 0x82df2c00 // FUNCTION: SHH360 0x82df2c18 // FUNCTION: SHH360 0x82df2c20 // FUNCTION: SHH360 0x82df6428



short sq_idx_Axe_Counter_Up;
SCRIPT_SEQUENCE(seq_Axe_Counter_Up, char_script_Human, "Axe_Counter_Up", sq_idx_Axe_Counter_Up) // FUNCTION: SHH 0x10b03c40 // FUNCTION: SHH360 0x82df6478

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Up) // FUNCTION: SHH 0x10b03c90 // FUNCTION: SHH360 0x82df7438
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_upAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterU";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Up) // FUNCTION: SHH 0x10b03d80 // FUNCTION: SHH360 0x82df4ea8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b03f90 // FUNCTION: SHH360 0x82df2c78
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b03fb0 // FUNCTION: SHH360 0x82df2c80


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b03fe0 // FUNCTION: SHH360 0x82df2c90


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10b04010 // FUNCTION: SHH360 0x82df2ca0
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(15, 15, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04030 // FUNCTION: SHH360 0x82df2ca8


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(16, 24, -1), ) // FUNCTION: SHH 0x10b04060 // FUNCTION: SHH360 0x82df2cb8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(25, 25, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04080 // FUNCTION: SHH360 0x82df2cc0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Up, char_script_Human, TFrameRangeCondition condition(26, -1, -1), ) // FUNCTION: SHH 0x10b040b0 // FUNCTION: SHH360 0x82df2cd0
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Up, char_script_Human) // FUNCTION: SHH 0x10b040d0 // FUNCTION: SHH360 0x82df2cd8
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Up) // FUNCTION: SHH360 0x82df64e0



short sq_idx_Axe_Counter_Down;
SCRIPT_SEQUENCE(seq_Axe_Counter_Down, char_script_Human, "Axe_Counter_Down", sq_idx_Axe_Counter_Down) // FUNCTION: SHH 0x10b04140 // FUNCTION: SHH360 0x82df6530

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Down) // FUNCTION: SHH 0x10b04190 // FUNCTION: SHH360 0x82df7500
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_downAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterD";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Down) // FUNCTION: SHH 0x10b04280 // FUNCTION: SHH360 0x82df5090
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b04490 // FUNCTION: SHH360 0x82df2d48
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b044b0 // FUNCTION: SHH360 0x82df2d50


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b044e0 // FUNCTION: SHH360 0x82df2d60


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(0, 17, -1), ) // FUNCTION: SHH 0x10b04510 // FUNCTION: SHH360 0x82df2d70
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(18, 18, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04530 // FUNCTION: SHH360 0x82df2d78


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(19, 29, -1), ) // FUNCTION: SHH 0x10b04560 // FUNCTION: SHH360 0x82df2d88
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04580 // FUNCTION: SHH360 0x82df2d90


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Down, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b045b0 // FUNCTION: SHH360 0x82df2da0
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Down, char_script_Human) // FUNCTION: SHH 0x10b045d0 // FUNCTION: SHH360 0x82df2da8
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Down) // FUNCTION: SHH360 0x82df6598



short sq_idx_Axe_Counter_Left;
SCRIPT_SEQUENCE(seq_Axe_Counter_Left, char_script_Human, "Axe_Counter_Left", sq_idx_Axe_Counter_Left) // FUNCTION: SHH 0x10b04640 // FUNCTION: SHH360 0x82df65e8

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Left) // FUNCTION: SHH 0x10b04690 // FUNCTION: SHH360 0x82df75c8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterL";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Left) // FUNCTION: SHH 0x10b04780 // FUNCTION: SHH360 0x82df5278
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b04990 // FUNCTION: SHH360 0x82df2e18
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b049b0 // FUNCTION: SHH360 0x82df2e20


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b049e0 // FUNCTION: SHH360 0x82df2e30


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b04a10 // FUNCTION: SHH360 0x82df2e40
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04a30 // FUNCTION: SHH360 0x82df2e48


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(21, 29, -1), ) // FUNCTION: SHH 0x10b04a60 // FUNCTION: SHH360 0x82df2e58
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04a80 // FUNCTION: SHH360 0x82df2e60


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Left, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b04ab0 // FUNCTION: SHH360 0x82df2e70
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Left, char_script_Human) // FUNCTION: SHH 0x10b04ad0 // FUNCTION: SHH360 0x82df2e78
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Left) // FUNCTION: SHH360 0x82df6650



short sq_idx_Axe_Counter_Right;
SCRIPT_SEQUENCE(seq_Axe_Counter_Right, char_script_Human, "Axe_Counter_Right", sq_idx_Axe_Counter_Right) // FUNCTION: SHH 0x10b04b40 // FUNCTION: SHH360 0x82df66a0

SCRIPT_SEQUENCE_INIT(seq_Axe_Counter_Right) // FUNCTION: SHH 0x10b04b90 // FUNCTION: SHH360 0x82df7690
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_dodgeAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("wpnAxe"));
	m_ScriptBinds.Add(TString("wpnAxeUpg"));
	m_animName = "ALX_Axe_CounterR";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Axe_Counter_Right) // FUNCTION: SHH 0x10b04c80 // FUNCTION: SHH360 0x82df5460
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b04e90 // FUNCTION: SHH360 0x82df2ee8
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04eb0 // FUNCTION: SHH360 0x82df2ef0


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b04ee0 // FUNCTION: SHH360 0x82df2f00


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(0, 14, -1), ) // FUNCTION: SHH 0x10b04f10 // FUNCTION: SHH360 0x82df2f10
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(15, 15, 0), c.Inventory_EnableOffensive(true, false);) // FUNCTION: SHH 0x10b04f30 // FUNCTION: SHH360 0x82df2f18


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(16, 29, -1), ) // FUNCTION: SHH 0x10b04f60 // FUNCTION: SHH360 0x82df2f28
	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.Inventory_EnableOffensive(false, false);) // FUNCTION: SHH 0x10b04f80 // FUNCTION: SHH360 0x82df2f30


	SCRIPT_SEQUENCE_EVENT(seq_Axe_Counter_Right, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b04fb0 // FUNCTION: SHH360 0x82df2f40
SCRIPT_SEQUENCE_TICK(seq_Axe_Counter_Right, char_script_Human) // FUNCTION: SHH 0x10b04fd0 // FUNCTION: SHH360 0x82df2f48
	if (c.stalkTarget != 0 && c.Sequence_GetTick(0) >= 10) { c.Rotate_FaceTarget(c.stalkTarget, 2000.0f, 0, 0.0f); }


SCRIPT_SEQUENCE_INSTANCE(seq_Axe_Counter_Right) // FUNCTION: SHH360 0x82df6708

// FUNCTION: SHH360 0x831cdbf0 static ??__Eseq_Axe_Ground_QuickChop_inst@seq_Axe_Ground_QuickChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdc68 static ??__Eseq_Axe_Ground_QuickChop_Heavy_inst@seq_Axe_Ground_QuickChop_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdce0 static ??__Eseq_Axe_Ground_HardChop_inst@seq_Axe_Ground_HardChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdd58 static ??__Eseq_Axe_Tail_QuickChop_inst@seq_Axe_Tail_QuickChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cddd0 static ??__Eseq_Axe_Tail_QuickChop_Heavy_inst@seq_Axe_Tail_QuickChop_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cde48 static ??__Eseq_Axe_Light_1_inst@seq_Axe_Light_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdec0 static ??__Eseq_Axe_Light_2_inst@seq_Axe_Light_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdf38 static ??__Eseq_Axe_Heavy_1_inst@seq_Axe_Heavy_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cdfb0 static ??__Eseq_Axe_Heavy_2_inst@seq_Axe_Heavy_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce028 static ??__Eseq_Axe_Heavy_3_inst@seq_Axe_Heavy_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce0a0 static ??__Eseq_Axe_Dodge_Duck_inst@seq_Axe_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce118 static ??__Eseq_Axe_Dodge_Omni_inst@seq_Axe_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce190 static ??__Eseq_Axe_Dodge_Left_inst@seq_Axe_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce208 static ??__Eseq_Axe_Dodge_Right_inst@seq_Axe_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce280 static ??__Eseq_Axe_Dodge_Forward_inst@seq_Axe_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce2f8 static ??__Eseq_Axe_Dodge_Back_inst@seq_Axe_Dodge_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce370 static ??__Eseq_Axe_Counter_Up_inst@seq_Axe_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce3e8 static ??__Eseq_Axe_Counter_Down_inst@seq_Axe_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce460 static ??__Eseq_Axe_Counter_Left_inst@seq_Axe_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ce4d8 static ??__Eseq_Axe_Counter_Right_inst@seq_Axe_Counter_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833034f0 static ??__Fseq_Axe_Ground_QuickChop_inst@seq_Axe_Ground_QuickChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303548 static ??__Fseq_Axe_Ground_QuickChop_Heavy_inst@seq_Axe_Ground_QuickChop_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x833035a0 static ??__Fseq_Axe_Ground_HardChop_inst@seq_Axe_Ground_HardChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x833035f8 static ??__Fseq_Axe_Tail_QuickChop_inst@seq_Axe_Tail_QuickChop_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303650 static ??__Fseq_Axe_Tail_QuickChop_Heavy_inst@seq_Axe_Tail_QuickChop_Heavy_namespace@@YAXXZ
// FUNCTION: SHH360 0x833036a8 static ??__Fseq_Axe_Light_1_inst@seq_Axe_Light_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303700 static ??__Fseq_Axe_Light_2_inst@seq_Axe_Light_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303758 static ??__Fseq_Axe_Heavy_1_inst@seq_Axe_Heavy_1_namespace@@YAXXZ
// FUNCTION: SHH360 0x833037b0 static ??__Fseq_Axe_Heavy_2_inst@seq_Axe_Heavy_2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303808 static ??__Fseq_Axe_Heavy_3_inst@seq_Axe_Heavy_3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303860 static ??__Fseq_Axe_Dodge_Duck_inst@seq_Axe_Dodge_Duck_namespace@@YAXXZ
// FUNCTION: SHH360 0x833038b8 static ??__Fseq_Axe_Dodge_Omni_inst@seq_Axe_Dodge_Omni_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303910 static ??__Fseq_Axe_Dodge_Left_inst@seq_Axe_Dodge_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303968 static ??__Fseq_Axe_Dodge_Right_inst@seq_Axe_Dodge_Right_namespace@@YAXXZ
// FUNCTION: SHH360 0x833039c0 static ??__Fseq_Axe_Dodge_Forward_inst@seq_Axe_Dodge_Forward_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303a18 static ??__Fseq_Axe_Dodge_Back_inst@seq_Axe_Dodge_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303a70 static ??__Fseq_Axe_Counter_Up_inst@seq_Axe_Counter_Up_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303ac8 static ??__Fseq_Axe_Counter_Down_inst@seq_Axe_Counter_Down_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303b20 static ??__Fseq_Axe_Counter_Left_inst@seq_Axe_Counter_Left_namespace@@YAXXZ
// FUNCTION: SHH360 0x83303b78 static ??__Fseq_Axe_Counter_Right_inst@seq_Axe_Counter_Right_namespace@@YAXXZ
