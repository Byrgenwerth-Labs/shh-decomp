// SHV_AxeHead_SeqGrappleReact.cpp
#include "SHV_AxeHeadCharacter.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"

static bool bFlipped;


short sq_idx_Alex_Finisher_AxeHead_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Pipe_GR", sq_idx_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997e60 // FUNCTION: SHH360 0x82d040e8

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997eb0 // FUNCTION: SHH360 0x82d03390
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockedfacedown);

	m_animName = "GR_ALX_Pipe_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH 0x10997f10 // FUNCTION: SHH360 0x82d033e0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109981c0 // FUNCTION: SHH360 0x82d026d0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109981e0 // FUNCTION: SHH360 0x82d026d8

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("CleanBloodFromScreen"), TIDStringLiteral("bind_spine2")); c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10998220 // FUNCTION: SHH360 0x82d02700




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 41, -1), ) // FUNCTION: SHH 0x10998320 // FUNCTION: SHH360 0x82d027a8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(42, 42, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeBlood"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x10998340 // FUNCTION: SHH360 0x82d027b0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(43, 97, -1), ) // FUNCTION: SHH 0x10998430 // FUNCTION: SHH360 0x82d02840
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(98, 98, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeBlood"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x10998450 // FUNCTION: SHH360 0x82d02848


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(99, 166, -1), ) // FUNCTION: SHH 0x10998540 // FUNCTION: SHH360 0x82d028d8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(167, 167, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeFinish"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10998560 // FUNCTION: SHH360 0x82d028e0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead, TFrameRangeCondition condition(168, 250, -1), ) // FUNCTION: SHH 0x10998650 // FUNCTION: SHH360 0x82d02970
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Pipe_GR, char_script_AxeHead) // FUNCTION: SHH 0x10998670 // FUNCTION: SHH360 0x82d02978

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Pipe_GR) // FUNCTION: SHH360 0x82d03e70




short sq_idx_Alex_Finisher_AxeHead_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Knife_GR", sq_idx_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x109986a0 // FUNCTION: SHH360 0x82d03ec0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x109986f0 // FUNCTION: SHH360 0x82d03660
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Knife_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH 0x10998750 // FUNCTION: SHH360 0x82d03bf8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10998a00 // FUNCTION: SHH360 0x82d02980
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); bFlipped = false;) // FUNCTION: SHH 0x10998a20 // FUNCTION: SHH360 0x82d02988



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("CleanBloodFromScreen"), TIDStringLiteral("bind_spine2")); c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10998a60 // FUNCTION: SHH360 0x82d029d8




	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10998b60 // FUNCTION: SHH360 0x82d02a80
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("neckslice"), TIDStringLiteral("bind_neck2"));) // FUNCTION: SHH 0x10998b80 // FUNCTION: SHH360 0x82d02a88

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(46, 85, -1), ) // FUNCTION: SHH 0x10998c70 // FUNCTION: SHH360 0x82d02b18
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(86, 86, 0), c.FX_SpawnTransient(c.fxBodyFall, TIDStringLiteral("IDS_FX_AXEHEADSMASH")); c.FX_CreateDecal("AxeheadSmash", TAttachmentInfo(c.GetMyID(), TIDString("bind_tongue2"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f); c.FX_AttachBone(c.fxBodyFall, TIDStringLiteral("bind_tongue3"), false, 0); c.FX_SetOffset(c.fxBodyFall, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1); c.FX_SendEvent(c.fxBodyFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10998c90 // FUNCTION: SHH360 0x82d036b0






	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(86, 133, -1), ) // FUNCTION: SHH 0x10998f50 // FUNCTION: SHH360 0x82d02b20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(134, 134, 0), if (!bFlipped) { c.Grapple_FlipAttackerAndDefender(); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Dismember"), TIDStringLiteral("bind_neck2")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BodyBlood"), TIDStringLiteral("bind_neck1")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("HeadBlood"), TIDStringLiteral("bind_head")); bFlipped = true; }) // FUNCTION: SHH 0x10998f70 // FUNCTION: SHH360 0x82d02b28








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead, TFrameRangeCondition condition(135, -1, -1), ) // FUNCTION: SHH 0x10999220 // FUNCTION: SHH360 0x82d02cc8
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Knife_GR, char_script_AxeHead) // FUNCTION: SHH 0x10999240 // FUNCTION: SHH360 0x82d02cd0

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Knife_GR) // FUNCTION: SHH360 0x82d03f28




short sq_idx_Alex_Finisher_AxeHead_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, "Alex_Finisher_AxeHead_Axe_GR", sq_idx_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x10999270 // FUNCTION: SHH360 0x82d03f78

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x109992c0 // FUNCTION: SHH360 0x82d03800
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);

	m_animName = "GR_ALX_Axe_AHD_Finisher";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH 0x10999320 // FUNCTION: SHH360 0x82d03850
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x109995d0 // FUNCTION: SHH360 0x82d02cd8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109995f0 // FUNCTION: SHH360 0x82d02ce0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.ClearImmunity(0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("CleanBloodFromScreen"), TIDStringLiteral("bind_spine2")); c.Grapple_Release(); c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10999630 // FUNCTION: SHH360 0x82d02d08





	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10999740 // FUNCTION: SHH360 0x82d02db8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(45, 45, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("FinisherAxeStrike1"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10999760 // FUNCTION: SHH360 0x82d02dc0

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(46, 131, -1), ) // FUNCTION: SHH 0x10999850 // FUNCTION: SHH360 0x82d02e50
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(132, 132, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("FinisherAxeStrike2"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10999870 // FUNCTION: SHH360 0x82d02e58

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(133, 201, -1), ) // FUNCTION: SHH 0x10999960 // FUNCTION: SHH360 0x82d02ee8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(202, 202, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("DismemberHead"), TIDStringLiteral("bind_neck2")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BodyBlood"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10999980 // FUNCTION: SHH360 0x82d02ef0



	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead, TFrameRangeCondition condition(201, -1, -1), ) // FUNCTION: SHH 0x10999b20 // FUNCTION: SHH360 0x82d02ff8
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_AxeHead_Axe_GR, char_script_AxeHead) // FUNCTION: SHH 0x10999b40 // FUNCTION: SHH360 0x82d03000
	int iTick = c.Sequence_GetTick(0);
	if (iTick > 205 && (iTick % 31) == 0)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodDrip"), TIDStringLiteral("bind_neck2"));
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("BloodDrip"), TIDStringLiteral("bind_neck1"));
	}



SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_AxeHead_Axe_GR) // FUNCTION: SHH360 0x82d03fe0



short sq_idx_Saw_HeavyEnder_Axehead_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, "Saw_HeavyEnder_Axehead_GR", sq_idx_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999d20 // FUNCTION: SHH360 0x82d04030

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999d70 // FUNCTION: SHH360 0x82d03ac8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "gr_alx_saw_ahd_heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH 0x10999dc0 // FUNCTION: SHH360 0x82d03b08
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TDummyCondition condition, ) // FUNCTION: SHH 0x10999ea0 // FUNCTION: SHH360 0x82d03150
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine4")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine4")); }) // FUNCTION: SHH 0x10999ec0 // FUNCTION: SHH360 0x82d03158









	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine4")); c.Damage_Kill();) // FUNCTION: SHH 0x1099a0a0 // FUNCTION: SHH360 0x82d032a0



	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x1099a1a0 // FUNCTION: SHH360 0x82d03338
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1099a1d0 // FUNCTION: SHH360 0x82d03380
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_Axehead_GR, char_script_AxeHead) // FUNCTION: SHH 0x1099a1f0 // FUNCTION: SHH360 0x82d03388

SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_Axehead_GR) // FUNCTION: SHH360 0x82d04098

// FUNCTION: SHH360 0x831b6940 static ??__Eseq_Alex_Finisher_AxeHead_Pipe_GR_inst@seq_Alex_Finisher_AxeHead_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b69b8 static ??__Eseq_Alex_Finisher_AxeHead_Knife_GR_inst@seq_Alex_Finisher_AxeHead_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6a30 static ??__Eseq_Alex_Finisher_AxeHead_Axe_GR_inst@seq_Alex_Finisher_AxeHead_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831b6aa8 static ??__Eseq_Saw_HeavyEnder_Axehead_GR_inst@seq_Saw_HeavyEnder_Axehead_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f26d8 static ??__Fseq_Alex_Finisher_AxeHead_Pipe_GR_inst@seq_Alex_Finisher_AxeHead_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2730 static ??__Fseq_Alex_Finisher_AxeHead_Knife_GR_inst@seq_Alex_Finisher_AxeHead_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f2788 static ??__Fseq_Alex_Finisher_AxeHead_Axe_GR_inst@seq_Alex_Finisher_AxeHead_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f27e0 static ??__Fseq_Saw_HeavyEnder_Axehead_GR_inst@seq_Saw_HeavyEnder_Axehead_GR_namespace@@YAXXZ
