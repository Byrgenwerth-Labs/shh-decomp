#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "TWeaponManager.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "CharacterInventory.h"
#include "IWeapon.h"
#include "IPickup.h"
#undef GetObject
#include "GO.h"
#include "ICharacterCapsules.h"
#include "WpnComMelee.h"
#include "TargetFinder.h"
#include "ITriggerActivate.h"
#include "CharScriptImplement.h"
#include "InstanceManager.h"
#include "WpnComAmmo.h"
#include "TargetHoming.h"
#include "GameCharState.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "TargetProspect.h"
#include "../../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
#ifdef _XBOX
#include "StdDynArray.hpp"
#endif













bool scripting::TScriptCharacter::FullAmmoCheatOn() // FUNCTION: SHH 0x105c14f0 // FUNCTION: SHH360 0x825a5030
{
	return IStandard->base.pIF && IStandard->base.pIF->pStaticParams->fullAmmo;
}



void scripting::TScriptCharacter::Weapon_ReloadAmmo(bool bUnlimited) // FUNCTION: SHH 0x105c1530 // FUNCTION: SHH360 0x825a5068
{


	if (m_owner->Inventory()->HeldItem())
		m_owner->Inventory()->HeldItem()->Weapon_ReloadAmmo(bUnlimited);
}

bool scripting::TScriptCharacter::Weapon_IsAbleToReload() // FUNCTION: SHH 0x105c15b0 // FUNCTION: SHH360 0x825a50e8
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_IsAbleToReload();
	return false;
}

bool scripting::TScriptCharacter::Weapon_HasMeleeComponent() // FUNCTION: SHH 0x105c1630 // FUNCTION: SHH360 0x825a5f70
{


	if (m_owner->Inventory()->HeldItem())
	{
		IWeapon* pWep = rtti_cast<IWeapon>(m_owner->Inventory()->HeldItem());

		if (pWep) return pWep->HasActionAvailable(WEAPON_ACTION_MELEE, 0) > 0;
	}

	return false;
}

bool scripting::TScriptCharacter::Weapon_HasAmmo() // FUNCTION: SHH 0x105c16c0 // FUNCTION: SHH360 0x825a5170
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_HasAmmo();
	return false;
}

bool scripting::TScriptCharacter::Weapon_FireReady() // FUNCTION: SHH 0x105c1740 // FUNCTION: SHH360 0x825a51f8
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_FireReady(0, 0);
	return false;
}

bool scripting::TScriptCharacter::Weapon_IsNewWeapon() // FUNCTION: SHH 0x105c17c0 // FUNCTION: SHH360 0x825a6020
{


	if (m_owner->Inventory()->HeldItem())
		return rtti_cast<IWeapon>(m_owner->Inventory()->HeldItem()) != 0;
	return false;
}

int scripting::TScriptCharacter::Inventory_GetPickupID(int target) // FUNCTION: SHH 0x105c1830 // FUNCTION: SHH360 0x825a60a8
{
	IPickup* pPickup = 0;
	if (target)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);
		pPickup = pTarget->Inventory()->HeldItem();
	}
	else
	{
		pPickup = m_owner->Inventory()->HeldItem();
	}

	if (pPickup)
		return pPickup->GetPickupID();
	else
		return -1;
}

bool scripting::TScriptCharacter::Inventory_IsHeldWeaponUpgraded(int target) // FUNCTION: SHH 0x105c18f0 // FUNCTION: SHH360 0x825a6158
{
	IPickup* pPickup = 0;

	if (target)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);
		pPickup = pTarget->Inventory()->HeldItem();
	}
	else
	{
		pPickup = m_owner->Inventory()->HeldItem();
	}

	if (pPickup)
	{
		return pPickup->m_bIsUpgraded;
	}

	return false;
}

int scripting::TScriptCharacter::Inventory_GetObjectIDOfPickup(int target) // FUNCTION: SHH 0x105c19b0 // FUNCTION: SHH360 0x825a6208
{
	IPickup* pPickup = 0;
	if (target)
	{
		IObject* pObject = TGO::GetObject(target, false);
		ICharacter* pTarget = rtti_cast<ICharacter>(pObject);
		if (!pTarget)
		{
			ICharacterCapsules* pCaps = rtti_cast<ICharacterCapsules>(pObject);
			if (pCaps)
			{
				pTarget = pCaps->m_pOwner;
			}
		}
		ASSERT(pTarget);
		pPickup = pTarget->Inventory()->HeldItem();
	}
	else
	{
		pPickup = m_owner->Inventory()->HeldItem();
	}

	if (pPickup)
		return pPickup->GetID();
	else
		return 0;
}

void scripting::TScriptCharacter::Inventory_FadeUp(float time) // FUNCTION: SHH 0x105c1ab0 // FUNCTION: SHH360 0x825a5288
{
	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();





	if (pHeldItem)
		pHeldItem->FadeUp(time, 0);
}

void scripting::TScriptCharacter::Inventory_FadeDown(float time) // FUNCTION: SHH 0x105c1b00 // FUNCTION: SHH360 0x825a52e8
{
	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();





	if (pHeldItem)
		pHeldItem->FadeDown(time);
}

bool scripting::TScriptCharacter::Inventory_GrabPickup(int intendedPickupID, bool PlayDialog, bool UseSecondary) // FUNCTION: SHH 0x105c1b50 // FUNCTION: SHH360 0x825a74b8
{
	if (m_scriptData->lCommandLockCount)
		return false;

	m_scriptData->m_pTargetFinder->FindProspects(1, GTARGETTYPE_PICKUP | GTARGETTYPE_TRIGGERACTIVATE);

	TSortProspectsDefault sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortProspects(1, sorter);

	if (!m_scriptData->m_pTargetFinder->NumProspects(1))
		return false;

	do
	{
		IPickup* pPickup = Interact_GetPickup();
		if (pPickup && pPickup->GetID() == intendedPickupID)
		{
			if (m_owner->Inventory()->Grab(pPickup, true, UseSecondary))
			{
				m_scriptData->m_pTargetHomer->UnlockTarget();
				m_owner->DLG.m_lastPickup = pPickup->GetID();
				if (PlayDialog)
					m_owner->PlayDialogLine("GOT", 0, false, false, 0);
				return true;
			}
		}
	} while (Interact_FindNextNearby());

	return false;
}













void scripting::TScriptCharacter::Inventory_CapsuleScale(float scaleRadius, float scaleLength) // FUNCTION: SHH 0x105c1d30 // FUNCTION: SHH360 0x825a62d8
{


	if (IPickup* pPickup = m_owner->Inventory()->HeldItem())
	{
		if (IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup))
		{
			for (unsigned int iCmp = 0, nCmp = pWeapon->m_components.Length(); iCmp < nCmp; ++iCmp)
			{



				TWeaponComponentBase* pComp = pWeapon->m_components[iCmp];
				if (pComp && pComp->Question(WEAPON_QUESTION_MELEE, 0))
				{
					TWeaponComponentMelee* pMeleeComp = static_cast<TWeaponComponentMelee*>(pComp);
					pMeleeComp->ScaleAttackRadius(scaleRadius, scaleLength);
					break;
				}
			}
		}
	}
}

void scripting::TScriptCharacter::Inventory_EnableOffensive(bool enabled, bool bAllowSelfDamage) // FUNCTION: SHH 0x105c1e10 // FUNCTION: SHH360 0x825a63b0
{


	if (IPickup* pPickup = m_owner->Inventory()->HeldItem())
	{
		if (enabled)
			pPickup->SetAttackerSequence(m_owner);

		if (IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup))
		{
			if (enabled)

				pWeapon->BeginAction(WEAPON_ACTION_MELEE, 0);

			else

				pWeapon->EndAction(WEAPON_ACTION_MELEE);
		}


		ASSERT(!pPickup->Disabled());
	}

}

bool scripting::TScriptCharacter::Inventory_UseItem() // FUNCTION: SHH 0x105c1ef0 // FUNCTION: SHH360 0x825a5348
{


	if (IPickup* pPickup = m_owner->Inventory()->HeldItem())
		return pPickup->Inventory_Use();

	return false;
}

bool scripting::TScriptCharacter::Inventory_UsePackedItem(int iPickupID) // FUNCTION: SHH 0x105c1f40 // FUNCTION: SHH360 0x825a53a8
{


	if (IPickup* pPickup = m_owner->Inventory()->Find(iPickupID, 0))
		return pPickup->Inventory_Use();

	return false;
}

bool scripting::TScriptCharacter::Inventory_Visible() // FUNCTION: SHH 0x105c1f90 // FUNCTION: SHH360 0x825a5420
{
	if (!m_owner->Inventory()->HeldItem())
		return false;

	if (m_owner->Inventory()->HeldItem()->Faded())
		return false;

	if (!m_owner->Inventory()->HeldItem()->IsVisible())
		return false;

	return true;
}

bool scripting::TScriptCharacter::Inventory_EquipID(const int PickupId, bool bInstantEquip, const char* meshName, bool secondary) // FUNCTION: SHH 0x105c2060 // FUNCTION: SHH360 0x825a54f0
{

	if (PickupId < 0)

		return false;


	IPickup* pPickup = m_owner->Inventory()->Find(PickupId, meshName);

	if (!pPickup)
		return false;

	if (bInstantEquip)
		m_owner->Inventory()->Equip(pPickup, false, secondary);
	else
		m_owner->Inventory()->TakeOut(pPickup, false, false);

	return true;
}

bool scripting::TScriptCharacter::Inventory_Contains(const char* name) // FUNCTION: SHH 0x105c2120 // FUNCTION: SHH360 0x825a55b0
{
#ifdef _XBOX
	return NULL != m_owner->Inventory()->FindByName(TString(name));
#else
	return m_owner->Inventory()->FindByName(TString(name)) != 0;
#endif
}

bool scripting::TScriptCharacter::Inventory_ContainsID(const int PickupId) // FUNCTION: SHH 0x105c21b0 // FUNCTION: SHH360 0x825a5628
{
#ifdef _XBOX
	return NULL != m_owner->Inventory()->Find(PickupId, 0);
#else
	return m_owner->Inventory()->Find(PickupId, 0) != 0;
#endif
}


void scripting::TScriptCharacter::Inventory_Pack(int pickupID, bool dropIfCannotPack) // FUNCTION: SHH 0x105c21f0 // FUNCTION: SHH360 0x825a5680
{


	if (pickupID != -1)
	{
		if (m_owner->Inventory()->HeldItem() && m_owner->Inventory()->HeldItem()->GetPickupID() == pickupID)
		{
			if (dropIfCannotPack || m_owner->Inventory()->HeldItem()->CanPack(m_owner))
				m_owner->Inventory()->Pack(m_owner->Inventory()->HeldItem());
		}
	}
	else
	{
		m_owner->Inventory()->PackAll(dropIfCannotPack);
	}
}


void scripting::TScriptCharacter::Inventory_PackObject(int objectID) // FUNCTION: SHH 0x105c2330 // FUNCTION: SHH360 0x825a6478
{
	IPickup* pPickup = rtti_cast<IPickup>(TGO::GetObject(objectID, false));
	if (pPickup)
	{
		if (!m_owner->Inventory()->Contains(pPickup))
		{
			m_owner->Inventory()->Pack(pPickup);
		}
	}
}

void scripting::TScriptCharacter::Inventory_Drop(bool dropAll, int pickupID, bool overrideCanDrop) // FUNCTION: SHH 0x105c23c0 // FUNCTION: SHH360 0x825a57a0
{


	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();

	if (pHeldItem)
	{

		if (pickupID == -1 || pHeldItem->GetPickupID() == pickupID)
		{

			if (overrideCanDrop)
				m_owner->Inventory()->Drop(pHeldItem);
		}
	}

	if (dropAll)
	{

		m_owner->Inventory()->DropAll();
	}


	if (pickupID != -1)
	{
		IPickup* pSpecificPickup = m_owner->Inventory()->Find(pickupID, 0);

		if (pSpecificPickup)
			m_owner->Inventory()->Drop(pSpecificPickup);
	}
}

void scripting::TScriptCharacter::Inventory_PlayAnimation(const char* anim, int pickupID, float fTweenTime, int skipTicks, bool loop, float speed) // FUNCTION: SHH 0x105c24d0 // FUNCTION: SHH360 0x825a58b8
{
	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();
	if (!pHeldItem)
	{
		TGO::UIMessage(TString("No currently held item."), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return;
	}

	if (pickupID == -1)
	{
		if (pHeldItem)
			pHeldItem->PlayAnimation((char*)anim, loop, speed, (short)skipTicks, fTweenTime);
	}
	else
	{
		IPickup* pPickup = m_owner->Inventory()->Find(pickupID, 0);
		if (pPickup)
			pPickup->PlayAnimation((char*)anim, loop, speed, (short)skipTicks, fTweenTime);
	}
}






bool scripting::TScriptCharacter::Interact_FindNextNearby() // FUNCTION: SHH 0x105c2640 // FUNCTION: SHH360 0x825a5f30
{


	if (m_owner->id == -1)
		return false;


	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;




	int iSearch = pTarg->m_Search;
	iSearch++;
	if (iSearch < pTarg->NumProspects(1))
	{
		pTarg->m_Search = iSearch;
		return true;
	}
	else
		return false;
}

IObject* scripting::TScriptCharacter::Interact_GetObject() // FUNCTION: SHH 0x105c26b0 // FUNCTION: SHH360 0x825a6548
{



	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;



	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);
	if (pProsp->type)



		return TGO::GetObject(pProsp->id, false);

	return 0;
}

IPickup* scripting::TScriptCharacter::Interact_GetPickup() // FUNCTION: SHH 0x105c2740 // FUNCTION: SHH360 0x825a65b8
{



	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;



	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);

	if (pProsp->type & GTARGETTYPE_PICKUP)



		return static_cast<IPickup*>(TGO::GetObject(pProsp->id, false));


	return 0;
}

ITriggerActivate* scripting::TScriptCharacter::Interact_GetTriggerActivate() // FUNCTION: SHH 0x105c27d0 // FUNCTION: SHH360 0x825a6630
{



	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;



	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);

	if (pProsp->type & GTARGETTYPE_TRIGGERACTIVATE)
		return static_cast<ITriggerActivate*>(TGO::GetObject(pProsp->id, false));

	return 0;
}

scripting::TSequence* scripting::TScriptCharacter::Interact_GetSequence() // FUNCTION: SHH 0x105c2860 // FUNCTION: SHH360 0x825a66a8
{
	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;
	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);

	TSequence* pSeq = NULL;
	if (pProsp->type & GTARGETTYPE_PICKUP)
	{
		TCharacterInventory* pInventory = m_owner->Inventory();
		IPickup* pPickup = static_cast<IPickup*>(TGO::GetObject(pProsp->id, false));
		TString scriptName(pPickup->GetScriptName());

		int len = m_scriptData->nav.m_dPickupRules.Length();
		TGCharInteraction* pData = m_scriptData->nav.m_dPickupRules.Data();
		for (int i = 0; i < len; ++i)
		{
			bool bMatch = false;
			if (!bMatch && StrICmp("BothHands", pData[i].itemClassName.GetBufPtr()) == 0 && pPickup->GetHand() == 2)
				bMatch = true;
			if (!bMatch && StrICmp("LeftHand", pData[i].itemClassName.GetBufPtr()) == 0 && pPickup->GetHand() == 0)
				bMatch = true;
			if (!bMatch && StrICmp("RightHand", pData[i].itemClassName.GetBufPtr()) == 0 && pPickup->GetHand() == 1)
				bMatch = true;
			if (!bMatch && StrICmp(scriptName.GetBufPtr() + 1, pData[i].itemClassName.GetBufPtr()) == 0)
				bMatch = true;
		}
	}
	else if (pProsp->type & GTARGETTYPE_TRIGGERACTIVATE)
	{
		return static_cast<ITriggerActivate*>(TGO::GetObject(pProsp->id, false))->GetSequence(m_owner);

	}
	else
		pSeq = NULL;

	return pSeq;
}









































bool scripting::TScriptCharacter::ProcessUse(bool usePressed, int& pickupID, int& pickupEntityID, float& verticalDist, bool bJustCheckIfAvailable, float rAllowedHorizontalDist, bool bMustBeInFront) // FUNCTION: SHH 0x105c2af0 // FUNCTION: SHH360 0x825a76a0
{
	if (!usePressed || m_owner->Health_Get() <= 0.0f)
		return false;

	if (m_owner->id == -1)
		return false;

	m_scriptData->m_pTargetFinder->FindProspects(1, GTARGETTYPE_PICKUP | GTARGETTYPE_TRIGGERACTIVATE);

	TSortProspectsDefault sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortProspects(1, sorter);

	if (!m_scriptData->m_pTargetFinder->NumProspects(1))
		return false;

	do
	{
		ITriggerActivate* pTrig = Interact_GetTriggerActivate();
		if (pTrig)
		{
			if (!bJustCheckIfAvailable)
			{
				TCharacterInventory* pInv = m_owner->Inventory();
				pInv->InitiateInteract(pTrig->GetSequence(m_owner), pTrig, NULL, pTrig);
			}
			return true;
		}

		IPickup* pPickup = Interact_GetPickup();
		if (pPickup)
		{
			TVector diff = pPickup->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
			if (diff.LengthHorizSquared() > rAllowedHorizontalDist * rAllowedHorizontalDist)
				continue;

			verticalDist = pPickup->Mtx_GetWorld().rl.y - m_owner->Mtx_GetWorld().rl.y;
			if (verticalDist > 36.0f)
				bMustBeInFront = true;

			if (bMustBeInFront)
			{
				float halfDist = rAllowedHorizontalDist * 0.5f;
				if (diff.LengthHorizSquared() > halfDist * halfDist)
				{
					TVector dir = pPickup->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
					dir.y = 0.0f;
					dir.Normalize();
					if ((dir ^ m_owner->Mtx_GetWorld().rz) < 0.5f)
						continue;
				}
			}

			pickupID = pPickup->GetID();
			pickupEntityID = pPickup->GetPickupID();

			if (!bJustCheckIfAvailable)
			{
				TSequence* pSeq = Interact_GetSequence();
				if (pSeq)
				{
					TCharacterInventory* pInv = m_owner->Inventory();
					pInv->InitiateInteract(pSeq, pPickup, pPickup, NULL);
				}
			}
			return true;
		}
	} while (Interact_FindNextNearby());

	return false;
}

























bool scripting::TScriptCharacter::Weapon_IsAnythingHeld(int target) // FUNCTION: SHH 0x105c2e70 // FUNCTION: SHH360 0x825a6898
{
	bool bIsAnythingHeld = false;

	if (target > 0)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);

		bIsAnythingHeld = pTarget->Inventory()->HeldItem() > 0;
	}
	else if (target == -1)
		bIsAnythingHeld = m_owner->Inventory()->HeldItem() > 0;

	return bIsAnythingHeld;
}

int scripting::TScriptCharacter::Weapon_GetID(const char* name) // FUNCTION: SHH 0x105c2f40 // FUNCTION: SHH360 0x825a59d0
{
	if (TWeaponManager::GetInstance())
	{
		return TWeaponManager::GetInstance()->GetWeaponID(name);
	}
	return -1;
}
TIDString scripting::TScriptCharacter::Weapon_GetName(int idx) // FUNCTION: SHH 0x105c2f70 // FUNCTION: SHH360 0x825a5a28
{
	TIDString name;

	if (idx == -1)
	{
		if (m_owner->Inventory()->HeldItem())
			name = TIDStringLiteral(m_owner->Inventory()->HeldItem()->GetName());
	}
	else if (TWeaponManager::GetInstance())
		name = TWeaponManager::GetInstance()->GetWeaponNameTIDString(idx);

	return name;
}

TIDString scripting::TScriptCharacter::Weapon_TargetGetName(int target, int idx) // FUNCTION: SHH 0x105c30c0 // FUNCTION: SHH360 0x825a6940
{
	TIDString name;

	if (target)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);

		if (idx == -1)
		{
			if (pTarget->Inventory()->HeldItem())
				name = TIDStringLiteral(pTarget->Inventory()->HeldItem()->GetName());
		}
		else if (TWeaponManager::GetInstance())
			name = TWeaponManager::GetInstance()->GetWeaponNameTIDString(idx);
	}

	return name;
}

int scripting::TScriptCharacter::Weapon_GetEquipType(int weaponIdx) // FUNCTION: SHH 0x105c3260 // FUNCTION: SHH360 0x825a5ae8
{
	if (TWeaponManager::GetInstance())
	{
		return TWeaponManager::GetInstance()->GetWeaponEquipType(weaponIdx);
	}
	return 0;
}
bool scripting::TScriptCharacter::Weapon_HasRangedComponent() // FUNCTION: SHH 0x105c3290 // FUNCTION: SHH360 0x825a5b40
{
	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_HasRangedComponent();

	return false;
}

bool scripting::TScriptCharacter::Item_AttachToOwner(const char* itemName) // FUNCTION: SHH 0x105c3310 // FUNCTION: SHH360 0x825a5bc8
{
	IPickup* pItem = m_owner->Inventory()->FindByName(itemName);

	if (pItem)
	{
		pItem->BeHeld(m_owner, true);

		return true;
	}

	return false;
}

bool scripting::TScriptCharacter::Weapon_Upgrade(const char* source, const char* upgrade) // FUNCTION: SHH 0x105c33b0 // FUNCTION: SHH360 0x825a6a38
{
	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(source));
	IPickup* pUpgrade = m_owner->Inventory()->FindByName(upgrade);

	if (pWeapon && pUpgrade)
	{
		pWeapon->m_pUpgrade = pUpgrade;
		pWeapon->m_bIsUpgraded = true;
		pWeapon->m_animHasPlayed = false;

		if (m_owner->Inventory()->HeldItem() == pWeapon)
		{

			pWeapon->Ghost();
			pWeapon->UnGhost();
		}

		return true;
	}

	return false;
}

bool scripting::TScriptCharacter::Weapon_UpgradeClipSize(const char* weaponName, int newClipSize) // FUNCTION: SHH 0x105c3500 // FUNCTION: SHH360 0x825a7388
{
	TString realWeaponName(weaponName);

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon && pWeapon->Weapon_HasRangedComponent())
	{
		TArray<TWeaponComponentBase*> dComponentList;
		pWeapon->GetComponents(TWeaponComponentAmmo::XML_GetName(), dComponentList);

		if (dComponentList.Length() > 0)
		{
#ifdef _XBOX
			TWeaponComponentAmmo* pAmmo = static_cast<TWeaponComponentAmmo*>(*dComponentList.Begin());
#else
			TWeaponComponentAmmo* pAmmo = static_cast<TWeaponComponentAmmo*>(dComponentList.At(0));
#endif
			pAmmo->SetAmmoPerClip(newClipSize);
			if (pAmmo->GetCurrentAmmoInClip() > pAmmo->GetAmmoPerClip())

				pAmmo->SetCurrentAmmoInClip(newClipSize);
			pAmmo->SetAmmoToReload(newClipSize);
			pAmmo->SetMaxUnloadedAmmo(newClipSize * 2);
		}
	}
	return false;
}
bool scripting::TScriptCharacter::Weapon_AddAmmo(int amount, const char* weaponName) // FUNCTION: SHH 0x105c3640 // FUNCTION: SHH360 0x825a6b80
{
	TString realWeaponName(weaponName);

	if (realWeaponName.IsEmpty() && m_owner->Inventory()->HeldItem())
		realWeaponName = m_owner->Inventory()->HeldItem()->GetName();

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon)
	{
		pWeapon->Weapon_AddAmmo(amount);
		return true;
	}

	return false;
}

bool scripting::TScriptCharacter::Weapon_GetMaxAmmo(const char* weaponName, int& clipSize, int& maxAmmoUnloaded) // FUNCTION: SHH 0x105c3790 // FUNCTION: SHH360 0x825a6cd8
{
	TString realWeaponName(weaponName);

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon)
	{
		pWeapon->Weapon_GetAmmoMaximums(clipSize, maxAmmoUnloaded);
		return true;
	}

	return false;
}

bool scripting::TScriptCharacter::Weapon_GetCurrentAmmo(const char* weaponName, int& ammoInClip, int& ammoLeft) // FUNCTION: SHH 0x105c3850 // FUNCTION: SHH360 0x825a6da0
{
	TString realWeaponName(weaponName);

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon)
	{
		pWeapon->Weapon_GetAmmoAmount(ammoInClip, ammoLeft);
		return true;
	}

	return false;
}

bool scripting::TScriptCharacter::Weapon_CanInHandAutoFire() // FUNCTION: SHH 0x105c3910 // FUNCTION: SHH360 0x825a5c60
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_CanAutoFire();

	return false;
}

























































void scripting::TScriptCharacter::Inventory_Delete(const char* name) // FUNCTION: SHH 0x105c3990 // FUNCTION: SHH360 0x825a5ce8
{
	IPickup* pPickup = m_owner->Inventory()->FindByName(name);

	if (pPickup)
	{
		m_owner->Inventory()->Remove(pPickup);

		TGO::Object_Delete(pPickup);
	}
}

void scripting::TScriptCharacter::Inventory_Add(const char* name, bool bHold, int count, bool bDrop) // FUNCTION: SHH 0x105c3a40 // FUNCTION: SHH360 0x825a5d88
{
	TString instanceName("I%s", name);

	TScriptDef* pDef = TInstanceManager::FindScriptDef(instanceName.GetBufPtr());

	ASSERTMSG(pDef, TErrorString("Can't create item %s.", name));

	while (count-- > 0)
		m_owner->LoadInventoryItem(pDef->GetTypeInfo(), bHold ? 2 : 0, bDrop);
}

void scripting::TScriptCharacter::Inventory_PreCacheWeapon(const char* weaponName) // FUNCTION: SHH 0x105c3b70 // FUNCTION: SHH360 0x825a5e80
{
	TWeaponManager::GetInstance()->PreCache(weaponName);
}


bool scripting::TScriptCharacter::Condition(int type) // FUNCTION: SHH 0x105c3b90 // FUNCTION: SHH360 0x825a5eb8
{

	IPickup* pPickup = m_owner->Inventory()->HeldItem();
	if (pPickup && pPickup->Condition(type))
		return true;
	else
		return false;

}

bool scripting::TScriptCharacter::Fire(int style) // FUNCTION: SHH 0x105c3bf0 // FUNCTION: SHH360 0x825a6e68
{
	if (ScriptFunc_GetStreamMode())
		return false;

	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();
	if (!pHeldItem)
		return false;

	IObject* pObj = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
	ICharacter* pChar = rtti_cast<ICharacter>(pObj);
	TVector objPos;
#ifdef _XBOX
	TMatrix4 M;
#endif
	if (pChar)
	{
		short bone = pChar->m_idTargetingBone;
#ifndef _XBOX
		TMatrix4 M;
#endif
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), bone, M);
		objPos = M.rl;
	}
	else if (pObj)
	{
		objPos = pObj->Mtx_GetWorld().rl;
	}
	else
	{
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_owner->m_pMesh->GetSkelInst(), 0, M);
		objPos = M.rl;
		objPos += (*m_owner->Mtx_GetWorld().Get_Matrix3()) * TVector(0.0f, 0.0f, 1000.0f);
	}

	pHeldItem->FireEvent(style, objPos);
	return true;
}
bool scripting::TScriptCharacter::Fire(int group, int mode, int style) // FUNCTION: SHH 0x105c3ea0 // FUNCTION: SHH360 0x825a7040
{
	if (ScriptFunc_GetStreamMode())
		return false;

	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();
	if (!pHeldItem)
		return false;

	IObject* pObj = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
	ICharacter* pChar = rtti_cast<ICharacter>(pObj);
	TVector objPos;
#ifdef _XBOX
	TMatrix4 M;
#endif
	if (pChar)
	{
		short bone = pChar->m_idTargetingBone;
#ifndef _XBOX
		TMatrix4 M;
#endif
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), bone, M);
		objPos = M.rl;
	}
	else if (pObj)
	{
		objPos = pObj->Mtx_GetWorld().rl;
	}
	else
	{
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_owner->m_pMesh->GetSkelInst(), 0, M);
		objPos = M.rl;
		objPos += (*m_owner->Mtx_GetWorld().Get_Matrix3()) * TVector(0.0f, 0.0f, 1000.0f);
	}

	pHeldItem->FireEvent(group, mode, style, objPos);
	return true;
}
bool scripting::TScriptCharacter::Weapon_HasRangedComponent(int weaponID) // FUNCTION: SHH 0x105c4150 // FUNCTION: SHH360 0x825a7228
{
	IPickup* pWeapon = rtti_cast<IPickup>(TGO::GetObject(weaponID, false));
	ASSERT(pWeapon);
	return pWeapon->Weapon_HasRangedComponent();
}

bool scripting::TScriptCharacter::Weapon_HasMeleeComponent(int weaponID) // FUNCTION: SHH 0x105c41c0 // FUNCTION: SHH360 0x825a72c8
{
	IWeapon* pWeapon = rtti_cast<IWeapon>(TGO::GetObject(weaponID, false));
	ASSERT(pWeapon);
	return pWeapon->HasActionAvailable(WEAPON_ACTION_MELEE, 0) > 0;
}

// FUNCTION: SHH360 0x825a5018 ?SetMaxUnloadedAmmo@TWeaponComponentAmmo@@QAAXH@Z
// FUNCTION: SHH360 0x825a5020 ?SetAmmoPerClip@TWeaponComponentAmmo@@QAAXH@Z
// FUNCTION: SHH360 0x825a5028 ?SetAmmoToReload@TWeaponComponentAmmo@@QAAXH@Z
// FUNCTION: SHH360 0x825a5f28 ?Data@?$TArray@UTGCharInteraction@@@@QAAPAUTGCharInteraction@@XZ
