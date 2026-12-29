// cwd-x360: SrcSilentHill\GScript_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\ICameraAnim.h>
#else
#include "ICameraAnim.h"
#endif
// SHV_Human_SeqIMS.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "IWoundManager.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "SHV_ScriptMessage.h"
#include "StdMathTrig.h"






short sq_idx_IMS_Idle;
SCRIPT_SEQUENCE(seq_IMS_Idle, char_script_Human, "IMS_Idle", sq_idx_IMS_Idle) // FUNCTION: SHH 0x10b13090 // FUNCTION: SHH360 0x82e1b460

SCRIPT_SEQUENCE_INIT(seq_IMS_Idle) // FUNCTION: SHH 0x10b130e0 // FUNCTION: SHH360 0x82e0b418
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_Knife_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_IMS_Idle) // FUNCTION: SHH 0x10b13130 // FUNCTION: SHH360 0x82e0b458
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b131b0 // FUNCTION: SHH360 0x82e01938
	SCRIPT_SEQUENCE_EVENT(seq_IMS_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b131d0 // FUNCTION: SHH360 0x82e01940
SCRIPT_SEQUENCE_TICK(seq_IMS_Idle, char_script_Human) // FUNCTION: SHH 0x10b131f0 // FUNCTION: SHH360 0x82e01948

SCRIPT_SEQUENCE_INSTANCE(seq_IMS_Idle) // FUNCTION: SHH360 0x82e16390










short sq_idx_Lever_Pull;
SCRIPT_SEQUENCE(seq_Lever_Pull, char_script_Human, "Lever_Pull", sq_idx_Lever_Pull) // FUNCTION: SHH 0x10b13220 // FUNCTION: SHH360 0x82e163e0

SCRIPT_SEQUENCE_INIT(seq_Lever_Pull) // FUNCTION: SHH 0x10b13270 // FUNCTION: SHH360 0x82e0b500
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_lever_pull";

SCRIPT_SEQUENCE_EVENTS(seq_Lever_Pull) // FUNCTION: SHH 0x10b132a0 // FUNCTION: SHH360 0x82e0b528
	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13360 // FUNCTION: SHH360 0x82e01950
	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_lever_pull_cam, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b13380 // FUNCTION: SHH360 0x82e01958



	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b133f0 // FUNCTION: SHH360 0x82e019c8
	SCRIPT_SEQUENCE_EVENT(seq_Lever_Pull, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13420 // FUNCTION: SHH360 0x82e01a10
SCRIPT_SEQUENCE_TICK(seq_Lever_Pull, char_script_Human) // FUNCTION: SHH 0x10b13440 // FUNCTION: SHH360 0x82e01a18

SCRIPT_SEQUENCE_INSTANCE(seq_Lever_Pull) // FUNCTION: SHH360 0x82e16448



short sq_idx_Electric_Lever_Pull;
SCRIPT_SEQUENCE(seq_Electric_Lever_Pull, char_script_Human, "Electric_Lever_Pull", sq_idx_Electric_Lever_Pull) // FUNCTION: SHH 0x10b13470 // FUNCTION: SHH360 0x82e16498

SCRIPT_SEQUENCE_INIT(seq_Electric_Lever_Pull) // FUNCTION: SHH 0x10b134c0 // FUNCTION: SHH360 0x82e0b600
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_ElecLever_Pull";

SCRIPT_SEQUENCE_EVENTS(seq_Electric_Lever_Pull) // FUNCTION: SHH 0x10b134f0 // FUNCTION: SHH360 0x82e0b628
	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b135b0 // FUNCTION: SHH360 0x82e01a20
	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.IMS_ALX_ElecLever_Pull_cam, 0.5f, 0.5f, false, ITP_LINEAR, false);) // FUNCTION: SHH 0x10b135d0 // FUNCTION: SHH360 0x82e01a28



	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b13640 // FUNCTION: SHH360 0x82e01a98
	SCRIPT_SEQUENCE_EVENT(seq_Electric_Lever_Pull, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13670 // FUNCTION: SHH360 0x82e01ae0
SCRIPT_SEQUENCE_TICK(seq_Electric_Lever_Pull, char_script_Human) // FUNCTION: SHH 0x10b13690 // FUNCTION: SHH360 0x82e01ae8

SCRIPT_SEQUENCE_INSTANCE(seq_Electric_Lever_Pull) // FUNCTION: SHH360 0x82e16500


short sq_idx_ValveTurn_In;
SCRIPT_SEQUENCE(seq_ValveTurn_In, char_script_Human, "ValveTurn_In", sq_idx_ValveTurn_In) // FUNCTION: SHH 0x10b136c0 // FUNCTION: SHH360 0x82e16550

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_In) // FUNCTION: SHH 0x10b13710 // FUNCTION: SHH360 0x82e0b700
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_valve_turn_in";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_In) // FUNCTION: SHH 0x10b13740 // FUNCTION: SHH360 0x82e0b728
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13800 // FUNCTION: SHH360 0x82e01af0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);

		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b13820 // FUNCTION: SHH360 0x82e01af8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b13860 // FUNCTION: SHH360 0x82e01b40









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13890 // FUNCTION: SHH360 0x82e01b60
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_In, char_script_Human) // FUNCTION: SHH 0x10b138b0 // FUNCTION: SHH360 0x82e01b68

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_In) // FUNCTION: SHH360 0x82e165b8



short sq_idx_ValveTurn_Stuck;
SCRIPT_SEQUENCE(seq_ValveTurn_Stuck, char_script_Human, "ValveTurn_Stuck", sq_idx_ValveTurn_Stuck) // FUNCTION: SHH 0x10b138e0 // FUNCTION: SHH360 0x82e16608

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Stuck) // FUNCTION: SHH 0x10b13930 // FUNCTION: SHH360 0x82e0b800
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Stuck) // FUNCTION: SHH 0x10b13960 // FUNCTION: SHH360 0x82e0b828

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13a20 // FUNCTION: SHH360 0x82e01b70
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), ) // FUNCTION: SHH 0x10b13a40 // FUNCTION: SHH360 0x82e01b78
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);) // FUNCTION: SHH 0x10b13a60 // FUNCTION: SHH360 0x82e01b80
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Stuck, char_script_Human, TFrameRangeCondition condition(0, 75, -1), ) // FUNCTION: SHH 0x10b13aa0 // FUNCTION: SHH360 0x82e01bd0
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Stuck, char_script_Human) // FUNCTION: SHH 0x10b13ac0 // FUNCTION: SHH360 0x82e01bd8
	c.Anim_SetSpeed((1.0f - ((float)c.Anim_GetTick(0) * 0.01f)), 0);

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Stuck) // FUNCTION: SHH360 0x82e16670



short sq_idx_ValveTurn_Idle;
SCRIPT_SEQUENCE(seq_ValveTurn_Idle, char_script_Human, "ValveTurn_Idle", sq_idx_ValveTurn_Idle) // FUNCTION: SHH 0x10b13b30 // FUNCTION: SHH360 0x82e166c0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Idle) // FUNCTION: SHH 0x10b13b80 // FUNCTION: SHH360 0x82e0b908
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_valve_turn_idle";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Idle) // FUNCTION: SHH 0x10b13bc0 // FUNCTION: SHH360 0x82e0b940
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13c60 // FUNCTION: SHH360 0x82e01c48
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0;) // FUNCTION: SHH 0x10b13c80 // FUNCTION: SHH360 0x82e01c50


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b13cb0 // FUNCTION: SHH360 0x82e01c80
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Idle, char_script_Human) // FUNCTION: SHH 0x10b13cd0 // FUNCTION: SHH360 0x82e01c88
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Turn", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); } }















SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Idle) // FUNCTION: SHH360 0x82e16728



short sq_idx_ValveTurn_Rotate;
SCRIPT_SEQUENCE(seq_ValveTurn_Rotate, char_script_Human, "ValveTurn_Rotate", sq_idx_ValveTurn_Rotate) // FUNCTION: SHH 0x10b13db0 // FUNCTION: SHH360 0x82e16778

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Rotate) // FUNCTION: SHH 0x10b13e00 // FUNCTION: SHH360 0x82e0ba00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Rotate) // FUNCTION: SHH 0x10b13e30 // FUNCTION: SHH360 0x82e0ba28

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b13ef0 // FUNCTION: SHH360 0x82e01d88
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate")) { c.SoundStop(c.sfxSewer_Door_Close); c.SoundPlay(c.sfxSewer_Door_Open, 1.0f); } else { if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair")) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH360 0x82e01d90
#else
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Close); c.SoundPlay(c.sfxSewer_Door_Open, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b13f10
#endif











	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() == TIDStringLiteral("OneRotate"))) { c.IMS_SwitchState("OutNew", "attachmentPoint1", false); c.Inventory_FadeUp(-1.0f); c.BlendFromCommittedState(-1, -1); } else { c.IMS_SwitchState("HandSwitch1", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b13fb0 // FUNCTION: SHH360 0x82e01ed0









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate, char_script_Human, TFrameRangeCondition condition(0, 130, -1), ) // FUNCTION: SHH 0x10b14100 // FUNCTION: SHH360 0x82e01fb8
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Rotate, char_script_Human) // FUNCTION: SHH 0x10b14120 // FUNCTION: SHH360 0x82e01fc0
	if (c.IMS_TypeName() != TIDStringLiteral("OneRotate"))
	{
		if (c.gbCommand_WasOn(6, 0, 0, 2))
		{
			c.IMS_Interrupt();
			c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);
		}
	}

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Rotate) // FUNCTION: SHH360 0x82e167e0



short sq_idx_ValveTurn_HandSwitch1;
SCRIPT_SEQUENCE(seq_ValveTurn_HandSwitch1, char_script_Human, "ValveTurn_HandSwitch1", sq_idx_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b14270 // FUNCTION: SHH360 0x82e16830

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b142c0 // FUNCTION: SHH360 0x82e0bb08
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_HandSwitch1) // FUNCTION: SHH 0x10b142f0 // FUNCTION: SHH360 0x82e0bb30
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b143b0 // FUNCTION: SHH360 0x82e020a8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b143d0 // FUNCTION: SHH360 0x82e020b0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b143f0 // FUNCTION: SHH360 0x82e020c0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch1, char_script_Human, TFrameRangeCondition condition(130, 248, -1), ) // FUNCTION: SHH 0x10b14420 // FUNCTION: SHH360 0x82e020e0
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_HandSwitch1, char_script_Human) // FUNCTION: SHH 0x10b14440 // FUNCTION: SHH360 0x82e020e8
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }





SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_HandSwitch1) // FUNCTION: SHH360 0x82e16898



short sq_idx_ValveTurn_Rotate2;
SCRIPT_SEQUENCE(seq_ValveTurn_Rotate2, char_script_Human, "ValveTurn_Rotate2", sq_idx_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b144a0 // FUNCTION: SHH360 0x82e168e8

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b144f0 // FUNCTION: SHH360 0x82e0bc10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Rotate2) // FUNCTION: SHH 0x10b14520 // FUNCTION: SHH360 0x82e0bc38
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b145c0 // FUNCTION: SHH360 0x82e02160
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HandSwitch2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b145e0 // FUNCTION: SHH360 0x82e02168


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate2, char_script_Human, TFrameRangeCondition condition(248, 380, -1), ) // FUNCTION: SHH 0x10b14610 // FUNCTION: SHH360 0x82e02188
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Rotate2, char_script_Human) // FUNCTION: SHH 0x10b14630 // FUNCTION: SHH360 0x82e02190
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }






SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Rotate2) // FUNCTION: SHH360 0x82e16950



short sq_idx_ValveTurn_HandSwitch2;
SCRIPT_SEQUENCE(seq_ValveTurn_HandSwitch2, char_script_Human, "ValveTurn_HandSwitch2", sq_idx_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b14690 // FUNCTION: SHH360 0x82e169a0

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b146e0 // FUNCTION: SHH360 0x82e0bd00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_HandSwitch2) // FUNCTION: SHH 0x10b14710 // FUNCTION: SHH360 0x82e0bd28
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b147d0 // FUNCTION: SHH360 0x82e02208
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b147f0 // FUNCTION: SHH360 0x82e02210


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b14810 // FUNCTION: SHH360 0x82e02220


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_HandSwitch2, char_script_Human, TFrameRangeCondition condition(420, -1, -1), ) // FUNCTION: SHH 0x10b14840 // FUNCTION: SHH360 0x82e02240
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_HandSwitch2, char_script_Human) // FUNCTION: SHH 0x10b14860 // FUNCTION: SHH360 0x82e02248
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }






SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_HandSwitch2) // FUNCTION: SHH360 0x82e16a08



short sq_idx_ValveTurn_Rotate3;
SCRIPT_SEQUENCE(seq_ValveTurn_Rotate3, char_script_Human, "ValveTurn_Rotate3", sq_idx_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b148c0 // FUNCTION: SHH360 0x82e16a58

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b14910 // FUNCTION: SHH360 0x82e0be08
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Rotate3) // FUNCTION: SHH 0x10b14940 // FUNCTION: SHH360 0x82e0be30
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b14a80 // FUNCTION: SHH360 0x82e022c0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() != TIDStringLiteral("CrankRotate"))) { c.IMS_SwitchState("OutNew", "attachmentPoint1", false); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); } else { c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b14aa0 // FUNCTION: SHH360 0x82e022c8








	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) // FUNCTION: SHH 0x10b14be0 // FUNCTION: SHH360 0x82e023b0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(66, 66, 0), ) // FUNCTION: SHH 0x10b14c00 // FUNCTION: SHH360 0x82e023b8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Rotate3, char_script_Human, TFrameRangeCondition condition(67, 130, -1), ) // FUNCTION: SHH 0x10b14c20 // FUNCTION: SHH360 0x82e023c0
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Rotate3, char_script_Human) // FUNCTION: SHH 0x10b14c40 // FUNCTION: SHH360 0x82e023c8
	if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Interrupt(); c.Blend(sq_idx_ValveTurn_Out, 0, 10, false); }





SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Rotate3) // FUNCTION: SHH360 0x82e16ac0



short sq_idx_ValveTurn_Hold_Open;
SCRIPT_SEQUENCE(seq_ValveTurn_Hold_Open, char_script_Human, "ValveTurn_Hold_Open", sq_idx_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b14ca0 // FUNCTION: SHH360 0x82e16b10

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b14cf0 // FUNCTION: SHH360 0x82e0bf70
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";
	m_speed = 0.01f;

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Hold_Open) // FUNCTION: SHH 0x10b14d30 // FUNCTION: SHH360 0x82e0bfa8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b14e10 // FUNCTION: SHH360 0x82e02440
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b14e30 // FUNCTION: SHH360 0x82e02448


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);



		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);) // FUNCTION: SHH 0x10b14e60 // FUNCTION: SHH360 0x82e02478
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH360 0x82e024d8
#else
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } } c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b14ea0
#endif










	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Hold_Open, char_script_Human, TFrameRangeCondition condition(130, 115, -1), ) // FUNCTION: SHH 0x10b14f50 // FUNCTION: SHH360 0x82e02508
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Hold_Open, char_script_Human) // FUNCTION: SHH 0x10b14f70 // FUNCTION: SHH360 0x82e02510
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_SwitchState("OutNew", "attachmentPoint1", false);
		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);
	}
	if ((c.IMS_StateName() == TIDStringLiteral("OutNew")))
	{
		c.Blend(sq_idx_ValveTurn_Out, 0, 10, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Hold_Open) // FUNCTION: SHH360 0x82e16b78



short sq_idx_ValveTurn_Out;
SCRIPT_SEQUENCE(seq_ValveTurn_Out, char_script_Human, "ValveTurn_Out", sq_idx_ValveTurn_Out) // FUNCTION: SHH 0x10b150f0 // FUNCTION: SHH360 0x82e16bc8

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_Out) // FUNCTION: SHH 0x10b15140 // FUNCTION: SHH360 0x82e0c0a0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_valve_turn_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_Out) // FUNCTION: SHH 0x10b15170 // FUNCTION: SHH360 0x82e0c0c8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15250 // FUNCTION: SHH360 0x82e02610
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } } if ((c.IMS_TypeName() == TIDStringLiteral("Nightmaredoor"))) { c.AnimCam_StandardPlay(c.IMS_NMD_Out_CAM, 0.0f, 0.0f, false, ITP_NONE, true); } c.IMS_ClearIMS();) // FUNCTION: SHH360 0x82e02618
#else
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IsMap("m06_SGTown3b")) { c.SoundStop(c.sfxSewer_Door_Open); c.SoundPlay(c.sfxSewer_Door_Close, 1.0f); } else { if (c.IsMap("m14_lair")) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } } if ((c.IMS_TypeName() == TIDStringLiteral("Nightmaredoor"))) { c.AnimCam_StandardPlay(c.IMS_NMD_Out_CAM, 0.0f, 0.0f, false, ITP_NONE, true); } c.IMS_ClearIMS();) // FUNCTION: SHH 0x10b15270
#endif

















	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b15420 // FUNCTION: SHH360 0x82e027f0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.AnimCam_Stop();) // FUNCTION: SHH 0x10b15450 // FUNCTION: SHH360 0x82e02800
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_Out, char_script_Human, TFrameRangeCondition condition(0, 44, -1), ) // FUNCTION: SHH 0x10b15480 // FUNCTION: SHH360 0x82e02840
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_Out, char_script_Human) // FUNCTION: SHH 0x10b154a0 // FUNCTION: SHH360 0x82e02848

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_Out) // FUNCTION: SHH360 0x82e16c30



short sq_idx_ValveTurn_NightmareDoor;
SCRIPT_SEQUENCE(seq_ValveTurn_NightmareDoor, char_script_Human, "ValveTurn_NightmareDoor", sq_idx_ValveTurn_NightmareDoor) // FUNCTION: SHH 0x10b154d0 // FUNCTION: SHH360 0x82e16c80

SCRIPT_SEQUENCE_INIT(seq_ValveTurn_NightmareDoor) // FUNCTION: SHH 0x10b15520 // FUNCTION: SHH360 0x82e0c1c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Valve_Turn";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurn_NightmareDoor) // FUNCTION: SHH 0x10b15550 // FUNCTION: SHH360 0x82e0c1e8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15610 // FUNCTION: SHH360 0x82e02850
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_NMD_Turn_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b15630 // FUNCTION: SHH360 0x82e02858


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("OutNew", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b15670 // FUNCTION: SHH360 0x82e02880



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurn_NightmareDoor, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b156a0 // FUNCTION: SHH360 0x82e028a0
SCRIPT_SEQUENCE_TICK(seq_ValveTurn_NightmareDoor, char_script_Human) // FUNCTION: SHH 0x10b156c0 // FUNCTION: SHH360 0x82e028a8






SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurn_NightmareDoor) // FUNCTION: SHH360 0x82e16ce8



short sq_idx_ValveTurnMash_In;
SCRIPT_SEQUENCE(seq_ValveTurnMash_In, char_script_Human, "ValveTurnMash_In", sq_idx_ValveTurnMash_In) // FUNCTION: SHH 0x10b156f0 // FUNCTION: SHH360 0x82e16d38

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_In) // FUNCTION: SHH 0x10b15740 // FUNCTION: SHH360 0x82e0c2c0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_in";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_In) // FUNCTION: SHH 0x10b15770 // FUNCTION: SHH360 0x82e0c2e8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15830 // FUNCTION: SHH360 0x82e028b0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);
		c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b15850 // FUNCTION: SHH360 0x82e028b8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.GetCharacterClass(0) == 3 || c.IMS_TypeName() == TIDStringLiteral("OneRotate") || c.IMS_TypeName() == TIDStringLiteral("NightmareDoor")) { c.IMS_SwitchState("Turn", "attachmentPoint1", false); } else { c.IMS_SwitchState("Idle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b15890 // FUNCTION: SHH360 0x82e02900








	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b15b40 // FUNCTION: SHH360 0x82e02a98
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_In, char_script_Human) // FUNCTION: SHH 0x10b15b60 // FUNCTION: SHH360 0x82e02aa0


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_In) // FUNCTION: SHH360 0x82e16da0



short sq_idx_ValveTurnMash_Idle;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Idle, char_script_Human, "ValveTurnMash_Idle", sq_idx_ValveTurnMash_Idle) // FUNCTION: SHH 0x10b15b90 // FUNCTION: SHH360 0x82e16df0

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Idle) // FUNCTION: SHH 0x10b15be0 // FUNCTION: SHH360 0x82e0c3c0
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_idle";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Idle) // FUNCTION: SHH 0x10b15c20 // FUNCTION: SHH360 0x82e0c3f8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15ce0 // FUNCTION: SHH360 0x82e02aa8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.DisplayButtonPressPrompt(true, 0);) // FUNCTION: SHH 0x10b15d00 // FUNCTION: SHH360 0x82e02ab0



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b15d40 // FUNCTION: SHH360 0x82e02af8


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b15d70 // FUNCTION: SHH360 0x82e02b08
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Idle, char_script_Human) // FUNCTION: SHH 0x10b15d90 // FUNCTION: SHH360 0x82e02b10
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false);
	}
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2))
	{
		c.iButtonPressCounter = c.iButtonPressCounter + 1;
	}
	if (c.iButtonPressCounter >= 2)
	{
		c.IMS_SwitchState("Turn", "attachmentPoint1", false);
	}
	if (c.gbCommand_WasOn(6, 5, 0, 2))
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false);
	}

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Idle) // FUNCTION: SHH360 0x82e16e58




























short sq_idx_ValveTurnMash_Rotate;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate, char_script_Human, "ValveTurnMash_Rotate", sq_idx_ValveTurnMash_Rotate) // FUNCTION: SHH 0x10b15e80 // FUNCTION: SHH360 0x82e16ea8

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate) // FUNCTION: SHH 0x10b15ed0 // FUNCTION: SHH360 0x82e0c4d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate) // FUNCTION: SHH 0x10b15f00 // FUNCTION: SHH360 0x82e0c4f8

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b15fe0 // FUNCTION: SHH360 0x82e02c30
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b16000 // FUNCTION: SHH360 0x82e02c38




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b16270 // FUNCTION: SHH360 0x82e02de8


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() == TIDStringLiteral("OneRotate"))) { c.DisplayButtonPressPrompt(false, -1); c.IMS_SwitchState("Out", "attachmentPoint1", false); c.BlendFromCommittedState(-1, -1); } else { c.IMS_SwitchState("Turn2", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b162a0 // FUNCTION: SHH360 0x82e02df8









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b163e0 // FUNCTION: SHH360 0x82e02ef0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate, char_script_Human) // FUNCTION: SHH 0x10b16400 // FUNCTION: SHH360 0x82e02ef8
	c.Valve_TurnStruggle();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate) // FUNCTION: SHH360 0x82e16f10



short sq_idx_ValveTurnMash_Rotate2;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate2, char_script_Human, "ValveTurnMash_Rotate2", sq_idx_ValveTurnMash_Rotate2) // FUNCTION: SHH 0x10b16430 // FUNCTION: SHH360 0x82e16f60

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate2) // FUNCTION: SHH 0x10b16480 // FUNCTION: SHH360 0x82e0c5e8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate2) // FUNCTION: SHH 0x10b164b0 // FUNCTION: SHH360 0x82e0c610
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b16590 // FUNCTION: SHH360 0x82e02f30
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b165b0 // FUNCTION: SHH360 0x82e02f38




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b16820 // FUNCTION: SHH360 0x82e030e8


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn3", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b16850 // FUNCTION: SHH360 0x82e030f8


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b16880 // FUNCTION: SHH360 0x82e03118
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate2, char_script_Human) // FUNCTION: SHH 0x10b168a0 // FUNCTION: SHH360 0x82e03120
	c.Valve_TurnStruggle();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate2) // FUNCTION: SHH360 0x82e16fc8



short sq_idx_ValveTurnMash_Rotate3;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate3, char_script_Human, "ValveTurnMash_Rotate3", sq_idx_ValveTurnMash_Rotate3) // FUNCTION: SHH 0x10b168d0 // FUNCTION: SHH360 0x82e17018

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate3) // FUNCTION: SHH 0x10b16920 // FUNCTION: SHH360 0x82e0c700
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate3) // FUNCTION: SHH 0x10b16950 // FUNCTION: SHH360 0x82e0c728
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b16a30 // FUNCTION: SHH360 0x82e03158
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", false, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankB); c.SoundPlay(c.sfxSewer_Door_CrankF, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Close); c.SoundPlay(c.sfxLair_Gate_Open, 1.0f); } }) // FUNCTION: SHH 0x10b16a50 // FUNCTION: SHH360 0x82e03160




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b16cc0 // FUNCTION: SHH360 0x82e03310


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() != TIDStringLiteral("CrankRotate"))) { c.DisplayButtonPressPrompt(false, -1); c.IMS_SwitchState("Out", "attachmentPoint1", false); c.Blend(sq_idx_ValveTurnMash_Out, 0, 10, false); } else { c.IMS_SwitchState("HoldOpen", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b16cf0 // FUNCTION: SHH360 0x82e03320









	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b16e40 // FUNCTION: SHH360 0x82e03420
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate3, char_script_Human) // FUNCTION: SHH 0x10b16e60 // FUNCTION: SHH360 0x82e03428
	c.Valve_TurnStruggle();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate3) // FUNCTION: SHH360 0x82e17080



short sq_idx_ValveTurnMash_RotateReverse;
SCRIPT_SEQUENCE(seq_ValveTurnMash_RotateReverse, char_script_Human, "ValveTurnMash_RotateReverse", sq_idx_ValveTurnMash_RotateReverse) // FUNCTION: SHH 0x10b16e90 // FUNCTION: SHH360 0x82e170d0

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_RotateReverse) // FUNCTION: SHH 0x10b16ee0 // FUNCTION: SHH360 0x82e0c818
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_RotateReverse) // FUNCTION: SHH 0x10b16f10 // FUNCTION: SHH360 0x82e0c840

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b170e0 // FUNCTION: SHH360 0x82e03460
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.iButtonPressCounter = 0; c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b17100 // FUNCTION: SHH360 0x82e03468





	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b17380 // FUNCTION: SHH360 0x82e03620


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.DisplayButtonPressPrompt(false, -1);
		c.IMS_SwitchState("OutEarly", "attachmentPoint1", false);

		c.Blend(sq_idx_ValveTurnMash_Out_Early, 0, 10, false);) // FUNCTION: SHH 0x10b173b0 // FUNCTION: SHH360 0x82e03630
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10b17400 // FUNCTION: SHH360 0x82e036a0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(0, 0, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10b17420 // FUNCTION: SHH360 0x82e036a8

	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b17450 // FUNCTION: SHH360 0x82e036c0
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_RotateReverse, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b17470 // FUNCTION: SHH360 0x82e036c8
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_RotateReverse, char_script_Human) // FUNCTION: SHH 0x10b17490 // FUNCTION: SHH360 0x82e036d0
	c.Valve_TurnStruggleReverse();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_RotateReverse) // FUNCTION: SHH360 0x82e17138



short sq_idx_ValveTurnMash_Rotate2Reverse;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, "ValveTurnMash_Rotate2Reverse", sq_idx_ValveTurnMash_Rotate2Reverse) // FUNCTION: SHH 0x10b174c0 // FUNCTION: SHH360 0x82e17188

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate2Reverse) // FUNCTION: SHH 0x10b17510 // FUNCTION: SHH360 0x82e0ca00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate2Reverse) // FUNCTION: SHH 0x10b17540 // FUNCTION: SHH360 0x82e0ca28
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b17620 // FUNCTION: SHH360 0x82e03708
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b17640 // FUNCTION: SHH360 0x82e03710




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b178b0 // FUNCTION: SHH360 0x82e038c0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("TurnReverse", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b178e0 // FUNCTION: SHH360 0x82e038d0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate2Reverse, char_script_Human, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10b17910 // FUNCTION: SHH360 0x82e038f0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate2Reverse, char_script_Human) // FUNCTION: SHH 0x10b17930 // FUNCTION: SHH360 0x82e038f8
	c.Valve_TurnStruggleReverse();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate2Reverse) // FUNCTION: SHH360 0x82e171f0



short sq_idx_ValveTurnMash_Rotate3Reverse;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, "ValveTurnMash_Rotate3Reverse", sq_idx_ValveTurnMash_Rotate3Reverse) // FUNCTION: SHH 0x10b17960 // FUNCTION: SHH360 0x82e17240

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Rotate3Reverse) // FUNCTION: SHH 0x10b179b0 // FUNCTION: SHH360 0x82e0cb18
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_turn";


SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Rotate3Reverse) // FUNCTION: SHH 0x10b179e0 // FUNCTION: SHH360 0x82e0cb40
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b17ac0 // FUNCTION: SHH360 0x82e03930
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_MeshAnimation("ims_crankvalve_turn", true, c.Sequence_GetTick(0), -1, -1, 1.0f, 0.0f, true, false); c.DisplayButtonPressPrompt(true, 0); if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate"))) { c.SoundStop(c.sfxSewer_Door_CrankF); c.SoundPlay(c.sfxSewer_Door_CrankB, 1.0f); } else { if ((c.IMS_TypeName() == TIDStringLiteral("CrankRotate_Lair"))) { c.SoundStop(c.sfxLair_Gate_Open); c.SoundPlay(c.sfxLair_Gate_Close, 1.0f); } }) // FUNCTION: SHH 0x10b17ae0 // FUNCTION: SHH360 0x82e03938




	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b17d50 // FUNCTION: SHH360 0x82e03ae8


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Turn2Reverse", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b17d80 // FUNCTION: SHH360 0x82e03af8


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Rotate3Reverse, char_script_Human, TFrameRangeCondition condition(-1, 0, -1), ) // FUNCTION: SHH 0x10b17db0 // FUNCTION: SHH360 0x82e03b18
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Rotate3Reverse, char_script_Human) // FUNCTION: SHH 0x10b17dd0 // FUNCTION: SHH360 0x82e03b20
	c.Valve_TurnStruggleReverse();

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Rotate3Reverse) // FUNCTION: SHH360 0x82e172a8



short sq_idx_ValveTurnMash_Hold_Open;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Hold_Open, char_script_Human, "ValveTurnMash_Hold_Open", sq_idx_ValveTurnMash_Hold_Open) // FUNCTION: SHH 0x10b17e00 // FUNCTION: SHH360 0x82e172f8

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Hold_Open) // FUNCTION: SHH 0x10b17e50 // FUNCTION: SHH360 0x82e0cc30
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_alx_crankvalve_hold";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Hold_Open) // FUNCTION: SHH 0x10b17ea0 // FUNCTION: SHH360 0x82e0cc70
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b17f60 // FUNCTION: SHH360 0x82e03b58
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0.0f; c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b17f80 // FUNCTION: SHH360 0x82e03b60



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.tTimeInIMSTimer = 0.0f;) // FUNCTION: SHH 0x10b17fc0 // FUNCTION: SHH360 0x82e03bb0


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Hold_Open, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b17ff0 // FUNCTION: SHH360 0x82e03be0
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Hold_Open, char_script_Human) // FUNCTION: SHH 0x10b18010 // FUNCTION: SHH360 0x82e03be8
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out_Early, 0, 10, false);
	}
	if ((c.IMS_StateName() == TIDStringLiteral("Out")))
	{
		c.IMS_Interrupt();
		c.Blend(sq_idx_ValveTurnMash_Out_Early, 0, 10, false);
	}


SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Hold_Open) // FUNCTION: SHH360 0x82e17360



short sq_idx_ValveTurnMash_Out;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Out, char_script_Human, "ValveTurnMash_Out", sq_idx_ValveTurnMash_Out) // FUNCTION: SHH 0x10b18190 // FUNCTION: SHH360 0x82e173b0

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Out) // FUNCTION: SHH 0x10b181e0 // FUNCTION: SHH360 0x82e0cd48
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Out) // FUNCTION: SHH 0x10b18210 // FUNCTION: SHH360 0x82e0cd70
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b182f0 // FUNCTION: SHH360 0x82e03cd8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); if ((c.IMS_TypeName() == TIDStringLiteral("Nightmaredoor"))) { c.AnimCam_StandardPlay(c.IMS_NMD_Out_CAM, 0.0f, 0.0f, false, ITP_NONE, true); } c.IMS_ClearIMS();) // FUNCTION: SHH 0x10b18310 // FUNCTION: SHH360 0x82e03ce0








	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b18450 // FUNCTION: SHH360 0x82e03db8


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.AnimCam_Stop();) // FUNCTION: SHH 0x10b18480 // FUNCTION: SHH360 0x82e03dc8
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b184b0 // FUNCTION: SHH360 0x82e03e08
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Out, char_script_Human) // FUNCTION: SHH 0x10b184d0 // FUNCTION: SHH360 0x82e03e10

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Out) // FUNCTION: SHH360 0x82e17418



short sq_idx_ValveTurnMash_Out_Early;
SCRIPT_SEQUENCE(seq_ValveTurnMash_Out_Early, char_script_Human, "ValveTurnMash_Out_Early", sq_idx_ValveTurnMash_Out_Early) // FUNCTION: SHH 0x10b18500 // FUNCTION: SHH360 0x82e17468

SCRIPT_SEQUENCE_INIT(seq_ValveTurnMash_Out_Early) // FUNCTION: SHH 0x10b18550 // FUNCTION: SHH360 0x82e0ce60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_crankvalve_out";

SCRIPT_SEQUENCE_EVENTS(seq_ValveTurnMash_Out_Early) // FUNCTION: SHH 0x10b18580 // FUNCTION: SHH360 0x82e0ce88
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b18660 // FUNCTION: SHH360 0x82e03e18
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b18680 // FUNCTION: SHH360 0x82e03e20



	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b186b0 // FUNCTION: SHH360 0x82e03e30


	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.AnimCam_Stop();) // FUNCTION: SHH 0x10b186e0 // FUNCTION: SHH360 0x82e03e40
	SCRIPT_SEQUENCE_EVENT(seq_ValveTurnMash_Out_Early, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b18710 // FUNCTION: SHH360 0x82e03e80
SCRIPT_SEQUENCE_TICK(seq_ValveTurnMash_Out_Early, char_script_Human) // FUNCTION: SHH 0x10b18730 // FUNCTION: SHH360 0x82e03e88

SCRIPT_SEQUENCE_INSTANCE(seq_ValveTurnMash_Out_Early) // FUNCTION: SHH360 0x82e174d0








short sq_idx_WallTearDown_In;
SCRIPT_SEQUENCE(seq_WallTearDown_In, char_script_Human, "WallTearDown_In", sq_idx_WallTearDown_In) // FUNCTION: SHH 0x10b18760 // FUNCTION: SHH360 0x82e17520

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_In) // FUNCTION: SHH 0x10b187b0 // FUNCTION: SHH360 0x82e0cf78
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_In";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_In) // FUNCTION: SHH 0x10b187e0 // FUNCTION: SHH360 0x82e0cfa0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b188a0 // FUNCTION: SHH360 0x82e03e90
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_RandomPlay(c.ims_alx_weakwall_in_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b188c0 // FUNCTION: SHH360 0x82e03e98



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Hud_TriggerStrugglePrompt(5);

		c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b18910 // FUNCTION: SHH360 0x82e03ef8
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b18950 // FUNCTION: SHH360 0x82e03f48
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_In, char_script_Human) // FUNCTION: SHH 0x10b18970 // FUNCTION: SHH360 0x82e03f50

SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_In) // FUNCTION: SHH360 0x82e17588



short sq_idx_WallTearDown_Idle;
SCRIPT_SEQUENCE(seq_WallTearDown_Idle, char_script_Human, "WallTearDown_Idle", sq_idx_WallTearDown_Idle) // FUNCTION: SHH 0x10b189a0 // FUNCTION: SHH360 0x82e175d8

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Idle) // FUNCTION: SHH 0x10b189f0 // FUNCTION: SHH360 0x82e0d078
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Idle) // FUNCTION: SHH 0x10b18a30 // FUNCTION: SHH360 0x82e0d0b0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b18af0 // FUNCTION: SHH360 0x82e03f58
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_idle_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.AnimCam_SetLooping(true);) // FUNCTION: SHH 0x10b18b10 // FUNCTION: SHH360 0x82e03f60




	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b18b80 // FUNCTION: SHH360 0x82e03fd8





	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b18bb0 // FUNCTION: SHH360 0x82e04020
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Idle, char_script_Human) // FUNCTION: SHH 0x10b18bd0 // FUNCTION: SHH360 0x82e04028
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Tug", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } }










SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Idle) // FUNCTION: SHH360 0x82e17640



short sq_idx_WallTearDown_Tug;
SCRIPT_SEQUENCE(seq_WallTearDown_Tug, char_script_Human, "WallTearDown_Tug", sq_idx_WallTearDown_Tug) // FUNCTION: SHH 0x10b18c90 // FUNCTION: SHH360 0x82e17690

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Tug) // FUNCTION: SHH 0x10b18ce0 // FUNCTION: SHH360 0x82e0d188
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_Tug";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Tug) // FUNCTION: SHH 0x10b18d10 // FUNCTION: SHH360 0x82e0d1b0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b18e90 // FUNCTION: SHH360 0x82e04108
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_tug_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x10b18eb0 // FUNCTION: SHH360 0x82e04110



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b18f10 // FUNCTION: SHH360 0x82e04170





	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b18f40 // FUNCTION: SHH360 0x82e041b8


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TFrameRangeCondition condition(0, 11, -1), ) // FUNCTION: SHH 0x10b18f70 // FUNCTION: SHH360 0x82e041d8
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TFrameRangeCondition condition(12, 12, 0), if (c.iButtonPressCounter >= 1) { c.IMS_SwitchState("Struggle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b18f90 // FUNCTION: SHH360 0x82e041e0



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Tug, char_script_Human, TFrameRangeCondition condition(13, -1, -1), ) // FUNCTION: SHH 0x10b18fd0 // FUNCTION: SHH360 0x82e04210
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Tug, char_script_Human) // FUNCTION: SHH 0x10b18ff0 // FUNCTION: SHH360 0x82e04218
	if (c.gbCommand_WasOn(5, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Tug) // FUNCTION: SHH360 0x82e176f8



short sq_idx_WallTearDown_Struggle;
SCRIPT_SEQUENCE(seq_WallTearDown_Struggle, char_script_Human, "WallTearDown_Struggle", sq_idx_WallTearDown_Struggle) // FUNCTION: SHH 0x10b19040 // FUNCTION: SHH360 0x82e17748

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Struggle) // FUNCTION: SHH 0x10b19090 // FUNCTION: SHH360 0x82e0d320
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_WeakWall_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Struggle) // FUNCTION: SHH 0x10b190c0 // FUNCTION: SHH360 0x82e0d348
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b191a0 // FUNCTION: SHH360 0x82e04278
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_struggle_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.SoundPlay(c.sfxBrick_Struggle, 1.0f);) // FUNCTION: SHH 0x10b191c0 // FUNCTION: SHH360 0x82e04280



	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), if (!c.IMS_IsUsingIMS(0)) { c.Hud_UntriggerStrugglePrompt(); } c.SoundStop(c.sfxBrick_Struggle);) // FUNCTION: SHH 0x10b19230 // FUNCTION: SHH360 0x82e042f0








	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Break", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b19280 // FUNCTION: SHH360 0x82e04348


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b192b0 // FUNCTION: SHH360 0x82e04368
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Struggle, char_script_Human) // FUNCTION: SHH 0x10b192d0 // FUNCTION: SHH360 0x82e04370
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(5, 15, 0, 2)) { c.Blend(sq_idx_WallTearDown_Tug, 13, 12, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Struggle) // FUNCTION: SHH360 0x82e177b0



short sq_idx_WallTearDown_Break;
SCRIPT_SEQUENCE(seq_WallTearDown_Break, char_script_Human, "WallTearDown_Break", sq_idx_WallTearDown_Break) // FUNCTION: SHH 0x10b19340 // FUNCTION: SHH360 0x82e17800

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Break) // FUNCTION: SHH 0x10b19390 // FUNCTION: SHH360 0x82e0d438
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_weakwall_break";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Break) // FUNCTION: SHH 0x10b193c0 // FUNCTION: SHH360 0x82e0d460
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b194a0 // FUNCTION: SHH360 0x82e043f0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_break_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b194c0 // FUNCTION: SHH360 0x82e043f8




	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b19520 // FUNCTION: SHH360 0x82e04468





	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b19550 // FUNCTION: SHH360 0x82e044b0


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Break, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b19580 // FUNCTION: SHH360 0x82e044c0
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Break, char_script_Human) // FUNCTION: SHH 0x10b195a0 // FUNCTION: SHH360 0x82e044c8

SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Break) // FUNCTION: SHH360 0x82e17868



short sq_idx_WallTearDown_Out;
SCRIPT_SEQUENCE(seq_WallTearDown_Out, char_script_Human, "WallTearDown_Out", sq_idx_WallTearDown_Out) // FUNCTION: SHH 0x10b195d0 // FUNCTION: SHH360 0x82e178b8

SCRIPT_SEQUENCE_INIT(seq_WallTearDown_Out) // FUNCTION: SHH 0x10b19620 // FUNCTION: SHH360 0x82e0d550
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "IMS_ALX_WeakWall_Out";

SCRIPT_SEQUENCE_EVENTS(seq_WallTearDown_Out) // FUNCTION: SHH 0x10b19650 // FUNCTION: SHH360 0x82e0d578
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19710 // FUNCTION: SHH360 0x82e044d0
	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_UntriggerStrugglePrompt(); c.nLastCameraPath = c.AnimCam_PreferLastPath(c.ims_alx_weakwall_out_cam, c.nLastCameraPath, 0.0f, 0.0f, false, ITP_LINEAR, true); c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b19730 // FUNCTION: SHH360 0x82e044d8




	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b19790 // FUNCTION: SHH360 0x82e04548


	SCRIPT_SEQUENCE_EVENT(seq_WallTearDown_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b197c0 // FUNCTION: SHH360 0x82e04558
SCRIPT_SEQUENCE_TICK(seq_WallTearDown_Out, char_script_Human) // FUNCTION: SHH 0x10b197e0 // FUNCTION: SHH360 0x82e04560

SCRIPT_SEQUENCE_INSTANCE(seq_WallTearDown_Out) // FUNCTION: SHH360 0x82e17920










short sq_idx_PipePry_In;
SCRIPT_SEQUENCE(seq_PipePry_In, char_script_Human, "PipePry_In", sq_idx_PipePry_In) // FUNCTION: SHH 0x10b19810 // FUNCTION: SHH360 0x82e17970

SCRIPT_SEQUENCE_INIT(seq_PipePry_In) // FUNCTION: SHH 0x10b19860 // FUNCTION: SHH360 0x82e0d650
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_In";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_In) // FUNCTION: SHH 0x10b19890 // FUNCTION: SHH360 0x82e0d678
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19950 // FUNCTION: SHH360 0x82e04568
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); c.AnimCam_StandardPlay(c.IMS_ALX_Pry_In_CAM, 0.5f, 0.0f, false, ITP_LINEAR, true);) // FUNCTION: SHH 0x10b19970 // FUNCTION: SHH360 0x82e04570



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b199c0 // FUNCTION: SHH360 0x82e045d0


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b199f0 // FUNCTION: SHH360 0x82e045f0
SCRIPT_SEQUENCE_TICK(seq_PipePry_In, char_script_Human) // FUNCTION: SHH 0x10b19a10 // FUNCTION: SHH360 0x82e045f8

SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_In) // FUNCTION: SHH360 0x82e179d8



short sq_idx_PipePry_Idle;
SCRIPT_SEQUENCE(seq_PipePry_Idle, char_script_Human, "PipePry_Idle", sq_idx_PipePry_Idle) // FUNCTION: SHH 0x10b19a40 // FUNCTION: SHH360 0x82e17a28

SCRIPT_SEQUENCE_INIT(seq_PipePry_Idle) // FUNCTION: SHH 0x10b19a90 // FUNCTION: SHH360 0x82e0d750
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Idle) // FUNCTION: SHH 0x10b19ad0 // FUNCTION: SHH360 0x82e0d788
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19b90 // FUNCTION: SHH360 0x82e04600
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Idle_CAM, 0.0f, 0.0f, false, ITP_LINEAR, true); c.AnimCam_SetLooping(true); c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x10b19bb0 // FUNCTION: SHH360 0x82e04608





	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b19c20 // FUNCTION: SHH360 0x82e04680


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b19c40 // FUNCTION: SHH360 0x82e04688
SCRIPT_SEQUENCE_TICK(seq_PipePry_Idle, char_script_Human) // FUNCTION: SHH 0x10b19c60 // FUNCTION: SHH360 0x82e04690
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Tug", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_SwitchState("Out", "attachmentPoint1", false); } }










SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Idle) // FUNCTION: SHH360 0x82e17a90



short sq_idx_PipePry_Tug;
SCRIPT_SEQUENCE(seq_PipePry_Tug, char_script_Human, "PipePry_Tug", sq_idx_PipePry_Tug) // FUNCTION: SHH 0x10b19d20 // FUNCTION: SHH360 0x82e17ae0

SCRIPT_SEQUENCE_INIT(seq_PipePry_Tug) // FUNCTION: SHH 0x10b19d70 // FUNCTION: SHH360 0x82e0d860
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Tug";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Tug) // FUNCTION: SHH 0x10b19da0 // FUNCTION: SHH360 0x82e0d888
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b19f20 // FUNCTION: SHH360 0x82e04770
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_TriggerStrugglePrompt(5); c.iButtonPressCounter = 0; c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Tug_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b19f40 // FUNCTION: SHH360 0x82e04778




	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b19f90 // FUNCTION: SHH360 0x82e047e0


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b19fb0 // FUNCTION: SHH360 0x82e047e8


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10b19fe0 // FUNCTION: SHH360 0x82e04808
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TFrameRangeCondition condition(24, 24, 0), if (c.iButtonPressCounter >= 1) { c.IMS_SwitchState("Struggle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b1a000 // FUNCTION: SHH360 0x82e04810



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Tug, char_script_Human, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10b1a040 // FUNCTION: SHH360 0x82e04840
SCRIPT_SEQUENCE_TICK(seq_PipePry_Tug, char_script_Human) // FUNCTION: SHH 0x10b1a060 // FUNCTION: SHH360 0x82e04848
	if (c.gbCommand_WasOn(5, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }


SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Tug) // FUNCTION: SHH360 0x82e17b48



short sq_idx_PipePry_Struggle;
SCRIPT_SEQUENCE(seq_PipePry_Struggle, char_script_Human, "PipePry_Struggle", sq_idx_PipePry_Struggle) // FUNCTION: SHH 0x10b1a0b0 // FUNCTION: SHH360 0x82e17b98

SCRIPT_SEQUENCE_INIT(seq_PipePry_Struggle) // FUNCTION: SHH 0x10b1a100 // FUNCTION: SHH360 0x82e0d9f8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Struggle) // FUNCTION: SHH 0x10b1a130 // FUNCTION: SHH360 0x82e0da20
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a210 // FUNCTION: SHH360 0x82e048a8
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Struggle_CAM, 0.0f, 0.0f, false, ITP_NONE, true); c.Hud_TriggerStrugglePrompt(5);) // FUNCTION: SHH 0x10b1a230 // FUNCTION: SHH360 0x82e048b0



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1a280 // FUNCTION: SHH360 0x82e04908


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Pry", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1a2a0 // FUNCTION: SHH360 0x82e04910


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1a2d0 // FUNCTION: SHH360 0x82e04930
SCRIPT_SEQUENCE_TICK(seq_PipePry_Struggle, char_script_Human) // FUNCTION: SHH 0x10b1a2f0 // FUNCTION: SHH360 0x82e04938
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(5, 15, 0, 2)) { c.Blend(sq_idx_PipePry_Tug, 25, 12, false); }


SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Struggle) // FUNCTION: SHH360 0x82e17c00



short sq_idx_PipePry_Pry;
SCRIPT_SEQUENCE(seq_PipePry_Pry, char_script_Human, "PipePry_Pry", sq_idx_PipePry_Pry) // FUNCTION: SHH 0x10b1a360 // FUNCTION: SHH360 0x82e17c50

SCRIPT_SEQUENCE_INIT(seq_PipePry_Pry) // FUNCTION: SHH 0x10b1a3b0 // FUNCTION: SHH360 0x82e0db10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Pry) // FUNCTION: SHH 0x10b1a3e0 // FUNCTION: SHH360 0x82e0db38
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a4a0 // FUNCTION: SHH360 0x82e049b8
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(1); c.AnimCam_StandardPlay(c.IMS_ALX_Pry_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1a4c0 // FUNCTION: SHH360 0x82e049c0



	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1a510 // FUNCTION: SHH360 0x82e04a18


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Pry, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1a540 // FUNCTION: SHH360 0x82e04a28
SCRIPT_SEQUENCE_TICK(seq_PipePry_Pry, char_script_Human) // FUNCTION: SHH 0x10b1a560 // FUNCTION: SHH360 0x82e04a30

SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Pry) // FUNCTION: SHH360 0x82e17cb8



short sq_idx_PipePry_Out;
SCRIPT_SEQUENCE(seq_PipePry_Out, char_script_Human, "PipePry_Out", sq_idx_PipePry_Out) // FUNCTION: SHH 0x10b1a590 // FUNCTION: SHH360 0x82e17d08

SCRIPT_SEQUENCE_INIT(seq_PipePry_Out) // FUNCTION: SHH 0x10b1a5e0 // FUNCTION: SHH360 0x82e0dc10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Pry_Out";

SCRIPT_SEQUENCE_EVENTS(seq_PipePry_Out) // FUNCTION: SHH 0x10b1a610 // FUNCTION: SHH360 0x82e0dc38
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a6d0 // FUNCTION: SHH360 0x82e04a38
	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_Pry_Out_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1a6f0 // FUNCTION: SHH360 0x82e04a40


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1a730 // FUNCTION: SHH360 0x82e04a68


	SCRIPT_SEQUENCE_EVENT(seq_PipePry_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1a760 // FUNCTION: SHH360 0x82e04a78
SCRIPT_SEQUENCE_TICK(seq_PipePry_Out, char_script_Human) // FUNCTION: SHH 0x10b1a780 // FUNCTION: SHH360 0x82e04a80

SCRIPT_SEQUENCE_INSTANCE(seq_PipePry_Out) // FUNCTION: SHH360 0x82e17d70










short sq_idx_FleshWall_In;
SCRIPT_SEQUENCE(seq_FleshWall_In, char_script_Human, "FleshWall_In", sq_idx_FleshWall_In) // FUNCTION: SHH 0x10b1a7b0 // FUNCTION: SHH360 0x82e17dc0

SCRIPT_SEQUENCE_INIT(seq_FleshWall_In) // FUNCTION: SHH 0x10b1a800 // FUNCTION: SHH360 0x82e0dd10
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_In";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_In) // FUNCTION: SHH 0x10b1a830 // FUNCTION: SHH360 0x82e0dd38
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1a990 // FUNCTION: SHH360 0x82e04a88
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); c.AnimCam_StandardPlay(c.ims_alx_fleshwall_in_cam, 0.5f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1a9b0 // FUNCTION: SHH360 0x82e04a90



	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() != TIDStringLiteral("FleshWall"))) { c.IMS_SwitchState("Cut", "attachmentPoint1", false); } else { c.IMS_SwitchState("Idle", "attachmentPoint1", false); c.Hud_TriggerStrugglePrompt(5); }) // FUNCTION: SHH 0x10b1aa00 // FUNCTION: SHH360 0x82e04af0















	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10b1ab40 // FUNCTION: SHH360 0x82e04bc8
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TFrameRangeCondition condition(31, 31, 0), if ((c.IMS_TypeName() == TIDStringLiteral("FleshWall"))) { c.SoundPlay(c.sfxFleshWall_Idle, 1.0f); c.FX_SpawnTransient(c.fxIMSFleshWallIn, TIDStringLiteral("IDS_FX_BLOOD_IMPACT_STAB01")); c.FX_AttachBone(c.fxIMSFleshWallIn, TIDStringLiteral("Attachment_R"), false, 0); c.FX_SendEvent(c.fxIMSFleshWallIn, PEM_TRIGGER); }) // FUNCTION: SHH 0x10b1ab60 // FUNCTION: SHH360 0x82e04bd0







	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_In, char_script_Human, TFrameRangeCondition condition(32, -1, -1), ) // FUNCTION: SHH 0x10b1ad20 // FUNCTION: SHH360 0x82e04cf0
SCRIPT_SEQUENCE_TICK(seq_FleshWall_In, char_script_Human) // FUNCTION: SHH 0x10b1ad40 // FUNCTION: SHH360 0x82e04cf8

SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_In) // FUNCTION: SHH360 0x82e17e28



short sq_idx_FleshWall_Idle;
SCRIPT_SEQUENCE(seq_FleshWall_Idle, char_script_Human, "FleshWall_Idle", sq_idx_FleshWall_Idle) // FUNCTION: SHH 0x10b1ad70 // FUNCTION: SHH360 0x82e17e78

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Idle) // FUNCTION: SHH 0x10b1adc0 // FUNCTION: SHH360 0x82e0de90
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Idle";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Idle) // FUNCTION: SHH 0x10b1ae00 // FUNCTION: SHH360 0x82e0dec8
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1aee0 // FUNCTION: SHH360 0x82e04d00
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.ims_alx_fleshwall_idle_cam, 0.0f, 0.0f, false, ITP_NONE, true); c.tTimeInIMSTimer = 0;) // FUNCTION: SHH 0x10b1af00 // FUNCTION: SHH360 0x82e04d08




	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1af50 // FUNCTION: SHH360 0x82e04d68





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.AnimCam_StandardPlay(c.ims_alx_fleshwall_idle_cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1af80 // FUNCTION: SHH360 0x82e04db0


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Idle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1afc0 // FUNCTION: SHH360 0x82e04dd8
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Idle, char_script_Human) // FUNCTION: SHH 0x10b1afe0 // FUNCTION: SHH360 0x82e04de0
	if (c.IMS_TypeName() == TIDStringLiteral("FleshWall"))
	{
		if (!c.SoundIsPlaying(c.sfxFleshWall_Idle))
		{
			c.SoundPlay(c.sfxFleshWall_Idle, 1.0f);
		}
	}
	c.tTimeInIMSTimer++;
	if (c.tTimeInIMSTimer.time > 15.0f)
	{
		c.IMS_SwitchState("Out", "attachmentPoint1", false);
	}
	if (c.gbCommand_WasOn(5, 5, 0, 2))
	{
		c.IMS_SwitchState("Tug", "attachmentPoint1", false);
	}
	else
	{
		if (c.gbCommand_WasOn(6, 5, 0, 2))
		{
			c.IMS_SwitchState("Out", "attachmentPoint1", false);
		}
	}
SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Idle) // FUNCTION: SHH360 0x82e17ee0



short sq_idx_FleshWall_Tug;
SCRIPT_SEQUENCE(seq_FleshWall_Tug, char_script_Human, "FleshWall_Tug", sq_idx_FleshWall_Tug) // FUNCTION: SHH 0x10b1b1c0 // FUNCTION: SHH360 0x82e17f30

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Tug) // FUNCTION: SHH 0x10b1b210 // FUNCTION: SHH360 0x82e0dfb8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Tug";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Tug) // FUNCTION: SHH 0x10b1b240 // FUNCTION: SHH360 0x82e0dfe0
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1b3c0 // FUNCTION: SHH360 0x82e04f58
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_FleshWall_Tug_CAM, 0.0f, 0.0f, false, ITP_NONE, true); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b1b3e0 // FUNCTION: SHH360 0x82e04f60






	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1b430 // FUNCTION: SHH360 0x82e04fb0





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1b460 // FUNCTION: SHH360 0x82e04ff8


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TFrameRangeCondition condition(0, 15, -1), ) // FUNCTION: SHH 0x10b1b490 // FUNCTION: SHH360 0x82e05018
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TFrameRangeCondition condition(16, 16, 0), if (c.iButtonPressCounter >= 1) { c.IMS_SwitchState("Struggle", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b1b4b0 // FUNCTION: SHH360 0x82e05020



	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Tug, char_script_Human, TFrameRangeCondition condition(17, -1, -1), ) // FUNCTION: SHH 0x10b1b4f0 // FUNCTION: SHH360 0x82e05050
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Tug, char_script_Human) // FUNCTION: SHH 0x10b1b510 // FUNCTION: SHH360 0x82e05058
	if (c.gbCommand_WasOn(5, 0, 0, 2))
	{
		c.iButtonPressCounter = c.iButtonPressCounter + 1;
	}
	if (c.IMS_TypeName() == TIDStringLiteral("FleshWall"))
	{
		if (!c.SoundIsPlaying(c.sfxFleshWall_Idle))
		{
			c.SoundPlay(c.sfxFleshWall_Idle, 1.0f);
		}
	}
SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Tug) // FUNCTION: SHH360 0x82e17f98



short sq_idx_FleshWall_Struggle;
SCRIPT_SEQUENCE(seq_FleshWall_Struggle, char_script_Human, "FleshWall_Struggle", sq_idx_FleshWall_Struggle) // FUNCTION: SHH 0x10b1b680 // FUNCTION: SHH360 0x82e17fe8

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Struggle) // FUNCTION: SHH 0x10b1b6d0 // FUNCTION: SHH360 0x82e0e150
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Struggle";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Struggle) // FUNCTION: SHH 0x10b1b700 // FUNCTION: SHH360 0x82e0e178
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1b7e0 // FUNCTION: SHH360 0x82e05158
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_ALX_FleshWall_Struggle_CAM, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1b800 // FUNCTION: SHH360 0x82e05160




	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		if (!c.IMS_IsUsingIMS(0)) c.Hud_UntriggerStrugglePrompt();) // FUNCTION: SHH 0x10b1b840 // FUNCTION: SHH360 0x82e05188





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.SoundStop(c.sfxFleshWall_Idle); c.IMS_SwitchState("Cut", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1b870 // FUNCTION: SHH360 0x82e051d0




	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1b8b0 // FUNCTION: SHH360 0x82e05220
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Struggle, char_script_Human) // FUNCTION: SHH 0x10b1b8d0 // FUNCTION: SHH360 0x82e05228
	if (c.Sequence_GetTick(0) > 15 && !c.gbCommand_WasOn(5, 15, 0, 2))
	{
		c.Blend(sq_idx_FleshWall_Tug, 17, 12, false);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Struggle) // FUNCTION: SHH360 0x82e18050



short sq_idx_FleshWall_Cut;
SCRIPT_SEQUENCE(seq_FleshWall_Cut, char_script_Human, "FleshWall_Cut", sq_idx_FleshWall_Cut) // FUNCTION: SHH 0x10b1b940 // FUNCTION: SHH360 0x82e180a0

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Cut) // FUNCTION: SHH 0x10b1b990 // FUNCTION: SHH360 0x82e0e268
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Cut";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Cut) // FUNCTION: SHH 0x10b1b9c0 // FUNCTION: SHH360 0x82e0e290
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1bb40 // FUNCTION: SHH360 0x82e052a8
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.Hud_UntriggerStrugglePrompt(); c.AnimCam_StandardPlay(c.ims_alx_fleshwall_cut_cam, 0.0f, 0.0f, false, ITP_NONE, true); c.IMS_SetInterruptionMode(1); if ((c.IMS_TypeName() == TIDStringLiteral("FleshWall"))) { c.FX_SpawnTransient(c.fxIMSFleshWallCut, TIDStringLiteral("IDS_FX_BLOOD_TEAR01")); c.FX_AttachBone(c.fxIMSFleshWallCut, TIDStringLiteral("Attachment_R"), false, 0); c.FX_SendEvent(c.fxIMSFleshWallCut, PEM_TRIGGER); }) // FUNCTION: SHH 0x10b1bb60 // FUNCTION: SHH360 0x82e052b0















	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b1bd60 // FUNCTION: SHH360 0x82e05420


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1bd80 // FUNCTION: SHH360 0x82e05430


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TFrameRangeCondition condition(0, 13, -1), ) // FUNCTION: SHH 0x10b1bdb0 // FUNCTION: SHH360 0x82e05440
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TFrameRangeCondition condition(14, 14, 0), if (c.IMS_TypeName() == TIDStringLiteral("FleshWall")) { c.FX_SendEvent(c.fxIMSFleshWallCut, PEM_FINISH); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("FleshWallCut"), TIDStringLiteral("bind_spine4")); }) // FUNCTION: SHH 0x10b1bdd0 // FUNCTION: SHH360 0x82e05448





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Cut, char_script_Human, TFrameRangeCondition condition(15, -1, -1), ) // FUNCTION: SHH 0x10b1bfa0 // FUNCTION: SHH360 0x82e05558
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Cut, char_script_Human) // FUNCTION: SHH 0x10b1bfc0 // FUNCTION: SHH360 0x82e05560

SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Cut) // FUNCTION: SHH360 0x82e18108



short sq_idx_FleshWall_Out;
SCRIPT_SEQUENCE(seq_FleshWall_Out, char_script_Human, "FleshWall_Out", sq_idx_FleshWall_Out) // FUNCTION: SHH 0x10b1bff0 // FUNCTION: SHH360 0x82e18158

SCRIPT_SEQUENCE_INIT(seq_FleshWall_Out) // FUNCTION: SHH 0x10b1c040 // FUNCTION: SHH360 0x82e0e400
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Fleshwall_Out";

SCRIPT_SEQUENCE_EVENTS(seq_FleshWall_Out) // FUNCTION: SHH 0x10b1c070 // FUNCTION: SHH360 0x82e0e428
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1c1d0 // FUNCTION: SHH360 0x82e05568
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Hud_UntriggerStrugglePrompt(); c.AnimCam_StandardPlay(c.ims_alx_fleshwall_out_cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1c1f0 // FUNCTION: SHH360 0x82e05570





	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1c240 // FUNCTION: SHH360 0x82e055c8


	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b1c270 // FUNCTION: SHH360 0x82e055d8
	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TFrameRangeCondition condition(20, 20, 0), if ((c.IMS_TypeName() == TIDStringLiteral("FleshWall"))) { c.SoundStop(c.sfxFleshWall_Idle); c.FX_SpawnTransient(c.fxIMSFleshWallOut, TIDStringLiteral("IDS_FX_BLOOD_REMOVE01")); c.FX_AttachBone(c.fxIMSFleshWallOut, TIDStringLiteral("Attachment_R"), false, 0); c.FX_SendEvent(c.fxIMSFleshWallOut, PEM_TRIGGER); }) // FUNCTION: SHH 0x10b1c290 // FUNCTION: SHH360 0x82e055e0







	SCRIPT_SEQUENCE_EVENT(seq_FleshWall_Out, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b1c450 // FUNCTION: SHH360 0x82e056f8
SCRIPT_SEQUENCE_TICK(seq_FleshWall_Out, char_script_Human) // FUNCTION: SHH 0x10b1c470 // FUNCTION: SHH360 0x82e05700

SCRIPT_SEQUENCE_INSTANCE(seq_FleshWall_Out) // FUNCTION: SHH360 0x82e181c0










short sq_idx_AxeWallSmash1;
SCRIPT_SEQUENCE(seq_AxeWallSmash1, char_script_Human, "AxeWallSmash1", sq_idx_AxeWallSmash1) // FUNCTION: SHH 0x10b1c4a0 // FUNCTION: SHH360 0x82e18210

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmash1) // FUNCTION: SHH 0x10b1c4f0 // FUNCTION: SHH360 0x82e0e580
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_BoardedDoor_Swing1";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmash1) // FUNCTION: SHH 0x10b1c520 // FUNCTION: SHH360 0x82e0e5a8
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1c730 // FUNCTION: SHH360 0x82e05708
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Swing1_Cam, 0.5f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1c750 // FUNCTION: SHH360 0x82e05710



	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle1", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1c7a0 // FUNCTION: SHH360 0x82e05770


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10b1c7d0 // FUNCTION: SHH360 0x82e05790
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(36, 36, 0), c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b1c7f0 // FUNCTION: SHH360 0x82e05798

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(37, 55, -1), ) // FUNCTION: SHH 0x10b1c820 // FUNCTION: SHH360 0x82e057b8
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(56, 56, 0), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b1c840 // FUNCTION: SHH360 0x82e057c0

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash1, char_script_Human, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x10b1c860 // FUNCTION: SHH360 0x82e057d0
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmash1, char_script_Human) // FUNCTION: SHH 0x10b1c880 // FUNCTION: SHH360 0x82e057d8

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmash1) // FUNCTION: SHH360 0x82e18278



short sq_idx_AxeWallSmashIdle1;
SCRIPT_SEQUENCE(seq_AxeWallSmashIdle1, char_script_Human, "AxeWallSmashIdle1", sq_idx_AxeWallSmashIdle1) // FUNCTION: SHH 0x10b1c8b0 // FUNCTION: SHH360 0x82e182c8

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmashIdle1) // FUNCTION: SHH 0x10b1c900 // FUNCTION: SHH360 0x82e0e790
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_alx_boardeddoor_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmashIdle1) // FUNCTION: SHH 0x10b1c940 // FUNCTION: SHH360 0x82e0e7c8
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1ca20 // FUNCTION: SHH360 0x82e057e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Idle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"), -1.0f); c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b1ca40 // FUNCTION: SHH360 0x82e057e8





	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"));) // FUNCTION: SHH 0x10b1cb20 // FUNCTION: SHH360 0x82e05888


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_PlayLast(); }) // FUNCTION: SHH 0x10b1cbb0 // FUNCTION: SHH360 0x82e058e0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1cc00 // FUNCTION: SHH360 0x82e05948
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmashIdle1, char_script_Human) // FUNCTION: SHH 0x10b1cc20 // FUNCTION: SHH360 0x82e05950
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_Change("Swing2", 0, false); c.BlendFromCommittedState(-1, -1); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Swing2", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Change("Swing2", 0, false); c.BlendFromCommittedState(-1, -1); } }














SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmashIdle1) // FUNCTION: SHH360 0x82e18330



short sq_idx_AxeWallSmash2;
SCRIPT_SEQUENCE(seq_AxeWallSmash2, char_script_Human, "AxeWallSmash2", sq_idx_AxeWallSmash2) // FUNCTION: SHH 0x10b1ccf0 // FUNCTION: SHH360 0x82e18380

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmash2) // FUNCTION: SHH 0x10b1cd40 // FUNCTION: SHH360 0x82e0e8b8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_BoardedDoor_Swing2";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmash2) // FUNCTION: SHH 0x10b1cd70 // FUNCTION: SHH360 0x82e0e8e0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1cf80 // FUNCTION: SHH360 0x82e05a58
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Swing2_Cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1cfa0 // FUNCTION: SHH360 0x82e05a60


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Idle2", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1cfe0 // FUNCTION: SHH360 0x82e05a88


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10b1d010 // FUNCTION: SHH360 0x82e05aa8
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b1d030 // FUNCTION: SHH360 0x82e05ab0

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(42, 60, -1), ) // FUNCTION: SHH 0x10b1d060 // FUNCTION: SHH360 0x82e05ad0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(61, 61, 0), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b1d080 // FUNCTION: SHH360 0x82e05ad8

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash2, char_script_Human, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10b1d0a0 // FUNCTION: SHH360 0x82e05ae8
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmash2, char_script_Human) // FUNCTION: SHH 0x10b1d0c0 // FUNCTION: SHH360 0x82e05af0

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmash2) // FUNCTION: SHH360 0x82e183e8



short sq_idx_AxeWallSmashIdle2;
SCRIPT_SEQUENCE(seq_AxeWallSmashIdle2, char_script_Human, "AxeWallSmashIdle2", sq_idx_AxeWallSmashIdle2) // FUNCTION: SHH 0x10b1d0f0 // FUNCTION: SHH360 0x82e18438

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmashIdle2) // FUNCTION: SHH 0x10b1d140 // FUNCTION: SHH360 0x82e0eac8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "ims_alx_boardeddoor_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmashIdle2) // FUNCTION: SHH 0x10b1d180 // FUNCTION: SHH360 0x82e0eb00
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1d260 // FUNCTION: SHH360 0x82e05af8
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTimeInIMSTimer = 0; c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Idle_Cam, 0.0f, 0.0f, false, ITP_NONE, true); c.Hud_TriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"), -1.0f); c.IMS_SetInterruptionMode(0);) // FUNCTION: SHH 0x10b1d280 // FUNCTION: SHH360 0x82e05b00





	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_HACK_EQUIPPED"));) // FUNCTION: SHH 0x10b1d360 // FUNCTION: SHH360 0x82e05ba0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_PlayLast(); }) // FUNCTION: SHH 0x10b1d3f0 // FUNCTION: SHH360 0x82e05bf8


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashIdle2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1d440 // FUNCTION: SHH360 0x82e05c60
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmashIdle2, char_script_Human) // FUNCTION: SHH 0x10b1d460 // FUNCTION: SHH360 0x82e05c68
	c.tTimeInIMSTimer++; if (c.tTimeInIMSTimer.time > 15.0f) { c.IMS_Change("Swing3", 0, false); c.BlendFromCommittedState(-1, -1); } if (c.gbCommand_WasOn(5, 5, 0, 2)) { c.IMS_SwitchState("Swing3", "attachmentPoint1", false); } else { if (c.gbCommand_WasOn(6, 5, 0, 2)) { c.IMS_Change("Swing3", 0, false); c.BlendFromCommittedState(-1, -1); } }















SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmashIdle2) // FUNCTION: SHH360 0x82e184a0



short sq_idx_AxeWallSmash3;
SCRIPT_SEQUENCE(seq_AxeWallSmash3, char_script_Human, "AxeWallSmash3", sq_idx_AxeWallSmash3) // FUNCTION: SHH 0x10b1d530 // FUNCTION: SHH360 0x82e184f0

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmash3) // FUNCTION: SHH 0x10b1d580 // FUNCTION: SHH360 0x82e0ebf0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_BoardedDoor_Swing3";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmash3) // FUNCTION: SHH 0x10b1d5b0 // FUNCTION: SHH360 0x82e0ec18
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1d7c0 // FUNCTION: SHH360 0x82e05d70
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Swing3_Cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1d7e0 // FUNCTION: SHH360 0x82e05d78


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1d820 // FUNCTION: SHH360 0x82e05da0


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b1d850 // FUNCTION: SHH360 0x82e05db0
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b1d870 // FUNCTION: SHH360 0x82e05db8

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(41, 60, -1), ) // FUNCTION: SHH 0x10b1d8a0 // FUNCTION: SHH360 0x82e05dd8
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(61, 61, 0), c.IMS_SetInterruptionMode(1);) // FUNCTION: SHH 0x10b1d8c0 // FUNCTION: SHH360 0x82e05de0

	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmash3, char_script_Human, TFrameRangeCondition condition(62, -1, -1), ) // FUNCTION: SHH 0x10b1d8e0 // FUNCTION: SHH360 0x82e05df0
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmash3, char_script_Human) // FUNCTION: SHH 0x10b1d900 // FUNCTION: SHH360 0x82e05df8

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmash3) // FUNCTION: SHH360 0x82e18558



short sq_idx_AxeWallSmashOut;
SCRIPT_SEQUENCE(seq_AxeWallSmashOut, char_script_Human, "AxeWallSmashOut", sq_idx_AxeWallSmashOut) // FUNCTION: SHH 0x10b1d930 // FUNCTION: SHH360 0x82e185a8

SCRIPT_SEQUENCE_INIT(seq_AxeWallSmashOut) // FUNCTION: SHH 0x10b1d980 // FUNCTION: SHH360 0x82e0ee00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_boardeddoor_idle";

SCRIPT_SEQUENCE_EVENTS(seq_AxeWallSmashOut) // FUNCTION: SHH 0x10b1d9b0 // FUNCTION: SHH360 0x82e0ee28
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1da70 // FUNCTION: SHH360 0x82e05e00
	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.IMS_BoardedDoor_Idle_Cam, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b1da90 // FUNCTION: SHH360 0x82e05e08


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1dad0 // FUNCTION: SHH360 0x82e05e30


	SCRIPT_SEQUENCE_EVENT(seq_AxeWallSmashOut, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1db00 // FUNCTION: SHH360 0x82e05e40
SCRIPT_SEQUENCE_TICK(seq_AxeWallSmashOut, char_script_Human) // FUNCTION: SHH 0x10b1db20 // FUNCTION: SHH360 0x82e05e48

SCRIPT_SEQUENCE_INSTANCE(seq_AxeWallSmashOut) // FUNCTION: SHH360 0x82e18610














short sq_idx_HoleStruggle_In;
SCRIPT_SEQUENCE(seq_HoleStruggle_In, char_script_Human, "HoleStruggle_In", sq_idx_HoleStruggle_In) // FUNCTION: SHH 0x10b1db50 // FUNCTION: SHH360 0x82e18660

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_In) // FUNCTION: SHH 0x10b1dba0 // FUNCTION: SHH360 0x82e0ef00
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_bunnyreach";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_In) // FUNCTION: SHH 0x10b1dbd0 // FUNCTION: SHH360 0x82e14b40
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1dc90 // FUNCTION: SHH360 0x82e05e50
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeDown(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_reach_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1dcb0 // FUNCTION: SHH360 0x82e0ef28










	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Struggle", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b1de30 // FUNCTION: SHH360 0x82e05e58


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1de60 // FUNCTION: SHH360 0x82e05e78
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_In, char_script_Human) // FUNCTION: SHH 0x10b1de80 // FUNCTION: SHH360 0x82e05e80

SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_In) // FUNCTION: SHH360 0x82e186c8



short sq_idx_HoleStruggle_Struggle;
SCRIPT_SEQUENCE(seq_HoleStruggle_Struggle, char_script_Human, "HoleStruggle_Struggle", sq_idx_HoleStruggle_Struggle) // FUNCTION: SHH 0x10b1deb0 // FUNCTION: SHH360 0x82e18718

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_Struggle) // FUNCTION: SHH 0x10b1df00 // FUNCTION: SHH360 0x82e0f018
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_struggle";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_Struggle) // FUNCTION: SHH 0x10b1df30 // FUNCTION: SHH360 0x82e14c18
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1e0b0 // FUNCTION: SHH360 0x82e05e88
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bInCoughLayer = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_struggle_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1e0d0 // FUNCTION: SHH360 0x82e0f040










	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.DisplayButtonPressPrompt(false, -1);

		c.bInCoughLayer = false;) // FUNCTION: SHH 0x10b1e250 // FUNCTION: SHH360 0x82e05e90
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.bInCoughLayer) { c.IMS_SwitchState("Fail", "attachmentPoint1", false); } else { c.IMS_SwitchState("Success", "attachmentPoint1", false); }) // FUNCTION: SHH 0x10b1e280 // FUNCTION: SHH360 0x82e05ed0






	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10b1e2d0 // FUNCTION: SHH360 0x82e05f08
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.DisplayButtonPressPrompt(true, -1);) // FUNCTION: SHH 0x10b1e2f0 // FUNCTION: SHH360 0x82e05f10

	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Struggle, char_script_Human, TFrameRangeCondition condition(31, -1, -1), ) // FUNCTION: SHH 0x10b1e320 // FUNCTION: SHH360 0x82e05f20
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_Struggle, char_script_Human) // FUNCTION: SHH 0x10b1e340 // FUNCTION: SHH360 0x82e05f28
	int iAnimTick = c.Sequence_GetTick(0);
	switch (iAnimTick)
	{
	case 0:
		c.PlayDialogLine("EJP", 0, false, false, 0);
	case 8:
		c.PlayDialogLine("EHG", 0, false, false, 0);
		c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 60:
		c.PlayDialogLine("EHG", 0, false, false, 0);
		c.PlayRumble("FallLite", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 160:
		c.PlayDialogLine("EHG", 0, false, false, 0);
		c.PlayRumble("Heartbeat4", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 250:
		c.PlayDialogLine("EJP", 0, false, false, 0);
		c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	}
	if (c.Sequence_GetTick(0) > 165 && !c.gbCommand_WasOn(c.iButtonPressID, 15, 0, 2))
	{
		c.bInCoughLayer = true;
		c.DisplayButtonPressPrompt(false, -1);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_Struggle) // FUNCTION: SHH360 0x82e18780



short sq_idx_HoleStruggle_Success;
SCRIPT_SEQUENCE(seq_HoleStruggle_Success, char_script_Human, "HoleStruggle_Success", sq_idx_HoleStruggle_Success) // FUNCTION: SHH 0x10b1e620 // FUNCTION: SHH360 0x82e187d0

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_Success) // FUNCTION: SHH 0x10b1e670 // FUNCTION: SHH360 0x82e0f108
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_bunnysucc";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_Success) // FUNCTION: SHH 0x10b1e6a0 // FUNCTION: SHH360 0x82e14d88
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1e820 // FUNCTION: SHH360 0x82e06490
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeUp(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_strug_bunnysucc_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); } c.Inventory_EquipID(c.Weapon_GetID("M01_Bunny"), true, 0, 0); c.Inventory_EquipID(c.Weapon_GetID("M01_Bunny"), true, 0, 0);) // FUNCTION: SHH 0x10b1e840 // FUNCTION: SHH360 0x82e0f130














	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false); c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false);) // FUNCTION: SHH 0x10b1ea00 // FUNCTION: SHH360 0x82e06498




	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1ea50 // FUNCTION: SHH360 0x82e064f0


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10b1ea80 // FUNCTION: SHH360 0x82e06500
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TFrameRangeCondition condition(1, 1, 0), c.Inventory_PlayAnimation("ims_rby_hole_strug_bunnysucc", c.Weapon_GetID("M01_Bunny"), 0.0f, 0, false, 1.0f);) // FUNCTION: SHH 0x10b1eaa0 // FUNCTION: SHH360 0x82e06508


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Success, char_script_Human, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10b1eaf0 // FUNCTION: SHH360 0x82e06588
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_Success, char_script_Human) // FUNCTION: SHH 0x10b1eb10 // FUNCTION: SHH360 0x82e06590

SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_Success) // FUNCTION: SHH360 0x82e18838



short sq_idx_HoleStruggle_Fail;
SCRIPT_SEQUENCE(seq_HoleStruggle_Fail, char_script_Human, "HoleStruggle_Fail", sq_idx_HoleStruggle_Fail) // FUNCTION: SHH 0x10b1eb40 // FUNCTION: SHH360 0x82e18888

SCRIPT_SEQUENCE_INIT(seq_HoleStruggle_Fail) // FUNCTION: SHH 0x10b1eb90 // FUNCTION: SHH360 0x82e0f270
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_fail1";

SCRIPT_SEQUENCE_EVENTS(seq_HoleStruggle_Fail) // FUNCTION: SHH 0x10b1ebc0 // FUNCTION: SHH360 0x82e14ef0
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1ee20 // FUNCTION: SHH360 0x82e06598
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_strug_fail1_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1ee40 // FUNCTION: SHH360 0x82e0f298









	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b1efb0 // FUNCTION: SHH360 0x82e065a0


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(0, 0, 0), c.PlayDialogLine("PGH", 0, false, false, 0);) // FUNCTION: SHH 0x10b1efe0 // FUNCTION: SHH360 0x82e065b0

	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(1, 18, -1), ) // FUNCTION: SHH 0x10b1f010 // FUNCTION: SHH360 0x82e065d0
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.PlayDialogLine("SCM", 0, false, false, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x7000000, TIDStringLiteral("ArmTornOff"), TIDStringLiteral("bind_rightArmRoll1"));) // FUNCTION: SHH 0x10b1f030 // FUNCTION: SHH360 0x82e065d8


	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(20, 69, -1), ) // FUNCTION: SHH 0x10b1f130 // FUNCTION: SHH360 0x82e06688
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(70, 70, 0),
		c.bDoNotSetDeathAnimation = true;
		c.IMS_ClearIMS();
		c.Damage_Kill();) // FUNCTION: SHH 0x10b1f150 // FUNCTION: SHH360 0x82e06690
	SCRIPT_SEQUENCE_EVENT(seq_HoleStruggle_Fail, char_script_Human, TFrameRangeCondition condition(71, -1, -1), ) // FUNCTION: SHH 0x10b1f180 // FUNCTION: SHH360 0x82e066d0
SCRIPT_SEQUENCE_TICK(seq_HoleStruggle_Fail, char_script_Human) // FUNCTION: SHH 0x10b1f1a0 // FUNCTION: SHH360 0x82e066d8

SCRIPT_SEQUENCE_INSTANCE(seq_HoleStruggle_Fail) // FUNCTION: SHH360 0x82e188f0










short sq_idx_Sentinel_Struggle_In;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle_In, char_script_Human, "Sentinel_Struggle_In", sq_idx_Sentinel_Struggle_In) // FUNCTION: SHH 0x10b1f1d0 // FUNCTION: SHH360 0x82e18940

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle_In) // FUNCTION: SHH 0x10b1f220 // FUNCTION: SHH360 0x82e0f378
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_reach";

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle_In) // FUNCTION: SHH 0x10b1f250 // FUNCTION: SHH360 0x82e15120
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1f330 // FUNCTION: SHH360 0x82e066e0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.IMS_TypeName() == TIDStringLiteral("SentinelSolved")) { c.SoundPlay(c.sfxSentinelSolvedEnter, 1.0f); } c.Inventory_FadeDown(-1.0f); c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_Sentinel_reach_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1f350 // FUNCTION: SHH360 0x82e0f3a0














	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b1f610 // FUNCTION: SHH360 0x82e066e8


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_TypeName() == TIDStringLiteral("SentinelSolved"))) { c.IMS_SwitchState("Solved", "sentinelAttachmentPoint", false); } else { c.IMS_SwitchState("Struggle", "sentinelAttachmentPoint", false); }) // FUNCTION: SHH 0x10b1f640 // FUNCTION: SHH360 0x82e066f8





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b1f770 // FUNCTION: SHH360 0x82e067c0
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle_In, char_script_Human) // FUNCTION: SHH 0x10b1f790 // FUNCTION: SHH360 0x82e067c8

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle_In) // FUNCTION: SHH360 0x82e189a8



short sq_idx_Sentinel_Struggle;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle, char_script_Human, "Sentinel_Struggle", sq_idx_Sentinel_Struggle) // FUNCTION: SHH 0x10b1f7c0 // FUNCTION: SHH360 0x82e189f8

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle) // FUNCTION: SHH 0x10b1f810 // FUNCTION: SHH360 0x82e0f500
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_struggle";
	m_speed = 0.8f;

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle) // FUNCTION: SHH 0x10b1f850 // FUNCTION: SHH360 0x82e15210
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b1fbc0 // FUNCTION: SHH360 0x82e067d0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0; c.IMS_SetInterruptionMode(0); c.Inventory_FadeDown(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_struggle_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b1fbe0 // FUNCTION: SHH360 0x82e0f538












	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.SoundStop(c.sfxSentinelStruggleLoop); c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_GURNEY_STRUGGLE")); c.DisplayButtonPressPrompt(false, -1); c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b1fd80 // FUNCTION: SHH360 0x82e067d8





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 25) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { c.IMS_SwitchState("Fail", "sentinelAttachmentPoint", false); }) // FUNCTION: SHH 0x10b1fe40 // FUNCTION: SHH360 0x82e06860





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10b1fe90 // FUNCTION: SHH360 0x82e06898
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(30, 30, 0), c.DisplayButtonPressPrompt(true, -1);) // FUNCTION: SHH 0x10b1feb0 // FUNCTION: SHH360 0x82e068a0

	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(31, 99, -1), ) // FUNCTION: SHH 0x10b1fee0 // FUNCTION: SHH360 0x82e068b0
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(100, 100, 0), if (c.iButtonPressCounter > 7) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, c.Health_GetPoints() - 1.0f); c.Damage(damage, 0); }) // FUNCTION: SHH360 0x82e068b8
#else
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(100, 100, 0), if (c.iButtonPressCounter > 7) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, (float)(c.Health_GetPoints() - 1.0)); c.Damage(damage, 0); }) // FUNCTION: SHH 0x10b1ff00
#endif





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(101, 199, -1), ) // FUNCTION: SHH 0x10b1ff90 // FUNCTION: SHH360 0x82e06958
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(200, 200, 0), if (c.iButtonPressCounter > 14) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, c.Health_GetPoints() - 1.0f); c.Damage(damage, 0); }) // FUNCTION: SHH360 0x82e06960
#else
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(200, 200, 0), if (c.iButtonPressCounter > 14) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, (float)(c.Health_GetPoints() - 1.0)); c.Damage(damage, 0); }) // FUNCTION: SHH 0x10b1ffb0
#endif





	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(201, 280, -1), ) // FUNCTION: SHH 0x10b20040 // FUNCTION: SHH360 0x82e06a00
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(281, 281, 0), if (c.iButtonPressCounter > 20) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, c.Health_GetPoints() - 1.0f); c.Damage(damage, 0); }) // FUNCTION: SHH360 0x82e06a08
#else
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(281, 281, 0), if (c.iButtonPressCounter > 20) { c.IMS_SwitchState("Success", "sentinelAttachmentPoint", false); } else { float damage = MMin(25.0f, (float)(c.Health_GetPoints() - 1.0)); c.Damage(damage, 0); }) // FUNCTION: SHH 0x10b20060
#endif






	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle, char_script_Human, TFrameRangeCondition condition(282, -1, -1), ) // FUNCTION: SHH 0x10b200f0 // FUNCTION: SHH360 0x82e06aa8
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle, char_script_Human) // FUNCTION: SHH 0x10b20110 // FUNCTION: SHH360 0x82e06ab0
	if (!c.SoundIsPlaying(c.sfxSentinelStruggleLoop)) { c.SoundPlay(c.sfxSentinelStruggleLoop, 1.0f); }
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter++; }
	int iAnimTick = c.Sequence_GetTick(0);
	switch (iAnimTick)
	{
	case 10: c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	case 60: c.PlayRumble("FallLite", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	case 160: c.PlayRumble("Heartbeat4", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	case 250: c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f); break;
	}














SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle) // FUNCTION: SHH360 0x82e18a60



short sq_idx_Sentinel_Struggle_Success;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle_Success, char_script_Human, "Sentinel_Struggle_Success", sq_idx_Sentinel_Struggle_Success) // FUNCTION: SHH 0x10b20390 // FUNCTION: SHH360 0x82e18ab0

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle_Success) // FUNCTION: SHH 0x10b203e0 // FUNCTION: SHH360 0x82e0f628
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_succ";

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle_Success) // FUNCTION: SHH 0x10b20410 // FUNCTION: SHH360 0x82e15538
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b204f0 // FUNCTION: SHH360 0x82e06f78
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.Inventory_FadeDown(-1.0f); c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_hole_strug_succ_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b20510 // FUNCTION: SHH360 0x82e0f650











	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b206b0 // FUNCTION: SHH360 0x82e06f80


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b206e0 // FUNCTION: SHH360 0x82e06f90


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Success, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b20710 // FUNCTION: SHH360 0x82e06fa0
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle_Success, char_script_Human) // FUNCTION: SHH 0x10b20730 // FUNCTION: SHH360 0x82e06fa8

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle_Success) // FUNCTION: SHH360 0x82e18b18



short sq_idx_Sentinel_Struggle_Fail;
SCRIPT_SEQUENCE(seq_Sentinel_Struggle_Fail, char_script_Human, "Sentinel_Struggle_Fail", sq_idx_Sentinel_Struggle_Fail) // FUNCTION: SHH 0x10b20760 // FUNCTION: SHH360 0x82e18b68

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Struggle_Fail) // FUNCTION: SHH 0x10b207b0 // FUNCTION: SHH360 0x82e0f758
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_fail1";

SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Struggle_Fail) // FUNCTION: SHH 0x10b207e0 // FUNCTION: SHH360 0x82e15628
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b20a40 // FUNCTION: SHH360 0x82e06fb0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.DisplayButtonPressPrompt(false, -1); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.Inventory_FadeDown(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_strug_fail1_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b20a60 // FUNCTION: SHH360 0x82e0f780












	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bDoNotSetDeathAnimation = true;
		c.IMS_ClearIMS();

		c.Damage_Kill();) // FUNCTION: SHH 0x10b20c10 // FUNCTION: SHH360 0x82e06fb8
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(0, 0, 0), c.PlayDialogLine("PGH", 0, false, false, 0);) // FUNCTION: SHH 0x10b20c40 // FUNCTION: SHH360 0x82e06ff8

	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(1, 18, -1), ) // FUNCTION: SHH 0x10b20c70 // FUNCTION: SHH360 0x82e07018
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.PlayDialogLine("SCM", 0, false, false, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x7000000, TIDStringLiteral("ArmTornOff"), TIDStringLiteral("bind_rightArmRoll1"));) // FUNCTION: SHH 0x10b20c90 // FUNCTION: SHH360 0x82e07020


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(20, 73, -1), ) // FUNCTION: SHH 0x10b20d90 // FUNCTION: SHH360 0x82e070d0
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(74, 74, 0),
		c.bDoNotSetDeathAnimation = true;
		c.IMS_ClearIMS();
		c.Damage_Kill();) SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Struggle_Fail, char_script_Human, TFrameRangeCondition condition(75, -1, -1), ) // FUNCTION: SHH 0x10b20db0 // FUNCTION: SHH 0x10b20de0 // FUNCTION: SHH360 0x82e070d8 // FUNCTION: SHH360 0x82e07118
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Struggle_Fail, char_script_Human) // FUNCTION: SHH 0x10b20e00 // FUNCTION: SHH360 0x82e07120

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Struggle_Fail) // FUNCTION: SHH360 0x82e18bd0


short sq_idx_Sentinel_Solved;
SCRIPT_SEQUENCE(seq_Sentinel_Solved, char_script_Human, "Sentinel_Solved", sq_idx_Sentinel_Solved) // FUNCTION: SHH 0x10b20e30 // FUNCTION: SHH360 0x82e18c20

SCRIPT_SEQUENCE_INIT(seq_Sentinel_Solved) // FUNCTION: SHH 0x10b20e80 // FUNCTION: SHH360 0x82e1b4c8
	m_ScriptBinds.Add(TString("imsBunnyHoleStruggle"));
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "ims_alx_hole_activatesucc";


SCRIPT_SEQUENCE_EVENTS(seq_Sentinel_Solved) // FUNCTION: SHH 0x10b20f10 // FUNCTION: SHH360 0x82e0f8a8
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b20ff0 // FUNCTION: SHH360 0x82e07128
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeDown(-1.0f);) // FUNCTION: SHH 0x10b21010 // FUNCTION: SHH360 0x82e07130


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b21040 // FUNCTION: SHH360 0x82e07140


	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Inventory_FadeUp(-1.0f);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b21070 // FUNCTION: SHH360 0x82e07150
	SCRIPT_SEQUENCE_EVENT(seq_Sentinel_Solved, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b210b0 // FUNCTION: SHH360 0x82e07198
SCRIPT_SEQUENCE_TICK(seq_Sentinel_Solved, char_script_Human) // FUNCTION: SHH 0x10b210d0 // FUNCTION: SHH360 0x82e071a0

SCRIPT_SEQUENCE_INSTANCE(seq_Sentinel_Solved) // FUNCTION: SHH360 0x82e18c88









short sq_idx_KeyGrab_In;
SCRIPT_SEQUENCE(seq_KeyGrab_In, char_script_Human, "KeyGrab_In", sq_idx_KeyGrab_In) // FUNCTION: SHH 0x10b21100 // FUNCTION: SHH360 0x82e18cd8

SCRIPT_SEQUENCE_INIT(seq_KeyGrab_In) // FUNCTION: SHH 0x10b21150 // FUNCTION: SHH360 0x82e0f998
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_reach";

SCRIPT_SEQUENCE_EVENTS(seq_KeyGrab_In) // FUNCTION: SHH 0x10b21180 // FUNCTION: SHH360 0x82e15858
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b21240 // FUNCTION: SHH360 0x82e071a8
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Inventory_FadeDown(-1.0f); c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_Sentinel_reach_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b21260 // FUNCTION: SHH360 0x82e0f9c0











	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Struggle", "AttachmentPoint1", false);) // FUNCTION: SHH 0x10b213f0 // FUNCTION: SHH360 0x82e071b0


	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b21420 // FUNCTION: SHH360 0x82e071d0
SCRIPT_SEQUENCE_TICK(seq_KeyGrab_In, char_script_Human) // FUNCTION: SHH 0x10b21440 // FUNCTION: SHH360 0x82e071d8

SCRIPT_SEQUENCE_INSTANCE(seq_KeyGrab_In) // FUNCTION: SHH360 0x82e18d40



short sq_idx_KeyGrab_Struggle;
SCRIPT_SEQUENCE(seq_KeyGrab_Struggle, char_script_Human, "KeyGrab_Struggle", sq_idx_KeyGrab_Struggle) // FUNCTION: SHH 0x10b21470 // FUNCTION: SHH360 0x82e18d90

SCRIPT_SEQUENCE_INIT(seq_KeyGrab_Struggle) // FUNCTION: SHH 0x10b214c0 // FUNCTION: SHH360 0x82e0fab8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_struggle";
	m_speed = 0.8f;

SCRIPT_SEQUENCE_EVENTS(seq_KeyGrab_Struggle) // FUNCTION: SHH 0x10b21500 // FUNCTION: SHH360 0x82e15930
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b215c0 // FUNCTION: SHH360 0x82e071e0
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_SetInterruptionMode(0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_hole_struggle_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b215e0 // FUNCTION: SHH360 0x82e0faf0










	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("Success", "AttachmentPoint1", false);) // FUNCTION: SHH 0x10b21760 // FUNCTION: SHH360 0x82e071e8


	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Struggle, char_script_Human, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x10b21790 // FUNCTION: SHH360 0x82e07208
SCRIPT_SEQUENCE_TICK(seq_KeyGrab_Struggle, char_script_Human) // FUNCTION: SHH 0x10b217b0 // FUNCTION: SHH360 0x82e07210
	const int iAnimTick = c.Sequence_GetTick(0);
	switch (iAnimTick)
	{
	case 10:
		c.PlayRumble("FallHeavy", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	case 60:
		c.PlayRumble("FallLite", 0.0f, 0.0f, 0.0f, false, 60.0f);
		break;
	}



SCRIPT_SEQUENCE_INSTANCE(seq_KeyGrab_Struggle) // FUNCTION: SHH360 0x82e18df8



short sq_idx_KeyGrab_Finish;
SCRIPT_SEQUENCE(seq_KeyGrab_Finish, char_script_Human, "KeyGrab_Finish", sq_idx_KeyGrab_Finish) // FUNCTION: SHH 0x10b21860 // FUNCTION: SHH360 0x82e18e48

SCRIPT_SEQUENCE_INIT(seq_KeyGrab_Finish) // FUNCTION: SHH 0x10b218b0 // FUNCTION: SHH360 0x82e0fbd8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_hole_strug_keysucc";

SCRIPT_SEQUENCE_EVENTS(seq_KeyGrab_Finish) // FUNCTION: SHH 0x10b218e0 // FUNCTION: SHH360 0x82e15a10
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b219c0 // FUNCTION: SHH360 0x82e07290
	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.PlayDialogLine("EBH", 0, false, false, 0); c.Inventory_FadeUp(-1.0f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_hole_strug_keysucc_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); } c.Inventory_EquipID(c.Weapon_GetID("M05_SpecialKey"), true, 0, 0); c.Inventory_EquipID(c.Weapon_GetID("M05_SpecialKey"), true, 0, 0);) // FUNCTION: SHH 0x10b219e0 // FUNCTION: SHH360 0x82e0fc00














	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false); c.Inventory_EquipID(c.IV.Selected_PickupID, true, 0, false);) // FUNCTION: SHH 0x10b21bb0 // FUNCTION: SHH360 0x82e07298




	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b21c00 // FUNCTION: SHH360 0x82e072f0


	SCRIPT_SEQUENCE_EVENT(seq_KeyGrab_Finish, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b21c30 // FUNCTION: SHH360 0x82e07300
SCRIPT_SEQUENCE_TICK(seq_KeyGrab_Finish, char_script_Human) // FUNCTION: SHH 0x10b21c50 // FUNCTION: SHH360 0x82e07308

SCRIPT_SEQUENCE_INSTANCE(seq_KeyGrab_Finish) // FUNCTION: SHH360 0x82e18eb0









short sq_idx_Push_Object;
SCRIPT_SEQUENCE(seq_Push_Object, char_script_Human, "Push_Object", sq_idx_Push_Object) // FUNCTION: SHH 0x10b21c80 // FUNCTION: SHH360 0x82e18f00

SCRIPT_SEQUENCE_INIT(seq_Push_Object) // FUNCTION: SHH 0x10b21cd0 // FUNCTION: SHH360 0x82e0fd60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_push_4fth_6ft";

SCRIPT_SEQUENCE_EVENTS(seq_Push_Object) // FUNCTION: SHH 0x10b21d00 // FUNCTION: SHH360 0x82e0fd88
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b21e60 // FUNCTION: SHH360 0x82e07310
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_push_4fth_6ft_cam, 0.5f, 0.0f, false, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b21e80 // FUNCTION: SHH360 0x82e07318



	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b21ee0 // FUNCTION: SHH360 0x82e07398


	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TFrameRangeCondition condition(0, 259, -1), ) // FUNCTION: SHH 0x10b21f10 // FUNCTION: SHH360 0x82e073a8
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TFrameRangeCondition condition(260, 260, 0),
		c.IMS_Interrupt(1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b21f30 // FUNCTION: SHH360 0x82e073b0
	SCRIPT_SEQUENCE_EVENT(seq_Push_Object, char_script_Human, TFrameRangeCondition condition(261, -1, -1), ) // FUNCTION: SHH 0x10b21f60 // FUNCTION: SHH360 0x82e073f0
SCRIPT_SEQUENCE_TICK(seq_Push_Object, char_script_Human) // FUNCTION: SHH 0x10b21f80 // FUNCTION: SHH360 0x82e073f8

SCRIPT_SEQUENCE_INSTANCE(seq_Push_Object) // FUNCTION: SHH360 0x82e18f68



short sq_idx_MetalCage_FreakOut;
SCRIPT_SEQUENCE(seq_MetalCage_FreakOut, char_script_Human, "MetalCage_FreakOut", sq_idx_MetalCage_FreakOut) // FUNCTION: SHH 0x10b21fb0 // FUNCTION: SHH360 0x82e18fb8

SCRIPT_SEQUENCE_INIT(seq_MetalCage_FreakOut) // FUNCTION: SHH 0x10b22000 // FUNCTION: SHH360 0x82e0fee0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_push_fearreact";

SCRIPT_SEQUENCE_EVENTS(seq_MetalCage_FreakOut) // FUNCTION: SHH 0x10b22030 // FUNCTION: SHH360 0x82e0ff08
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22190 // FUNCTION: SHH360 0x82e07400
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_push_freakout, 0.0f, 0.0f, false, ITP_NONE, true);) // FUNCTION: SHH 0x10b221b0 // FUNCTION: SHH360 0x82e07408



	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.BlendFromCommittedState(-1, -1);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b22210 // FUNCTION: SHH360 0x82e07480
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TFrameRangeCondition condition(0, 259, -1), ) // FUNCTION: SHH 0x10b22240 // FUNCTION: SHH360 0x82e074c8
	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TFrameRangeCondition condition(260, 260, 0), c.IMS_NotifyCharacterTrans("Knife_Idle");) // FUNCTION: SHH 0x10b22260 // FUNCTION: SHH360 0x82e074d0


	SCRIPT_SEQUENCE_EVENT(seq_MetalCage_FreakOut, char_script_Human, TFrameRangeCondition condition(261, -1, -1), ) // FUNCTION: SHH 0x10b22290 // FUNCTION: SHH360 0x82e074e0
SCRIPT_SEQUENCE_TICK(seq_MetalCage_FreakOut, char_script_Human) // FUNCTION: SHH 0x10b222b0 // FUNCTION: SHH360 0x82e074e8

SCRIPT_SEQUENCE_INSTANCE(seq_MetalCage_FreakOut) // FUNCTION: SHH360 0x82e19020


















short sq_idx_Door_LoadingLeft;
SCRIPT_SEQUENCE(seq_Door_LoadingLeft, char_script_Human, "Door_LoadingLeft", sq_idx_Door_LoadingLeft) // FUNCTION: SHH 0x10b222e0 // FUNCTION: SHH360 0x82e19070

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingLeft) // FUNCTION: SHH 0x10b22330 // FUNCTION: SHH360 0x82e10060
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingLeft) // FUNCTION: SHH 0x10b22360 // FUNCTION: SHH360 0x82e10088
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22440 // FUNCTION: SHH360 0x82e074f0
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b22460 // FUNCTION: SHH360 0x82e074f8






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b224d0 // FUNCTION: SHH360 0x82e07588
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b22500 // FUNCTION: SHH360 0x82e075c8


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b22530 // FUNCTION: SHH360 0x82e075d8
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingLeft, char_script_Human) // FUNCTION: SHH 0x10b22550 // FUNCTION: SHH360 0x82e075e0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingLeft) // FUNCTION: SHH360 0x82e190d8




short sq_idx_Door_LoadingRight;
SCRIPT_SEQUENCE(seq_Door_LoadingRight, char_script_Human, "Door_LoadingRight", sq_idx_Door_LoadingRight) // FUNCTION: SHH 0x10b22580 // FUNCTION: SHH360 0x82e19128

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingRight) // FUNCTION: SHH 0x10b225d0 // FUNCTION: SHH360 0x82e10180
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingRight) // FUNCTION: SHH 0x10b22600 // FUNCTION: SHH360 0x82e101a8
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b226e0 // FUNCTION: SHH360 0x82e075e8
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b22700 // FUNCTION: SHH360 0x82e075f0






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b22770 // FUNCTION: SHH360 0x82e07680
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b227a0 // FUNCTION: SHH360 0x82e076c0


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b227d0 // FUNCTION: SHH360 0x82e076d0
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingRight, char_script_Human) // FUNCTION: SHH 0x10b227f0 // FUNCTION: SHH360 0x82e076d8

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingRight) // FUNCTION: SHH360 0x82e19190







short sq_idx_Door_OpenLeft;
SCRIPT_SEQUENCE(seq_Door_OpenLeft, char_script_Human, "Door_OpenLeft", sq_idx_Door_OpenLeft) // FUNCTION: SHH 0x10b22820 // FUNCTION: SHH360 0x82e191e0

SCRIPT_SEQUENCE_INIT(seq_Door_OpenLeft) // FUNCTION: SHH 0x10b22870 // FUNCTION: SHH360 0x82e102a0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenLeft) // FUNCTION: SHH 0x10b228a0 // FUNCTION: SHH360 0x82e102c8
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22a20 // FUNCTION: SHH360 0x82e076e0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b22a40 // FUNCTION: SHH360 0x82e076e8






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIMS_ForceDoubleTap = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10b22ab0 // FUNCTION: SHH360 0x82e07778


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b22ae0 // FUNCTION: SHH360 0x82e07790


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(SCRIPT_COMMAND_ACTION);) // FUNCTION: SHH 0x10b22b10 // FUNCTION: SHH360 0x82e077a0





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenLeft, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_FRONT", true); } }) // FUNCTION: SHH 0x10b22b50 // FUNCTION: SHH360 0x82e077c0










	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b22bf0 // FUNCTION: SHH360 0x82e07890
SCRIPT_SEQUENCE_TICK(seq_Door_OpenLeft, char_script_Human) // FUNCTION: SHH 0x10b22c10 // FUNCTION: SHH360 0x82e07898
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenLeft) // FUNCTION: SHH360 0x82e19248



short sq_idx_Door_OpenRight;
SCRIPT_SEQUENCE(seq_Door_OpenRight, char_script_Human, "Door_OpenRight", sq_idx_Door_OpenRight) // FUNCTION: SHH 0x10b22cb0 // FUNCTION: SHH360 0x82e19298

SCRIPT_SEQUENCE_INIT(seq_Door_OpenRight) // FUNCTION: SHH 0x10b22d00 // FUNCTION: SHH360 0x82e10458
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Open";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenRight) // FUNCTION: SHH 0x10b22d30 // FUNCTION: SHH360 0x82e10480
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b22eb0 // FUNCTION: SHH360 0x82e07928
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b22ed0 // FUNCTION: SHH360 0x82e07930






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIMS_ForceDoubleTap = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10b22f40 // FUNCTION: SHH360 0x82e079c0


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b22f70 // FUNCTION: SHH360 0x82e079d8


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(SCRIPT_COMMAND_ACTION);) // FUNCTION: SHH 0x10b22fa0 // FUNCTION: SHH360 0x82e079e8





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenRight, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_BACK", true); } }) // FUNCTION: SHH 0x10b22fe0 // FUNCTION: SHH360 0x82e07a08










	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b23080 // FUNCTION: SHH360 0x82e07ad8
SCRIPT_SEQUENCE_TICK(seq_Door_OpenRight, char_script_Human) // FUNCTION: SHH 0x10b230a0 // FUNCTION: SHH360 0x82e07ae0
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenRight) // FUNCTION: SHH360 0x82e19300



short sq_idx_Door_FailLeft;
SCRIPT_SEQUENCE(seq_Door_FailLeft, char_script_Human, "Door_FailLeft", sq_idx_Door_FailLeft) // FUNCTION: SHH 0x10b23140 // FUNCTION: SHH360 0x82e19350

SCRIPT_SEQUENCE_INIT(seq_Door_FailLeft) // FUNCTION: SHH 0x10b23190 // FUNCTION: SHH360 0x82e10610
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Open_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailLeft) // FUNCTION: SHH 0x10b231c0 // FUNCTION: SHH360 0x82e10638
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b232a0 // FUNCTION: SHH360 0x82e07b70
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b232c0 // FUNCTION: SHH360 0x82e07b78





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b23320 // FUNCTION: SHH360 0x82e07c00


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23340 // FUNCTION: SHH360 0x82e07c10


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b23370 // FUNCTION: SHH360 0x82e07c20
SCRIPT_SEQUENCE_TICK(seq_Door_FailLeft, char_script_Human) // FUNCTION: SHH 0x10b23390 // FUNCTION: SHH360 0x82e07c28

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailLeft) // FUNCTION: SHH360 0x82e193b8



short sq_idx_Door_FailRight;
SCRIPT_SEQUENCE(seq_Door_FailRight, char_script_Human, "Door_FailRight", sq_idx_Door_FailRight) // FUNCTION: SHH 0x10b233c0 // FUNCTION: SHH360 0x82e19408

SCRIPT_SEQUENCE_INIT(seq_Door_FailRight) // FUNCTION: SHH 0x10b23410 // FUNCTION: SHH360 0x82e10730
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Open_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailRight) // FUNCTION: SHH 0x10b23440 // FUNCTION: SHH360 0x82e10758
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b23520 // FUNCTION: SHH360 0x82e07c30
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b23540 // FUNCTION: SHH360 0x82e07c38





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b235a0 // FUNCTION: SHH360 0x82e07cc0


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b235c0 // FUNCTION: SHH360 0x82e07cd0


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b235f0 // FUNCTION: SHH360 0x82e07ce0
SCRIPT_SEQUENCE_TICK(seq_Door_FailRight, char_script_Human) // FUNCTION: SHH 0x10b23610 // FUNCTION: SHH360 0x82e07ce8

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailRight) // FUNCTION: SHH360 0x82e19470









short sq_idx_Door_LoadingLeft_Push;
SCRIPT_SEQUENCE(seq_Door_LoadingLeft_Push, char_script_Human, "Door_LoadingLeft_Push", sq_idx_Door_LoadingLeft_Push) // FUNCTION: SHH 0x10b23640 // FUNCTION: SHH360 0x82e194c0

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingLeft_Push) // FUNCTION: SHH 0x10b23690 // FUNCTION: SHH360 0x82e10850
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingLeft_Push) // FUNCTION: SHH 0x10b236c0 // FUNCTION: SHH360 0x82e10878
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b237a0 // FUNCTION: SHH360 0x82e07cf0
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b237c0 // FUNCTION: SHH360 0x82e07cf8






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23830 // FUNCTION: SHH360 0x82e07d88
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23860 // FUNCTION: SHH360 0x82e07dc8


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingLeft_Push, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b23890 // FUNCTION: SHH360 0x82e07dd8
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingLeft_Push, char_script_Human) // FUNCTION: SHH 0x10b238b0 // FUNCTION: SHH360 0x82e07de0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingLeft_Push) // FUNCTION: SHH360 0x82e19528




short sq_idx_Door_LoadingRight_Push;
SCRIPT_SEQUENCE(seq_Door_LoadingRight_Push, char_script_Human, "Door_LoadingRight_Push", sq_idx_Door_LoadingRight_Push) // FUNCTION: SHH 0x10b238e0 // FUNCTION: SHH360 0x82e19578

SCRIPT_SEQUENCE_INIT(seq_Door_LoadingRight_Push) // FUNCTION: SHH 0x10b23930 // FUNCTION: SHH360 0x82e10970
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_LoadingRight_Push) // FUNCTION: SHH 0x10b23960 // FUNCTION: SHH360 0x82e10998
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b23a40 // FUNCTION: SHH360 0x82e07de8
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23a60 // FUNCTION: SHH360 0x82e07df0






	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23ad0 // FUNCTION: SHH360 0x82e07e80
	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23b00 // FUNCTION: SHH360 0x82e07ec0


	SCRIPT_SEQUENCE_EVENT(seq_Door_LoadingRight_Push, char_script_Human, TFrameRangeCondition condition(0, 35, 90), ) // FUNCTION: SHH 0x10b23b30 // FUNCTION: SHH360 0x82e07ed0
SCRIPT_SEQUENCE_TICK(seq_Door_LoadingRight_Push, char_script_Human) // FUNCTION: SHH 0x10b23b50 // FUNCTION: SHH360 0x82e07ed8

SCRIPT_SEQUENCE_INSTANCE(seq_Door_LoadingRight_Push) // FUNCTION: SHH360 0x82e195e0


short sq_idx_Door_OpenLeft_Push;
SCRIPT_SEQUENCE(seq_Door_OpenLeft_Push, char_script_Human, "Door_OpenLeft_Push", sq_idx_Door_OpenLeft_Push) // FUNCTION: SHH 0x10b23b80 // FUNCTION: SHH360 0x82e19630

SCRIPT_SEQUENCE_INIT(seq_Door_OpenLeft_Push) // FUNCTION: SHH 0x10b23bd0 // FUNCTION: SHH360 0x82e10a90
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenLeft_Push) // FUNCTION: SHH 0x10b23c00 // FUNCTION: SHH360 0x82e10ab8
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b23dd0 // FUNCTION: SHH360 0x82e07ee0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b23df0 // FUNCTION: SHH360 0x82e07ee8






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_ForceDoubleTap = false;) // FUNCTION: SHH 0x10b23e60 // FUNCTION: SHH360 0x82e07f78
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b23e90 // FUNCTION: SHH360 0x82e07fb8


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10b23ec0 // FUNCTION: SHH360 0x82e07fc8
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(SCRIPT_COMMAND_ACTION);) // FUNCTION: SHH 0x10b23ee0 // FUNCTION: SHH360 0x82e07fd0





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenLeft, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_FRONT", true); } }) // FUNCTION: SHH 0x10b23f20 // FUNCTION: SHH360 0x82e07ff0











	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenLeft_Push, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b23fc0 // FUNCTION: SHH360 0x82e080c0
SCRIPT_SEQUENCE_TICK(seq_Door_OpenLeft_Push, char_script_Human) // FUNCTION: SHH 0x10b23fe0 // FUNCTION: SHH360 0x82e080c8
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenLeft_Push) // FUNCTION: SHH360 0x82e19698



short sq_idx_Door_OpenRight_Push;
SCRIPT_SEQUENCE(seq_Door_OpenRight_Push, char_script_Human, "Door_OpenRight_Push", sq_idx_Door_OpenRight_Push) // FUNCTION: SHH 0x10b24080 // FUNCTION: SHH360 0x82e196e8

SCRIPT_SEQUENCE_INIT(seq_Door_OpenRight_Push) // FUNCTION: SHH 0x10b240d0 // FUNCTION: SHH360 0x82e10c78
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_PushOpen";

SCRIPT_SEQUENCE_EVENTS(seq_Door_OpenRight_Push) // FUNCTION: SHH 0x10b24100 // FUNCTION: SHH360 0x82e10ca0
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b242d0 // FUNCTION: SHH360 0x82e08158
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.bIMS_ForceDoubleTap = false; if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b242f0 // FUNCTION: SHH360 0x82e08160






	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bIMS_ForceDoubleTap = false; c.ClearImmunity(0);) // FUNCTION: SHH 0x10b24360 // FUNCTION: SHH360 0x82e081f0


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24390 // FUNCTION: SHH360 0x82e08208


	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x10b243c0 // FUNCTION: SHH360 0x82e08218
	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(5, 5, 0), if (c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; } c.Command_IgnoreUntilReleased(SCRIPT_COMMAND_ACTION);) // FUNCTION: SHH 0x10b243e0 // FUNCTION: SHH360 0x82e08220





	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(6, 15, 15), if (c.bIMS_ForceDoubleTap || c.bActionDoubleTap || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 0, 0, 2)) { if (c.IMS_IsProfile("shovable")) { c.bIMS_DoorShoveOpen = true; c.Blend(sq_idx_Door_ShoveOpenRight, c.Sequence_GetTick(0), 10, false); c.IMS_SwitchState("Closed", "ATT_INTERACT_BACK", true); } }) // FUNCTION: SHH 0x10b24420 // FUNCTION: SHH360 0x82e08240










	SCRIPT_SEQUENCE_EVENT(seq_Door_OpenRight_Push, char_script_Human, TFrameRangeCondition condition(16, 70, -1), ) // FUNCTION: SHH 0x10b244c0 // FUNCTION: SHH360 0x82e08310
SCRIPT_SEQUENCE_TICK(seq_Door_OpenRight_Push, char_script_Human) // FUNCTION: SHH 0x10b244e0 // FUNCTION: SHH360 0x82e08318
	if (c.Sequence_GetTick(0) < 15 && c.bActionDoubleTap) { c.bIMS_ForceDoubleTap = true; }
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID())
	{
		if (c.AI_GetBrain().Get_MoveUrgency() == MOVEURGENCY_Run) { c.bIMS_ForceDoubleTap = true; }
	}


SCRIPT_SEQUENCE_INSTANCE(seq_Door_OpenRight_Push) // FUNCTION: SHH360 0x82e19750



short sq_idx_Door_FailLeft_Push;
SCRIPT_SEQUENCE(seq_Door_FailLeft_Push, char_script_Human, "Door_FailLeft_Push", sq_idx_Door_FailLeft_Push) // FUNCTION: SHH 0x10b24580 // FUNCTION: SHH360 0x82e197a0

SCRIPT_SEQUENCE_INIT(seq_Door_FailLeft_Push) // FUNCTION: SHH 0x10b245d0 // FUNCTION: SHH360 0x82e10e60
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_PushoOpen_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailLeft_Push) // FUNCTION: SHH 0x10b24600 // FUNCTION: SHH360 0x82e10e88
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b246e0 // FUNCTION: SHH360 0x82e083a8
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b24700 // FUNCTION: SHH360 0x82e083b0





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b24760 // FUNCTION: SHH360 0x82e08438


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24780 // FUNCTION: SHH360 0x82e08448


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailLeft_Push, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b247b0 // FUNCTION: SHH360 0x82e08458
SCRIPT_SEQUENCE_TICK(seq_Door_FailLeft_Push, char_script_Human) // FUNCTION: SHH 0x10b247d0 // FUNCTION: SHH360 0x82e08460

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailLeft_Push) // FUNCTION: SHH360 0x82e19808



short sq_idx_Door_FailRight_Push;
SCRIPT_SEQUENCE(seq_Door_FailRight_Push, char_script_Human, "Door_FailRight_Push", sq_idx_Door_FailRight_Push) // FUNCTION: SHH 0x10b24800 // FUNCTION: SHH360 0x82e19858

SCRIPT_SEQUENCE_INIT(seq_Door_FailRight_Push) // FUNCTION: SHH 0x10b24850 // FUNCTION: SHH360 0x82e10f80
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_PushOpen_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_FailRight_Push) // FUNCTION: SHH 0x10b24880 // FUNCTION: SHH360 0x82e10fa8
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b24960 // FUNCTION: SHH360 0x82e08468
	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b24980 // FUNCTION: SHH360 0x82e08470





	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b249e0 // FUNCTION: SHH360 0x82e084f8


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24a00 // FUNCTION: SHH360 0x82e08508


	SCRIPT_SEQUENCE_EVENT(seq_Door_FailRight_Push, char_script_Human, TFrameRangeCondition condition(0, 70, -1), ) // FUNCTION: SHH 0x10b24a30 // FUNCTION: SHH360 0x82e08518
SCRIPT_SEQUENCE_TICK(seq_Door_FailRight_Push, char_script_Human) // FUNCTION: SHH 0x10b24a50 // FUNCTION: SHH360 0x82e08520

SCRIPT_SEQUENCE_INSTANCE(seq_Door_FailRight_Push) // FUNCTION: SHH360 0x82e198c0










short sq_idx_Door_ShoveOpenLeft;
SCRIPT_SEQUENCE(seq_Door_ShoveOpenLeft, char_script_Human, "Door_ShoveOpenLeft", sq_idx_Door_ShoveOpenLeft) // FUNCTION: SHH 0x10b24a80 // FUNCTION: SHH360 0x82e19910

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveOpenLeft) // FUNCTION: SHH 0x10b24ad0 // FUNCTION: SHH360 0x82e110a0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Shove";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveOpenLeft) // FUNCTION: SHH 0x10b24b00 // FUNCTION: SHH360 0x82e110c8
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b24c20 // FUNCTION: SHH360 0x82e08528
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b24c40 // FUNCTION: SHH360 0x82e08530





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_DoorShoveOpen = false;) // FUNCTION: SHH 0x10b24ca0 // FUNCTION: SHH360 0x82e085b8
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b24cd0 // FUNCTION: SHH360 0x82e085f8


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TFrameRangeCondition condition(0, 55, -1), ) // FUNCTION: SHH 0x10b24d00 // FUNCTION: SHH360 0x82e08608
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenLeft, char_script_Human, TFrameRangeCondition condition(56, 90, -1), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, 15); }) // FUNCTION: SHH 0x10b24d20 // FUNCTION: SHH360 0x82e08610


SCRIPT_SEQUENCE_TICK(seq_Door_ShoveOpenLeft, char_script_Human) // FUNCTION: SHH 0x10b24e30 // FUNCTION: SHH360 0x82e08768

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveOpenLeft) // FUNCTION: SHH360 0x82e19978



short sq_idx_Door_ShoveOpenRight;
SCRIPT_SEQUENCE(seq_Door_ShoveOpenRight, char_script_Human, "Door_ShoveOpenRight", sq_idx_Door_ShoveOpenRight) // FUNCTION: SHH 0x10b24e60 // FUNCTION: SHH360 0x82e199c8

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveOpenRight) // FUNCTION: SHH 0x10b24eb0 // FUNCTION: SHH360 0x82e111f0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Shove";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveOpenRight) // FUNCTION: SHH 0x10b24ee0 // FUNCTION: SHH360 0x82e11218
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b25000 // FUNCTION: SHH360 0x82e08770
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b25020 // FUNCTION: SHH360 0x82e08778





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.bIMS_DoorShoveOpen = false;) // FUNCTION: SHH 0x10b25080 // FUNCTION: SHH360 0x82e08800
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b250b0 // FUNCTION: SHH360 0x82e08840


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10b250e0 // FUNCTION: SHH360 0x82e08850
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveOpenRight, char_script_Human, TFrameRangeCondition condition(36, 90, -1), if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2) || !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || !(c.replicatedControls.ctrlCameraSpeed <= 0.1f)) { c.BlendFromCommittedState(-1, 15); }) // FUNCTION: SHH 0x10b25100 // FUNCTION: SHH360 0x82e08858


SCRIPT_SEQUENCE_TICK(seq_Door_ShoveOpenRight, char_script_Human) // FUNCTION: SHH 0x10b25210 // FUNCTION: SHH360 0x82e089b0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveOpenRight) // FUNCTION: SHH360 0x82e19a30




short sq_idx_Door_ShoveFailLeft;
SCRIPT_SEQUENCE(seq_Door_ShoveFailLeft, char_script_Human, "Door_ShoveFailLeft", sq_idx_Door_ShoveFailLeft) // FUNCTION: SHH 0x10b25240 // FUNCTION: SHH360 0x82e19a80

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveFailLeft) // FUNCTION: SHH 0x10b25290 // FUNCTION: SHH360 0x82e11340
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Shove_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveFailLeft) // FUNCTION: SHH 0x10b252c0 // FUNCTION: SHH360 0x82e11368
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b253a0 // FUNCTION: SHH360 0x82e089b8
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b253c0 // FUNCTION: SHH360 0x82e089c0





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b25420 // FUNCTION: SHH360 0x82e08a48


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b25440 // FUNCTION: SHH360 0x82e08a58


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailLeft, char_script_Human, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x10b25470 // FUNCTION: SHH360 0x82e08a68
SCRIPT_SEQUENCE_TICK(seq_Door_ShoveFailLeft, char_script_Human) // FUNCTION: SHH 0x10b25490 // FUNCTION: SHH360 0x82e08a70

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveFailLeft) // FUNCTION: SHH360 0x82e19ae8



short sq_idx_Door_ShoveFailRight;
SCRIPT_SEQUENCE(seq_Door_ShoveFailRight, char_script_Human, "Door_ShoveFailRight", sq_idx_Door_ShoveFailRight) // FUNCTION: SHH 0x10b254c0 // FUNCTION: SHH360 0x82e19b38

SCRIPT_SEQUENCE_INIT(seq_Door_ShoveFailRight) // FUNCTION: SHH 0x10b25510 // FUNCTION: SHH360 0x82e11460
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Shove_Fail";

SCRIPT_SEQUENCE_EVENTS(seq_Door_ShoveFailRight) // FUNCTION: SHH 0x10b25540 // FUNCTION: SHH360 0x82e11488
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b25620 // FUNCTION: SHH360 0x82e08a78
	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b25640 // FUNCTION: SHH360 0x82e08a80





	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b256a0 // FUNCTION: SHH360 0x82e08b08


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b256c0 // FUNCTION: SHH360 0x82e08b18


	SCRIPT_SEQUENCE_EVENT(seq_Door_ShoveFailRight, char_script_Human, TFrameRangeCondition condition(0, 80, -1), ) // FUNCTION: SHH 0x10b256f0 // FUNCTION: SHH360 0x82e08b28
SCRIPT_SEQUENCE_TICK(seq_Door_ShoveFailRight, char_script_Human) // FUNCTION: SHH 0x10b25710 // FUNCTION: SHH360 0x82e08b30

SCRIPT_SEQUENCE_INSTANCE(seq_Door_ShoveFailRight) // FUNCTION: SHH360 0x82e19ba0



short sq_idx_Door_Open_Dagger;
SCRIPT_SEQUENCE(seq_Door_Open_Dagger, char_script_Human, "Door_Open_Dagger", sq_idx_Door_Open_Dagger) // FUNCTION: SHH 0x10b25740 // FUNCTION: SHH360 0x82e19bf0

SCRIPT_SEQUENCE_INIT(seq_Door_Open_Dagger) // FUNCTION: SHH 0x10b25790 // FUNCTION: SHH360 0x82e11580
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Dagger";

SCRIPT_SEQUENCE_EVENTS(seq_Door_Open_Dagger) // FUNCTION: SHH 0x10b257c0 // FUNCTION: SHH360 0x82e15b00
	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b258a0 // FUNCTION: SHH360 0x82e08b38
	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.IMS_ALX_Dagger_Cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); c.AnimCam_Play(pathSet); } if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b258c0 // FUNCTION: SHH360 0x82e115a8












	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b25a30 // FUNCTION: SHH360 0x82e08b40


	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b25a50 // FUNCTION: SHH360 0x82e08b50


	SCRIPT_SEQUENCE_EVENT(seq_Door_Open_Dagger, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b25a80 // FUNCTION: SHH360 0x82e08b60
SCRIPT_SEQUENCE_TICK(seq_Door_Open_Dagger, char_script_Human) // FUNCTION: SHH 0x10b25aa0 // FUNCTION: SHH360 0x82e08b68

SCRIPT_SEQUENCE_INSTANCE(seq_Door_Open_Dagger) // FUNCTION: SHH360 0x82e19c58



short sq_idx_Ceremonial_Dagger_M13;
SCRIPT_SEQUENCE(seq_Ceremonial_Dagger_M13, char_script_Human, "Ceremonial_Dagger_M13", sq_idx_Ceremonial_Dagger_M13) // FUNCTION: SHH 0x10b25ad0 // FUNCTION: SHH360 0x82e19ca8

SCRIPT_SEQUENCE_INIT(seq_Ceremonial_Dagger_M13) // FUNCTION: SHH 0x10b25b20 // FUNCTION: SHH360 0x82e116b8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_Dagger";

SCRIPT_SEQUENCE_EVENTS(seq_Ceremonial_Dagger_M13) // FUNCTION: SHH 0x10b25b50 // FUNCTION: SHH360 0x82e15bf0
	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b25c30 // FUNCTION: SHH360 0x82e08b70
	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.IMS_ALX_Dagger_Cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); c.AnimCam_Play(pathSet); } if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b25c50 // FUNCTION: SHH360 0x82e116e0












	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b25dc0 // FUNCTION: SHH360 0x82e08b78


	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b25de0 // FUNCTION: SHH360 0x82e08b88


	SCRIPT_SEQUENCE_EVENT(seq_Ceremonial_Dagger_M13, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b25e10 // FUNCTION: SHH360 0x82e08b98
SCRIPT_SEQUENCE_TICK(seq_Ceremonial_Dagger_M13, char_script_Human) // FUNCTION: SHH 0x10b25e30 // FUNCTION: SHH360 0x82e08ba0

SCRIPT_SEQUENCE_INSTANCE(seq_Ceremonial_Dagger_M13) // FUNCTION: SHH360 0x82e19d10









short sq_idx_Door_UnlockLeft;
SCRIPT_SEQUENCE(seq_Door_UnlockLeft, char_script_Human, "Door_UnlockLeft", sq_idx_Door_UnlockLeft) // FUNCTION: SHH 0x10b25e60 // FUNCTION: SHH360 0x82e19d60

SCRIPT_SEQUENCE_INIT(seq_Door_UnlockLeft) // FUNCTION: SHH 0x10b25eb0 // FUNCTION: SHH360 0x82e117f0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorL_Unlock";

SCRIPT_SEQUENCE_EVENTS(seq_Door_UnlockLeft) // FUNCTION: SHH 0x10b25ee0 // FUNCTION: SHH360 0x82e11818
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26060 // FUNCTION: SHH360 0x82e08ba8
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26080 // FUNCTION: SHH360 0x82e08bb0





	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b260e0 // FUNCTION: SHH360 0x82e08c38


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b26100 // FUNCTION: SHH360 0x82e08c48


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10b26130 // FUNCTION: SHH360 0x82e08c58
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.SoundPlay(c.sfxDoorUnlock, 1.0f);) // FUNCTION: SHH 0x10b26150 // FUNCTION: SHH360 0x82e08c60

	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockLeft, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b26180 // FUNCTION: SHH360 0x82e08c78
SCRIPT_SEQUENCE_TICK(seq_Door_UnlockLeft, char_script_Human) // FUNCTION: SHH 0x10b261a0 // FUNCTION: SHH360 0x82e08c80

SCRIPT_SEQUENCE_INSTANCE(seq_Door_UnlockLeft) // FUNCTION: SHH360 0x82e19dc8



short sq_idx_Door_UnlockRight;
SCRIPT_SEQUENCE(seq_Door_UnlockRight, char_script_Human, "Door_UnlockRight", sq_idx_Door_UnlockRight) // FUNCTION: SHH 0x10b261d0 // FUNCTION: SHH360 0x82e19e18

SCRIPT_SEQUENCE_INIT(seq_Door_UnlockRight) // FUNCTION: SHH 0x10b26220 // FUNCTION: SHH360 0x82e11988
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Unlock";

SCRIPT_SEQUENCE_EVENTS(seq_Door_UnlockRight) // FUNCTION: SHH 0x10b26250 // FUNCTION: SHH360 0x82e119b0
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b263d0 // FUNCTION: SHH360 0x82e08c88
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b263f0 // FUNCTION: SHH360 0x82e08c90





	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26450 // FUNCTION: SHH360 0x82e08d18


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b26470 // FUNCTION: SHH360 0x82e08d28


	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10b264a0 // FUNCTION: SHH360 0x82e08d38
	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TFrameRangeCondition condition(41, 41, 0), c.SoundPlay(c.sfxDoorUnlock, 1.0f);) // FUNCTION: SHH 0x10b264c0 // FUNCTION: SHH360 0x82e08d40

	SCRIPT_SEQUENCE_EVENT(seq_Door_UnlockRight, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b264f0 // FUNCTION: SHH360 0x82e08d58
SCRIPT_SEQUENCE_TICK(seq_Door_UnlockRight, char_script_Human) // FUNCTION: SHH 0x10b26510 // FUNCTION: SHH360 0x82e08d60

SCRIPT_SEQUENCE_INSTANCE(seq_Door_UnlockRight) // FUNCTION: SHH360 0x82e19e80





short sq_idx_Door_CheckRight_Safe;
SCRIPT_SEQUENCE(seq_Door_CheckRight_Safe, char_script_Human, "Door_CheckRight_Safe", sq_idx_Door_CheckRight_Safe) // FUNCTION: SHH 0x10b26540 // FUNCTION: SHH360 0x82e19ed0

SCRIPT_SEQUENCE_INIT(seq_Door_CheckRight_Safe) // FUNCTION: SHH 0x10b26590 // FUNCTION: SHH360 0x82e11b20
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Check_Safe";

SCRIPT_SEQUENCE_EVENTS(seq_Door_CheckRight_Safe) // FUNCTION: SHH 0x10b265c0 // FUNCTION: SHH360 0x82e11b48
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b266a0 // FUNCTION: SHH360 0x82e08d68
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b266c0 // FUNCTION: SHH360 0x82e08d70





	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26720 // FUNCTION: SHH360 0x82e08df8


	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b26740 // FUNCTION: SHH360 0x82e08e08


	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Safe, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b26770 // FUNCTION: SHH360 0x82e08e18
SCRIPT_SEQUENCE_TICK(seq_Door_CheckRight_Safe, char_script_Human) // FUNCTION: SHH 0x10b26790 // FUNCTION: SHH360 0x82e08e20

SCRIPT_SEQUENCE_INSTANCE(seq_Door_CheckRight_Safe) // FUNCTION: SHH360 0x82e19f38




short sq_idx_Door_CheckRight_Unsafe;
SCRIPT_SEQUENCE(seq_Door_CheckRight_Unsafe, char_script_Human, "Door_CheckRight_Unsafe", sq_idx_Door_CheckRight_Unsafe) // FUNCTION: SHH 0x10b267c0 // FUNCTION: SHH360 0x82e19f88

SCRIPT_SEQUENCE_INIT(seq_Door_CheckRight_Unsafe) // FUNCTION: SHH 0x10b26810 // FUNCTION: SHH360 0x82e11c38
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Check_Unsafe";

SCRIPT_SEQUENCE_EVENTS(seq_Door_CheckRight_Unsafe) // FUNCTION: SHH 0x10b26840 // FUNCTION: SHH360 0x82e11c60
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26920 // FUNCTION: SHH360 0x82e08e28
	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26940 // FUNCTION: SHH360 0x82e08e30





	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b269a0 // FUNCTION: SHH360 0x82e08eb8


	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b269c0 // FUNCTION: SHH360 0x82e08ec8



	SCRIPT_SEQUENCE_EVENT(seq_Door_CheckRight_Unsafe, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b269f0 // FUNCTION: SHH360 0x82e08ed8
SCRIPT_SEQUENCE_TICK(seq_Door_CheckRight_Unsafe, char_script_Human) // FUNCTION: SHH 0x10b26a10 // FUNCTION: SHH360 0x82e08ee0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_CheckRight_Unsafe) // FUNCTION: SHH360 0x82e19ff0





short sq_idx_Door_HoldRight_In;
SCRIPT_SEQUENCE(seq_Door_HoldRight_In, char_script_Human, "Door_HoldRight_In", sq_idx_Door_HoldRight_In) // FUNCTION: SHH 0x10b26a40 // FUNCTION: SHH360 0x82e1a040

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_In) // FUNCTION: SHH 0x10b26a90 // FUNCTION: SHH360 0x82e11d50
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_In";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_In) // FUNCTION: SHH 0x10b26ac0 // FUNCTION: SHH360 0x82e11d78
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26ba0 // FUNCTION: SHH360 0x82e08ee8
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26bc0 // FUNCTION: SHH360 0x82e08ef0





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26c20 // FUNCTION: SHH360 0x82e08f78


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.giRandom(0, 1)) { c.IMS_SwitchState("HoldLoop1", "ATT_INTERACT_BACK", false); } else { c.IMS_SwitchState("HoldLoop2", "ATT_INTERACT_BACK", false); }) // FUNCTION: SHH 0x10b26c40 // FUNCTION: SHH360 0x82e08f88





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_In, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b26c90 // FUNCTION: SHH360 0x82e08ff0
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_In, char_script_Human) // FUNCTION: SHH 0x10b26cb0 // FUNCTION: SHH360 0x82e08ff8

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_In) // FUNCTION: SHH360 0x82e1a0a8




short sq_idx_Door_HoldRight_Loop1;
SCRIPT_SEQUENCE(seq_Door_HoldRight_Loop1, char_script_Human, "Door_HoldRight_Loop1", sq_idx_Door_HoldRight_Loop1) // FUNCTION: SHH 0x10b26ce0 // FUNCTION: SHH360 0x82e1a0f8

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_Loop1) // FUNCTION: SHH 0x10b26d30 // FUNCTION: SHH360 0x82e11e68
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_Loop1";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_Loop1) // FUNCTION: SHH 0x10b26d60 // FUNCTION: SHH360 0x82e11e90
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b26e40 // FUNCTION: SHH360 0x82e09000
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b26e60 // FUNCTION: SHH360 0x82e09008





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b26ec0 // FUNCTION: SHH360 0x82e09090

	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOut", "ATT_INTERACT_BACK", false);) // FUNCTION: SHH 0x10b26ee0 // FUNCTION: SHH360 0x82e090a0


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop1, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b26f10 // FUNCTION: SHH360 0x82e090c0
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_Loop1, char_script_Human) // FUNCTION: SHH 0x10b26f30 // FUNCTION: SHH360 0x82e090c8

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_Loop1) // FUNCTION: SHH360 0x82e1a160




short sq_idx_Door_HoldRight_Loop2;
SCRIPT_SEQUENCE(seq_Door_HoldRight_Loop2, char_script_Human, "Door_HoldRight_Loop2", sq_idx_Door_HoldRight_Loop2) // FUNCTION: SHH 0x10b26f60 // FUNCTION: SHH360 0x82e1a1b0

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_Loop2) // FUNCTION: SHH 0x10b26fb0 // FUNCTION: SHH360 0x82e11f80
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_Loop2";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_Loop2) // FUNCTION: SHH 0x10b26fe0 // FUNCTION: SHH360 0x82e11fa8
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b270c0 // FUNCTION: SHH360 0x82e090d0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b270e0 // FUNCTION: SHH360 0x82e090d8





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b27140 // FUNCTION: SHH360 0x82e09160

	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.IMS_SwitchState("HoldOut", "ATT_INTERACT_BACK", false);) // FUNCTION: SHH 0x10b27160 // FUNCTION: SHH360 0x82e09170


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Loop2, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b27190 // FUNCTION: SHH360 0x82e09190
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_Loop2, char_script_Human) // FUNCTION: SHH 0x10b271b0 // FUNCTION: SHH360 0x82e09198

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_Loop2) // FUNCTION: SHH360 0x82e1a218




short sq_idx_Door_HoldRight_Out;
SCRIPT_SEQUENCE(seq_Door_HoldRight_Out, char_script_Human, "Door_HoldRight_Out", sq_idx_Door_HoldRight_Out) // FUNCTION: SHH 0x10b271e0 // FUNCTION: SHH360 0x82e1a268

SCRIPT_SEQUENCE_INIT(seq_Door_HoldRight_Out) // FUNCTION: SHH 0x10b27230 // FUNCTION: SHH360 0x82e12098
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_ALX_DoorR_Hold_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Door_HoldRight_Out) // FUNCTION: SHH 0x10b27260 // FUNCTION: SHH360 0x82e120c0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b27340 // FUNCTION: SHH360 0x82e091a0
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); }) // FUNCTION: SHH 0x10b27360 // FUNCTION: SHH360 0x82e091a8





	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.IMS_Change("Closed", "TwoWayDoor", false);

		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b273c0 // FUNCTION: SHH360 0x82e09230
	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b27400 // FUNCTION: SHH360 0x82e09288


	SCRIPT_SEQUENCE_EVENT(seq_Door_HoldRight_Out, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b27420 // FUNCTION: SHH360 0x82e09298
SCRIPT_SEQUENCE_TICK(seq_Door_HoldRight_Out, char_script_Human) // FUNCTION: SHH 0x10b27440 // FUNCTION: SHH360 0x82e092a0

SCRIPT_SEQUENCE_INSTANCE(seq_Door_HoldRight_Out) // FUNCTION: SHH360 0x82e1a2d0




















































































































































































short sq_idx_BossDoor_Open;
SCRIPT_SEQUENCE(seq_BossDoor_Open, char_script_Human, "BossDoor_Open", sq_idx_BossDoor_Open) // FUNCTION: SHH 0x10b27470 // FUNCTION: SHH360 0x82e1a320

SCRIPT_SEQUENCE_INIT(seq_BossDoor_Open) // FUNCTION: SHH 0x10b274c0 // FUNCTION: SHH360 0x82e121b0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "IMS_Helldoor_ALX_OpenIn";

SCRIPT_SEQUENCE_EVENTS(seq_BossDoor_Open) // FUNCTION: SHH 0x10b274f0 // FUNCTION: SHH360 0x82e121d8
	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b275d0 // FUNCTION: SHH360 0x82e092a8
	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); } c.Flashlight_Suspend(); c.AnimCam_StandardPlay(c.CAM_ims_helldoor_alx_openin_cam, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b275f0 // FUNCTION: SHH360 0x82e092b0







	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.Flashlight_Release();) // FUNCTION: SHH 0x10b27690 // FUNCTION: SHH360 0x82e09370
	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b276c0 // FUNCTION: SHH360 0x82e093b8


	SCRIPT_SEQUENCE_EVENT(seq_BossDoor_Open, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b276f0 // FUNCTION: SHH360 0x82e093c8
SCRIPT_SEQUENCE_TICK(seq_BossDoor_Open, char_script_Human) // FUNCTION: SHH 0x10b27710 // FUNCTION: SHH360 0x82e093d0

SCRIPT_SEQUENCE_INSTANCE(seq_BossDoor_Open) // FUNCTION: SHH360 0x82e1a388










short sq_idx_Vault_ThreeFeet;
SCRIPT_SEQUENCE(seq_Vault_ThreeFeet, char_script_Human, "Vault_ThreeFeet", sq_idx_Vault_ThreeFeet) // FUNCTION: SHH 0x10b27740 // FUNCTION: SHH360 0x82e1a3d8

SCRIPT_SEQUENCE_INIT(seq_Vault_ThreeFeet) // FUNCTION: SHH 0x10b27790 // FUNCTION: SHH360 0x82e122c8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Vault";

SCRIPT_SEQUENCE_EVENTS(seq_Vault_ThreeFeet) // FUNCTION: SHH 0x10b277d0 // FUNCTION: SHH360 0x82e12300
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b27af0 // FUNCTION: SHH360 0x82e093d8
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.CAM_ims_alx_vault_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message);) // FUNCTION: SHH 0x10b27b10 // FUNCTION: SHH360 0x82e093e0





	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b27ba0 // FUNCTION: SHH360 0x82e09488


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b27bd0 // FUNCTION: SHH360 0x82e09498


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10b27bf0 // FUNCTION: SHH360 0x82e094a8
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true);) // FUNCTION: SHH 0x10b27c10 // FUNCTION: SHH360 0x82e094b0


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(20, 30, -1), ) // FUNCTION: SHH 0x10b27c50 // FUNCTION: SHH360 0x82e094f8
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true);) // FUNCTION: SHH 0x10b27c70 // FUNCTION: SHH360 0x82e09500



	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(32, 42, -1), ) // FUNCTION: SHH 0x10b27ce0 // FUNCTION: SHH360 0x82e09568
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false);) // FUNCTION: SHH 0x10b27d00 // FUNCTION: SHH360 0x82e09570


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(44, 59, -1), ) // FUNCTION: SHH 0x10b27d40 // FUNCTION: SHH360 0x82e095b8
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet, char_script_Human, TFrameRangeCondition condition(60, 75, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b27d60 // FUNCTION: SHH360 0x82e095c0


SCRIPT_SEQUENCE_TICK(seq_Vault_ThreeFeet, char_script_Human) // FUNCTION: SHH 0x10b27e50 // FUNCTION: SHH360 0x82e09708

SCRIPT_SEQUENCE_INSTANCE(seq_Vault_ThreeFeet) // FUNCTION: SHH360 0x82e1a440



short sq_idx_Vault_ThreeFeet_Window;
SCRIPT_SEQUENCE(seq_Vault_ThreeFeet_Window, char_script_Human, "Vault_ThreeFeet_Window", sq_idx_Vault_ThreeFeet_Window) // FUNCTION: SHH 0x10b27e80 // FUNCTION: SHH360 0x82e1a490

SCRIPT_SEQUENCE_INIT(seq_Vault_ThreeFeet_Window) // FUNCTION: SHH 0x10b27ed0 // FUNCTION: SHH360 0x82e125e8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);


	m_animName = "IMS_ALX_Vault";

SCRIPT_SEQUENCE_EVENTS(seq_Vault_ThreeFeet_Window) // FUNCTION: SHH 0x10b27f10 // FUNCTION: SHH360 0x82e12620
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b28230 // FUNCTION: SHH360 0x82e09710
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_StandardPlay(c.CAM_ims_alx_vault_cam, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b28250 // FUNCTION: SHH360 0x82e09718



	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b282c0 // FUNCTION: SHH360 0x82e09788


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b282f0 // FUNCTION: SHH360 0x82e09798


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10b28310 // FUNCTION: SHH360 0x82e097a8
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(19, 19, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, true);) // FUNCTION: SHH 0x10b28330 // FUNCTION: SHH360 0x82e097b0


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(20, 30, -1), ) // FUNCTION: SHH 0x10b28370 // FUNCTION: SHH360 0x82e097f8
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftFoot, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, true);) // FUNCTION: SHH 0x10b28390 // FUNCTION: SHH360 0x82e09800



	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(32, 42, -1), ) // FUNCTION: SHH 0x10b28400 // FUNCTION: SHH360 0x82e09868
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_rightLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightFoot, false);) // FUNCTION: SHH 0x10b28420 // FUNCTION: SHH360 0x82e09870


	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(44, 59, -1), ) // FUNCTION: SHH 0x10b28460 // FUNCTION: SHH360 0x82e098b8
	SCRIPT_SEQUENCE_EVENT(seq_Vault_ThreeFeet_Window, char_script_Human, TFrameRangeCondition condition(60, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b28480 // FUNCTION: SHH360 0x82e098c0


SCRIPT_SEQUENCE_TICK(seq_Vault_ThreeFeet_Window, char_script_Human) // FUNCTION: SHH 0x10b28570 // FUNCTION: SHH360 0x82e09a08

SCRIPT_SEQUENCE_INSTANCE(seq_Vault_ThreeFeet_Window) // FUNCTION: SHH360 0x82e1a4f8










short sq_idx_GapJump_SixFeet;
SCRIPT_SEQUENCE(seq_GapJump_SixFeet, char_script_Human, "GapJump_SixFeet", sq_idx_GapJump_SixFeet) // FUNCTION: SHH 0x10b285a0 // FUNCTION: SHH360 0x82e1a548

SCRIPT_SEQUENCE_INIT(seq_GapJump_SixFeet) // FUNCTION: SHH 0x10b285f0 // FUNCTION: SHH360 0x82e12900
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Gap_6ft_Jump";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_SixFeet) // FUNCTION: SHH 0x10b28630 // FUNCTION: SHH360 0x82e12938
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b28800 // FUNCTION: SHH360 0x82e09a10
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b28820 // FUNCTION: SHH360 0x82e09a18



	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b28860 // FUNCTION: SHH360 0x82e09a40


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b28890 // FUNCTION: SHH360 0x82e09a50


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b288b0 // FUNCTION: SHH360 0x82e09a60
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(13, 13, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b288d0 // FUNCTION: SHH360 0x82e09a68

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(14, 41, -1), ) // FUNCTION: SHH 0x10b28940 // FUNCTION: SHH360 0x82e09af0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_SixFeet, char_script_Human, TFrameRangeCondition condition(42, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); } if (c.Item_IsWeaponInHand(2, -1) || !c.Weapon_IsAnythingHeld(-1)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b28960 // FUNCTION: SHH360 0x82e09af8




SCRIPT_SEQUENCE_TICK(seq_GapJump_SixFeet, char_script_Human) // FUNCTION: SHH 0x10b28a80 // FUNCTION: SHH360 0x82e09c90

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_SixFeet) // FUNCTION: SHH360 0x82e1a5b0



short sq_idx_GapJump_TwelveFeet;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet, char_script_Human, "GapJump_TwelveFeet", sq_idx_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b28ab0 // FUNCTION: SHH360 0x82e1a600

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b28b00 // FUNCTION: SHH360 0x82e12af0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Gap_12ft_jumpland";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet) // FUNCTION: SHH 0x10b28b40 // FUNCTION: SHH360 0x82e12b28
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b28e10 // FUNCTION: SHH360 0x82e09c98
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b28e30 // FUNCTION: SHH360 0x82e09ca0



	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b28e70 // FUNCTION: SHH360 0x82e09cf0


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.IMS_AttachmentName() == TIDStringLiteral("attachmentPoint1"))) { c.IMS_SwitchState("Hang_1", "attachmentPoint1", false); } else { c.IMS_SwitchState("Hang_2", "attachmentPoint2", false); }) // FUNCTION: SHH 0x10b28e90 // FUNCTION: SHH360 0x82e09d00





	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b28fc0 // FUNCTION: SHH360 0x82e09dc0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(20, 20, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b28fe0 // FUNCTION: SHH360 0x82e09dc8

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(21, 65, -1), ) // FUNCTION: SHH 0x10b29050 // FUNCTION: SHH360 0x82e09e50
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(66, 66, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b29070 // FUNCTION: SHH360 0x82e09e58

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(67, 134, -1), ) // FUNCTION: SHH 0x10b290e0 // FUNCTION: SHH360 0x82e09ee0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(135, 135, 0), c.DisplayButtonPressPrompt(true, 0);) // FUNCTION: SHH 0x10b29100 // FUNCTION: SHH360 0x82e09ee8

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet, char_script_Human, TFrameRangeCondition condition(136, -1, -1), ) // FUNCTION: SHH 0x10b29130 // FUNCTION: SHH360 0x82e09ef8
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet, char_script_Human) // FUNCTION: SHH 0x10b29150 // FUNCTION: SHH360 0x82e09f00

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet) // FUNCTION: SHH360 0x82e1a668



short sq_idx_GapJump_TwelveFeet_Hang;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet_Hang, char_script_Human, "GapJump_TwelveFeet_Hang", sq_idx_GapJump_TwelveFeet_Hang) // FUNCTION: SHH 0x10b29180 // FUNCTION: SHH360 0x82e1a6b8

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet_Hang) // FUNCTION: SHH 0x10b291d0 // FUNCTION: SHH360 0x82e12dc0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_looped);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Jump_12ft_HangIdle";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet_Hang) // FUNCTION: SHH 0x10b29220 // FUNCTION: SHH360 0x82e12e00
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29300 // FUNCTION: SHH360 0x82e09f08
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b29320 // FUNCTION: SHH360 0x82e09f10


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.iButtonPressCounter = 0; c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b29360 // FUNCTION: SHH360 0x82e09f38





	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), ) // FUNCTION: SHH 0x10b293a0 // FUNCTION: SHH360 0x82e09f88
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Hang, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b293c0 // FUNCTION: SHH360 0x82e09f90
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet_Hang, char_script_Human) // FUNCTION: SHH 0x10b293e0 // FUNCTION: SHH360 0x82e09f98
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; } if (!c.gbCommand_WasOn(c.iButtonPressID, 12, 0, 2) && c.iButtonPressCounter > 0) { c.iButtonPressCounter = c.iButtonPressCounter - 1; } if (c.iButtonPressCounter >= 9) { if ((c.IMS_AttachmentName() == TIDStringLiteral("attachmentPoint1"))) { c.IMS_SwitchState("Climb_1", "attachmentPoint1", false); } else { c.IMS_SwitchState("Climb_2", "attachmentPoint2", false); } }
















SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet_Hang) // FUNCTION: SHH360 0x82e1a720



short sq_idx_GapJump_TwelveFeet_Climb;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet_Climb, char_script_Human, "GapJump_TwelveFeet_Climb", sq_idx_GapJump_TwelveFeet_Climb) // FUNCTION: SHH 0x10b29590 // FUNCTION: SHH360 0x82e1a770

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet_Climb) // FUNCTION: SHH 0x10b295e0 // FUNCTION: SHH360 0x82e12ef0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Jump_12ft_Climbup";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet_Climb) // FUNCTION: SHH 0x10b29620 // FUNCTION: SHH360 0x82e12f28
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29700 // FUNCTION: SHH360 0x82e0a0d0
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b29720 // FUNCTION: SHH360 0x82e0a0d8


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b29760 // FUNCTION: SHH360 0x82e0a100



	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b29780 // FUNCTION: SHH360 0x82e0a110


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Climb, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b297b0 // FUNCTION: SHH360 0x82e0a120
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet_Climb, char_script_Human) // FUNCTION: SHH 0x10b297d0 // FUNCTION: SHH360 0x82e0a128

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet_Climb) // FUNCTION: SHH360 0x82e1a7d8




short sq_idx_GapJump_TwelveFeet_Fast;
SCRIPT_SEQUENCE(seq_GapJump_TwelveFeet_Fast, char_script_Human, "GapJump_TwelveFeet_Fast", sq_idx_GapJump_TwelveFeet_Fast) // FUNCTION: SHH 0x10b29800 // FUNCTION: SHH360 0x82e1a828

SCRIPT_SEQUENCE_INIT(seq_GapJump_TwelveFeet_Fast) // FUNCTION: SHH 0x10b29850 // FUNCTION: SHH360 0x82e13018
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Gap_12ft_Jump_Better";

SCRIPT_SEQUENCE_EVENTS(seq_GapJump_TwelveFeet_Fast) // FUNCTION: SHH 0x10b29890 // FUNCTION: SHH360 0x82e13050
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29ab0 // FUNCTION: SHH360 0x82e0a130
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b29ad0 // FUNCTION: SHH360 0x82e0a138


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b29b10 // FUNCTION: SHH360 0x82e0a160


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b29b30 // FUNCTION: SHH360 0x82e0a170


	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(0, 7, -1), ) // FUNCTION: SHH 0x10b29b60 // FUNCTION: SHH360 0x82e0a180
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(8, 8, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b29b80 // FUNCTION: SHH360 0x82e0a188

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(9, 55, -1), ) // FUNCTION: SHH 0x10b29bf0 // FUNCTION: SHH360 0x82e0a210
	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(56, 56, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b29c10 // FUNCTION: SHH360 0x82e0a218

	SCRIPT_SEQUENCE_EVENT(seq_GapJump_TwelveFeet_Fast, char_script_Human, TFrameRangeCondition condition(57, -1, -1), ) // FUNCTION: SHH 0x10b29c80 // FUNCTION: SHH360 0x82e0a2a0
SCRIPT_SEQUENCE_TICK(seq_GapJump_TwelveFeet_Fast, char_script_Human) // FUNCTION: SHH 0x10b29ca0 // FUNCTION: SHH360 0x82e0a2a8

SCRIPT_SEQUENCE_INSTANCE(seq_GapJump_TwelveFeet_Fast) // FUNCTION: SHH360 0x82e1a890









short sq_idx_Crouch_FourFeet;
SCRIPT_SEQUENCE(seq_Crouch_FourFeet, char_script_Human, "Crouch_FourFeet", sq_idx_Crouch_FourFeet) // FUNCTION: SHH 0x10b29cd0 // FUNCTION: SHH360 0x82e1a8e0

SCRIPT_SEQUENCE_INIT(seq_Crouch_FourFeet) // FUNCTION: SHH 0x10b29d20 // FUNCTION: SHH360 0x82e13250
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Crouch";

SCRIPT_SEQUENCE_EVENTS(seq_Crouch_FourFeet) // FUNCTION: SHH 0x10b29d60 // FUNCTION: SHH360 0x82e15ce0
	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b29e40 // FUNCTION: SHH360 0x82e0a2b0
	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.CAM_ims_alx_crouch_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); c.AnimCam_Play(pathSet); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b29e60 // FUNCTION: SHH360 0x82e13288











	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2a020 // FUNCTION: SHH360 0x82e0a2b8


	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2a050 // FUNCTION: SHH360 0x82e0a2c8


	SCRIPT_SEQUENCE_EVENT(seq_Crouch_FourFeet, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b2a070 // FUNCTION: SHH360 0x82e0a2d8
SCRIPT_SEQUENCE_TICK(seq_Crouch_FourFeet, char_script_Human) // FUNCTION: SHH 0x10b2a090 // FUNCTION: SHH360 0x82e0a2e0

SCRIPT_SEQUENCE_INSTANCE(seq_Crouch_FourFeet) // FUNCTION: SHH360 0x82e1a948








































short sq_idx_Ledge_4ftUp;
SCRIPT_SEQUENCE(seq_Ledge_4ftUp, char_script_Human, "Ledge_4ftUp", sq_idx_Ledge_4ftUp) // FUNCTION: SHH 0x10b2a0c0 // FUNCTION: SHH360 0x82e1a998

SCRIPT_SEQUENCE_INIT(seq_Ledge_4ftUp) // FUNCTION: SHH 0x10b2a110 // FUNCTION: SHH360 0x82e133b8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Ledge_4ft_Up";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_4ftUp) // FUNCTION: SHH 0x10b2a150 // FUNCTION: SHH360 0x82e133f0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2a320 // FUNCTION: SHH360 0x82e0a2e8
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b2a340 // FUNCTION: SHH360 0x82e0a2f0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2a380 // FUNCTION: SHH360 0x82e0a318


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2a3a0 // FUNCTION: SHH360 0x82e0a328


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b2a3d0 // FUNCTION: SHH360 0x82e0a338
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(2, 2, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b2a3f0 // FUNCTION: SHH360 0x82e0a340

	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(3, 71, -1), ) // FUNCTION: SHH 0x10b2a460 // FUNCTION: SHH360 0x82e0a3c8
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftUp, char_script_Human, TFrameRangeCondition condition(72, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); } if (c.Item_IsWeaponInHand(2, -1) || !c.Weapon_IsAnythingHeld(-1)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b2a480 // FUNCTION: SHH360 0x82e0a3d0




SCRIPT_SEQUENCE_TICK(seq_Ledge_4ftUp, char_script_Human) // FUNCTION: SHH 0x10b2a5a0 // FUNCTION: SHH360 0x82e0a568

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_4ftUp) // FUNCTION: SHH360 0x82e1aa00



short sq_idx_Ledge_4ftDown;
SCRIPT_SEQUENCE(seq_Ledge_4ftDown, char_script_Human, "Ledge_4ftDown", sq_idx_Ledge_4ftDown) // FUNCTION: SHH 0x10b2a5d0 // FUNCTION: SHH360 0x82e1aa50

SCRIPT_SEQUENCE_INIT(seq_Ledge_4ftDown) // FUNCTION: SHH 0x10b2a620 // FUNCTION: SHH360 0x82e135a8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Ledge_4ft_Down";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_4ftDown) // FUNCTION: SHH 0x10b2a660 // FUNCTION: SHH360 0x82e135e0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2a830 // FUNCTION: SHH360 0x82e0a570
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b2a850 // FUNCTION: SHH360 0x82e0a578


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2a890 // FUNCTION: SHH360 0x82e0a5a0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2a8b0 // FUNCTION: SHH360 0x82e0a5b0


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(0, 20, -1), ) // FUNCTION: SHH 0x10b2a8e0 // FUNCTION: SHH360 0x82e0a5c0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(21, 21, 0), c.GroundEffect(TString("bind_rightfoot"), false, 4); int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b2a900 // FUNCTION: SHH360 0x82e0a5c8


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(22, 63, -1), ) // FUNCTION: SHH 0x10b2a990 // FUNCTION: SHH360 0x82e0a670
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_4ftDown, char_script_Human, TFrameRangeCondition condition(64, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b2a9b0 // FUNCTION: SHH360 0x82e0a678






SCRIPT_SEQUENCE_TICK(seq_Ledge_4ftDown, char_script_Human) // FUNCTION: SHH 0x10b2aaa0 // FUNCTION: SHH360 0x82e0a7c0

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_4ftDown) // FUNCTION: SHH360 0x82e1aab8




short sq_idx_Ledge_8ftUp;
SCRIPT_SEQUENCE(seq_Ledge_8ftUp, char_script_Human, "Ledge_8ftUp", sq_idx_Ledge_8ftUp) // FUNCTION: SHH 0x10b2aad0 // FUNCTION: SHH360 0x82e1ab08

SCRIPT_SEQUENCE_INIT(seq_Ledge_8ftUp) // FUNCTION: SHH 0x10b2ab20 // FUNCTION: SHH360 0x82e13798
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ledge_8ft_Up";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_8ftUp) // FUNCTION: SHH 0x10b2ab60 // FUNCTION: SHH360 0x82e137d0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2ad30 // FUNCTION: SHH360 0x82e0a7c8
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.ims_alx_ledge_8ft_up_cam, 0.0f, 0.0f, true, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message);) // FUNCTION: SHH 0x10b2ad50 // FUNCTION: SHH360 0x82e0a7d0





	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2ade0 // FUNCTION: SHH360 0x82e0a878


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2ae00 // FUNCTION: SHH360 0x82e0a888


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(0, 12, -1), ) // FUNCTION: SHH 0x10b2ae30 // FUNCTION: SHH360 0x82e0a898
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(13, 13, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); }) // FUNCTION: SHH 0x10b2ae50 // FUNCTION: SHH360 0x82e0a8a0

	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(14, 150, -1), ) // FUNCTION: SHH 0x10b2aec0 // FUNCTION: SHH360 0x82e0a928
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftUp, char_script_Human, TFrameRangeCondition condition(151, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) || c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.BlendFromCommittedState(-1, -1); } if (c.Item_IsWeaponInHand(2, -1) || !c.Weapon_IsAnythingHeld(-1)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b2aee0 // FUNCTION: SHH360 0x82e0a930




SCRIPT_SEQUENCE_TICK(seq_Ledge_8ftUp, char_script_Human) // FUNCTION: SHH 0x10b2b000 // FUNCTION: SHH360 0x82e0aac8

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_8ftUp) // FUNCTION: SHH360 0x82e1ab70



short sq_idx_Ledge_8ftDown;
SCRIPT_SEQUENCE(seq_Ledge_8ftDown, char_script_Human, "Ledge_8ftDown", sq_idx_Ledge_8ftDown) // FUNCTION: SHH 0x10b2b030 // FUNCTION: SHH360 0x82e1abc0

SCRIPT_SEQUENCE_INIT(seq_Ledge_8ftDown) // FUNCTION: SHH 0x10b2b080 // FUNCTION: SHH360 0x82e13988
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ledge_8ft_Down";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_8ftDown) // FUNCTION: SHH 0x10b2b0c0 // FUNCTION: SHH360 0x82e139c0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2b240 // FUNCTION: SHH360 0x82e0aad0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.AnimCam_RandomPlay(c.ims_alx_ledge_8ft_down_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b2b260 // FUNCTION: SHH360 0x82e0aad8



	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2b2c0 // FUNCTION: SHH360 0x82e0ab50


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2b2e0 // FUNCTION: SHH360 0x82e0ab60


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(0, 48, -1), ) // FUNCTION: SHH 0x10b2b310 // FUNCTION: SHH360 0x82e0ab70
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(49, 49, 0), int randVal = c.giRandom(0, 1); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && randVal == 0) { c.PlayDialogLine("EJP", 0, false, false, 0); } c.GroundEffect(TString("bind_rightfoot"), false, 4);) // FUNCTION: SHH 0x10b2b330 // FUNCTION: SHH360 0x82e0ab78


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_8ftDown, char_script_Human, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10b2b3c0 // FUNCTION: SHH360 0x82e0ac20
SCRIPT_SEQUENCE_TICK(seq_Ledge_8ftDown, char_script_Human) // FUNCTION: SHH 0x10b2b3e0 // FUNCTION: SHH360 0x82e0ac28

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_8ftDown) // FUNCTION: SHH360 0x82e1ac28




short sq_idx_Ledge_12ftDown;
SCRIPT_SEQUENCE(seq_Ledge_12ftDown, char_script_Human, "Ledge_12ftDown", sq_idx_Ledge_12ftDown) // FUNCTION: SHH 0x10b2b410 // FUNCTION: SHH360 0x82e1ac78

SCRIPT_SEQUENCE_INIT(seq_Ledge_12ftDown) // FUNCTION: SHH 0x10b2b460 // FUNCTION: SHH360 0x82e13b30
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ledge_12ft_Down";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_12ftDown) // FUNCTION: SHH 0x10b2b4a0 // FUNCTION: SHH360 0x82e15dd0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2b620 // FUNCTION: SHH360 0x82e0ac30
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ledge_12ft_down_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b2b640 // FUNCTION: SHH360 0x82e13b68













	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2b960 // FUNCTION: SHH360 0x82e0ac38


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2b980 // FUNCTION: SHH360 0x82e0ac48

	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(0, 146, -1), ) // FUNCTION: SHH 0x10b2b9b0 // FUNCTION: SHH360 0x82e0ac58
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(147, 147, 0), c.GroundEffect(TString("bind_rightfoot"), false, 4); c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b2b9d0 // FUNCTION: SHH360 0x82e0ac60


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown, char_script_Human, TFrameRangeCondition condition(148, -1, -1), ) // FUNCTION: SHH 0x10b2ba20 // FUNCTION: SHH360 0x82e0acd0
SCRIPT_SEQUENCE_TICK(seq_Ledge_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b2ba40 // FUNCTION: SHH360 0x82e0acd8

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_12ftDown) // FUNCTION: SHH360 0x82e1ace0



short sq_idx_Ledge_12ftDown_v2;
SCRIPT_SEQUENCE(seq_Ledge_12ftDown_v2, char_script_Human, "Ledge_12ftDown_v2", sq_idx_Ledge_12ftDown_v2) // FUNCTION: SHH 0x10b2ba70 // FUNCTION: SHH360 0x82e1ad30

SCRIPT_SEQUENCE_INIT(seq_Ledge_12ftDown_v2) // FUNCTION: SHH 0x10b2bac0 // FUNCTION: SHH360 0x82e13cf8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);
	m_animName = "IMS_ALX_Ledge_12ft_Down_v2";

SCRIPT_SEQUENCE_EVENTS(seq_Ledge_12ftDown_v2) // FUNCTION: SHH 0x10b2bb00 // FUNCTION: SHH360 0x82e15f40
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2bc80 // FUNCTION: SHH360 0x82e0ace0
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ledge_12ft_down_v2_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); }) // FUNCTION: SHH 0x10b2bca0 // FUNCTION: SHH360 0x82e13d30













	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2bfc0 // FUNCTION: SHH360 0x82e0ace8


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2bfe0 // FUNCTION: SHH360 0x82e0acf8


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TFrameRangeCondition condition(0, 132, -1), ) // FUNCTION: SHH 0x10b2c010 // FUNCTION: SHH360 0x82e0ad08
	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TFrameRangeCondition condition(133, 133, 0), c.GroundEffect(TString("bind_rightfoot"), false, 4); c.PlayDialogLine("EJP", 0, false, false, 0);) // FUNCTION: SHH 0x10b2c030 // FUNCTION: SHH360 0x82e0ad10


	SCRIPT_SEQUENCE_EVENT(seq_Ledge_12ftDown_v2, char_script_Human, TFrameRangeCondition condition(134, -1, -1), ) // FUNCTION: SHH 0x10b2c080 // FUNCTION: SHH360 0x82e0ad80
SCRIPT_SEQUENCE_TICK(seq_Ledge_12ftDown_v2, char_script_Human) // FUNCTION: SHH 0x10b2c0a0 // FUNCTION: SHH360 0x82e0ad88

SCRIPT_SEQUENCE_INSTANCE(seq_Ledge_12ftDown_v2) // FUNCTION: SHH360 0x82e1ad98










short sq_idx_Ladder_12ftUp;
SCRIPT_SEQUENCE(seq_Ladder_12ftUp, char_script_Human, "Ladder_12ftUp", sq_idx_Ladder_12ftUp) // FUNCTION: SHH 0x10b2c0d0 // FUNCTION: SHH360 0x82e1ade8

SCRIPT_SEQUENCE_INIT(seq_Ladder_12ftUp) // FUNCTION: SHH 0x10b2c120 // FUNCTION: SHH360 0x82e13ec0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_12ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_12ftUp) // FUNCTION: SHH 0x10b2c160 // FUNCTION: SHH360 0x82e13ef8
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2c240 // FUNCTION: SHH360 0x82e0ad90
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_RandomPlay(c.ims_alx_ladder_12ft_climbup_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); c.Inventory_FadeDown(-1.0f); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10b2c260 // FUNCTION: SHH360 0x82e0ad98







	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2c300 // FUNCTION: SHH360 0x82e0ae50
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2c340 // FUNCTION: SHH360 0x82e0ae98


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2c370 // FUNCTION: SHH360 0x82e0aea8

SCRIPT_SEQUENCE_TICK(seq_Ladder_12ftUp, char_script_Human) // FUNCTION: SHH 0x10b2c3a0 // FUNCTION: SHH360 0x82e0aeb8

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_12ftUp) // FUNCTION: SHH360 0x82e1ae50



short sq_idx_Ladder_12ftDown;
SCRIPT_SEQUENCE(seq_Ladder_12ftDown, char_script_Human, "Ladder_12ftDown", sq_idx_Ladder_12ftDown) // FUNCTION: SHH 0x10b2c3d0 // FUNCTION: SHH360 0x82e1aea0

SCRIPT_SEQUENCE_INIT(seq_Ladder_12ftDown) // FUNCTION: SHH 0x10b2c420 // FUNCTION: SHH360 0x82e13fe8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_12ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_12ftDown) // FUNCTION: SHH 0x10b2c460 // FUNCTION: SHH360 0x82e160b0
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2c5e0 // FUNCTION: SHH360 0x82e0aec0
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10b2c600 // FUNCTION: SHH360 0x82e0aec8
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2c650 // FUNCTION: SHH360 0x82e0af28
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2c690 // FUNCTION: SHH360 0x82e0af70


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2c6c0 // FUNCTION: SHH360 0x82e0af80

	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.IMS_LadderSpeedScaler(0.5f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ladder_12ft_climbdown_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b2c6f0 // FUNCTION: SHH360 0x82e14020














	SCRIPT_SEQUENCE_EVENT(seq_Ladder_12ftDown, char_script_Human, TFrameRangeCondition condition(17, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2ca30 // FUNCTION: SHH360 0x82e0af90

SCRIPT_SEQUENCE_TICK(seq_Ladder_12ftDown, char_script_Human) // FUNCTION: SHH 0x10b2ca60 // FUNCTION: SHH360 0x82e0afa0

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_12ftDown) // FUNCTION: SHH360 0x82e1af08




short sq_idx_Ladder_20ftUp;
SCRIPT_SEQUENCE(seq_Ladder_20ftUp, char_script_Human, "Ladder_20ftUp", sq_idx_Ladder_20ftUp) // FUNCTION: SHH 0x10b2ca90 // FUNCTION: SHH360 0x82e1af58

SCRIPT_SEQUENCE_INIT(seq_Ladder_20ftUp) // FUNCTION: SHH 0x10b2cae0 // FUNCTION: SHH360 0x82e141d0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_20ft_ClimbUp";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_20ftUp) // FUNCTION: SHH 0x10b2cb20 // FUNCTION: SHH360 0x82e14208
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2cc00 // FUNCTION: SHH360 0x82e0afa8
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_RandomPlay(c.ims_alx_ladder_20ft_climbup_cam, 0.0f, 0.0f, false, ITP_SLOWFASTSLOW, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); c.Inventory_FadeDown(-1.0f); c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000);) // FUNCTION: SHH 0x10b2cc20 // FUNCTION: SHH360 0x82e0afb0







	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.Inventory_FadeUp(-1.0f);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2ccc0 // FUNCTION: SHH360 0x82e0b068
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2cd00 // FUNCTION: SHH360 0x82e0b0b0


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftUp, char_script_Human, TFrameRangeCondition condition(0, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2cd30 // FUNCTION: SHH360 0x82e0b0c0

SCRIPT_SEQUENCE_TICK(seq_Ladder_20ftUp, char_script_Human) // FUNCTION: SHH 0x10b2cd60 // FUNCTION: SHH360 0x82e0b0d0

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_20ftUp) // FUNCTION: SHH360 0x82e1afc0



short sq_idx_Ladder_20ftDown;
SCRIPT_SEQUENCE(seq_Ladder_20ftDown, char_script_Human, "Ladder_20ftDown", sq_idx_Ladder_20ftDown) // FUNCTION: SHH 0x10b2cd90 // FUNCTION: SHH360 0x82e1b010

SCRIPT_SEQUENCE_INIT(seq_Ladder_20ftDown) // FUNCTION: SHH 0x10b2cde0 // FUNCTION: SHH360 0x82e142f8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Ladder_20ft_ClimbDown";

SCRIPT_SEQUENCE_EVENTS(seq_Ladder_20ftDown) // FUNCTION: SHH 0x10b2ce20 // FUNCTION: SHH360 0x82e16220
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2cfa0 // FUNCTION: SHH360 0x82e0b0d8
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.Inventory_FadeDown(-1.0f);) // FUNCTION: SHH 0x10b2cfc0 // FUNCTION: SHH360 0x82e0b0e0
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b2d010 // FUNCTION: SHH360 0x82e0b140
	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2d050 // FUNCTION: SHH360 0x82e0b188


	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(0, 15, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2d080 // FUNCTION: SHH360 0x82e0b198

	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(16, 16, 0), c.IMS_LadderSpeedScaler(0.5f); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { TAnimatedCameraPotentialPathSet pathSet(c.ims_alx_ladder_20ft_climbdown_cam); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, 0.0f, 0.0f, false, ITP_LINEAR)); pathSet.GetPotentialPath(0).SetCheckCollision(false); pathSet.GetPotentialPath(1).SetCheckCollision(false); pathSet.GetPotentialPath(2).SetCheckCollision(false); c.AnimCam_Play(pathSet); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b2d0b0 // FUNCTION: SHH360 0x82e14330














	SCRIPT_SEQUENCE_EVENT(seq_Ladder_20ftDown, char_script_Human, TFrameRangeCondition condition(17, -1, -1), c.IMS_LadderSpeedScaler(0.5f);) // FUNCTION: SHH 0x10b2d3f0 // FUNCTION: SHH360 0x82e0b1a8

SCRIPT_SEQUENCE_TICK(seq_Ladder_20ftDown, char_script_Human) // FUNCTION: SHH 0x10b2d420 // FUNCTION: SHH360 0x82e0b1b8

SCRIPT_SEQUENCE_INSTANCE(seq_Ladder_20ftDown) // FUNCTION: SHH360 0x82e1b078









short sq_idx_SqueezeThrough_Short;
SCRIPT_SEQUENCE(seq_SqueezeThrough_Short, char_script_Human, "SqueezeThrough_Short", sq_idx_SqueezeThrough_Short) // FUNCTION: SHH 0x10b2d450 // FUNCTION: SHH360 0x82e1b0c8
SCRIPT_SEQUENCE_INIT(seq_SqueezeThrough_Short) // FUNCTION: SHH 0x10b2d4a0 // FUNCTION: SHH360 0x82e144e0
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_doNotSetFriction);

	m_animName = "IMS_ALX_Squeeze_Through_Short";

SCRIPT_SEQUENCE_EVENTS(seq_SqueezeThrough_Short) // FUNCTION: SHH 0x10b2d4e0 // FUNCTION: SHH360 0x82e14518
	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2d5c0 // FUNCTION: SHH360 0x82e0b1c0
	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.AnimCam_StandardPlay(c.CAM_IMS_SqueezeThrough_Short, 0.0f, 0.0f, false, ITP_LINEAR, true); TFloatMessage message(6, 2.0f); c.SendMessageToCamera(6, &message); }) // FUNCTION: SHH 0x10b2d5e0 // FUNCTION: SHH360 0x82e0b1c8








	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10b2d690 // FUNCTION: SHH360 0x82e0b2a8


	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2d6b0 // FUNCTION: SHH360 0x82e0b2b8

	SCRIPT_SEQUENCE_EVENT(seq_SqueezeThrough_Short, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b2d6e0 // FUNCTION: SHH360 0x82e0b2c8
SCRIPT_SEQUENCE_TICK(seq_SqueezeThrough_Short, char_script_Human) // FUNCTION: SHH 0x10b2d700 // FUNCTION: SHH360 0x82e0b2d0
SCRIPT_SEQUENCE_INSTANCE(seq_SqueezeThrough_Short) // FUNCTION: SHH360 0x82e1b130



short sq_idx_Alex_Button_Press;
SCRIPT_SEQUENCE(seq_Alex_Button_Press, char_script_Human, "Alex_Button_Press", sq_idx_Alex_Button_Press) // FUNCTION: SHH 0x10b2d730 // FUNCTION: SHH360 0x82e1b180

SCRIPT_SEQUENCE_INIT(seq_Alex_Button_Press) // FUNCTION: SHH 0x10b2d780 // FUNCTION: SHH360 0x82e14608
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_suspended);

	m_animName = "ims_alx_elevator_buttonpush";

SCRIPT_SEQUENCE_EVENTS(seq_Alex_Button_Press) // FUNCTION: SHH 0x10b2d7b0 // FUNCTION: SHH360 0x82e14630
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2d870 // FUNCTION: SHH360 0x82e0b2d8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AnimCam_StandardPlay(c.ims_alx_elevator_buttonpush_CAM, 0.5f, 0.5f, true, ITP_SLOWFASTSLOW, true);) // FUNCTION: SHH 0x10b2d890 // FUNCTION: SHH360 0x82e0b2e0


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2d8e0 // FUNCTION: SHH360 0x82e0b308


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Button_Press, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b2d910 // FUNCTION: SHH360 0x82e0b318
SCRIPT_SEQUENCE_TICK(seq_Alex_Button_Press, char_script_Human) // FUNCTION: SHH 0x10b2d930 // FUNCTION: SHH360 0x82e0b320

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Button_Press) // FUNCTION: SHH360 0x82e1b1e8



short sq_idx_GlassBreak_Knife;
SCRIPT_SEQUENCE(seq_GlassBreak_Knife, char_script_Human, "GlassBreak_Knife", sq_idx_GlassBreak_Knife) // FUNCTION: SHH 0x10b2d960 // FUNCTION: SHH360 0x82e1b238

SCRIPT_SEQUENCE_INIT(seq_GlassBreak_Knife) // FUNCTION: SHH 0x10b2d9b0 // FUNCTION: SHH360 0x82e14708
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_knife_glassbreak";

SCRIPT_SEQUENCE_EVENTS(seq_GlassBreak_Knife) // FUNCTION: SHH 0x10b2d9e0 // FUNCTION: SHH360 0x82e14730
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2db20 // FUNCTION: SHH360 0x82e0b328
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2db40 // FUNCTION: SHH360 0x82e0b330


	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b2db70 // FUNCTION: SHH360 0x82e0b340
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.IMS_SwitchState("BreakGlass", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b2db90 // FUNCTION: SHH360 0x82e0b348

	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Knife, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b2dbc0 // FUNCTION: SHH360 0x82e0b368
SCRIPT_SEQUENCE_TICK(seq_GlassBreak_Knife, char_script_Human) // FUNCTION: SHH 0x10b2dbe0 // FUNCTION: SHH360 0x82e0b370

SCRIPT_SEQUENCE_INSTANCE(seq_GlassBreak_Knife) // FUNCTION: SHH360 0x82e1b2a0



short sq_idx_GlassBreak_Pipe;
SCRIPT_SEQUENCE(seq_GlassBreak_Pipe, char_script_Human, "GlassBreak_Pipe", sq_idx_GlassBreak_Pipe) // FUNCTION: SHH 0x10b2dc10 // FUNCTION: SHH360 0x82e1b2f0

SCRIPT_SEQUENCE_INIT(seq_GlassBreak_Pipe) // FUNCTION: SHH 0x10b2dc60 // FUNCTION: SHH360 0x82e14870
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_pipe_glassbreak";

SCRIPT_SEQUENCE_EVENTS(seq_GlassBreak_Pipe) // FUNCTION: SHH 0x10b2dc90 // FUNCTION: SHH360 0x82e14898
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2ddd0 // FUNCTION: SHH360 0x82e0b378
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2ddf0 // FUNCTION: SHH360 0x82e0b380


	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b2de20 // FUNCTION: SHH360 0x82e0b390
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.IMS_SwitchState("BreakGlass", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b2de40 // FUNCTION: SHH360 0x82e0b398

	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Pipe, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b2de70 // FUNCTION: SHH360 0x82e0b3b8
SCRIPT_SEQUENCE_TICK(seq_GlassBreak_Pipe, char_script_Human) // FUNCTION: SHH 0x10b2de90 // FUNCTION: SHH360 0x82e0b3c0

SCRIPT_SEQUENCE_INSTANCE(seq_GlassBreak_Pipe) // FUNCTION: SHH360 0x82e1b358



short sq_idx_GlassBreak_Shotgun;
SCRIPT_SEQUENCE(seq_GlassBreak_Shotgun, char_script_Human, "GlassBreak_Shotgun", sq_idx_GlassBreak_Shotgun) // FUNCTION: SHH 0x10b2dec0 // FUNCTION: SHH360 0x82e1b3a8

SCRIPT_SEQUENCE_INIT(seq_GlassBreak_Shotgun) // FUNCTION: SHH 0x10b2df10 // FUNCTION: SHH360 0x82e149d8
	m_defaultCategory.Set(_sqcat_suspended);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ims_alx_shotgun_glassbreak";

SCRIPT_SEQUENCE_EVENTS(seq_GlassBreak_Shotgun) // FUNCTION: SHH 0x10b2df40 // FUNCTION: SHH360 0x82e14a00
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b2e080 // FUNCTION: SHH360 0x82e0b3c8
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b2e0a0 // FUNCTION: SHH360 0x82e0b3d0


	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TFrameRangeCondition condition(0, 19, -1), ) // FUNCTION: SHH 0x10b2e0d0 // FUNCTION: SHH360 0x82e0b3e0
	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TFrameRangeCondition condition(20, 20, 0), c.IMS_SwitchState("BreakGlass", "attachmentPoint1", false);) // FUNCTION: SHH 0x10b2e0f0 // FUNCTION: SHH360 0x82e0b3e8

	SCRIPT_SEQUENCE_EVENT(seq_GlassBreak_Shotgun, char_script_Human, TFrameRangeCondition condition(21, -1, -1), ) // FUNCTION: SHH 0x10b2e120 // FUNCTION: SHH360 0x82e0b408
SCRIPT_SEQUENCE_TICK(seq_GlassBreak_Shotgun, char_script_Human) // FUNCTION: SHH 0x10b2e140 // FUNCTION: SHH360 0x82e0b410

SCRIPT_SEQUENCE_INSTANCE(seq_GlassBreak_Shotgun) // FUNCTION: SHH360 0x82e1b410

// FUNCTION: SHH360 0x831d1520 static ??__Eseq_IMS_Idle_inst@seq_IMS_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1598 static ??__Eseq_Lever_Pull_inst@seq_Lever_Pull_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1610 static ??__Eseq_Electric_Lever_Pull_inst@seq_Electric_Lever_Pull_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1688 static ??__Eseq_ValveTurn_In_inst@seq_ValveTurn_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1700 static ??__Eseq_ValveTurn_Stuck_inst@seq_ValveTurn_Stuck_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1778 static ??__Eseq_ValveTurn_Idle_inst@seq_ValveTurn_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d17f0 static ??__Eseq_ValveTurn_Rotate_inst@seq_ValveTurn_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1868 static ??__Eseq_ValveTurn_HandSwitch1_inst@seq_ValveTurn_HandSwitch1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d18e0 static ??__Eseq_ValveTurn_Rotate2_inst@seq_ValveTurn_Rotate2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1958 static ??__Eseq_ValveTurn_HandSwitch2_inst@seq_ValveTurn_HandSwitch2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d19d0 static ??__Eseq_ValveTurn_Rotate3_inst@seq_ValveTurn_Rotate3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1a48 static ??__Eseq_ValveTurn_Hold_Open_inst@seq_ValveTurn_Hold_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1ac0 static ??__Eseq_ValveTurn_Out_inst@seq_ValveTurn_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1b38 static ??__Eseq_ValveTurn_NightmareDoor_inst@seq_ValveTurn_NightmareDoor_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1bb0 static ??__Eseq_ValveTurnMash_In_inst@seq_ValveTurnMash_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1c28 static ??__Eseq_ValveTurnMash_Idle_inst@seq_ValveTurnMash_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1ca0 static ??__Eseq_ValveTurnMash_Rotate_inst@seq_ValveTurnMash_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1d18 static ??__Eseq_ValveTurnMash_Rotate2_inst@seq_ValveTurnMash_Rotate2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1d90 static ??__Eseq_ValveTurnMash_Rotate3_inst@seq_ValveTurnMash_Rotate3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1e08 static ??__Eseq_ValveTurnMash_RotateReverse_inst@seq_ValveTurnMash_RotateReverse_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1e80 static ??__Eseq_ValveTurnMash_Rotate2Reverse_inst@seq_ValveTurnMash_Rotate2Reverse_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1ef8 static ??__Eseq_ValveTurnMash_Rotate3Reverse_inst@seq_ValveTurnMash_Rotate3Reverse_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1f70 static ??__Eseq_ValveTurnMash_Hold_Open_inst@seq_ValveTurnMash_Hold_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d1fe8 static ??__Eseq_ValveTurnMash_Out_inst@seq_ValveTurnMash_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2060 static ??__Eseq_ValveTurnMash_Out_Early_inst@seq_ValveTurnMash_Out_Early_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d20d8 static ??__Eseq_WallTearDown_In_inst@seq_WallTearDown_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2150 static ??__Eseq_WallTearDown_Idle_inst@seq_WallTearDown_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d21c8 static ??__Eseq_WallTearDown_Tug_inst@seq_WallTearDown_Tug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2240 static ??__Eseq_WallTearDown_Struggle_inst@seq_WallTearDown_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d22b8 static ??__Eseq_WallTearDown_Break_inst@seq_WallTearDown_Break_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2330 static ??__Eseq_WallTearDown_Out_inst@seq_WallTearDown_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d23a8 static ??__Eseq_PipePry_In_inst@seq_PipePry_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2420 static ??__Eseq_PipePry_Idle_inst@seq_PipePry_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2498 static ??__Eseq_PipePry_Tug_inst@seq_PipePry_Tug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2510 static ??__Eseq_PipePry_Struggle_inst@seq_PipePry_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2588 static ??__Eseq_PipePry_Pry_inst@seq_PipePry_Pry_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2600 static ??__Eseq_PipePry_Out_inst@seq_PipePry_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2678 static ??__Eseq_FleshWall_In_inst@seq_FleshWall_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d26f0 static ??__Eseq_FleshWall_Idle_inst@seq_FleshWall_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2768 static ??__Eseq_FleshWall_Tug_inst@seq_FleshWall_Tug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d27e0 static ??__Eseq_FleshWall_Struggle_inst@seq_FleshWall_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2858 static ??__Eseq_FleshWall_Cut_inst@seq_FleshWall_Cut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d28d0 static ??__Eseq_FleshWall_Out_inst@seq_FleshWall_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2948 static ??__Eseq_AxeWallSmash1_inst@seq_AxeWallSmash1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d29c0 static ??__Eseq_AxeWallSmashIdle1_inst@seq_AxeWallSmashIdle1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2a38 static ??__Eseq_AxeWallSmash2_inst@seq_AxeWallSmash2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2ab0 static ??__Eseq_AxeWallSmashIdle2_inst@seq_AxeWallSmashIdle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2b28 static ??__Eseq_AxeWallSmash3_inst@seq_AxeWallSmash3_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2ba0 static ??__Eseq_AxeWallSmashOut_inst@seq_AxeWallSmashOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2c18 static ??__Eseq_HoleStruggle_In_inst@seq_HoleStruggle_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2c90 static ??__Eseq_HoleStruggle_Struggle_inst@seq_HoleStruggle_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2d08 static ??__Eseq_HoleStruggle_Success_inst@seq_HoleStruggle_Success_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2d80 static ??__Eseq_HoleStruggle_Fail_inst@seq_HoleStruggle_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2df8 static ??__Eseq_Sentinel_Struggle_In_inst@seq_Sentinel_Struggle_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2e70 static ??__Eseq_Sentinel_Struggle_inst@seq_Sentinel_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2ee8 static ??__Eseq_Sentinel_Struggle_Success_inst@seq_Sentinel_Struggle_Success_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2f60 static ??__Eseq_Sentinel_Struggle_Fail_inst@seq_Sentinel_Struggle_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d2fd8 static ??__Eseq_Sentinel_Solved_inst@seq_Sentinel_Solved_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3050 static ??__Eseq_KeyGrab_In_inst@seq_KeyGrab_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d30c8 static ??__Eseq_KeyGrab_Struggle_inst@seq_KeyGrab_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3140 static ??__Eseq_KeyGrab_Finish_inst@seq_KeyGrab_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d31b8 static ??__Eseq_Push_Object_inst@seq_Push_Object_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3230 static ??__Eseq_MetalCage_FreakOut_inst@seq_MetalCage_FreakOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d32a8 static ??__Eseq_Door_LoadingLeft_inst@seq_Door_LoadingLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3320 static ??__Eseq_Door_LoadingRight_inst@seq_Door_LoadingRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3398 static ??__Eseq_Door_OpenLeft_inst@seq_Door_OpenLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3410 static ??__Eseq_Door_OpenRight_inst@seq_Door_OpenRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3488 static ??__Eseq_Door_FailLeft_inst@seq_Door_FailLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3500 static ??__Eseq_Door_FailRight_inst@seq_Door_FailRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3578 static ??__Eseq_Door_LoadingLeft_Push_inst@seq_Door_LoadingLeft_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d35f0 static ??__Eseq_Door_LoadingRight_Push_inst@seq_Door_LoadingRight_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3668 static ??__Eseq_Door_OpenLeft_Push_inst@seq_Door_OpenLeft_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d36e0 static ??__Eseq_Door_OpenRight_Push_inst@seq_Door_OpenRight_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3758 static ??__Eseq_Door_FailLeft_Push_inst@seq_Door_FailLeft_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d37d0 static ??__Eseq_Door_FailRight_Push_inst@seq_Door_FailRight_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3848 static ??__Eseq_Door_ShoveOpenLeft_inst@seq_Door_ShoveOpenLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d38c0 static ??__Eseq_Door_ShoveOpenRight_inst@seq_Door_ShoveOpenRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3938 static ??__Eseq_Door_ShoveFailLeft_inst@seq_Door_ShoveFailLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d39b0 static ??__Eseq_Door_ShoveFailRight_inst@seq_Door_ShoveFailRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3a28 static ??__Eseq_Door_Open_Dagger_inst@seq_Door_Open_Dagger_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3aa0 static ??__Eseq_Ceremonial_Dagger_M13_inst@seq_Ceremonial_Dagger_M13_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3b18 static ??__Eseq_Door_UnlockLeft_inst@seq_Door_UnlockLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3b90 static ??__Eseq_Door_UnlockRight_inst@seq_Door_UnlockRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3c08 static ??__Eseq_Door_CheckRight_Safe_inst@seq_Door_CheckRight_Safe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3c80 static ??__Eseq_Door_CheckRight_Unsafe_inst@seq_Door_CheckRight_Unsafe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3cf8 static ??__Eseq_Door_HoldRight_In_inst@seq_Door_HoldRight_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3d70 static ??__Eseq_Door_HoldRight_Loop1_inst@seq_Door_HoldRight_Loop1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3de8 static ??__Eseq_Door_HoldRight_Loop2_inst@seq_Door_HoldRight_Loop2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3e60 static ??__Eseq_Door_HoldRight_Out_inst@seq_Door_HoldRight_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3ed8 static ??__Eseq_BossDoor_Open_inst@seq_BossDoor_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3f50 static ??__Eseq_Vault_ThreeFeet_inst@seq_Vault_ThreeFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d3fc8 static ??__Eseq_Vault_ThreeFeet_Window_inst@seq_Vault_ThreeFeet_Window_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4040 static ??__Eseq_GapJump_SixFeet_inst@seq_GapJump_SixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d40b8 static ??__Eseq_GapJump_TwelveFeet_inst@seq_GapJump_TwelveFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4130 static ??__Eseq_GapJump_TwelveFeet_Hang_inst@seq_GapJump_TwelveFeet_Hang_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d41a8 static ??__Eseq_GapJump_TwelveFeet_Climb_inst@seq_GapJump_TwelveFeet_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4220 static ??__Eseq_GapJump_TwelveFeet_Fast_inst@seq_GapJump_TwelveFeet_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4298 static ??__Eseq_Crouch_FourFeet_inst@seq_Crouch_FourFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4310 static ??__Eseq_Ledge_4ftUp_inst@seq_Ledge_4ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4388 static ??__Eseq_Ledge_4ftDown_inst@seq_Ledge_4ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4400 static ??__Eseq_Ledge_8ftUp_inst@seq_Ledge_8ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4478 static ??__Eseq_Ledge_8ftDown_inst@seq_Ledge_8ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d44f0 static ??__Eseq_Ledge_12ftDown_inst@seq_Ledge_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4568 static ??__Eseq_Ledge_12ftDown_v2_inst@seq_Ledge_12ftDown_v2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d45e0 static ??__Eseq_Ladder_12ftUp_inst@seq_Ladder_12ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4658 static ??__Eseq_Ladder_12ftDown_inst@seq_Ladder_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d46d0 static ??__Eseq_Ladder_20ftUp_inst@seq_Ladder_20ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4748 static ??__Eseq_Ladder_20ftDown_inst@seq_Ladder_20ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d47c0 static ??__Eseq_SqueezeThrough_Short_inst@seq_SqueezeThrough_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4838 static ??__Eseq_Alex_Button_Press_inst@seq_Alex_Button_Press_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d48b0 static ??__Eseq_GlassBreak_Knife_inst@seq_GlassBreak_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d4928 static ??__Eseq_GlassBreak_Pipe_inst@seq_GlassBreak_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831d49a0 static ??__Eseq_GlassBreak_Shotgun_inst@seq_GlassBreak_Shotgun_namespace@@YAXXZ
// FUNCTION: SHH360 0x83305ee0 static ??__Fseq_IMS_Idle_inst@seq_IMS_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83305f38 static ??__Fseq_Lever_Pull_inst@seq_Lever_Pull_namespace@@YAXXZ
// FUNCTION: SHH360 0x83305f90 static ??__Fseq_Electric_Lever_Pull_inst@seq_Electric_Lever_Pull_namespace@@YAXXZ
// FUNCTION: SHH360 0x83305fe8 static ??__Fseq_ValveTurn_In_inst@seq_ValveTurn_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306040 static ??__Fseq_ValveTurn_Stuck_inst@seq_ValveTurn_Stuck_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306098 static ??__Fseq_ValveTurn_Idle_inst@seq_ValveTurn_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833060f0 static ??__Fseq_ValveTurn_Rotate_inst@seq_ValveTurn_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306148 static ??__Fseq_ValveTurn_HandSwitch1_inst@seq_ValveTurn_HandSwitch1_namespace@@YAXXZ
// FUNCTION: SHH360 0x833061a0 static ??__Fseq_ValveTurn_Rotate2_inst@seq_ValveTurn_Rotate2_namespace@@YAXXZ
// FUNCTION: SHH360 0x833061f8 static ??__Fseq_ValveTurn_HandSwitch2_inst@seq_ValveTurn_HandSwitch2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306250 static ??__Fseq_ValveTurn_Rotate3_inst@seq_ValveTurn_Rotate3_namespace@@YAXXZ
// FUNCTION: SHH360 0x833062a8 static ??__Fseq_ValveTurn_Hold_Open_inst@seq_ValveTurn_Hold_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306300 static ??__Fseq_ValveTurn_Out_inst@seq_ValveTurn_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306358 static ??__Fseq_ValveTurn_NightmareDoor_inst@seq_ValveTurn_NightmareDoor_namespace@@YAXXZ
// FUNCTION: SHH360 0x833063b0 static ??__Fseq_ValveTurnMash_In_inst@seq_ValveTurnMash_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306408 static ??__Fseq_ValveTurnMash_Idle_inst@seq_ValveTurnMash_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306460 static ??__Fseq_ValveTurnMash_Rotate_inst@seq_ValveTurnMash_Rotate_namespace@@YAXXZ
// FUNCTION: SHH360 0x833064b8 static ??__Fseq_ValveTurnMash_Rotate2_inst@seq_ValveTurnMash_Rotate2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306510 static ??__Fseq_ValveTurnMash_Rotate3_inst@seq_ValveTurnMash_Rotate3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306568 static ??__Fseq_ValveTurnMash_RotateReverse_inst@seq_ValveTurnMash_RotateReverse_namespace@@YAXXZ
// FUNCTION: SHH360 0x833065c0 static ??__Fseq_ValveTurnMash_Rotate2Reverse_inst@seq_ValveTurnMash_Rotate2Reverse_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306618 static ??__Fseq_ValveTurnMash_Rotate3Reverse_inst@seq_ValveTurnMash_Rotate3Reverse_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306670 static ??__Fseq_ValveTurnMash_Hold_Open_inst@seq_ValveTurnMash_Hold_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x833066c8 static ??__Fseq_ValveTurnMash_Out_inst@seq_ValveTurnMash_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306720 static ??__Fseq_ValveTurnMash_Out_Early_inst@seq_ValveTurnMash_Out_Early_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306778 static ??__Fseq_WallTearDown_In_inst@seq_WallTearDown_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x833067d0 static ??__Fseq_WallTearDown_Idle_inst@seq_WallTearDown_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306828 static ??__Fseq_WallTearDown_Tug_inst@seq_WallTearDown_Tug_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306880 static ??__Fseq_WallTearDown_Struggle_inst@seq_WallTearDown_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833068d8 static ??__Fseq_WallTearDown_Break_inst@seq_WallTearDown_Break_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306930 static ??__Fseq_WallTearDown_Out_inst@seq_WallTearDown_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306988 static ??__Fseq_PipePry_In_inst@seq_PipePry_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x833069e0 static ??__Fseq_PipePry_Idle_inst@seq_PipePry_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306a38 static ??__Fseq_PipePry_Tug_inst@seq_PipePry_Tug_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306a90 static ??__Fseq_PipePry_Struggle_inst@seq_PipePry_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306ae8 static ??__Fseq_PipePry_Pry_inst@seq_PipePry_Pry_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306b40 static ??__Fseq_PipePry_Out_inst@seq_PipePry_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306b98 static ??__Fseq_FleshWall_In_inst@seq_FleshWall_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306bf0 static ??__Fseq_FleshWall_Idle_inst@seq_FleshWall_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306c48 static ??__Fseq_FleshWall_Tug_inst@seq_FleshWall_Tug_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306ca0 static ??__Fseq_FleshWall_Struggle_inst@seq_FleshWall_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306cf8 static ??__Fseq_FleshWall_Cut_inst@seq_FleshWall_Cut_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306d50 static ??__Fseq_FleshWall_Out_inst@seq_FleshWall_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306da8 static ??__Fseq_AxeWallSmash1_inst@seq_AxeWallSmash1_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306e00 static ??__Fseq_AxeWallSmashIdle1_inst@seq_AxeWallSmashIdle1_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306e58 static ??__Fseq_AxeWallSmash2_inst@seq_AxeWallSmash2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306eb0 static ??__Fseq_AxeWallSmashIdle2_inst@seq_AxeWallSmashIdle2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306f08 static ??__Fseq_AxeWallSmash3_inst@seq_AxeWallSmash3_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306f60 static ??__Fseq_AxeWallSmashOut_inst@seq_AxeWallSmashOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x83306fb8 static ??__Fseq_HoleStruggle_In_inst@seq_HoleStruggle_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307010 static ??__Fseq_HoleStruggle_Struggle_inst@seq_HoleStruggle_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307068 static ??__Fseq_HoleStruggle_Success_inst@seq_HoleStruggle_Success_namespace@@YAXXZ
// FUNCTION: SHH360 0x833070c0 static ??__Fseq_HoleStruggle_Fail_inst@seq_HoleStruggle_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307118 static ??__Fseq_Sentinel_Struggle_In_inst@seq_Sentinel_Struggle_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307170 static ??__Fseq_Sentinel_Struggle_inst@seq_Sentinel_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833071c8 static ??__Fseq_Sentinel_Struggle_Success_inst@seq_Sentinel_Struggle_Success_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307220 static ??__Fseq_Sentinel_Struggle_Fail_inst@seq_Sentinel_Struggle_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307278 static ??__Fseq_Sentinel_Solved_inst@seq_Sentinel_Solved_namespace@@YAXXZ
// FUNCTION: SHH360 0x833072d0 static ??__Fseq_KeyGrab_In_inst@seq_KeyGrab_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307328 static ??__Fseq_KeyGrab_Struggle_inst@seq_KeyGrab_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307380 static ??__Fseq_KeyGrab_Finish_inst@seq_KeyGrab_Finish_namespace@@YAXXZ
// FUNCTION: SHH360 0x833073d8 static ??__Fseq_Push_Object_inst@seq_Push_Object_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307430 static ??__Fseq_MetalCage_FreakOut_inst@seq_MetalCage_FreakOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307488 static ??__Fseq_Door_LoadingLeft_inst@seq_Door_LoadingLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x833074e0 static ??__Fseq_Door_LoadingRight_inst@seq_Door_LoadingRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307538 static ??__Fseq_Door_OpenLeft_inst@seq_Door_OpenLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307590 static ??__Fseq_Door_OpenRight_inst@seq_Door_OpenRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x833075e8 static ??__Fseq_Door_FailLeft_inst@seq_Door_FailLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307640 static ??__Fseq_Door_FailRight_inst@seq_Door_FailRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307698 static ??__Fseq_Door_LoadingLeft_Push_inst@seq_Door_LoadingLeft_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x833076f0 static ??__Fseq_Door_LoadingRight_Push_inst@seq_Door_LoadingRight_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307748 static ??__Fseq_Door_OpenLeft_Push_inst@seq_Door_OpenLeft_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x833077a0 static ??__Fseq_Door_OpenRight_Push_inst@seq_Door_OpenRight_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x833077f8 static ??__Fseq_Door_FailLeft_Push_inst@seq_Door_FailLeft_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307850 static ??__Fseq_Door_FailRight_Push_inst@seq_Door_FailRight_Push_namespace@@YAXXZ
// FUNCTION: SHH360 0x833078a8 static ??__Fseq_Door_ShoveOpenLeft_inst@seq_Door_ShoveOpenLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307900 static ??__Fseq_Door_ShoveOpenRight_inst@seq_Door_ShoveOpenRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307958 static ??__Fseq_Door_ShoveFailLeft_inst@seq_Door_ShoveFailLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x833079b0 static ??__Fseq_Door_ShoveFailRight_inst@seq_Door_ShoveFailRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307a08 static ??__Fseq_Door_Open_Dagger_inst@seq_Door_Open_Dagger_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307a60 static ??__Fseq_Ceremonial_Dagger_M13_inst@seq_Ceremonial_Dagger_M13_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307ab8 static ??__Fseq_Door_UnlockLeft_inst@seq_Door_UnlockLeft_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307b10 static ??__Fseq_Door_UnlockRight_inst@seq_Door_UnlockRight_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307b68 static ??__Fseq_Door_CheckRight_Safe_inst@seq_Door_CheckRight_Safe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307bc0 static ??__Fseq_Door_CheckRight_Unsafe_inst@seq_Door_CheckRight_Unsafe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307c18 static ??__Fseq_Door_HoldRight_In_inst@seq_Door_HoldRight_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307c70 static ??__Fseq_Door_HoldRight_Loop1_inst@seq_Door_HoldRight_Loop1_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307cc8 static ??__Fseq_Door_HoldRight_Loop2_inst@seq_Door_HoldRight_Loop2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307d20 static ??__Fseq_Door_HoldRight_Out_inst@seq_Door_HoldRight_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307d78 static ??__Fseq_BossDoor_Open_inst@seq_BossDoor_Open_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307dd0 static ??__Fseq_Vault_ThreeFeet_inst@seq_Vault_ThreeFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307e28 static ??__Fseq_Vault_ThreeFeet_Window_inst@seq_Vault_ThreeFeet_Window_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307e80 static ??__Fseq_GapJump_SixFeet_inst@seq_GapJump_SixFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307ed8 static ??__Fseq_GapJump_TwelveFeet_inst@seq_GapJump_TwelveFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307f30 static ??__Fseq_GapJump_TwelveFeet_Hang_inst@seq_GapJump_TwelveFeet_Hang_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307f88 static ??__Fseq_GapJump_TwelveFeet_Climb_inst@seq_GapJump_TwelveFeet_Climb_namespace@@YAXXZ
// FUNCTION: SHH360 0x83307fe0 static ??__Fseq_GapJump_TwelveFeet_Fast_inst@seq_GapJump_TwelveFeet_Fast_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308038 static ??__Fseq_Crouch_FourFeet_inst@seq_Crouch_FourFeet_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308090 static ??__Fseq_Ledge_4ftUp_inst@seq_Ledge_4ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x833080e8 static ??__Fseq_Ledge_4ftDown_inst@seq_Ledge_4ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308140 static ??__Fseq_Ledge_8ftUp_inst@seq_Ledge_8ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308198 static ??__Fseq_Ledge_8ftDown_inst@seq_Ledge_8ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x833081f0 static ??__Fseq_Ledge_12ftDown_inst@seq_Ledge_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308248 static ??__Fseq_Ledge_12ftDown_v2_inst@seq_Ledge_12ftDown_v2_namespace@@YAXXZ
// FUNCTION: SHH360 0x833082a0 static ??__Fseq_Ladder_12ftUp_inst@seq_Ladder_12ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x833082f8 static ??__Fseq_Ladder_12ftDown_inst@seq_Ladder_12ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308350 static ??__Fseq_Ladder_20ftUp_inst@seq_Ladder_20ftUp_namespace@@YAXXZ
// FUNCTION: SHH360 0x833083a8 static ??__Fseq_Ladder_20ftDown_inst@seq_Ladder_20ftDown_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308400 static ??__Fseq_SqueezeThrough_Short_inst@seq_SqueezeThrough_Short_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308458 static ??__Fseq_Alex_Button_Press_inst@seq_Alex_Button_Press_namespace@@YAXXZ
// FUNCTION: SHH360 0x833084b0 static ??__Fseq_GlassBreak_Knife_inst@seq_GlassBreak_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308508 static ??__Fseq_GlassBreak_Pipe_inst@seq_GlassBreak_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83308560 static ??__Fseq_GlassBreak_Shotgun_inst@seq_GlassBreak_Shotgun_namespace@@YAXXZ
