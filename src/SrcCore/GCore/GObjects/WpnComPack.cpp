#include "WpnComPack.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdSimple.h"
























TWeaponComponentPack::TWeaponComponentPack() : m_MaxNumberPacked(1), m_MaxPackedIncludesHeld(true), m_WeaponSlot(-1), m_WeaponsPerSlot(-1) // FUNCTION: SHH 0x10466920 // FUNCTION: SHH360 0x824bce58
{
}

TWeaponComponentPack::~TWeaponComponentPack() // FUNCTION: SHH 0x10466970 // FUNCTION: SHH360 0x824bceb0
{
}




bool TWeaponComponentPack::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466990 // FUNCTION: SHH360 0x824bcec0
{
	if (actionToFulfill == WEAPON_ACTION_PACK)
	{
		if (GetOwner()->m_currentState != WEAPONSTATE_READY)
		{
			Log(TString("Weapon wasn't ready"));
			return false;
		}

		SetInUse(true);
		GetOwner()->ChangeState(WEAPONSTATE_BUSY);
		GetOwner()->ChangeState(WEAPONSTATE_READY);
		return true;
	}

	return true;













}

// }


bool TWeaponComponentPack::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10466ab0 // FUNCTION: SHH360 0x824bcf88
{
	return true;
}


void TWeaponComponentPack::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10466ac0 // FUNCTION: SHH360 0x824bcf90
{

}


bool TWeaponComponentPack::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466ad0 // FUNCTION: SHH360 0x824bcf98
{
	if (actionToFulfill == WEAPON_ACTION_PACK)
		return true;
	return false;

}


bool TWeaponComponentPack::Init(IWeapon* owner) // FUNCTION: SHH 0x10466af0 // FUNCTION: SHH360 0x824bcfa8
{
	TWeaponComponentBase::Init(owner);
	return true;


}

void TWeaponComponentPack::InitInLevel() // FUNCTION: SHH 0x10466b10 // FUNCTION: SHH360 0x824bcfd0
{
}


bool TWeaponComponentPack::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10466b20 // FUNCTION: SHH360 0x824bcfd8
{
	return false;
}


bool TWeaponComponentPack::ReInitialize() // FUNCTION: SHH 0x10466b30 // FUNCTION: SHH360 0x824bcfe0
{
	return true;
}

bool TWeaponComponentPack::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10466b40 // FUNCTION: SHH360 0x824bcfe8
{
	return true;

}

void TWeaponComponentPack::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10466b50 // FUNCTION: SHH360 0x824bcff0
{

}





void TWeaponComponentPack::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10466b60 // FUNCTION: SHH360 0x824bcff8
{
}


void TWeaponComponentPack::WeaponStateExiting() // FUNCTION: SHH 0x10466b70 // FUNCTION: SHH360 0x824bd000
{
}


void TWeaponComponentPack::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10466b80 // FUNCTION: SHH360 0x824bd008
{
	f.XML_Attr("MaxCanPack", m_MaxNumberPacked);
	f.XML_Attr("IncludesHeld", m_MaxPackedIncludesHeld);
	f.XML_Attr("WeaponSlot", m_WeaponSlot);
}
// FUNCTION: SHH360 0x824bcd88 static ValidateName
