// SHV_Judge_SeqDialogue.cpp
#include "SHV_JudgeCharacter.h"
#include "AutoGenCharSeq.h"





short sq_idx_JDG_Back_Idle;
SCRIPT_SEQUENCE(seq_JDG_Back_Idle, char_script_Judge, "JDG_Back_Idle", sq_idx_JDG_Back_Idle) // FUNCTION: SHH 0x10928a30 // FUNCTION: SHH360 0x82cb55c8

SCRIPT_SEQUENCE_INIT(seq_JDG_Back_Idle) // FUNCTION: SHH 0x10928a80 // FUNCTION: SHH360 0x82cb5630
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_BLn_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Back_Idle) // FUNCTION: SHH 0x10928b10 // FUNCTION: SHH360 0x82cb0d68
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Idle, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10928bb0 // FUNCTION: SHH360 0x82cb00a0
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Idle, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10928bd0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Idle, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10928c10 // FUNCTION: SHH360 0x82cb00a8
SCRIPT_SEQUENCE_TICK(seq_JDG_Back_Idle, char_script_Judge) // FUNCTION: SHH 0x10928c30 // FUNCTION: SHH360 0x82cb00b0
SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Back_Idle) // FUNCTION: SHH360 0x82cb2c80



short sq_idx_JDG_Front_LookUp_Idle;
SCRIPT_SEQUENCE(seq_JDG_Front_LookUp_Idle, char_script_Judge, "JDG_Front_LookUp_Idle", sq_idx_JDG_Front_LookUp_Idle) // FUNCTION: SHH 0x10928c60 // FUNCTION: SHH360 0x82cb2cd0

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_LookUp_Idle) // FUNCTION: SHH 0x10928cb0 // FUNCTION: SHH360 0x82cb56a0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_LookUp_Idle";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_LookUp_Idle) // FUNCTION: SHH 0x10928d40 // FUNCTION: SHH360 0x82cb0e10
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Idle, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10928de0 // FUNCTION: SHH360 0x82cb00b8
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Idle, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10928e00
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Idle, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10928e40 // FUNCTION: SHH360 0x82cb00c0
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_LookUp_Idle, char_script_Judge) // FUNCTION: SHH 0x10928e60 // FUNCTION: SHH360 0x82cb00c8
SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_LookUp_Idle) // FUNCTION: SHH360 0x82cb2d38



short sq_idx_JDG_Back_Trans_Front;
SCRIPT_SEQUENCE(seq_JDG_Back_Trans_Front, char_script_Judge, "JDG_Back_Trans_Front", sq_idx_JDG_Back_Trans_Front) // FUNCTION: SHH 0x10928e90 // FUNCTION: SHH360 0x82cb2d88

SCRIPT_SEQUENCE_INIT(seq_JDG_Back_Trans_Front) // FUNCTION: SHH 0x10928ee0 // FUNCTION: SHH360 0x82cb5710
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_BLnToFLn_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Back_Trans_Front) // FUNCTION: SHH 0x10928f60 // FUNCTION: SHH360 0x82cb0eb8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x109290c0 // FUNCTION: SHH360 0x82cb00d0
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x109290e0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_LeftPage, 0, 10, false);) // FUNCTION: SHH 0x10929120 // FUNCTION: SHH360 0x82cb00d8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10929150 // FUNCTION: SHH360 0x82cb00f8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_blntofln_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10929170 // FUNCTION: SHH360 0x82cb0100
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Back_Trans_Front, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x109291b0 // FUNCTION: SHH360 0x82cb0160

SCRIPT_SEQUENCE_TICK(seq_JDG_Back_Trans_Front, char_script_Judge) // FUNCTION: SHH 0x109291d0 // FUNCTION: SHH360 0x82cb0168

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Back_Trans_Front) // FUNCTION: SHH360 0x82cb2df0



short sq_idx_JDG_Front_LookUp_Trans_Back;
SCRIPT_SEQUENCE(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, "JDG_Front_LookUp_Trans_Back", sq_idx_JDG_Front_LookUp_Trans_Back) // FUNCTION: SHH 0x10929200 // FUNCTION: SHH360 0x82cb2e40

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_LookUp_Trans_Back) // FUNCTION: SHH 0x10929250 // FUNCTION: SHH360 0x82cb5778
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_LookupToBLn_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_LookUp_Trans_Back) // FUNCTION: SHH 0x109292d0 // FUNCTION: SHH360 0x82cb0ff0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929430 // FUNCTION: SHH360 0x82cb0170
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929450
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) // FUNCTION: SHH 0x10929490 // FUNCTION: SHH360 0x82cb0178
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x109294c0 // FUNCTION: SHH360 0x82cb0198
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_fln_lookuptobln_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x109294e0 // FUNCTION: SHH360 0x82cb01a0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10929520 // FUNCTION: SHH360 0x82cb0200

SCRIPT_SEQUENCE_TICK(seq_JDG_Front_LookUp_Trans_Back, char_script_Judge) // FUNCTION: SHH 0x10929540 // FUNCTION: SHH360 0x82cb0208

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_LookUp_Trans_Back) // FUNCTION: SHH360 0x82cb2ea8



short sq_idx_JDG_Front_LookUpToRead_Trans;
SCRIPT_SEQUENCE(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, "JDG_Front_LookUpToRead_Trans", sq_idx_JDG_Front_LookUpToRead_Trans) // FUNCTION: SHH 0x10929570 // FUNCTION: SHH360 0x82cb2ef8

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_LookUpToRead_Trans) // FUNCTION: SHH 0x109295c0 // FUNCTION: SHH360 0x82cb57e0
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_LookUpToRead_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_LookUpToRead_Trans) // FUNCTION: SHH 0x10929640 // FUNCTION: SHH360 0x82cb1128
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929700 // FUNCTION: SHH360 0x82cb0210
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929720
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_LeftPage, 0, 10, false);) // FUNCTION: SHH 0x10929760 // FUNCTION: SHH360 0x82cb0218
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10929790 // FUNCTION: SHH360 0x82cb0238
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_LookUpToRead_Trans, char_script_Judge) // FUNCTION: SHH 0x109297b0 // FUNCTION: SHH360 0x82cb0240
SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_LookUpToRead_Trans) // FUNCTION: SHH360 0x82cb2f60



short sq_idx_JDG_Front_Read_LeftPage;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_LeftPage, char_script_Judge, "JDG_Front_Read_LeftPage", sq_idx_JDG_Front_Read_LeftPage) // FUNCTION: SHH 0x109297e0 // FUNCTION: SHH360 0x82cb2fb0

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_LeftPage) // FUNCTION: SHH 0x10929830 // FUNCTION: SHH360 0x82cb5848
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_LPage";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_LeftPage) // FUNCTION: SHH 0x109298c0 // FUNCTION: SHH360 0x82cb11e8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LeftPage, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929960 // FUNCTION: SHH360 0x82cb0248
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LeftPage, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929980
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LeftPage, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109299c0 // FUNCTION: SHH360 0x82cb0250
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_LeftPage, char_script_Judge) // FUNCTION: SHH 0x109299e0 // FUNCTION: SHH360 0x82cb0258
SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_LeftPage) // FUNCTION: SHH360 0x82cb3018

short sq_idx_JDG_Front_Read_LtoR_Page;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, "JDG_Front_Read_LtoR_Page", sq_idx_JDG_Front_Read_LtoR_Page) // FUNCTION: SHH 0x10929a10 // FUNCTION: SHH360 0x82cb3068

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_LtoR_Page) // FUNCTION: SHH 0x10929a60 // FUNCTION: SHH360 0x82cb58b8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_LToRPage";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_LtoR_Page) // FUNCTION: SHH 0x10929ae0 // FUNCTION: SHH360 0x82cb1290
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929ba0 // FUNCTION: SHH360 0x82cb0260
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929bc0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_Right_Page, 0, 10, false);) // FUNCTION: SHH 0x10929c00 // FUNCTION: SHH360 0x82cb0268
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_LtoR_Page, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10929c30 // FUNCTION: SHH360 0x82cb0288
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_LtoR_Page, char_script_Judge) // FUNCTION: SHH 0x10929c50 // FUNCTION: SHH360 0x82cb0290
SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_LtoR_Page) // FUNCTION: SHH360 0x82cb30d0



short sq_idx_JDG_Front_Read_PageTurn;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_PageTurn, char_script_Judge, "JDG_Front_Read_PageTurn", sq_idx_JDG_Front_Read_PageTurn) // FUNCTION: SHH 0x10929c80 // FUNCTION: SHH360 0x82cb3120

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_PageTurn) // FUNCTION: SHH 0x10929cd0 // FUNCTION: SHH360 0x82cb5920
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_PageTurn";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_PageTurn) // FUNCTION: SHH 0x10929d50 // FUNCTION: SHH360 0x82cb1350
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x10929eb0 // FUNCTION: SHH360 0x82cb0298
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10929ed0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_Read_LeftPage, 0, 10, false);) // FUNCTION: SHH 0x10929f10 // FUNCTION: SHH360 0x82cb02a0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x10929f40 // FUNCTION: SHH360 0x82cb02c0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_fln_read_pageturn", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x10929f60 // FUNCTION: SHH360 0x82cb02c8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_PageTurn, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x10929fa0 // FUNCTION: SHH360 0x82cb0328

SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_PageTurn, char_script_Judge) // FUNCTION: SHH 0x10929fc0 // FUNCTION: SHH360 0x82cb0330

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_PageTurn) // FUNCTION: SHH360 0x82cb3188



short sq_idx_JDG_Front_Read_Right_Page;
SCRIPT_SEQUENCE(seq_JDG_Front_Read_Right_Page, char_script_Judge, "JDG_Front_Read_Right_Page", sq_idx_JDG_Front_Read_Right_Page) // FUNCTION: SHH 0x10929ff0 // FUNCTION: SHH360 0x82cb31d8

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Read_Right_Page) // FUNCTION: SHH 0x1092a040 // FUNCTION: SHH360 0x82cb5988
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_looped);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_Read_RPage";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Read_Right_Page) // FUNCTION: SHH 0x1092a0d0 // FUNCTION: SHH360 0x82cb1488
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_Right_Page, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092a170 // FUNCTION: SHH360 0x82cb0338
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_Right_Page, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1092a190
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Read_Right_Page, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1092a1d0 // FUNCTION: SHH360 0x82cb0340
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Read_Right_Page, char_script_Judge) // FUNCTION: SHH 0x1092a1f0 // FUNCTION: SHH360 0x82cb0348
SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Read_Right_Page) // FUNCTION: SHH360 0x82cb3240


short sq_idx_JDG_Front_ReadLookUp_Trans;
SCRIPT_SEQUENCE(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, "JDG_Front_ReadLookUp_Trans", sq_idx_JDG_Front_ReadLookUp_Trans) // FUNCTION: SHH 0x1092a220 // FUNCTION: SHH360 0x82cb3290

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_ReadLookUp_Trans) // FUNCTION: SHH 0x1092a270 // FUNCTION: SHH360 0x82cb59f8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLn_ReadToLookUp_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_ReadLookUp_Trans) // FUNCTION: SHH 0x1092a2f0 // FUNCTION: SHH360 0x82cb1530
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092a3b0 // FUNCTION: SHH360 0x82cb0350
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1092a3d0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) // FUNCTION: SHH 0x1092a410 // FUNCTION: SHH360 0x82cb0358
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x1092a440 // FUNCTION: SHH360 0x82cb0378
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_ReadLookUp_Trans, char_script_Judge) // FUNCTION: SHH 0x1092a460 // FUNCTION: SHH360 0x82cb0380
SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_ReadLookUp_Trans) // FUNCTION: SHH360 0x82cb32f8



short sq_idx_JDG_Front_Trans_Back;
SCRIPT_SEQUENCE(seq_JDG_Front_Trans_Back, char_script_Judge, "JDG_Front_Trans_Back", sq_idx_JDG_Front_Trans_Back) // FUNCTION: SHH 0x1092a490 // FUNCTION: SHH360 0x82cb3348

SCRIPT_SEQUENCE_INIT(seq_JDG_Front_Trans_Back) // FUNCTION: SHH 0x1092a4e0 // FUNCTION: SHH360 0x82cb5a60
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_FLnToBLn_Trans";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_Front_Trans_Back) // FUNCTION: SHH 0x1092a560 // FUNCTION: SHH360 0x82cb15f0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092a6c0 // FUNCTION: SHH360 0x82cb0388
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x1092a6e0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) // FUNCTION: SHH 0x1092a720 // FUNCTION: SHH360 0x82cb0390
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x1092a750 // FUNCTION: SHH360 0x82cb03b0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TFrameRangeCondition condition(1, 1, 0), c.IMS_MeshAnimation("cdb_fln_lookuptobln_trans", false, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x1092a770 // FUNCTION: SHH360 0x82cb03b8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_Front_Trans_Back, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x1092a7b0 // FUNCTION: SHH360 0x82cb0418
SCRIPT_SEQUENCE_TICK(seq_JDG_Front_Trans_Back, char_script_Judge) // FUNCTION: SHH 0x1092a7d0 // FUNCTION: SHH360 0x82cb0420

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_Front_Trans_Back) // FUNCTION: SHH360 0x82cb33b0

























short sq_idx_JDG_F_HeadBobble;
SCRIPT_SEQUENCE(seq_JDG_F_HeadBobble, char_script_Judge, "JDG_F_HeadBobble", sq_idx_JDG_F_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdBble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadBobble) short sq_idx_JDG_F_HeadBobbleVar; // FUNCTION: SHH 0x1092a800 // FUNCTION: SHH 0x1092a850 // FUNCTION: SHH 0x1092a8e0 // FUNCTION: SHH 0x1092a940 // FUNCTION: SHH 0x1092a960 // FUNCTION: SHH 0x1092a990 // FUNCTION: SHH360 0x82cb3400 // FUNCTION: SHH360 0x82cb5ac8 // FUNCTION: SHH360 0x82cb1728 // FUNCTION: SHH360 0x82cb0428 // FUNCTION: SHH360 0x82cb0430 // FUNCTION: SHH360 0x82cb0450 // FUNCTION: SHH360 0x82cb3468
SCRIPT_SEQUENCE(seq_JDG_F_HeadBobbleVar, char_script_Judge, "JDG_F_HeadBobbleVar", sq_idx_JDG_F_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobbleVar, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadBobbleVar, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadBobbleVar, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadBobbleVar) short sq_idx_JDG_F_HeadNod; // FUNCTION: SHH 0x1092a9c0 // FUNCTION: SHH 0x1092aa10 // FUNCTION: SHH 0x1092aaa0 // FUNCTION: SHH 0x1092ab00 // FUNCTION: SHH 0x1092ab20 // FUNCTION: SHH 0x1092ab50 // FUNCTION: SHH360 0x82cb34b8 // FUNCTION: SHH360 0x82cb5b38 // FUNCTION: SHH360 0x82cb1798 // FUNCTION: SHH360 0x82cb0458 // FUNCTION: SHH360 0x82cb0460 // FUNCTION: SHH360 0x82cb0480 // FUNCTION: SHH360 0x82cb3520
SCRIPT_SEQUENCE(seq_JDG_F_HeadNod, char_script_Judge, "JDG_F_HeadNod", sq_idx_JDG_F_HeadNod) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNod, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNod, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadNod, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadNod) short sq_idx_JDG_F_HeadShake; // FUNCTION: SHH 0x1092ab80 // FUNCTION: SHH 0x1092abd0 // FUNCTION: SHH 0x1092ac60 // FUNCTION: SHH 0x1092acc0 // FUNCTION: SHH 0x1092ace0 // FUNCTION: SHH 0x1092ad10 // FUNCTION: SHH360 0x82cb3570 // FUNCTION: SHH360 0x82cb5ba8 // FUNCTION: SHH360 0x82cb1808 // FUNCTION: SHH360 0x82cb0488 // FUNCTION: SHH360 0x82cb0490 // FUNCTION: SHH360 0x82cb04b0 // FUNCTION: SHH360 0x82cb35d8
SCRIPT_SEQUENCE(seq_JDG_F_HeadShake, char_script_Judge, "JDG_F_HeadShake", sq_idx_JDG_F_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdShke1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadShake) short sq_idx_JDG_F_HeadShakeVar; // FUNCTION: SHH 0x1092ad40 // FUNCTION: SHH 0x1092ad90 // FUNCTION: SHH 0x1092ae20 // FUNCTION: SHH 0x1092ae80 // FUNCTION: SHH 0x1092aea0 // FUNCTION: SHH 0x1092aed0 // FUNCTION: SHH360 0x82cb3628 // FUNCTION: SHH360 0x82cb5c18 // FUNCTION: SHH360 0x82cb1878 // FUNCTION: SHH360 0x82cb04b8 // FUNCTION: SHH360 0x82cb04c0 // FUNCTION: SHH360 0x82cb04e0 // FUNCTION: SHH360 0x82cb3690
SCRIPT_SEQUENCE(seq_JDG_F_HeadShakeVar, char_script_Judge, "JDG_F_HeadShakeVar", sq_idx_JDG_F_HeadShakeVar) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadShakeVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadShakeVar) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeVar, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeVar, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadShakeVar, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadShakeVar) short sq_idx_JDG_F_HeadShakeBobble; // FUNCTION: SHH 0x1092af00 // FUNCTION: SHH 0x1092af50 // FUNCTION: SHH 0x1092afe0 // FUNCTION: SHH 0x1092b040 // FUNCTION: SHH 0x1092b060 // FUNCTION: SHH 0x1092b090 // FUNCTION: SHH360 0x82cb36e0 // FUNCTION: SHH360 0x82cb5c88 // FUNCTION: SHH360 0x82cb18e8 // FUNCTION: SHH360 0x82cb04e8 // FUNCTION: SHH360 0x82cb04f0 // FUNCTION: SHH360 0x82cb0510 // FUNCTION: SHH360 0x82cb3748
SCRIPT_SEQUENCE(seq_JDG_F_HeadShakeBobble, char_script_Judge, "JDG_F_HeadShakeBobble", sq_idx_JDG_F_HeadShakeBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadShakeBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdShkeBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadShakeBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadShakeBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadShakeBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadShakeBobble) short sq_idx_JDG_F_HeadTiltBobble; // FUNCTION: SHH 0x1092b0c0 // FUNCTION: SHH 0x1092b110 // FUNCTION: SHH 0x1092b1a0 // FUNCTION: SHH 0x1092b200 // FUNCTION: SHH 0x1092b220 // FUNCTION: SHH 0x1092b250 // FUNCTION: SHH360 0x82cb3798 // FUNCTION: SHH360 0x82cb5cf8 // FUNCTION: SHH360 0x82cb1958 // FUNCTION: SHH360 0x82cb0518 // FUNCTION: SHH360 0x82cb0520 // FUNCTION: SHH360 0x82cb0540 // FUNCTION: SHH360 0x82cb3800
SCRIPT_SEQUENCE(seq_JDG_F_HeadTiltBobble, char_script_Judge, "JDG_F_HeadTiltBobble", sq_idx_JDG_F_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdTiltBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadTiltBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadTiltBobble) short sq_idx_JDG_F_HeadTiltHold; // FUNCTION: SHH 0x1092b280 // FUNCTION: SHH 0x1092b2d0 // FUNCTION: SHH 0x1092b360 // FUNCTION: SHH 0x1092b3c0 // FUNCTION: SHH 0x1092b3e0 // FUNCTION: SHH 0x1092b410 // FUNCTION: SHH360 0x82cb3850 // FUNCTION: SHH360 0x82cb5d68 // FUNCTION: SHH360 0x82cb19c8 // FUNCTION: SHH360 0x82cb0548 // FUNCTION: SHH360 0x82cb0550 // FUNCTION: SHH360 0x82cb0570 // FUNCTION: SHH360 0x82cb38b8
SCRIPT_SEQUENCE(seq_JDG_F_HeadTiltHold, char_script_Judge, "JDG_F_HeadTiltHold", sq_idx_JDG_F_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdTiltHld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltHold, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltHold, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadTiltHold, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadTiltHold) short sq_idx_JDG_F_HeadTiltR; // FUNCTION: SHH 0x1092b440 // FUNCTION: SHH 0x1092b490 // FUNCTION: SHH 0x1092b520 // FUNCTION: SHH 0x1092b580 // FUNCTION: SHH 0x1092b5a0 // FUNCTION: SHH 0x1092b5d0 // FUNCTION: SHH360 0x82cb3908 // FUNCTION: SHH360 0x82cb5dd8 // FUNCTION: SHH360 0x82cb1a38 // FUNCTION: SHH360 0x82cb0578 // FUNCTION: SHH360 0x82cb0580 // FUNCTION: SHH360 0x82cb05a0 // FUNCTION: SHH360 0x82cb3970
SCRIPT_SEQUENCE(seq_JDG_F_HeadTiltR, char_script_Judge, "JDG_F_HeadTiltR", sq_idx_JDG_F_HeadTiltR) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadTiltR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_HdTiltR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadTiltR) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadTiltR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadTiltR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadTiltR) short sq_idx_JDG_F_LeanBack; // FUNCTION: SHH 0x1092b600 // FUNCTION: SHH 0x1092b650 // FUNCTION: SHH 0x1092b6e0 // FUNCTION: SHH 0x1092b740 // FUNCTION: SHH 0x1092b760 // FUNCTION: SHH 0x1092b790 // FUNCTION: SHH360 0x82cb39c0 // FUNCTION: SHH360 0x82cb5e48 // FUNCTION: SHH360 0x82cb1aa8 // FUNCTION: SHH360 0x82cb05a8 // FUNCTION: SHH360 0x82cb05b0 // FUNCTION: SHH360 0x82cb05d0 // FUNCTION: SHH360 0x82cb3a28
SCRIPT_SEQUENCE(seq_JDG_F_LeanBack, char_script_Judge, "JDG_F_LeanBack", sq_idx_JDG_F_LeanBack) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LeanBck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LeanBack, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LeanBack, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LeanBack, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LeanBack) short sq_idx_JDG_F_LookL; // FUNCTION: SHH 0x1092b7c0 // FUNCTION: SHH 0x1092b810 // FUNCTION: SHH 0x1092b8a0 // FUNCTION: SHH 0x1092b900 // FUNCTION: SHH 0x1092b920 // FUNCTION: SHH 0x1092b950 // FUNCTION: SHH360 0x82cb3a78 // FUNCTION: SHH360 0x82cb5eb8 // FUNCTION: SHH360 0x82cb1b18 // FUNCTION: SHH360 0x82cb05d8 // FUNCTION: SHH360 0x82cb05e0 // FUNCTION: SHH360 0x82cb0600 // FUNCTION: SHH360 0x82cb3ae0
SCRIPT_SEQUENCE(seq_JDG_F_LookL, char_script_Judge, "JDG_F_LookL", sq_idx_JDG_F_LookL) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkL1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL) short sq_idx_JDG_F_LookL_Var; // FUNCTION: SHH 0x1092b980 // FUNCTION: SHH 0x1092b9d0 // FUNCTION: SHH 0x1092ba60 // FUNCTION: SHH 0x1092bac0 // FUNCTION: SHH 0x1092bae0 // FUNCTION: SHH 0x1092bb10 // FUNCTION: SHH360 0x82cb3b30 // FUNCTION: SHH360 0x82cb5f28 // FUNCTION: SHH360 0x82cb1b88 // FUNCTION: SHH360 0x82cb0608 // FUNCTION: SHH360 0x82cb0610 // FUNCTION: SHH360 0x82cb0630 // FUNCTION: SHH360 0x82cb3b98
SCRIPT_SEQUENCE(seq_JDG_F_LookL_Var, char_script_Judge, "JDG_F_LookL_Var", sq_idx_JDG_F_LookL_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL_Var) short sq_idx_JDG_F_LookL_HeadBobble; // FUNCTION: SHH 0x1092bb40 // FUNCTION: SHH 0x1092bb90 // FUNCTION: SHH 0x1092bc20 // FUNCTION: SHH 0x1092bc80 // FUNCTION: SHH 0x1092bca0 // FUNCTION: SHH 0x1092bcd0 // FUNCTION: SHH360 0x82cb3be8 // FUNCTION: SHH360 0x82cb5f98 // FUNCTION: SHH360 0x82cb1bf8 // FUNCTION: SHH360 0x82cb0638 // FUNCTION: SHH360 0x82cb0640 // FUNCTION: SHH360 0x82cb0660 // FUNCTION: SHH360 0x82cb3c50
SCRIPT_SEQUENCE(seq_JDG_F_LookL_HeadBobble, char_script_Judge, "JDG_F_LookL_HeadBobble", sq_idx_JDG_F_LookL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkLHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL_HeadBobble) short sq_idx_JDG_F_LookL_HeadShake; // FUNCTION: SHH 0x1092bd00 // FUNCTION: SHH 0x1092bd50 // FUNCTION: SHH 0x1092bde0 // FUNCTION: SHH 0x1092be40 // FUNCTION: SHH 0x1092be60 // FUNCTION: SHH 0x1092be90 // FUNCTION: SHH360 0x82cb3ca0 // FUNCTION: SHH360 0x82cb6008 // FUNCTION: SHH360 0x82cb1c68 // FUNCTION: SHH360 0x82cb0668 // FUNCTION: SHH360 0x82cb0670 // FUNCTION: SHH360 0x82cb0690 // FUNCTION: SHH360 0x82cb3d08
SCRIPT_SEQUENCE(seq_JDG_F_LookL_HeadShake, char_script_Judge, "JDG_F_LookL_HeadShake", sq_idx_JDG_F_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkLHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookL_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookL_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookL_HeadShake) short sq_idx_JDG_F_LookR; // FUNCTION: SHH 0x1092bec0 // FUNCTION: SHH 0x1092bf10 // FUNCTION: SHH 0x1092bfa0 // FUNCTION: SHH 0x1092c000 // FUNCTION: SHH 0x1092c020 // FUNCTION: SHH 0x1092c050 // FUNCTION: SHH360 0x82cb3d58 // FUNCTION: SHH360 0x82cb6078 // FUNCTION: SHH360 0x82cb1cd8 // FUNCTION: SHH360 0x82cb0698 // FUNCTION: SHH360 0x82cb06a0 // FUNCTION: SHH360 0x82cb06c0 // FUNCTION: SHH360 0x82cb3dc0
SCRIPT_SEQUENCE(seq_JDG_F_LookR, char_script_Judge, "JDG_F_LookR", sq_idx_JDG_F_LookR) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkR1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookR) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookR) short sq_idx_JDG_F_LookR_Var; // FUNCTION: SHH 0x1092c080 // FUNCTION: SHH 0x1092c0d0 // FUNCTION: SHH 0x1092c160 // FUNCTION: SHH 0x1092c1c0 // FUNCTION: SHH 0x1092c1e0 // FUNCTION: SHH 0x1092c210 // FUNCTION: SHH360 0x82cb3e10 // FUNCTION: SHH360 0x82cb60e8 // FUNCTION: SHH360 0x82cb1d48 // FUNCTION: SHH360 0x82cb06c8 // FUNCTION: SHH360 0x82cb06d0 // FUNCTION: SHH360 0x82cb06f0 // FUNCTION: SHH360 0x82cb3e78
SCRIPT_SEQUENCE(seq_JDG_F_LookR_Var, char_script_Judge, "JDG_F_LookR_Var", sq_idx_JDG_F_LookR_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_F_LookR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_LkR2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_LookR_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_LookR_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_LookR_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_LookR_Var) short sq_idx_JDG_F_ShiftHeadShake; // FUNCTION: SHH 0x1092c240 // FUNCTION: SHH 0x1092c290 // FUNCTION: SHH 0x1092c320 // FUNCTION: SHH 0x1092c380 // FUNCTION: SHH 0x1092c3a0 // FUNCTION: SHH 0x1092c3d0 // FUNCTION: SHH360 0x82cb3ec8 // FUNCTION: SHH360 0x82cb6158 // FUNCTION: SHH360 0x82cb1db8 // FUNCTION: SHH360 0x82cb06f8 // FUNCTION: SHH360 0x82cb0700 // FUNCTION: SHH360 0x82cb0720 // FUNCTION: SHH360 0x82cb3f30
SCRIPT_SEQUENCE(seq_JDG_F_ShiftHeadShake, char_script_Judge, "JDG_F_ShiftHeadShake", sq_idx_JDG_F_ShiftHeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_F_ShiftHeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_ShiftHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_ShiftHeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_ShiftHeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_ShiftHeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_ShiftHeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_ShiftHeadShake) short sq_idx_JDG_F_HeadNodDownUpOnce; // FUNCTION: SHH 0x1092c400 // FUNCTION: SHH 0x1092c450 // FUNCTION: SHH 0x1092c4e0 // FUNCTION: SHH 0x1092c540 // FUNCTION: SHH 0x1092c560 // FUNCTION: SHH 0x1092c590 // FUNCTION: SHH360 0x82cb3f80 // FUNCTION: SHH360 0x82cb61c8 // FUNCTION: SHH360 0x82cb1e28 // FUNCTION: SHH360 0x82cb0728 // FUNCTION: SHH360 0x82cb0730 // FUNCTION: SHH360 0x82cb0750 // FUNCTION: SHH360 0x82cb3fe8
SCRIPT_SEQUENCE(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge, "JDG_F_HeadNodDownUpOnce", sq_idx_JDG_F_HeadNodDownUpOnce) SCRIPT_SEQUENCE_INIT(seq_JDG_F_HeadNodDownUpOnce) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_SingHdNodDwnUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_HeadNodDownUpOnce) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_HeadNodDownUpOnce, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_HeadNodDownUpOnce) short sq_idx_JDG_F_SlightHeadBobble; // FUNCTION: SHH 0x1092c5c0 // FUNCTION: SHH 0x1092c610 // FUNCTION: SHH 0x1092c6a0 // FUNCTION: SHH 0x1092c700 // FUNCTION: SHH 0x1092c720 // FUNCTION: SHH 0x1092c750 // FUNCTION: SHH360 0x82cb4038 // FUNCTION: SHH360 0x82cb6238 // FUNCTION: SHH360 0x82cb1e98 // FUNCTION: SHH360 0x82cb0758 // FUNCTION: SHH360 0x82cb0760 // FUNCTION: SHH360 0x82cb0780 // FUNCTION: SHH360 0x82cb40a0
SCRIPT_SEQUENCE(seq_JDG_F_SlightHeadBobble, char_script_Judge, "JDG_F_SlightHeadBobble", sq_idx_JDG_F_SlightHeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_F_SlightHeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_FLn_SlightHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_F_SlightHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_SlightHeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_F_SlightHeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Front_LookUp_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_F_SlightHeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_F_SlightHeadBobble) // FUNCTION: SHH 0x1092c780 // FUNCTION: SHH 0x1092c7d0 // FUNCTION: SHH 0x1092c860 // FUNCTION: SHH 0x1092c8c0 // FUNCTION: SHH 0x1092c8e0 // FUNCTION: SHH 0x1092c910 // FUNCTION: SHH360 0x82cb40f0 // FUNCTION: SHH360 0x82cb62a8 // FUNCTION: SHH360 0x82cb1f08 // FUNCTION: SHH360 0x82cb0788 // FUNCTION: SHH360 0x82cb0790 // FUNCTION: SHH360 0x82cb07b0 // FUNCTION: SHH360 0x82cb4158
























short sq_idx_JDG_B_HeadBobble;
SCRIPT_SEQUENCE(seq_JDG_B_HeadBobble, char_script_Judge, "JDG_B_HeadBobble", sq_idx_JDG_B_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdBble1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadBobble) short sq_idx_JDG_B_HeadBobbleVar; // FUNCTION: SHH 0x1092c940 // FUNCTION: SHH 0x1092c990 // FUNCTION: SHH 0x1092ca20 // FUNCTION: SHH 0x1092ca80 // FUNCTION: SHH 0x1092caa0 // FUNCTION: SHH 0x1092cad0 // FUNCTION: SHH360 0x82cb41a8 // FUNCTION: SHH360 0x82cb6318 // FUNCTION: SHH360 0x82cb1f78 // FUNCTION: SHH360 0x82cb07b8 // FUNCTION: SHH360 0x82cb07c0 // FUNCTION: SHH360 0x82cb07e0 // FUNCTION: SHH360 0x82cb4210
SCRIPT_SEQUENCE(seq_JDG_B_HeadBobbleVar, char_script_Judge, "JDG_B_HeadBobbleVar", sq_idx_JDG_B_HeadBobbleVar) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadBobbleVar) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadBobbleVar) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobbleVar, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadBobbleVar, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadBobbleVar, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadBobbleVar) short sq_idx_JDG_B_HeadNod; // FUNCTION: SHH 0x1092cb00 // FUNCTION: SHH 0x1092cb50 // FUNCTION: SHH 0x1092cbe0 // FUNCTION: SHH 0x1092cc40 // FUNCTION: SHH 0x1092cc60 // FUNCTION: SHH 0x1092cc90 // FUNCTION: SHH360 0x82cb4260 // FUNCTION: SHH360 0x82cb6388 // FUNCTION: SHH360 0x82cb1fe8 // FUNCTION: SHH360 0x82cb07e8 // FUNCTION: SHH360 0x82cb07f0 // FUNCTION: SHH360 0x82cb0810 // FUNCTION: SHH360 0x82cb42c8
SCRIPT_SEQUENCE(seq_JDG_B_HeadNod, char_script_Judge, "JDG_B_HeadNod", sq_idx_JDG_B_HeadNod) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadNod) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdNod"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadNod) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadNod, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadNod, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadNod, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadNod) short sq_idx_JDG_B_HeadShake; // FUNCTION: SHH 0x1092ccc0 // FUNCTION: SHH 0x1092cd10 // FUNCTION: SHH 0x1092cda0 // FUNCTION: SHH 0x1092ce00 // FUNCTION: SHH 0x1092ce20 // FUNCTION: SHH 0x1092ce50 // FUNCTION: SHH360 0x82cb4318 // FUNCTION: SHH360 0x82cb63f8 // FUNCTION: SHH360 0x82cb2058 // FUNCTION: SHH360 0x82cb0818 // FUNCTION: SHH360 0x82cb0820 // FUNCTION: SHH360 0x82cb0840 // FUNCTION: SHH360 0x82cb4380
SCRIPT_SEQUENCE(seq_JDG_B_HeadShake, char_script_Judge, "JDG_B_HeadShake", sq_idx_JDG_B_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdShke1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadShake) short sq_idx_JDG_B_HeadShakeBobble; // FUNCTION: SHH 0x1092ce80 // FUNCTION: SHH 0x1092ced0 // FUNCTION: SHH 0x1092cf60 // FUNCTION: SHH 0x1092cfc0 // FUNCTION: SHH 0x1092cfe0 // FUNCTION: SHH 0x1092d010 // FUNCTION: SHH360 0x82cb43d0 // FUNCTION: SHH360 0x82cb6468 // FUNCTION: SHH360 0x82cb20c8 // FUNCTION: SHH360 0x82cb0848 // FUNCTION: SHH360 0x82cb0850 // FUNCTION: SHH360 0x82cb0870 // FUNCTION: SHH360 0x82cb4438
SCRIPT_SEQUENCE(seq_JDG_B_HeadShakeBobble, char_script_Judge, "JDG_B_HeadShakeBobble", sq_idx_JDG_B_HeadShakeBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadShakeBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdShkeBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadShakeBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShakeBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadShakeBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadShakeBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadShakeBobble) short sq_idx_JDG_B_HeadTiltBobble; // FUNCTION: SHH 0x1092d040 // FUNCTION: SHH 0x1092d090 // FUNCTION: SHH 0x1092d120 // FUNCTION: SHH 0x1092d180 // FUNCTION: SHH 0x1092d1a0 // FUNCTION: SHH 0x1092d1d0 // FUNCTION: SHH360 0x82cb4488 // FUNCTION: SHH360 0x82cb64d8 // FUNCTION: SHH360 0x82cb2138 // FUNCTION: SHH360 0x82cb0878 // FUNCTION: SHH360 0x82cb0880 // FUNCTION: SHH360 0x82cb08a0 // FUNCTION: SHH360 0x82cb44f0
SCRIPT_SEQUENCE(seq_JDG_B_HeadTiltBobble, char_script_Judge, "JDG_B_HeadTiltBobble", sq_idx_JDG_B_HeadTiltBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadTiltBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdTiltBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadTiltBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadTiltBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadTiltBobble) short sq_idx_JDG_B_HeadTiltHold; // FUNCTION: SHH 0x1092d200 // FUNCTION: SHH 0x1092d250 // FUNCTION: SHH 0x1092d2e0 // FUNCTION: SHH 0x1092d340 // FUNCTION: SHH 0x1092d360 // FUNCTION: SHH 0x1092d390 // FUNCTION: SHH360 0x82cb4540 // FUNCTION: SHH360 0x82cb6548 // FUNCTION: SHH360 0x82cb21a8 // FUNCTION: SHH360 0x82cb08a8 // FUNCTION: SHH360 0x82cb08b0 // FUNCTION: SHH360 0x82cb08d0 // FUNCTION: SHH360 0x82cb45a8
SCRIPT_SEQUENCE(seq_JDG_B_HeadTiltHold, char_script_Judge, "JDG_B_HeadTiltHold", sq_idx_JDG_B_HeadTiltHold) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadTiltHold) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdTiltHld"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadTiltHold) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltHold, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltHold, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadTiltHold, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadTiltHold) short sq_idx_JDG_B_HeadTiltR; // FUNCTION: SHH 0x1092d3c0 // FUNCTION: SHH 0x1092d410 // FUNCTION: SHH 0x1092d4a0 // FUNCTION: SHH 0x1092d500 // FUNCTION: SHH 0x1092d520 // FUNCTION: SHH 0x1092d550 // FUNCTION: SHH360 0x82cb45f8 // FUNCTION: SHH360 0x82cb65b8 // FUNCTION: SHH360 0x82cb2218 // FUNCTION: SHH360 0x82cb08d8 // FUNCTION: SHH360 0x82cb08e0 // FUNCTION: SHH360 0x82cb0900 // FUNCTION: SHH360 0x82cb4660
SCRIPT_SEQUENCE(seq_JDG_B_HeadTiltR, char_script_Judge, "JDG_B_HeadTiltR", sq_idx_JDG_B_HeadTiltR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HeadTiltR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_HdTiltR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HeadTiltR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HeadTiltR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HeadTiltR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HeadTiltR) short sq_idx_JDG_B_LeanBack; // FUNCTION: SHH 0x1092d580 // FUNCTION: SHH 0x1092d5d0 // FUNCTION: SHH 0x1092d660 // FUNCTION: SHH 0x1092d6c0 // FUNCTION: SHH 0x1092d6e0 // FUNCTION: SHH 0x1092d710 // FUNCTION: SHH360 0x82cb46b0 // FUNCTION: SHH360 0x82cb6628 // FUNCTION: SHH360 0x82cb2288 // FUNCTION: SHH360 0x82cb0908 // FUNCTION: SHH360 0x82cb0910 // FUNCTION: SHH360 0x82cb0930 // FUNCTION: SHH360 0x82cb4718
SCRIPT_SEQUENCE(seq_JDG_B_LeanBack, char_script_Judge, "JDG_B_LeanBack", sq_idx_JDG_B_LeanBack) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LeanBack) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LeanBck"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LeanBack) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LeanBack, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LeanBack, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LeanBack, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LeanBack) short sq_idx_JDG_B_HandRaiseL; // FUNCTION: SHH 0x1092d740 // FUNCTION: SHH 0x1092d790 // FUNCTION: SHH 0x1092d820 // FUNCTION: SHH 0x1092d880 // FUNCTION: SHH 0x1092d8a0 // FUNCTION: SHH 0x1092d8d0 // FUNCTION: SHH360 0x82cb4768 // FUNCTION: SHH360 0x82cb6698 // FUNCTION: SHH360 0x82cb22f8 // FUNCTION: SHH360 0x82cb0938 // FUNCTION: SHH360 0x82cb0940 // FUNCTION: SHH360 0x82cb0960 // FUNCTION: SHH360 0x82cb47d0
SCRIPT_SEQUENCE(seq_JDG_B_HandRaiseL, char_script_Judge, "JDG_B_HandRaiseL", sq_idx_JDG_B_HandRaiseL) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HandRaiseL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LHndRaise"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HandRaiseL) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandRaiseL, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandRaiseL, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HandRaiseL, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HandRaiseL) short sq_idx_JDB_B_HandRaiseL_HeadBobble; // FUNCTION: SHH 0x1092d900 // FUNCTION: SHH 0x1092d950 // FUNCTION: SHH 0x1092d9e0 // FUNCTION: SHH 0x1092da40 // FUNCTION: SHH 0x1092da60 // FUNCTION: SHH 0x1092da90 // FUNCTION: SHH360 0x82cb4820 // FUNCTION: SHH360 0x82cb6708 // FUNCTION: SHH360 0x82cb2368 // FUNCTION: SHH360 0x82cb0968 // FUNCTION: SHH360 0x82cb0970 // FUNCTION: SHH360 0x82cb0990 // FUNCTION: SHH360 0x82cb4888
SCRIPT_SEQUENCE(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge, "JDB_B_HandRaiseL_HeadBobble", sq_idx_JDB_B_HandRaiseL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDB_B_HandRaiseL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LHndRaiseHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDB_B_HandRaiseL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDB_B_HandRaiseL_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDB_B_HandRaiseL_HeadBobble) short sq_idx_JDG_B_LookL; // FUNCTION: SHH 0x1092dac0 // FUNCTION: SHH 0x1092db10 // FUNCTION: SHH 0x1092dba0 // FUNCTION: SHH 0x1092dc00 // FUNCTION: SHH 0x1092dc20 // FUNCTION: SHH 0x1092dc50 // FUNCTION: SHH360 0x82cb48d8 // FUNCTION: SHH360 0x82cb6778 // FUNCTION: SHH360 0x82cb23d8 // FUNCTION: SHH360 0x82cb0998 // FUNCTION: SHH360 0x82cb09a0 // FUNCTION: SHH360 0x82cb09c0 // FUNCTION: SHH360 0x82cb4940
SCRIPT_SEQUENCE(seq_JDG_B_LookL, char_script_Judge, "JDG_B_LookL", sq_idx_JDG_B_LookL) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkL1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL) short sq_idx_JDG_B_LookL_Var; // FUNCTION: SHH 0x1092dc80 // FUNCTION: SHH 0x1092dcd0 // FUNCTION: SHH 0x1092dd60 // FUNCTION: SHH 0x1092ddc0 // FUNCTION: SHH 0x1092dde0 // FUNCTION: SHH 0x1092de10 // FUNCTION: SHH360 0x82cb4990 // FUNCTION: SHH360 0x82cb67e8 // FUNCTION: SHH360 0x82cb2448 // FUNCTION: SHH360 0x82cb09c8 // FUNCTION: SHH360 0x82cb09d0 // FUNCTION: SHH360 0x82cb09f0 // FUNCTION: SHH360 0x82cb49f8
SCRIPT_SEQUENCE(seq_JDG_B_LookL_Var, char_script_Judge, "JDG_B_LookL_Var", sq_idx_JDG_B_LookL_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkL"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_Var) short sq_idx_JDG_B_LookL_HeadBobble; // FUNCTION: SHH 0x1092de40 // FUNCTION: SHH 0x1092de90 // FUNCTION: SHH 0x1092df20 // FUNCTION: SHH 0x1092df80 // FUNCTION: SHH 0x1092dfa0 // FUNCTION: SHH 0x1092dfd0 // FUNCTION: SHH360 0x82cb4a48 // FUNCTION: SHH360 0x82cb6858 // FUNCTION: SHH360 0x82cb24b8 // FUNCTION: SHH360 0x82cb09f8 // FUNCTION: SHH360 0x82cb0a00 // FUNCTION: SHH360 0x82cb0a20 // FUNCTION: SHH360 0x82cb4ab0
SCRIPT_SEQUENCE(seq_JDG_B_LookL_HeadBobble, char_script_Judge, "JDG_B_LookL_HeadBobble", sq_idx_JDG_B_LookL_HeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_HeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkLHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_HeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_HeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_HeadBobble) short sq_idx_JDG_B_LookL_HeadBobbleShrug; // FUNCTION: SHH 0x1092e000 // FUNCTION: SHH 0x1092e050 // FUNCTION: SHH 0x1092e0e0 // FUNCTION: SHH 0x1092e140 // FUNCTION: SHH 0x1092e160 // FUNCTION: SHH 0x1092e190 // FUNCTION: SHH360 0x82cb4b00 // FUNCTION: SHH360 0x82cb68c8 // FUNCTION: SHH360 0x82cb2528 // FUNCTION: SHH360 0x82cb0a28 // FUNCTION: SHH360 0x82cb0a30 // FUNCTION: SHH360 0x82cb0a50 // FUNCTION: SHH360 0x82cb4b68
SCRIPT_SEQUENCE(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge, "JDG_B_LookL_HeadBobbleShrug", sq_idx_JDG_B_LookL_HeadBobbleShrug) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_HeadBobbleShrug) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkLHdBbleShrg"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_HeadBobbleShrug) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_HeadBobbleShrug, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_HeadBobbleShrug) short sq_idx_JDG_B_LookL_HeadShake; // FUNCTION: SHH 0x1092e1c0 // FUNCTION: SHH 0x1092e210 // FUNCTION: SHH 0x1092e2a0 // FUNCTION: SHH 0x1092e300 // FUNCTION: SHH 0x1092e320 // FUNCTION: SHH 0x1092e350 // FUNCTION: SHH360 0x82cb4bb8 // FUNCTION: SHH360 0x82cb6938 // FUNCTION: SHH360 0x82cb2598 // FUNCTION: SHH360 0x82cb0a58 // FUNCTION: SHH360 0x82cb0a60 // FUNCTION: SHH360 0x82cb0a80 // FUNCTION: SHH360 0x82cb4c20
SCRIPT_SEQUENCE(seq_JDG_B_LookL_HeadShake, char_script_Judge, "JDG_B_LookL_HeadShake", sq_idx_JDG_B_LookL_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookL_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkLHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookL_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookL_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookL_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookL_HeadShake) short sq_idx_JDG_B_LookR; // FUNCTION: SHH 0x1092e380 // FUNCTION: SHH 0x1092e3d0 // FUNCTION: SHH 0x1092e460 // FUNCTION: SHH 0x1092e4c0 // FUNCTION: SHH 0x1092e4e0 // FUNCTION: SHH 0x1092e510 // FUNCTION: SHH360 0x82cb4c70 // FUNCTION: SHH360 0x82cb69a8 // FUNCTION: SHH360 0x82cb2608 // FUNCTION: SHH360 0x82cb0a88 // FUNCTION: SHH360 0x82cb0a90 // FUNCTION: SHH360 0x82cb0ab0 // FUNCTION: SHH360 0x82cb4cd8
SCRIPT_SEQUENCE(seq_JDG_B_LookR, char_script_Judge, "JDG_B_LookR", sq_idx_JDG_B_LookR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkR1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookR) short sq_idx_JDG_B_LookR_Var; // FUNCTION: SHH 0x1092e540 // FUNCTION: SHH 0x1092e590 // FUNCTION: SHH 0x1092e620 // FUNCTION: SHH 0x1092e680 // FUNCTION: SHH 0x1092e6a0 // FUNCTION: SHH 0x1092e6d0 // FUNCTION: SHH360 0x82cb4d28 // FUNCTION: SHH360 0x82cb6a18 // FUNCTION: SHH360 0x82cb2678 // FUNCTION: SHH360 0x82cb0ab8 // FUNCTION: SHH360 0x82cb0ac0 // FUNCTION: SHH360 0x82cb0ae0 // FUNCTION: SHH360 0x82cb4d90
SCRIPT_SEQUENCE(seq_JDG_B_LookR_Var, char_script_Judge, "JDG_B_LookR_Var", sq_idx_JDG_B_LookR_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkR2"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookR_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookR_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookR_Var) short sq_idx_JDG_B_LookR_Var2; // FUNCTION: SHH 0x1092e700 // FUNCTION: SHH 0x1092e750 // FUNCTION: SHH 0x1092e7e0 // FUNCTION: SHH 0x1092e840 // FUNCTION: SHH 0x1092e860 // FUNCTION: SHH 0x1092e890 // FUNCTION: SHH360 0x82cb4de0 // FUNCTION: SHH360 0x82cb6a88 // FUNCTION: SHH360 0x82cb26e8 // FUNCTION: SHH360 0x82cb0ae8 // FUNCTION: SHH360 0x82cb0af0 // FUNCTION: SHH360 0x82cb0b10 // FUNCTION: SHH360 0x82cb4e48
SCRIPT_SEQUENCE(seq_JDG_B_LookR_Var2, char_script_Judge, "JDG_B_LookR_Var2", sq_idx_JDG_B_LookR_Var2) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookR_Var2) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookR_Var2) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var2, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookR_Var2, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookR_Var2, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookR_Var2) short sq_idx_JDG_B_LookUpR; // FUNCTION: SHH 0x1092e8c0 // FUNCTION: SHH 0x1092e910 // FUNCTION: SHH 0x1092e9a0 // FUNCTION: SHH 0x1092ea00 // FUNCTION: SHH 0x1092ea20 // FUNCTION: SHH 0x1092ea50 // FUNCTION: SHH360 0x82cb4e98 // FUNCTION: SHH360 0x82cb6af8 // FUNCTION: SHH360 0x82cb2758 // FUNCTION: SHH360 0x82cb0b18 // FUNCTION: SHH360 0x82cb0b20 // FUNCTION: SHH360 0x82cb0b40 // FUNCTION: SHH360 0x82cb4f00
SCRIPT_SEQUENCE(seq_JDG_B_LookUpR, char_script_Judge, "JDG_B_LookUpR", sq_idx_JDG_B_LookUpR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_LookUpR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_LkUR"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_LookUpR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookUpR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_LookUpR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_LookUpR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_LookUpR) short sq_idx_JDG_B_Medium_HeadShake; // FUNCTION: SHH 0x1092ea80 // FUNCTION: SHH 0x1092ead0 // FUNCTION: SHH 0x1092eb60 // FUNCTION: SHH 0x1092ebc0 // FUNCTION: SHH 0x1092ebe0 // FUNCTION: SHH 0x1092ec10 // FUNCTION: SHH360 0x82cb4f50 // FUNCTION: SHH360 0x82cb6b68 // FUNCTION: SHH360 0x82cb27c8 // FUNCTION: SHH360 0x82cb0b48 // FUNCTION: SHH360 0x82cb0b50 // FUNCTION: SHH360 0x82cb0b70 // FUNCTION: SHH360 0x82cb4fb8
SCRIPT_SEQUENCE(seq_JDG_B_Medium_HeadShake, char_script_Judge, "JDG_B_Medium_HeadShake", sq_idx_JDG_B_Medium_HeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_Medium_HeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_Medm_HdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_Medium_HeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Medium_HeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Medium_HeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_Medium_HeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_Medium_HeadShake) short sq_idx_JDG_B_Reposition; // FUNCTION: SHH 0x1092ec40 // FUNCTION: SHH 0x1092ec90 // FUNCTION: SHH 0x1092ed20 // FUNCTION: SHH 0x1092ed80 // FUNCTION: SHH 0x1092eda0 // FUNCTION: SHH 0x1092edd0 // FUNCTION: SHH360 0x82cb5008 // FUNCTION: SHH360 0x82cb6bd8 // FUNCTION: SHH360 0x82cb2838 // FUNCTION: SHH360 0x82cb0b78 // FUNCTION: SHH360 0x82cb0b80 // FUNCTION: SHH360 0x82cb0ba0 // FUNCTION: SHH360 0x82cb5070
SCRIPT_SEQUENCE(seq_JDG_B_Reposition, char_script_Judge, "JDG_B_Reposition", sq_idx_JDG_B_Reposition) SCRIPT_SEQUENCE_INIT(seq_JDG_B_Reposition) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_Repose"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_Reposition) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Reposition, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_Reposition, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_Reposition, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_Reposition) short sq_idx_JDG_B_HandUpR; // FUNCTION: SHH 0x1092ee00 // FUNCTION: SHH 0x1092ee50 // FUNCTION: SHH 0x1092eee0 // FUNCTION: SHH 0x1092ef40 // FUNCTION: SHH 0x1092ef60 // FUNCTION: SHH 0x1092ef90 // FUNCTION: SHH360 0x82cb50c0 // FUNCTION: SHH360 0x82cb6c48 // FUNCTION: SHH360 0x82cb28a8 // FUNCTION: SHH360 0x82cb0ba8 // FUNCTION: SHH360 0x82cb0bb0 // FUNCTION: SHH360 0x82cb0bd0 // FUNCTION: SHH360 0x82cb5128
SCRIPT_SEQUENCE(seq_JDG_B_HandUpR, char_script_Judge, "JDG_B_HandUpR", sq_idx_JDG_B_HandUpR) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HandUpR) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_RHndUp1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HandUpR) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HandUpR, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HandUpR) short sq_idx_JDG_B_HandUpR_Var; // FUNCTION: SHH 0x1092efc0 // FUNCTION: SHH 0x1092f010 // FUNCTION: SHH 0x1092f0a0 // FUNCTION: SHH 0x1092f100 // FUNCTION: SHH 0x1092f120 // FUNCTION: SHH 0x1092f150 // FUNCTION: SHH360 0x82cb5178 // FUNCTION: SHH360 0x82cb6cb8 // FUNCTION: SHH360 0x82cb2918 // FUNCTION: SHH360 0x82cb0bd8 // FUNCTION: SHH360 0x82cb0be0 // FUNCTION: SHH360 0x82cb0c00 // FUNCTION: SHH360 0x82cb51e0
SCRIPT_SEQUENCE(seq_JDG_B_HandUpR_Var, char_script_Judge, "JDG_B_HandUpR_Var", sq_idx_JDG_B_HandUpR_Var) SCRIPT_SEQUENCE_INIT(seq_JDG_B_HandUpR_Var) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_RHndUp"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_HandUpR_Var) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR_Var, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_HandUpR_Var, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_HandUpR_Var, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_HandUpR_Var) short sq_idx_JDG_B_ShiftHeadShake; // FUNCTION: SHH 0x1092f180 // FUNCTION: SHH 0x1092f1d0 // FUNCTION: SHH 0x1092f260 // FUNCTION: SHH 0x1092f2c0 // FUNCTION: SHH 0x1092f2e0 // FUNCTION: SHH 0x1092f310 // FUNCTION: SHH360 0x82cb5230 // FUNCTION: SHH360 0x82cb6d28 // FUNCTION: SHH360 0x82cb2988 // FUNCTION: SHH360 0x82cb0c08 // FUNCTION: SHH360 0x82cb0c10 // FUNCTION: SHH360 0x82cb0c30 // FUNCTION: SHH360 0x82cb5298
SCRIPT_SEQUENCE(seq_JDG_B_ShiftHeadShake, char_script_Judge, "JDG_B_ShiftHeadShake", sq_idx_JDG_B_ShiftHeadShake) SCRIPT_SEQUENCE_INIT(seq_JDG_B_ShiftHeadShake) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_ShiftHdShke"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_ShiftHeadShake) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ShiftHeadShake, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ShiftHeadShake, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_ShiftHeadShake, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_ShiftHeadShake) short sq_idx_JDG_B_NodDownUpOnce; // FUNCTION: SHH 0x1092f340 // FUNCTION: SHH 0x1092f390 // FUNCTION: SHH 0x1092f420 // FUNCTION: SHH 0x1092f480 // FUNCTION: SHH 0x1092f4a0 // FUNCTION: SHH 0x1092f4d0 // FUNCTION: SHH360 0x82cb52e8 // FUNCTION: SHH360 0x82cb6d98 // FUNCTION: SHH360 0x82cb29f8 // FUNCTION: SHH360 0x82cb0c38 // FUNCTION: SHH360 0x82cb0c40 // FUNCTION: SHH360 0x82cb0c60 // FUNCTION: SHH360 0x82cb5350
SCRIPT_SEQUENCE(seq_JDG_B_NodDownUpOnce, char_script_Judge, "JDG_B_NodDownUpOnce", sq_idx_JDG_B_NodDownUpOnce) SCRIPT_SEQUENCE_INIT(seq_JDG_B_NodDownUpOnce) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_SingHdNodDwnUp1"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_NodDownUpOnce) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_NodDownUpOnce, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_NodDownUpOnce, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_NodDownUpOnce, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_NodDownUpOnce) short sq_idx_JDG_B_SlightHeadBobble; // FUNCTION: SHH 0x1092f500 // FUNCTION: SHH 0x1092f550 // FUNCTION: SHH 0x1092f5e0 // FUNCTION: SHH 0x1092f640 // FUNCTION: SHH 0x1092f660 // FUNCTION: SHH 0x1092f690 // FUNCTION: SHH360 0x82cb53a0 // FUNCTION: SHH360 0x82cb6e08 // FUNCTION: SHH360 0x82cb2a68 // FUNCTION: SHH360 0x82cb0c68 // FUNCTION: SHH360 0x82cb0c70 // FUNCTION: SHH360 0x82cb0c90 // FUNCTION: SHH360 0x82cb5408
SCRIPT_SEQUENCE(seq_JDG_B_SlightHeadBobble, char_script_Judge, "JDG_B_SlightHeadBobble", sq_idx_JDG_B_SlightHeadBobble) SCRIPT_SEQUENCE_INIT(seq_JDG_B_SlightHeadBobble) m_defaultCategory.Set(_sqcat_fullycommitted); m_ScriptBinds.Add(TString("levelM02")); m_animName = "JDG_BLn_SlightHdBble"; m_speed = 1.0f; SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_SlightHeadBobble) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_SlightHeadBobble, char_script_Judge, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_JDG_B_SlightHeadBobble, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) SCRIPT_SEQUENCE_TICK(seq_JDG_B_SlightHeadBobble, char_script_Judge) SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_SlightHeadBobble) // FUNCTION: SHH 0x1092f6c0 // FUNCTION: SHH 0x1092f710 // FUNCTION: SHH 0x1092f7a0 // FUNCTION: SHH 0x1092f800 // FUNCTION: SHH 0x1092f820 // FUNCTION: SHH 0x1092f850 // FUNCTION: SHH360 0x82cb5458 // FUNCTION: SHH360 0x82cb6e78 // FUNCTION: SHH360 0x82cb2ad8 // FUNCTION: SHH360 0x82cb0c98 // FUNCTION: SHH360 0x82cb0ca0 // FUNCTION: SHH360 0x82cb0cc0 // FUNCTION: SHH360 0x82cb54c0



short sq_idx_JDG_B_ChairReposition;
SCRIPT_SEQUENCE(seq_JDG_B_ChairReposition, char_script_Judge, "JDG_B_ChairReposition", sq_idx_JDG_B_ChairReposition) // FUNCTION: SHH 0x1092f880 // FUNCTION: SHH360 0x82cb5510

SCRIPT_SEQUENCE_INIT(seq_JDG_B_ChairReposition) // FUNCTION: SHH 0x1092f8d0 // FUNCTION: SHH360 0x82cb6ee8
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("levelM02"));
	m_animName = "JDG_BLn_ChairRepose";


SCRIPT_SEQUENCE_EVENTS(seq_JDG_B_ChairReposition) // FUNCTION: SHH 0x1092f950 // FUNCTION: SHH360 0x82cb2b48

	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TDummyCondition condition, ) // FUNCTION: SHH 0x1092fa90 // FUNCTION: SHH360 0x82cb0cc8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_JDG_Back_Idle, 0, 10, false);) // FUNCTION: SHH 0x1092fab0 // FUNCTION: SHH360 0x82cb0cd0


	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TFrameRangeCondition condition(0, 0, 0), ) // FUNCTION: SHH 0x1092fae0 // FUNCTION: SHH360 0x82cb0cf0
	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TFrameRangeCondition condition(1, 1, 0),
		c.IMS_MeshAnimation("cdb_bln_chairrepose", true, 0, -1, -1, 1.0f, 0.0f, true, false);) // FUNCTION: SHH 0x1092fb00 // FUNCTION: SHH360 0x82cb0cf8
	SCRIPT_SEQUENCE_EVENT(seq_JDG_B_ChairReposition, char_script_Judge, TFrameRangeCondition condition(2, -1, -1), ) // FUNCTION: SHH 0x1092fb40 // FUNCTION: SHH360 0x82cb0d58
SCRIPT_SEQUENCE_TICK(seq_JDG_B_ChairReposition, char_script_Judge) // FUNCTION: SHH 0x1092fb60 // FUNCTION: SHH360 0x82cb0d60

SCRIPT_SEQUENCE_INSTANCE(seq_JDG_B_ChairReposition) // FUNCTION: SHH360 0x82cb5578

// FUNCTION: SHH360 0x831ab810 static ??__Eseq_JDG_Back_Idle_inst@seq_JDG_Back_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab888 static ??__Eseq_JDG_Front_LookUp_Idle_inst@seq_JDG_Front_LookUp_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab900 static ??__Eseq_JDG_Back_Trans_Front_inst@seq_JDG_Back_Trans_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab978 static ??__Eseq_JDG_Front_LookUp_Trans_Back_inst@seq_JDG_Front_LookUp_Trans_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ab9f0 static ??__Eseq_JDG_Front_LookUpToRead_Trans_inst@seq_JDG_Front_LookUpToRead_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aba68 static ??__Eseq_JDG_Front_Read_LeftPage_inst@seq_JDG_Front_Read_LeftPage_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abae0 static ??__Eseq_JDG_Front_Read_LtoR_Page_inst@seq_JDG_Front_Read_LtoR_Page_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abb58 static ??__Eseq_JDG_Front_Read_PageTurn_inst@seq_JDG_Front_Read_PageTurn_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abbd0 static ??__Eseq_JDG_Front_Read_Right_Page_inst@seq_JDG_Front_Read_Right_Page_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abc48 static ??__Eseq_JDG_Front_ReadLookUp_Trans_inst@seq_JDG_Front_ReadLookUp_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abcc0 static ??__Eseq_JDG_Front_Trans_Back_inst@seq_JDG_Front_Trans_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abd38 static ??__Eseq_JDG_F_HeadBobble_inst@seq_JDG_F_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abdb0 static ??__Eseq_JDG_F_HeadBobbleVar_inst@seq_JDG_F_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abe28 static ??__Eseq_JDG_F_HeadNod_inst@seq_JDG_F_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abea0 static ??__Eseq_JDG_F_HeadShake_inst@seq_JDG_F_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abf18 static ??__Eseq_JDG_F_HeadShakeVar_inst@seq_JDG_F_HeadShakeVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831abf90 static ??__Eseq_JDG_F_HeadShakeBobble_inst@seq_JDG_F_HeadShakeBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac008 static ??__Eseq_JDG_F_HeadTiltBobble_inst@seq_JDG_F_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac080 static ??__Eseq_JDG_F_HeadTiltHold_inst@seq_JDG_F_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac0f8 static ??__Eseq_JDG_F_HeadTiltR_inst@seq_JDG_F_HeadTiltR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac170 static ??__Eseq_JDG_F_LeanBack_inst@seq_JDG_F_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac1e8 static ??__Eseq_JDG_F_LookL_inst@seq_JDG_F_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac260 static ??__Eseq_JDG_F_LookL_Var_inst@seq_JDG_F_LookL_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac2d8 static ??__Eseq_JDG_F_LookL_HeadBobble_inst@seq_JDG_F_LookL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac350 static ??__Eseq_JDG_F_LookL_HeadShake_inst@seq_JDG_F_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac3c8 static ??__Eseq_JDG_F_LookR_inst@seq_JDG_F_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac440 static ??__Eseq_JDG_F_LookR_Var_inst@seq_JDG_F_LookR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac4b8 static ??__Eseq_JDG_F_ShiftHeadShake_inst@seq_JDG_F_ShiftHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac530 static ??__Eseq_JDG_F_HeadNodDownUpOnce_inst@seq_JDG_F_HeadNodDownUpOnce_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac5a8 static ??__Eseq_JDG_F_SlightHeadBobble_inst@seq_JDG_F_SlightHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac620 static ??__Eseq_JDG_B_HeadBobble_inst@seq_JDG_B_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac698 static ??__Eseq_JDG_B_HeadBobbleVar_inst@seq_JDG_B_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac710 static ??__Eseq_JDG_B_HeadNod_inst@seq_JDG_B_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac788 static ??__Eseq_JDG_B_HeadShake_inst@seq_JDG_B_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac800 static ??__Eseq_JDG_B_HeadShakeBobble_inst@seq_JDG_B_HeadShakeBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac878 static ??__Eseq_JDG_B_HeadTiltBobble_inst@seq_JDG_B_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac8f0 static ??__Eseq_JDG_B_HeadTiltHold_inst@seq_JDG_B_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac968 static ??__Eseq_JDG_B_HeadTiltR_inst@seq_JDG_B_HeadTiltR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ac9e0 static ??__Eseq_JDG_B_LeanBack_inst@seq_JDG_B_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831aca58 static ??__Eseq_JDG_B_HandRaiseL_inst@seq_JDG_B_HandRaiseL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acad0 static ??__Eseq_JDB_B_HandRaiseL_HeadBobble_inst@seq_JDB_B_HandRaiseL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acb48 static ??__Eseq_JDG_B_LookL_inst@seq_JDG_B_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acbc0 static ??__Eseq_JDG_B_LookL_Var_inst@seq_JDG_B_LookL_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acc38 static ??__Eseq_JDG_B_LookL_HeadBobble_inst@seq_JDG_B_LookL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831accb0 static ??__Eseq_JDG_B_LookL_HeadBobbleShrug_inst@seq_JDG_B_LookL_HeadBobbleShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acd28 static ??__Eseq_JDG_B_LookL_HeadShake_inst@seq_JDG_B_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acda0 static ??__Eseq_JDG_B_LookR_inst@seq_JDG_B_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ace18 static ??__Eseq_JDG_B_LookR_Var_inst@seq_JDG_B_LookR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ace90 static ??__Eseq_JDG_B_LookR_Var2_inst@seq_JDG_B_LookR_Var2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acf08 static ??__Eseq_JDG_B_LookUpR_inst@seq_JDG_B_LookUpR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acf80 static ??__Eseq_JDG_B_Medium_HeadShake_inst@seq_JDG_B_Medium_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831acff8 static ??__Eseq_JDG_B_Reposition_inst@seq_JDG_B_Reposition_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad070 static ??__Eseq_JDG_B_HandUpR_inst@seq_JDG_B_HandUpR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad0e8 static ??__Eseq_JDG_B_HandUpR_Var_inst@seq_JDG_B_HandUpR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad160 static ??__Eseq_JDG_B_ShiftHeadShake_inst@seq_JDG_B_ShiftHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad1d8 static ??__Eseq_JDG_B_NodDownUpOnce_inst@seq_JDG_B_NodDownUpOnce_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad250 static ??__Eseq_JDG_B_SlightHeadBobble_inst@seq_JDG_B_SlightHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x831ad2c8 static ??__Eseq_JDG_B_ChairReposition_inst@seq_JDG_B_ChairReposition_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea5a0 static ??__Fseq_JDG_Back_Idle_inst@seq_JDG_Back_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea5f8 static ??__Fseq_JDG_Front_LookUp_Idle_inst@seq_JDG_Front_LookUp_Idle_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea650 static ??__Fseq_JDG_Back_Trans_Front_inst@seq_JDG_Back_Trans_Front_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea6a8 static ??__Fseq_JDG_Front_LookUp_Trans_Back_inst@seq_JDG_Front_LookUp_Trans_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea700 static ??__Fseq_JDG_Front_LookUpToRead_Trans_inst@seq_JDG_Front_LookUpToRead_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea758 static ??__Fseq_JDG_Front_Read_LeftPage_inst@seq_JDG_Front_Read_LeftPage_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea7b0 static ??__Fseq_JDG_Front_Read_LtoR_Page_inst@seq_JDG_Front_Read_LtoR_Page_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea808 static ??__Fseq_JDG_Front_Read_PageTurn_inst@seq_JDG_Front_Read_PageTurn_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea860 static ??__Fseq_JDG_Front_Read_Right_Page_inst@seq_JDG_Front_Read_Right_Page_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea8b8 static ??__Fseq_JDG_Front_ReadLookUp_Trans_inst@seq_JDG_Front_ReadLookUp_Trans_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea910 static ??__Fseq_JDG_Front_Trans_Back_inst@seq_JDG_Front_Trans_Back_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea968 static ??__Fseq_JDG_F_HeadBobble_inst@seq_JDG_F_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ea9c0 static ??__Fseq_JDG_F_HeadBobbleVar_inst@seq_JDG_F_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eaa18 static ??__Fseq_JDG_F_HeadNod_inst@seq_JDG_F_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eaa70 static ??__Fseq_JDG_F_HeadShake_inst@seq_JDG_F_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eaac8 static ??__Fseq_JDG_F_HeadShakeVar_inst@seq_JDG_F_HeadShakeVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eab20 static ??__Fseq_JDG_F_HeadShakeBobble_inst@seq_JDG_F_HeadShakeBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eab78 static ??__Fseq_JDG_F_HeadTiltBobble_inst@seq_JDG_F_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eabd0 static ??__Fseq_JDG_F_HeadTiltHold_inst@seq_JDG_F_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eac28 static ??__Fseq_JDG_F_HeadTiltR_inst@seq_JDG_F_HeadTiltR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eac80 static ??__Fseq_JDG_F_LeanBack_inst@seq_JDG_F_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eacd8 static ??__Fseq_JDG_F_LookL_inst@seq_JDG_F_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ead30 static ??__Fseq_JDG_F_LookL_Var_inst@seq_JDG_F_LookL_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x832ead88 static ??__Fseq_JDG_F_LookL_HeadBobble_inst@seq_JDG_F_LookL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eade0 static ??__Fseq_JDG_F_LookL_HeadShake_inst@seq_JDG_F_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eae38 static ??__Fseq_JDG_F_LookR_inst@seq_JDG_F_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eae90 static ??__Fseq_JDG_F_LookR_Var_inst@seq_JDG_F_LookR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eaee8 static ??__Fseq_JDG_F_ShiftHeadShake_inst@seq_JDG_F_ShiftHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eaf40 static ??__Fseq_JDG_F_HeadNodDownUpOnce_inst@seq_JDG_F_HeadNodDownUpOnce_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eaf98 static ??__Fseq_JDG_F_SlightHeadBobble_inst@seq_JDG_F_SlightHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eaff0 static ??__Fseq_JDG_B_HeadBobble_inst@seq_JDG_B_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb048 static ??__Fseq_JDG_B_HeadBobbleVar_inst@seq_JDG_B_HeadBobbleVar_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb0a0 static ??__Fseq_JDG_B_HeadNod_inst@seq_JDG_B_HeadNod_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb0f8 static ??__Fseq_JDG_B_HeadShake_inst@seq_JDG_B_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb150 static ??__Fseq_JDG_B_HeadShakeBobble_inst@seq_JDG_B_HeadShakeBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb1a8 static ??__Fseq_JDG_B_HeadTiltBobble_inst@seq_JDG_B_HeadTiltBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb200 static ??__Fseq_JDG_B_HeadTiltHold_inst@seq_JDG_B_HeadTiltHold_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb258 static ??__Fseq_JDG_B_HeadTiltR_inst@seq_JDG_B_HeadTiltR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb2b0 static ??__Fseq_JDG_B_LeanBack_inst@seq_JDG_B_LeanBack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb308 static ??__Fseq_JDG_B_HandRaiseL_inst@seq_JDG_B_HandRaiseL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb360 static ??__Fseq_JDB_B_HandRaiseL_HeadBobble_inst@seq_JDB_B_HandRaiseL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb3b8 static ??__Fseq_JDG_B_LookL_inst@seq_JDG_B_LookL_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb410 static ??__Fseq_JDG_B_LookL_Var_inst@seq_JDG_B_LookL_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb468 static ??__Fseq_JDG_B_LookL_HeadBobble_inst@seq_JDG_B_LookL_HeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb4c0 static ??__Fseq_JDG_B_LookL_HeadBobbleShrug_inst@seq_JDG_B_LookL_HeadBobbleShrug_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb518 static ??__Fseq_JDG_B_LookL_HeadShake_inst@seq_JDG_B_LookL_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb570 static ??__Fseq_JDG_B_LookR_inst@seq_JDG_B_LookR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb5c8 static ??__Fseq_JDG_B_LookR_Var_inst@seq_JDG_B_LookR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb620 static ??__Fseq_JDG_B_LookR_Var2_inst@seq_JDG_B_LookR_Var2_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb678 static ??__Fseq_JDG_B_LookUpR_inst@seq_JDG_B_LookUpR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb6d0 static ??__Fseq_JDG_B_Medium_HeadShake_inst@seq_JDG_B_Medium_HeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb728 static ??__Fseq_JDG_B_Reposition_inst@seq_JDG_B_Reposition_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb780 static ??__Fseq_JDG_B_HandUpR_inst@seq_JDG_B_HandUpR_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb7d8 static ??__Fseq_JDG_B_HandUpR_Var_inst@seq_JDG_B_HandUpR_Var_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb830 static ??__Fseq_JDG_B_ShiftHeadShake_inst@seq_JDG_B_ShiftHeadShake_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb888 static ??__Fseq_JDG_B_NodDownUpOnce_inst@seq_JDG_B_NodDownUpOnce_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb8e0 static ??__Fseq_JDG_B_SlightHeadBobble_inst@seq_JDG_B_SlightHeadBobble_namespace@@YAXXZ
// FUNCTION: SHH360 0x832eb938 static ??__Fseq_JDG_B_ChairReposition_inst@seq_JDG_B_ChairReposition_namespace@@YAXXZ
