// SHV_Amnion_SeqAttack.cpp
#include "SHV_AmnionCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"
#include "GO.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"







short sq_idx_Amnion_HF_LArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_HF_LArmSwipe, char_script_Amnion, "Amnion_HF_LArmSwipe", sq_idx_Amnion_HF_LArmSwipe) // FUNCTION: SHH 0x10a8e470 // FUNCTION: SHH360 0x82dbcb68

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_LArmSwipe) // FUNCTION: SHH 0x10a8e4c0 // FUNCTION: SHH360 0x82db5488
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LArmSwipe";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_LArmSwipe) // FUNCTION: SHH 0x10a8e510 // FUNCTION: SHH360 0x82db54d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a8e900 // FUNCTION: SHH360 0x82db08f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontLULeg); c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a8e920 // FUNCTION: SHH360 0x82db08f8



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a8e960 // FUNCTION: SHH360 0x82db0938


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a8e990 // FUNCTION: SHH360 0x82db0948
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), c.Anim_SetSpeed(1.0f, 0); c.RemoveBoundFromWorld(c.m_HFFrontLULeg); c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a8e9b0 // FUNCTION: SHH360 0x82db0950







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(37, 50, -1), ) // FUNCTION: SHH 0x10a8ea60 // FUNCTION: SHH360 0x82db09f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a8ea80 // FUNCTION: SHH360 0x82db09f8




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(52, 74, -1), ) // FUNCTION: SHH 0x10a8eaf0 // FUNCTION: SHH360 0x82db0a60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Amnion_HF_LArmImpale_ComboEnder, 30, 20, false, 24);) // FUNCTION: SHH 0x10a8eb10 // FUNCTION: SHH360 0x82db0a68

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(76, 84, -1), ) // FUNCTION: SHH 0x10a8eb50 // FUNCTION: SHH360 0x82db0ad8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), c.AddBoundToWorld(c.m_HFFrontLULeg); c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a8eb70 // FUNCTION: SHH360 0x82db0ae0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(86, 100, -1), ) // FUNCTION: SHH 0x10a8ebb0 // FUNCTION: SHH360 0x82db0b20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(101, 101, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8ebd0 // FUNCTION: SHH360 0x82db0b28



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(102, -1, -1), ) // FUNCTION: SHH 0x10a8ecb0 // FUNCTION: SHH360 0x82db0bc8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_LArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a8ecd0 // FUNCTION: SHH360 0x82db0bd0
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 34, 34, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_LArmSwipe) // FUNCTION: SHH360 0x82dbbc00

short sq_idx_Amnion_HF_RArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmSwipe, char_script_Amnion, "Amnion_HF_RArmSwipe", sq_idx_Amnion_HF_RArmSwipe) // FUNCTION: SHH 0x10a8ed10 // FUNCTION: SHH360 0x82dbbc50

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmSwipe) // FUNCTION: SHH 0x10a8ed60 // FUNCTION: SHH360 0x82db5878
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmSwipe";
	m_speed = 0.75f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmSwipe) // FUNCTION: SHH 0x10a8edb0 // FUNCTION: SHH360 0x82db58c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a8f1a0 // FUNCTION: SHH360 0x82db0c18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontRULeg); c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a8f1c0 // FUNCTION: SHH360 0x82db0c20



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a8f200 // FUNCTION: SHH360 0x82db0c60


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 35, -1), ) // FUNCTION: SHH 0x10a8f230 // FUNCTION: SHH360 0x82db0c70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), c.Anim_SetSpeed(1.0f, 0); c.RemoveBoundFromWorld(c.m_HFFrontRULeg); c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, true);) // FUNCTION: SHH 0x10a8f250 // FUNCTION: SHH360 0x82db0c78







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(37, 50, -1), ) // FUNCTION: SHH 0x10a8f300 // FUNCTION: SHH360 0x82db0d18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightTopHand); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, false);) // FUNCTION: SHH 0x10a8f320 // FUNCTION: SHH360 0x82db0d20




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(52, 79, -1), ) // FUNCTION: SHH 0x10a8f390 // FUNCTION: SHH360 0x82db0d88
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(80, 80, 0), c.AI_Blend(c.gbCommand_WasOn(4, 10, 0, 2), sq_idx_Amnion_HF_RArmImpale_ComboEnder, 25, 20, false, 24);) // FUNCTION: SHH 0x10a8f3b0 // FUNCTION: SHH360 0x82db0d90

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(81, 84, -1), ) // FUNCTION: SHH 0x10a8f3f0 // FUNCTION: SHH360 0x82db0e00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), c.AddBoundToWorld(c.m_HFFrontRULeg); c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a8f410 // FUNCTION: SHH360 0x82db0e08


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(86, 100, -1), ) // FUNCTION: SHH 0x10a8f450 // FUNCTION: SHH360 0x82db0e48
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(101, 101, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8f470 // FUNCTION: SHH360 0x82db0e50



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(102, -1, -1), ) // FUNCTION: SHH 0x10a8f550 // FUNCTION: SHH360 0x82db0ef0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a8f570 // FUNCTION: SHH360 0x82db0ef8
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 34, 34, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmSwipe) // FUNCTION: SHH360 0x82dbbcb8

short sq_idx_Amnion_HF_AcidSpit;
SCRIPT_SEQUENCE(seq_Amnion_HF_AcidSpit, char_script_Amnion, "Amnion_HF_AcidSpit", sq_idx_Amnion_HF_AcidSpit) // FUNCTION: SHH 0x10a8f5b0 // FUNCTION: SHH360 0x82dbbd08

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_AcidSpit) // FUNCTION: SHH 0x10a8f600 // FUNCTION: SHH360 0x82db5c68
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_AcidSpit";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_AcidSpit) // FUNCTION: SHH 0x10a8f640 // FUNCTION: SHH360 0x82db5ca0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a8fb50 // FUNCTION: SHH360 0x82db0f40
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.bFirstAcidProjFired = false;) // FUNCTION: SHH 0x10a8fb70 // FUNCTION: SHH360 0x82db0f48
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.AddBoundToWorld(c.m_HFFrontLULeg); c.AddBoundToWorld(c.m_HFFrontRDLeg); c.AddBoundToWorld(c.m_HFFrontRULeg); c.bAllowAcidProjectile = false; c.FX_SendEvent(c.fxAmnHFAcidTell, PEM_UNTRIGGER); c.FX_SendEvent(c.fxAmnHFAcid, PEM_UNTRIGGER);) // FUNCTION: SHH 0x10a8fb90 // FUNCTION: SHH360 0x82db0f58










	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a8fc20 // FUNCTION: SHH360 0x82db0fd8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(0, 21, -1), ) // FUNCTION: SHH 0x10a8fc50 // FUNCTION: SHH360 0x82db0fe8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(22, 22, 0), c.FX_SpawnTransient(c.fxAmnHFAcidTell, TIDStringLiteral("IDS_FX_AMN_HF_ACIDTELL")); c.FX_AttachBone(c.fxAmnHFAcidTell, TIDStringLiteral("ambilicalUpperBase"), false, 0); c.FX_SendEvent(c.fxAmnHFAcidTell, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8fc70 // FUNCTION: SHH360 0x82db0ff0



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(23, 39, -1), ) // FUNCTION: SHH 0x10a8fd50 // FUNCTION: SHH360 0x82db1090
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.9f, 0);) // FUNCTION: SHH 0x10a8fd70 // FUNCTION: SHH360 0x82db1098

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(41, 49, -1), ) // FUNCTION: SHH 0x10a8fda0 // FUNCTION: SHH360 0x82db10b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8fdc0 // FUNCTION: SHH360 0x82db10b8



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("leftTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8fea0 // FUNCTION: SHH360 0x82db1158




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(52, 60, -1), ) // FUNCTION: SHH 0x10a8ff80 // FUNCTION: SHH360 0x82db11f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(61, 61, 0), c.bAllowAcidProjectile = true; c.rAcidSpitTimer = TGO::GetTotalElapsedGameTime(); c.FX_SpawnTransient(c.fxAmnHFAcid, TIDStringLiteral("IDS_FX_AMN_HF_ACID")); c.FX_AttachBone(c.fxAmnHFAcid, TIDStringLiteral("ambilicalUpper9"), false, 0); c.FX_SendEvent(c.fxAmnHFAcid, PEM_TRIGGER);) // FUNCTION: SHH 0x10a8ffa0 // FUNCTION: SHH360 0x82db1200





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(62, 103, -1), ) // FUNCTION: SHH 0x10a900a0 // FUNCTION: SHH360 0x82db12b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(94, 103, -1), ) // FUNCTION: SHH 0x10a900c0 // FUNCTION: SHH360 0x82db12b8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(94, 113, -1), ) // FUNCTION: SHH 0x10a900e0 // FUNCTION: SHH360 0x82db12c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(115, 115, 0), c.Anim_SetSpeed(0.4f, 0);) // FUNCTION: SHH 0x10a90100 // FUNCTION: SHH360 0x82db12c8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x10a90130 // FUNCTION: SHH360 0x82db12e0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_AcidSpit, char_script_Amnion) // FUNCTION: SHH 0x10a90150 // FUNCTION: SHH360 0x82db6138
	TVector vToTarget;
	c.AI_GetFacingToObjectByID(c.Get_PlayerID(), vToTarget);
	float fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	if (fDegsToFacing > 0.0f)
	{
		c.Melee_OfferPerfectDefense("DodgeRoll_L", 54, 54, 25);
	}
	else
	{
		c.Melee_OfferPerfectDefense("DodgeRoll_R", 54, 54, 25);
	}
	int t = c.Anim_GetTick(0);
	if (t < 40)
	{
		c.Rotate_FacePlayer(100.0f, 0, 0.0f);
	}
	else
	{
		c.CancelHoming(0);
	}
	if (t >= 29 && t <= 54 && c.Target_IsSqCat(_sqcat_perfectDefense, -1))
	{
		c.RemoveBoundFromWorld(c.m_HFFrontLDLeg);
		c.RemoveBoundFromWorld(c.m_HFFrontLULeg);
		c.RemoveBoundFromWorld(c.m_HFFrontRDLeg);
		c.RemoveBoundFromWorld(c.m_HFFrontRULeg);
	}
	float time = TGO::GetTotalElapsedGameTime();
	if (t > 61 && t < 106 && c.bAllowAcidProjectile && time > c.rAcidSpitTimer)
	{
		c.rAcidSpitTimer = time + 0.15f;
		int iProjType = 9;
		if (!c.bFirstAcidProjFired)
		{
			iProjType = 6;
			c.bFirstAcidProjFired = true;
		}
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, 0.0f, 0.0f), TProjectileInfo(0.0f, 0.0f), 0);
	}













SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_AcidSpit) // FUNCTION: SHH360 0x82dbbd70

short sq_idx_Amnion_HF_RArmImpale;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale, char_script_Amnion, "Amnion_HF_RArmImpale", sq_idx_Amnion_HF_RArmImpale) // FUNCTION: SHH 0x10a904c0 // FUNCTION: SHH360 0x82dbbdc0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale) // FUNCTION: SHH 0x10a90510 // FUNCTION: SHH360 0x82db6320
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmImpaleSlam";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale) // FUNCTION: SHH 0x10a90560 // FUNCTION: SHH360 0x82db6368
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a90a70 // FUNCTION: SHH360 0x82db12e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("AmnionHasHit"), 0);) // FUNCTION: SHH 0x10a90a90 // FUNCTION: SHH360 0x82db12f0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bHFImpaleHit = false;


		c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a90b00 // FUNCTION: SHH360 0x82db1340


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a90b40 // FUNCTION: SHH360 0x82db1358












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10a90b70 // FUNCTION: SHH360 0x82db1368
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a90b90 // FUNCTION: SHH360 0x82db1370

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(41, 44, -1), ) // FUNCTION: SHH 0x10a90bc0 // FUNCTION: SHH360 0x82db1388
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x10a90be0 // FUNCTION: SHH360 0x82db1390

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(46, 51, -1), ) // FUNCTION: SHH 0x10a90c10 // FUNCTION: SHH360 0x82db13a8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightTopHand, 2.5f, 2.5f); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, true);) // FUNCTION: SHH 0x10a90c30 // FUNCTION: SHH360 0x82db13b0






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), ) // FUNCTION: SHH 0x10a90cc0 // FUNCTION: SHH360 0x82db1430
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 0.6f, 20.0f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a90ce0 // FUNCTION: SHH360 0x82db1438





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightTopHand); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, false);) // FUNCTION: SHH 0x10a90df0 // FUNCTION: SHH360 0x82db1500




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(56, 80, -1), ) // FUNCTION: SHH 0x10a90e60 // FUNCTION: SHH360 0x82db1568

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(81, 81, 0), c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a90e80 // FUNCTION: SHH360 0x82db1570

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(82, 140, -1), ) // FUNCTION: SHH 0x10a90eb0 // FUNCTION: SHH360 0x82db1580
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(141, 141, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a90ed0 // FUNCTION: SHH360 0x82db1588




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale, char_script_Amnion, TFrameRangeCondition condition(142, -1, -1), ) // FUNCTION: SHH 0x10a90fb0 // FUNCTION: SHH360 0x82db1628
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale, char_script_Amnion) // FUNCTION: SHH 0x10a90fd0 // FUNCTION: SHH360 0x82db1630
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 36, 36, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale) // FUNCTION: SHH360 0x82dbbe28

short sq_idx_Amnion_HF_LArmImpale_ComboEnder;
SCRIPT_SEQUENCE(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, "Amnion_HF_LArmImpale_ComboEnder", sq_idx_Amnion_HF_LArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91010 // FUNCTION: SHH360 0x82dbbe78

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_LArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91060 // FUNCTION: SHH360 0x82db6800
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LStomp";
	m_speed = 0.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_LArmImpale_ComboEnder) // FUNCTION: SHH 0x10a910b0 // FUNCTION: SHH360 0x82db6848
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a915a0 // FUNCTION: SHH360 0x82db1678
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5f; c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH360 0x82db1680
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5; c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a915c0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a91600 // FUNCTION: SHH360 0x82db16c8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(0, 40, -1), ) // FUNCTION: SHH 0x10a91630 // FUNCTION: SHH360 0x82db16d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(41, 41, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a91650 // FUNCTION: SHH360 0x82db16e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(42, 45, -1), ) // FUNCTION: SHH 0x10a91680 // FUNCTION: SHH360 0x82db16f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a916a0 // FUNCTION: SHH360 0x82db1700





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a91730 // FUNCTION: SHH360 0x82db1780
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 7.5f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a91750 // FUNCTION: SHH360 0x82db1788





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), c.Anim_SetSpeed(0.25f, 0);) // FUNCTION: SHH 0x10a91860 // FUNCTION: SHH360 0x82db1850

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(51, 52, -1), ) // FUNCTION: SHH 0x10a91890 // FUNCTION: SHH360 0x82db1868
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a918b0 // FUNCTION: SHH360 0x82db1870





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(54, 58, -1), ) // FUNCTION: SHH 0x10a91930 // FUNCTION: SHH360 0x82db18e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(59, 59, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a91950 // FUNCTION: SHH360 0x82db18e8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(60, 77, -1), ) // FUNCTION: SHH 0x10a91980 // FUNCTION: SHH360 0x82db1900
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(78, 78, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a919a0 // FUNCTION: SHH360 0x82db1908



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(79, -1, -1), ) // FUNCTION: SHH 0x10a91a80 // FUNCTION: SHH360 0x82db19a8
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_LArmImpale_ComboEnder, char_script_Amnion) // FUNCTION: SHH 0x10a91aa0 // FUNCTION: SHH360 0x82db19b0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 40, 40, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_LArmImpale_ComboEnder) // FUNCTION: SHH360 0x82dbbee0

short sq_idx_Amnion_HF_RArmImpale_ComboEnder;
SCRIPT_SEQUENCE(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, "Amnion_HF_RArmImpale_ComboEnder", sq_idx_Amnion_HF_RArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91ae0 // FUNCTION: SHH360 0x82dbbf30

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_RArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91b30 // FUNCTION: SHH360 0x82db6cc8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_RArmImpaleSlam";
	m_speed = 0.4f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_RArmImpale_ComboEnder) // FUNCTION: SHH 0x10a91b80 // FUNCTION: SHH360 0x82db6d10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a92090 // FUNCTION: SHH360 0x82db19f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.ScriptOnHit(TIDString("AmnionHasHit"), 0);) // FUNCTION: SHH 0x10a920b0 // FUNCTION: SHH360 0x82db1a00


#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5f; c.bHFImpaleHit = false; c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH360 0x82db1a50
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5; c.bHFImpaleHit = false; c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a92120
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a92170 // FUNCTION: SHH360 0x82db1aa0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10a921a0 // FUNCTION: SHH360 0x82db1ab0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.5f, 0);) // FUNCTION: SHH 0x10a921c0 // FUNCTION: SHH360 0x82db1ab8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(41, 44, -1), ) // FUNCTION: SHH 0x10a921f0 // FUNCTION: SHH360 0x82db1ad0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x10a92210 // FUNCTION: SHH360 0x82db1ad8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(46, 51, -1), ) // FUNCTION: SHH 0x10a92240 // FUNCTION: SHH360 0x82db1af0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DrightTopHand, 2.5f, 2.5f); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, true);) // FUNCTION: SHH 0x10a92260 // FUNCTION: SHH360 0x82db1af8





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), ) // FUNCTION: SHH 0x10a922f0 // FUNCTION: SHH360 0x82db1b78
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("rightTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 7.5f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a92310 // FUNCTION: SHH360 0x82db1b80





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(55, 55, 0), c.Coll_EnableOffensive(c.m_capsule_DrightTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightTopHand); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightTopForearm1, false);) // FUNCTION: SHH 0x10a92420 // FUNCTION: SHH360 0x82db1c48




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(56, 80, -1), ) // FUNCTION: SHH 0x10a92490 // FUNCTION: SHH360 0x82db1cb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(81, 81, 0), c.AddBoundToWorld(c.m_HFFrontRDLeg);) // FUNCTION: SHH 0x10a924b0 // FUNCTION: SHH360 0x82db1cb8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(82, 140, -1), ) // FUNCTION: SHH 0x10a924e0 // FUNCTION: SHH360 0x82db1cc8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(141, 141, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a92500 // FUNCTION: SHH360 0x82db1cd0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion, TFrameRangeCondition condition(142, -1, -1), ) // FUNCTION: SHH 0x10a925e0 // FUNCTION: SHH360 0x82db1d70
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_RArmImpale_ComboEnder, char_script_Amnion) // FUNCTION: SHH 0x10a92600 // FUNCTION: SHH360 0x82db1d78
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 36, 36, 19);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_RArmImpale_ComboEnder) // FUNCTION: SHH360 0x82dbbf98

short sq_idx_Amnion_HF_GroundAttack;
SCRIPT_SEQUENCE(seq_Amnion_HF_GroundAttack, char_script_Amnion, "Amnion_HF_GroundAttack", sq_idx_Amnion_HF_GroundAttack) // FUNCTION: SHH 0x10a92640 // FUNCTION: SHH360 0x82dbbfe8

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_GroundAttack) // FUNCTION: SHH 0x10a92690 // FUNCTION: SHH360 0x82db71a8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LStomp";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_GroundAttack) // FUNCTION: SHH 0x10a926e0 // FUNCTION: SHH360 0x82db71f0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a92990 // FUNCTION: SHH360 0x82db1dc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a929b0 // FUNCTION: SHH360 0x82db1dc8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.Target_IsSqCat(_sqcat_reaction, -1)) { c.Blend(sq_idx_Amnion_HF_Taunt, 0, 10, false); } else { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10a929e0 // FUNCTION: SHH360 0x82db1dd8









	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a92a30 // FUNCTION: SHH360 0x82db1e58
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a92a50 // FUNCTION: SHH360 0x82db1e60





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a92ae0 // FUNCTION: SHH360 0x82db1ee0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 10.0f, 100.0f, 0.15f);) // FUNCTION: SHH 0x10a92b00 // FUNCTION: SHH360 0x82db1ee8





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a92c10 // FUNCTION: SHH360 0x82db1fb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a92c30 // FUNCTION: SHH360 0x82db1fb8





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundAttack, char_script_Amnion, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x10a92cb0 // FUNCTION: SHH360 0x82db2028
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_GroundAttack, char_script_Amnion) // FUNCTION: SHH 0x10a92cd0 // FUNCTION: SHH360 0x82db2030
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 40, 40, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_GroundAttack) // FUNCTION: SHH360 0x82dbc050

short sq_idx_Amnion_HF_GroundPoundStarter;
SCRIPT_SEQUENCE(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, "Amnion_HF_GroundPoundStarter", sq_idx_Amnion_HF_GroundPoundStarter) // FUNCTION: SHH 0x10a92d10 // FUNCTION: SHH360 0x82dbc0a0

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_GroundPoundStarter) // FUNCTION: SHH 0x10a92d60 // FUNCTION: SHH360 0x82db7470
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_LStomp";
	m_speed = 0.85f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_GroundPoundStarter) // FUNCTION: SHH 0x10a92db0 // FUNCTION: SHH360 0x82db74b8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a93120 // FUNCTION: SHH360 0x82db2078
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a93140 // FUNCTION: SHH360 0x82db2080


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.ClearImmunity(0);

		c.AddBoundToWorld(c.m_HFFrontLDLeg);) // FUNCTION: SHH 0x10a93180 // FUNCTION: SHH360 0x82db20a8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Amnion_HF_RArmImpale, 0, 10, false);) // FUNCTION: SHH 0x10a931c0 // FUNCTION: SHH360 0x82db20e8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(0, 45, -1), ) // FUNCTION: SHH 0x10a931f0 // FUNCTION: SHH360 0x82db2108
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftTopHand, 1.5f, 1.5f); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, true);) // FUNCTION: SHH 0x10a93210 // FUNCTION: SHH360 0x82db2110





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a932a0 // FUNCTION: SHH360 0x82db2190
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_ARMIMPALE_IMPACT")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftTopHand_pullerMainEnd"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 10.0f, 100.0f, 0.2f);) // FUNCTION: SHH 0x10a932c0 // FUNCTION: SHH360 0x82db2198





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(50, 52, -1), ) // FUNCTION: SHH 0x10a933d0 // FUNCTION: SHH360 0x82db2260
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.AddBoundToWorld(c.m_HFFrontLDLeg); c.Coll_EnableOffensive(c.m_capsule_DleftTopHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftTopHand); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftTopForearm1, false);) // FUNCTION: SHH 0x10a933f0 // FUNCTION: SHH360 0x82db2268





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(54, 78, -1), ) // FUNCTION: SHH 0x10a93470 // FUNCTION: SHH360 0x82db22d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(79, 79, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("leftTopHandEnd"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a93490 // FUNCTION: SHH360 0x82db22e0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion, TFrameRangeCondition condition(80, -1, -1), ) // FUNCTION: SHH 0x10a93570 // FUNCTION: SHH360 0x82db2380
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_GroundPoundStarter, char_script_Amnion) // FUNCTION: SHH 0x10a93590 // FUNCTION: SHH360 0x82db2388
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 40, 40, 20);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_GroundPoundStarter) // FUNCTION: SHH360 0x82dbc108

short sq_idx_Amnion_HF_ClearOut;
SCRIPT_SEQUENCE(seq_Amnion_HF_ClearOut, char_script_Amnion, "Amnion_HF_ClearOut", sq_idx_Amnion_HF_ClearOut) // FUNCTION: SHH 0x10a935d0 // FUNCTION: SHH360 0x82dbc158

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_ClearOut) // FUNCTION: SHH 0x10a93620 // FUNCTION: SHH360 0x82db77e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_JumpClearOut";
	m_speed = 0.8f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_ClearOut) // FUNCTION: SHH 0x10a93680 // FUNCTION: SHH360 0x82db7830
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a93b30 // FUNCTION: SHH360 0x82db23d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 1.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a93b50 // FUNCTION: SHH360 0x82db23d8



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a93b90 // FUNCTION: SHH360 0x82db2400



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a93bb0 // FUNCTION: SHH360 0x82db2410


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10a93be0 // FUNCTION: SHH360 0x82db2420





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0), c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a93c00 // FUNCTION: SHH360 0x82db2428

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(55, 57, -1), ) // FUNCTION: SHH 0x10a93c30 // FUNCTION: SHH360 0x82db2440
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0), c.RemoveCombatBoundFromWorld();) // FUNCTION: SHH 0x10a93c50 // FUNCTION: SHH360 0x82db2448

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(58, 60, -1), ) // FUNCTION: SHH 0x10a93c70 // FUNCTION: SHH360 0x82db2450
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(61, 61, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_DUST_HUMAN_DODGE_ROLL")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("origin"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER);) // FUNCTION: SHH 0x10a93c90 // FUNCTION: SHH360 0x82db2458



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(62, 98, -1), ) // FUNCTION: SHH 0x10a93d70 // FUNCTION: SHH360 0x82db24f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(99, 99, 0), c.RemoveBoundFromWorld(c.m_HFFrontLDLeg); c.RemoveBoundFromWorld(c.m_HFFrontRDLeg); c.RemoveBoundFromWorld(c.m_HFMidLDLeg); c.RemoveBoundFromWorld(c.m_HFMidRDLeg); c.RemoveBoundFromWorld(c.m_HFBackLDLeg); c.RemoveBoundFromWorld(c.m_HFBackRDLeg); c.Coll_EnableOffensive(c.m_capsule_DupperChair, true); c.Coll_CapsuleScale(c.m_capsule_DupperChair, 6.0f, 6.0f);) // FUNCTION: SHH 0x10a93d90 // FUNCTION: SHH360 0x82db2500









	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(100, 101, -1), ) // FUNCTION: SHH 0x10a93e50 // FUNCTION: SHH360 0x82db2598
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(102, 102, 0), c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_BODYLANDIMPACT")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("origin"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER); c.FX_ScreenShake(0, 1.0f, 20.0f, 150.0f, 0.1f); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftBottomHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightBottomHandEnd"));) // FUNCTION: SHH 0x10a93e70 // FUNCTION: SHH360 0x82db25a0













	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(103, 119, -1), ) // FUNCTION: SHH 0x10a944d0 // FUNCTION: SHH360 0x82db2910
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(120, 120, 0), c.AddCombatBoundToWorld(); c.AddBoundToWorld(c.m_HFFrontLDLeg); c.AddBoundToWorld(c.m_HFFrontRDLeg); c.AddBoundToWorld(c.m_HFMidLDLeg); c.AddBoundToWorld(c.m_HFMidRDLeg); c.AddBoundToWorld(c.m_HFBackLDLeg); c.AddBoundToWorld(c.m_HFBackRDLeg); c.Coll_EnableOffensive(c.m_capsule_DupperChair, false); c.Coll_CapsuleScaleReset(c.m_capsule_DupperChair); c.Anim_SetSpeed(1.0f, 0);) // FUNCTION: SHH 0x10a944f0 // FUNCTION: SHH360 0x82db2918












	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOut, char_script_Amnion, TFrameRangeCondition condition(121, 155, -1), ) // FUNCTION: SHH 0x10a945b0 // FUNCTION: SHH360 0x82db29c0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_ClearOut, char_script_Amnion) // FUNCTION: SHH 0x10a945d0 // FUNCTION: SHH360 0x82db29c8
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 80, 80, 35);
































SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_ClearOut) // FUNCTION: SHH360 0x82dbc1c0

short sq_idx_Amnion_HF_ClearOutFake;
SCRIPT_SEQUENCE(seq_Amnion_HF_ClearOutFake, char_script_Amnion, "Amnion_HF_ClearOutFake", sq_idx_Amnion_HF_ClearOutFake) // FUNCTION: SHH 0x10a94610 // FUNCTION: SHH360 0x82dbc210

SCRIPT_SEQUENCE_INIT(seq_Amnion_HF_ClearOutFake) // FUNCTION: SHH 0x10a94660 // FUNCTION: SHH360 0x82db7c80
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_HF_JumpClearOut";
	m_speed = 1.2f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_HF_ClearOutFake) // FUNCTION: SHH 0x10a946a0 // FUNCTION: SHH360 0x82db7cb8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a94780 // FUNCTION: SHH360 0x82db2a10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(99, 0.0f, 0.0f, 0, false, 0x20000000); c.bDisallowCombatCam = true;) // FUNCTION: SHH 0x10a947a0 // FUNCTION: SHH360 0x82db2a18



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0); c.bDisallowCombatCam = false;) // FUNCTION: SHH 0x10a947e0 // FUNCTION: SHH360 0x82db2a68



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a94810 // FUNCTION: SHH360 0x82db2aa0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_HF_ClearOutFake, char_script_Amnion, TFrameRangeCondition condition(45, 0, -1), ) // FUNCTION: SHH 0x10a94840 // FUNCTION: SHH360 0x82db2ab0
SCRIPT_SEQUENCE_TICK(seq_Amnion_HF_ClearOutFake, char_script_Amnion) // FUNCTION: SHH 0x10a94860 // FUNCTION: SHH360 0x82db2ab8
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 45, 45, 45);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_HF_ClearOutFake) // FUNCTION: SHH360 0x82dbc278




short sq_idx_Amnion_BF_LArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_BF_LArmSwipe, char_script_Amnion, "Amnion_BF_LArmSwipe", sq_idx_Amnion_BF_LArmSwipe) // FUNCTION: SHH 0x10a948a0 // FUNCTION: SHH360 0x82dbc2c8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LArmSwipe) // FUNCTION: SHH 0x10a948f0 // FUNCTION: SHH360 0x82db7db0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_LArmSwipe";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LArmSwipe) // FUNCTION: SHH 0x10a94950 // FUNCTION: SHH360 0x82db7e00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a94dc0 // FUNCTION: SHH360 0x82db2b00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a94de0 // FUNCTION: SHH360 0x82db2b08


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a94e10 // FUNCTION: SHH360 0x82db2b18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(19, 19, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a94e30 // FUNCTION: SHH360 0x82db2b20

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(20, 31, -1), ) // FUNCTION: SHH 0x10a94f20 // FUNCTION: SHH360 0x82db2bb0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(32, 32, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, true); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a94f40 // FUNCTION: SHH360 0x82db2bb8







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(33, 46, -1), ) // FUNCTION: SHH 0x10a95080 // FUNCTION: SHH360 0x82db2c90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(47, 47, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a950a0 // FUNCTION: SHH360 0x82db2c98

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(48, 52, -1), ) // FUNCTION: SHH 0x10a95190 // FUNCTION: SHH360 0x82db2d28
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, false); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rleftTopHandEnd"));) // FUNCTION: SHH 0x10a951b0 // FUNCTION: SHH360 0x82db2d30





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(54, 57, -1), ) // FUNCTION: SHH 0x10a952e0 // FUNCTION: SHH360 0x82db2df0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0),
		c.AI_Blend(true, sq_idx_Amnion_BF_LBackHand, 0, 0, false, 24);
		c.AI_Blend(true, sq_idx_Amnion_BF_LBackHandTurn, 0, 0, false, 24);) // FUNCTION: SHH 0x10a95300 // FUNCTION: SHH360 0x82db2df8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(59, 86, -1), ) // FUNCTION: SHH 0x10a95350 // FUNCTION: SHH360 0x82db2e68
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a95370 // FUNCTION: SHH360 0x82db2e70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSwipe, char_script_Amnion, TFrameRangeCondition condition(88, -1, -1), ) // FUNCTION: SHH 0x10a95460 // FUNCTION: SHH360 0x82db2f00
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a95480 // FUNCTION: SHH360 0x82db2f08
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 29, 29, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LArmSwipe) // FUNCTION: SHH360 0x82dbc330

short sq_idx_Amnion_BF_RArmSwipe;
SCRIPT_SEQUENCE(seq_Amnion_BF_RArmSwipe, char_script_Amnion, "Amnion_BF_RArmSwipe", sq_idx_Amnion_BF_RArmSwipe) // FUNCTION: SHH 0x10a954c0 // FUNCTION: SHH360 0x82dbc380

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RArmSwipe) // FUNCTION: SHH 0x10a95510 // FUNCTION: SHH360 0x82db8220
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_RArmSwipe";
	m_speed = 0.7f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RArmSwipe) // FUNCTION: SHH 0x10a95570 // FUNCTION: SHH360 0x82db8270
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a95a90 // FUNCTION: SHH360 0x82db2f50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a95ab0 // FUNCTION: SHH360 0x82db2f58


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a95ae0 // FUNCTION: SHH360 0x82db2f68
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(19, 19, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a95b00 // FUNCTION: SHH360 0x82db2f70

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(20, 30, -1), ) // FUNCTION: SHH 0x10a95bf0 // FUNCTION: SHH360 0x82db3000
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a95c10 // FUNCTION: SHH360 0x82db3008

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(32, 32, 0), c.Anim_SetSpeed(1.0f, 0); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a95d00 // FUNCTION: SHH360 0x82db3098






	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(33, 40, -1), ) // FUNCTION: SHH 0x10a95d90 // FUNCTION: SHH360 0x82db3120
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(41, 41, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a95db0 // FUNCTION: SHH360 0x82db3128

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(42, 50, -1), ) // FUNCTION: SHH 0x10a95ea0 // FUNCTION: SHH360 0x82db31b8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(51, 51, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a95ec0 // FUNCTION: SHH360 0x82db31c0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), ) // FUNCTION: SHH 0x10a95fb0 // FUNCTION: SHH360 0x82db3250
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(53, 53, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a95fd0 // FUNCTION: SHH360 0x82db3258




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(54, 54, 0),
		c.AI_Blend(true, sq_idx_Amnion_BF_RBackHand, 0, 0, false, 24);
		c.AI_Blend(true, sq_idx_Amnion_BF_RBackHandTurn, 0, 0, false, 24);) // FUNCTION: SHH 0x10a96040 // FUNCTION: SHH360 0x82db32c0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(55, 84, -1), ) // FUNCTION: SHH 0x10a96090 // FUNCTION: SHH360 0x82db3330
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(85, 85, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a960b0 // FUNCTION: SHH360 0x82db3338

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSwipe, char_script_Amnion, TFrameRangeCondition condition(86, -1, -1), ) // FUNCTION: SHH 0x10a961a0 // FUNCTION: SHH360 0x82db33c8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RArmSwipe, char_script_Amnion) // FUNCTION: SHH 0x10a961c0 // FUNCTION: SHH360 0x82db33d0
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 29, 29, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RArmSwipe) // FUNCTION: SHH360 0x82dbc3e8

short sq_idx_Amnion_BF_LBackHand;
SCRIPT_SEQUENCE(seq_Amnion_BF_LBackHand, char_script_Amnion, "Amnion_BF_LBackHand", sq_idx_Amnion_BF_LBackHand) // FUNCTION: SHH 0x10a96200 // FUNCTION: SHH360 0x82dbc438

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LBackHand) // FUNCTION: SHH 0x10a96250 // FUNCTION: SHH360 0x82db8720
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandL";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LBackHand) // FUNCTION: SHH 0x10a962a0 // FUNCTION: SHH360 0x82db8768
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a96790 // FUNCTION: SHH360 0x82db3418
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5f;) // FUNCTION: SHH360 0x82db3420
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a967b0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a967e0 // FUNCTION: SHH360 0x82db3460
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a96810 // FUNCTION: SHH360 0x82db3470
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a96830 // FUNCTION: SHH360 0x82db3478




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(34, 37, -1), ) // FUNCTION: SHH 0x10a968b0 // FUNCTION: SHH360 0x82db34e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(38, 38, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a968d0 // FUNCTION: SHH360 0x82db34f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(39, 44, -1), ) // FUNCTION: SHH 0x10a969c0 // FUNCTION: SHH360 0x82db3580
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand);) // FUNCTION: SHH 0x10a969e0 // FUNCTION: SHH360 0x82db3588




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a96a50 // FUNCTION: SHH360 0x82db35f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(47, 69, -1), ) // FUNCTION: SHH 0x10a96b40 // FUNCTION: SHH360 0x82db3680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a96b60 // FUNCTION: SHH360 0x82db3688

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(71, 74, -1), ) // FUNCTION: SHH 0x10a96b90 // FUNCTION: SHH360 0x82db36a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a96bb0 // FUNCTION: SHH360 0x82db36a8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(76, 98, -1), ) // FUNCTION: SHH 0x10a96ca0 // FUNCTION: SHH360 0x82db3738
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(99, 99, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a96cc0 // FUNCTION: SHH360 0x82db3740

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHand, char_script_Amnion, TFrameRangeCondition condition(100, -1, -1), ) // FUNCTION: SHH 0x10a96db0 // FUNCTION: SHH360 0x82db37d0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LBackHand, char_script_Amnion) // FUNCTION: SHH 0x10a96dd0 // FUNCTION: SHH360 0x82db37d8
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 30, 30, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LBackHand) // FUNCTION: SHH360 0x82dbc4a0

short sq_idx_Amnion_BF_LBackHandTurn;
SCRIPT_SEQUENCE(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, "Amnion_BF_LBackHandTurn", sq_idx_Amnion_BF_LBackHandTurn) // FUNCTION: SHH 0x10a96e10 // FUNCTION: SHH360 0x82dbc4f0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LBackHandTurn) // FUNCTION: SHH 0x10a96e60 // FUNCTION: SHH360 0x82db8be8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_leftAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandLTurn";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LBackHandTurn) // FUNCTION: SHH 0x10a96eb0 // FUNCTION: SHH360 0x82db8c30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a975e0 // FUNCTION: SHH360 0x82db3820
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5f;) // FUNCTION: SHH360 0x82db3828
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a97600
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a97630 // FUNCTION: SHH360 0x82db3868
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(0, 30, -1), ) // FUNCTION: SHH 0x10a97660 // FUNCTION: SHH360 0x82db3878
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a97680 // FUNCTION: SHH360 0x82db3880

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(32, 33, -1), ) // FUNCTION: SHH 0x10a97770 // FUNCTION: SHH360 0x82db3910
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(34, 34, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a97790 // FUNCTION: SHH360 0x82db3918




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(35, 36, -1), ) // FUNCTION: SHH 0x10a97810 // FUNCTION: SHH360 0x82db3988
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(37, 37, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a97830 // FUNCTION: SHH360 0x82db3990

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(38, 41, -1), ) // FUNCTION: SHH 0x10a97920 // FUNCTION: SHH360 0x82db3a20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand);) // FUNCTION: SHH 0x10a97940 // FUNCTION: SHH360 0x82db3a28




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(43, 45, -1), ) // FUNCTION: SHH 0x10a979b0 // FUNCTION: SHH360 0x82db3a90
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a979d0 // FUNCTION: SHH360 0x82db3a98

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(47, 49, -1), ) // FUNCTION: SHH 0x10a97ac0 // FUNCTION: SHH360 0x82db3b28
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a97ae0 // FUNCTION: SHH360 0x82db3b30

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(51, 55, -1), ) // FUNCTION: SHH 0x10a97bd0 // FUNCTION: SHH360 0x82db3bc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(56, 56, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a97bf0 // FUNCTION: SHH360 0x82db3bc8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(57, 64, -1), ) // FUNCTION: SHH 0x10a97ce0 // FUNCTION: SHH360 0x82db3c58
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a97d00 // FUNCTION: SHH360 0x82db3c60

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(66, 66, 0), ) // FUNCTION: SHH 0x10a97d30 // FUNCTION: SHH360 0x82db3c78
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(67, 67, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a97d50 // FUNCTION: SHH360 0x82db3c80

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(68, 79, -1), ) // FUNCTION: SHH 0x10a97e40 // FUNCTION: SHH360 0x82db3d10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(80, 80, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a97e60 // FUNCTION: SHH360 0x82db3d18

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(81, -1, -1), ) // FUNCTION: SHH 0x10a97f50 // FUNCTION: SHH360 0x82db3da8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LBackHandTurn, char_script_Amnion) // FUNCTION: SHH 0x10a97f70 // FUNCTION: SHH360 0x82db3db0
	const int iTick = c.Anim_GetTick(0);
	if (iTick > 57)
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	else if (iTick > 90)
		c.CancelHoming(0);
	c.Melee_OfferPerfectDefense("Dodge_L_Amn", 31, 31, 17);








SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LBackHandTurn) // FUNCTION: SHH360 0x82dbc558

short sq_idx_Amnion_BF_RBackHand;
SCRIPT_SEQUENCE(seq_Amnion_BF_RBackHand, char_script_Amnion, "Amnion_BF_RBackHand", sq_idx_Amnion_BF_RBackHand) // FUNCTION: SHH 0x10a97ff0 // FUNCTION: SHH360 0x82dbc5a8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RBackHand) // FUNCTION: SHH 0x10a98040 // FUNCTION: SHH360 0x82db92b8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandR";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RBackHand) // FUNCTION: SHH 0x10a98090 // FUNCTION: SHH360 0x82db9300
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a98620 // FUNCTION: SHH360 0x82db3e40
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5f;) // FUNCTION: SHH360 0x82db3e48
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a98640
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a98670 // FUNCTION: SHH360 0x82db3e88
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(0, 32, -1), ) // FUNCTION: SHH 0x10a986a0 // FUNCTION: SHH360 0x82db3e98
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(33, 33, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a986c0 // FUNCTION: SHH360 0x82db3ea0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(34, 40, -1), ) // FUNCTION: SHH 0x10a98740 // FUNCTION: SHH360 0x82db3f10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(41, 41, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a98760 // FUNCTION: SHH360 0x82db3f18

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(42, 44, -1), ) // FUNCTION: SHH 0x10a98850 // FUNCTION: SHH360 0x82db3fa8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a98870 // FUNCTION: SHH360 0x82db3fb0




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(46, 46, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a988e0 // FUNCTION: SHH360 0x82db4018

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(47, 48, -1), ) // FUNCTION: SHH 0x10a989d0 // FUNCTION: SHH360 0x82db40a8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a989f0 // FUNCTION: SHH360 0x82db40b0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(50, 69, -1), ) // FUNCTION: SHH 0x10a98ae0 // FUNCTION: SHH360 0x82db4140
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(70, 70, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a98b00 // FUNCTION: SHH360 0x82db4148

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(71, 74, -1), ) // FUNCTION: SHH 0x10a98b30 // FUNCTION: SHH360 0x82db4160
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(75, 75, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a98b50 // FUNCTION: SHH360 0x82db4168

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(76, 90, -1), ) // FUNCTION: SHH 0x10a98c40 // FUNCTION: SHH360 0x82db41f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(91, 91, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a98c60 // FUNCTION: SHH360 0x82db4200

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHand, char_script_Amnion, TFrameRangeCondition condition(92, -1, -1), ) // FUNCTION: SHH 0x10a98d50 // FUNCTION: SHH360 0x82db4290
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RBackHand, char_script_Amnion) // FUNCTION: SHH 0x10a98d70 // FUNCTION: SHH360 0x82db4298
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 30, 30, 21);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RBackHand) // FUNCTION: SHH360 0x82dbc610

short sq_idx_Amnion_BF_RBackHandTurn;
SCRIPT_SEQUENCE(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, "Amnion_BF_RBackHandTurn", sq_idx_Amnion_BF_RBackHandTurn) // FUNCTION: SHH 0x10a98db0 // FUNCTION: SHH360 0x82dbc660

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RBackHandTurn) // FUNCTION: SHH 0x10a98e00 // FUNCTION: SHH360 0x82db9818
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_rightAttack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_BackHandRTurn";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RBackHandTurn) // FUNCTION: SHH 0x10a98e50 // FUNCTION: SHH360 0x82db9860
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a99430 // FUNCTION: SHH360 0x82db42e0
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5f;) // FUNCTION: SHH360 0x82db42e8
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.rAttackTimer = TGO::GetTotalElapsedGameTime() + 1.5;) // FUNCTION: SHH 0x10a99450
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a99480 // FUNCTION: SHH360 0x82db4328
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(0, 29, -1), ) // FUNCTION: SHH 0x10a994b0 // FUNCTION: SHH360 0x82db4338
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightTopHandEnd"));) // FUNCTION: SHH 0x10a994d0 // FUNCTION: SHH360 0x82db4340

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), ) // FUNCTION: SHH 0x10a995c0 // FUNCTION: SHH360 0x82db43d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(32, 32, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, true); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 2.0f, 2.0f);) // FUNCTION: SHH 0x10a995e0 // FUNCTION: SHH360 0x82db43d8




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(33, 35, -1), ) // FUNCTION: SHH 0x10a99660 // FUNCTION: SHH360 0x82db4448
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(36, 36, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a99680 // FUNCTION: SHH360 0x82db4450

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(37, 41, -1), ) // FUNCTION: SHH 0x10a99770 // FUNCTION: SHH360 0x82db44e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm1, false); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a99790 // FUNCTION: SHH360 0x82db44e8




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(43, 48, -1), ) // FUNCTION: SHH 0x10a99800 // FUNCTION: SHH360 0x82db4550
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a99820 // FUNCTION: SHH360 0x82db4558

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(50, 56, -1), ) // FUNCTION: SHH 0x10a99910 // FUNCTION: SHH360 0x82db45e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(57, 57, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftTopHandEnd"));) // FUNCTION: SHH 0x10a99930 // FUNCTION: SHH360 0x82db45f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(58, 64, -1), ) // FUNCTION: SHH 0x10a99a20 // FUNCTION: SHH360 0x82db4680
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(65, 65, 0), c.Anim_SetSpeed(0.7f, 0);) // FUNCTION: SHH 0x10a99a40 // FUNCTION: SHH360 0x82db4688

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(66, 75, -1), ) // FUNCTION: SHH 0x10a99a70 // FUNCTION: SHH360 0x82db46a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(77, 77, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a99a90 // FUNCTION: SHH360 0x82db46a8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RBackHandTurn, char_script_Amnion, TFrameRangeCondition condition(78, -1, -1), ) // FUNCTION: SHH 0x10a99b80 // FUNCTION: SHH360 0x82db4738
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RBackHandTurn, char_script_Amnion) // FUNCTION: SHH 0x10a99ba0 // FUNCTION: SHH360 0x82db4740
	const int iTick = c.Anim_GetTick(0);
	if (iTick > 57)
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	else if (iTick > 90)
		c.CancelHoming(0);
	c.Melee_OfferPerfectDefense("Dodge_R_Amn", 29, 29, 17);








SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RBackHandTurn) // FUNCTION: SHH360 0x82dbc6c8

short sq_idx_Amnion_BF_LArmSnap;
SCRIPT_SEQUENCE(seq_Amnion_BF_LArmSnap, char_script_Amnion, "Amnion_BF_LArmSnap", sq_idx_Amnion_BF_LArmSnap) // FUNCTION: SHH 0x10a99c20 // FUNCTION: SHH360 0x82dbc718

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_LArmSnap) // FUNCTION: SHH 0x10a99c70 // FUNCTION: SHH360 0x82db9dc0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_LSnap";
	m_speed = 0.35f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_LArmSnap) // FUNCTION: SHH 0x10a99cc0 // FUNCTION: SHH360 0x82db9e00
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9a090 // FUNCTION: SHH360 0x82db47d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9a0b0 // FUNCTION: SHH360 0x82db47d8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10a9a0e0 // FUNCTION: SHH360 0x82db47e8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(11, 11, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10a9a100 // FUNCTION: SHH360 0x82db47f0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(12, 16, -1), ) // FUNCTION: SHH 0x10a9a130 // FUNCTION: SHH360 0x82db4808
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(17, 17, 0), c.Anim_SetSpeed(0.8f, 0); c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, true); GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a9a150 // FUNCTION: SHH360 0x82db4810





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(18, 30, -1), ) // FUNCTION: SHH 0x10a9a280 // FUNCTION: SHH360 0x82db48d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DleftBottomForearm2, false);) // FUNCTION: SHH 0x10a9a2a0 // FUNCTION: SHH360 0x82db48e0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(32, 41, -1), ) // FUNCTION: SHH 0x10a9a2e0 // FUNCTION: SHH360 0x82db4928
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Amnion_BF_RArmSnap, 0, 10, false, 24);) // FUNCTION: SHH 0x10a9a300 // FUNCTION: SHH360 0x82db4930



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(43, 49, -1), ) // FUNCTION: SHH 0x10a9a340 // FUNCTION: SHH360 0x82db49a0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(50, 50, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("leftCenterHandEnd"));) // FUNCTION: SHH 0x10a9a360 // FUNCTION: SHH360 0x82db49a8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_LArmSnap, char_script_Amnion, TFrameRangeCondition condition(51, -1, -1), ) // FUNCTION: SHH 0x10a9a450 // FUNCTION: SHH360 0x82db4a38
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_LArmSnap, char_script_Amnion) // FUNCTION: SHH 0x10a9a470 // FUNCTION: SHH360 0x82db4a40
	c.Melee_OfferPerfectDefense("Dodge_LR_Amn", 15, 15, 14);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_LArmSnap) // FUNCTION: SHH360 0x82dbc780

short sq_idx_Amnion_BF_RArmSnap;
SCRIPT_SEQUENCE(seq_Amnion_BF_RArmSnap, char_script_Amnion, "Amnion_BF_RArmSnap", sq_idx_Amnion_BF_RArmSnap) // FUNCTION: SHH 0x10a9a4b0 // FUNCTION: SHH360 0x82dbc7d0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_RArmSnap) // FUNCTION: SHH 0x10a9a500 // FUNCTION: SHH360 0x82dba190
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_RSnap";
	m_speed = 0.35f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_RArmSnap) // FUNCTION: SHH 0x10a9a550 // FUNCTION: SHH360 0x82dba1d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9a9c0 // FUNCTION: SHH360 0x82db4a88
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9a9e0 // FUNCTION: SHH360 0x82db4a90


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(0, 10, -1), ) // FUNCTION: SHH 0x10a9aa10 // FUNCTION: SHH360 0x82db4aa0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(11, 11, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10a9aa30 // FUNCTION: SHH360 0x82db4aa8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(12, 16, -1), ) // FUNCTION: SHH 0x10a9aa60 // FUNCTION: SHH360 0x82db4ac0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(17, 17, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, true);) // FUNCTION: SHH 0x10a9aa80 // FUNCTION: SHH360 0x82db4ac8


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(18, 19, -1), ) // FUNCTION: SHH 0x10a9aac0 // FUNCTION: SHH360 0x82db4b10
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(20, 20, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a9aae0 // FUNCTION: SHH360 0x82db4b18

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(21, 30, -1), ) // FUNCTION: SHH 0x10a9abd0 // FUNCTION: SHH360 0x82db4ba8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(31, 31, 0), c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomForearm2, false);) // FUNCTION: SHH 0x10a9abf0 // FUNCTION: SHH360 0x82db4bb0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(32, 41, -1), ) // FUNCTION: SHH 0x10a9ac30 // FUNCTION: SHH360 0x82db4bf8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(42, 42, 0), c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Amnion_BF_LArmSnap, 0, 10, false, 24);) // FUNCTION: SHH 0x10a9ac50 // FUNCTION: SHH360 0x82db4c00



	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(43, 51, -1), ) // FUNCTION: SHH 0x10a9ac90 // FUNCTION: SHH360 0x82db4c70
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(52, 52, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0, TIDStringLiteral("FootStepSpark"), TIDStringLiteral("rightCenterHandEnd"));) // FUNCTION: SHH 0x10a9acb0 // FUNCTION: SHH360 0x82db4c78

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_RArmSnap, char_script_Amnion, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x10a9ada0 // FUNCTION: SHH360 0x82db4d08
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_RArmSnap, char_script_Amnion) // FUNCTION: SHH 0x10a9adc0 // FUNCTION: SHH360 0x82db4d10
	c.Melee_OfferPerfectDefense("Dodge_LR_Amn", 15, 15, 14);

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_RArmSnap) // FUNCTION: SHH360 0x82dbc838

short sq_idx_Amnion_BF_AcidSpit;
SCRIPT_SEQUENCE(seq_Amnion_BF_AcidSpit, char_script_Amnion, "Amnion_BF_AcidSpit", sq_idx_Amnion_BF_AcidSpit) // FUNCTION: SHH 0x10a9ae00 // FUNCTION: SHH360 0x82dbc888

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_AcidSpit) // FUNCTION: SHH 0x10a9ae50 // FUNCTION: SHH360 0x82dba5f0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_ceiling);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_AcidSpit";
	m_speed = 0.4f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_AcidSpit) // FUNCTION: SHH 0x10a9aea0 // FUNCTION: SHH360 0x82dba638
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9b3b0 // FUNCTION: SHH360 0x82db4d58
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.bFirstAcidProjFired = false;
		c.AddBoundToWorld(c.m_OriginBound);

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);) // FUNCTION: SHH 0x10a9b3d0 // FUNCTION: SHH360 0x82db4d60
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit),
		c.bAllowAcidProjectile = false;
		c.RemoveBoundFromWorld(c.m_OriginBound);

		c.ClearImmunity(0);) // FUNCTION: SHH 0x10a9b430 // FUNCTION: SHH360 0x82db4dc0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9b470 // FUNCTION: SHH360 0x82db4e08


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(0, 18, -1), ) // FUNCTION: SHH 0x10a9b4a0 // FUNCTION: SHH360 0x82db4e18
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(19, 19, 0), c.RemoveCombatBoundFromWorld();) // FUNCTION: SHH 0x10a9b4c0 // FUNCTION: SHH360 0x82db4e20

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(20, 29, -1), ) // FUNCTION: SHH 0x10a9b4e0 // FUNCTION: SHH360 0x82db4e28
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(30, 30, 0), c.Anim_SetSpeed(0.5f, 0); c.FX_SpawnTransient(c.fxAmnHFAcid, TIDStringLiteral("IDS_FX_AMN_BF_ACID")); c.FX_AttachBone(c.fxAmnHFAcid, TIDStringLiteral("ambilicalUpper9"), false, 0); c.FX_SendEvent(c.fxAmnHFAcid, PEM_TRIGGER);) // FUNCTION: SHH 0x10a9b500 // FUNCTION: SHH360 0x82db4e30





	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(31, 55, -1), ) // FUNCTION: SHH 0x10a9b5f0 // FUNCTION: SHH360 0x82db4ee0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(45, 47, -1), ) // FUNCTION: SHH 0x10a9b610 // FUNCTION: SHH360 0x82db4ee8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), c.bAllowAcidProjectile = true; c.rAcidSpitTimer = TGO::GetTotalElapsedGameTime();) // FUNCTION: SHH 0x10a9b630 // FUNCTION: SHH360 0x82db4ef0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(49, 55, -1), ) // FUNCTION: SHH 0x10a9b660 // FUNCTION: SHH360 0x82db4f28
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(45, 55, -1), ) // FUNCTION: SHH 0x10a9b680 // FUNCTION: SHH360 0x82db4f30
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(45, 57, -1), ) // FUNCTION: SHH 0x10a9b6a0 // FUNCTION: SHH360 0x82db4f38
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(58, 58, 0), c.AddCombatBoundToWorld();) // FUNCTION: SHH 0x10a9b6c0 // FUNCTION: SHH360 0x82db4f40

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(59, 67, -1), ) // FUNCTION: SHH 0x10a9b6e0 // FUNCTION: SHH360 0x82db4f48
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(68, 68, 0),
		c.CurSequence_SetCategory(41, false, -1);
		c.CurSequence_SetCategory(65, true, -1);) // FUNCTION: SHH 0x10a9b700 // FUNCTION: SHH360 0x82db4f50
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_AcidSpit, char_script_Amnion, TFrameRangeCondition condition(69, -1, -1), ) // FUNCTION: SHH 0x10a9b740 // FUNCTION: SHH360 0x82db4fa0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_AcidSpit, char_script_Amnion) // FUNCTION: SHH 0x10a9b760 // FUNCTION: SHH360 0x82dbaac8
	float time = TGO::GetTotalElapsedGameTime();
	if (c.bAllowAcidProjectile && time > c.rAcidSpitTimer)
	{
		c.rAcidSpitTimer = time + 0.2f;
		int iProjType = 10;
		if (!c.bFirstAcidProjFired)
		{
			iProjType = 7;
			c.bFirstAcidProjFired = true;
		}
		int i = c.giRandom(-25, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, (float)(i * 2) + -200.0f, 25.0f), TProjectileInfo(0.0f, -66.0f), 0);
		i = c.giRandom(-25, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 25.0f, (float)(i * 2) + -200.0f, 25.0f), TProjectileInfo(33.0f, -66.0f), 0);
		i = c.giRandom(-25, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), -25.0f, (float)(i * 2) + -200.0f, 25.0f), TProjectileInfo(-33.0f, -66.0f), 0);
		i = c.giRandom(0, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, (float)i + -250.0f, 37.5f), TProjectileInfo(0.0f, -50.0f), 0);
		i = c.giRandom(0, 25);
		c.Projectile(iProjType, TProjectileInfo(TIDString("ambilicalUpper9"), 0.0f, (float)(-150.0 - i), 18.75f), TProjectileInfo(0.0f, -80.0f), 0);
	}
	if (c.Target_IsSqCat(_sqcat_stalk, -1))
	{
		c.AddBoundToWorld(c.m_OriginBound);
	}
	else
	{
		c.RemoveBoundFromWorld(c.m_OriginBound);
	}








SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_AcidSpit) // FUNCTION: SHH360 0x82dbc8f0

short sq_idx_Amnion_BF_TwoArmClose;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmClose, char_script_Amnion, "Amnion_BF_TwoArmClose", sq_idx_Amnion_BF_TwoArmClose) // FUNCTION: SHH 0x10a9bf60 // FUNCTION: SHH360 0x82dbc940

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmClose) // FUNCTION: SHH 0x10a9bfb0 // FUNCTION: SHH360 0x82dbaee8
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmClose";

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmClose) // FUNCTION: SHH 0x10a9bff0 // FUNCTION: SHH360 0x82dbaf20
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmClose, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9c090 // FUNCTION: SHH360 0x82db4fa8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmClose, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10a9c0b0 // FUNCTION: SHH360 0x82db4fb0


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmClose, char_script_Amnion, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10a9c0e0 // FUNCTION: SHH360 0x82db4fc0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmClose, char_script_Amnion) // FUNCTION: SHH 0x10a9c100 // FUNCTION: SHH360 0x82db4fc8

SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmClose) // FUNCTION: SHH360 0x82dbc9a8

short sq_idx_Amnion_BF_TwoArmSmash;
SCRIPT_SEQUENCE(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, "Amnion_BF_TwoArmSmash", sq_idx_Amnion_BF_TwoArmSmash) // FUNCTION: SHH 0x10a9c130 // FUNCTION: SHH360 0x82dbc9f8

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_TwoArmSmash) // FUNCTION: SHH 0x10a9c180 // FUNCTION: SHH360 0x82dbafe0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmSmash";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_TwoArmSmash) // FUNCTION: SHH 0x10a9c1e0 // FUNCTION: SHH360 0x82dbb5e0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9c550 // FUNCTION: SHH360 0x82db4fd0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.Immunity(99, 0.0f, 0.0f, 0, false, 536870912);

		c.bDoBFSmashOnly = false;) // FUNCTION: SHH 0x10a9c570 // FUNCTION: SHH360 0x82db4fd8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::Exit), c.ClearImmunity(0);) // FUNCTION: SHH 0x10a9c5b0 // FUNCTION: SHH360 0x82db5030



#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false); c.bBFImpaleHit = false; c.rBFStuckMinHealth = c.Health_GetPoints() - 100.0f;) // FUNCTION: SHH360 0x82db5040
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false); c.bBFImpaleHit = false; c.rBFStuckMinHealth = c.Health_GetPoints() - 100.0;) // FUNCTION: SHH 0x10a9c5d0
#endif










	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10a9c630 // FUNCTION: SHH360 0x82db50b0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10a9c650 // FUNCTION: SHH360 0x82db50b8

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(26, 43, -1), ) // FUNCTION: SHH 0x10a9c680 // FUNCTION: SHH360 0x82db50d0
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 3.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 3.0f, 3.0f);) // FUNCTION: SHH 0x10a9c6a0 // FUNCTION: SHH360 0x82db50d8




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("leftBottomHand_pullerMain4"), 0.0f, 0.0f, 19.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9c730 // FUNCTION: SHH360 0x82dbb030







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(46, 47, -1), ) // FUNCTION: SHH 0x10a9c9e0 // FUNCTION: SHH360 0x82db5158
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("rightBottomHand_pullerMain4"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9ca00 // FUNCTION: SHH360 0x82dbb190








	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a9ccb0 // FUNCTION: SHH360 0x82db5160




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_TwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10a9cd20 // FUNCTION: SHH360 0x82db51c0
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_TwoArmSmash, char_script_Amnion) // FUNCTION: SHH 0x10a9cd40 // FUNCTION: SHH360 0x82db51c8
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 31, 31, 18);
	int t = c.Anim_GetTick(0);
	if (t < 27)
	{
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	}
	else
	{
		c.CancelHoming(0);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_TwoArmSmash) // FUNCTION: SHH360 0x82dbca60

short sq_idx_Amnion_BF_GroundTwoArmSmash;
SCRIPT_SEQUENCE(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, "Amnion_BF_GroundTwoArmSmash", sq_idx_Amnion_BF_GroundTwoArmSmash) // FUNCTION: SHH 0x10a9cdc0 // FUNCTION: SHH360 0x82dbcab0

SCRIPT_SEQUENCE_INIT(seq_Amnion_BF_GroundTwoArmSmash) // FUNCTION: SHH 0x10a9ce10 // FUNCTION: SHH360 0x82dbb2e0
	m_defaultCategory.Set(_sqcat_amnBF);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "AMN_BF_TwoArmSmash";
	m_speed = 0.5f;

SCRIPT_SEQUENCE_EVENTS(seq_Amnion_BF_GroundTwoArmSmash) // FUNCTION: SHH 0x10a9ce70 // FUNCTION: SHH360 0x82dbb908
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TDummyCondition condition, ) // FUNCTION: SHH 0x10a9d1a0 // FUNCTION: SHH360 0x82db5260
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false); c.bBFImpaleHit = false; c.rBFStuckMinHealth = c.Health_GetPoints() - 100.0f;) // FUNCTION: SHH360 0x82db5268
#else
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.rStartStunTime = TGO::GetTotalElapsedGameTime(); c.Blend(sq_idx_Amnion_BF_TwoArmsStuck, 0, 10, false); c.bBFImpaleHit = false; c.rBFStuckMinHealth = c.Health_GetPoints() - 100.0;) // FUNCTION: SHH 0x10a9d1c0
#endif


	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(0, 24, -1), ) // FUNCTION: SHH 0x10a9d220 // FUNCTION: SHH360 0x82db52d8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(25, 25, 0), c.Anim_SetSpeed(0.75f, 0);) // FUNCTION: SHH 0x10a9d240 // FUNCTION: SHH360 0x82db52e0

	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(26, 43, -1), ) // FUNCTION: SHH 0x10a9d270 // FUNCTION: SHH360 0x82db52f8
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(44, 44, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, true); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, true); c.Coll_CapsuleScale(c.m_capsule_DleftBottomHand, 3.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_DrightBottomHand, 3.0f, 3.0f);) // FUNCTION: SHH 0x10a9d290 // FUNCTION: SHH360 0x82db5300




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(45, 45, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnFootDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnFootDust, TIDStringLiteral("leftBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnFootDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("leftBottomHand_pullerMain4"), 0.0f, 0.0f, 19.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9d320 // FUNCTION: SHH360 0x82dbb330







	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(46, 47, -1), ) // FUNCTION: SHH 0x10a9d5d0 // FUNCTION: SHH360 0x82db5380
	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(48, 48, 0), c.FX_ScreenShake(0, 1.0f, 20.0f, 100.0f, 0.2f); c.FX_SpawnTransient(c.fxAmnHFClearOutDust, TIDStringLiteral("IDS_FX_AMN_HF_FOOTSTOMP")); c.FX_AttachBone(c.fxAmnHFClearOutDust, TIDStringLiteral("rightBottomHand_pullerMain4"), false, 0); c.FX_SendEvent(c.fxAmnHFClearOutDust, PEM_TRIGGER); c.FX_CreateDecal("AmnionDecal", TAttachmentInfo(c.GetMyID(), TIDString("rightBottomHand_pullerMain4"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);) // FUNCTION: SHH 0x10a9d5f0 // FUNCTION: SHH360 0x82dbb490








	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(49, 49, 0), c.Coll_EnableOffensive(c.m_capsule_DleftBottomHand, false); c.Coll_EnableOffensive(c.m_capsule_DrightBottomHand, false); c.Coll_CapsuleScaleReset(c.m_capsule_DleftBottomHand); c.Coll_CapsuleScaleReset(c.m_capsule_DrightBottomHand);) // FUNCTION: SHH 0x10a9d8a0 // FUNCTION: SHH360 0x82db5388




	SCRIPT_SEQUENCE_EVENT(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion, TFrameRangeCondition condition(50, -1, -1), ) // FUNCTION: SHH 0x10a9d910 // FUNCTION: SHH360 0x82db53e8
SCRIPT_SEQUENCE_TICK(seq_Amnion_BF_GroundTwoArmSmash, char_script_Amnion) // FUNCTION: SHH 0x10a9d930 // FUNCTION: SHH360 0x82db53f0
	c.Melee_OfferPerfectDefense("DodgeRoll_LR", 31, 31, 18);
	int t = c.Anim_GetTick(0);
	if (t < 27)
	{
		c.Rotate_FacePlayer(200.0f, 0, 0.0f);
	}
	else
	{
		c.CancelHoming(0);
	}




SCRIPT_SEQUENCE_INSTANCE(seq_Amnion_BF_GroundTwoArmSmash) // FUNCTION: SHH360 0x82dbcb18

// FUNCTION: SHH360 0x831cae18 static ??__Eseq_Amnion_HF_LArmSwipe_inst@seq_Amnion_HF_LArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cae90 static ??__Eseq_Amnion_HF_RArmSwipe_inst@seq_Amnion_HF_RArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831caf08 static ??__Eseq_Amnion_HF_AcidSpit_inst@seq_Amnion_HF_AcidSpit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831caf80 static ??__Eseq_Amnion_HF_RArmImpale_inst@seq_Amnion_HF_RArmImpale_namespace@@YAXXZ
// FUNCTION: SHH360 0x831caff8 static ??__Eseq_Amnion_HF_LArmImpale_ComboEnder_inst@seq_Amnion_HF_LArmImpale_ComboEnder_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb070 static ??__Eseq_Amnion_HF_RArmImpale_ComboEnder_inst@seq_Amnion_HF_RArmImpale_ComboEnder_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb0e8 static ??__Eseq_Amnion_HF_GroundAttack_inst@seq_Amnion_HF_GroundAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb160 static ??__Eseq_Amnion_HF_GroundPoundStarter_inst@seq_Amnion_HF_GroundPoundStarter_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb1d8 static ??__Eseq_Amnion_HF_ClearOut_inst@seq_Amnion_HF_ClearOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb250 static ??__Eseq_Amnion_HF_ClearOutFake_inst@seq_Amnion_HF_ClearOutFake_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb2c8 static ??__Eseq_Amnion_BF_LArmSwipe_inst@seq_Amnion_BF_LArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb340 static ??__Eseq_Amnion_BF_RArmSwipe_inst@seq_Amnion_BF_RArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb3b8 static ??__Eseq_Amnion_BF_LBackHand_inst@seq_Amnion_BF_LBackHand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb430 static ??__Eseq_Amnion_BF_LBackHandTurn_inst@seq_Amnion_BF_LBackHandTurn_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb4a8 static ??__Eseq_Amnion_BF_RBackHand_inst@seq_Amnion_BF_RBackHand_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb520 static ??__Eseq_Amnion_BF_RBackHandTurn_inst@seq_Amnion_BF_RBackHandTurn_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb598 static ??__Eseq_Amnion_BF_LArmSnap_inst@seq_Amnion_BF_LArmSnap_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb610 static ??__Eseq_Amnion_BF_RArmSnap_inst@seq_Amnion_BF_RArmSnap_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb688 static ??__Eseq_Amnion_BF_AcidSpit_inst@seq_Amnion_BF_AcidSpit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb700 static ??__Eseq_Amnion_BF_TwoArmClose_inst@seq_Amnion_BF_TwoArmClose_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb778 static ??__Eseq_Amnion_BF_TwoArmSmash_inst@seq_Amnion_BF_TwoArmSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x831cb7f0 static ??__Eseq_Amnion_BF_GroundTwoArmSmash_inst@seq_Amnion_BF_GroundTwoArmSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x833013a0 static ??__Fseq_Amnion_HF_LArmSwipe_inst@seq_Amnion_HF_LArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x833013f8 static ??__Fseq_Amnion_HF_RArmSwipe_inst@seq_Amnion_HF_RArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301450 static ??__Fseq_Amnion_HF_AcidSpit_inst@seq_Amnion_HF_AcidSpit_namespace@@YAXXZ
// FUNCTION: SHH360 0x833014a8 static ??__Fseq_Amnion_HF_RArmImpale_inst@seq_Amnion_HF_RArmImpale_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301500 static ??__Fseq_Amnion_HF_LArmImpale_ComboEnder_inst@seq_Amnion_HF_LArmImpale_ComboEnder_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301558 static ??__Fseq_Amnion_HF_RArmImpale_ComboEnder_inst@seq_Amnion_HF_RArmImpale_ComboEnder_namespace@@YAXXZ
// FUNCTION: SHH360 0x833015b0 static ??__Fseq_Amnion_HF_GroundAttack_inst@seq_Amnion_HF_GroundAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301608 static ??__Fseq_Amnion_HF_GroundPoundStarter_inst@seq_Amnion_HF_GroundPoundStarter_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301660 static ??__Fseq_Amnion_HF_ClearOut_inst@seq_Amnion_HF_ClearOut_namespace@@YAXXZ
// FUNCTION: SHH360 0x833016b8 static ??__Fseq_Amnion_HF_ClearOutFake_inst@seq_Amnion_HF_ClearOutFake_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301710 static ??__Fseq_Amnion_BF_LArmSwipe_inst@seq_Amnion_BF_LArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301768 static ??__Fseq_Amnion_BF_RArmSwipe_inst@seq_Amnion_BF_RArmSwipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x833017c0 static ??__Fseq_Amnion_BF_LBackHand_inst@seq_Amnion_BF_LBackHand_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301818 static ??__Fseq_Amnion_BF_LBackHandTurn_inst@seq_Amnion_BF_LBackHandTurn_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301870 static ??__Fseq_Amnion_BF_RBackHand_inst@seq_Amnion_BF_RBackHand_namespace@@YAXXZ
// FUNCTION: SHH360 0x833018c8 static ??__Fseq_Amnion_BF_RBackHandTurn_inst@seq_Amnion_BF_RBackHandTurn_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301920 static ??__Fseq_Amnion_BF_LArmSnap_inst@seq_Amnion_BF_LArmSnap_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301978 static ??__Fseq_Amnion_BF_RArmSnap_inst@seq_Amnion_BF_RArmSnap_namespace@@YAXXZ
// FUNCTION: SHH360 0x833019d0 static ??__Fseq_Amnion_BF_AcidSpit_inst@seq_Amnion_BF_AcidSpit_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301a28 static ??__Fseq_Amnion_BF_TwoArmClose_inst@seq_Amnion_BF_TwoArmClose_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301a80 static ??__Fseq_Amnion_BF_TwoArmSmash_inst@seq_Amnion_BF_TwoArmSmash_namespace@@YAXXZ
// FUNCTION: SHH360 0x83301ad8 static ??__Fseq_Amnion_BF_GroundTwoArmSmash_inst@seq_Amnion_BF_GroundTwoArmSmash_namespace@@YAXXZ
