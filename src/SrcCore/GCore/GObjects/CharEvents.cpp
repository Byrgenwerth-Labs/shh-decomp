// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include "CharEvents.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../GSound.h"
#include <string.h>
#include "IFXHandleManager.h"
#include "ICharacter.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include <limits.h>
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "../../../Slayer/Standard/StdTime.h"
enum { TICK_EVENT_ENTER = 1, TICK_EVENT_EXIT = 2, TICK_EVENT_ALWAYS = 4 };
#include "../ScriptSequenceEditor.h"
#include "../AITools.h"
#include "../AIDatabase.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "IFXGroup.h"
#include "CharScriptImplement.h"
#include "GO.h"
#include "../../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
#include "../../GScriptCore/ScriptMoveConditions.h"
#include "GCoreReal.h"






















void TCharEvent_LoadSound::Init(TCharEventManager* pParent) // FUNCTION: SHH 0x10723140 // FUNCTION: SHH360 0x8269c2b0
{
	if (!m_soundCueName.IsEmpty())
	{
		GSound* pSound = new GSound();

		if (pSound->Init(pParent->GetCharacter()->GetScriptDef(), m_soundCueName))
		{
			pParent->AddSound(pSound);
		}
		else
		{
			delete pSound;
			pSound = 0;
		}

		m_pSound = pSound;
	}
}



void TCharEvent_LoadSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723280 // FUNCTION: SHH360 0x826a1b48
{
	f.XML_Attr("CueName", m_soundCueName);
}



bool TCharEvent_LoadSound::InGameSequenceEditorValidateEventData(TInGameSequenceEditorBaseGroup* pDisplay) // FUNCTION: SHH 0x107232b0 // FUNCTION: SHH360 0x8269c3a0
{
	if (m_soundCueName.IsEmpty())
	{
		pDisplay->ErrorMessage(TString("Load Sound Events must reference a cue name"), 180);
		return false;
	}

	return true;
}




void TCharEvent_LoadFX::PreCache() // FUNCTION: SHH 0x10723360 // FUNCTION: SHH360 0x8269c440
{
	IFXHandleManager::PreCacheEffect(m_fxID);
}



void TCharEvent_LoadFX::Init(TCharEventManager* pParent) // FUNCTION: SHH 0x10723380 // FUNCTION: SHH360 0x8269df90
{
	if (!m_refID.IsEmpty() && !m_fxID.IsEmpty())
	{
		TFXHandle* pHandle = IFXHandleManager::SpawnHandle(m_fxID, pParent->GetCharacter());
		if (pHandle)
			pParent->AddFX(*m_refID, pHandle);
	}


}



void TCharEvent_LoadFX::InitInLevel(TCharEventManager* pParent) // FUNCTION: SHH 0x10723440 // FUNCTION: SHH360 0x8269e030
{
	TFXHandle* pHandle = pParent->GetFX(*m_refID);
	if (pHandle)
	{

		unsigned int id = pHandle->GetID();

		if (!m_attachmentName.IsEmpty())
		{
			pHandle->GetFXGroup()->Attach_Attachment(pParent->GetCharacter()->GetID(), m_attachmentName);
		}
		else if (!m_boneName.IsEmpty())
		{

			pParent->GetCharacter()->m_script->FX_AttachBone(id, m_boneName, true, 0);
		}
		if (m_offset.IsNonZero())
		{
			pParent->GetCharacter()->m_script->FX_SetOffset(id, m_offset.x, m_offset.y, m_offset.z, m_rotation.x, m_rotation.y, m_rotation.z, 1);
		}
	}
}



void TCharEvent_LoadFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723610 // FUNCTION: SHH360 0x826a25f8
{
	f.XML_Attr("ID", m_fxID);
	f.XML_Attr("RefID", m_refID);
	f.XML_Attr("AttachmentName", m_attachmentName);
	f.XML_Attr("BoneName", m_boneName);
	f.XML_Element("vector3", m_offset, "offset", "id");
	f.XML_Element("vector3", m_rotation, "rotation", "id");
}











inline int TCharEvent_Sequence::TickSort(TCharEvent_TickEvent* const* p1, TCharEvent_TickEvent* const* p2) // FUNCTION: SHH 0x10725f60 // FUNCTION: SHH360 0x8269c448
{
	if ((*p1)->GetTick() < (*p2)->GetTick()) return -1;
	if ((*p1)->GetTick() > (*p2)->GetTick()) return 1;
	return 0;
}








TCharEvent_Sequence::TCharEvent_Sequence() : m_isAnim(false), m_pParent(0) // FUNCTION: SHH 0x107236b0 // FUNCTION: SHH360 0x8269fcf8
{
}



TCharEvent_Sequence::~TCharEvent_Sequence() // FUNCTION: SHH 0x10723740 // FUNCTION: SHH360 0x8269fe88
{
	for (int i = 0; i < m_events.Length(); ++i)
		delete m_events[i];
	m_events.Clear();
}



void TCharEvent_Sequence::Init(TCharEventManager* pParent) // FUNCTION: SHH 0x10723820 // FUNCTION: SHH360 0x8269efe8
{

	if (m_isAnim)
		pParent->AddAnimLink(*m_seqName, this);
	else
		pParent->AddSequenceLink(*m_seqName, this);
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->Init(pParent);

	m_events.Sort(TickSort);
}



void TCharEvent_Sequence::InitInLevel(TCharEventManager* pParent) // FUNCTION: SHH 0x107238d0 // FUNCTION: SHH360 0x8269f1a0
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->InitInLevel(pParent);
}



void TCharEvent_Sequence::FrameTick(int tick, TCharEventManager* pParent) // FUNCTION: SHH 0x10723930 // FUNCTION: SHH360 0x8269f268
{






	if (TInGameSequenceEditor::Instance()->ShouldIgnoreEvent())
		return;




	for (int i = 0; i < m_events.Length(); ++i)
	{
		if (m_events[i]->GetFlags() & TICK_EVENT_ALWAYS)
		{
			m_events[i]->Event_Trigger(pParent);
			continue;
		}

		if (m_events[i]->GetFlags())
			continue;

		int eventTick = m_events[i]->GetTick();
		if (eventTick == tick)
			m_events[i]->Event_Trigger(pParent);
		else if (eventTick > tick)
			break;
	}
}



void TCharEvent_Sequence::OnEnter(TCharEventManager* pParent) // FUNCTION: SHH 0x10723a70 // FUNCTION: SHH360 0x8269f3c8
{
	for (int i = 0; i < m_events.Length(); ++i)
		if (m_events[i]->GetFlags() & TICK_EVENT_ENTER)
			m_events[i]->Event_Trigger(pParent);
}



void TCharEvent_Sequence::OnExit(TCharEventManager* pParent) // FUNCTION: SHH 0x10723b00 // FUNCTION: SHH360 0x8269f4f0
{
	for (int i = 0; i < m_events.Length(); ++i)
		if (m_events[i]->GetFlags() & TICK_EVENT_EXIT)
			m_events[i]->Event_Trigger(pParent);
}



inline TCharEvent_TickEvent* TCharTickEventController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10727830 // FUNCTION: SHH360 0x826a0bc8
{
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_AINotifySound)) == 0) { TCharEvent_AINotifySound* p = new TCharEvent_AINotifySound; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_PlaySound)) == 0) { TCharEvent_PlaySound* p = new TCharEvent_PlaySound; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_StopSound)) == 0) { TCharEvent_StopSound* p = new TCharEvent_StopSound; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_Footstep)) == 0) { TCharEvent_Footstep* p = new TCharEvent_Footstep; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_StopFootstep)) == 0) { TCharEvent_StopFootstep* p = new TCharEvent_StopFootstep; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_TriggerFX)) == 0) { TCharEvent_TriggerFX* p = new TCharEvent_TriggerFX; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_ExecuteScript)) == 0) { TCharEvent_ExecuteScript* p = new TCharEvent_ExecuteScript; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_ItemCollision)) == 0) { TCharEvent_ItemCollision* p = new TCharEvent_ItemCollision; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_ChangeVelocity)) == 0) { TCharEvent_ChangeVelocity* p = new TCharEvent_ChangeVelocity; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_ChangeHealth)) == 0) { TCharEvent_ChangeHealth* p = new TCharEvent_ChangeHealth; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_SetAnimSpeed)) == 0) { TCharEvent_SetAnimSpeed* p = new TCharEvent_SetAnimSpeed; p->XML_Serialize(f); return p; }
	if (StrICmp(name, CHAR_EVENT_TAG(CharEvent_AICounterOffer)) == 0) { TCharEvent_AICounterOffer* p = new TCharEvent_AICounterOffer; p->XML_Serialize(f); return p; }
	return 0;
}



void TCharEvent_Sequence::InGameSequenceEditorDeleteEvent(TCharEvent_TickEvent* pOldEvent) // FUNCTION: SHH 0x10723b90 // FUNCTION: SHH360 0x826a1010
{
	if (m_events.RemoveItem(pOldEvent))
	{


		delete pOldEvent;
	}
	InGameSequenceEditorRequestReSort();
	m_pParent->SetUpdated();
}

void TCharEvent_Sequence::InGameSequenceEditorRequestReSort() // FUNCTION: SHH 0x10723c10 // FUNCTION: SHH360 0x8269f618
{
	m_events.Sort(TickSort);
}

void TCharEvent_Sequence::InGameSequenceEditorAddEvent(TCharEvent_TickEvent* pNewEvent) // FUNCTION: SHH 0x10723c30 // FUNCTION: SHH360 0x826a1608
{
	m_events.Add(pNewEvent);
	InGameSequenceEditorRequestReSort();
	m_pParent->SetUpdated();
}



void TCharEvent_Sequence::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723c70 // FUNCTION: SHH360 0x826a1b60
{

	f.XML_Attr("Name", m_seqName);
	f.XML_Attr("IsAnim", m_isAnim);
	f.XML_ElementInstanceList(TCharTickEventController(), m_events, INT_MAX);
	// statement
}



void TCharEvent_TickEvent::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723ce0 // FUNCTION: SHH360 0x826a1be0
{






	bool enter = (m_flags & TICK_EVENT_ENTER) > 0;
	bool exit = (m_flags & TICK_EVENT_EXIT) > 0;
	bool always = (m_flags & TICK_EVENT_ALWAYS) > 0;
	f.XML_Attr("Frame", reinterpret_cast<short&>(m_tick));
	f.XML_Attr("Enter", enter);
	f.XML_Attr("Exit", exit);
	f.XML_Attr("Always", always);
	m_flags = enter ? m_flags | TICK_EVENT_ENTER : m_flags & ~TICK_EVENT_ENTER;
	m_flags = exit ? m_flags | TICK_EVENT_EXIT : m_flags & ~TICK_EVENT_EXIT;
	m_flags = always ? m_flags | TICK_EVENT_ALWAYS : m_flags & ~TICK_EVENT_ALWAYS;

}


void TCharEvent_PlaySound::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10723e00 // FUNCTION: SHH360 0x8269e180
{
	GSound* pSound = pParent->GetSound(*m_cueName);

	if (pSound && m_volume != 0.0f)
	{

		if (!pSound->IsValid())
		{
			pSound->Init();
		}
		pSound->LinkToObject(pParent->GetCharacter()->GetID());
		pSound->Play(m_volume / GCORE_REAL(100.0));
	}
	else if (TInGameSequenceEditor::Instance()->GetVisible() && !m_cueName.IsEmpty())
	{
		TInGameSequenceEditor::Instance()->ErrorMessage(TString("Unable to find sound %s", m_cueName), 180);
	}


}



void TCharEvent_PlaySound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723f70 // FUNCTION: SHH360 0x826a1d10
{
	TCharEvent_TickEvent::XML_Serialize(f);

	f.XML_Attr("CueName", m_cueName);
	f.XML_Attr("LoopCount", m_loopCount);
	f.XML_Attr("PitchVariation", m_pitchVariation);
	f.XML_Attr("Volume", m_volume);
	f.XML_Attr("Range", m_range);
}





void TCharEvent_AINotifySound::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10723ff0 // FUNCTION: SHH360 0x8269f6b0
{


	if (TAITools::GetElapsedTime() < m_fNextTriggerTime)
		return;





	for (unsigned int i = 0; i < m_dMoveConditions.Length(); ++i)
	{
		TXMLMoveCondition& cond = m_dMoveConditions.At(i);
		if (cond.m_moveCondition != 0)
		{

			bool bMet = pParent->GetCharacter()->m_script->IsMoveConditionMet(cond.m_moveCondition, 0.0f, 0, 0);
			if (bMet != cond.m_bValue)
				return;
		}
	}








	TGO::MakeNoise(pParent->GetCharacter(), pParent->GetCharacter()->Mtx_GetPosition(), m_fVolume, (EAIStimulusType)m_eStimType, 0);

	m_fNextTriggerTime = TAITools::GetElapsedTime() + m_fInterval;
}



void TCharEvent_AINotifySound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724100 // FUNCTION: SHH360 0x826a24a8
{
	TCharEvent_TickEvent::XML_Serialize(f);




	f.XML_Attr("Stimulus", stimTypeName);
	if (f.XML_IsReading())
	{
		if (!stimTypeName.IsEmpty())
		{
			m_eStimType = TAITools::StimulusNameToEnum(*stimTypeName);
		}
		else
		{
			m_eStimType = STIMTYPE_DisturbanceSound;
		}
		TAIDB_StimulusRecord* pStimDB = TAIDatabaseMgr::GetInstance()->GetStimulusRecord((EAIStimulusType)m_eStimType);
		ASSERTMSG(pStimDB, TString("Unable to locate database record for stimulus \"%s\".", *stimTypeName).GetBufPtr());
		m_fInterval = pStimDB->fDuration;
	}


	f.XML_Attr("Volume", m_fVolume);
	f.XML_ElementList("MoveCondition", m_dMoveConditions, INT_MAX);
}

void TCharEvent_AINotifySound::TXMLMoveCondition::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724320 // FUNCTION: SHH360 0x826a1db0
{





	f.XML_Attr("Name", moveConditionName);
	if (f.XML_IsReading())
		m_moveCondition = MoveCondition_Get(*moveConditionName);

	f.XML_Attr("Value", conditionValue);
	if (f.XML_IsReading())
	{

		if (StrICmp(*conditionValue, "true") == 0 || StrICmp(*conditionValue, "1") == 0)
		{
			m_bValue = true;
		}
		else
		{
			m_bValue = false;
		}
	}
}




void TCharEvent_StopSound::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724410 // FUNCTION: SHH360 0x8269e298
{
	GSound* pSound = pParent->GetSound(*m_refID);
	if (pSound)
		pSound->Stop();
}


void TCharEvent_StopSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724450 // FUNCTION: SHH360 0x826a1e98
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("RefID", m_refID);
}





TCharEvent_Footstep::TCharEvent_Footstep() : m_volume(100.0f), m_range(500.0f) // FUNCTION: SHH 0x10724490 // FUNCTION: SHH360 0x8269c478
{
}



void TCharEvent_Footstep::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724560 // FUNCTION: SHH360 0x8269e348
{


	if (m_boneName.IsEmpty())
	{
		Warning(WARNING_Scripting, TString("Footstep event for character %s missing bonename!", pParent->GetCharacter()->Cine_GetScriptName()));
		return;
	}



	if (!m_loopID.IsEmpty())
	{
		pParent->GetCharacter()->PlayLoopingFootstep(*m_loopID, *m_type, *m_option, m_boneName, m_volume, m_range);
		return;
	}

	float pitch = 1.0f;


	if (m_pitchVariation != 0.0f)
	{
		float var = m_pitchVariation;
		var *= 0.01f; pitch += var * GCORE_REAL(0.5); var = TGO::Rand(var); pitch -= var;
	}

	pParent->GetCharacter()->PlayFootstep(*m_type, *m_option, m_boneName, m_volume, m_range, pitch);

}



void TCharEvent_Footstep::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724800 // FUNCTION: SHH360 0x826a1ee8
{
	TCharEvent_TickEvent::XML_Serialize(f);

	f.XML_Attr("Type", m_type);
	f.XML_Attr("Option", m_option);
	f.XML_Attr("LoopID", m_loopID);
	f.XML_Attr("BoneName", m_boneName);
	f.XML_Attr("Volume", m_volume);
	f.XML_Attr("PitchVariation", m_pitchVariation);
	f.XML_Attr("Range", m_range);
}




void TCharEvent_StopFootstep::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x107248b0 // FUNCTION: SHH360 0x8269e4f0
{
	if (!m_loopID.IsEmpty())
		pParent->GetCharacter()->StopLoopingFootstep(*m_loopID);
}



void TCharEvent_StopFootstep::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724920 // FUNCTION: SHH360 0x826a1fb0
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("LoopID", m_loopID);
}




void TCharEvent_TriggerFX::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724960 // FUNCTION: SHH360 0x8269e560
{
	if (m_event == 1)
		return;
	TFXHandle* pHandle = pParent->GetFX(*m_refID);
	if (pHandle)
		pHandle->ProcEvent(TFXEvent((EParticleEventMsg)m_event));
}





void TCharEvent_TriggerFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107249d0 // FUNCTION: SHH360 0x826a2000
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("RefID", m_refID);




	f.XML_Attr("Event", eventName);
	if (f.XML_IsReading())
	{
		for (int i = 0; PARTICLE_EVENT_NAMES[i]; ++i)
		{
			if (StrICmp(PARTICLE_EVENT_NAMES[i], *eventName) == 0)
			{
				m_event = i;
				break;
			}
		}
	}
}




void TCharEvent_ExecuteScript::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724a90 // FUNCTION: SHH360 0x8269c580
{
	if (!m_script.IsEmpty())
	{
		pParent->GetCharacter()->ExecuteScript(m_script, TTickTime::TicksToTime(m_delayTicks), 0);
	}
}

void TCharEvent_ExecuteScript::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724b20 // FUNCTION: SHH360 0x826a20c8
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("DelayTicks", m_delayTicks);
	f.XML_Attr("Script", m_script);
}





TCharEvent_ItemCollision::TCharEvent_ItemCollision() : m_swing(true), m_toggle(false), m_enable(true), m_scale(false), m_allowSelfDamage(false), m_scaleRadius(1.0f), m_scaleLength(1.0f) // FUNCTION: SHH 0x10724b70 // FUNCTION: SHH360 0x8269c618
{
}



void TCharEvent_ItemCollision::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724c00 // FUNCTION: SHH360 0x8269c6a0
{
	ICharacter* pChar = pParent->GetCharacter();
	IPickup* pPickup = pChar->Inventory()->HeldItem();
	if (pPickup)
	{
		if (m_scale)
			pPickup->CapsuleScale(m_scaleRadius, m_scaleLength);

		if (m_toggle)
		{
			if (m_enable)
			{
				pPickup->SetAttackerSequence(pChar);
				if (m_swing)
					pPickup->Event_Swing();
			}
			else
			{
				if (m_swing)
					pPickup->UnFire(0, TVector::ZERO);
				pPickup->CapsuleScale(1.0f, 1.0f);
			}
			pPickup->SetCollision(m_enable, false, m_allowSelfDamage, false);
		}
	}
}



void TCharEvent_ItemCollision::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724d20 // FUNCTION: SHH360 0x826a2128
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Swing", m_swing);
	f.XML_Attr("Toggle", m_toggle);
	f.XML_Attr("Enable", m_enable);
	f.XML_Attr("Scale", m_scale);
	f.XML_Attr("AllowSelfDamage", m_allowSelfDamage);
	f.XML_Attr("RadiusScale", m_scaleRadius);
	f.XML_Attr("LengthScale", m_scaleLength);
}





TCharEvent_ChangeVelocity::TCharEvent_ChangeVelocity() : m_add(true), m_localSpace(true), m_magnitude(0.0f), m_dir(0.0f, 1.0f, 0.0f) // FUNCTION: SHH 0x10724dd0 // FUNCTION: SHH360 0x8269e608
{
}



void TCharEvent_ChangeVelocity::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724e70 // FUNCTION: SHH360 0x8269e810
{
	ICharacter* pCharacter = pParent->GetCharacter();
	if (pCharacter->BlockVelocityChanges())
		return;

	if (m_localSpace)
	{
		TVector globSpace;
		pCharacter->pScriptData->ConvertCharToGlob(m_dir, globSpace);
		globSpace *= m_magnitude;
		if (m_add)
			pCharacter->AddVelocity(globSpace);
		else
			pCharacter->SetVelocity(globSpace);
	}
	ASSERTMSG((pCharacter->GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pCharacter->GetVelocity().x, pCharacter->GetVelocity().y, pCharacter->GetVelocity().z, __LINE__, __FILE__));
}



void TCharEvent_ChangeVelocity::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725050 // FUNCTION: SHH360 0x826a21f0
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Add", m_add);
	f.XML_Attr("LocalSpace", m_localSpace);
	f.XML_Attr("Magnitude", m_magnitude);
	f.XML_Attr("X", m_dir.x);
	f.XML_Attr("Y", m_dir.y);
	f.XML_Attr("Z", m_dir.z);
	if (f.XML_IsReading())
	m_dir.Normalize();
}




void TCharEvent_ChangeHealth::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10725120 // FUNCTION: SHH360 0x8269c7c8
{
	pParent->GetCharacter()->Health_Change(m_delta, false, 0);
}



void TCharEvent_ChangeHealth::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725160 // FUNCTION: SHH360 0x826a2308
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Delta", m_delta);
}





TCharEvent_SetAnimSpeed::TCharEvent_SetAnimSpeed() : m_speed(1.0f) // FUNCTION: SHH 0x107251a0 // FUNCTION: SHH360 0x8269c7f0
{
}



void TCharEvent_SetAnimSpeed::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10725200 // FUNCTION: SHH360 0x8269c858
{
	pParent->GetCharacter()->m_script->Anim_SetSpeed(m_speed, 0);
}



void TCharEvent_SetAnimSpeed::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725240 // FUNCTION: SHH360 0x826a2358
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Speed", m_speed);
}





TCharEvent_AICounterOffer::TCharEvent_AICounterOffer() : m_activate(true) // FUNCTION: SHH 0x10725280 // FUNCTION: SHH360 0x8269c870
{
}



void TCharEvent_AICounterOffer::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10725310 // FUNCTION: SHH360 0x8269ea10
{
	if (!m_key.IsEmpty())
		pParent->GetCharacter()->OfferCounterToTarget(m_key.GetBufPtr(), m_activate, -1.0f, false);
}



void TCharEvent_AICounterOffer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725390 // FUNCTION: SHH360 0x826a23a8
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Key", m_key);
	f.XML_Attr("Activate", m_activate);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10725f20 ??_ETCharEvent_Sequence@@UAEPAXI@Z // FUNCTION: SHH360 0x826a0b78
// FUNCTION: SHH 0x107260e0 ??_ETCharEvent_TickEvent@@UAEPAXI@Z // FUNCTION: SHH360 0x8269d0e8
// FUNCTION: SHH 0x10726120 ??1TCharEvent_TickEvent@@UAE@XZ // FUNCTION: SHH360 0x8269bd70
// FUNCTION: SHH 0x10726260 ??_ETCharEvent_Footstep@@UAEPAXI@Z // FUNCTION: SHH360 0x8269e2d0
// FUNCTION: SHH 0x107262a0 ??1TCharEvent_Footstep@@UAE@XZ // FUNCTION: SHH360 0x8269c528
// FUNCTION: SHH 0x10726460 ??_ETCharEvent_ItemCollision@@UAEPAXI@Z // FUNCTION: SHH360 0x8269e5c0
// FUNCTION: SHH 0x107265c0 ??_ETCharEvent_ChangeVelocity@@UAEPAXI@Z // FUNCTION: SHH360 0x8269e7c8
// FUNCTION: SHH 0x10726720 ??_GTCharEvent_SetAnimSpeed@@UAEPAXI@Z // FUNCTION: SHH360 0x8269e968
// FUNCTION: SHH 0x10726880 ??_GTCharEvent_AICounterOffer@@UAEPAXI@Z // FUNCTION: SHH360 0x8269e9b0
// FUNCTION: SHH 0x107271d0 ??_E?$TArray@PAUTCharEvent_TickEvent@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8269f8b0
// FUNCTION: SHH 0x10728310 ??_GTCharEvent_PlaySound@@UAEPAXI@Z // FUNCTION: SHH360 0x8269d268
// FUNCTION: SHH 0x107285c0 ??_ETCharEvent_AINotifySound@@UAEPAXI@Z // FUNCTION: SHH360 0x826a1598
// FUNCTION: SHH 0x10728600 ??1TCharEvent_AINotifySound@@UAE@XZ // FUNCTION: SHH360 0x826a0b28
// FUNCTION: SHH 0x10728850 ??_GTCharEvent_StopSound@@UAEPAXI@Z // FUNCTION: SHH360 0x8269d400
// FUNCTION: SHH 0x10728a90 ??_GTCharEvent_StopFootstep@@UAEPAXI@Z // FUNCTION: SHH360 0x8269d6d0
TCharEvent_StopSound::TCharEvent_StopSound() {} // FUNCTION: SHH 0x10728690 // FUNCTION: SHH360 0x8269be98
TCharEvent_StopFootstep::TCharEvent_StopFootstep() {} // FUNCTION: SHH 0x107288d0 // FUNCTION: SHH360 0x8269bf78
// FUNCTION: SHH 0x10728cf0 ??_ETCharEvent_TriggerFX@@UAEPAXI@Z // FUNCTION: SHH360 0x8269d868
// FUNCTION: SHH 0x10728eb0 ??_ETCharEvent_ExecuteScript@@UAEPAXI@Z // FUNCTION: SHH360 0x8269da08
// FUNCTION: SHH 0x10729050 ??_GTCharEvent_ChangeHealth@@UAEPAXI@Z // FUNCTION: SHH360 0x8269dcd8
// FUNCTION: SHH 0x10729320 ??_E?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826a01b8
// FUNCTION: SHH 0x10729f40 ??1TXMLMoveCondition@TCharEvent_AINotifySound@@QAE@XZ // FUNCTION: SHH360 0x8269cd58
// FUNCTION: SHH 0x1072a570 ??0TXMLMoveCondition@TCharEvent_AINotifySound@@QAE@ABU01@@Z // FUNCTION: SHH360 0x8269cdd0
// FUNCTION: SHH 0x1072ab00 ??4TXMLMoveCondition@TCharEvent_AINotifySound@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x8269ced8


// FUNCTION: SHH 0x10727630 ?At@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEAAUTXMLMoveCondition@TCharEvent_AINotifySound@@H@Z // FUNCTION: SHH360 0x8269cc10
template TCharEvent_AINotifySound::TXMLMoveCondition& TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::At(int);
// FUNCTION: SHH 0x10729090 ??0?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAE@XZ // FUNCTION: SHH360 0x8269c9b8
template TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::TArray();
// FUNCTION: SHH 0x10729110 ??1?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAE@XZ // FUNCTION: SHH360 0x826a0078
template TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::~TArray();
// FUNCTION: SHH 0x10729210 ?OnHeapSwitch@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEXXZ // FUNCTION: SHH360 0x8269ca10
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::OnHeapSwitch();
// FUNCTION: SHH 0x10729250 ?OnHeapReset@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEXXZ // FUNCTION: SHH360 0x826a0120
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::OnHeapReset();
// FUNCTION: SHH 0x10729360 ??$Destroy@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@0@Z // FUNCTION: SHH360 0x8269f9f0
template void opt::Destroy<TCharEvent_AINotifySound::TXMLMoveCondition*>(TCharEvent_AINotifySound::TXMLMoveCondition*, TCharEvent_AINotifySound::TXMLMoveCondition*);
// FUNCTION: SHH 0x107299b0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z // FUNCTION: SHH360 0x826a19d0
template void TXMLPropertyTextStreamReader::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x10729b80 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z // FUNCTION: SHH360 0x826a1750
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x10729ce0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z // FUNCTION: SHH360 0x826a0540
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x10729eb0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z // FUNCTION: SHH360 0x8269eca8
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x1072a290 ?SetLength@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXHABUTXMLMoveCondition@TCharEvent_AINotifySound@@@Z // FUNCTION: SHH360 0x826a12e0
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::SetLength(int, TCharEvent_AINotifySound::TXMLMoveCondition const&);
// FUNCTION: SHH 0x1072a620 ?Add@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEHABUTXMLMoveCondition@TCharEvent_AINotifySound@@@Z // FUNCTION: SHH360 0x826a14b0
template int TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Add(TCharEvent_AINotifySound::TXMLMoveCondition const&);
// FUNCTION: SHH 0x1072a800 ?Erase@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@0@Z // FUNCTION: SHH360 0x8269fb98
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Erase(TCharEvent_AINotifySound::TXMLMoveCondition*, TCharEvent_AINotifySound::TXMLMoveCondition*);
// FUNCTION: SHH 0x1072a8f0 ?SetAllocLength@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXH@Z // FUNCTION: SHH360 0x826a06c8
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::SetAllocLength(int);
// FUNCTION: SHH 0x1072aa60 ?Expand@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@AAEXH@Z // FUNCTION: SHH360 0x826a07e8
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Expand(int);
// FUNCTION: SHH 0x1072ab60 ?Allocate@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@CAPAUTXMLMoveCondition@TCharEvent_AINotifySound@@H@Z // FUNCTION: SHH360 0x8269cf68
template TCharEvent_AINotifySound::TXMLMoveCondition* TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Allocate(int);
// FUNCTION: SHH 0x1072abb0 ?MoveToNewBuffer@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@AAEXXZ // FUNCTION: SHH360 0x826a0890
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::MoveToNewBuffer();

// FUNCTION: SHH 0x10726900 ??0?$TArray@PAUTCharEvent_TickEvent@@@@QAE@XZ // FUNCTION: SHH360 0x8269c938
template TArray<TCharEvent_TickEvent*>::TArray();
// FUNCTION: SHH 0x10726980 ??1?$TArray@PAUTCharEvent_TickEvent@@@@UAE@XZ // FUNCTION: SHH360 0x8269f788
template TArray<TCharEvent_TickEvent*>::~TArray();
// FUNCTION: SHH 0x10726a70 ?Clear@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXXZ // FUNCTION: SHH360 0x8269f800
template void TArray<TCharEvent_TickEvent*>::Clear();
// FUNCTION: SHH 0x10726af0 ?OnHeapSwitch@?$TArray@PAUTCharEvent_TickEvent@@@@UAEXXZ // FUNCTION: SHH360 0x8269c990
template void TArray<TCharEvent_TickEvent*>::OnHeapSwitch();
// FUNCTION: SHH 0x10726b30 ?OnHeapReset@?$TArray@PAUTCharEvent_TickEvent@@@@UAEXXZ // FUNCTION: SHH360 0x8269f848
template void TArray<TCharEvent_TickEvent*>::OnHeapReset();
// FUNCTION: SHH 0x10726bf0 ?Add@?$TArray@PAUTCharEvent_TickEvent@@@@QAEHABQAUTCharEvent_TickEvent@@@Z // FUNCTION: SHH360 0x826a1098
template int TArray<TCharEvent_TickEvent*>::Add(TCharEvent_TickEvent* const&);
// FUNCTION: SHH 0x10726d50 ?Sort@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXP6AHPBQAUTCharEvent_TickEvent@@0@Z@Z // FUNCTION: SHH360 0x8269eb18
template void TArray<TCharEvent_TickEvent*>::Sort(int (__cdecl*)(TCharEvent_TickEvent* const*, TCharEvent_TickEvent* const*));
// FUNCTION: SHH 0x10727210 ?At@?$TArray@PAUTCharEvent_TickEvent@@@@QAEAAPAUTCharEvent_TickEvent@@H@Z // FUNCTION: SHH360 0x8269ca68
template TCharEvent_TickEvent*& TArray<TCharEvent_TickEvent*>::At(int);
// FUNCTION: SHH 0x10727300 ?Remove@?$TArray@PAUTCharEvent_TickEvent@@@@QAE_NH@Z // FUNCTION: SHH360 0x8269f900
template bool TArray<TCharEvent_TickEvent*>::Remove(int);
// FUNCTION: SHH 0x10727370 ?Idx@?$TArray@PAUTCharEvent_TickEvent@@@@QBEHABQAUTCharEvent_TickEvent@@@Z // FUNCTION: SHH360 0x8269caf0
template int TArray<TCharEvent_TickEvent*>::Idx(TCharEvent_TickEvent* const&) const;
// FUNCTION: SHH 0x107273d0 ?Sort@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXHHP6AHPBQAUTCharEvent_TickEvent@@0@Z@Z // FUNCTION: SHH360 0x8269cb38
template void TArray<TCharEvent_TickEvent*>::Sort(int, int, int (__cdecl*)(TCharEvent_TickEvent* const*, TCharEvent_TickEvent* const*));
// FUNCTION: SHH 0x107274e0 ?Expand@?$TArray@PAUTCharEvent_TickEvent@@@@AAEXH@Z // FUNCTION: SHH360 0x826a0208
template void TArray<TCharEvent_TickEvent*>::Expand(int);
// FUNCTION: SHH 0x10727580 ?MoveToNewBuffer@?$TArray@PAUTCharEvent_TickEvent@@@@AAEXXZ // FUNCTION: SHH360 0x8269f960
template void TArray<TCharEvent_TickEvent*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10729fb0 ?Erase@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXPAPAUTCharEvent_TickEvent@@0@Z // FUNCTION: SHH360 0x8269ed90
template void TArray<TCharEvent_TickEvent*>::Erase(TCharEvent_TickEvent**, TCharEvent_TickEvent**);
// FUNCTION: SHH 0x1072a090 ?SetAllocLength@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXH@Z // FUNCTION: SHH360 0x8269fa20
template void TArray<TCharEvent_TickEvent*>::SetAllocLength(int);
// FUNCTION: SHH 0x1072a240 ?Allocate@?$TArray@PAUTCharEvent_TickEvent@@@@CAPAPAUTCharEvent_TickEvent@@H@Z // FUNCTION: SHH360 0x8269cd90
template TCharEvent_TickEvent** TArray<TCharEvent_TickEvent*>::Allocate(int);

// FUNCTION: SHH 0x10726ee0 ??$XML_Attr@F@TXMLPropertyFormatter@@QAE_NPBDAAF@Z // FUNCTION: SHH360 0x826a18d8
template bool TXMLPropertyFormatter::XML_Attr<short>(char const*, short&);
// FUNCTION: SHH 0x10729870 ??$XML_Attr@F@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAF@Z // FUNCTION: SHH360 0x826a04c0
template bool TXMLPropertyTextStreamReader::XML_Attr<short>(TXMLPropertyFormatter&, char const*, short&);

// FUNCTION: SHH 0x10726d80 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyFormatter@@QAEXABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z // FUNCTION: SHH360 0x826a1658
// FUNCTION: SHH 0x10727720 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z // FUNCTION: SHH360 0x826a1178
// FUNCTION: SHH 0x10729410 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z // FUNCTION: SHH360 0x826a1228
// FUNCTION: SHH 0x10729540 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z // FUNCTION: SHH360 0x826a02b0
// FUNCTION: SHH 0x10729740 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z // FUNCTION: SHH360 0x8269eb38
// FUNCTION: SHH 0x10729920 ??$GetIntValue@F@@YAXAAFABUTString@@@Z // FUNCTION: SHH360 0x8269ea80
// FUNCTION: SHH 0x1072a3d0 ??$SerializeAttribute@F@TXMLPropNodeLink@@QAEXPBDABF@Z // FUNCTION: SHH360 0x826a13b8
// FUNCTION: SHH 0x1072ac30 ??$UninitializedCopy@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@PAU12@@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@00@Z // FUNCTION: SHH360 0x8269fc98
// FUNCTION: SHH 0x1072acf0 ??$MoveOpt@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@PAU12@@detail@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8269ef50
// FUNCTION: SHH 0x10727060 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z // FUNCTION: SHH360 0x826a2408
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);

// FUNCTION: SHH360 0x8269bd00 ?XML_SerializationDelegate@@YAXAAUTString@@F@Z
// FUNCTION: SHH360 0x8269bd18 ?GetCharacter@TCharEventManager@@QBAPAUICharacter@@XZ
// FUNCTION: SHH360 0x8269bd20 ??0TCharEvent_TickEvent@@QAA@XZ
// FUNCTION: SHH360 0x8269bd40 ?GetRTTIName@TCharEvent_TickEvent@@SAPBDXZ
// FUNCTION: SHH360 0x8269bd60 ?GetTick@TCharEvent_TickEvent@@QBAGXZ
// FUNCTION: SHH360 0x8269bd68 ?GetFlags@TCharEvent_TickEvent@@QBAEXZ
// FUNCTION: SHH360 0x8269be08 ?GetRTTIName@TCharEvent_PlaySound@@SAPBDXZ
// FUNCTION: SHH360 0x8269be38 ??1TCharEvent_PlaySound@@UAA@XZ
// FUNCTION: SHH360 0x8269bee8 ?GetRTTIName@TCharEvent_StopSound@@SAPBDXZ
// FUNCTION: SHH360 0x8269bf18 ??1TCharEvent_StopSound@@UAA@XZ
// FUNCTION: SHH360 0x8269bfc8 ?GetRTTIName@TCharEvent_StopFootstep@@SAPBDXZ
// FUNCTION: SHH360 0x8269bff8 ??1TCharEvent_StopFootstep@@UAA@XZ
// FUNCTION: SHH360 0x8269c0a8 ?GetRTTIName@TCharEvent_TriggerFX@@SAPBDXZ
// FUNCTION: SHH360 0x8269c0d8 ??1TCharEvent_TriggerFX@@UAA@XZ
// FUNCTION: SHH360 0x8269c130 ??0TCharEvent_ExecuteScript@@QAA@XZ
// FUNCTION: SHH360 0x8269c180 ?GetRTTIName@TCharEvent_ExecuteScript@@SAPBDXZ
// FUNCTION: SHH360 0x8269c1b0 ??1TCharEvent_ExecuteScript@@UAA@XZ
// FUNCTION: SHH360 0x8269c220 ??0TCharEvent_ChangeHealth@@QAA@XZ
// FUNCTION: SHH360 0x8269c248 ?GetRTTIName@TCharEvent_ChangeHealth@@SAPBDXZ
// FUNCTION: SHH360 0x8269c278 ??1TCharEvent_ChangeHealth@@UAA@XZ
// FUNCTION: SHH360 0x8269c2a8 ?ShouldIgnoreEvent@TInGameSequenceEditor@@QBA_NXZ
// FUNCTION: SHH360 0x8269c4f8 ?GetRTTIName@TCharEvent_Footstep@@SAPBDXZ
// FUNCTION: SHH360 0x8269c660 ?GetRTTIName@TCharEvent_ItemCollision@@SAPBDXZ
// FUNCTION: SHH360 0x8269c690 ??1TCharEvent_ItemCollision@@UAA@XZ
// FUNCTION: SHH360 0x8269c818 ?GetRTTIName@TCharEvent_SetAnimSpeed@@SAPBDXZ
// FUNCTION: SHH360 0x8269c848 ??1TCharEvent_SetAnimSpeed@@UAA@XZ
// FUNCTION: SHH360 0x8269c8c8 ?GetRTTIName@TCharEvent_AICounterOffer@@SAPBDXZ
// FUNCTION: SHH360 0x8269c8f8 ??1TCharEvent_AICounterOffer@@UAA@XZ
// FUNCTION: SHH360 0x8269c9b0 ?Length@?$TArray@PAUTCharEvent_TickEvent@@@@QBAHXZ
// FUNCTION: SHH360 0x8269ca30 ?Length@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QBAHXZ
// FUNCTION: SHH360 0x8269ca38 ?IsPtrType@?$type_utils@PAUTCharEvent_TickEvent@@@@SA_NXZ
// FUNCTION: SHH360 0x8269ca40 ?IsInGlobalHeap@?$type_utils@PAUTCharEvent_TickEvent@@@@SA_NPBUTCharEvent_TickEvent@@@Z
// FUNCTION: SHH360 0x8269ca48 ?Begin@?$TArray@PAUTCharEvent_TickEvent@@@@QAAPAPAUTCharEvent_TickEvent@@XZ
// FUNCTION: SHH360 0x8269ca50 ?End@?$TArray@PAUTCharEvent_TickEvent@@@@QAAPAPAUTCharEvent_TickEvent@@XZ
// FUNCTION: SHH360 0x8269cbe8 ?Begin@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAAPAUTXMLMoveCondition@TCharEvent_AINotifySound@@XZ
// FUNCTION: SHH360 0x8269cbf0 ?End@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAAPAUTXMLMoveCondition@TCharEvent_AINotifySound@@XZ
// FUNCTION: SHH360 0x8269cca0 ??$XML_Attr@F@TXMLPropertyBinaryStreamReader@@QAA_NAAUTXMLPropertyFormatter@@PBDAAF@Z
// FUNCTION: SHH360 0x8269ccd8 ??$XML_Attr@F@TXMLPropertyBinaryStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAF@Z
// FUNCTION: SHH360 0x8269cd10 ??0TXMLMoveCondition@TCharEvent_AINotifySound@@QAA@XZ
// FUNCTION: SHH360 0x8269cdb8 ??$DestroyOpt@PAPAUTCharEvent_TickEvent@@@detail@opt@@YAXPAPAUTCharEvent_TickEvent@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8269cdc0 ??$XML_SerializationDelegate@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@YAXAAUTXMLMoveCondition@TCharEvent_AINotifySound@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8269ce40 ??_GTXMLMoveCondition@TCharEvent_AINotifySound@@QAAPAXI@Z
// FUNCTION: SHH360 0x8269cea0 ??$UninitializedCopyOpt@PAPAUTCharEvent_TickEvent@@PAPAU1@@detail@opt@@YAXPAPAUTCharEvent_TickEvent@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8269cec8 ?Back@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAAAAUTXMLMoveCondition@TCharEvent_AINotifySound@@XZ
// FUNCTION: SHH360 0x8269cf38 ?IsPtrType@?$type_utils@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@SA_NXZ
// FUNCTION: SHH360 0x8269cf40 ?IsInGlobalHeap@?$type_utils@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@SA_NABUTXMLMoveCondition@TCharEvent_AINotifySound@@@Z
// FUNCTION: SHH360 0x8269cf48 ??$MoveOpt@PAUTCharEvent_TickEvent@@@detail@opt@@YAXPAPAUTCharEvent_TickEvent@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8269cf98 ??$placement_new@UTXMLMoveCondition@TCharEvent_AINotifySound@@U12@@@YAPAUTXMLMoveCondition@TCharEvent_AINotifySound@@PAXABU01@@Z
// FUNCTION: SHH360 0x8269cfb0 ?GetRTTI@TCharEvent_TickEvent@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269d130 ?GetRTTI@TCharEvent_PlaySound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269d2c8 ?GetRTTI@TCharEvent_StopSound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269d460 ?GetRTTI@TCharEvent_Footstep@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269d598 ?GetRTTI@TCharEvent_StopFootstep@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269d730 ?GetRTTI@TCharEvent_TriggerFX@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269d8d0 ?GetRTTI@TCharEvent_ExecuteScript@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269da68 ?GetRTTI@TCharEvent_ItemCollision@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269dba0 ?GetRTTI@TCharEvent_ChangeHealth@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269dd20 ?GetRTTI@TCharEvent_SetAnimSpeed@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269de58 ?GetRTTI@TCharEvent_AICounterOffer@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269e650 ?GetRTTIName@TCharEvent_ChangeVelocity@@SAPBDXZ
// FUNCTION: SHH360 0x8269e680 ??1TCharEvent_ChangeVelocity@@UAA@XZ
// FUNCTION: SHH360 0x8269e690 ?GetRTTI@TCharEvent_ChangeVelocity@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8269eb10 ??A?$TArray@PAUTCharEvent_TickEvent@@@@QAAAAPAUTCharEvent_TickEvent@@H@Z
// FUNCTION: SHH360 0x8269eb28 ??A?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAAAAUTXMLMoveCondition@TCharEvent_AINotifySound@@H@Z
// FUNCTION: SHH360 0x8269eb30 ??$Destroy@PAPAUTCharEvent_TickEvent@@@opt@@YAXPAPAUTCharEvent_TickEvent@@0@Z
// FUNCTION: SHH360 0x8269ee38 ??$UninitializedCopy@PAPAUTCharEvent_TickEvent@@PAPAU1@@opt@@YAXPAPAUTCharEvent_TickEvent@@00@Z
// FUNCTION: SHH360 0x8269ee60 ??$DestroyOpt@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@@detail@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8269eeb8 ??$Move@PAPAUTCharEvent_TickEvent@@PAPAU1@@opt@@YAXPAPAUTCharEvent_TickEvent@@00@Z
// FUNCTION: SHH360 0x8269eed8 ??$UninitializedCopyOpt@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@PAU12@@detail@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8269efe0 ?XML_DeserializationDelegate@@YAXAAFABUTString@@@Z
// FUNCTION: SHH360 0x8269fb38 ??$DeserializeAttribute@F@TXMLPropNodeLink@@QBA_NPBDAAF@Z
// FUNCTION: SHH360 0x8269fcc8 ??$Move@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@PAU12@@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@00@Z
// FUNCTION: SHH360 0x8269ffe8 ?RemoveItem@?$TArray@PAUTCharEvent_TickEvent@@@@QAA_NABQAUTCharEvent_TickEvent@@@Z
// FUNCTION: SHH360 0x826a09c0 ?GetRTTIName@TCharEvent_AINotifySound@@SAPBDXZ
// FUNCTION: SHH360 0x826a09f0 ?GetRTTI@TCharEvent_AINotifySound@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x826a13a0 ?Reserve@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAAXH@Z
// FUNCTION: SHH360 0x826a16f8 ??$XML_Attr@F@TXMLPropertyTextStreamWriter@@QAA_NAAUTXMLPropertyFormatter@@PBDAAF@Z
// FUNCTION: SHH360 0x826a1898 ?AddAndGet@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAAAAUTXMLMoveCondition@TCharEvent_AINotifySound@@ABU23@@Z
// FUNCTION: SHH360 0x8269bc30 static ValidateName
