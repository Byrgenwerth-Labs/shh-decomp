#include "IGroupEntity.h"
#include "InstanceManager.h"
INSTANCE_IMPLEMENT(IGroupEntity, IEntity) // FUNCTION: SHH 0x107b9d00 // FUNCTION: SHH 0x107b9d10 // FUNCTION: SHH 0x107b9d20 // FUNCTION: SHH 0x107b9d30 // FUNCTION: SHH 0x107b9d40 // FUNCTION: SHH360 0x826fa838 // FUNCTION: SHH360 0x826fa848 // FUNCTION: SHH360 0x826fa858 // FUNCTION: SHH360 0x826fa860 // FUNCTION: SHH360 0x826fa870

IGroupEntity::IGroupEntity() : m_bPositionDirty(false) // FUNCTION: SHH 0x107b9d80 // FUNCTION: SHH360 0x826fa8a0
{
}

IGroupEntity::~IGroupEntity() // FUNCTION: SHH 0x107b9db0 // FUNCTION: SHH360 0x826fa900
{
}

void IGroupEntity::UpdateLastPosition() // FUNCTION: SHH 0x107b9dd0 // FUNCTION: SHH360 0x826fa910
{
	m_tmLastPosition = Mtx_GetWorld();
	m_bPositionDirty = false;
}

void IGroupEntity::Tick_PreProcess() // FUNCTION: SHH 0x107b9e10 // FUNCTION: SHH360 0x826fad18
{
	if (Mtx_GetWorld() != m_tmLastPosition)
	{



		m_bPositionDirty = true;

		m_vMovement = Mtx_GetWorld().rl - m_tmLastPosition.rl;

		m_vMovementNorm = m_vMovement;
		m_vMovementNorm.Normalize();
	} else m_bPositionDirty = false;
}
void IGroupEntity::Tick_PostProcess() // FUNCTION: SHH 0x107b9ee0 // FUNCTION: SHH360 0x826fa968
{
	if (m_bPositionDirty)
	{
		m_tmLastPosition = Mtx_GetWorld();
		m_bPositionDirty = false;
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x107ba040 ??_GIGroupEntity@@UAEPAXI@Z // FUNCTION: SHH360 0x826facb8
// FUNCTION: SHH 0x107ba3d0 ??_E?$TScriptDefTemplate@UIGroupEntity@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826fabf8

// FUNCTION: SHH360 0x826fa830 ??1?$TScriptDefTemplate@UIGroupEntity@@@@UAA@XZ
// FUNCTION: SHH360 0x826fa9d0 ??0?$TScriptDefTemplate@UIGroupEntity@@@@QAA@PBD0IH@Z

// FUNCTION: SHH360 0x831932e0 static ??__E__s_IGroupEntityScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df4f0 static ??__F__s_IGroupEntityScriptDef@@YAXXZ
