#include "ITeleport.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"
#include "IPoint.h"
#include "TInstRenderData.h"















INSTANCE_IMPLEMENT(ITeleportTarget, IEntity) // FUNCTION: SHH 0x10380ba0 // FUNCTION: SHH 0x10380bb0 // FUNCTION: SHH 0x10380bc0 // FUNCTION: SHH 0x10380bd0 // FUNCTION: SHH 0x10380be0 // FUNCTION: SHH360 0x82423c98 // FUNCTION: SHH360 0x82423ca8 // FUNCTION: SHH360 0x82423cb8 // FUNCTION: SHH360 0x82423cc0 // FUNCTION: SHH360 0x82423cd0


ITeleportTarget::ITeleportTarget() // FUNCTION: SHH 0x10380c20 // FUNCTION: SHH360 0x82423ec0
{
	m_affectRotation = true;
	m_teleportCamera = true;
	m_triggeredCount = 0;
	m_pCharacter = 0;
	m_bSnapToGround = true;
	m_bResetSequence = true;
}
ITeleportTarget::~ITeleportTarget() // FUNCTION: SHH 0x10380d00 // FUNCTION: SHH360 0x82424040
{
}
bool ITeleportTarget::Init() // FUNCTION: SHH 0x10380d20 // FUNCTION: SHH360 0x824244f8
{
	TMatrix4 m(Mtx_GetWorld());
	m.ry.Set(0.0f, 1.0f, 0.0f);
	m.rz.y = 0.0f;
	if (m.rz.Normalize() == 0.0f)
		m.rz.Set(0.0f, 0.0f, 1.0f);

	m.rx = Cross(m.ry, m.rz);

	Mtx_SetWorld(m, true);
	if (m_pCharacter && !rtti_cast<ICharacter>(m_pCharacter) && !rtti_cast<IPointSpawnPlayer>(m_pCharacter))
	{
		Warning(WARNING_LevelDesign, TString("ITeleportTarget (%d) not linked to character or spawn point.", GetID()));
		return false;
	}
	return Parent::Init();
}

void ITeleportTarget::Trigger() // FUNCTION: SHH 0x10380f80 // FUNCTION: SHH360 0x824247b8
{
	m_triggeredCount++;

	ICharacter* pCharacter = GetCharacter();
	if (!pCharacter)
		pCharacter = (ICharacter*)TGO::GetPlayer();

	if (pCharacter->PlayingCinematic())
		pCharacter->m_fTeleportedDuringCinematic = true;
	TeleportCharacter(pCharacter, m_bResetSequence);
}

void ITeleportTarget::TeleportCharacter(ICharacter* pCharacter, bool bResetSequence) // FUNCTION: SHH 0x10381000 // FUNCTION: SHH360 0x82424050
{
	TMatrix4 m(Mtx_GetWorld());
	bool bOnGround = false;
	if (m_bSnapToGround)
	{
		TCollision col;
		TVector vStart = m.rl + TVector(0.0f, 50.0f, 0.0f);
		TVector vEnd = m.rl + TVector(0.0f, -50.0f, 0.0f);
		if (TGO::TestCollision_LineTrace(col, vStart, vEnd, 0.0f, 0x6001c, NULL, NULL))
		{
			bOnGround = true;
			m.rl = col.contactPoint;
		}
	}
	if (!pCharacter->Disabled())
	{
		pCharacter->SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		pCharacter->Teleport(m, m_affectRotation, m_teleportCamera, bResetSequence, bOnGround, true, true);
	}
}





void ITeleportTarget::Prop_Serialize() // FUNCTION: SHH 0x103811d0 // FUNCTION: SHH360 0x82424830
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Affect rotation?", m_affectRotation, 0);
	GetClassScriptDef()->Prop_AddBool("Teleport camera?", m_teleportCamera, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("The character to teleport here.  If this is empty then the player will be teleported.");
	GetClassScriptDef()->Prop_AddBool("Snap To Ground?", m_bSnapToGround, 0)->SetHelpText("Should the teleport location be snapped to the ground.");
	GetClassScriptDef()->Prop_AddBool("Reset Sequence?", m_bResetSequence, 0)->SetHelpText("Should the character's sequence be reset to their default idle as soon as they teleport.");
}
void ITeleportTarget::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x103812c0 // FUNCTION: SHH360 0x82423d00
{
#ifndef _XBOX
	dList.Add(new TInstRenderDataSprite("Teleporter", 32.0f));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	dList.Add(new TInstRenderDataLink(this, m_pCharacter, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	Parent::SlayEd_QueryDrawInfo(dList);
#endif
}

ICharacter* ITeleportTarget::GetCharacter() const // FUNCTION: SHH 0x103816a0 // STUB: SHH360 0x82424700
{
	IPointSpawnPlayer* pSpawnPlayer = rtti_cast<IPointSpawnPlayer>(m_pCharacter);
	if (pSpawnPlayer) return pSpawnPlayer->m_pPlayer;
	ICharacter* pCharacter = (ICharacter*)(m_pCharacter ? m_pCharacter.GetPtr() : TGO::GetPlayer());
	ASSERTMSG(pCharacter, "ITeleportTarget can't get character.");
	return pCharacter;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10381be0 ??_GITeleportTarget@@UAEPAXI@Z // FUNCTION: SHH360 0x82424330
// FUNCTION: SHH 0x10381f70 ??_G?$TScriptDefTemplate@UITeleportTarget@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82423e38

// FUNCTION: SHH360 0x82423c88 ?PlayingCinematic@IObject@@QBA_NXZ
// FUNCTION: SHH360 0x82423c90 ??1?$TScriptDefTemplate@UITeleportTarget@@@@UAA@XZ
// FUNCTION: SHH360 0x82423d08 ??0?$TScriptDefTemplate@UITeleportTarget@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82423d50 ?GetRTTIName@ITeleportTarget@@SAPBDXZ
// FUNCTION: SHH360 0x82423e88 ?GetRTTI@ITeleportTarget@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82424390 ??$rtti_cast@UICharacter@@UIObject@@@@YAPAUICharacter@@AAU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH360 0x82424408 ??$rtti_cast@UIPointSpawnPlayer@@UIObject@@@@YAPAUIPointSpawnPlayer@@AAU?$IInstancePtr@UIObject@@@@@Z

// FUNCTION: SHH360 0x8318f9c8 static ??__E__s_ITeleportTargetScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de770 static ??__F__s_ITeleportTargetScriptDef@@YAXXZ
