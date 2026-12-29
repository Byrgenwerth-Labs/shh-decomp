#include "ICharacter.h"
#include "ICharacterPhysics.h"
#include "GameCharState.h"
#include "CharScriptImplement.h"
#include "GO.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../GHavokPhysics/HavokCharacterPhysics.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eShellManager/input/input.h"
#include "GCoreReal.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }

extern bool L_KeyboardDebugMode();
extern bool L_GamepadDebugMode();

enum
{
#ifdef _XBOX
	DEBUG_PAD_UP = 13,
#else
	DEBUG_PAD_UP = 12,
#endif
	DEBUG_PAD_DOWN,
	DEBUG_PAD_LEFT,
	DEBUG_PAD_RIGHT,
	DEBUG_PAD_FLOAT_UP,
	DEBUG_PAD_FLOAT_DOWN
};

static bool L_Debug_Up() // FUNCTION: SHH 0x10584b40 static L_Debug_Up // FUNCTION: SHH360 0x825791e8 static L_Debug_Up
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x48) || IEngine()->Input()->DebugKeyState(0xc8))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, DEBUG_PAD_UP)->m_lOn);
}

static bool L_Debug_Down() // FUNCTION: SHH 0x10584c90 static L_Debug_Down // FUNCTION: SHH360 0x825792d0 static L_Debug_Down
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x50) || IEngine()->Input()->DebugKeyState(0xd0))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, DEBUG_PAD_DOWN)->m_lOn);
}

static bool L_Debug_Left() // FUNCTION: SHH 0x10584de0 static L_Debug_Left // FUNCTION: SHH360 0x825793b8 static L_Debug_Left
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x4b) || IEngine()->Input()->DebugKeyState(0xcb))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, DEBUG_PAD_LEFT)->m_lOn);
}

static bool L_Debug_Right() // FUNCTION: SHH 0x10584f30 static L_Debug_Right // FUNCTION: SHH360 0x825794a0 static L_Debug_Right
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x4d) || IEngine()->Input()->DebugKeyState(0xcd))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, DEBUG_PAD_RIGHT)->m_lOn);
}

static bool L_Debug_FloatUp() // FUNCTION: SHH 0x10585080 static L_Debug_FloatUp // FUNCTION: SHH360 0x82579588 static L_Debug_FloatUp
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x49) || IEngine()->Input()->DebugKeyState(0xc9))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, DEBUG_PAD_FLOAT_UP)->m_lOn);
}

static bool L_Debug_FloatDown() // FUNCTION: SHH 0x105851d0 static L_Debug_FloatDown // FUNCTION: SHH360 0x82579670 static L_Debug_FloatDown
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x51) || IEngine()->Input()->DebugKeyState(0xd1))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, DEBUG_PAD_FLOAT_DOWN)->m_lOn);
}

bool ICharacter::IsInputDebugMode() const // FUNCTION: SHH 0x105845b0 // FUNCTION: SHH360 0x825791e0
{
	return m_debugInputMode;
}

void ICharacter::ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) // FUNCTION: SHH 0x105845d0 // FUNCTION: SHH360 0x82579758
{
	if (m_nTickZeroTranslation)
	{
		--m_nTickZeroTranslation;
		translation.Set(0.0f, 0.0f, 0.0f);
	}

	static bool bWasInDebugMode = false;

	if (m_debugInputMode)
	{
		if (!bWasInDebugMode && this == TGO::GetPlayer())
			m_worldCollisionRep->Disable();
		bWasInDebugMode = true;

		SetVelocity(TVector(0.0f, 0.0f, 0.0f));

		TVector movement(0.0f, 0.0f, 0.0f);
		if (L_Debug_Up())
			movement.z += t * GCORE_REAL(200.0);
		if (L_Debug_Down())
			movement.z -= t * GCORE_REAL(200.0);
		if (L_Debug_FloatUp())
			movement.y += t * GCORE_REAL(200.0);
		if (L_Debug_FloatDown())
			movement.y -= t * GCORE_REAL(200.0);
		if (L_Debug_Left())
			movement.x -= t * GCORE_REAL(200.0);
		if (L_Debug_Right())
			movement.x += t * GCORE_REAL(200.0);

		TVector camZ = TGO::GetCamera()->Mtx_GetWorld().rz;
		camZ.y = 0.0f;
		camZ.Normalize();

		TVector camY(0.0f, 1.0f, 0.0f);
		TVector camX = camY % camZ;

		TVector dL = camZ * movement.z + camY * movement.y + camX * movement.x;

		pScriptData->physical.queuedDeltas += dL;

		TMatrix4 World(Mtx_GetWorld());
		World.rl += dL;
		Mtx_SetWorld(World, true);
	}
	else
	{
		if (bWasInDebugMode && this == TGO::GetPlayer())
		{
			m_worldCollisionRep->Teleport(Mtx_GetWorld().rl);
			m_worldCollisionRep->Enable();
		}
		bWasInDebugMode = false;
	}

	if (!m_pMesh->IsAHOActive())
	{
		if (!(pScriptData->flags & 8))
		{
			translation.x = 0.0f;
			translation.z = 0.0f;
			if (!(pScriptData->flags & 4))
				translation.y = 0.0f;
		}
		if (!(pScriptData->flags & 0x10))
			rotationAngle = 0.0f;
	}

	pState->GetCurrentStateId();

	if (m_pPhysicsControl && !m_debugInputMode)
		m_pPhysicsControl->ApplyAnimationDelta(translation, rotationAngle, t);
}
