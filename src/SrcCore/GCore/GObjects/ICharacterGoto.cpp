#include "ICharacterGoto.h"
#include "InstanceManager.h"
#include "AI.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../AIWorkingMemory.h"
#include "../AIBrain.h"
#include "../SequenceUsageTracker.h"
#include "GWatchState.h"
// GLOBAL: SHH 0x118e89d0
static const char* s_dSkipActionDesc[] =
{
	"None",
	"Abort",
	"Teleport",
	0
};
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "StdTime.h"
#include "../GCoreTimers.h"
INSTANCE_IMPLEMENT(ICharacterGoto, IAIHint) // FUNCTION: SHH 0x107541b0 // FUNCTION: SHH 0x107541c0 // FUNCTION: SHH 0x107541d0 // FUNCTION: SHH 0x107541e0 // FUNCTION: SHH 0x107541f0 // Script registration and instance size await matching. // FUNCTION: SHH360 0x826c0898 // FUNCTION: SHH360 0x826c08a8 // FUNCTION: SHH360 0x826c08b8 // FUNCTION: SHH360 0x826c08c0 // FUNCTION: SHH360 0x826c08d0
#include "GCoreReal.h"







































































ICharacterGoto::ICharacterGoto() // FUNCTION: SHH 0x10754230 // Array construction and member-initialization unwind states await matching. // FUNCTION: SHH360 0x826c1440
	: m_bKillOffScreen(false), m_bWaitingForKill(false)
{
	m_bKill = false;
	m_pTriggeredWhenReached = static_cast<IObject*>(0);
	m_pNextPoint = static_cast<ICharacterGoto*>(0);

	m_taskFlags &= ~TASKFLAG_AllowAttacking;
	m_taskFlags &= ~TASKFLAG_CancelIfAttacked;
	m_nSkipAction = SKIP_NONE;
	m_bInitSkipLocation = true;
	managerFlags = MANAGERFLAG_UNK80;
	m_eHintType = HINTTYPE_CharacterGoto;
	m_bObeyFacing = false;
}
void ICharacterGoto::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10754420 // The controller and base serialization calls await matching. // FUNCTION: SHH360 0x826c0900
{
	controller.Serialize();
	IAIHint::SerializeProperties(aArchive);
}

void ICharacterGoto::Prop_Serialize() // FUNCTION: SHH 0x10754450 // FUNCTION: SHH360 0x826c2318
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Kill Character", m_bKill, 0)->SetHelpText("Should we destroy the character when they arrive.");
	GetClassScriptDef()->Prop_AddBool("Kill Character Offscreen", m_bKillOffScreen, 0)->SetHelpText("Character must be off screen before being killed.");

	GetClassScriptDef()->Prop_AddInstPtr("Next Point", m_pNextPoint, 0)->SetHelpText("The point to send the character to after it reaches this one.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtr("Trigger Upon Arrival", m_pTriggeredWhenReached, 0)->SetHelpText("Object to be triggered when the character arrives at this object.")->nSlayEdPropType = 2;

	GetClassScriptDef()->Prop_AddDrp("Skip Action", reinterpret_cast<unsigned int&>(m_nSkipAction), 0, s_dSkipActionDesc, sizeof(s_dSkipActionDesc) / sizeof(s_dSkipActionDesc[0]) - 1);
}

void ICharacterGoto::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10754590
{
	if (m_bObeyFacing)
	{
		dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	}

	if (m_pTriggeredWhenReached)
	{
		dList.Add(new TInstRenderDataLink(this, m_pTriggeredWhenReached, TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	}

	if (m_pNextPoint)
	{
		dList.Add(new TInstRenderDataLink(this, m_pNextPoint, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	IAIHint::SlayEd_QueryDrawInfo(dList);
}


const char* ICharacterGoto::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10754a00 // The sprite string referent awaits matching.
{
	return "CharacterGoto";
}
bool ICharacterGoto::Init() // FUNCTION: SHH 0x10754a10 // FUNCTION: SHH360 0x826c23f0
{
	if (!Parent::Init())
		return false;

	if (m_bKillOffScreen)
		m_bKill = true;

	m_groundPoint = Mtx_GetPosition();
	if (TGO::GetPlayer() && IStandard->base.pIF->pStaticParams)
	{
		if (m_dTaskCharacters.Length() == 0)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
			if (!pCharacter)
			{
				Warning(WARNING_Programming, "ICharacterGoto::Init : Error getting reference to player.");
			}
			m_dTaskCharacters.Add(pCharacter);
		}
	}
	return !m_dTaskCharacters.IsEmpty();
}

void ICharacterGoto::AddFactoryCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x10754bb0 // FUNCTION: SHH360 0x826c1800
{
	bool bFound = false;
	for (int i = 0; i < m_dMoreCharacters.Length(); ++i)
	{
		if (m_dMoreCharacters[i] == pCharacter->GetID())
			bFound = true;
	}
	if (!bFound)
		m_dMoreCharacters.Add(pCharacter->GetID());
}

TString ICharacterGoto::GetSequence() // FUNCTION: SHH 0x10754c50 // The controller's returned string awaits matching. // FUNCTION: SHH360 0x826c0948
{
	return controller.GetSequence();
}

void ICharacterGoto::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x10754c90 // FUNCTION: SHH360 0x826c0980
{
	if (pCharacter)
	{
		if (m_nSkipAction != SKIP_NONE && TGO::Cine_IsCutsceneSkipping())
		{
			OnSkip(pCharacter);
		}
		else
		{
			if (pCharacter->GetAI())
			{
				Parent::TriggerCharacter(pCharacter);
			}
			Activate(pCharacter);
		}
	}
}


void ICharacterGoto::Trigger() // FUNCTION: SHH 0x10754d10 // FUNCTION: SHH360 0x826c0f80
{

	Parent::Trigger();

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (int i = 0; i < m_dMoreCharacters.Length(); ++i)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dMoreCharacters[i], false));
		if (pCharacter)
			TriggerCharacter(pCharacter);
	}
}

bool ICharacterGoto::Activate(ICharacter* pCharacter) // FUNCTION: SHH 0x10754db0 // FUNCTION: SHH360 0x826c1908
{
	ResetOneTimeEvents(pCharacter);

	bool bFound = false;

	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		if (m_dMovingCharacters[i] == pCharacter->GetID())
			bFound = true;
	}

	if (!bFound)
		m_dMovingCharacters.Add(pCharacter->GetID());

	return !bFound;
}


void ICharacterGoto::ResetOneTimeEvents(ICharacter* pCharacter) // FUNCTION: SHH 0x10754e70 // FUNCTION: SHH360 0x826c1a28
{
	for (int i = m_dDidTriggerWhenReachedForTheseCharacters.Length() - 1; i >= 0; --i)
	{
		if (m_dDidTriggerWhenReachedForTheseCharacters[i] == pCharacter->GetID())
			m_dDidTriggerWhenReachedForTheseCharacters.Remove(i);
	}

	for (int i = m_dDidOnReachedGotoForTheseCharacters.Length() - 1; i >= 0; --i)
	{
		if (m_dDidOnReachedGotoForTheseCharacters[i] == pCharacter->GetID())
			m_dDidOnReachedGotoForTheseCharacters.Remove(i);
	}
}

bool ICharacterGoto::Deactivate(ICharacter* pCharacter) // FUNCTION: SHH 0x10754f50 // FUNCTION: SHH360 0x826c1bd0
{
	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		if (m_dMovingCharacters[i] == pCharacter->GetID())
		{
			m_dMovingCharacters.Remove(i);
			return true;
		}
	}
	return false;
}


void ICharacterGoto::UnTrigger() // FUNCTION: SHH 0x10754fd0 // FUNCTION: SHH360 0x826c1068
{
	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dMovingCharacters[i], false));
		if (pCharacter)
			StopMoving(pCharacter);
	}

	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}


void ICharacterGoto::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10755060 // FUNCTION: SHH360 0x826c1150
{
	if (params.elapsed == 0.0)
		return;

	GCORE_PUSH_TIMER("ICharacterGotoTick");

	if (m_nSkipAction != SKIP_NONE && TGO::Cine_IsCutsceneSkipping())
	{

		for (int n = 0; n < m_dMovingCharacters.Length(); ++n)
		{
			ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dMovingCharacters[n], false));

			if (pCharacter && !pCharacter->WaitingForDeletion() && pCharacter->ExecutingGoto(this))
				OnSkip(pCharacter);
		}
	}

	if (m_taskFlags & TASKFLAG_CancelIfAttacked)
	{
		for (int n = m_dMovingCharacters.Length() - 1; n >= 0; --n)
		{
			ICharacter* pChar = static_cast<ICharacter*>(TGO::GetObject(m_dMovingCharacters[n], false));

			if (pChar && pChar->GetAI()->Enemy())
			{
				Deactivate(pChar);
			}
		}
	}

	GCORE_POP_TIMER();
}

TMatrix4 ICharacterGoto::SkipLocation(ICharacter* pCharacter) // FUNCTION: SHH 0x10755200 // FUNCTION: SHH360 0x826c0d78
{
	ASSERTMSG(pCharacter, "Invalid Character! Do not call Skip Location. Internal Error - Tell Michel.");

	TMatrix4 mat(pCharacter ? pCharacter->Mtx_GetWorld() : Mtx_GetWorld());

	if (m_bInitSkipLocation)
	{
		m_groundPoint = pCharacter->Phys_GetGroundPosition(Mtx_GetPosition());
		m_bInitSkipLocation = false;
	}

	mat.rl = m_groundPoint;

	return mat;
}

void ICharacterGoto::StopMoving(ICharacter* pCharacter) // FUNCTION: SHH 0x10755370 // FUNCTION: SHH360 0x826c0a18
{


	if (pCharacter)
	{
		TAIWMFact fact;
		fact.SetFactType(FACT_Task, 1.0f);
		fact.SetTaskType(TASK_UseHint, 1.0f);
		fact.SetTargetObject(GetID(), 1.0f);
		pCharacter->GetAI()->GetWorkingMemory()->ClearWMFact(fact);


		pCharacter->GetAI()->GetBrain()->Set_SelectAction(true);
	}


	Deactivate(pCharacter);
}


void ICharacterGoto::Pausing(ICharacter* pCharacter) // FUNCTION: SHH 0x10755490 // The virtual TriggerWhenReached call awaits matching. // FUNCTION: SHH360 0x826c0af0
{
	TriggerWhenReached(pCharacter);
}

void ICharacterGoto::TriggerWhenReached(ICharacter* pCharacter) // FUNCTION: SHH 0x107554c0 // FUNCTION: SHH360 0x826c1ce0
{

	for (int i = 0; i < m_dDidTriggerWhenReachedForTheseCharacters.Length(); ++i)
	{
		if (m_dDidTriggerWhenReachedForTheseCharacters[i] == pCharacter->GetID())
			return;
	}

	if (m_pTriggeredWhenReached)
	{
		SendTrigger(m_pTriggeredWhenReached, false);

		m_dDidTriggerWhenReachedForTheseCharacters.Add(pCharacter->GetID());
	}
}


void ICharacterGoto::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x10755590 // The base arrival call awaits matching. // FUNCTION: SHH360 0x826c0b00
{
	IAIHint::HandleArrival(pAI);
}

void ICharacterGoto::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x107555b0 // FUNCTION: SHH360 0x826c1318
{
	IAIHint::HandleUseComplete(pAI);

	OnReachedGoto(pAI->m_pCharacter);

	if (m_pNextPoint)
		m_pNextPoint->TriggerCharacter(pAI->GetCharacter());
}

















void ICharacterGoto::OnReachedGoto(ICharacter* pCharacter) // FUNCTION: SHH 0x10755630 // FUNCTION: SHH360 0x826c1e10
{
	if (!pCharacter)
		return;

	bool bDoTriggers = true;
	for (int n = 0; n < m_dDidOnReachedGotoForTheseCharacters.Length(); ++n)
	{
		if (m_dDidOnReachedGotoForTheseCharacters[n] == pCharacter->GetID())
			bDoTriggers = false;
	}

	if (bDoTriggers)
	{
		m_dDidOnReachedGotoForTheseCharacters.Add(pCharacter->GetID());

		TriggerWhenReached(pCharacter);

		if (m_bKill)
		{
			bool bCanBeKilled = true;

			if (m_bKillOffScreen)
			{
				if (TGO::InViewFrustum(pCharacter->Mtx_GetPosition(), pCharacter->GetPrimaryBoundHeight() * GCORE_REAL(0.5)))
				{
					bCanBeKilled = false;
					m_bWaitingForKill = true;
					if (!m_dDeleteCharacters.Contains(pCharacter->GetID()))
						m_dDeleteCharacters.Add(pCharacter->GetID());
				}
			}

			if (bCanBeKilled)
			{
				TGO::Object_Delete(pCharacter);
				int iAt;
				if (m_dTaskCharacters.FindItem(pCharacter, iAt))
				{
					m_dTaskCharacters.Erase(m_dTaskCharacters.Begin() + iAt);
				}
			}
		}
	}
}






































ICharacter* ICharacterGoto::GetPrimaryCharacter() const // FUNCTION: SHH 0x10755870 // The array access and instance-pointer expansion await matching. // FUNCTION: SHH360 0x826c1398
{
	if (m_dTaskCharacters.Length() > 0)
		return m_dTaskCharacters[0];

	return 0;
}
void ICharacterGoto::OnSkip(ICharacter* pCharacter) // FUNCTION: SHH 0x107558c0 // FUNCTION: SHH360 0x826c0b08
{
	switch (m_nSkipAction)
	{
	case SKIP_TELEPORT:

		if (pCharacter)
			pCharacter->Teleport(SkipLocation(pCharacter), false, true, true, false, true, true);
		StopMoving(pCharacter);
		OnReachedGoto(pCharacter);
		break;

	case SKIP_ABORT:

		StopMoving(pCharacter);
		break;
	}
}

bool ICharacterGoto::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10755980 // FUNCTION: SHH360 0x826c2510
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);
	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		IObject* pObject = TGO::GetObject(m_dMovingCharacters[i], false);
		if (pObject)
		{
			TWatchText text;
			text.color = TColor(255, 0, 255, 0);
			text.string = TString("Attracting '%s'", pObject->m_instanceName.ToCharPtr());
			dList.Add(text);
		}
	}
	return true;
}
void ICharacterGoto::GatherSequences(TSequenceUsageTracker* pTracker) // FUNCTION: SHH 0x10755ab0 // FUNCTION: SHH360 0x826c2070
{
	TArray<ICharacter*> dCharacters;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCharacters), TProximity(), ICharacter::GetClassScriptDef(), true, -1, true);
	dCharacters.Add(static_cast<ICharacter*>(TGO::GetPlayer()));

	IObject::GatherSequences(pTracker);

	for (int i = 0; i < dCharacters.Length(); ++i)
	{
		if (!dCharacters[i])
			continue;

		pTracker->Mesh_Begin(dCharacters[i]);
		pTracker->Mesh_InsertSequence(GetSequence().GetBufPtr());
		pTracker->Mesh_End();
	}
}

// FUNCTION: SHH 0x10756420 ??_EICharacterGoto@@UAEPAXI@Z // The character-goto behavior, property bindings or generated body needs retail verification. // FUNCTION: SHH360 0x826c17b0
// FUNCTION: SHH 0x10756460 ??1ICharacterGoto@@UAE@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756580 ?FindItem@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBE_NABU?$IInstancePtr@UICharacter@@@@AAH@Z // FUNCTION: SHH360 0x826c0ee8
template bool TArray<IInstancePtr<ICharacter> >::FindItem(const IInstancePtr<ICharacter>&, int&) const;
// FUNCTION: SHH 0x10756620 ??$Prop_AddInstPtr@UICharacterGoto@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICharacterGoto@@@@G@Z // FUNCTION: SHH360 0x826c2270
template TProperty* TScriptDef::Prop_AddInstPtr<ICharacterGoto>(const char*, IInstancePtr<ICharacterGoto>&, unsigned short);
// FUNCTION: SHH 0x107566e0 ?CreateInstance@?$TScriptDefTemplate@UICharacterGoto@@@@UAEPAUIInstance@@XZ // The character-goto behavior, property bindings or generated body needs retail verification. // FUNCTION: SHH360 0x826c0c10
// FUNCTION: SHH 0x10756860 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterGoto@@@@UAE?AUTTypeInfoPrim@@XZ // The character-goto behavior, property bindings or generated body needs retail verification. // FUNCTION: SHH360 0x826c0eb0
// FUNCTION: SHH 0x10756890 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterGoto@@@@MAEPAUIInstance@@XZ // The character-goto behavior, property bindings or generated body needs retail verification. // FUNCTION: SHH360 0x826c16b8
// FUNCTION: SHH 0x10756a30 ??_G?$TScriptDefTemplate@UICharacterGoto@@@@UAEPAXI@Z // The character-goto behavior, property bindings or generated body needs retail verification. // FUNCTION: SHH360 0x826c0ce8

// FUNCTION: SHH360 0x826c0880 ?GetRTTIName@ICharacterGoto@@SAPBDXZ
// FUNCTION: SHH360 0x826c0890 ??1?$TScriptDefTemplate@UICharacterGoto@@@@UAA@XZ
// FUNCTION: SHH360 0x826c0bc8 ??0?$TScriptDefTemplate@UICharacterGoto@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826c0d38 ?GetPtr@?$IInstancePtr@UICharacterGoto@@@@QBAPAUICharacterGoto@@XZ
// FUNCTION: SHH360 0x826c0d40 ?GetRTTI@ICharacterGoto@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826c0f70 ??B?$IInstancePtr@UICharacterGoto@@@@QBAPAUICharacterGoto@@XZ
// FUNCTION: SHH360 0x826c0f78 ??C?$IInstancePtr@UICharacterGoto@@@@QBAPAUICharacterGoto@@XZ
// FUNCTION: SHH360 0x826c1e08 ?Erase@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAAXPAU?$IInstancePtr@UICharacter@@@@@Z

// FUNCTION: SHH360 0x83192e80 static ??__E__s_ICharacterGotoScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df450 static ??__F__s_ICharacterGotoScriptDef@@YAXXZ
