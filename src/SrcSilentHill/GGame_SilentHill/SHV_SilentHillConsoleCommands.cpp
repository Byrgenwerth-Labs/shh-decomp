#include "SHV_SilentHillConsoleCommands.h"
#include "StdDynArray.hpp"
#include "SHV_DialogueTreeSystem.h"
#include "SHV_ITriggerCinematicLoad.h"
#include "../../SrcCore/GCore/GOPhysics.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/DialogueEngine.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GCore/TGameFacialAnimation.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "StdString.h"
#include "StdRTTI.h"

bool TConsoleCommandPhysicsSnapshot::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6350 // FUNCTION: SHH360 0x82b088b0
{
	return physics::debug::SnapshotWorld();
}


bool TConsoleCommandCreateMapScreenshots::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6370 // FUNCTION: SHH360 0x82b088b8
{










	return true;
}

bool TConsoleCommandEmo::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10df6380 // FUNCTION: SHH360 0x82b08ff0
{
	if (args.Length() < 3)
	{
		g_lpConsole->printf(TString("invalid EMO event parameters: should be \"emo TAG Emotion [duration] [interpTime]\"."));
	}
	else
	{
		TString tag = args[1];
		tag.ToUpper();
		ICharacter* pActorObj = rtti_cast<ICharacter>(TGO::Interface_DialogueEngine()->GetActorFromTag(tag));
		if (!pActorObj)
		{
			g_lpConsole->printf(TString("couldn't find an actor with speaker tag \"%s\".", *tag));
		}
		else
		{
			float duration = (args.Length() >= 4) ? AToF(*args[3]) : 0.0f;
			float interpTime = (args.Length() >= 5) ? AToF(*args[4]) : 0.2f;
			pActorObj->GetFA().SetExpression(*args[2], duration, interpTime);
			g_lpConsole->printf(TString("Speaker %s changed to emotion %s (duration %f interp %f).", *args[1], *args[2], duration, interpTime));
		}
	}
	return true;

}

bool TConsoleCommandResetDialogueTrees::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6650 // FUNCTION: SHH360 0x82b097a8
{
	TArray<IObject*> dList;
	TGO::List_GetAllObjects(dList);
	for (int i = 0; i < dList.Length(); ++i)
	{
		IDialogueTree* pThisDiaTree = rtti_cast<IDialogueTree>(dList[i]);
		if (pThisDiaTree)
		{
			g_lpConsole->printf(TString("Resetting dialogue tree with ID %d", pThisDiaTree->GetID()));
			pThisDiaTree->GetTreeData()->EnableTree();
			pThisDiaTree->GetTreeData()->SetActiveTopic(pThisDiaTree->GetTreeData()->GetFirstTopic());

			TArray<TDialogueTreeTopic*> topics;
			pThisDiaTree->GetTreeData()->GetTopicList(topics);
			for (int topicNdx = 0; topicNdx < topics.Length(); ++topicNdx)
			{
				TDialogueTreeTopic* pThisTopic = topics[topicNdx];
				TArray<TDialogueTreeResponse*> responses;
				pThisTopic->GetResponseList(responses);

				for (int resNdx = 0; resNdx < responses.Length(); ++resNdx)
				{
					TDialogueTreeResponse* pThisRes = responses.At(resNdx);
					pThisRes->Unghost();
				}
			}
		}
	}
	return true;
}

bool TConsoleCommandSetMomKilled::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df68d0 // FUNCTION: SHH360 0x82b08e48
{
	TIDString idVar = TIDStringLiteral("KilledMom");
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(idVar, varDef))
	{
		varDef.m_bValue = true;
		g_lpConsole->printf("Variable updated successfully.");
		return true;
	}

	g_lpConsole->printf("Couldn't find \"KilledMom\" variable!");
	return false;
}

bool TConsoleCommandSetDadForgiven::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df69f0 // FUNCTION: SHH360 0x82b088c0
{
	TIDString idVar = TIDStringLiteral("ForgaveDad");
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(idVar, varDef))
	{
		varDef.m_bValue = true;
		g_lpConsole->printf("Variable updated successfully.");
		return true;
	}

	g_lpConsole->printf("Couldn't find \"ForgaveDad\" variable!");
	return false;
}

bool TConsoleCommandSetWheelerSaved::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6b10 // FUNCTION: SHH360 0x82b089f8
{
	TIDString idVar = TIDStringLiteral("SavedWheeler");

	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(idVar, varDef))
	{
		varDef.m_bValue = true;
		g_lpConsole->printf("Variable updated successfully.");
		return true;
	}

	g_lpConsole->printf("Couldn't find \"SavedWheeler\" variable!");
	return false;
}

bool TConsoleCommandShowEndingVars::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6c30 // FUNCTION: SHH360 0x82b08b30
{
	TVariableDefinition varDef;

	TIDString widVar = TIDStringLiteral("SavedWheeler");
	if (TVariableSystem::GetInstance()->GetVariableDefinition(widVar, varDef))
	{
		g_lpConsole->printf(TString("Wheeler Saved (%s)", varDef.m_bValue ? "TRUE" : "false"));
	}
	else
		g_lpConsole->printf("Couldn't find \"SavedWheeler\" variable!");

	TIDString didVar = TIDStringLiteral("ForgaveDad");
	if (TVariableSystem::GetInstance()->GetVariableDefinition(didVar, varDef))
	{
		g_lpConsole->printf(TString("Dad Forgiven (%s)", varDef.m_bValue ? "TRUE" : "false"));
	}
	else
		g_lpConsole->printf("Couldn't find \"ForgaveDad\" variable!");

	TIDString midVar = TIDStringLiteral("KilledMom");
	if (TVariableSystem::GetInstance()->GetVariableDefinition(midVar, varDef))
	{
		g_lpConsole->printf(TString("Mom Killed (%s)", varDef.m_bValue ? "TRUE" : "false"));
	}
	else
		g_lpConsole->printf("Couldn't find \"KilledMom\" variable!");

	return true;
}


bool TConsoleCommandLoadCinematic::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10df6ef0 // FUNCTION: SHH360 0x82b09328
{
	if (dArgs.Length() < 2 || !dArgs[1].IsInt())
		return false;

	int iCinIndex = AToI(*dArgs[1]);
	ITriggerCinematicLoad::LoadCinematicAtIndex(iCinIndex);

	return true;
}

// FUNCTION: SHH 0x10df7270 ??4?$TArray@PAUTDialogueTreeResponse@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b09668
// FUNCTION: SHH 0x10df7350 ??$rtti_cast@UIDialogueTree@@@@YAPAUIDialogueTree@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82b08f80
// FUNCTION: SHH 0x10df73c0 ?Reset@?$TArray@PAUTDialogueTreeResponse@@@@QAEXXZ // FUNCTION: SHH360 0x82b09418
// FUNCTION: SHH 0x10df7470 ?Add@?$TArray@PAUTDialogueTreeResponse@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82b09598
// FUNCTION: SHH 0x10df7500 ??$Add@PBQAUTDialogueTreeResponse@@@?$TArray@PAUTDialogueTreeResponse@@@@QAEXPBQAUTDialogueTreeResponse@@0@Z // FUNCTION: SHH360 0x82b09518

// FUNCTION: SHH360 0x82b08e08 ?Begin@?$TArray@PAUTDialogueTreeResponse@@@@QBAPBQAUTDialogueTreeResponse@@XZ
// FUNCTION: SHH360 0x82b08e10 ?End@?$TArray@PAUTDialogueTreeResponse@@@@QBAPBQAUTDialogueTreeResponse@@XZ
// FUNCTION: SHH360 0x82b08e28 ?Begin@?$TArray@PAUTDialogueTreeTopic@@@@QBAPBQAUTDialogueTreeTopic@@XZ
// FUNCTION: SHH360 0x82b08e30 ?End@?$TArray@PAUTDialogueTreeTopic@@@@QBAPBQAUTDialogueTreeTopic@@XZ
// FUNCTION: SHH360 0x82b09480 ?Reset@?$TArray@PAUTDialogueTreeTopic@@@@QAAXXZ
// FUNCTION: SHH360 0x82b094e8 ?Reserve@?$TArray@PAUTDialogueTreeResponse@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b09500 ?Reserve@?$TArray@PAUTDialogueTreeTopic@@@@QAAXH@Z
// FUNCTION: SHH360 0x82b09558 ??$Add@PBQAUTDialogueTreeTopic@@@?$TArray@PAUTDialogueTreeTopic@@@@QAAXPBQAUTDialogueTreeTopic@@0@Z
// FUNCTION: SHH360 0x82b09600 ?Add@?$TArray@PAUTDialogueTreeTopic@@@@QAAXABU1@@Z
// FUNCTION: SHH360 0x82b096f8 ??4?$TArray@PAUTDialogueTreeTopic@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82b09788 ?GetResponseList@TDialogueTreeTopic@@QBAXAAU?$TArray@PAUTDialogueTreeResponse@@@@@Z
// FUNCTION: SHH360 0x82b09798 ?GetTopicList@TDialogueTreeData@@QBAXAAU?$TArray@PAUTDialogueTreeTopic@@@@@Z
