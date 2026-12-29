// SHV_Human_ReactionsGrapple.cpp
#include "SHV_HumanCharacter.h"
#include "AutoGenCharSeq.h"
// flags: /D GCORE_IMPORT
#include "IWoundManager.h"











short sq_idx_Human_SwarmAttach_React;
SCRIPT_SEQUENCE(seq_Human_SwarmAttach_React, char_script_Human, "Human_SwarmAttach_React", sq_idx_Human_SwarmAttach_React) // FUNCTION: SHH 0x10b8a7f0 // FUNCTION: SHH360 0x82e68338

SCRIPT_SEQUENCE_INIT(seq_Human_SwarmAttach_React) // FUNCTION: SHH 0x10b8a840 // FUNCTION: SHH360 0x82e61828
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "ALX_R2_HighFU";

SCRIPT_SEQUENCE_EVENTS(seq_Human_SwarmAttach_React) // FUNCTION: SHH 0x10b8a870 // FUNCTION: SHH360 0x82e61850
	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8a930 // FUNCTION: SHH360 0x82e5dcb8
	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.IMS_Interrupt();) // FUNCTION: SHH 0x10b8a950 // FUNCTION: SHH360 0x82e5dcc0

	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, 12);) // FUNCTION: SHH 0x10b8a970 // FUNCTION: SHH360 0x82e5dcc8


	SCRIPT_SEQUENCE_EVENT(seq_Human_SwarmAttach_React, char_script_Human, TFrameRangeCondition condition(0, 5, -1), ) // FUNCTION: SHH 0x10b8a9a0 // FUNCTION: SHH360 0x82e5dcd8
SCRIPT_SEQUENCE_TICK(seq_Human_SwarmAttach_React, char_script_Human) // FUNCTION: SHH 0x10b8a9c0 // FUNCTION: SHH360 0x82e5dce0

SCRIPT_SEQUENCE_INSTANCE(seq_Human_SwarmAttach_React) // FUNCTION: SHH360 0x82e65cd0

















































































short sq_idx_GA_Swarm_Remove_Head;
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_Head, char_script_Human, "GA_Swarm_Remove_Head", sq_idx_GA_Swarm_Remove_Head) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_Head) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_Face2"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_Head) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_Head", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(0, 59, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(61, 110, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(111, 111, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_Head, char_script_Human, TFrameRangeCondition condition(112, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_Head, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_Head) short sq_idx_GA_Swarm_Remove_RightArm; // FUNCTION: SHH 0x10b8a9f0 // FUNCTION: SHH 0x10b8aa40 // FUNCTION: SHH 0x10b8aae0 // FUNCTION: SHH 0x10b8ad00 // FUNCTION: SHH 0x10b8ad20 // FUNCTION: SHH 0x10b8ade0 // FUNCTION: SHH 0x10b8ae10 // FUNCTION: SHH 0x10b8ae40 // FUNCTION: SHH 0x10b8ae60 // FUNCTION: SHH 0x10b8ae90 // FUNCTION: SHH 0x10b8af00 // FUNCTION: SHH 0x10b8af60 // FUNCTION: SHH 0x10b8af80 // FUNCTION: SHH360 0x82e65d20 // FUNCTION: SHH360 0x82e683a0 // FUNCTION: SHH360 0x82e61930 // FUNCTION: SHH360 0x82e5dce8 // FUNCTION: SHH360 0x82e5dcf0 // FUNCTION: SHH360 0x82e5ddb8 // FUNCTION: SHH360 0x82e5ddc8 // FUNCTION: SHH360 0x82e5ddd8 // FUNCTION: SHH360 0x82e5dde0 // FUNCTION: SHH360 0x82e5ddf0 // FUNCTION: SHH360 0x82e5de88 // FUNCTION: SHH360 0x82e5def0 // FUNCTION: SHH360 0x82e5def8 // FUNCTION: SHH360 0x82e65d88
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_RightArm, char_script_Human, "GA_Swarm_Remove_RightArm", sq_idx_GA_Swarm_Remove_RightArm) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_RightArm) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_RightArm_MoCp"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_RightArm) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_RightArm", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(0, 49, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(50, 50, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(51, 80, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(81, 81, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightArm, char_script_Human, TFrameRangeCondition condition(82, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_RightArm, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_RightArm) short sq_idx_GA_Swarm_Remove_LeftArm; // FUNCTION: SHH 0x10b8afb0 // FUNCTION: SHH 0x10b8b000 // FUNCTION: SHH 0x10b8b0a0 // FUNCTION: SHH 0x10b8b2c0 // FUNCTION: SHH 0x10b8b2e0 // FUNCTION: SHH 0x10b8b3a0 // FUNCTION: SHH 0x10b8b3d0 // FUNCTION: SHH 0x10b8b400 // FUNCTION: SHH 0x10b8b420 // FUNCTION: SHH 0x10b8b450 // FUNCTION: SHH 0x10b8b4c0 // FUNCTION: SHH 0x10b8b520 // FUNCTION: SHH 0x10b8b540 // FUNCTION: SHH360 0x82e65dd8 // FUNCTION: SHH360 0x82e68420 // FUNCTION: SHH360 0x82e61b30 // FUNCTION: SHH360 0x82e5df00 // FUNCTION: SHH360 0x82e5df08 // FUNCTION: SHH360 0x82e5dfd0 // FUNCTION: SHH360 0x82e5dfe0 // FUNCTION: SHH360 0x82e5dff0 // FUNCTION: SHH360 0x82e5dff8 // FUNCTION: SHH360 0x82e5e008 // FUNCTION: SHH360 0x82e5e0a0 // FUNCTION: SHH360 0x82e5e108 // FUNCTION: SHH360 0x82e5e110 // FUNCTION: SHH360 0x82e65e40
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_LeftArm, char_script_Human, "GA_Swarm_Remove_LeftArm", sq_idx_GA_Swarm_Remove_LeftArm) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_LeftArm) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_LeftArm"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_LeftArm) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_LeftArm", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(66, 66, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(67, 116, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(117, 117, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftArm, char_script_Human, TFrameRangeCondition condition(118, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_LeftArm, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_LeftArm) short sq_idx_GA_Swarm_Remove_RightLeg; // FUNCTION: SHH 0x10b8b570 // FUNCTION: SHH 0x10b8b5c0 // FUNCTION: SHH 0x10b8b660 // FUNCTION: SHH 0x10b8b880 // FUNCTION: SHH 0x10b8b8a0 // FUNCTION: SHH 0x10b8b960 // FUNCTION: SHH 0x10b8b990 // FUNCTION: SHH 0x10b8b9c0 // FUNCTION: SHH 0x10b8b9e0 // FUNCTION: SHH 0x10b8ba10 // FUNCTION: SHH 0x10b8ba80 // FUNCTION: SHH 0x10b8bae0 // FUNCTION: SHH 0x10b8bb00 // FUNCTION: SHH360 0x82e65e90 // FUNCTION: SHH360 0x82e684a0 // FUNCTION: SHH360 0x82e61d30 // FUNCTION: SHH360 0x82e5e118 // FUNCTION: SHH360 0x82e5e120 // FUNCTION: SHH360 0x82e5e1e8 // FUNCTION: SHH360 0x82e5e1f8 // FUNCTION: SHH360 0x82e5e208 // FUNCTION: SHH360 0x82e5e210 // FUNCTION: SHH360 0x82e5e220 // FUNCTION: SHH360 0x82e5e2b8 // FUNCTION: SHH360 0x82e5e320 // FUNCTION: SHH360 0x82e5e328 // FUNCTION: SHH360 0x82e65ef8
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_RightLeg, char_script_Human, "GA_Swarm_Remove_RightLeg", sq_idx_GA_Swarm_Remove_RightLeg) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_RightLeg) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_RightLeg"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_RightLeg) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_RightLeg", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(0, 69, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(70, 70, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(71, 120, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(121, 121, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg, char_script_Human, TFrameRangeCondition condition(122, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_RightLeg, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_RightLeg) short sq_idx_GA_Swarm_Remove_LeftLeg; // FUNCTION: SHH 0x10b8bb30 // FUNCTION: SHH 0x10b8bb80 // FUNCTION: SHH 0x10b8bc20 // FUNCTION: SHH 0x10b8be40 // FUNCTION: SHH 0x10b8be60 // FUNCTION: SHH 0x10b8bf20 // FUNCTION: SHH 0x10b8bf50 // FUNCTION: SHH 0x10b8bf80 // FUNCTION: SHH 0x10b8bfa0 // FUNCTION: SHH 0x10b8bfd0 // FUNCTION: SHH 0x10b8c040 // FUNCTION: SHH 0x10b8c0a0 // FUNCTION: SHH 0x10b8c0c0 // FUNCTION: SHH360 0x82e65f48 // FUNCTION: SHH360 0x82e68520 // FUNCTION: SHH360 0x82e61f30 // FUNCTION: SHH360 0x82e5e330 // FUNCTION: SHH360 0x82e5e338 // FUNCTION: SHH360 0x82e5e400 // FUNCTION: SHH360 0x82e5e410 // FUNCTION: SHH360 0x82e5e420 // FUNCTION: SHH360 0x82e5e428 // FUNCTION: SHH360 0x82e5e438 // FUNCTION: SHH360 0x82e5e4d0 // FUNCTION: SHH360 0x82e5e538 // FUNCTION: SHH360 0x82e5e540 // FUNCTION: SHH360 0x82e65fb0
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, "GA_Swarm_Remove_LeftLeg", sq_idx_GA_Swarm_Remove_LeftLeg) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_LeftLeg) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_LeftLeg"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_LeftLeg) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_LeftLeg", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(0, 54, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(55, 55, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(56, 105, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(106, 106, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg, char_script_Human, TFrameRangeCondition condition(107, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_LeftLeg, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_LeftLeg) short sq_idx_GA_Swarm_Remove_RightLeg2; // FUNCTION: SHH 0x10b8c0f0 // FUNCTION: SHH 0x10b8c140 // FUNCTION: SHH 0x10b8c1e0 // FUNCTION: SHH 0x10b8c400 // FUNCTION: SHH 0x10b8c420 // FUNCTION: SHH 0x10b8c4e0 // FUNCTION: SHH 0x10b8c510 // FUNCTION: SHH 0x10b8c540 // FUNCTION: SHH 0x10b8c560 // FUNCTION: SHH 0x10b8c590 // FUNCTION: SHH 0x10b8c600 // FUNCTION: SHH 0x10b8c660 // FUNCTION: SHH 0x10b8c680 // FUNCTION: SHH360 0x82e66000 // FUNCTION: SHH360 0x82e685a0 // FUNCTION: SHH360 0x82e62130 // FUNCTION: SHH360 0x82e5e548 // FUNCTION: SHH360 0x82e5e550 // FUNCTION: SHH360 0x82e5e618 // FUNCTION: SHH360 0x82e5e628 // FUNCTION: SHH360 0x82e5e638 // FUNCTION: SHH360 0x82e5e640 // FUNCTION: SHH360 0x82e5e650 // FUNCTION: SHH360 0x82e5e6e8 // FUNCTION: SHH360 0x82e5e750 // FUNCTION: SHH360 0x82e5e758 // FUNCTION: SHH360 0x82e66068
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, "GA_Swarm_Remove_RightLeg2", sq_idx_GA_Swarm_Remove_RightLeg2) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_RightLeg2) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_RightLeg2"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_RightLeg2) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_RightLeg2", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(0, 57, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(58, 58, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(59, 108, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(109, 109, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_RightLeg2, char_script_Human, TFrameRangeCondition condition(110, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_RightLeg2, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_RightLeg2) short sq_idx_GA_Swarm_Remove_LeftLeg2; // FUNCTION: SHH 0x10b8c6b0 // FUNCTION: SHH 0x10b8c700 // FUNCTION: SHH 0x10b8c7a0 // FUNCTION: SHH 0x10b8c9c0 // FUNCTION: SHH 0x10b8c9e0 // FUNCTION: SHH 0x10b8caa0 // FUNCTION: SHH 0x10b8cad0 // FUNCTION: SHH 0x10b8cb00 // FUNCTION: SHH 0x10b8cb20 // FUNCTION: SHH 0x10b8cb50 // FUNCTION: SHH 0x10b8cbc0 // FUNCTION: SHH 0x10b8cc20 // FUNCTION: SHH 0x10b8cc40 // FUNCTION: SHH360 0x82e660b8 // FUNCTION: SHH360 0x82e68620 // FUNCTION: SHH360 0x82e62330 // FUNCTION: SHH360 0x82e5e760 // FUNCTION: SHH360 0x82e5e768 // FUNCTION: SHH360 0x82e5e830 // FUNCTION: SHH360 0x82e5e840 // FUNCTION: SHH360 0x82e5e850 // FUNCTION: SHH360 0x82e5e858 // FUNCTION: SHH360 0x82e5e868 // FUNCTION: SHH360 0x82e5e900 // FUNCTION: SHH360 0x82e5e968 // FUNCTION: SHH360 0x82e5e970 // FUNCTION: SHH360 0x82e66120
SCRIPT_SEQUENCE(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, "GA_Swarm_Remove_LeftLeg2", sq_idx_GA_Swarm_Remove_LeftLeg2) SCRIPT_SEQUENCE_INIT(seq_GA_Swarm_Remove_LeftLeg2) m_ScriptBinds.Add(TString("charSwarm")); m_defaultCategory.Set(_sqcat_fullycommitted); m_defaultCategory.Set(_sqcat_grab); m_defaultCategory.Set(_sqcat_attack); m_animName = "GA_Grapple_BugRemove_LeftLeg2"; SCRIPT_SEQUENCE_EVENTS(seq_GA_Swarm_Remove_LeftLeg2) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TDummyCondition condition, ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.swarmAttachID = c.Swarm_GetNextOccupiedAttachment(-1); c.swarmID = c.Swarm_GetBugOnAttachment(c.swarmAttachID); c.Swarm_DetachBugOnAttachment(c.swarmAttachID); c.Swarm_ClaimOrUnClaimBone(true, c.swarmAttachID, c.swarmID); c.Target_Trans("GR_Swarm_Remove_LeftLeg2", 0, 0, false, c.swarmID, 1.0f, false, 0); c.Grapple_GrabTarget(c.swarmID, false, false, false); c.iButtonPressCounter = 0;) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(0, 65, -1), ) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(66, 66, 0), c.DisplayButtonPressPrompt(true, -1);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(67, 116, -1), if (c.iButtonPressCounter == 0 && c.gbCommand_WasOn(c.iButtonPressID, 6, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; c.Stun_ChangeTarget(-200.0f, -1); c.DisplayButtonPressPrompt(false, -1); }) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(117, 117, 0), if (c.iButtonPressCounter == 0) { c.DisplayButtonPressPrompt(false, -1); } c.Grapple_Release(); c.Swarm_ClaimOrUnClaimBone(false, c.swarmAttachID, c.swarmID);) SCRIPT_SEQUENCE_EVENT(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human, TFrameRangeCondition condition(118, -1, -1), ) SCRIPT_SEQUENCE_TICK(seq_GA_Swarm_Remove_LeftLeg2, char_script_Human) SCRIPT_SEQUENCE_INSTANCE(seq_GA_Swarm_Remove_LeftLeg2) // FUNCTION: SHH 0x10b8cc70 // FUNCTION: SHH 0x10b8ccc0 // FUNCTION: SHH 0x10b8cd60 // FUNCTION: SHH 0x10b8cf80 // FUNCTION: SHH 0x10b8cfa0 // FUNCTION: SHH 0x10b8d060 // FUNCTION: SHH 0x10b8d090 // FUNCTION: SHH 0x10b8d0c0 // FUNCTION: SHH 0x10b8d0e0 // FUNCTION: SHH 0x10b8d110 // FUNCTION: SHH 0x10b8d180 // FUNCTION: SHH 0x10b8d1e0 // FUNCTION: SHH 0x10b8d200 // FUNCTION: SHH360 0x82e66170 // FUNCTION: SHH360 0x82e686a0 // FUNCTION: SHH360 0x82e62530 // FUNCTION: SHH360 0x82e5e978 // FUNCTION: SHH360 0x82e5e980 // FUNCTION: SHH360 0x82e5ea48 // FUNCTION: SHH360 0x82e5ea58 // FUNCTION: SHH360 0x82e5ea68 // FUNCTION: SHH360 0x82e5ea70 // FUNCTION: SHH360 0x82e5ea80 // FUNCTION: SHH360 0x82e5eb18 // FUNCTION: SHH360 0x82e5eb80 // FUNCTION: SHH360 0x82e5eb88 // FUNCTION: SHH360 0x82e661d8















short sq_idx_Feral_ArmMaul_Takedown_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, "Feral_ArmMaul_Takedown_Knife_GR", sq_idx_Feral_ArmMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8d230 // FUNCTION: SHH360 0x82e66228

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8d280 // FUNCTION: SHH360 0x82e68720
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_ArmMaul_Pounce_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8d330 // FUNCTION: SHH360 0x82e62730
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8d410 // FUNCTION: SHH360 0x82e5eb90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SnapFriction();

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b8d430 // FUNCTION: SHH360 0x82e5eb98
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b8d470 // FUNCTION: SHH360 0x82e5ebe0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b8d4a0 // FUNCTION: SHH360 0x82e5ebf8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8d4d0 // FUNCTION: SHH360 0x82e5ec08
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Takedown_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8d4f0 // FUNCTION: SHH360 0x82e5ec10

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Takedown_Knife_GR) // FUNCTION: SHH360 0x82e66290



short sq_idx_Feral_ArmMaul_Shake_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, "Feral_ArmMaul_Shake_Knife_GR", sq_idx_Feral_ArmMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8d520 // FUNCTION: SHH360 0x82e662e0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8d570 // FUNCTION: SHH360 0x82e687a8
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_Shake_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8d630 // FUNCTION: SHH360 0x82e62820
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8d840 // FUNCTION: SHH360 0x82e5ec18
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8d860 // FUNCTION: SHH360 0x82e5ec20


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8d880 // FUNCTION: SHH360 0x82e5ec30


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 1, -1), ) // FUNCTION: SHH 0x10b8d8a0 // FUNCTION: SHH360 0x82e5ec40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(2, 2, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x10000000, TIDStringLiteral("ArmTear"), TIDStringLiteral("bind_leftforearmroll"));) // FUNCTION: SHH 0x10b8d8c0 // FUNCTION: SHH360 0x82e5ec48

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(3, 40, -1), ) // FUNCTION: SHH 0x10b8d9b0 // FUNCTION: SHH360 0x82e5ecd8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(41, 41, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x10000000, TIDStringLiteral("ArmTear"), TIDStringLiteral("bind_leftforearmroll"));) // FUNCTION: SHH 0x10b8d9d0 // FUNCTION: SHH360 0x82e5ece0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(42, -1, -1), ) // FUNCTION: SHH 0x10b8dac0 // FUNCTION: SHH360 0x82e5ed70
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shake_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8dae0 // FUNCTION: SHH360 0x82e5ed78
	c.Damage(0.6f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shake_Knife_GR) // FUNCTION: SHH360 0x82e66348



short sq_idx_Feral_ArmMaul_Knife_Hit_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, "Feral_ArmMaul_Knife_Hit_GR", sq_idx_Feral_ArmMaul_Knife_Hit_GR) // FUNCTION: SHH 0x10b8db50 // FUNCTION: SHH360 0x82e66398

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knife_Hit_GR) // FUNCTION: SHH 0x10b8dba0 // FUNCTION: SHH360 0x82e68840
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knife_Hit_GR) // FUNCTION: SHH 0x10b8dc60 // FUNCTION: SHH360 0x82e62a08
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8dd20 // FUNCTION: SHH360 0x82e5edf0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8dd40 // FUNCTION: SHH360 0x82e5edf8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8dd60 // FUNCTION: SHH360 0x82e5ee08


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8dd80 // FUNCTION: SHH360 0x82e5ee18
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knife_Hit_GR, char_script_Human) // FUNCTION: SHH 0x10b8dda0 // FUNCTION: SHH360 0x82e5ee20
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knife_Hit_GR) // FUNCTION: SHH360 0x82e66400



short sq_idx_Feral_ArmMaul_Knife_Hit2_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, "Feral_ArmMaul_Knife_Hit2_GR", sq_idx_Feral_ArmMaul_Knife_Hit2_GR) // FUNCTION: SHH 0x10b8de10 // FUNCTION: SHH360 0x82e66450

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knife_Hit2_GR) // FUNCTION: SHH 0x10b8de60 // FUNCTION: SHH360 0x82e688d8
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knife_Hit2_GR) // FUNCTION: SHH 0x10b8df20 // FUNCTION: SHH360 0x82e62ae0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8dfe0 // FUNCTION: SHH360 0x82e5ee98
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e000 // FUNCTION: SHH360 0x82e5eea0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e020 // FUNCTION: SHH360 0x82e5eeb0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e040 // FUNCTION: SHH360 0x82e5eec0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knife_Hit2_GR, char_script_Human) // FUNCTION: SHH 0x10b8e060 // FUNCTION: SHH360 0x82e5eec8
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knife_Hit2_GR) // FUNCTION: SHH360 0x82e664b8



short sq_idx_Feral_ArmMaul_Knife_Hit3_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, "Feral_ArmMaul_Knife_Hit3_GR", sq_idx_Feral_ArmMaul_Knife_Hit3_GR) // FUNCTION: SHH 0x10b8e0d0 // FUNCTION: SHH360 0x82e66508

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knife_Hit3_GR) // FUNCTION: SHH 0x10b8e120 // FUNCTION: SHH360 0x82e68970
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knife_Hit3_GR) // FUNCTION: SHH 0x10b8e1e0 // FUNCTION: SHH360 0x82e62bb8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8e2a0 // FUNCTION: SHH360 0x82e5ef40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e2c0 // FUNCTION: SHH360 0x82e5ef48


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b8e2e0 // FUNCTION: SHH360 0x82e5ef58


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e300 // FUNCTION: SHH360 0x82e5ef60
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knife_Hit3_GR, char_script_Human) // FUNCTION: SHH 0x10b8e320 // FUNCTION: SHH360 0x82e5ef68


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knife_Hit3_GR) // FUNCTION: SHH360 0x82e66570



short sq_idx_Feral_ArmMaul_Pipe_Hit_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, "Feral_ArmMaul_Pipe_Hit_GR", sq_idx_Feral_ArmMaul_Pipe_Hit_GR) // FUNCTION: SHH 0x10b8e350 // FUNCTION: SHH360 0x82e665c0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Pipe_Hit_GR) // FUNCTION: SHH 0x10b8e3a0 // FUNCTION: SHH360 0x82e68a08
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Pipe_Hit_GR) // FUNCTION: SHH 0x10b8e460 // FUNCTION: SHH360 0x82e62c90
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8e520 // FUNCTION: SHH360 0x82e5ef70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e540 // FUNCTION: SHH360 0x82e5ef78


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e560 // FUNCTION: SHH360 0x82e5ef88


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e580 // FUNCTION: SHH360 0x82e5ef98
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Pipe_Hit_GR, char_script_Human) // FUNCTION: SHH 0x10b8e5a0 // FUNCTION: SHH360 0x82e5efa0
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Pipe_Hit_GR) // FUNCTION: SHH360 0x82e66628



short sq_idx_Feral_ArmMaul_Pipe_Hit2_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, "Feral_ArmMaul_Pipe_Hit2_GR", sq_idx_Feral_ArmMaul_Pipe_Hit2_GR) // FUNCTION: SHH 0x10b8e610 // FUNCTION: SHH360 0x82e66678

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Pipe_Hit2_GR) // FUNCTION: SHH 0x10b8e660 // FUNCTION: SHH360 0x82e68aa0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Pipe_Hit2_GR) // FUNCTION: SHH 0x10b8e720 // FUNCTION: SHH360 0x82e62d68
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8e7e0 // FUNCTION: SHH360 0x82e5f018
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e800 // FUNCTION: SHH360 0x82e5f020


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8e820 // FUNCTION: SHH360 0x82e5f030


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8e840 // FUNCTION: SHH360 0x82e5f040
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Pipe_Hit2_GR, char_script_Human) // FUNCTION: SHH 0x10b8e860 // FUNCTION: SHH360 0x82e5f048
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Pipe_Hit2_GR) // FUNCTION: SHH360 0x82e666e0



short sq_idx_Feral_ArmMaul_Pipe_Hit3_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, "Feral_ArmMaul_Pipe_Hit3_GR", sq_idx_Feral_ArmMaul_Pipe_Hit3_GR) // FUNCTION: SHH 0x10b8e8d0 // FUNCTION: SHH360 0x82e66730

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Pipe_Hit3_GR) // FUNCTION: SHH 0x10b8e920 // FUNCTION: SHH360 0x82e68b38
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Pipe_Hit3_GR) // FUNCTION: SHH 0x10b8e9e0 // FUNCTION: SHH360 0x82e62e40
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8eaa0 // FUNCTION: SHH360 0x82e5f0c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8eac0 // FUNCTION: SHH360 0x82e5f0c8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b8eae0 // FUNCTION: SHH360 0x82e5f0d8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8eb00 // FUNCTION: SHH360 0x82e5f0e0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Pipe_Hit3_GR, char_script_Human) // FUNCTION: SHH 0x10b8eb20 // FUNCTION: SHH360 0x82e5f0e8


SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Pipe_Hit3_GR) // FUNCTION: SHH360 0x82e66798





short sq_idx_Feral_ArmMaul_Shotgun_Hit_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, "Feral_ArmMaul_Shotgun_Hit_GR", sq_idx_Feral_ArmMaul_Shotgun_Hit_GR) // FUNCTION: SHH 0x10b8eb50 // FUNCTION: SHH360 0x82e667e8

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shotgun_Hit_GR) // FUNCTION: SHH 0x10b8eba0 // FUNCTION: SHH360 0x82e68bd0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shotgun_Hit_GR) // FUNCTION: SHH 0x10b8ec60 // FUNCTION: SHH360 0x82e62f18
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8ed20 // FUNCTION: SHH360 0x82e5f0f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8ed40 // FUNCTION: SHH360 0x82e5f0f8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8ed60 // FUNCTION: SHH360 0x82e5f108


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8ed80 // FUNCTION: SHH360 0x82e5f118
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shotgun_Hit_GR, char_script_Human) // FUNCTION: SHH 0x10b8eda0 // FUNCTION: SHH360 0x82e5f120
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shotgun_Hit_GR) // FUNCTION: SHH360 0x82e66850



short sq_idx_Feral_ArmMaul_Shotgun_Hit2_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, "Feral_ArmMaul_Shotgun_Hit2_GR", sq_idx_Feral_ArmMaul_Shotgun_Hit2_GR) // FUNCTION: SHH 0x10b8ee10 // FUNCTION: SHH360 0x82e668a0

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shotgun_Hit2_GR) // FUNCTION: SHH 0x10b8ee60 // FUNCTION: SHH360 0x82e68c68
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shotgun_Hit2_GR) // FUNCTION: SHH 0x10b8ef20 // FUNCTION: SHH360 0x82e62ff0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8efe0 // FUNCTION: SHH360 0x82e5f198
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8f000 // FUNCTION: SHH360 0x82e5f1a0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8f020 // FUNCTION: SHH360 0x82e5f1b0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8f040 // FUNCTION: SHH360 0x82e5f1c0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shotgun_Hit2_GR, char_script_Human) // FUNCTION: SHH 0x10b8f060 // FUNCTION: SHH360 0x82e5f1c8
	c.Damage(0.06f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shotgun_Hit2_GR) // FUNCTION: SHH360 0x82e66908



short sq_idx_Feral_ArmMaul_Shotgun_Hit3_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, "Feral_ArmMaul_Shotgun_Hit3_GR", sq_idx_Feral_ArmMaul_Shotgun_Hit3_GR) // FUNCTION: SHH 0x10b8f0d0 // FUNCTION: SHH360 0x82e66958

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Shotgun_Hit3_GR) // FUNCTION: SHH 0x10b8f120 // FUNCTION: SHH360 0x82e68d00
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_ShakeHit_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Shotgun_Hit3_GR) // FUNCTION: SHH 0x10b8f1e0 // FUNCTION: SHH360 0x82e630c8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8f2a0 // FUNCTION: SHH360 0x82e5f240
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.iButtonPressCounter = 0;) // FUNCTION: SHH 0x10b8f2c0 // FUNCTION: SHH360 0x82e5f248


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b8f2e0 // FUNCTION: SHH360 0x82e5f258


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8f300 // FUNCTION: SHH360 0x82e5f260
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Shotgun_Hit3_GR, char_script_Human) // FUNCTION: SHH 0x10b8f320 // FUNCTION: SHH360 0x82e5f268

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Shotgun_Hit3_GR) // FUNCTION: SHH360 0x82e669c0




short sq_idx_Feral_ArmMaul_Knockoff_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, "Feral_ArmMaul_Knockoff_Knife_GR", sq_idx_Feral_ArmMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b8f350 // FUNCTION: SHH360 0x82e66a10

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b8f3a0 // FUNCTION: SHH360 0x82e68d98
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_ArmMaul_KnockOff_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b8f450 // FUNCTION: SHH360 0x82e631a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8f5b0 // FUNCTION: SHH360 0x82e5f270
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b8f5d0 // FUNCTION: SHH360 0x82e5f278



	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b8f600 // FUNCTION: SHH360 0x82e5f290


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 72, -1), ) // FUNCTION: SHH 0x10b8f630 // FUNCTION: SHH360 0x82e5f2b0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(73, 73, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10b8f650 // FUNCTION: SHH360 0x82e5f2b8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(74, -1, -1), ) // FUNCTION: SHH 0x10b8f670 // FUNCTION: SHH360 0x82e5f2c0
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Knockoff_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8f690 // FUNCTION: SHH360 0x82e5f2c8

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Knockoff_Knife_GR) // FUNCTION: SHH360 0x82e66a78



short sq_idx_Feral_ArmMaul_Finisher_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, "Feral_ArmMaul_Finisher_Knife_GR", sq_idx_Feral_ArmMaul_Finisher_Knife_GR) // FUNCTION: SHH 0x10b8f6c0 // FUNCTION: SHH360 0x82e66ac8

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Finisher_Knife_GR) // FUNCTION: SHH 0x10b8f710 // FUNCTION: SHH360 0x82e68e20
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_ArmMaul_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Finisher_Knife_GR) // FUNCTION: SHH 0x10b8f7d0 // FUNCTION: SHH360 0x82e632f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8f930 // FUNCTION: SHH360 0x82e5f2d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_ArmMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b8f950 // FUNCTION: SHH360 0x82e5f2d8
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_DisableInventoryWheel(false);) // FUNCTION: SHH 0x10b8f980
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 59, -1), ) // FUNCTION: SHH 0x10b8f9a0 // FUNCTION: SHH360 0x82e5f2f8
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TFrameRangeCondition condition(60, 60, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH360 0x82e5f300
#else
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.Hud_DisableInventoryWheel(true); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b8f9c0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human, TFrameRangeCondition condition(61, 125, -1), ) // FUNCTION: SHH 0x10b8fac0 // FUNCTION: SHH360 0x82e5f390
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Finisher_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8fae0 // FUNCTION: SHH360 0x82e5f398
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Finisher_Knife_GR) // FUNCTION: SHH360 0x82e66b30
short sq_idx_Feral_ArmMaul_Death_Idle_GR;
SCRIPT_SEQUENCE(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, "Feral_ArmMaul_Death_Idle_GR", sq_idx_Feral_ArmMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b8fb10 // FUNCTION: SHH360 0x82e66b80

SCRIPT_SEQUENCE_INIT(seq_Feral_ArmMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b8fb60 // FUNCTION: SHH360 0x82e68eb8
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_FRL_ArmMaul_DeathIdle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_ArmMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b8fc00 // FUNCTION: SHH360 0x82e63438

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8fca0 // FUNCTION: SHH360 0x82e5f3a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b8fcc0 // FUNCTION: SHH360 0x82e5f3a8

	SCRIPT_SEQUENCE_EVENT(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8fce0 // FUNCTION: SHH360 0x82e5f3b8
SCRIPT_SEQUENCE_TICK(seq_Feral_ArmMaul_Death_Idle_GR, char_script_Human) // FUNCTION: SHH 0x10b8fd00 // FUNCTION: SHH360 0x82e5f3c0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_ArmMaul_Death_Idle_GR) // FUNCTION: SHH360 0x82e66be8







short sq_idx_Feral_FaceMaul_Takedown_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, "Feral_FaceMaul_Takedown_Knife_GR", sq_idx_Feral_FaceMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8fd30 // FUNCTION: SHH360 0x82e66c38

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8fd80 // FUNCTION: SHH360 0x82e68f38
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_FrontMaul_Pounce_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_Knife_GR) // FUNCTION: SHH 0x10b8fe30 // FUNCTION: SHH360 0x82e634f8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b8fef0 // FUNCTION: SHH360 0x82e5f3c8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.SnapFriction();

		c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b8ff10 // FUNCTION: SHH360 0x82e5f3d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b8ff50 // FUNCTION: SHH360 0x82e5f418


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b8ff80 // FUNCTION: SHH360 0x82e5f430
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b8ffa0 // FUNCTION: SHH360 0x82e5f438

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_Knife_GR) // FUNCTION: SHH360 0x82e66ca0



short sq_idx_Feral_FaceMaul_Shake_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, "Feral_FaceMaul_Shake_Knife_GR", sq_idx_Feral_FaceMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b8ffd0 // FUNCTION: SHH360 0x82e66cf0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b90020 // FUNCTION: SHH360 0x82e68fc0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Shake_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_Knife_GR) // FUNCTION: SHH 0x10b900e0 // FUNCTION: SHH360 0x82e635d0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b90220 // FUNCTION: SHH360 0x82e5f440
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), char_script_BaseCharacter::iButtonPressCounter = 0; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90240 // FUNCTION: SHH360 0x82e5f448



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b90340 // FUNCTION: SHH360 0x82e5f4e8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90360 // FUNCTION: SHH360 0x82e5f4f0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b90450 // FUNCTION: SHH360 0x82e5f580
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b90470 // FUNCTION: SHH360 0x82e5f588
	c.Damage(0.3f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_Knife_GR) // FUNCTION: SHH360 0x82e66d58



short sq_idx_Feral_FaceMaul_Knockoff_Knife_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, "Feral_FaceMaul_Knockoff_Knife_GR", sq_idx_Feral_FaceMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b904e0 // FUNCTION: SHH360 0x82e66da8

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b90530 // FUNCTION: SHH360 0x82e69058
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_FrontMaul_KnockOff_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_Knife_GR) // FUNCTION: SHH 0x10b905e0 // FUNCTION: SHH360 0x82e63710
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b906c0 // FUNCTION: SHH360 0x82e5f600
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b906e0 // FUNCTION: SHH360 0x82e5f608



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b90710 // FUNCTION: SHH360 0x82e5f620


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b90730 // FUNCTION: SHH360 0x82e5f628


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b90760 // FUNCTION: SHH360 0x82e5f648
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b90780 // FUNCTION: SHH360 0x82e5f650

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_Knife_GR) // FUNCTION: SHH360 0x82e66e10



short sq_idx_Feral_FaceMaul_Takedown_Pipe_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, "Feral_FaceMaul_Takedown_Pipe_GR", sq_idx_Feral_FaceMaul_Takedown_Pipe_GR) // FUNCTION: SHH 0x10b907b0 // FUNCTION: SHH360 0x82e66e60

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_Pipe_GR) // FUNCTION: SHH 0x10b90800 // FUNCTION: SHH360 0x82e690e0
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_FrontMaul_Pounce_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_Pipe_GR) // FUNCTION: SHH 0x10b908b0 // FUNCTION: SHH360 0x82e63800
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b90970 // FUNCTION: SHH360 0x82e5f658
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction();) // FUNCTION: SHH360 0x82e5f660
#else
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b90990
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b909d0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b90a00 // FUNCTION: SHH360 0x82e5f668
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b90a20 // FUNCTION: SHH360 0x82e5f670
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_Pipe_GR) // FUNCTION: SHH360 0x82e66ec8


short sq_idx_Feral_FaceMaul_Shake_Pipe_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, "Feral_FaceMaul_Shake_Pipe_GR", sq_idx_Feral_FaceMaul_Shake_Pipe_GR) // FUNCTION: SHH 0x10b90a50 // FUNCTION: SHH360 0x82e66f18

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_Pipe_GR) // FUNCTION: SHH 0x10b90aa0 // FUNCTION: SHH360 0x82e69168
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Shake_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_Pipe_GR) // FUNCTION: SHH 0x10b90b60 // FUNCTION: SHH360 0x82e638c0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b90ca0 // FUNCTION: SHH360 0x82e5f678
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90cc0 // FUNCTION: SHH360 0x82e5f680


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b90db0 // FUNCTION: SHH360 0x82e5f710
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b90dd0 // FUNCTION: SHH360 0x82e5f718


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b90ec0 // FUNCTION: SHH360 0x82e5f7a8
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b90ee0 // FUNCTION: SHH360 0x82e5f7b0
	c.Damage(0.3f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_Pipe_GR) // FUNCTION: SHH360 0x82e66f80



short sq_idx_Feral_FaceMaul_Knockoff_Pipe_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, "Feral_FaceMaul_Knockoff_Pipe_GR", sq_idx_Feral_FaceMaul_Knockoff_Pipe_GR) // FUNCTION: SHH 0x10b90f50 // FUNCTION: SHH360 0x82e66fd0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_Pipe_GR) // FUNCTION: SHH 0x10b90fa0 // FUNCTION: SHH360 0x82e69200
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_FrontMaul_KnockOff_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_Pipe_GR) // FUNCTION: SHH 0x10b91050 // FUNCTION: SHH360 0x82e63a00
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91130 // FUNCTION: SHH360 0x82e5f828
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b91150 // FUNCTION: SHH360 0x82e5f830



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b91180 // FUNCTION: SHH360 0x82e5f848


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b911a0 // FUNCTION: SHH360 0x82e5f850


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b911d0 // FUNCTION: SHH360 0x82e5f870
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b911f0 // FUNCTION: SHH360 0x82e5f878

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_Pipe_GR) // FUNCTION: SHH360 0x82e67038



short sq_idx_Feral_FaceMaul_Takedown_Shotgun_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, "Feral_FaceMaul_Takedown_Shotgun_GR", sq_idx_Feral_FaceMaul_Takedown_Shotgun_GR) // FUNCTION: SHH 0x10b91220 // FUNCTION: SHH360 0x82e67088

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Takedown_Shotgun_GR) // FUNCTION: SHH 0x10b91270 // FUNCTION: SHH360 0x82e69288
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_FrontMaul_Pounce_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Takedown_Shotgun_GR) // FUNCTION: SHH 0x10b91320 // FUNCTION: SHH360 0x82e63af0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b913e0 // FUNCTION: SHH360 0x82e5f880
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction();) // FUNCTION: SHH360 0x82e5f888
#else
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b91400
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b91440
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b91470 // FUNCTION: SHH360 0x82e5f890
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Takedown_Shotgun_GR, char_script_Human) // FUNCTION: SHH 0x10b91490 // FUNCTION: SHH360 0x82e5f898
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Takedown_Shotgun_GR) // FUNCTION: SHH360 0x82e670f0


short sq_idx_Feral_FaceMaul_Shake_Shotgun_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, "Feral_FaceMaul_Shake_Shotgun_GR", sq_idx_Feral_FaceMaul_Shake_Shotgun_GR) // FUNCTION: SHH 0x10b914c0 // FUNCTION: SHH360 0x82e67140

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Shake_Shotgun_GR) // FUNCTION: SHH 0x10b91510 // FUNCTION: SHH360 0x82e69310
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Shake_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Shake_Shotgun_GR) // FUNCTION: SHH 0x10b915d0 // FUNCTION: SHH360 0x82e63bb0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91710 // FUNCTION: SHH360 0x82e5f8a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b91730 // FUNCTION: SHH360 0x82e5f8a8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b91820 // FUNCTION: SHH360 0x82e5f938
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(40, 40, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckSpurt"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b91840 // FUNCTION: SHH360 0x82e5f940


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(41, -1, -1), ) // FUNCTION: SHH 0x10b91930 // FUNCTION: SHH360 0x82e5f9d0
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Shake_Shotgun_GR, char_script_Human) // FUNCTION: SHH 0x10b91950 // FUNCTION: SHH360 0x82e5f9d8
	c.Damage(0.3f, 0); if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; }



SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Shake_Shotgun_GR) // FUNCTION: SHH360 0x82e671a8



short sq_idx_Feral_FaceMaul_Knockoff_Shotgun_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, "Feral_FaceMaul_Knockoff_Shotgun_GR", sq_idx_Feral_FaceMaul_Knockoff_Shotgun_GR) // FUNCTION: SHH 0x10b919c0 // FUNCTION: SHH360 0x82e671f8

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR) // FUNCTION: SHH 0x10b91a10 // FUNCTION: SHH360 0x82e693a8
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_attack);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grab);
	m_animName = "GR_FRL_FrontMaul_KnockOff_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Knockoff_Shotgun_GR) // FUNCTION: SHH 0x10b91ac0 // FUNCTION: SHH360 0x82e63cf0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91ba0 // FUNCTION: SHH360 0x82e5fa50
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Grapple_Grab(true, false, false);) // FUNCTION: SHH 0x10b91bc0 // FUNCTION: SHH360 0x82e5fa58



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Grapple_Release();) // FUNCTION: SHH 0x10b91bf0 // FUNCTION: SHH360 0x82e5fa70


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b91c10 // FUNCTION: SHH360 0x82e5fa78


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b91c40 // FUNCTION: SHH360 0x82e5fa98
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Knockoff_Shotgun_GR, char_script_Human) // FUNCTION: SHH 0x10b91c60 // FUNCTION: SHH360 0x82e5faa0

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Knockoff_Shotgun_GR) // FUNCTION: SHH360 0x82e67260



short sq_idx_Feral_FaceMaul_Finisher_GR_Knife;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, "Feral_FaceMaul_Finisher_GR_Knife", sq_idx_Feral_FaceMaul_Finisher_GR_Knife) // FUNCTION: SHH 0x10b91c90 // FUNCTION: SHH360 0x82e672b0

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GR_Knife) // FUNCTION: SHH 0x10b91ce0 // FUNCTION: SHH360 0x82e69430
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Finisher_Knife";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GR_Knife) // FUNCTION: SHH 0x10b91da0 // FUNCTION: SHH360 0x82e63de0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b91ee0 // FUNCTION: SHH360 0x82e5faa8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b91f00 // FUNCTION: SHH360 0x82e5fab0


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b91f30 // FUNCTION: SHH360 0x82e5fad0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1")); c.Grapple_Release();) // FUNCTION: SHH 0x10b91f50 // FUNCTION: SHH360 0x82e5fad8


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human, TFrameRangeCondition condition(49, 127, -1), ) // FUNCTION: SHH 0x10b92050 // FUNCTION: SHH360 0x82e5fb70
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GR_Knife, char_script_Human) // FUNCTION: SHH 0x10b92070 // FUNCTION: SHH360 0x82e5fb78

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GR_Knife) // FUNCTION: SHH360 0x82e67318



short sq_idx_Feral_FaceMaul_Finisher_GR_Pipe;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, "Feral_FaceMaul_Finisher_GR_Pipe", sq_idx_Feral_FaceMaul_Finisher_GR_Pipe) // FUNCTION: SHH 0x10b920a0 // FUNCTION: SHH360 0x82e67368

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GR_Pipe) // FUNCTION: SHH 0x10b920f0 // FUNCTION: SHH360 0x82e694c8
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Finisher_Pipe";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GR_Pipe) // FUNCTION: SHH 0x10b921b0 // FUNCTION: SHH360 0x82e63f20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b922f0 // FUNCTION: SHH360 0x82e5fb80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b92310 // FUNCTION: SHH360 0x82e5fb88


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b92340 // FUNCTION: SHH360 0x82e5fba8
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1")); c.Grapple_Release();) // FUNCTION: SHH 0x10b92360 // FUNCTION: SHH360 0x82e5fbb0



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human, TFrameRangeCondition condition(49, 127, -1), ) // FUNCTION: SHH 0x10b92460 // FUNCTION: SHH360 0x82e5fc48
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GR_Pipe, char_script_Human) // FUNCTION: SHH 0x10b92480 // FUNCTION: SHH360 0x82e5fc50

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GR_Pipe) // FUNCTION: SHH360 0x82e673d0



short sq_idx_Feral_FaceMaul_Finisher_GR_Shotgun;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, "Feral_FaceMaul_Finisher_GR_Shotgun", sq_idx_Feral_FaceMaul_Finisher_GR_Shotgun) // FUNCTION: SHH 0x10b924b0 // FUNCTION: SHH360 0x82e67420

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Finisher_GR_Shotgun) // FUNCTION: SHH 0x10b92500 // FUNCTION: SHH360 0x82e69560
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_FrontMaul_Finisher_Shotgun";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Finisher_GR_Shotgun) // FUNCTION: SHH 0x10b925c0 // FUNCTION: SHH360 0x82e64060
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92700 // FUNCTION: SHH360 0x82e5fc58
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_Feral_FaceMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b92720 // FUNCTION: SHH360 0x82e5fc60


	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TFrameRangeCondition condition(0, 47, -1), ) // FUNCTION: SHH 0x10b92750 // FUNCTION: SHH360 0x82e5fc80
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TFrameRangeCondition condition(48, 48, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Throat_Tear"), TIDStringLiteral("bind_neck1")); c.Grapple_Release();) // FUNCTION: SHH 0x10b92770 // FUNCTION: SHH360 0x82e5fc88



	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human, TFrameRangeCondition condition(49, 127, -1), ) // FUNCTION: SHH 0x10b92870 // FUNCTION: SHH360 0x82e5fd20
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Finisher_GR_Shotgun, char_script_Human) // FUNCTION: SHH 0x10b92890 // FUNCTION: SHH360 0x82e5fd28

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Finisher_GR_Shotgun) // FUNCTION: SHH360 0x82e67488



short sq_idx_Feral_FaceMaul_Death_Idle_GR;
SCRIPT_SEQUENCE(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, "Feral_FaceMaul_Death_Idle_GR", sq_idx_Feral_FaceMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b928c0 // FUNCTION: SHH360 0x82e674d8

SCRIPT_SEQUENCE_INIT(seq_Feral_FaceMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b92910 // FUNCTION: SHH360 0x82e695f8
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_FRL_FrontMaul_DeathIdle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_FaceMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b929b0 // FUNCTION: SHH360 0x82e641a0

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92a50 // FUNCTION: SHH360 0x82e5fd30
	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b92a70 // FUNCTION: SHH360 0x82e5fd38

	SCRIPT_SEQUENCE_EVENT(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b92a90 // FUNCTION: SHH360 0x82e5fd48
SCRIPT_SEQUENCE_TICK(seq_Feral_FaceMaul_Death_Idle_GR, char_script_Human) // FUNCTION: SHH 0x10b92ab0 // FUNCTION: SHH360 0x82e5fd50

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_FaceMaul_Death_Idle_GR) // FUNCTION: SHH360 0x82e67540







short sq_idx_Feral_Back_Takedown_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Takedown_GR, char_script_Human, "Feral_Back_Takedown_GR", sq_idx_Feral_Back_Takedown_GR) // FUNCTION: SHH 0x10b92ae0 // FUNCTION: SHH360 0x82e67590

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Takedown_GR) // FUNCTION: SHH 0x10b92b30 // FUNCTION: SHH360 0x82e69678
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_FRL_BackMaul_Pounce";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Takedown_GR) // FUNCTION: SHH 0x10b92be0 // FUNCTION: SHH360 0x82e64260
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92ca0 // FUNCTION: SHH360 0x82e5fd58
#ifndef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 1.0f);) // FUNCTION: SHH 0x10b92cc0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b92cf0
#endif
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Takedown_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b92d20 // FUNCTION: SHH360 0x82e5fd60
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Takedown_GR, char_script_Human) // FUNCTION: SHH 0x10b92d40 // FUNCTION: SHH360 0x82e5fd68
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Takedown_GR) // FUNCTION: SHH360 0x82e675f8
short sq_idx_Feral_Back_Shake_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Shake_GR, char_script_Human, "Feral_Back_Shake_GR", sq_idx_Feral_Back_Shake_GR) // FUNCTION: SHH 0x10b92d70 // FUNCTION: SHH360 0x82e67648

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Shake_GR) // FUNCTION: SHH 0x10b92dc0 // FUNCTION: SHH360 0x82e69700
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_BackMaul_Shake";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Shake_GR) // FUNCTION: SHH 0x10b92e80 // FUNCTION: SHH360 0x82e64308
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b92f40 // FUNCTION: SHH360 0x82e5fd70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Shoulder"), TIDStringLiteral("neck1"));) // FUNCTION: SHH 0x10b92f60 // FUNCTION: SHH360 0x82e5fd78


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnFront_GetUp, 10, 0, false);) // FUNCTION: SHH 0x10b93050 // FUNCTION: SHH360 0x82e5fe08


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Shake_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93080 // FUNCTION: SHH360 0x82e5fe28
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Shake_GR, char_script_Human) // FUNCTION: SHH 0x10b930a0 // FUNCTION: SHH360 0x82e5fe30
	c.Damage(1.0f, 0);

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Shake_GR) // FUNCTION: SHH360 0x82e676b0



short sq_idx_Feral_Back_Dismount_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Dismount_GR, char_script_Human, "Feral_Back_Dismount_GR", sq_idx_Feral_Back_Dismount_GR) // FUNCTION: SHH 0x10b930e0 // FUNCTION: SHH360 0x82e67700

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Dismount_GR) // FUNCTION: SHH 0x10b93130 // FUNCTION: SHH360 0x82e69798
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_BackMaul_Dismount";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Dismount_GR) // FUNCTION: SHH 0x10b931f0 // FUNCTION: SHH360 0x82e643e0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93290 // FUNCTION: SHH360 0x82e5fe70
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b932b0 // FUNCTION: SHH360 0x82e5fe78


	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Dismount_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b932e0 // FUNCTION: SHH360 0x82e5fe88
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Dismount_GR, char_script_Human) // FUNCTION: SHH 0x10b93300 // FUNCTION: SHH360 0x82e5fe90

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Dismount_GR) // FUNCTION: SHH360 0x82e67768



short sq_idx_Feral_Back_Finisher_GR;
SCRIPT_SEQUENCE(seq_Feral_Back_Finisher_GR, char_script_Human, "Feral_Back_Finisher_GR", sq_idx_Feral_Back_Finisher_GR) // FUNCTION: SHH 0x10b93330 // FUNCTION: SHH360 0x82e677b8

SCRIPT_SEQUENCE_INIT(seq_Feral_Back_Finisher_GR) // FUNCTION: SHH 0x10b93380 // FUNCTION: SHH360 0x82e69830
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_animName = "GR_FRL_BackMaul_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_Back_Finisher_GR) // FUNCTION: SHH 0x10b93440 // FUNCTION: SHH360 0x82e644a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93580 // FUNCTION: SHH360 0x82e5fe98
#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.PlayDialogLine("PGH", 0, true, true, 0);
		c.Blend(sq_idx_Feral_BackMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH360 0x82e5fea0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH360 0x82e5ff10
#else
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.PlayDialogLine("PGH", 0, true, true, 0);
		c.Blend(sq_idx_Feral_BackMaul_Death_Idle_GR, 0, 0, false);) // FUNCTION: SHH 0x10b935a0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TFrameRangeCondition condition(0, 99, -1), ) // FUNCTION: SHH 0x10b935f0
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TFrameRangeCondition condition(100, 100, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10b93610
	SCRIPT_SEQUENCE_EVENT(seq_Feral_Back_Finisher_GR, char_script_Human, TFrameRangeCondition condition(101, -1, -1), ) // FUNCTION: SHH 0x10b93630
#endif
SCRIPT_SEQUENCE_TICK(seq_Feral_Back_Finisher_GR, char_script_Human) // FUNCTION: SHH 0x10b93650 // FUNCTION: SHH360 0x82e5ff18
SCRIPT_SEQUENCE_INSTANCE(seq_Feral_Back_Finisher_GR) // FUNCTION: SHH360 0x82e67820
short sq_idx_Feral_BackMaul_Death_Idle_GR;
SCRIPT_SEQUENCE(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, "Feral_BackMaul_Death_Idle_GR", sq_idx_Feral_BackMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b93680 // FUNCTION: SHH360 0x82e67870

SCRIPT_SEQUENCE_INIT(seq_Feral_BackMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b936d0 // FUNCTION: SHH360 0x82e698c8
	m_ScriptBinds.Add(TString("charFeral"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_FRL_BackMaul_DeathIdle";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Feral_BackMaul_Death_Idle_GR) // FUNCTION: SHH 0x10b93770 // FUNCTION: SHH360 0x82e64560

	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93810 // FUNCTION: SHH360 0x82e5ff20
	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b93830 // FUNCTION: SHH360 0x82e5ff28


	SCRIPT_SEQUENCE_EVENT(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93850 // FUNCTION: SHH360 0x82e5ff38
SCRIPT_SEQUENCE_TICK(seq_Feral_BackMaul_Death_Idle_GR, char_script_Human) // FUNCTION: SHH 0x10b93870 // FUNCTION: SHH360 0x82e5ff40

SCRIPT_SEQUENCE_INSTANCE(seq_Feral_BackMaul_Death_Idle_GR) // FUNCTION: SHH360 0x82e678d8









short sq_idx_AxeHead_Suspend_Grab_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Grab_GR, char_script_Human, "AxeHead_Suspend_Grab_GR", sq_idx_AxeHead_Suspend_Grab_GR) // FUNCTION: SHH 0x10b938a0 // FUNCTION: SHH360 0x82e67928
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Grab_GR) // FUNCTION: SHH 0x10b938f0 // FUNCTION: SHH360 0x82e69948
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Grab";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Grab_GR) // FUNCTION: SHH 0x10b93980 // FUNCTION: SHH360 0x82e64620
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93a40 // FUNCTION: SHH360 0x82e5ff48
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Inventory_FadeDown(-1.0f);
		c.SnapFriction();) // FUNCTION: SHH 0x10b93a60 // FUNCTION: SHH360 0x82e5ff50
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Suspend_Loop_GR, 0, 10, false);) // FUNCTION: SHH 0x10b93a90 // FUNCTION: SHH360 0x82e5ff90
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Grab_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93ac0 // FUNCTION: SHH360 0x82e5ffb0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Grab_GR, char_script_Human) // FUNCTION: SHH 0x10b93ae0 // FUNCTION: SHH360 0x82e5ffb8
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Grab_GR) // FUNCTION: SHH360 0x82e67990



short sq_idx_AxeHead_Suspend_Loop_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Loop_GR, char_script_Human, "AxeHead_Suspend_Loop_GR", sq_idx_AxeHead_Suspend_Loop_GR) // FUNCTION: SHH 0x10b93b10 // FUNCTION: SHH360 0x82e679e0
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Loop_GR) // FUNCTION: SHH 0x10b93b60 // FUNCTION: SHH360 0x82e699b8
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Hold";
	m_speed = 1.25f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Loop_GR) // FUNCTION: SHH 0x10b93c00 // FUNCTION: SHH360 0x82e646f8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b93ce0 // FUNCTION: SHH360 0x82e5ffc0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); c.Target_Trans("AxeHead_Suspend_Loop_GA", 0, 0, false, 0, 0.0f, false, 0); c.iButtonPressCounter = 0; c.DisplayButtonPressPrompt(true, -1);) // FUNCTION: SHH 0x10b93d00 // FUNCTION: SHH360 0x82e5ffc8







#ifdef _XBOX
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 7) { c.Blend(sq_idx_AxeHead_Suspend_Release_GR, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_Suspend_FinisherA_GR, 0, 10, false); }) // FUNCTION: SHH360 0x82e60048
#else
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if (c.iButtonPressCounter > 6) { c.Blend(sq_idx_AxeHead_Suspend_Release_GR, 0, 10, false); } else { c.Blend(sq_idx_AxeHead_Suspend_FinisherA_GR, 0, 10, false); }) // FUNCTION: SHH 0x10b93d60
#endif




	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b93db0 // FUNCTION: SHH360 0x82e60080
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Loop_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b93de0 // FUNCTION: SHH360 0x82e60090
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Loop_GR, char_script_Human) // FUNCTION: SHH 0x10b93e00 // FUNCTION: SHH360 0x82e60098
#ifdef _XBOX
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; } if (c.iButtonPressCounter > 7) { c.Trans(sq_idx_AxeHead_Suspend_Release_GR, 6, 0, 0.0f, false); }
#else
	if (c.gbCommand_WasOn(c.iButtonPressID, 0, 0, 2)) { c.iButtonPressCounter = c.iButtonPressCounter + 1; } if (c.iButtonPressCounter > 6) { c.Trans(sq_idx_AxeHead_Suspend_Release_GR, 6, 0, 0.0f, false); }
#endif

SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Loop_GR) // FUNCTION: SHH360 0x82e67a48



short sq_idx_AxeHead_Suspend_Release_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_Release_GR, char_script_Human, "AxeHead_Suspend_Release_GR", sq_idx_AxeHead_Suspend_Release_GR) // FUNCTION: SHH 0x10b93e80 // FUNCTION: SHH360 0x82e67a98
SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_Release_GR) // FUNCTION: SHH 0x10b93ed0 // FUNCTION: SHH360 0x82e69a38
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Release";
	m_speed = 1.15f;
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_Release_GR) // FUNCTION: SHH 0x10b93f70 // FUNCTION: SHH360 0x82e647e8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b940f0 // FUNCTION: SHH360 0x82e60128
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Target_Trans("AxeHead_Suspend_Release_GA", 6, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b94110 // FUNCTION: SHH360 0x82e60130
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Inventory_FadeUp(-1.0f);) // FUNCTION: SHH 0x10b94150 // FUNCTION: SHH360 0x82e60180

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.Grapple_Release();
		c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b94180 // FUNCTION: SHH360 0x82e60190
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TFrameRangeCondition condition(0, 135, -1), ) // FUNCTION: SHH 0x10b941b0 // FUNCTION: SHH360 0x82e601d0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TFrameRangeCondition condition(136, 136, 0), ) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_Release_GR, char_script_Human, TFrameRangeCondition condition(137, -1, -1), ) // FUNCTION: SHH 0x10b941d0 // FUNCTION: SHH 0x10b941f0 // FUNCTION: SHH360 0x82e601d8 // FUNCTION: SHH360 0x82e601e0
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_Release_GR, char_script_Human) // FUNCTION: SHH 0x10b94210 // FUNCTION: SHH360 0x82e601e8
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_Release_GR) // FUNCTION: SHH360 0x82e67b00



short sq_idx_AxeHead_Suspend_FinisherA_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, "AxeHead_Suspend_FinisherA_GR", sq_idx_AxeHead_Suspend_FinisherA_GR) // FUNCTION: SHH 0x10b94240 // FUNCTION: SHH360 0x82e67b50

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherA_GR) // FUNCTION: SHH 0x10b94290 // FUNCTION: SHH360 0x82e69ab8
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_Finisher";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherA_GR) // FUNCTION: SHH 0x10b94320 // FUNCTION: SHH360 0x82e65ad0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b94540 // FUNCTION: SHH360 0x82e601f0
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Target_Trans("AxeHead_Suspend_FinisherA_GA", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b94560 // FUNCTION: SHH360 0x82e601f8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_AxeHead_Suspend_FinisherB_GR, 0, 10, false);) // FUNCTION: SHH 0x10b945a0 // FUNCTION: SHH360 0x82e60248

	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.Hud_DisableInventoryWheel(false);) // FUNCTION: SHH 0x10b945d0 // FUNCTION: SHH360 0x82e60268


	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(0, 100, -1), ) // FUNCTION: SHH 0x10b945f0 // FUNCTION: SHH360 0x82e60278
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(101, 101, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SplitBody"), TIDStringLiteral("bind_spine3")); c.bDoNotPlayDeathDialog = true; GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("GushSpine3"), TIDStringLiteral("bind_spine3")); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("GushSpine4"), TIDStringLiteral("bind_spine4")); int tbTorsoBound = c.CreateBoundToBoneCharacterProxyBoundCapsule(true, 5.0f, TVector(0.0f, -10.0f, 2.0f), TVector(0.0f, 10.0f, 2.0f), TIDStringLiteral("bind_spine4"), TVector::ZERO); c.AddBoundToWorld(tbTorsoBound); c.Health_SetAmount(1.0f); c.Hud_DisableInventoryWheel(true);) // FUNCTION: SHH 0x10b94610 // FUNCTION: SHH360 0x82e64958








	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(102, 345, -1), ) // FUNCTION: SHH 0x10b94a50 // FUNCTION: SHH360 0x82e60280
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(346, 346, 0), c.FX_ScreenShake(0, 0.3f, 3.0f, 15.0f, 0.2f);) // FUNCTION: SHH 0x10b94a70 // FUNCTION: SHH360 0x82e60288
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human, TFrameRangeCondition condition(346, -1, -1), ) // FUNCTION: SHH 0x10b94ac0 // FUNCTION: SHH360 0x82e602b8
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherA_GR, char_script_Human) // FUNCTION: SHH 0x10b94ae0 // FUNCTION: SHH360 0x82e602c0
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherA_GR) // FUNCTION: SHH360 0x82e67bb8



short sq_idx_AxeHead_Suspend_FinisherB_GR;
SCRIPT_SEQUENCE(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, "AxeHead_Suspend_FinisherB_GR", sq_idx_AxeHead_Suspend_FinisherB_GR) // FUNCTION: SHH 0x10b94b10 // FUNCTION: SHH360 0x82e67c08

SCRIPT_SEQUENCE_INIT(seq_AxeHead_Suspend_FinisherB_GR) // FUNCTION: SHH 0x10b94b60 // FUNCTION: SHH360 0x82e69b28
	m_ScriptBinds.Add(TString("charAxehead"));
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_animName = "GR_AHD_Choke_DeathIdle";
SCRIPT_SEQUENCE_EVENTS(seq_AxeHead_Suspend_FinisherB_GR) // FUNCTION: SHH 0x10b94bf0 // FUNCTION: SHH360 0x82e64b88
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b94c90 // FUNCTION: SHH360 0x82e602c8
	SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Target_Trans("AxeHead_Suspend_FinisherB_GA", 0, 0, false, 0, 0.0f, false, 0);
		c.iOverrideDeathTicks = -1;
		c.Death_KillCharacter(false);
		c.Grapple_Release();) SCRIPT_SEQUENCE_EVENT(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b94cb0 // FUNCTION: SHH 0x10b94d10 // FUNCTION: SHH360 0x82e602d0 // FUNCTION: SHH360 0x82e60348
SCRIPT_SEQUENCE_TICK(seq_AxeHead_Suspend_FinisherB_GR, char_script_Human) // FUNCTION: SHH 0x10b94d30 // FUNCTION: SHH360 0x82e60350
SCRIPT_SEQUENCE_INSTANCE(seq_AxeHead_Suspend_FinisherB_GR) // FUNCTION: SHH360 0x82e67c70









short sq_idx_GR_NDL_Grab_Connect;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Connect, char_script_Human, "GR_NDL_Grab_Connect", sq_idx_GR_NDL_Grab_Connect) // FUNCTION: SHH 0x10b94d60 // FUNCTION: SHH360 0x82e67cc0

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Connect) // FUNCTION: SHH 0x10b94db0 // FUNCTION: SHH360 0x82e69b98
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Grab";


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Connect) // FUNCTION: SHH 0x10b94e50 // FUNCTION: SHH360 0x82e64c48
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b94f10 // FUNCTION: SHH360 0x82e60358
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.SnapFriction(); if (!c.Target_CurSequence_Named("GA_NDL_Grab_Connect", 0) || c.GetCharacterClass(0) == 2) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b94f30 // FUNCTION: SHH360 0x82e60360







	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b94f80 // FUNCTION: SHH360 0x82e603d8


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Connect, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b94fb0 // FUNCTION: SHH360 0x82e603e8
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Connect, char_script_Human) // FUNCTION: SHH 0x10b94fd0 // FUNCTION: SHH360 0x82e603f0

SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Connect) // FUNCTION: SHH360 0x82e67d28



short sq_idx_GR_NDL_Grab_Struggle;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Struggle, char_script_Human, "GR_NDL_Grab_Struggle", sq_idx_GR_NDL_Grab_Struggle) // FUNCTION: SHH 0x10b95000 // FUNCTION: SHH360 0x82e67d78

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Struggle) // FUNCTION: SHH 0x10b95050 // FUNCTION: SHH360 0x82e69c18
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Struggle";
	m_speed = 0.3f;


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Struggle) // FUNCTION: SHH 0x10b95100 // FUNCTION: SHH360 0x82e64d20
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b951e0 // FUNCTION: SHH360 0x82e603f8
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.tTicksSpentInSeq = 0; c.tTicksUntilNextSeqEvent = 0; c.rHumanGrapplePowerPool = -2.5f; c.bInitialSeqValues = true; c.Grapple_Grab(true, false, false); c.Target_Trans("GA_NDL_Grab_Struggle", 0, 0, false, 0, 0.0f, false, 0); if (c.Player_Controlled() && c.GetID() == c.GetPlayerID()) { c.DisplayButtonPressPrompt(true, -1); }) // FUNCTION: SHH 0x10b95200 // FUNCTION: SHH360 0x82e60400








	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.DisplayButtonPressPrompt(false, -1);) // FUNCTION: SHH 0x10b952c0 // FUNCTION: SHH360 0x82e604f0


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), if ((c.tTicksSpentInSeq >= 200)) { c.Blend(sq_idx_GR_NDL_Grab_Win, 0, 0, false); } else { c.Blend(sq_idx_GR_NDL_Grab_Fail, 0, 0, false); }) // FUNCTION: SHH 0x10b952f0 // FUNCTION: SHH360 0x82e60500




	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Struggle, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b95350 // FUNCTION: SHH360 0x82e60568
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Struggle, char_script_Human) // FUNCTION: SHH 0x10b95370 // FUNCTION: SHH360 0x82e60570
	c.tTicksSpentInSeq++;
	c.tTicksUntilNextSeqEvent++;
	if (!c.Player_Controlled() || c.GetID() != c.GetPlayerID() || (c.Player_Controlled() && c.GetID() == c.GetPlayerID() && c.gbCommand_WasOn(char_script_BaseCharacter::iButtonPressID, 0, 0, 2)))
	{
		c.rHumanGrapplePowerPool += 1.0f;
	}
	if (c.bInitialSeqValues)
	{
		c.rEnemyGrapplePower = -0.075f;
	}
	if (c.tTicksUntilNextSeqEvent > 60)
	{
		c.bInitialSeqValues = false;
		c.tTicksUntilNextSeqEvent = 0;
		int iRandomMultiplier = c.giRandom(1, 4);
		c.rEnemyGrapplePower = (float)((float)iRandomMultiplier * -0.022f);
	}
	c.rHumanGrapplePowerPool += c.rEnemyGrapplePower;
	float rMaxHumanPool = 5.0f;
	if (c.rHumanGrapplePowerPool < rMaxHumanPool && c.rHumanGrapplePowerPool > 0.0)
	{
		c.rIntendedGrappleSpeed = c.rHumanGrapplePowerPool / rMaxHumanPool;
	}
	else if (c.rHumanGrapplePowerPool <= 0.0)
	{
		c.rIntendedGrappleSpeed = 0.1f;
	}
	else
	{
		c.rIntendedGrappleSpeed = 1.3f;
	}
	if (c.tTicksSpentInSeq < 200)
	{
		c.Anim_SetSpeed(c.rIntendedGrappleSpeed, 0);
	}
	else
	{
		c.Anim_SetSpeed(1.0f, 0);
	}SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Struggle) // FUNCTION: SHH360 0x82e67de0



short sq_idx_GR_NDL_Grab_Fail;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Fail, char_script_Human, "GR_NDL_Grab_Fail", sq_idx_GR_NDL_Grab_Fail) // FUNCTION: SHH 0x10b955e0 // FUNCTION: SHH360 0x82e67e30

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Fail) // FUNCTION: SHH 0x10b95630 // FUNCTION: SHH360 0x82e69ca0
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Fail";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Fail) // FUNCTION: SHH 0x10b956d0 // FUNCTION: SHH360 0x82e64e10
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b95880 // FUNCTION: SHH360 0x82e60770
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Grapple_Grab(true, false, false);

		c.Target_Trans("GA_NDL_Grab_Fail", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b958a0 // FUNCTION: SHH360 0x82e60778
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b958f0 // FUNCTION: SHH360 0x82e607e8


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(0, 59, -1), ) // FUNCTION: SHH 0x10b95920 // FUNCTION: SHH360 0x82e607f8
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(60, 60, 0), c.Grapple_Release();) // FUNCTION: SHH 0x10b95940 // FUNCTION: SHH360 0x82e60800

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(61, 75, -1), c.Melee_OfferDefenses();) // FUNCTION: SHH 0x10b95960 // FUNCTION: SHH360 0x82e60808

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Fail, char_script_Human, TFrameRangeCondition condition(76, -1, -1), if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min)) { c.BlendFromCommittedState(-1, -1); }) // FUNCTION: SHH 0x10b95990 // FUNCTION: SHH360 0x82e60820


SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Fail, char_script_Human) // FUNCTION: SHH 0x10b959d0 // FUNCTION: SHH360 0x82e60848

SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Fail) // FUNCTION: SHH360 0x82e67e98




short sq_idx_GR_NDL_Grab_Win;
SCRIPT_SEQUENCE(seq_GR_NDL_Grab_Win, char_script_Human, "GR_NDL_Grab_Win", sq_idx_GR_NDL_Grab_Win) // FUNCTION: SHH 0x10b95a00 // FUNCTION: SHH360 0x82e67ee8

SCRIPT_SEQUENCE_INIT(seq_GR_NDL_Grab_Win) // FUNCTION: SHH 0x10b95a50 // FUNCTION: SHH360 0x82e69d20
	m_ScriptBinds.Add(TString("charNeedler"));
	m_defaultCategory.Set(_sqcat_grab);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_NDL_Grapple_Succ";
	m_speed = 1.35f;


SCRIPT_SEQUENCE_EVENTS(seq_GR_NDL_Grab_Win) // FUNCTION: SHH 0x10b95af0 // FUNCTION: SHH360 0x82e64fb0
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b95ee0 // FUNCTION: SHH360 0x82e60850
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter),
		c.Grapple_Grab(true, false, false);

		c.Target_Trans("GA_NDL_Grab_Win", 0, 0, false, 0, 0.0f, false, 0);) // FUNCTION: SHH 0x10b95f00 // FUNCTION: SHH360 0x82e60858
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.Blend(sq_idx_OnBack_Idle, 0, 10, false);) // FUNCTION: SHH 0x10b95f50 // FUNCTION: SHH360 0x82e608c8


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(0, 39, -1), ) // FUNCTION: SHH 0x10b95f80 // FUNCTION: SHH360 0x82e608e8
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(40, 40, 0), c.Anim_SetSpeed(0.8f, 0);) // FUNCTION: SHH 0x10b95fa0 // FUNCTION: SHH360 0x82e608f0

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(41, 43, -1), ) // FUNCTION: SHH 0x10b95fd0 // FUNCTION: SHH360 0x82e60908
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(44, 44, 0), c.Damage(40.0f, 0); GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("GushSpine3"), TIDStringLiteral("bind_spine3"));) // FUNCTION: SHH 0x10b95ff0 // FUNCTION: SHH360 0x82e60910


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(45, 88, -1), ) // FUNCTION: SHH 0x10b960f0 // FUNCTION: SHH360 0x82e609b8
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(89, 89, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("Rifle"), TIDStringLiteral("bind_spine4"));) // FUNCTION: SHH 0x10b96110 // FUNCTION: SHH360 0x82e609c0

	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(90, 94, -1), ) // FUNCTION: SHH 0x10b96200 // FUNCTION: SHH360 0x82e60a50
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(95, 95, 0), c.Grapple_Release(); if (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 10, 0, 2) || c.gbCommand_WasOn(6, 10, 0, 2) || c.gbCommand_WasOn(5, 10, 0, 2) || c.gbCommand_WasOn(4, 10, 0, 2) || c.gbCommand_WasOn(24, 10, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 10, 0, 2) || c.gbCommand_WasOn(7, 10, 0, 2)) { c.bGetUp_InputInvalid = true; }) // FUNCTION: SHH 0x10b96220 // FUNCTION: SHH360 0x82e60a58



	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(96, 104, -1), ) // FUNCTION: SHH 0x10b962f0 // FUNCTION: SHH360 0x82e60b90
	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(105, 105, 0), if (!c.bGetUp_InputInvalid && (c.Player_Controlled() && (c.gbCommand_WasOn(SCRIPT_COMMAND_ACTION, 8, 0, 2) || c.gbCommand_WasOn(6, 8, 0, 2) || c.gbCommand_WasOn(5, 8, 0, 2) || c.gbCommand_WasOn(4, 8, 0, 2) || c.gbCommand_WasOn(24, 8, 0, 2) || c.gbCommand_WasOn(SCRIPT_COMMAND_RELOAD, 8, 0, 2) || c.gbCommand_WasOn(7, 8, 0, 2)))) { if (c.Health_GetPoints() > 0.0f) { c.Blend(sq_idx_OnBack_GetUp_Handspring, 0, 10, false); } }) // FUNCTION: SHH 0x10b96310 // FUNCTION: SHH360 0x82e60b98


	SCRIPT_SEQUENCE_EVENT(seq_GR_NDL_Grab_Win, char_script_Human, TFrameRangeCondition condition(106, -1, -1), ) // FUNCTION: SHH 0x10b96420 // FUNCTION: SHH360 0x82e60d10
SCRIPT_SEQUENCE_TICK(seq_GR_NDL_Grab_Win, char_script_Human) // FUNCTION: SHH 0x10b96440 // FUNCTION: SHH360 0x82e60d18

SCRIPT_SEQUENCE_INSTANCE(seq_GR_NDL_Grab_Win) // FUNCTION: SHH360 0x82e67f50










short sq_idx_Alex_Finisher_Order_Knife_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, "Alex_Finisher_Order_Knife_GR", sq_idx_Alex_Finisher_Order_Knife_GR) // FUNCTION: SHH 0x10b96470 // FUNCTION: SHH360 0x82e67fa0

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Knife_GR) // FUNCTION: SHH 0x10b964c0 // FUNCTION: SHH360 0x82e69da0
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Knife_ODR_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Knife_GR) // FUNCTION: SHH 0x10b965b0 // FUNCTION: SHH360 0x82e65358
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b967d0 // FUNCTION: SHH360 0x82e60d20
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.SoundStop(c.sfxSawIdleLoop); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.25f); c.bDoNotSetDeathAnimation = true; c.bDoNotPlayDeathDialog = true;) // FUNCTION: SHH 0x10b967f0 // FUNCTION: SHH360 0x82e60d28







	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);
		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b968b0 // FUNCTION: SHH360 0x82e60df0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b968e0 // FUNCTION: SHH360 0x82e60e30


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(0, 84, -1), ) // FUNCTION: SHH 0x10b96910 // FUNCTION: SHH360 0x82e60e48
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(85, 85, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("Neckblood"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b96930 // FUNCTION: SHH360 0x82e60e50

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(86, 114, -1), ) // FUNCTION: SHH 0x10b96a20 // FUNCTION: SHH360 0x82e60ee0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(115, 115, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("NeckFinish"), TIDStringLiteral("bind_neck1"));) // FUNCTION: SHH 0x10b96a40 // FUNCTION: SHH360 0x82e60ee8
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Knife_GR, char_script_Human, TFrameRangeCondition condition(116, -1, -1), ) // FUNCTION: SHH 0x10b96b30 // FUNCTION: SHH360 0x82e60f78
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Knife_GR, char_script_Human) // FUNCTION: SHH 0x10b96b50 // FUNCTION: SHH360 0x82e60f80

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Knife_GR) // FUNCTION: SHH360 0x82e68008



short sq_idx_Alex_Finisher_Order_Pipe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, "Alex_Finisher_Order_Pipe_GR", sq_idx_Alex_Finisher_Order_Pipe_GR) // FUNCTION: SHH 0x10b96b80 // FUNCTION: SHH360 0x82e68058

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Pipe_GR) // FUNCTION: SHH 0x10b96bd0 // FUNCTION: SHH360 0x82e69e68
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Pipe_ODR_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Pipe_GR) // FUNCTION: SHH 0x10b96cc0 // FUNCTION: SHH360 0x82e65558
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b96ee0 // FUNCTION: SHH360 0x82e60f88
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.SoundStop(c.sfxSawIdleLoop); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.25f); c.bDoNotSetDeathAnimation = true; c.bDoNotPlayDeathDialog = true;) // FUNCTION: SHH 0x10b96f00 // FUNCTION: SHH360 0x82e60f90









	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b96fc0 // FUNCTION: SHH360 0x82e61058
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b96ff0 // FUNCTION: SHH360 0x82e61098


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(0, 36, -1), ) // FUNCTION: SHH 0x10b97020 // FUNCTION: SHH360 0x82e610b0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(37, 37, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeToKnee"), TIDStringLiteral("bind_rightUpLeg"));) // FUNCTION: SHH 0x10b97040 // FUNCTION: SHH360 0x82e610b8

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(38, 86, -1), ) // FUNCTION: SHH 0x10b97130 // FUNCTION: SHH360 0x82e61148
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(87, 87, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("PipeFinisherBlood"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x10b97150 // FUNCTION: SHH360 0x82e61150

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human, TFrameRangeCondition condition(88, -1, -1), ) // FUNCTION: SHH 0x10b97240 // FUNCTION: SHH360 0x82e611e0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Pipe_GR, char_script_Human) // FUNCTION: SHH 0x10b97260 // FUNCTION: SHH360 0x82e611e8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Pipe_GR) // FUNCTION: SHH360 0x82e680c0



short sq_idx_Alex_Finisher_Order_Axe_GR;
SCRIPT_SEQUENCE(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, "Alex_Finisher_Order_Axe_GR", sq_idx_Alex_Finisher_Order_Axe_GR) // FUNCTION: SHH 0x10b97290 // FUNCTION: SHH360 0x82e68110

SCRIPT_SEQUENCE_INIT(seq_Alex_Finisher_Order_Axe_GR) // FUNCTION: SHH 0x10b972e0 // FUNCTION: SHH360 0x82e69f30
	m_ScriptBinds.Add(TString("charOrder"));
	m_ScriptBinds.Add(TString("charCurtis & levelM14"));
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_knockdown);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_animName = "GR_ALX_Axe_ODR_Finisher";
	m_speed = 1.0f;


SCRIPT_SEQUENCE_EVENTS(seq_Alex_Finisher_Order_Axe_GR) // FUNCTION: SHH 0x10b973d0 // FUNCTION: SHH360 0x82e65758
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b97550 // FUNCTION: SHH360 0x82e611f0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if (c.Item_IsWeaponInHand(6, -1)) { c.SoundPlay(c.sfxSawStall, 1.0f); } c.FX_SendEvent(c.fxSawEngineIdle, PEM_UNTRIGGER); c.SoundStop(c.sfxSawIdleLoop); c.GrowingBound_Enable(true, c.baseGrowingBoundSet, 0.25f); c.bDoNotSetDeathAnimation = true; c.bDoNotPlayDeathDialog = true;) // FUNCTION: SHH 0x10b97570 // FUNCTION: SHH360 0x82e611f8








	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),

		c.ClearImmunity(0);

		c.Death_KillCharacter(false);) // FUNCTION: SHH 0x10b97630 // FUNCTION: SHH360 0x82e612c0
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), c.GrowingBound_Enable(false, 0, 0.1f);) // FUNCTION: SHH 0x10b97660 // FUNCTION: SHH360 0x82e61300


	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TFrameRangeCondition condition(0, 53, -1), ) // FUNCTION: SHH 0x10b97690 // FUNCTION: SHH360 0x82e61318
	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TFrameRangeCondition condition(54, 54, 0), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x80, TIDStringLiteral("AxeFinisherBlood"), TIDStringLiteral("bind_head"));) // FUNCTION: SHH 0x10b976b0 // FUNCTION: SHH360 0x82e61320

	SCRIPT_SEQUENCE_EVENT(seq_Alex_Finisher_Order_Axe_GR, char_script_Human, TFrameRangeCondition condition(55, -1, -1), ) // FUNCTION: SHH 0x10b977a0 // FUNCTION: SHH360 0x82e613b0
SCRIPT_SEQUENCE_TICK(seq_Alex_Finisher_Order_Axe_GR, char_script_Human) // FUNCTION: SHH 0x10b977c0 // FUNCTION: SHH360 0x82e613b8

SCRIPT_SEQUENCE_INSTANCE(seq_Alex_Finisher_Order_Axe_GR) // FUNCTION: SHH360 0x82e68178




short sq_idx_Saw_HeavyEnder_GR;
SCRIPT_SEQUENCE(seq_Saw_HeavyEnder_GR, char_script_Human, "Saw_HeavyEnder_GR", sq_idx_Saw_HeavyEnder_GR) // FUNCTION: SHH 0x10b977f0 // FUNCTION: SHH360 0x82e681c8

SCRIPT_SEQUENCE_INIT(seq_Saw_HeavyEnder_GR) // FUNCTION: SHH 0x10b97840 // FUNCTION: SHH360 0x82e658c8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);

	m_animName = "GR_ALX_Saw_Heavy";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Saw_HeavyEnder_GR) // FUNCTION: SHH 0x10b97890 // FUNCTION: SHH360 0x82e65908
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b97970 // FUNCTION: SHH360 0x82e613c0
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), c.Immunity(100, 0.0f, 0.0f, 0, false, 0x20000000); if ((c.Player_Controlled() && c.GetID() == c.GetPlayerID()) || c.AI_GetTargetCharClass() == 1) { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Player_Start"), TIDStringLiteral("bind_spine2")); } else { GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_Start"), TIDStringLiteral("bind_spine2")); } c.bDoNotPlayDeathDialog = true; c.PlayDialogLine("EFL", 0, true, true, 0);) // FUNCTION: SHH 0x10b97990 // FUNCTION: SHH360 0x82e613c8















	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Exit), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("SawEnderLoop_End"), TIDStringLiteral("bind_spine2")); c.Damage(999.0f, 0);) // FUNCTION: SHH 0x10b97bb0 // FUNCTION: SHH360 0x82e61560




	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd),
		c.ClearImmunity(0);


		c.Tween(sq_idx_R3_Hit_High_Front_Up, 3, 3, false);) // FUNCTION: SHH 0x10b97cb0 // FUNCTION: SHH360 0x82e61608
	SCRIPT_SEQUENCE_EVENT(seq_Saw_HeavyEnder_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b97cf0 // FUNCTION: SHH360 0x82e61658
SCRIPT_SEQUENCE_TICK(seq_Saw_HeavyEnder_GR, char_script_Human) // FUNCTION: SHH 0x10b97d10 // FUNCTION: SHH360 0x82e61660
	if (c.Health_GetPoints() > 3.0f) { c.Damage(2.0f, 0); }


SCRIPT_SEQUENCE_INSTANCE(seq_Saw_HeavyEnder_GR) // FUNCTION: SHH360 0x82e68230









short sq_idx_Nurse_Grapple_GR;
SCRIPT_SEQUENCE(seq_Nurse_Grapple_GR, char_script_Human, "Nurse_Grapple_GR", sq_idx_Nurse_Grapple_GR) // FUNCTION: SHH 0x10b97d70 // FUNCTION: SHH360 0x82e68280

SCRIPT_SEQUENCE_INIT(seq_Nurse_Grapple_GR) // FUNCTION: SHH 0x10b97dc0 // FUNCTION: SHH360 0x82e69ff8
	m_defaultCategory.Set(_sqcat_reaction);
	m_defaultCategory.Set(_sqcat_grabreact);
	m_defaultCategory.Set(_sqcat_fullycommitted);
	m_ScriptBinds.Add(TString("charNurse"));
	m_animName = "GR_NRS_StabGrapple";
	m_speed = 1.0f;

SCRIPT_SEQUENCE_EVENTS(seq_Nurse_Grapple_GR) // FUNCTION: SHH 0x10b97e70 // FUNCTION: SHH360 0x82e659f8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TDummyCondition condition, ) // FUNCTION: SHH 0x10b97f30 // FUNCTION: SHH360 0x82e616b8
	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::Enter), GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("ShoulderStab"), TIDStringLiteral("bind_rightShoulder")); c.Damage(15.0f, 0);) // FUNCTION: SHH 0x10b97f50 // FUNCTION: SHH360 0x82e616c0


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TAnimEventCondition condition(TAnimEventCondition::AnimEnd), c.BlendFromCommittedState(-1, -1);) // FUNCTION: SHH 0x10b98050 // FUNCTION: SHH360 0x82e61768


	SCRIPT_SEQUENCE_EVENT(seq_Nurse_Grapple_GR, char_script_Human, TFrameRangeCondition condition(0, -1, -1), ) // FUNCTION: SHH 0x10b98080 // FUNCTION: SHH360 0x82e61778
SCRIPT_SEQUENCE_TICK(seq_Nurse_Grapple_GR, char_script_Human) // FUNCTION: SHH 0x10b980a0 // FUNCTION: SHH360 0x82e61780
	if (c.Sequence_GetTick(0) == 45)
	{
		GetWoundManager()->WoundCharacter(c.GetOwner(), 0x1000, TIDStringLiteral("Stab"), TIDStringLiteral("bind_rightShoulder"));
	}
SCRIPT_SEQUENCE_INSTANCE(seq_Nurse_Grapple_GR) // FUNCTION: SHH360 0x82e682e8

// FUNCTION: SHH360 0x831df170 static ??__Eseq_Human_SwarmAttach_React_inst@seq_Human_SwarmAttach_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df1e8 static ??__Eseq_GA_Swarm_Remove_Head_inst@seq_GA_Swarm_Remove_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df260 static ??__Eseq_GA_Swarm_Remove_RightArm_inst@seq_GA_Swarm_Remove_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df2d8 static ??__Eseq_GA_Swarm_Remove_LeftArm_inst@seq_GA_Swarm_Remove_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df350 static ??__Eseq_GA_Swarm_Remove_RightLeg_inst@seq_GA_Swarm_Remove_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df3c8 static ??__Eseq_GA_Swarm_Remove_LeftLeg_inst@seq_GA_Swarm_Remove_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df440 static ??__Eseq_GA_Swarm_Remove_RightLeg2_inst@seq_GA_Swarm_Remove_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df4b8 static ??__Eseq_GA_Swarm_Remove_LeftLeg2_inst@seq_GA_Swarm_Remove_LeftLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df530 static ??__Eseq_Feral_ArmMaul_Takedown_Knife_GR_inst@seq_Feral_ArmMaul_Takedown_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df5a8 static ??__Eseq_Feral_ArmMaul_Shake_Knife_GR_inst@seq_Feral_ArmMaul_Shake_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df620 static ??__Eseq_Feral_ArmMaul_Knife_Hit_GR_inst@seq_Feral_ArmMaul_Knife_Hit_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df698 static ??__Eseq_Feral_ArmMaul_Knife_Hit2_GR_inst@seq_Feral_ArmMaul_Knife_Hit2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df710 static ??__Eseq_Feral_ArmMaul_Knife_Hit3_GR_inst@seq_Feral_ArmMaul_Knife_Hit3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df788 static ??__Eseq_Feral_ArmMaul_Pipe_Hit_GR_inst@seq_Feral_ArmMaul_Pipe_Hit_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df800 static ??__Eseq_Feral_ArmMaul_Pipe_Hit2_GR_inst@seq_Feral_ArmMaul_Pipe_Hit2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df878 static ??__Eseq_Feral_ArmMaul_Pipe_Hit3_GR_inst@seq_Feral_ArmMaul_Pipe_Hit3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df8f0 static ??__Eseq_Feral_ArmMaul_Shotgun_Hit_GR_inst@seq_Feral_ArmMaul_Shotgun_Hit_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df968 static ??__Eseq_Feral_ArmMaul_Shotgun_Hit2_GR_inst@seq_Feral_ArmMaul_Shotgun_Hit2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831df9e0 static ??__Eseq_Feral_ArmMaul_Shotgun_Hit3_GR_inst@seq_Feral_ArmMaul_Shotgun_Hit3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfa58 static ??__Eseq_Feral_ArmMaul_Knockoff_Knife_GR_inst@seq_Feral_ArmMaul_Knockoff_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfad0 static ??__Eseq_Feral_ArmMaul_Finisher_Knife_GR_inst@seq_Feral_ArmMaul_Finisher_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfb48 static ??__Eseq_Feral_ArmMaul_Death_Idle_GR_inst@seq_Feral_ArmMaul_Death_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfbc0 static ??__Eseq_Feral_FaceMaul_Takedown_Knife_GR_inst@seq_Feral_FaceMaul_Takedown_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfc38 static ??__Eseq_Feral_FaceMaul_Shake_Knife_GR_inst@seq_Feral_FaceMaul_Shake_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfcb0 static ??__Eseq_Feral_FaceMaul_Knockoff_Knife_GR_inst@seq_Feral_FaceMaul_Knockoff_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfd28 static ??__Eseq_Feral_FaceMaul_Takedown_Pipe_GR_inst@seq_Feral_FaceMaul_Takedown_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfda0 static ??__Eseq_Feral_FaceMaul_Shake_Pipe_GR_inst@seq_Feral_FaceMaul_Shake_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfe18 static ??__Eseq_Feral_FaceMaul_Knockoff_Pipe_GR_inst@seq_Feral_FaceMaul_Knockoff_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfe90 static ??__Eseq_Feral_FaceMaul_Takedown_Shotgun_GR_inst@seq_Feral_FaceMaul_Takedown_Shotgun_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dff08 static ??__Eseq_Feral_FaceMaul_Shake_Shotgun_GR_inst@seq_Feral_FaceMaul_Shake_Shotgun_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dff80 static ??__Eseq_Feral_FaceMaul_Knockoff_Shotgun_GR_inst@seq_Feral_FaceMaul_Knockoff_Shotgun_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831dfff8 static ??__Eseq_Feral_FaceMaul_Finisher_GR_Knife_inst@seq_Feral_FaceMaul_Finisher_GR_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0070 static ??__Eseq_Feral_FaceMaul_Finisher_GR_Pipe_inst@seq_Feral_FaceMaul_Finisher_GR_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e00e8 static ??__Eseq_Feral_FaceMaul_Finisher_GR_Shotgun_inst@seq_Feral_FaceMaul_Finisher_GR_Shotgun_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0160 static ??__Eseq_Feral_FaceMaul_Death_Idle_GR_inst@seq_Feral_FaceMaul_Death_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e01d8 static ??__Eseq_Feral_Back_Takedown_GR_inst@seq_Feral_Back_Takedown_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0250 static ??__Eseq_Feral_Back_Shake_GR_inst@seq_Feral_Back_Shake_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e02c8 static ??__Eseq_Feral_Back_Dismount_GR_inst@seq_Feral_Back_Dismount_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0340 static ??__Eseq_Feral_Back_Finisher_GR_inst@seq_Feral_Back_Finisher_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e03b8 static ??__Eseq_Feral_BackMaul_Death_Idle_GR_inst@seq_Feral_BackMaul_Death_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0430 static ??__Eseq_AxeHead_Suspend_Grab_GR_inst@seq_AxeHead_Suspend_Grab_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e04a8 static ??__Eseq_AxeHead_Suspend_Loop_GR_inst@seq_AxeHead_Suspend_Loop_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0520 static ??__Eseq_AxeHead_Suspend_Release_GR_inst@seq_AxeHead_Suspend_Release_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0598 static ??__Eseq_AxeHead_Suspend_FinisherA_GR_inst@seq_AxeHead_Suspend_FinisherA_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0610 static ??__Eseq_AxeHead_Suspend_FinisherB_GR_inst@seq_AxeHead_Suspend_FinisherB_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0688 static ??__Eseq_GR_NDL_Grab_Connect_inst@seq_GR_NDL_Grab_Connect_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0700 static ??__Eseq_GR_NDL_Grab_Struggle_inst@seq_GR_NDL_Grab_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0778 static ??__Eseq_GR_NDL_Grab_Fail_inst@seq_GR_NDL_Grab_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e07f0 static ??__Eseq_GR_NDL_Grab_Win_inst@seq_GR_NDL_Grab_Win_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0868 static ??__Eseq_Alex_Finisher_Order_Knife_GR_inst@seq_Alex_Finisher_Order_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e08e0 static ??__Eseq_Alex_Finisher_Order_Pipe_GR_inst@seq_Alex_Finisher_Order_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0958 static ??__Eseq_Alex_Finisher_Order_Axe_GR_inst@seq_Alex_Finisher_Order_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e09d0 static ??__Eseq_Saw_HeavyEnder_GR_inst@seq_Saw_HeavyEnder_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x831e0a48 static ??__Eseq_Nurse_Grapple_GR_inst@seq_Nurse_Grapple_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310070 static ??__Fseq_Human_SwarmAttach_React_inst@seq_Human_SwarmAttach_React_namespace@@YAXXZ
// FUNCTION: SHH360 0x833100c8 static ??__Fseq_GA_Swarm_Remove_Head_inst@seq_GA_Swarm_Remove_Head_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310120 static ??__Fseq_GA_Swarm_Remove_RightArm_inst@seq_GA_Swarm_Remove_RightArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310178 static ??__Fseq_GA_Swarm_Remove_LeftArm_inst@seq_GA_Swarm_Remove_LeftArm_namespace@@YAXXZ
// FUNCTION: SHH360 0x833101d0 static ??__Fseq_GA_Swarm_Remove_RightLeg_inst@seq_GA_Swarm_Remove_RightLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310228 static ??__Fseq_GA_Swarm_Remove_LeftLeg_inst@seq_GA_Swarm_Remove_LeftLeg_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310280 static ??__Fseq_GA_Swarm_Remove_RightLeg2_inst@seq_GA_Swarm_Remove_RightLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x833102d8 static ??__Fseq_GA_Swarm_Remove_LeftLeg2_inst@seq_GA_Swarm_Remove_LeftLeg2_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310330 static ??__Fseq_Feral_ArmMaul_Takedown_Knife_GR_inst@seq_Feral_ArmMaul_Takedown_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310388 static ??__Fseq_Feral_ArmMaul_Shake_Knife_GR_inst@seq_Feral_ArmMaul_Shake_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833103e0 static ??__Fseq_Feral_ArmMaul_Knife_Hit_GR_inst@seq_Feral_ArmMaul_Knife_Hit_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310438 static ??__Fseq_Feral_ArmMaul_Knife_Hit2_GR_inst@seq_Feral_ArmMaul_Knife_Hit2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310490 static ??__Fseq_Feral_ArmMaul_Knife_Hit3_GR_inst@seq_Feral_ArmMaul_Knife_Hit3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833104e8 static ??__Fseq_Feral_ArmMaul_Pipe_Hit_GR_inst@seq_Feral_ArmMaul_Pipe_Hit_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310540 static ??__Fseq_Feral_ArmMaul_Pipe_Hit2_GR_inst@seq_Feral_ArmMaul_Pipe_Hit2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310598 static ??__Fseq_Feral_ArmMaul_Pipe_Hit3_GR_inst@seq_Feral_ArmMaul_Pipe_Hit3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833105f0 static ??__Fseq_Feral_ArmMaul_Shotgun_Hit_GR_inst@seq_Feral_ArmMaul_Shotgun_Hit_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310648 static ??__Fseq_Feral_ArmMaul_Shotgun_Hit2_GR_inst@seq_Feral_ArmMaul_Shotgun_Hit2_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833106a0 static ??__Fseq_Feral_ArmMaul_Shotgun_Hit3_GR_inst@seq_Feral_ArmMaul_Shotgun_Hit3_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833106f8 static ??__Fseq_Feral_ArmMaul_Knockoff_Knife_GR_inst@seq_Feral_ArmMaul_Knockoff_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310750 static ??__Fseq_Feral_ArmMaul_Finisher_Knife_GR_inst@seq_Feral_ArmMaul_Finisher_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833107a8 static ??__Fseq_Feral_ArmMaul_Death_Idle_GR_inst@seq_Feral_ArmMaul_Death_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310800 static ??__Fseq_Feral_FaceMaul_Takedown_Knife_GR_inst@seq_Feral_FaceMaul_Takedown_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310858 static ??__Fseq_Feral_FaceMaul_Shake_Knife_GR_inst@seq_Feral_FaceMaul_Shake_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833108b0 static ??__Fseq_Feral_FaceMaul_Knockoff_Knife_GR_inst@seq_Feral_FaceMaul_Knockoff_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310908 static ??__Fseq_Feral_FaceMaul_Takedown_Pipe_GR_inst@seq_Feral_FaceMaul_Takedown_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310960 static ??__Fseq_Feral_FaceMaul_Shake_Pipe_GR_inst@seq_Feral_FaceMaul_Shake_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833109b8 static ??__Fseq_Feral_FaceMaul_Knockoff_Pipe_GR_inst@seq_Feral_FaceMaul_Knockoff_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310a10 static ??__Fseq_Feral_FaceMaul_Takedown_Shotgun_GR_inst@seq_Feral_FaceMaul_Takedown_Shotgun_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310a68 static ??__Fseq_Feral_FaceMaul_Shake_Shotgun_GR_inst@seq_Feral_FaceMaul_Shake_Shotgun_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310ac0 static ??__Fseq_Feral_FaceMaul_Knockoff_Shotgun_GR_inst@seq_Feral_FaceMaul_Knockoff_Shotgun_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310b18 static ??__Fseq_Feral_FaceMaul_Finisher_GR_Knife_inst@seq_Feral_FaceMaul_Finisher_GR_Knife_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310b70 static ??__Fseq_Feral_FaceMaul_Finisher_GR_Pipe_inst@seq_Feral_FaceMaul_Finisher_GR_Pipe_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310bc8 static ??__Fseq_Feral_FaceMaul_Finisher_GR_Shotgun_inst@seq_Feral_FaceMaul_Finisher_GR_Shotgun_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310c20 static ??__Fseq_Feral_FaceMaul_Death_Idle_GR_inst@seq_Feral_FaceMaul_Death_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310c78 static ??__Fseq_Feral_Back_Takedown_GR_inst@seq_Feral_Back_Takedown_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310cd0 static ??__Fseq_Feral_Back_Shake_GR_inst@seq_Feral_Back_Shake_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310d28 static ??__Fseq_Feral_Back_Dismount_GR_inst@seq_Feral_Back_Dismount_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310d80 static ??__Fseq_Feral_Back_Finisher_GR_inst@seq_Feral_Back_Finisher_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310dd8 static ??__Fseq_Feral_BackMaul_Death_Idle_GR_inst@seq_Feral_BackMaul_Death_Idle_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310e30 static ??__Fseq_AxeHead_Suspend_Grab_GR_inst@seq_AxeHead_Suspend_Grab_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310e88 static ??__Fseq_AxeHead_Suspend_Loop_GR_inst@seq_AxeHead_Suspend_Loop_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310ee0 static ??__Fseq_AxeHead_Suspend_Release_GR_inst@seq_AxeHead_Suspend_Release_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310f38 static ??__Fseq_AxeHead_Suspend_FinisherA_GR_inst@seq_AxeHead_Suspend_FinisherA_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310f90 static ??__Fseq_AxeHead_Suspend_FinisherB_GR_inst@seq_AxeHead_Suspend_FinisherB_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83310fe8 static ??__Fseq_GR_NDL_Grab_Connect_inst@seq_GR_NDL_Grab_Connect_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311040 static ??__Fseq_GR_NDL_Grab_Struggle_inst@seq_GR_NDL_Grab_Struggle_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311098 static ??__Fseq_GR_NDL_Grab_Fail_inst@seq_GR_NDL_Grab_Fail_namespace@@YAXXZ
// FUNCTION: SHH360 0x833110f0 static ??__Fseq_GR_NDL_Grab_Win_inst@seq_GR_NDL_Grab_Win_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311148 static ??__Fseq_Alex_Finisher_Order_Knife_GR_inst@seq_Alex_Finisher_Order_Knife_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833111a0 static ??__Fseq_Alex_Finisher_Order_Pipe_GR_inst@seq_Alex_Finisher_Order_Pipe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833111f8 static ??__Fseq_Alex_Finisher_Order_Axe_GR_inst@seq_Alex_Finisher_Order_Axe_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x83311250 static ??__Fseq_Saw_HeavyEnder_GR_inst@seq_Saw_HeavyEnder_GR_namespace@@YAXXZ
// FUNCTION: SHH360 0x833112a8 static ??__Fseq_Nurse_Grapple_GR_inst@seq_Nurse_Grapple_GR_namespace@@YAXXZ
