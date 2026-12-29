// SHV_Smog_SeqAttack.cpp
#include "SHV_SmogCharacter.h"
#include "SHV_SequenceCategories.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "StdMathTrig.h"
#include "StdTime.h"

short sq_idx_Smog_RibAttack;
SCRIPT_SEQUENCE(seq_Smog_RibAttack, char_script_Smog, "Smog_RibAttack", sq_idx_Smog_RibAttack) // FUNCTION: SHH 0x109dc8c0 // FUNCTION: SHH360 0x82d35cd8

SCRIPT_SEQUENCE_INIT(seq_Smog_RibAttack) // FUNCTION: SHH 0x109dc910 // FUNCTION: SHH360 0x82d341b8
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_RibFlail";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_RibAttack) // FUNCTION: SHH 0x109dc940 // FUNCTION: SHH360 0x82d341e0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dcb60 // FUNCTION: SHH360 0x82d32fe0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_headBoundHandle);) // FUNCTION: SHH 0x109dcb80 // FUNCTION: SHH360 0x82d32fe8


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.RemoveBoundFromWorld(c.m_headBoundHandle); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dcbb0 // FUNCTION: SHH360 0x82d32ff8



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109dcc30 // FUNCTION: SHH360 0x82d33068


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(0, 37, -1), ) // FUNCTION: SHH 0x109dcc60 // FUNCTION: SHH360 0x82d33078
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(38, 38, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftMRib1, 1.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightMRib1, 1.0f, 3.0f);) // FUNCTION: SHH 0x109dcc80 // FUNCTION: SHH360 0x82d33080


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(39, 52, -1), ) // FUNCTION: SHH 0x109dcd10 // FUNCTION: SHH360 0x82d33110
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(53, 53, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dcd30 // FUNCTION: SHH360 0x82d33118

	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack, char_script_Smog, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109dcda0 // FUNCTION: SHH360 0x82d33178
SCRIPT_SEQUENCE_TICK(seq_Smog_RibAttack, char_script_Smog) // FUNCTION: SHH 0x109dcdc0 // FUNCTION: SHH360 0x82d33180
	c.Melee_OfferPerfectDefense("Dodge_R", 45, -1, 15);
	if (c.Sequence_GetTick(0) <= 45 && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Smog_RibAttack) // FUNCTION: SHH360 0x82d356c8



short sq_idx_Smog_RibAttack_Desperation;
SCRIPT_SEQUENCE(seq_Smog_RibAttack_Desperation, char_script_Smog, "Smog_RibAttack_Desperation", sq_idx_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dce40 // FUNCTION: SHH360 0x82d35718

SCRIPT_SEQUENCE_INIT(seq_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dce90 // FUNCTION: SHH360 0x82d343e0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_RibFlail";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_RibAttack_Desperation) // FUNCTION: SHH 0x109dcec0 // FUNCTION: SHH360 0x82d34408
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dd170 // FUNCTION: SHH360 0x82d33208
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dd190 // FUNCTION: SHH360 0x82d33210


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109dd200 // FUNCTION: SHH360 0x82d33270


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(0, 42, -1), ) // FUNCTION: SHH 0x109dd230 // FUNCTION: SHH360 0x82d33280
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(43, 43, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftMRib1, 1.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightMRib1, 1.0f, 3.0f);) // FUNCTION: SHH 0x109dd250 // FUNCTION: SHH360 0x82d33288



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(44, 47, -1), ) // FUNCTION: SHH 0x109dd2e0 // FUNCTION: SHH360 0x82d33318
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(48, 48, 0), c.Anim_SetSpeed(0.2f, 0); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dd300 // FUNCTION: SHH360 0x82d33320



	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(49, 51, -1), ) // FUNCTION: SHH 0x109dd380 // FUNCTION: SHH360 0x82d33398
	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(52, 52, 0), c.Anim_SetSpeed(0.85f, 0);) // FUNCTION: SHH 0x109dd3a0 // FUNCTION: SHH360 0x82d333a0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_RibAttack_Desperation, char_script_Smog, TFrameRangeCondition condition(53, -1, -1), ) // FUNCTION: SHH 0x109dd3d0 // FUNCTION: SHH360 0x82d333b8
SCRIPT_SEQUENCE_TICK(seq_Smog_RibAttack_Desperation, char_script_Smog) // FUNCTION: SHH 0x109dd3f0 // FUNCTION: SHH360 0x82d333c0
	c.Melee_OfferPerfectDefense("Dodge_LR", 45, -1, 15);
	if (c.Sequence_GetTick(0) <= 45 && c.stalkTarget != 0)
	{
		c.Rotate_FaceTarget(c.stalkTarget, 400.0f, 0, 0.0f);
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Smog_RibAttack_Desperation) // FUNCTION: SHH360 0x82d35780
















short sq_idx_Smog_BellowAttack_In;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_In, char_script_Smog, "Smog_BellowAttack_In", sq_idx_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd470 // FUNCTION: SHH360 0x82d357d0

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd4c0 // FUNCTION: SHH360 0x82d34688
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Into";
	m_speed = 2.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_In) // FUNCTION: SHH 0x109dd500 // FUNCTION: SHH360 0x82d346c0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109dd780 // FUNCTION: SHH360 0x82d33448
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.AddBoundToWorld(c.m_headBoundHandle); if (!c.bTest_DisableSmogEffects) { c.FX_SpawnTransient(c.fxSmog_Suck, TIDStringLiteral("IDS_FX_SMOG_SUCK")); c.FX_AttachBone(c.fxSmog_Suck, TIDStringLiteral("bind_jaw"), false, 0); c.FX_SendEvent(c.fxSmog_Suck, PEM_TRIGGER); }) // FUNCTION: SHH 0x109dd7a0 // FUNCTION: SHH360 0x82d33450



	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.RemoveBoundFromWorld(c.m_headBoundHandle); if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Suck, PEM_UNTRIGGER); } c.ResetIntendedFacingDir(); c.HackFunctionToStopCharEventSound("Smog_inhale");) // FUNCTION: SHH 0x109dd8a0 // FUNCTION: SHH360 0x82d33508





	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_BellowAttack, 0, 10, false);) // FUNCTION: SHH 0x109dd900 // FUNCTION: SHH360 0x82d33570


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(0, 134, -1), ) // FUNCTION: SHH 0x109dd930 // FUNCTION: SHH360 0x82d33590
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(135, 135, 0), c.CurSequence_SetCategory(66, true, -1);) // FUNCTION: SHH 0x109dd950 // FUNCTION: SHH360 0x82d33598

	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(136, 239, -1), ) // FUNCTION: SHH 0x109dd980 // FUNCTION: SHH360 0x82d335b0
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(240, 242, -1), if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 75.0f, 0, 0.0f); }) // FUNCTION: SHH 0x109dd9a0 // FUNCTION: SHH360 0x82d335b8


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(243, 243, 0), c.CancelHoming(0);) // FUNCTION: SHH 0x109dd9f0 // FUNCTION: SHH360 0x82d335e8

	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_In, char_script_Smog, TFrameRangeCondition condition(244, 245, -1), c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x109dda10 // FUNCTION: SHH360 0x82d335f8

SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_In, char_script_Smog) // FUNCTION: SHH 0x109dda40 // FUNCTION: SHH360 0x82d33610

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_In) // FUNCTION: SHH360 0x82d35838



short sq_idx_Smog_BellowAttack;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack, char_script_Smog, "Smog_BellowAttack", sq_idx_Smog_BellowAttack) // FUNCTION: SHH 0x109dda70 // FUNCTION: SHH360 0x82d35888

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack) // FUNCTION: SHH 0x109ddac0 // FUNCTION: SHH360 0x82d34910
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Loop";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack) // FUNCTION: SHH 0x109ddaf0 // FUNCTION: SHH360 0x82d34938
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109ddbd0 // FUNCTION: SHH360 0x82d33618
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; if (!c.bTest_DisableSmogEffects) { c.FX_SpawnTransient(c.fxSmog_Bellow, TIDStringLiteral("IDS_FX_SMOG_BELLOW")); c.FX_SetOffset(c.fxSmog_Bellow, 0.0f, 0.0f, 0.0f, 0.0f, 35.0f, 0.0f, 1); c.FX_AttachBone(c.fxSmog_Bellow, TIDStringLiteral("bind_jaw"), true, 0); c.FX_SendEvent(c.fxSmog_Bellow, PEM_TRIGGER); } if (c.IsLayeredSequencePlaying(7, true, -1)) { c.StopLayeredSequence(7, 10); } c.BlendLayer(sq_idx_Smog_BellowAttack_AimBlends, 7, 2, 10, 10, false);) // FUNCTION: SHH 0x109ddbf0 // FUNCTION: SHH360 0x82d33620








	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Bellow, PEM_UNTRIGGER); } c.HackFunctionToStopCharEventSound("Smog_Vocal18"); c.HackFunctionToStopCharEventSound("Smog_exhale"); if (c.IsLayeredSequencePlaying(7, true, -1)) { c.StopLayeredSequence(7, 2); }) // FUNCTION: SHH 0x109ddd70 // FUNCTION: SHH360 0x82d33760









	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Tween(sq_idx_Smog_BellowAttack_Out, 0, 0, false);) // FUNCTION: SHH 0x109dddf0 // FUNCTION: SHH360 0x82d337f8


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109dde20 // FUNCTION: SHH360 0x82d33818
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack, char_script_Smog) // FUNCTION: SHH 0x109dde40 // FUNCTION: SHH360 0x82d34a28
	const bool bTargetInAttackArea = c.TargetInFOV(160.0f, 0, false, c.stalkTarget);
	const bool bTargetIsStunned = c.Target_IsSqCat(_sqcat_stunned, -1);

	c.tTicksSpentInSeq++;
	if (c.tTicksSpentInSeq > 200 || !bTargetInAttackArea || bTargetIsStunned)
	{
		c.Blend(sq_idx_Smog_BellowAttack_Out, 0, 10, false);
	}

	if ((c.Anim_GetTick(0) % 3) == 0 && bTargetInAttackArea)
	{
		c.Projectile(4, TProjectileInfo(TIDString("bind_jaw"), 0.0f, 0.0f, 0.0f), TProjectileInfo(0.0f, 35.0f, 0.0f, 1), 0);
	}

	TVector vToTarget;
	c.AI_GetFacingToObjectByID(c.Get_PlayerID(), vToTarget);
	float fDegsToFacing = c.AI_GetAngleToFacing(vToTarget);
	if (fDegsToFacing > 0.0f)
		c.Melee_OfferPerfectDefense("DodgeRoll_L", 391, 391, 391);
	else
		c.Melee_OfferPerfectDefense("DodgeRoll_R", 391, 391, 391);



SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack) // FUNCTION: SHH360 0x82d358f0



short sq_idx_Smog_BellowAttack_Out;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_Out, char_script_Smog, "Smog_BellowAttack_Out", sq_idx_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de120 // FUNCTION: SHH360 0x82d35940

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de170 // FUNCTION: SHH360 0x82d34c10
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "Smog_Atk_Below_Out";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_Out) // FUNCTION: SHH 0x109de1a0 // FUNCTION: SHH360 0x82d34c38
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109de320 // FUNCTION: SHH360 0x82d33820
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), if (!c.bTest_DisableSmogEffects) { c.FX_SpawnTransient(c.fxSmog_Bellow, TIDStringLiteral("IDS_FX_SMOG_BELLOW")); c.FX_SetOffset(c.fxSmog_Bellow, 0.0f, 0.0f, 0.0f, 0.0f, 35.0f, 0.0f, 1); c.FX_AttachBone(c.fxSmog_Bellow, TIDStringLiteral("bind_jaw"), true, 0); c.FX_SendEvent(c.fxSmog_Bellow, PEM_TRIGGER); }) // FUNCTION: SHH 0x109de340 // FUNCTION: SHH360 0x82d33828


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.HackFunctionToStopCharEventSound("Smog_Vocal18"); c.HackFunctionToStopCharEventSound("Smog_exhale"); if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Bellow, PEM_UNTRIGGER); }) // FUNCTION: SHH 0x109de470 // FUNCTION: SHH360 0x82d33908




	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 30);) // FUNCTION: SHH 0x109de4d0 // FUNCTION: SHH360 0x82d33970


	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(0, 4, -1), ) // FUNCTION: SHH 0x109de500 // FUNCTION: SHH360 0x82d33980
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(5, 5, 0), if (!c.bTest_DisableSmogEffects) { c.FX_SendEvent(c.fxSmog_Bellow, PEM_UNTRIGGER); } c.HackFunctionToStopCharEventSound("Smog_Vocal18"); c.HackFunctionToStopCharEventSound("Smog_exhale");) // FUNCTION: SHH 0x109de520 // FUNCTION: SHH360 0x82d33988



	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_Out, char_script_Smog, TFrameRangeCondition condition(6, -1, -1), ) // FUNCTION: SHH 0x109de580 // FUNCTION: SHH360 0x82d339f0
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_Out, char_script_Smog) // FUNCTION: SHH 0x109de5a0 // FUNCTION: SHH360 0x82d339f8

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_Out) // FUNCTION: SHH360 0x82d359a8



short sq_idx_Smog_BellowAttack_AimBlends;
SCRIPT_SEQUENCE(seq_Smog_BellowAttack_AimBlends, char_script_Smog, "Smog_BellowAttack_AimBlends", sq_idx_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de5d0 // FUNCTION: SHH360 0x82d359f8

SCRIPT_SEQUENCE_INIT(seq_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de620 // FUNCTION: SHH360 0x82d34da8
	m_defaultCategory.Set(_sqcat_looped);

	m_animName = "Smog_Atk_Below_Blends";
	m_style = 2;
	m_speed = 0.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_BellowAttack_AimBlends) // FUNCTION: SHH 0x109de660 // FUNCTION: SHH360 0x82d34dd8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109de700 // FUNCTION: SHH360 0x82d33a00
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter),

		c.rAimDirection = 0.0f;) // FUNCTION: SHH 0x109de720 // FUNCTION: SHH360 0x82d33a08
	SCRIPT_SEQUENCE_EVENT(seq_Smog_BellowAttack_AimBlends, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x109de750 // FUNCTION: SHH360 0x82d33a18
SCRIPT_SEQUENCE_TICK(seq_Smog_BellowAttack_AimBlends, char_script_Smog) // FUNCTION: SHH 0x109de770 // FUNCTION: SHH360 0x82d33a20
	const float rTargetAngle = MClamp(c.Target_Angle(0), -90.0f, 90.0f);
	const float rIntendedAimDir = rTargetAngle / 90.0f;
	const float rAimDelta = MAbs(c.rAimDirection - rIntendedAimDir);
	float rAimIncrement = (rAimDelta >= 0.05f) ? 0.05f : rAimDelta;
	rAimIncrement *= (float)TTickTime::TimeToTicks(c.GetElapsed());

	c.rAimDirection += (rIntendedAimDir > c.rAimDirection) ? rAimIncrement : -rAimIncrement;
	c.rAimDirection = MClamp(c.rAimDirection, -1.0f, 1.0f);

	c.rPoseParamsInput = c.rAimDirection * -1.0f;
	c.SetParams2Pose(c.rPoseParamsInput);
	c.UpdateBlendRatio(7, 1.0f);


SCRIPT_SEQUENCE_INSTANCE(seq_Smog_BellowAttack_AimBlends) // FUNCTION: SHH360 0x82d35a60



















short sq_idx_Smog_Taunt_Vomit;
SCRIPT_SEQUENCE(seq_Smog_Taunt_Vomit, char_script_Smog, "Smog_Taunt_Vomit", sq_idx_Smog_Taunt_Vomit) SCRIPT_SEQUENCE_INIT(seq_Smog_Taunt_Vomit) m_defaultCategory.Set(_sqcat_attack); m_defaultCategory.Set(_sqcat_fullycommitted); m_animName = "Smog_RSaw"; m_speed = 1.4f; SCRIPT_SEQUENCE_EVENTS(seq_Smog_Taunt_Vomit) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.CurSequence_SetCategory(_sqcat_block, true, -1); c.tSmokeResidualTimer = 200;) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.CurSequence_SetCategory(4, false, -1);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Smog_VomitBlast, 0, 10, false);) SCRIPT_SEQUENCE_EVENT(seq_Smog_Taunt_Vomit, char_script_Smog, TFrameRangeCondition condition(0, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_Smog_Taunt_Vomit, char_script_Smog) SCRIPT_SEQUENCE_INSTANCE(seq_Smog_Taunt_Vomit) // FUNCTION: SHH 0x109dea00 // FUNCTION: SHH 0x109dea50 // FUNCTION: SHH 0x109dea90 // FUNCTION: SHH 0x109deb70 // FUNCTION: SHH 0x109deb90 // FUNCTION: SHH 0x109debd0 // FUNCTION: SHH 0x109dec00 // FUNCTION: SHH 0x109dec30 // FUNCTION: SHH 0x109dec50 // FUNCTION: SHH360 0x82d35ab0 // FUNCTION: SHH360 0x82d34e98 // FUNCTION: SHH360 0x82d34ed0 // FUNCTION: SHH360 0x82d33b80 // FUNCTION: SHH360 0x82d33b88 // FUNCTION: SHH360 0x82d33bd8 // FUNCTION: SHH360 0x82d33bf0 // FUNCTION: SHH360 0x82d33c10 // FUNCTION: SHH360 0x82d33c18 // FUNCTION: SHH360 0x82d35b18



























short sq_idx_Smog_VomitBlast;
SCRIPT_SEQUENCE(seq_Smog_VomitBlast, char_script_Smog, "Smog_VomitBlast", sq_idx_Smog_VomitBlast) // FUNCTION: SHH 0x109dec80 // FUNCTION: SHH360 0x82d35b68

SCRIPT_SEQUENCE_INIT(seq_Smog_VomitBlast) // FUNCTION: SHH 0x109decd0 // FUNCTION: SHH360 0x82d34fc0
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_blockBreaker);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Atk_RibFlail";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Smog_VomitBlast) // FUNCTION: SHH 0x109ded20 // FUNCTION: SHH360 0x82d354a8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109def60 // FUNCTION: SHH360 0x82d33c20
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109def80 // FUNCTION: SHH360 0x82d33c28


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(0, 10, -1), if (c.stalkTarget != 0) { c.Rotate_FaceTarget(c.stalkTarget, 100.0f, 0, 0.0f); }) // FUNCTION: SHH 0x109defb0 // FUNCTION: SHH360 0x82d33c38


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(11, 42, -1), ) // FUNCTION: SHH 0x109df000 // FUNCTION: SHH360 0x82d33c68
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(43, 43, 0), c.FX_SpawnTransient(c.fxSmog_Spew, TIDStringLiteral("IDS_FX_AMN_HF_ACID")); c.FX_AttachBone(c.fxSmog_Spew, TIDStringLiteral("bind_spine2"), false, 0); c.FX_SetOffset(c.fxSmog_Spew, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -45.0f, 1); c.FX_SendEvent(c.fxSmog_Spew, PEM_TRIGGER); c.Projectile(5, TProjectileInfo(TIDString("bind_spine2"), 0.0f, 0.0f, 0.0f), TProjectileInfo(0.0f, 0.0f), 0);) // FUNCTION: SHH 0x109df020 // FUNCTION: SHH360 0x82d35008


	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(44, 52, -1), ) // FUNCTION: SHH 0x109df2a0 // FUNCTION: SHH360 0x82d33c70
	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(53, 53, 0), c.FX_SendEvent(c.fxSmog_Spew, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109df2c0 // FUNCTION: SHH360 0x82d33c78

	SCRIPT_SEQUENCE_EVENT(seq_Smog_VomitBlast, char_script_Smog, TFrameRangeCondition condition(54, -1, -1), ) // FUNCTION: SHH 0x109df2f0 // FUNCTION: SHH360 0x82d33c88
SCRIPT_SEQUENCE_TICK(seq_Smog_VomitBlast, char_script_Smog) // FUNCTION: SHH 0x109df310 // FUNCTION: SHH360 0x82d33c90

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_VomitBlast) // FUNCTION: SHH360 0x82d35bd0




short sq_idx_Smog_SmokeBurst;
SCRIPT_SEQUENCE(seq_Smog_SmokeBurst, char_script_Smog, "Smog_SmokeBurst", sq_idx_Smog_SmokeBurst) // FUNCTION: SHH 0x109df340 // FUNCTION: SHH360 0x82d35c20

SCRIPT_SEQUENCE_INIT(seq_Smog_SmokeBurst) // FUNCTION: SHH 0x109df390 // FUNCTION: SHH360 0x82d35148
	m_defaultCategory.Set(_sqcat_block);
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "Smog_Atk_AreaBlast";

SCRIPT_SEQUENCE_EVENTS(seq_Smog_SmokeBurst) // FUNCTION: SHH 0x109df3d0 // FUNCTION: SHH360 0x82d35180
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TDummyCondition condition, ) // FUNCTION: SHH 0x109df740 // FUNCTION: SHH360 0x82d33c98
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tSmokeResidualTimer = 200;) // FUNCTION: SHH 0x109df760 // FUNCTION: SHH360 0x82d33ca0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftUpLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightUpLeg, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftUpLeg); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightUpLeg); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109df790 // FUNCTION: SHH360 0x82d33cd0


	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x109df840 // FUNCTION: SHH360 0x82d33d68



	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(0, 69, -1), ) // FUNCTION: SHH 0x109df870 // FUNCTION: SHH360 0x82d33d78
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(70, 70, 0), c.FX_SpawnTransient(c.fxSmog_Burst, TIDStringLiteral("IDS_FX_SMOG_CLEAROUT")); c.FX_AttachBone(c.fxSmog_Burst, TIDStringLiteral("bind_rightLeg2Blister"), false, 0); c.FX_SendEvent(c.fxSmog_Burst, PEM_TRIGGER); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftUpLeg, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightUpLeg, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftUpLeg, 4.0f, 4.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightUpLeg, 4.0f, 4.0f); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, true); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, true); c.Coll_CapsuleScale(c.m_capsule_Dbind_leftMRib1, 1.0f, 3.0f); c.Coll_CapsuleScale(c.m_capsule_Dbind_rightMRib1, 1.0f, 3.0f); c.CurSequence_SetCategory(_sqcat_vulnerable, true, -1);) // FUNCTION: SHH 0x109df890 // FUNCTION: SHH360 0x82d33d80



	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(71, 83, -1), ) // FUNCTION: SHH 0x109dfa60 // FUNCTION: SHH360 0x82d33ee8
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(84, 84, 0), c.FX_SendEvent(c.fxSmog_Burst, PEM_UNTRIGGER);) // FUNCTION: SHH 0x109dfa80 // FUNCTION: SHH360 0x82d33ef0

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(85, 100, -1), ) // FUNCTION: SHH 0x109dfab0 // FUNCTION: SHH360 0x82d33f00
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(101, 101, 0), c.CurSequence_SetCategory(66, false, -1);) // FUNCTION: SHH 0x109dfad0 // FUNCTION: SHH360 0x82d33f08

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(102, 109, -1), ) // FUNCTION: SHH 0x109dfb00 // FUNCTION: SHH360 0x82d33f20
	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(110, 110, 0), c.Coll_EnableOffensive(c.m_capsule_Dbind_leftUpLeg, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightUpLeg, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftUpLeg); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightUpLeg); c.Coll_EnableOffensive(c.m_capsule_Dbind_leftMRib1, false); c.Coll_EnableOffensive(c.m_capsule_Dbind_rightMRib1, false); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_leftMRib1); c.Coll_CapsuleScaleReset(c.m_capsule_Dbind_rightMRib1);) // FUNCTION: SHH 0x109dfb20 // FUNCTION: SHH360 0x82d33f28

	SCRIPT_SEQUENCE_EVENT(seq_Smog_SmokeBurst, char_script_Smog, TFrameRangeCondition condition(111, -1, -1), ) // FUNCTION: SHH 0x109dfbd0 // FUNCTION: SHH360 0x82d33fc0
SCRIPT_SEQUENCE_TICK(seq_Smog_SmokeBurst, char_script_Smog) // FUNCTION: SHH 0x109dfbf0 // FUNCTION: SHH360 0x82d33fc8
	c.Melee_OfferPerfectDefense("DodgeRoll_B", 62, 62, 47);

SCRIPT_SEQUENCE_INSTANCE(seq_Smog_SmokeBurst) // FUNCTION: SHH360 0x82d35c88

// FUNCTION: SHH360 0x831bc5f8 static ??__Eseq_Smog_RibAttack_inst@seq_Smog_RibAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc670 static ??__Eseq_Smog_RibAttack_Desperation_inst@seq_Smog_RibAttack_Desperation_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc6e8 static ??__Eseq_Smog_BellowAttack_In_inst@seq_Smog_BellowAttack_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc760 static ??__Eseq_Smog_BellowAttack_inst@seq_Smog_BellowAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc7d8 static ??__Eseq_Smog_BellowAttack_Out_inst@seq_Smog_BellowAttack_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc850 static ??__Eseq_Smog_BellowAttack_AimBlends_inst@seq_Smog_BellowAttack_AimBlends_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc8c8 static ??__Eseq_Smog_Taunt_Vomit_inst@seq_Smog_Taunt_Vomit_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc940 static ??__Eseq_Smog_VomitBlast_inst@seq_Smog_VomitBlast_namespace@@YAXXZ
// FUNCTION: SHH360 0x831bc9b8 static ??__Eseq_Smog_SmokeBurst_inst@seq_Smog_SmokeBurst_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6a68 static ??__Fseq_Smog_RibAttack_inst@seq_Smog_RibAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6ac0 static ??__Fseq_Smog_RibAttack_Desperation_inst@seq_Smog_RibAttack_Desperation_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6b18 static ??__Fseq_Smog_BellowAttack_In_inst@seq_Smog_BellowAttack_In_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6b70 static ??__Fseq_Smog_BellowAttack_inst@seq_Smog_BellowAttack_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6bc8 static ??__Fseq_Smog_BellowAttack_Out_inst@seq_Smog_BellowAttack_Out_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6c20 static ??__Fseq_Smog_BellowAttack_AimBlends_inst@seq_Smog_BellowAttack_AimBlends_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6c78 static ??__Fseq_Smog_Taunt_Vomit_inst@seq_Smog_Taunt_Vomit_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6cd0 static ??__Fseq_Smog_VomitBlast_inst@seq_Smog_VomitBlast_namespace@@YAXXZ
// FUNCTION: SHH360 0x832f6d28 static ??__Fseq_Smog_SmokeBurst_inst@seq_Smog_SmokeBurst_namespace@@YAXXZ
