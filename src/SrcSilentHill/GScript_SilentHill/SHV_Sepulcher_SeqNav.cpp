// SHV_Sepulcher_SeqNav.cpp
#include "SHV_SepulcherCharacter.h"










short sq_idx_Sepul_Susp_Idle;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Idle, char_script_Sepulcher, "Sepul_Susp_Idle", sq_idx_Sepul_Susp_Idle) // FUNCTION: SHH 0x10a75700 // FUNCTION: SHH360 0x82da0ed0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Idle) // FUNCTION: SHH 0x10a75750 // FUNCTION: SHH360 0x82da0070
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "sp_susp_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Idle) // FUNCTION: SHH 0x10a75780 // FUNCTION: SHH360 0x82da0098
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Idle, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a75820 // FUNCTION: SHH360 0x82d9fbd0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Idle, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::Enter), int iRandomSound = c.giRandom(0, 9); switch (iRandomSound) { case 5: c.SoundPlay(c.sfxSepulVocal01, 1.0f); break; case 6: c.SoundPlay(c.sfxSepulVocal06, 1.0f); break; case 7: c.SoundPlay(c.sfxSepulVocal16, 1.0f); break; case 8: c.SoundPlay(c.sfxSepulVocal18, 1.0f); break; case 9: c.SoundPlay(c.sfxSepulVocal20, 1.0f); break; }) // FUNCTION: SHH 0x10a75840 // FUNCTION: SHH360 0x82d9fbd8










	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Idle, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a75920 // FUNCTION: SHH360 0x82d9fc80
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Idle, char_script_Sepulcher) // FUNCTION: SHH 0x10a75940 // FUNCTION: SHH360 0x82d9fc88

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Idle) // FUNCTION: SHH360 0x82da0978



short sq_idx_Sepul_Susp_RotateL;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RotateL, char_script_Sepulcher, "Sepul_Susp_RotateL", sq_idx_Sepul_Susp_RotateL) // FUNCTION: SHH 0x10a75970 // FUNCTION: SHH360 0x82da09c8
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RotateL) // FUNCTION: SHH 0x10a759c0 // FUNCTION: SHH360 0x82da0158
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_rotate_l";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RotateL) // FUNCTION: SHH 0x10a759f0 // FUNCTION: SHH360 0x82da0178
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a75b30 // FUNCTION: SHH360 0x82d9fc90
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a75b50 // FUNCTION: SHH360 0x82d9fc98


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10a75b80 // FUNCTION: SHH360 0x82d9fca8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(23, 23, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a75ba0 // FUNCTION: SHH360 0x82d9fcb0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x10a75c80 // FUNCTION: SHH360 0x82d9fd50
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RotateL, char_script_Sepulcher) // FUNCTION: SHH 0x10a75ca0 // FUNCTION: SHH360 0x82d9fd58

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RotateL) // FUNCTION: SHH360 0x82da0a30



short sq_idx_Sepul_Susp_RotateR;
SCRIPT_SEQUENCE(seq_Sepul_Susp_RotateR, char_script_Sepulcher, "Sepul_Susp_RotateR", sq_idx_Sepul_Susp_RotateR) // FUNCTION: SHH 0x10a75cd0 // FUNCTION: SHH360 0x82da0a80
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_RotateR) // FUNCTION: SHH 0x10a75d20 // FUNCTION: SHH360 0x82da02b8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_rotate_r";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_RotateR) // FUNCTION: SHH 0x10a75d50 // FUNCTION: SHH360 0x82da02d8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a75e90 // FUNCTION: SHH360 0x82d9fd60
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a75eb0 // FUNCTION: SHH360 0x82d9fd68


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(0, 22, -1), ) // FUNCTION: SHH 0x10a75ee0 // FUNCTION: SHH360 0x82d9fd78
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(23, 23, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_01")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("hook_D_1"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a75f00 // FUNCTION: SHH360 0x82d9fd80

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(24, -1, -1), ) // FUNCTION: SHH 0x10a75fe0 // FUNCTION: SHH360 0x82d9fe20
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_RotateR, char_script_Sepulcher) // FUNCTION: SHH 0x10a76000 // FUNCTION: SHH360 0x82d9fe28

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_RotateR) // FUNCTION: SHH360 0x82da0ae8



short sq_idx_Sepul_Susp_Taunt1;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, "Sepul_Susp_Taunt1", sq_idx_Sepul_Susp_Taunt1) // FUNCTION: SHH 0x10a76030 // FUNCTION: SHH360 0x82da0b38
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Taunt1) // FUNCTION: SHH 0x10a76080 // FUNCTION: SHH360 0x82da0418
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_taunt_V01";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Taunt1) // FUNCTION: SHH 0x10a760b0 // FUNCTION: SHH360 0x82da0440
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a76150 // FUNCTION: SHH360 0x82d9fe30
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a76170 // FUNCTION: SHH360 0x82d9fe38


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt1, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a761a0 // FUNCTION: SHH360 0x82d9fe48
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Taunt1, char_script_Sepulcher) // FUNCTION: SHH 0x10a761c0 // FUNCTION: SHH360 0x82d9fe50

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Taunt1) // FUNCTION: SHH360 0x82da0ba0



short sq_idx_Sepul_Susp_Taunt2;
SCRIPT_SEQUENCE(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, "Sepul_Susp_Taunt2", sq_idx_Sepul_Susp_Taunt2) // FUNCTION: SHH 0x10a761f0 // FUNCTION: SHH360 0x82da0bf0
SCRIPT_SEQUENCE_INIT(seq_Sepul_Susp_Taunt2) // FUNCTION: SHH 0x10a76240 // FUNCTION: SHH360 0x82da0500
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_susp_taunt_V02";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Susp_Taunt2) // FUNCTION: SHH 0x10a76270 // FUNCTION: SHH360 0x82da0528
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a76310 // FUNCTION: SHH360 0x82d9fe58
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1); c.tAttackTimer = 0;) // FUNCTION: SHH 0x10a76330 // FUNCTION: SHH360 0x82d9fe60



	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Susp_Taunt2, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a76370 // FUNCTION: SHH360 0x82d9fea8
SCRIPT_SEQUENCE_TICK(seq_Sepul_Susp_Taunt2, char_script_Sepulcher) // FUNCTION: SHH 0x10a76390 // FUNCTION: SHH360 0x82d9feb0

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Susp_Taunt2) // FUNCTION: SHH360 0x82da0c58










short sq_idx_Sepul_Upr_Idle;
SCRIPT_SEQUENCE(seq_Sepul_Upr_Idle, char_script_Sepulcher, "Sepul_Upr_Idle", sq_idx_Sepul_Upr_Idle) // FUNCTION: SHH 0x10a763c0 // FUNCTION: SHH360 0x82da0ca8
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_Idle) // FUNCTION: SHH 0x10a76410 // FUNCTION: SHH360 0x82da05e8
	m_defaultCategory.Set(_sqcat_idle);
	m_defaultCategory.Set(_sqcat_looped);
	m_animName = "sp_upr_idle";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_Idle) // FUNCTION: SHH 0x10a76440 // FUNCTION: SHH360 0x82da0610
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Idle, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a764c0 // FUNCTION: SHH360 0x82d9feb8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_Idle, char_script_Sepulcher, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a764e0 // FUNCTION: SHH360 0x82d9fec0
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_Idle, char_script_Sepulcher) // FUNCTION: SHH 0x10a76500 // FUNCTION: SHH360 0x82d9fec8

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_Idle) // FUNCTION: SHH360 0x82da0d10



short sq_idx_Sepul_Upr_RotateL;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RotateL, char_script_Sepulcher, "Sepul_Upr_RotateL", sq_idx_Sepul_Upr_RotateL) // FUNCTION: SHH 0x10a76530 // FUNCTION: SHH360 0x82da0d60
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RotateL) // FUNCTION: SHH 0x10a76580 // FUNCTION: SHH360 0x82da06b8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_upr_rotate_l";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RotateL) // FUNCTION: SHH 0x10a765b0 // FUNCTION: SHH360 0x82da06d8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a766f0 // FUNCTION: SHH360 0x82d9fed0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a76710 // FUNCTION: SHH360 0x82d9fed8


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a76740 // FUNCTION: SHH360 0x82d9fee8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(24, 24, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_02")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("bind_mainVictim_head"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a76760 // FUNCTION: SHH360 0x82d9fef0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateL, char_script_Sepulcher, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a76840 // FUNCTION: SHH360 0x82d9ff90
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RotateL, char_script_Sepulcher) // FUNCTION: SHH 0x10a76860 // FUNCTION: SHH360 0x82d9ff98

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RotateL) // FUNCTION: SHH360 0x82da0dc8



short sq_idx_Sepul_Upr_RotateR;
SCRIPT_SEQUENCE(seq_Sepul_Upr_RotateR, char_script_Sepulcher, "Sepul_Upr_RotateR", sq_idx_Sepul_Upr_RotateR) // FUNCTION: SHH 0x10a76890 // FUNCTION: SHH360 0x82da0e18
SCRIPT_SEQUENCE_INIT(seq_Sepul_Upr_RotateR) // FUNCTION: SHH 0x10a768e0 // FUNCTION: SHH360 0x82da0818
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "sp_upr_rotate_r";

SCRIPT_SEQUENCE_EVENTS(seq_Sepul_Upr_RotateR) // FUNCTION: SHH 0x10a76910 // FUNCTION: SHH360 0x82da0838
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TDummyCondition condition, ) // FUNCTION: SHH 0x10a76a50 // FUNCTION: SHH360 0x82d9ffa0
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a76a70 // FUNCTION: SHH360 0x82d9ffa8


	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(0, 23, -1), ) // FUNCTION: SHH 0x10a76aa0 // FUNCTION: SHH360 0x82d9ffb8
	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(24, 24, 0), c.FX_SpawnTransient(c.fxSepulDustFall, TIDStringLiteral("IDS_FX_SEPUL_DUST_02")); c.FX_AttachBone(c.fxSepulDustFall, TIDStringLiteral("bind_mainVictim_head"), false, 0); c.FX_SendEvent(c.fxSepulDustFall, PEM_TRIGGER);) // FUNCTION: SHH 0x10a76ac0 // FUNCTION: SHH360 0x82d9ffc0

	SCRIPT_SEQUENCE_EVENT(seq_Sepul_Upr_RotateR, char_script_Sepulcher, TFrameRangeCondition condition(25, -1, -1), ) // FUNCTION: SHH 0x10a76ba0 // FUNCTION: SHH360 0x82da0060
SCRIPT_SEQUENCE_TICK(seq_Sepul_Upr_RotateR, char_script_Sepulcher) // FUNCTION: SHH 0x10a76bc0 // FUNCTION: SHH360 0x82da0068

SCRIPT_SEQUENCE_INSTANCE(seq_Sepul_Upr_RotateR) // FUNCTION: SHH360 0x82da0e80

// FUNCTION: SHH360 0x831c92d0 static ??__Eseq_Sepul_Susp_Idle_inst@seq_Sepul_Susp_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9348 static ??__Eseq_Sepul_Susp_RotateL_inst@seq_Sepul_Susp_RotateL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c93c0 static ??__Eseq_Sepul_Susp_RotateR_inst@seq_Sepul_Susp_RotateR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9438 static ??__Eseq_Sepul_Susp_Taunt1_inst@seq_Sepul_Susp_Taunt1_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c94b0 static ??__Eseq_Sepul_Susp_Taunt2_inst@seq_Sepul_Susp_Taunt2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9528 static ??__Eseq_Sepul_Upr_Idle_inst@seq_Sepul_Upr_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c95a0 static ??__Eseq_Sepul_Upr_RotateL_inst@seq_Sepul_Upr_RotateL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831c9618 static ??__Eseq_Sepul_Upr_RotateR_inst@seq_Sepul_Upr_RotateR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832fffe8 static ??__Fseq_Sepul_Susp_Idle_inst@seq_Sepul_Susp_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300040 static ??__Fseq_Sepul_Susp_RotateL_inst@seq_Sepul_Susp_RotateL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300098 static ??__Fseq_Sepul_Susp_RotateR_inst@seq_Sepul_Susp_RotateR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833000f0 static ??__Fseq_Sepul_Susp_Taunt1_inst@seq_Sepul_Susp_Taunt1_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300148 static ??__Fseq_Sepul_Susp_Taunt2_inst@seq_Sepul_Susp_Taunt2_namespace@@YAXXZ
// FUNCTION: SHH360 0x833001a0 static ??__Fseq_Sepul_Upr_Idle_inst@seq_Sepul_Upr_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x833001f8 static ??__Fseq_Sepul_Upr_RotateL_inst@seq_Sepul_Upr_RotateL_namespace@@YAXXZ
// FUNCTION: SHH360 0x83300250 static ??__Fseq_Sepul_Upr_RotateR_inst@seq_Sepul_Upr_RotateR_namespace@@YAXXZ
