#include "IObject.h"
#include "../GScript_SilentHill/SHV_BaseCharacter.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "SHV_CamComGrapple.h"
#include "StdRTTI.h"
#include "SHV_CamComAlignedMelee.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ICharacter.h"
// flags: /D RND_EXTERNAL
// flags-x360: /D RND_EXTERNAL
struct TSortProspectsStalkStateSHV {
	TSortProspectsStalkStateSHV(ICharacter* pMe) : pMe(pMe) {}
	float Score(TGTargetProspect& pTarg);
	bool operator()(TGTargetProspect& target1, TGTargetProspect& target2)
	{
		return target1.score < target2.score;
	}
	ICharacter* pMe;
};
#include "StdBitField.h"
#include "SHV_DialogueTreeSystem.h"
#include "SHV_SHELL_OnScreenText.h"
// include: c:\slayer\PC\Slayer\StdOs
#include "SHV_ICharacterSilentHill.h"
#include "SHV_Swarm.h"
#include "WpnComMelee.h"
#include "SHV_IAlex.h"
#include "SHV_IType.h"
#include "SHV_ISepulcher.h"
#include "WpnComAmmo.h"
#include "ICameraControl.h"
#include "GOTypes.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "TWeaponManager.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#undef GetObject
#include "SHV_AIEnumValues.h"
#include "SHV_AIAttributesSHV.h"
// Names inferred from the camera components' GetComponentId overrides.
enum { CAMERA_COMPONENT_GRAPPLE = 0x20, CAMERA_COMPONENT_ALIGNED_MELEE = 0x15 };
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
#include "SHV_IInvestigation.h"
#include "SHV_ISilentHillTextMessageBound.h"
#include "SHV_AIMovementControllerFormationBase.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "SHV_IScreenFilterMgr.h"
#include <math.h>
#define RADIANS_PER_DEGREE static_cast<float>(3.14159265358979323846 / 180.0)
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "IPickup.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../SrcCore/GCore/AIWorldState.h"
#include <float.h>
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../SrcCore/GCore/AIDatabase.h"
#include "SHV_WpncomSHVInfo.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "SHV_IBossBreakable.h"
#include "SHV_AIStateFeralStalk.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "ICharacterCapsules.h"
#include "GCoreReal.h"


















































inline float TSortProspectsStalkStateSHV::Score(TGTargetProspect& pTarg) // FUNCTION: SHH 0x10de4110 // FUNCTION: SHH360 0x82af2e50
{
	IObject* PotentialTarget = TGO::GetObject(pTarg.id, false);
	IObject* CurrentTarget = TGO::GetObject(static_cast<char_script_BaseCharacter*>(pMe->pState->pLocals)->stalkTarget, false);

	if (!PotentialTarget)
	{

		return FLT_MAX;
	}


	if (!CurrentTarget)
	{

		TVector delta = PotentialTarget->Mtx_GetPosition() - pMe->Mtx_GetPosition();

		return delta.LengthSquared();
	}


	TVector ToCurrentVector = CurrentTarget->Mtx_GetPosition() - pMe->Mtx_GetPosition();
	TVector ToPotentialVector = PotentialTarget->Mtx_GetPosition() - pMe->Mtx_GetPosition();
	TVector LeftVector;
	LeftVector = ToCurrentVector % TVector(0.0f, 1.0f, 0.0f);
	ToCurrentVector.Normalize();
	LeftVector.Normalize();

	return MAbs(ToCurrentVector ^ ToPotentialVector) + MAbs(LeftVector ^ ToPotentialVector) * 2.0f;
}














scripting::TScriptCharacter* char_script_BaseCharacter::GetScriptCharacter(int id) // FUNCTION: SHH 0x10dd9d30 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af3f40
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(id, false));
	if (pCharacter)
		return pCharacter->m_script;
	return 0;

}


void char_script_BaseCharacter::List_GetNearCharacters(TArray<scripting::TScriptCharacter*>& list, float range) // FUNCTION: SHH 0x10dd9d70 // FUNCTION: SHH360 0x82af8d58
{
	TArray<ICharacter*> dChars;
	ICharacter* pChar = m_owner;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChars), TProximity(pChar->Mtx_GetPosition(), range), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int i = dChars.Length() - 1; i >= 0; --i)
		list.Add(dChars[i]->pState->m_script);
}


void char_script_BaseCharacter::EnableNormalGravity(bool bStickToGravity) // FUNCTION: SHH 0x10dd9e80 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af0670
{
	const float gravityScale = Phys_GetGravityScale();
	if (gravityScale <= 0.0)
	{
		Phys_ScaleMyGravity(1.0f);
	}
}



void char_script_BaseCharacter::EnableInvertedGravity(bool bStickToGravity) // FUNCTION: SHH 0x10dd9ec0 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af06c0
{
	const float gravityScale = Phys_GetGravityScale();
	if (gravityScale >= 0.0)
	{
		Phys_ScaleMyGravity(-1.0f);
	}
}




bool char_script_BaseCharacter::GetFlashlightDirection(TVector& vDir) // FUNCTION: SHH 0x10dd9f00 // FUNCTION: SHH360 0x82af3fd0
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	if (pAlex && TFlashlight::m_bOn)
	{
		vDir = pAlex->m_LightFlashlight.GetLightDirection();
		return true;
	}
	return false;
}

void char_script_BaseCharacter::SetFrontHitAngle(float degrees) // FUNCTION: SHH 0x10dd9f70 // FUNCTION: SHH360 0x82af0710
{
	ICharacterSilentHill* pChar = static_cast<ICharacterSilentHill*>(m_owner);

	ASSERTMSG(degrees > 15.0f, "SetFrontHitAngle() - Caution! Front hit angle is very small!");

	pChar->m_hitAngleFront = cosf(degrees * RADIANS_PER_DEGREE);
}

void char_script_BaseCharacter::SetBackHitAngle(float degrees) // FUNCTION: SHH 0x10dda040 // FUNCTION: SHH360 0x82af07c0
{
	ICharacterSilentHill* pChar = static_cast<ICharacterSilentHill*>(m_owner);

	ASSERTMSG(degrees > 15.0f, "SetBackHitAngle() - Caution! Back hit angle is very small!");

	pChar->m_hitAngleBack = cosf(degrees * RADIANS_PER_DEGREE);
}


bool char_script_BaseCharacter::StartWeaponArmed() // FUNCTION: SHH 0x10dda110 // FUNCTION: SHH360 0x82af4080
{
	ICharacterSilentHill* pCharacter = rtti_cast<ICharacterSilentHill>(m_owner);
	if (pCharacter && pCharacter->m_bScriptStartWeaponArmed)
		return true;
	return false;
}

int char_script_BaseCharacter::GetCharacterClass(int characterID) // FUNCTION: SHH 0x10dda150 // FUNCTION: SHH360 0x82af0870
{


	if (characterID == 0)

		characterID = m_owner->GetID();


	IObject* pObject = TGO::GetObject(characterID, false);

	if (pObject && (pObject->managerFlags & MANAGERFLAG_UNK100))
	{




		TAIDB_AttributeSetRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(static_cast<ICharacter*>(pObject)->GetAI()->GetAttributes()->Get_AttributeSetID());
		if (pRecord)
			return pRecord->attributeData.m_eCharClass;
		else
			return static_cast<ICharacter*>(pObject)->GetAI()->GetAttributes()->Get_CharClass();
	}

	return -1;
}


void char_script_BaseCharacter::SetOldMeleeWeaponCollisionFlag(bool flag) // FUNCTION: SHH 0x10dda220 // FUNCTION: SHH360 0x82af0920
{
	TWeaponComponentMelee::s_bUseOldCollisionMethod = flag;
}
bool char_script_BaseCharacter::Inventory_CanPickup(int entityID) // FUNCTION: SHH 0x10dda240 // FUNCTION: SHH360 0x82af6f60
{
	IWeapon* pWeapon = rtti_cast<IWeapon>(TGO::GetObject(entityID, false));

	if (pWeapon)
	{
		TArray<TWeaponComponentBase*> dComponents;
		pWeapon->GetComponents("SHVInfo", dComponents);

		if (dComponents.Length())
		{
			TWeaponComponentSHVInfo* pInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);

			if (pInfo)
			{
				TIDString scriptFunction = pInfo->GetScriptFunctionWhenPickedUp();

				TGrabPickupMessage scriptMessage; scriptMessage.m_bTestOnly = true;


				if (!scriptFunction.IsEmpty())
				{
					ICharacterSilentHill* pCharacter = rtti_cast<ICharacterSilentHill>(m_owner);
					pCharacter->ExecuteScript(scriptFunction, 0.0f, &scriptMessage);
					if (!scriptMessage.m_bSuccessful)
					{
						return false;
					}
				}
			}
		}
	}

	return true;
}

void char_script_BaseCharacter::Inventory_ShowCantPickupMessage(int entityID) // FUNCTION: SHH 0x10dda3d0 // FUNCTION: SHH360 0x82af0930
{

	bool bShowMessage = !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsCurrent(TIDStringLiteral("IDS_PICKUP_CANT_CARRY_ANY_MORE")) && !static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_IsInQueue(TIDStringLiteral("IDS_PICKUP_CANT_CARRY_ANY_MORE"));

	if (bShowMessage) static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(TIDStringLiteral("IDS_PICKUP_CANT_CARRY_ANY_MORE"), TIDStringLiteral("White"), 3.0f, 1, 3, false);

}

bool char_script_BaseCharacter::Inventory_ViewPickup(int entityID, bool bPauseGame) // FUNCTION: SHH 0x10dda5d0 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af0ac0
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Inspection_Activate(entityID, bPauseGame);
	return true;
}

bool char_script_BaseCharacter::Inventory_IsViewingPickup() // FUNCTION: SHH 0x10dda600 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af0b10
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Inspection_IsActive();
}


void char_script_BaseCharacter::Inventory_Load(const char* itemName) // FUNCTION: SHH 0x10dda620 // FUNCTION: SHH360 0x82af40f8
{
	int itemID = TWeaponManager::GetInstance()->GetWeaponID(itemName);
	ICharacterSilentHill* pCharacter = rtti_cast<ICharacterSilentHill>(m_owner);
	if (pCharacter)
		pCharacter->LoadInventoryItem(itemID, 0, false, true);
}



bool char_script_BaseCharacter::Inventory_IsObjectWaitingForDeletion(int entityID) // FUNCTION: SHH 0x10dda680 // FUNCTION: SHH360 0x82af0b38
{
	IObject* pObject = TGO::GetObject(entityID, false);
	if (pObject && pObject->WaitingForDeletion())
		return true;
	return false;
}





bool char_script_BaseCharacter::Item_IsRangedInHand(int target) // FUNCTION: SHH 0x10dda6c0 // FUNCTION: SHH360 0x82af41a0
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	ICharacter* pChar = m_owner;
	if (target > 0) pChar = rtti_cast<ICharacter>(TGO::GetObject(target, false));

	if (!pChar)
		return false;

	char_script_BaseCharacter* pScript = rtti_cast<char_script_BaseCharacter>(pChar->m_script);


	return pScript->Item_IsWeaponInHand(9, -1) || pScript->Item_IsWeaponInHand(10, -1) || pScript->Item_IsWeaponInHand(8, -1) || pScript->Item_IsWeaponInHand(11, -1);
}




bool char_script_BaseCharacter::Item_IsMeleeInHand(int target) // FUNCTION: SHH 0x10dda780 // FUNCTION: SHH360 0x82af4290
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	ICharacter* pChar = m_owner;
	if (target > 0) pChar = rtti_cast<ICharacter>(TGO::GetObject(target, false));

	if (!pChar)
		return false;

	char_script_BaseCharacter* pScript = rtti_cast<char_script_BaseCharacter>(pChar->m_script);


	return c.Item_IsWeaponInHand(2, -1) || c.Item_IsWeaponInHand(4, -1) || c.Item_IsWeaponInHand(5, -1) || c.Item_IsWeaponInHand(6, -1);
}




bool char_script_BaseCharacter::Item_IsWeaponInHand(int weaponType, int target) // FUNCTION: SHH 0x10dda840 // FUNCTION: SHH360 0x82af0b80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	const bool bHasTarget = target > 0;



	if (!target || (bHasTarget ? !c.Weapon_IsAnythingHeld(target) : !c.Weapon_IsAnythingHeld(-1)))
		return false;

	bool bWeaponInHand = false;
	TIDString sWeaponName = bHasTarget ? c.Weapon_TargetGetName(target, -1) : c.Weapon_GetName(-1);



	switch (weaponType)
	{
	case 1: bWeaponInHand = sWeaponName == TIDStringLiteral("barehands"); break;

	case 2: bWeaponInHand = sWeaponName == TIDStringLiteral("largeknife"); break;

	case 4: bWeaponInHand = sWeaponName == TIDStringLiteral("pipe"); break;
	case 5: bWeaponInHand = sWeaponName == TIDStringLiteral("axe"); break;

	case 6: bWeaponInHand = sWeaponName == TIDStringLiteral("saw"); break;


	case 7: bWeaponInHand = sWeaponName == TIDStringLiteral("sword"); break;
	case 8: bWeaponInHand = sWeaponName == TIDStringLiteral("pistol"); break;
	case 9: bWeaponInHand = sWeaponName == TIDStringLiteral("shotgun"); break;
	case 10: bWeaponInHand = sWeaponName == TIDStringLiteral("rifle"); break;
	case 11: bWeaponInHand = sWeaponName == TIDStringLiteral("laser"); break;
	}
	return bWeaponInHand;
}

bool char_script_BaseCharacter::IsFirstFrame() // FUNCTION: SHH 0x10ddb1c0 // FUNCTION: SHH360 0x82af0fa0
{
	if (TGO::GetTotalElapsedGameTime() < 0.25f)
		return true;
	return false;
}









const char* char_script_BaseCharacter::GetAIClassName() // FUNCTION: SHH 0x10ddb1f0 // FUNCTION: SHH360 0x82af0fd8
{
	return TAITools::CharClassNameFromEnum(GetOwner()->GetAI()->GetAttributes()->Get_CharClass());
}

TAIAttributesSHV& char_script_BaseCharacter::AI_GetAttributesSHV() // FUNCTION: SHH 0x10ddb230 // FUNCTION: SHH360 0x82af0ff0
{
	TAIAttributesSHV* pAttribsSHV = static_cast<TAIAttributesSHV*>(m_owner->GetAI()->GetAttributes());
	ASSERT(pAttribsSHV);

	return *pAttribsSHV;
}

bool char_script_BaseCharacter::AI_IsInFormation() // FUNCTION: SHH 0x10ddb290 // FUNCTION: SHH360 0x82af1048
{



	if (TAIMovementControllerFormationBase::IsInFormation(m_owner->GetAI(), static_cast<EAIMovementController>(MOVEMENTCONTROLLER_FormationScript)))
	{
		return true;
	}

	if (TAIMovementControllerFormationBase::IsInFormation(m_owner->GetAI(), static_cast<EAIMovementController>(MOVEMENTCONTROLLER_Melee)))
	{
		return true;
	}

	return false;
}

bool char_script_BaseCharacter::AI_IsAwareOfLight() // FUNCTION: SHH 0x10ddb2f0 // FUNCTION: SHH360 0x82af4380
{
	const TArray<TAIWMFact*>& dFacts = m_owner->GetAI()->GetWorkingMemory()->GetFactList();
	for (unsigned int i = 0; i < dFacts.Length(); ++i)
	{
		const TAIWMFact* pFact = dFacts.At(i);

		if (pFact && pFact->GetFactType() == FACT_Disturbance && pFact->IsSet(TAIWMFact::FACTMASK_KnowledgeType))
		{
			EAIMemoryFactKnowledge eKnowledge = pFact->GetKnowledgeType();

			if (eKnowledge == KNOWLEDGE_EnvironmentalLight || eKnowledge == KNOWLEDGE_FlashLight)
			{
				return true;
			}
		}
	}

	return false;
}

bool char_script_BaseCharacter::AI_IsInFlashlight() // FUNCTION: SHH 0x10ddb3a0 // FUNCTION: SHH360 0x82af4480
{


	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	if (pAlex && TFlashlight::m_bOn)
	{
		TRndProjectorLight* pLight = pAlex->m_LightFlashlight.GetProjectorLight();
		if (pLight)
		{
			TVector vSwarmCenter = TGO::GetCenter(m_owner);
			TBoundSphere boundSphere(vSwarmCenter, m_owner->GetPrimaryBoundRadius());
			if (pLight->GetSphereVisibility(boundSphere) == VISIBILITY_FULL)
			{
				return true;
			}
		}
	}

	return false;
}

void char_script_BaseCharacter::AI_RestoreDefaultAttributes() // FUNCTION: SHH 0x10ddb480 // FUNCTION: SHH360 0x82af10c8
{
	if (!m_owner->GetAI())
	{

		return;
	}

	TAIAttributes* pAttribs = m_owner->GetAI()->GetAttributes();

	TAIDB_AttributeSetRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(pAttribs->Get_AttributeSetID());

	if (pRecord) pAttribs->SynchToAttribRecord(pRecord);

}

void char_script_BaseCharacter::AI_RestoreDefaultAwarenessRadii() // FUNCTION: SHH 0x10ddb500 // FUNCTION: SHH360 0x82af1138
{
	if (!m_owner->GetAI())
	{

		return;
	}

	TAIAttributes* pAttribs = m_owner->GetAI()->GetAttributes();

	TAIDB_AttributeSetRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(pAttribs->Get_AttributeSetID());

	if (pRecord)
	{	pAttribs->Set_HearingRadius(pRecord->attributeData.m_fHearingRadius);
		pAttribs->Set_SightRadius(pRecord->attributeData.m_fSightRadius); }
}

bool char_script_BaseCharacter::AI_ElleIsFollowingAlex() // FUNCTION: SHH 0x10ddb5a0 // FUNCTION: SHH360 0x82af4598
{
	IObject* pPlayer = TGO::GetPlayer();
	if (!pPlayer)
		return false;



	IElle* pElle = rtti_cast<IElle>(m_owner);
	if (!pElle)
		return false;


	if (pElle && pElle->GetAI()->GetBrain()->Get_Leader() == pPlayer->GetID())
		return true;



	return false;
}

float char_script_BaseCharacter::AI_ElleGetDistanceToAlexSq() // FUNCTION: SHH 0x10ddb620 // FUNCTION: SHH360 0x82af4620
{
	IObject* pAlex = TGO::GetPlayer();
	if (!pAlex)
		return FLT_MAX;



	IElle* pElle = rtti_cast<IElle>(m_owner);
	if (!pElle)
		return FLT_MAX;

	return (pAlex->Mtx_GetPosition() - m_owner->Mtx_GetPosition()).LengthSquared();
}

bool char_script_BaseCharacter::Needler_TargetIsAimingAtMyFleshSack() // FUNCTION: SHH 0x10ddb6a0 // FUNCTION: SHH360 0x82af11a0
{
	if (!m_owner)
		return false;

	TAI* pAI = m_owner->GetAI();
	if (pAI->GetAttributes()->Get_CharClass() != static_cast<EAICharClass>(CHARCLASS_Needler))
	{
		return false;
	}

	TAIWorldStateProperty* pProp = pAI->GetWorldState()->GetWSProp(8);
	if (pProp && pProp->m_nWSValue > 0)
	{
		return true;
	}

	return false;
}

bool char_script_BaseCharacter::Needler_SnapToCeiling(float castDistance) // FUNCTION: SHH 0x10ddb710 // FUNCTION: SHH360 0x82af3068
{

	TCollision collision;



	TVector vStart = m_owner->Mtx_GetPosition();

	TVector vEnd = vStart;

	vEnd.y += castDistance;


	if (TGO::TestCollision_LineTrace(collision, vStart, vEnd, 0.0f, 0xc, 0, 0))
	{
		TMatrix4 matrix(m_owner->Mtx_GetWorld());
		matrix.rl.y = collision.contactPoint.y;
		m_owner->Teleport(matrix, false, true, false, false, true, false);
		return true;
	}
	return false;
}


bool char_script_BaseCharacter::Needler_StartOnCeiling() // FUNCTION: SHH 0x10ddb840 // FUNCTION: SHH360 0x82af46b0
{
	INeedler* pNeedler = rtti_cast<INeedler>(m_owner);
	if (pNeedler)
		return pNeedler->m_bStartOnCeiling;
	return false;
}




bool char_script_BaseCharacter::Order_WeaponIsNone() // FUNCTION: SHH 0x10ddb880 // FUNCTION: SHH360 0x82af4730
{
	IOrder* pOrder = rtti_cast<IOrder>(m_owner);
	if (pOrder && pOrder->m_sOrderWeapon == "None")
		return true;
	return false;
}




bool char_script_BaseCharacter::Order_WeaponIsPipe() // FUNCTION: SHH 0x10ddb8d0 // FUNCTION: SHH360 0x82af47b8
{
	IOrder* pOrder = rtti_cast<IOrder>(m_owner);
	if (pOrder && pOrder->m_sOrderWeapon == "Pipe")
		return true;
	return false;
}



bool char_script_BaseCharacter::Order_WeaponIsRifle() // FUNCTION: SHH 0x10ddb920 // FUNCTION: SHH360 0x82af4840
{
	IOrder* pOrder = rtti_cast<IOrder>(m_owner);
	if (pOrder && pOrder->m_sOrderWeapon == "Rifle")
		return true;
	return false;
}




void char_script_BaseCharacter::Order_SetWeapon(const char* weaponName) // FUNCTION: SHH 0x10ddb970 // FUNCTION: SHH360 0x82af48c8
{
	IOrder* pOrder = rtti_cast<IOrder>(m_owner);
	if (pOrder)
		pOrder->m_sOrderWeapon = weaponName;
}


void char_script_BaseCharacter::Sepulcher_AlertMeatSacks(float angleRange, int facing, float distance) // FUNCTION: SHH 0x10ddb9b0 // FUNCTION: SHH360 0x82af7130
{
	float facingAngle = L_EnumToFacing(facing);

	TArray<IObject*> dSackList;

	TGO::List_GetNearObject(dSackList, TProximity(m_owner->Mtx_GetPosition(), distance), IMeatsack::GetClassScriptDef(), false, -1, false);

	for (int i = 0; i < dSackList.Length(); i++)
	{
		if (m_owner->ObjectInFOV(dSackList[i], facingAngle, angleRange, false))
		{
			ICharacter* pSack = static_cast<ICharacter*>(dSackList.At(i));

			pSack->ExecuteScript(TIDStringLiteral("SackAlert!"), 0.0f, 0);
		}
	}
}


bool char_script_BaseCharacter::Sepulcher_QueueGlassAttack(scripting::TSequence* attack, int blend, int skip) // FUNCTION: SHH 0x10ddbb70 // FUNCTION: SHH360 0x82af4948
{
	ISepulcher* pSepulcher = rtti_cast<ISepulcher>(m_owner);
	if (pSepulcher)
		return pSepulcher->QueueGlassAttack(attack, blend, skip);
	return false;
}





void char_script_BaseCharacter::Sepulcher_UnqueueGlassAttack() // FUNCTION: SHH 0x10ddbbb0 // FUNCTION: SHH360 0x82af49c8
{
	ISepulcher* pSepulcher = rtti_cast<ISepulcher>(m_owner);
	if (pSepulcher)
		pSepulcher->UnqueueGlassAttack();
}




bool char_script_BaseCharacter::Sepulcher_SpawnGlassAttack(const TVector& location, float radius, int targetID) // FUNCTION: SHH 0x10ddbbe0 // FUNCTION: SHH360 0x82af4a38
{
	ISepulcher* pSepulcher = rtti_cast<ISepulcher>(m_owner);
	if (pSepulcher)
		return pSepulcher->SpawnGlassAttack(location, radius, targetID);
	return false;
}




void char_script_BaseCharacter::Sepulcher_DestroyAllBreakables() // FUNCTION: SHH 0x10ddbc30 // FUNCTION: SHH360 0x82af7368
{
	TArray<IObject*> dBreakableList;

	TGO::List_GetNearObject(dBreakableList, TProximity(m_owner->Mtx_GetPosition(), 600.0f), IBossBreakable::GetClassScriptDef(), false, -1, false);

	for (int i = 0; i < dBreakableList.Length(); i++)

		dBreakableList[i]->Trigger();

}

void char_script_BaseCharacter::Sepulcher_PwnMeatSacks(float distance) // FUNCTION: SHH 0x10ddbd40 // FUNCTION: SHH360 0x82af74e8
{
	TArray<IObject*> dSackList;

	TGO::List_GetNearObject(dSackList, TProximity(m_owner->Mtx_GetPosition(), distance), IMeatsack::GetClassScriptDef(), false, -1, false);

	for (int i = 0; i < dSackList.Length(); i++)
	{
		TGDamage damage;
		damage.damage = 10000.0f;

		TGO::Object_Damage(dSackList[i], damage);
	}
}


void char_script_BaseCharacter::Sepulcher_Kill(int sepulcher) // FUNCTION: SHH 0x10ddbe90 // FUNCTION: SHH360 0x82af4ac8
{
	ISepulcher* pSepulcher;
	if (sepulcher)
		pSepulcher = rtti_cast<ISepulcher>(TGO::GetObject(sepulcher, false));
	else
		pSepulcher = rtti_cast<ISepulcher>(m_owner);
	if (pSepulcher)
		pSepulcher->Kill();
}









const TVector& char_script_BaseCharacter::Feral_GetRetreatDir() // FUNCTION: SHH 0x10ddbef0 // FUNCTION: SHH360 0x82af1208
{
	TAIStateFeralStalk* pState = static_cast<TAIStateFeralStalk*>(m_owner->GetAI()->GetActiveState(STATE_Stalk));
	if (pState)
		return pState->GetRetreatDir();

	return TVector::ZERO;
}

bool char_script_BaseCharacter::Feral_IsRetreatEnabled() // FUNCTION: SHH 0x10ddbf30 // FUNCTION: SHH360 0x82af1258
{
	TAIStateFeralStalk* pState = static_cast<TAIStateFeralStalk*>(m_owner->GetAI()->GetActiveState(STATE_Stalk));
	if (pState)
		return pState->IsRetreatEnabled();

	return false;
}

void char_script_BaseCharacter::Feral_SetRetreatEnabled(bool bEnabled) // FUNCTION: SHH 0x10ddbf70 // FUNCTION: SHH360 0x82af12a8
{
	TAIStateFeralStalk* pState = static_cast<TAIStateFeralStalk*>(m_owner->GetAI()->GetActiveState(STATE_Stalk));
	if (pState)
		pState->EnableRetreat(bEnabled);
}

bool char_script_BaseCharacter::Siam_CanRetreat(float minDist) // FUNCTION: SHH 0x10ddbfb0 // FUNCTION: SHH360 0x82af76a8
{
	TVector dir = Siam_GetRetreatDir();

	if (dir.IsNonZero())
	{
		return AI_CanMoveInDirectionWorld(dir, minDist);
	}

	return false;
}

TVector char_script_BaseCharacter::Siam_GetRetreatDir() // FUNCTION: SHH 0x10ddc050 // FUNCTION: SHH360 0x82af4b18
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(static_cast<char_script_BaseCharacter*>(m_owner->pState->pLocals)->stalkTarget, false));

	if (pTarget)
	{
		TVector vRetreatDir = (pTarget->Mtx_GetPosition() - m_owner->Mtx_GetPosition()).Normal();

		return -vRetreatDir;
	}

	return TVector::ZERO;
}


int char_script_BaseCharacter::GetCharacterStance(ICharacter* pCharacter) // FUNCTION: SHH 0x10ddc170 // FUNCTION: SHH360 0x82af12f0
{
	if (pCharacter)
	{
		EAICharClass eClass = pCharacter->GetAI()->GetAttributes()->Get_CharClass();
		return m_owner->GetAI()->GetAttributes()->Get_CharacterStance(eClass);
	}
	return CHARCLASS_INVALID;
}

int char_script_BaseCharacter::GetCharacterStanceTowardAlex(ICharacter* pCharacter) // FUNCTION: SHH 0x10ddc1e0 // FUNCTION: SHH360 0x82af1328
{
	if (!pCharacter)
		return CHARCLASS_INVALID;
	return pCharacter->GetAI()->GetAttributes()->Get_CharacterStance(static_cast<EAICharClass>(CHARCLASS_Alex));
}


int char_script_BaseCharacter::GetCharacterStanceTowardAlex(int id) // FUNCTION: SHH 0x10ddc230 // FUNCTION: SHH360 0x82af4c38
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(id, false));
	if (!pCharacter)
		return CHARCLASS_INVALID;
	return pCharacter->GetAI()->GetAttributes()->Get_CharacterStance(static_cast<EAICharClass>(CHARCLASS_Alex));
}


int char_script_BaseCharacter::GetHomingTarget() // FUNCTION: SHH 0x10ddc290 // Verify the homing target lookup and health check. // FUNCTION: SHH360 0x82af4ce0
{
	int idTarget = m_owner->pScriptData->m_pTargetHomer->GetHomingTarget();

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(idTarget, false));

	if (pTarget)
	{
		if (pTarget->m_health.current <= 0.0)
			return 0;
	}


	return idTarget;
}


int char_script_BaseCharacter::GetCurrentDifficulty() // FUNCTION: SHH 0x10ddc300 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af1358
{
	return IStandard->base.pIF->pDynamicParams->nDifficultyLevel;
}
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_MotionBlurNudge.h"
void char_script_BaseCharacter::SetMotionBlurNudge(float x, float y, float z, int target) // FUNCTION: SHH 0x10ddc320 // FUNCTION: SHH360 0x82af7740
{
	ICharacter* pCharacter = m_owner;
	if (target > 0)
		pCharacter = rtti_cast<ICharacter>(TGO::GetObject(target, false));

	if (!pCharacter)
		return;


	TVector nudge(x * (1.0f - TGO::Rand(2.0f)), y * (1.0f - TGO::Rand(2.0f)), z * (1.0f - TGO::Rand(2.0f)));

	if (pCharacter->m_pMesh->m_pModel.IsResourceValid())
		pCharacter->m_pMesh->m_pModel->VisualHint_MotionBlurNudge(nudge, TResource<TRndMaterial>::Null);
}
void char_script_BaseCharacter::SetTint(int target, const float opacity, const TRGBA& tintCol, const TRGBA& addCol, const bool bApplyAsAmbient) // FUNCTION: SHH 0x10ddc430 // FUNCTION: SHH360 0x82af7840
{
	ICharacter* pCharacter = m_owner;
	if (target > 0)
		pCharacter = rtti_cast<ICharacter>(TGO::GetObject(target, false));

	if (!pCharacter)
		return;

	if (pCharacter->m_pMesh->m_pModel.IsResourceValid())
		pCharacter->m_pMesh->m_pModel->VisualHint_Tint(opacity, tintCol, addCol, bApplyAsAmbient);
}

const char* char_script_BaseCharacter::Inventory_GetWeaponAimAnim() // FUNCTION: SHH 0x10ddc4c0 // FUNCTION: SHH360 0x82af4d88
{
	ICharacter* pChar = m_owner;
	IPickup* pItem = pChar->Inventory()->HeldItem();
	if (pItem)
	{
		for (int i = 0; i < pChar->pScriptData->nav.dRule_WeaponLayerRule.Length(); ++i)
		{
			TCharScript_Navigation::TRule_WeaponLayerRule& rule = pChar->pScriptData->nav.dRule_WeaponLayerRule[i];
			if (StrICmp(rule.m_pItemName, pItem->GetPickupRuleName()) == 0)
			{
				if ((rule.m_seqCategory.IsZero() || rule.m_seqCategory.IsSet(pChar->pState->CurCategoryWithOverrides())) && (rule.m_excludeCategory.IsZero() || !rule.m_excludeCategory.IsSet(pChar->pState->CurCategoryWithOverrides())))
					return rule.m_pAimAnim;
			}
		}
	}
	return 0;
}

scripting::TSequence* char_script_BaseCharacter::Inventory_GetPrimaryWeaponCarrySequence() // FUNCTION: SHH 0x10ddc6b0 // FUNCTION: SHH360 0x82af4fb0
{
	ICharacter* pChar = m_owner;
	IPickup* pItem = pChar->Inventory()->HeldItem();
	if (pItem)
	{
		for (int i = 0; i < pChar->pScriptData->nav.dRule_CarryRule.Length(); ++i)
		{
			TCharScript_Navigation::TRule_CarryRule& rule = pChar->pScriptData->nav.dRule_CarryRule[i];
			if (StrICmp(rule.m_pItemName, pItem->GetPickupRuleName()) == 0)
			{
				if (rule.m_requiredCat.IsZero() || rule.m_requiredCat.IsSet(pChar->pState->CurCategoryWithOverrides()))
					return rule.m_pSequence;
			}
		}
	}
	return 0;
}

int char_script_BaseCharacter::Get_PlayerID() // FUNCTION: SHH 0x10ddc810 // FUNCTION: SHH360 0x82af1370
{
	return TGO::GetPlayer()->GetID();
}





bool char_script_BaseCharacter::Dialogue_IsActive() // FUNCTION: SHH 0x10ddc840 // Verify the inlined manager accessor. // FUNCTION: SHH360 0x82af13a0
{
	IDialogueTreeManager* pManager = IDialogueTreeManager::Instance();

	if (pManager)
		return pManager->IsDialogueTreeActive();
	return false;
}


void char_script_BaseCharacter::Dialogue_Interrupt(int interruptID) // FUNCTION: SHH 0x10ddc870 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af13c0
{

}




void char_script_BaseCharacter::Target_StalkState_FindProspects() // FUNCTION: SHH 0x10ddc880 // FUNCTION: SHH360 0x82af96c8
{
	ICharacter* pCharacter = m_owner;
	if (!pCharacter->m_bUpdateProspects)
		return;
	pCharacter->m_bUpdateProspects = false;
	static_cast<char_script_BaseCharacter*>(pCharacter->pState->pLocals)->bCharacterTarget = false;
	unsigned int nTargetTypes = pCharacter->GetTargetTypes();
	m_scriptData->m_pTargetFinder->FindProspects(0, nTargetTypes);
	TSortProspectsStalkStateSHV sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortProspects(0, sorter);
	if (m_scriptData->m_pTargetFinder->NumProspects(0) > 0)
	{
		const TGTargetProspect* pProspect = m_scriptData->m_pTargetFinder->GetProspect(0, 0);
		if (pProspect && TGO::GetObject(pProspect->id, false)->IsTypeOf(ICharacter::GetRTTI()))
			static_cast<char_script_BaseCharacter*>(pCharacter->pState->pLocals)->bCharacterTarget = true;
	}
}















void char_script_BaseCharacter::Target_StalkState_FindCharacterProspects() // FUNCTION: SHH 0x10ddc9f0 // FUNCTION: SHH360 0x82af9818
{
	ICharacter* pMe = m_owner;

	static_cast<char_script_BaseCharacter*>(pMe->pState->pLocals)->bCharacterTarget = false;

	m_scriptData->m_pTargetFinder->FindCharacters();

	TSortProspectsStalkStateSHV sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortCharacters(sorter);

	if (m_scriptData->m_pTargetFinder->NumCharacters() > 0)
		static_cast<char_script_BaseCharacter*>(pMe->pState->pLocals)->bCharacterTarget = true;
}
















bool char_script_BaseCharacter::Weapon_FireReady(int group, int mode) // FUNCTION: SHH 0x10ddcab0 // FUNCTION: SHH360 0x82af5148
{
	if (m_owner->Inventory()->HeldItem())
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->HeldItem());
		if (pWeapon)
			return pWeapon->Weapon_FireReady(0, 0);
		else
			return static_cast<IWeapon*>(m_owner->Inventory()->HeldItem())->Weapon_FireReady(group, mode);
	}
	return false;
}


bool char_script_BaseCharacter::Weapon_HasAmmo() // FUNCTION: SHH 0x10ddcb80 // FUNCTION: SHH360 0x82af13c8
{


	if (m_owner->Inventory()->HeldItem())
		return static_cast<IWeapon*>(m_owner->Inventory()->HeldItem())->Weapon_HasAmmo();

	return false;
}

bool char_script_BaseCharacter::Weapon_WillHitFriendly(float range, float angle) // FUNCTION: SHH 0x10ddcc00 // FUNCTION: SHH360 0x82af78d0
{
	TMatrix4 myMtx = m_owner->Mtx_GetWorld();
	TArray<IObject*> dChars;
	TGO::List_GetNearObject(dChars, TProximity(myMtx.rl, range), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int i = dChars.Length() - 1; i >= 0; --i)
	{
		if (m_owner != dChars[i] && GetCharacterStance(rtti_cast<ICharacter>(dChars[i])) == 0)
		{
			TVector vDir = dChars[i]->Mtx_GetWorld().rl - myMtx.rl;
			if ((vDir ^ myMtx.rz) > 0.0)
			{
				vDir.Normalize();
#ifdef _XBOX
				float fDot = Dot(myMtx.rz, vDir);
#else
				float fDot = myMtx.rz.x * vDir.x + myMtx.rz.y * vDir.y + myMtx.rz.z * vDir.z;
#endif
				float fCos = cosf(fDot);
				if (MAbs(fCos) <= cosf(angle * RADIANS_PER_DEGREE))
					return true;
			}
		}
	}
	return false;
}

int char_script_BaseCharacter::Weapon_GetFirstHitType(const TVector& vFrom, const TVector& vTo, float fRadius) // FUNCTION: SHH 0x10ddcf40 // FUNCTION: SHH360 0x82af8ee8
{
	IObject* pHitObject = 0;
	TCollision coll;
	TArray<IObject*> dIgnore;
	dIgnore.Add(m_owner);
	if (m_owner->pCapsules)
		dIgnore.Add(m_owner->pCapsules);
	TGO::TestCollision_LineTrace(coll, vFrom, vTo, fRadius, 0x451c, &pHitObject, &dIgnore);
	if (pHitObject && pHitObject->Ghosted())
		return -1;
	return GetCharacterStanceTowardAlex(rtti_cast<ICharacter>(pHitObject));
}


int char_script_BaseCharacter::Weapon_GetFirstHitTypeAccurate(const TVector& vFrom, const TVector& vTo, float fRadius) // FUNCTION: SHH 0x10ddd0b0 // FUNCTION: SHH360 0x82af9050
{
	IObject* pHitObject = 0;
	TCollision coll;
	TArray<IObject*> dIgnore;
	dIgnore.Add(m_owner);
	if (m_owner->pCapsules)
		dIgnore.Add(m_owner->pCapsules);
	TGO::TestCollision_LineTrace(coll, vFrom, vTo, fRadius, 0x451c, &pHitObject, &dIgnore);
	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(pHitObject);
	if (pCapsules && pCapsules->m_pOwner && !pCapsules->m_pOwner->Ghosted())
		return GetCharacterStanceTowardAlex(pCapsules->m_pOwner);
	static TIDString s_adamCollision = TIDStringLiteral("ICollisionPrimitive_Adam");
	if (pHitObject && pHitObject->m_instanceName == s_adamCollision)
		return 0;
	return -1;
}








int char_script_BaseCharacter::Weapon_GetFirstHitCharacter(const TVector& vFrom, const TVector& vTo, float fRadius) // FUNCTION: SHH 0x10ddd350 // FUNCTION: SHH360 0x82af9288
{
	IObject* pHitObject = 0;
	TCollision coll;
	TArray<IObject*> dIgnore;
	dIgnore.Add(m_owner);
	if (m_owner->pCapsules)
		dIgnore.Add(m_owner->pCapsules);
	TGO::TestCollision_LineTrace(coll, vFrom, vTo, fRadius, 0x6007c, &pHitObject, &dIgnore);
	if (!rtti_cast<ICharacter>(pHitObject) || pHitObject->Ghosted())
		return 0;
	return pHitObject->GetID();
}





int char_script_BaseCharacter::Weapon_RangedGetTargetType(bool accurate) // FUNCTION: SHH 0x10ddd4c0 // FUNCTION: SHH360 0x82af7c28
{
	IWeapon* pWeapon;
	if (!m_owner->Inventory()->HeldItem() || !(pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->HeldItem())))
		return 0;


	TArray<TWeaponComponentBase*> dComponents;
	pWeapon->GetComponents("Ammo", dComponents);
	for (int i = dComponents.Length() - 1; i >= 0; --i)
	{
		TWeaponComponentAmmo* pAmmo = rtti_cast<TWeaponComponentAmmo>(dComponents[i]);
		ICharacter* pOwner = pAmmo->GetOwner()->CharacterOwner();
		if (pAmmo)
		{
			TMatrix4 cameraMat(TGO::GetCamera()->Mtx_GetWorld());
			TVector projectileOffset;
			TVector projectilePath;
			TMatrix4 fireFromPoint;
			pAmmo->GetFireFromPoint(fireFromPoint, projectilePath, projectileOffset);
			if (pOwner)
			{
				projectilePath = pOwner->m_weaponTarget - fireFromPoint.rl;
				projectilePath.Normalize();
			}
			TVector endPoint;
			endPoint = fireFromPoint.rl + projectilePath * 1000.0f;
			if (accurate)
				return Weapon_GetFirstHitTypeAccurate(fireFromPoint.rl, endPoint, 0.0f);
			else
				return Weapon_GetFirstHitType(fireFromPoint.rl, endPoint, 0.0f);
		}
	}
	return 0;
}







int char_script_BaseCharacter::Weapon_GetCharacterUnderCursor(int stance) // FUNCTION: SHH 0x10ddd9d0 // FUNCTION: SHH360 0x82af7ea0
{
	IWeapon* pWeapon;
	if (!m_owner->Inventory()->HeldItem() || !(pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->HeldItem())))
		return 0;


	TArray<TWeaponComponentBase*> dComponents;
	pWeapon->GetComponents("Ammo", dComponents);
	for (int i = dComponents.Length() - 1; i >= 0; --i)
	{
		TWeaponComponentAmmo* pAmmo = rtti_cast<TWeaponComponentAmmo>(dComponents[i]);
		ICharacter* pOwner = pAmmo->GetOwner()->CharacterOwner();
		if (pAmmo)
		{
			TMatrix4 cameraMat(TGO::GetCamera()->Mtx_GetWorld());
			TVector projectileOffset;
			TVector projectilePath;
			TMatrix4 fireFromPoint;
			pAmmo->GetFireFromPoint(fireFromPoint, projectilePath, projectileOffset);
			if (pOwner)
			{
				projectilePath = pOwner->m_weaponTarget - fireFromPoint.rl;
				projectilePath.Normalize();
			}
			TVector endPoint;
			endPoint = fireFromPoint.rl + projectilePath * 1000.0f;
			int id = Weapon_GetFirstHitCharacter(fireFromPoint.rl, endPoint, 0.0f);
			if (stance >= 0)
			{
				if (GetCharacterStanceTowardAlex(static_cast<ICharacter*>(TGO::GetObject(id, false))) == stance)
					return id;
			}
			else
			{
				return id;
			}
		}
	}
	return 0;
}















bool char_script_BaseCharacter::IsTargetingReticleEnabled() // FUNCTION: SHH 0x10ddded0 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af1450
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_IsActive();




}
































void char_script_BaseCharacter::AddWeaponRise(float rise, float decayTime) // FUNCTION: SHH 0x10dddef0 // FUNCTION: SHH360 0x82af1478
{
}







void char_script_BaseCharacter::SetReticuleColor(const TRGBA& color) // FUNCTION: SHH 0x10dddf00 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af1480
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_SetColor(color);





}

void char_script_BaseCharacter::Reticule_Enable() // FUNCTION: SHH 0x10dddf30 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af14b8
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_Enable();
}

void char_script_BaseCharacter::Reticule_Disable() // FUNCTION: SHH 0x10dddf50 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af14e0
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Reticule_Disable();
}



bool char_script_BaseCharacter::GetTargetLocUnderFlashlight(TVector* vec) // FUNCTION: SHH 0x10dddf70 // FUNCTION: SHH360 0x82af5208
{
	IAlex* pAlex = rtti_cast<IAlex>(m_owner);
	// The PC implementation leaves the output vector untouched.
	if (pAlex)
		return true;
	return false;
}





void char_script_BaseCharacter::SetAccuracy(float accuracy) // FUNCTION: SHH 0x10dddfa0 // FUNCTION: SHH360 0x82af5278
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(m_owner);
	if (pCharacter && pCharacter->Inventory() && pCharacter->Inventory()->HeldItem())
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pCharacter->Inventory()->HeldItem());
		if (pWeapon)
			pWeapon->Weapon_SetAccuracyMod(accuracy, 0.0f);
	}
}
void char_script_BaseCharacter::SetInaccuracy(float inaccuracy) // FUNCTION: SHH 0x10dde050 // FUNCTION: SHH360 0x82af5368
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(m_owner);
	if (pCharacter && pCharacter->Inventory() && pCharacter->Inventory()->HeldItem())
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pCharacter->Inventory()->HeldItem());
		if (pWeapon)
			pWeapon->Weapon_SetAccuracyMod(MClamp(GCORE_REAL(1.0) - inaccuracy, 0.0f, 1.0f), 0.0f);
	}
}






void char_script_BaseCharacter::EnableHeadTracking() // FUNCTION: SHH 0x10dde180 // FUNCTION: SHH360 0x82af1508
{
	m_owner->m_headtrackmgr.GetController_BlockAllTargeting().Unblock();
}

void char_script_BaseCharacter::DisableHeadTracking() // FUNCTION: SHH 0x10dde1b0 // FUNCTION: SHH360 0x82af1518
{
	m_owner->m_headtrackmgr.GetController_BlockAllTargeting().Block();
}













const TVector& char_script_BaseCharacter::GetWeaponTargetBodyFollow() // FUNCTION: SHH 0x10dde1e0 // FUNCTION: SHH360 0x82af1528
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->m_weaponTargetBodyFollow;
}

const TVector& char_script_BaseCharacter::GetWeaponTargetHeadFollow() // FUNCTION: SHH 0x10dde200 // FUNCTION: SHH360 0x82af1538
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->m_weaponTargetHeadFollow;
}


void char_script_BaseCharacter::SetWeaponTarget(const TVector& target) // FUNCTION: SHH 0x10dde220 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af1548
{
	ICharacter* pCharacter = m_owner;
	pCharacter->m_weaponTarget = target;

}



void char_script_BaseCharacter::TwoHandWeaponIK_Enable(bool enable) // FUNCTION: SHH 0x10dde260 // FUNCTION: SHH360 0x82af1568
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->m_bTwoHandWeaponIKEnabled = enable;
}


bool char_script_BaseCharacter::TwoHandWeaponIK_IsEnabled() // FUNCTION: SHH 0x10dde290 // FUNCTION: SHH360 0x82af1578
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->m_bTwoHandWeaponIKEnabled;
}
void char_script_BaseCharacter::SetWeaponTargetStraightAhead(float numInches) // FUNCTION: SHH 0x10dde2b0 // FUNCTION: SHH360 0x82af31f0
{
	ICharacter* pCharacter = m_owner;
	pCharacter->m_weaponTarget = pCharacter->Mtx_GetWorld().rl + pCharacter->Mtx_GetWorld().rz * numInches;
	pCharacter->m_weaponTarget.y += 60.0f;
}






void char_script_BaseCharacter::Strafe_SetTranslation(const TVector& trans) // FUNCTION: SHH 0x10dde350 // FUNCTION: SHH360 0x82af1588
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->m_rangedTranslationVec = trans;
}


const TVector& char_script_BaseCharacter::Camera_LookDirection() // FUNCTION: SHH 0x10dde390 // FUNCTION: SHH360 0x82af15a8
{
	return TGO::GetCamera()->Mtx_GetWorld().rz;
}

const TVector& char_script_BaseCharacter::Camera_Position() // FUNCTION: SHH 0x10dde3b0 // FUNCTION: SHH360 0x82af15d0
{
	return TGO::GetCamera()->Mtx_GetPosition();
}




void char_script_BaseCharacter::SetScreenFilter(TRGBA color, int ticks_fadein, int ticks_hold, int ticks_fadeout) // FUNCTION: SHH 0x10dde3d0 // FUNCTION: SHH360 0x82af15f8
{
	static_cast<IScreenFilterMgr*>(IScreenFilterMgr::GetSingleton())->SetScreenFilter(color, (float)(ticks_fadein + ticks_hold + ticks_fadeout) / GCORE_REAL(60.0), (float)ticks_fadein / GCORE_REAL(60.0), (float)ticks_fadeout / GCORE_REAL(60.0));
}

void char_script_BaseCharacter::SetScreenFilter_off() // FUNCTION: SHH 0x10dde450 // FUNCTION: SHH360 0x82af16a8
{
	static_cast<IScreenFilterMgr*>(IScreenFilterMgr::GetSingleton())->StopScreenFilter();
}

void char_script_BaseCharacter::SnapBodyAndHeadToTarget(const TVector& target) // FUNCTION: SHH 0x10dde470 // FUNCTION: SHH360 0x82af16d0
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->m_weaponTargetBodyFollow = pCharacter->m_weaponTargetHeadFollow = target;
}

void char_script_BaseCharacter::HeadTrackingAdditionalRotation(float yawDegrees, float pitchDegrees, float secsToFalloffToZero) // FUNCTION: SHH 0x10dde4d0 // FUNCTION: SHH360 0x82af5480
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		pAlex->m_additionalHeadYawDegOrig = pAlex->m_additionalHeadYawDeg = yawDegrees;
		pAlex->m_additionalHeadPitchDegOrig = pAlex->m_additionalHeadPitchDeg = pitchDegrees;
		pAlex->m_additionalHeadCountdownOrig = pAlex->m_additionalHeadCountdown = secsToFalloffToZero;
	}
}


void char_script_BaseCharacter::StartRagdoll() // FUNCTION: SHH 0x10dde560 // FUNCTION: SHH360 0x82af1700
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));




}










void char_script_BaseCharacter::StopRagdoll() // FUNCTION: SHH 0x10dde600 // FUNCTION: SHH360 0x82af1770
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));




}

void char_script_BaseCharacter::SetRagdollBlendPercent(float blendPercent, float timeToBlend) // FUNCTION: SHH 0x10dde6a0 // FUNCTION: SHH360 0x82af17e0
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));




}

float char_script_BaseCharacter::GetRagdollBlendPercent() // FUNCTION: SHH 0x10dde740 // FUNCTION: SHH360 0x82af1850
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));
	return 0.0f;






}

bool char_script_BaseCharacter::IsRagdolling() // FUNCTION: SHH 0x10dde7e0 // FUNCTION: SHH360 0x82af18c8
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));
	return false;





}

bool char_script_BaseCharacter::InitDeathPoseLibrary(int libraryIndex, const char* libraryAnim, int bone0, int bone1, int bone2) // FUNCTION: SHH 0x10dde880 // FUNCTION: SHH360 0x82af1940
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));







	return false;
}

bool char_script_BaseCharacter::UseDeathPoseLibrary(int libraryIndex) // FUNCTION: SHH 0x10dde920 // FUNCTION: SHH360 0x82af19b8
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));







	return false;
}

void char_script_BaseCharacter::SetStartRagdollDeathFrame(int frame) // FUNCTION: SHH 0x10dde9c0 // FUNCTION: SHH360 0x82af1a30
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::SetNumberOfFramesToSample(int numberOfFrames) // FUNCTION: SHH 0x10ddea60 // FUNCTION: SHH360 0x82af1aa0
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyLinearImpulseToRagdollBone(const TVector& impulse, int boneIndex) // FUNCTION: SHH 0x10ddeb00 // FUNCTION: SHH360 0x82af1b10
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyLinearImpulseToRagdollBone(const TVector& impulse, const TIDString& boneName) // FUNCTION: SHH 0x10ddeba0 // FUNCTION: SHH360 0x82af1b80
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyAngularImpulseToRagdollBone(const TVector& impulse, int boneIndex) // FUNCTION: SHH 0x10ddec40 // FUNCTION: SHH360 0x82af1bf0
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyAngularImpulseToRagdollBone(const TVector& impulse, const TIDString& boneName) // FUNCTION: SHH 0x10ddece0 // FUNCTION: SHH360 0x82af1c60
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyModelSpaceLinearImpulseToRagdollBone(const TVector& impulse, int boneIndex) // FUNCTION: SHH 0x10dded80 // FUNCTION: SHH360 0x82af1cd0
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyModelSpaceLinearImpulseToRagdollBone(const TVector& impulse, const TIDString& boneName) // FUNCTION: SHH 0x10ddee20 // FUNCTION: SHH360 0x82af1d40
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyModelSpaceAngularImpulseToRagdollBone(const TVector& impulse, int boneIndex) // FUNCTION: SHH 0x10ddeec0 // FUNCTION: SHH360 0x82af1db0
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::ApplyModelSpaceAngularImpulseToRagdollBone(const TVector& impulse, const TIDString& boneName) // FUNCTION: SHH 0x10ddef60 // FUNCTION: SHH360 0x82af1e20
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

int char_script_BaseCharacter::GetRagdollBoneIndex(const TIDString& name) // FUNCTION: SHH 0x10ddf000 // FUNCTION: SHH360 0x82af1e90
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));
	return -1;









}

void char_script_BaseCharacter::SetRagdollOnDeathAngularVelocityScale(float scale) // FUNCTION: SHH 0x10ddf0b0 // FUNCTION: SHH360 0x82af1f08
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::SetRagdollOnDeathLinearVelocityScale(float scale) // FUNCTION: SHH 0x10ddf150 // FUNCTION: SHH360 0x82af1f78
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}

void char_script_BaseCharacter::SetRagdollFriction(float friction) // FUNCTION: SHH 0x10ddf1f0 // FUNCTION: SHH360 0x82af1fe8
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}
void char_script_BaseCharacter::SetRagdollBoneFriction(float friction, int boneIndex) // FUNCTION: SHH 0x10ddf290 // FUNCTION: SHH360 0x82af2058
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}
void char_script_BaseCharacter::SetRagdollBoneFriction(float friction, const TIDString& boneName) // FUNCTION: SHH 0x10ddf330 // FUNCTION: SHH360 0x82af20c8
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}
void char_script_BaseCharacter::SetRagdollBoneMass(float mass, int boneIndex) // FUNCTION: SHH 0x10ddf3d0 // FUNCTION: SHH360 0x82af2138
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}
void char_script_BaseCharacter::SetRagdollBoneMass(float mass, const TIDString& boneName) // FUNCTION: SHH 0x10ddf470 // FUNCTION: SHH360 0x82af21a8
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));








}




void char_script_BaseCharacter::GrappleCam_AddBehavior(float tweenFrames, TINTERPTYPE interpolation, int priority, unsigned int slotFlags, int behaviorType, int objectID, const TIDString& boneName, const TVector& vector, float roll) // FUNCTION: SHH 0x10ddf510 // FUNCTION: SHH360 0x82af5520
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->AddBehavior(tweenFrames * (1.0f / 60.0f), interpolation, priority, slotFlags, TCamComGrapple::TBehaviorData(static_cast<TCamComGrapple::TBehaviorType>(behaviorType), objectID, boneName, vector, roll));
}


void char_script_BaseCharacter::GrappleCam_AddBehavior(float tweenFrames, TINTERPTYPE interpolation, int priority, unsigned int slotFlags, int behaviorType, int objectID, const TIDString& boneName, const TVector& vector, float roll, int behaviorType2, int objectID2, const TIDString& boneName2, const TVector& vector2, float roll2) // FUNCTION: SHH 0x10ddf5a0 // FUNCTION: SHH360 0x82af55f8
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->AddBehavior(tweenFrames * (1.0f / 60.0f), interpolation, priority, slotFlags, TCamComGrapple::TBehaviorData(static_cast<TCamComGrapple::TBehaviorType>(behaviorType), objectID, boneName, vector, roll), TCamComGrapple::TBehaviorData(static_cast<TCamComGrapple::TBehaviorType>(behaviorType2), objectID2, boneName2, vector2, roll2));
}


void char_script_BaseCharacter::GrappleCam_AddTranslateBehavior(float deltaX, float deltaY, float deltaZ, int tweenFrames, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10ddf650 // FUNCTION: SHH360 0x82af5700
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->AddTranslateBehavior(TVector(deltaX, deltaY, deltaZ), static_cast<float>(tweenFrames) * (1.0f / 60.0f), interpolation, priority, slotFlags);
}

void char_script_BaseCharacter::GrappleCam_AddTranslateToBehavior(const TAttachmentInfo& att, int tweenFrames, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10ddf6f0 // FUNCTION: SHH360 0x82af57e0
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->AddTranslateToBehavior(att.GetObjectID(), att.GetBoneName(), att.GetOffset(), static_cast<float>(tweenFrames) * (1.0f / 60.0f), interpolation, priority, slotFlags);
}

void char_script_BaseCharacter::GrappleCam_AddFocusToBehavior(const TAttachmentInfo& att, float roll, int tweenFrames, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10ddf7c0 // FUNCTION: SHH360 0x82af58b0
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->AddFocusToBehavior(att.GetObjectID(), att.GetBoneName(), att.GetOffset(), roll * RADIANS_PER_DEGREE, static_cast<float>(tweenFrames) * (1.0f / 60.0f), interpolation, priority, slotFlags);
}

void char_script_BaseCharacter::GrappleCam_AddTranslateToFocusToBehavior(const TAttachmentInfo& pos, const TAttachmentInfo& foc, float roll, int tweenFrames, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10ddf8a0 // FUNCTION: SHH360 0x82af5998
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->AddTranslateToFocusToBehavior(pos.GetObjectID(), pos.GetBoneName(), pos.GetOffset(), foc.GetObjectID(), foc.GetBoneName(), foc.GetOffset(), roll * RADIANS_PER_DEGREE, static_cast<float>(tweenFrames) * (1.0f / 60.0f), interpolation, priority, slotFlags);
}

void char_script_BaseCharacter::GrappleCam_AddRotateBehavior(float pitch, float yaw, float roll, int tweenFrames, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10ddf9d0 // FUNCTION: SHH360 0x82af5aa8
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->AddRotateBehavior(TVector(pitch * RADIANS_PER_DEGREE, yaw * RADIANS_PER_DEGREE, roll * RADIANS_PER_DEGREE), static_cast<float>(tweenFrames) * (1.0f / 60.0f), interpolation, priority, slotFlags);
}
void char_script_BaseCharacter::GrappleCam_ExecuteBestBehavior(bool sortByDistance, bool untriggerOnFail) // FUNCTION: SHH 0x10ddfa90 // FUNCTION: SHH360 0x82af5b98
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
	{
		if (!pCam->ExecuteBestBehavior(sortByDistance) && untriggerOnFail)
			GrappleCam_UnTrigger();
	}

}


void char_script_BaseCharacter::GrappleCam_Trigger() // FUNCTION: SHH 0x10ddfaf0 // FUNCTION: SHH360 0x82af2218
{
	ICameraControl* pCam = TGO::GetCameraManager()->FindDefaultCamera("Grapple");
	if (pCam)
		pCam->Trigger();
}


void char_script_BaseCharacter::GrappleCam_UnTrigger() // FUNCTION: SHH 0x10ddfb30 // FUNCTION: SHH360 0x82af2268
{
	ICameraControl* pCam = TGO::GetCameraManager()->FindDefaultCamera("Grapple");
	if (pCam) pCam->UnTrigger();
}
void char_script_BaseCharacter::GrappleCam_ClearBehaviors() // FUNCTION: SHH 0x10ddfb70 // FUNCTION: SHH360 0x82af5c38
{
	TCamComGrapple* pCam = rtti_cast<TCamComGrapple>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_GRAPPLE));
	if (pCam)
		pCam->ClearBehaviors();

}

bool char_script_BaseCharacter::IsCameraBlendingActive() // FUNCTION: SHH 0x10ddfbb0 // FUNCTION: SHH360 0x82af22b8
{
	return TGO::GetCameraManager()->m_blender.IsActive();
}

bool char_script_BaseCharacter::IsCameraInputLocked() // FUNCTION: SHH 0x10ddfbe0 // FUNCTION: SHH360 0x82af22e0
{
	return TGO::GetCameraManager()->IsCameraInputLocked();
}

void char_script_BaseCharacter::AlignedMeleeCam_Move(const TVector& offset, float seconds) // FUNCTION: SHH 0x10ddfc10 // FUNCTION: SHH360 0x82af5cb8
{
	TCamComAlignedMelee* pCam = rtti_cast<TCamComAlignedMelee>(TGO::GetCameraManager()->GetPrimaryCamera()->FindComponent(CAMERA_COMPONENT_ALIGNED_MELEE));
	if (pCam)
		pCam->Move(offset, seconds);

}





void char_script_BaseCharacter::Hud_TriggerStrugglePrompt(int buttonType) // FUNCTION: SHH 0x10ddfc60 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2308
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->StrugglePrompt_Activate(buttonType);
}

void char_script_BaseCharacter::Hud_UntriggerStrugglePrompt() // FUNCTION: SHH 0x10ddfc90 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2340
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->StrugglePrompt_Deactivate();
}

void char_script_BaseCharacter::Hud_TriggerTextMessage(TIDString textTag, float timeToDisplay) // FUNCTION: SHH 0x10ddfcb0 // Verify the queued message arguments and string lifetimes. // FUNCTION: SHH360 0x82af2368
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(textTag, TIDStringLiteral("White"), timeToDisplay, TML_Bottom, _UI::Justify_Center_Left_Aligned, false);
}

void char_script_BaseCharacter::Hud_UntriggerTextMessage(TIDString message) // FUNCTION: SHH 0x10ddfd70 // Verify parameter copy and destruction. // FUNCTION: SHH360 0x82af2410
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(message);
}

void char_script_BaseCharacter::Hud_TriggerDeathScreen() // FUNCTION: SHH 0x10ddfde0 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2470
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Death_TriggerScreen();
}

void char_script_BaseCharacter::Hud_UntriggerDeathScreen() // FUNCTION: SHH 0x10ddfe00 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2498
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Death_UnTriggerScreen();
}

void char_script_BaseCharacter::Hud_DisableCombatWheel(bool bDisable) // FUNCTION: SHH 0x10ddfe20 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af24c0
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_DisableWheel(bDisable);
}

void char_script_BaseCharacter::Hud_DisableInventoryWheel(bool bDisable) // FUNCTION: SHH 0x10ddfe50 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af24f8
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_DisableWheel(bDisable);
}

void char_script_BaseCharacter::Hud_IncreaseMaxHealth() // FUNCTION: SHH 0x10ddfe80 // FUNCTION: SHH360 0x82af32b0
{
	TVariableDefinition variableDef;

	if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("MaxHealthIncreasesFound"), variableDef))
	{
		variableDef.m_nValue++;
		TVariableSystem::GetInstance()->UpdateGlobalVariable(variableDef);
	}

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HealthBar_IncreaseMax();
}

void char_script_BaseCharacter::IncreaseMaxHealthPickedUp() // FUNCTION: SHH 0x10ddff60 // FUNCTION: SHH360 0x82af33a8
{
	TVariableDefinition variableDef;

	if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("MaxHealthPickedUp"), variableDef))
	{
		variableDef.m_nValue++;
		TVariableSystem::GetInstance()->UpdateGlobalVariable(variableDef);
		if (variableDef.m_nValue == 8)
			SetAchievement(32);
	}
}

void char_script_BaseCharacter::IncreasePicturePickups() // FUNCTION: SHH 0x10de0040 // FUNCTION: SHH360 0x82af34c0
{
	TVariableDefinition variableDef;

	if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("MaxDrawingsPickedUp"), variableDef))
	{
		variableDef.m_nValue++;
		TVariableSystem::GetInstance()->UpdateGlobalVariable(variableDef);
		if (variableDef.m_nValue == 18)
			SetAchievement(40);
	}
}

void char_script_BaseCharacter::Hud_ActivateHealthBar(float time) // FUNCTION: SHH 0x10de0120 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2530
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HealthBar_Activate(time);
}

void char_script_BaseCharacter::Hud_DeactivateHealthBar() // FUNCTION: SHH 0x10de0150 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2568
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->HealthBar_Deactivate();
}

void char_script_BaseCharacter::Hud_ActivateFlashlightBar() // FUNCTION: SHH 0x10de0170 // FUNCTION: SHH360 0x82af2590
{
}

















bool char_script_BaseCharacter::Hud_IsStrugglePromptActive() // FUNCTION: SHH 0x10de0230 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af25f0
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->StrugglePrompt_IsActive();
}

bool char_script_BaseCharacter::Hud_IsCombatWheelActive() // FUNCTION: SHH 0x10de0250 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2618
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_IsActive();
}

bool char_script_BaseCharacter::Hud_IsCombatWheelDisabled() // FUNCTION: SHH 0x10de0270 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2640
{
	return static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->CombatWheel_IsDisabled();
}

bool char_script_BaseCharacter::Hud_IsPrecisionCameraVerticallyInverted() // FUNCTION: SHH 0x10de0290 // Awaiting comparison of the global parameter lookup. // FUNCTION: SHH360 0x82af2668
{
	return IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert;
}

bool char_script_BaseCharacter::Hud_IsPlayerInTextMessage() // FUNCTION: SHH 0x10de02b0 // FUNCTION: SHH360 0x82af2680
{
	return ISilentHillTextMessageBound::GetCurrentBound() != 0;
}

bool char_script_BaseCharacter::ConsoleAddVariable(const char* const name, int* varRef, const char* const description) // FUNCTION: SHH 0x10de02d0 // FUNCTION: SHH360 0x82af2698
{
	return IStandard->base.pIF->lpConsole->Variables().AddVariable(name, varRef, description, 0, true, INT_MIN + 2, INT_MAX);
}






bool char_script_BaseCharacter::Swarm_AreAttachmentPointsAvailable() // FUNCTION: SHH 0x10de0330 // FUNCTION: SHH360 0x82af2710
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->AreAttachmentPointsAvailable();
}



bool char_script_BaseCharacter::Swarm_IsAnyAttachmentPointOccupied() // FUNCTION: SHH 0x10de0360 // FUNCTION: SHH360 0x82af2738
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->IsAnyAttachmentPointOccupied();
}


bool char_script_BaseCharacter::Swarm_IsAnyAttachmentPointClaimed() // FUNCTION: SHH 0x10de0390 // FUNCTION: SHH360 0x82af2760
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->IsAnyAttachmentPointClaimed();
}


int char_script_BaseCharacter::Swarm_GetNextAvailableAttachment(int startFrom) // FUNCTION: SHH 0x10de03c0 // FUNCTION: SHH360 0x82af2788
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->GetNextAttachment(true, startFrom);
}


int char_script_BaseCharacter::Swarm_GetNextOccupiedAttachment(int startFrom) // FUNCTION: SHH 0x10de03f0 // FUNCTION: SHH360 0x82af27c8
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->GetNextAttachment(false, startFrom);
}



bool char_script_BaseCharacter::Swarm_StartFlyingToAttachment(int attachmentID, float travelTime) // FUNCTION: SHH 0x10de0420 // FUNCTION: SHH360 0x82af2808
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->StartFlyingToAttachment(attachmentID, travelTime);
}


void char_script_BaseCharacter::Swarm_StartFlyingToCharacter(int targetID, const TVector& offset, float speed) // FUNCTION: SHH 0x10de0460 // FUNCTION: SHH360 0x82af2850
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->StartFlyingToCharacter(targetID, offset, speed);
}


void char_script_BaseCharacter::Swarm_StopFlying() // FUNCTION: SHH 0x10de04a0 // FUNCTION: SHH360 0x82af28a8
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->StopFlying();
}



void char_script_BaseCharacter::Swarm_RegisterAttachment(const char* pBoneName, float priority, short attachSeq, const char* detachSeq) // FUNCTION: SHH 0x10de04d0 // FUNCTION: SHH360 0x82af28d0
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->RegisterAttachment(pBoneName, priority, attachSeq, detachSeq);
}


void char_script_BaseCharacter::Swarm_AllAttachmentsRegistered() // FUNCTION: SHH 0x10de0510 // FUNCTION: SHH360 0x82af2918
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->AllAttachmentsRegistered();
}



float char_script_BaseCharacter::Swarm_HowMuchFlightIsComplete() // FUNCTION: SHH 0x10de0540 // FUNCTION: SHH360 0x82af2940
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->HowMuchFlightIsComplete();
}


float char_script_BaseCharacter::Swarm_GetDistanceSqFromPlayer() // FUNCTION: SHH 0x10de0570 // FUNCTION: SHH360 0x82af2968
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->GetDistanceSqFromPlayer();
}


void char_script_BaseCharacter::Swarm_SetFlightSpeed(float speed0to1) // FUNCTION: SHH 0x10de05a0 // FUNCTION: SHH360 0x82af2990
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetFlightSpeed(speed0to1);
}


void char_script_BaseCharacter::Swarm_MakeFacingBlendTargetTheAttachment() // FUNCTION: SHH 0x10de05d0 // FUNCTION: SHH360 0x82af29c8
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetBlendToAttachment(true);
}


void char_script_BaseCharacter::Swarm_MakeFacingBlendTargetTheGround() // FUNCTION: SHH 0x10de0600 // FUNCTION: SHH360 0x82af29f8
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetBlendToAttachment(false);
}


void char_script_BaseCharacter::Swarm_SetFacingBlendTarget(float blend0to1) // FUNCTION: SHH 0x10de0630 // FUNCTION: SHH360 0x82af2a28
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetBlendAmount(blend0to1);
}

bool char_script_BaseCharacter::Swarm_AttachToAttachmentPoint() // FUNCTION: SHH 0x10de0660 // FUNCTION: SHH360 0x82af5d58
{
	ICharacterSilentHill* pSHVChar = static_cast<ICharacterSilentHill*>(m_owner);
	if (pSHVChar->GetSwarmAttachmentManager()->Attach())
	{
		TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(m_owner->m_pPhysicsControl);
		if (pPhys)
		{
			if (TGO::GetObject(pPhys->GetTargetObjId(), false) == TGO::GetPlayer())
			{
				IAlex* Alex = rtti_cast<IAlex>(TGO::GetPlayer());
				Alex->m_LightFlashlight.ExcludeLightsFromCharacter(pSHVChar);
			}
			return true;
		}
	}
	return false;
}







bool char_script_BaseCharacter::Swarm_MidairCollision() // FUNCTION: SHH 0x10de0700 // FUNCTION: SHH360 0x82af2a60
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->MidairCollision();
}


void char_script_BaseCharacter::Swarm_SetStartTangentOffset(float x, float y, float z, float blendTimeInSecs) // FUNCTION: SHH 0x10de0730 // FUNCTION: SHH360 0x82af35d8
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetTangentOffset(true, TVector(x, y, z), blendTimeInSecs);
}


void char_script_BaseCharacter::Swarm_SetEndTangentOffset(float x, float y, float z, float blendTimeInSecs) // FUNCTION: SHH 0x10de0790 // FUNCTION: SHH360 0x82af3630
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetTangentOffset(false, TVector(x, y, z), blendTimeInSecs);
}


void char_script_BaseCharacter::Swarm_SetStartOffset(float x, float y, float z, float blendTimeInSecs) // FUNCTION: SHH 0x10de07f0 // FUNCTION: SHH360 0x82af3688
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetOffset(true, TVector(x, y, z), blendTimeInSecs);
}


void char_script_BaseCharacter::Swarm_SetEndOffset(float x, float y, float z, float blendTimeInSecs) // FUNCTION: SHH 0x10de0850 // FUNCTION: SHH360 0x82af36e0
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	pCharacter->GetSwarmAttachmentManager()->SetOffset(false, TVector(x, y, z), blendTimeInSecs);
}

void char_script_BaseCharacter::Swarm_DetachBugOnAttachment(int attachmentID) // FUNCTION: SHH 0x10de08b0 // FUNCTION: SHH360 0x82af5df8
{


	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	ICharacterSilentHill* pSHVChar = rtti_cast<ICharacterSilentHill>(TGO::GetObject(pAlex->GetSwarmAttachmentManager()->GetBugOnAttachment(attachmentID), false));

	if (pSHVChar)
	{
		pAlex->m_LightFlashlight.RemoveLightExclusionsFromCharacter(pSHVChar);
	}

	pAlex->GetSwarmAttachmentManager()->DetachBugOnAttachment(attachmentID);

}

bool char_script_BaseCharacter::Swarm_AmIAttached() // FUNCTION: SHH 0x10de0930 // FUNCTION: SHH360 0x82af5ed0
{
	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(m_owner->m_pPhysicsControl);
	if (!pPhys)
		return false;
	return pPhys->IsAttached();
}



void char_script_BaseCharacter::Swarm_ClaimOrUnClaimBone(bool claim, int attachID, int optionalSwarm) // FUNCTION: SHH 0x10de0970 // FUNCTION: SHH360 0x82af5f58
{

	ICharacterSilentHill* pSHVChar = 0;

	if (optionalSwarm > 0)
	{
		pSHVChar = rtti_cast<ICharacterSilentHill>(TGO::GetObject(optionalSwarm, false));
#ifdef _XBOX // Keep the assertion on its recorded line in each build.
		ASSERT(pSHVChar);
#else



		ASSERT(pSHVChar);
#endif
	}
	else
		pSHVChar = static_cast<ICharacterSilentHill*>(m_owner);
	if (pSHVChar)
		pSHVChar->GetSwarmAttachmentManager()->ClaimOrUnClaimBone(claim, attachID);
}
bool char_script_BaseCharacter::Swarm_DetachMyself() // FUNCTION: SHH 0x10de0a00 // FUNCTION: SHH360 0x82af2a88
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	TSwarmAttachmentManager* pAttachmentManager = pCharacter->GetSwarmAttachmentManager();
	return pAttachmentManager->DetachMyself();
}

bool char_script_BaseCharacter::Swarm_CanSeeAttachmentPoint(int attachmentID) // FUNCTION: SHH 0x10de0a30 // FUNCTION: SHH360 0x82af2ab8
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->CanSeeAttachmentPoint(attachmentID);
}


const char* char_script_BaseCharacter::Swarm_GetDetachSequence(int attachmentID) // FUNCTION: SHH 0x10de0a60 // FUNCTION: SHH360 0x82af2af0
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->GetDetachSequence(attachmentID);
}


short char_script_BaseCharacter::Swarm_GetAttachSequence(int attachmentID) // FUNCTION: SHH 0x10de0a90 // FUNCTION: SHH360 0x82af2b28
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->GetAttachSequence(attachmentID);
}


int char_script_BaseCharacter::Swarm_WhatAmIAttachedTo() // FUNCTION: SHH 0x10de0ac0 // FUNCTION: SHH360 0x82af2b60
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->GetFlyingToBone();
}


int char_script_BaseCharacter::Swarm_GetBugOnAttachment(int attachmentID) // FUNCTION: SHH 0x10de0af0 // FUNCTION: SHH360 0x82af2b88
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->GetBugOnAttachment(attachmentID);
}


bool char_script_BaseCharacter::Swarm_IsBugOnAttachment(int attachmentID) // FUNCTION: SHH 0x10de0b20 // FUNCTION: SHH360 0x82af2bc0
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->IsBugOnAttachment(attachmentID);
}


bool char_script_BaseCharacter::Swarm_IsCharacterAttached(int character) // FUNCTION: SHH 0x10de0b50 // FUNCTION: SHH360 0x82af2bf8
{
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	return pCharacter->GetSwarmAttachmentManager()->IsCharacterAttached(character);
}


void char_script_BaseCharacter::Swarm_HurtPlayer(int damage) // FUNCTION: SHH 0x10de0b80 // FUNCTION: SHH360 0x82af2c30
{
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer)
	{
		TGDamage playerDamage;
		playerDamage.damage = static_cast<float>(damage);
		TGO::Object_Damage(pPlayer, playerDamage);
	}
}





bool char_script_BaseCharacter::InvestigationTransitionRequested() // FUNCTION: SHH 0x10de0bd0 // FUNCTION: SHH360 0x82af5fe8
{
	int seq_idx = -1; // Original quirk: the transition query leaves this sequence index unused.

	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
		{
			return pInvestigation->IsSequenceTransitionRequested();

		}
	}
	return false;
}





int char_script_BaseCharacter::InvestigationGetSequenceIdx() // FUNCTION: SHH 0x10de0c30 // FUNCTION: SHH360 0x82af6080
{
	int sequenceIdx = -1;

	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
		{
			sequenceIdx = pInvestigation->GetSequenceIndex(pInvestigation->CurrentIndex());
			return sequenceIdx;

		}
	}
	return sequenceIdx;
}








































bool char_script_BaseCharacter::InvestigationInvitationActive() // FUNCTION: SHH 0x10de0ca0 // FUNCTION: SHH360 0x82af6118
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			return pInvestigation->InvitationActive();

	}
	return false;
}




bool char_script_BaseCharacter::InvestigationNotActive() // FUNCTION: SHH 0x10de0cf0 // FUNCTION: SHH360 0x82af61b0
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			return pInvestigation->InvitingOrOff();

	}
	return true;
}




void char_script_BaseCharacter::InvestigationInterrupted() // FUNCTION: SHH 0x10de0d40 // FUNCTION: SHH360 0x82af6280
{
	IAlex* pAlex = rtti_cast<IAlex>(m_owner);

	if (pAlex)
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->SystemInput_Interrupt();
	}
}




void char_script_BaseCharacter::InvestigationAction() // FUNCTION: SHH 0x10de0d80 // FUNCTION: SHH360 0x82af62f8
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->PlayerInput_Action();
	}
}




void char_script_BaseCharacter::InvestigationAction2() // FUNCTION: SHH 0x10de0dc0 // FUNCTION: SHH360 0x82af6370
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->PlayerInput_Action2();
	}
}




void char_script_BaseCharacter::InvestigationBack() // FUNCTION: SHH 0x10de0e00 // FUNCTION: SHH360 0x82af63e8
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->PlayerInput_Back();
	}
}




void char_script_BaseCharacter::InvestigationInput(unsigned int BitPackedStickControls, unsigned int BitPackedDPadControls) // FUNCTION: SHH 0x10de0e40 // FUNCTION: SHH360 0x82af6460
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
		{
			TDualUlongMessage PackControlInputMsg(SCRIPT_MESSAGE_INVESTIGATION_EVENT_INPUT, BitPackedStickControls, BitPackedDPadControls);
			pInvestigation->ReceiveMessage(SCRIPT_MESSAGE_INVESTIGATION_EVENT_INPUT, &PackControlInputMsg);
		}
	}
}




bool char_script_BaseCharacter::InvestigationGrabInitiated() // FUNCTION: SHH 0x10de0eb0 // FUNCTION: SHH360 0x82af64f8
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			return pInvestigation->IsGrabInitiated();

	}
	return false;
}




bool char_script_BaseCharacter::InvestigationGrabDone() // FUNCTION: SHH 0x10de0f00 // FUNCTION: SHH360 0x82af6588
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			return pInvestigation->IsGrabDone();

	}
	return false;
}




bool char_script_BaseCharacter::InvestigationSwipeInitiated() // FUNCTION: SHH 0x10de0f50 // FUNCTION: SHH360 0x82af6618
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			return pInvestigation->IsSwipeInitiated();

	}
	return false;
}




bool char_script_BaseCharacter::InvestigationOverTargetObject() // FUNCTION: SHH 0x10de0fa0 // FUNCTION: SHH360 0x82af66a8
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			return pInvestigation->IsOverInteractionTarget();

	}
	return false;
}




void char_script_BaseCharacter::Investigation_PerformAction(bool bPerformAction) // FUNCTION: SHH 0x10de1030 // FUNCTION: SHH360 0x82af6768
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->SetPerformAction(bPerformAction);
	}
}





void char_script_BaseCharacter::SendMessageToInvestigation(int MessageId, TScriptMessage* pMessage) // FUNCTION: SHH 0x10de1080 // FUNCTION: SHH360 0x82af67f0
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->ReceiveMessage(MessageId, pMessage);
	}
}




void char_script_BaseCharacter::Investigation_SetActionDelay(float actionDelay) // FUNCTION: SHH 0x10de10e0 // FUNCTION: SHH360 0x82af6870
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->SetActionDelay(actionDelay);
	}
}




void char_script_BaseCharacter::Investigation_SetExitDelay(float exitDelay) // FUNCTION: SHH 0x10de1130 // FUNCTION: SHH360 0x82af68f8
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
			pInvestigation->SetExitDelay(exitDelay);
	}
}




void char_script_BaseCharacter::Investigation_GhostAllPlaceItems() // FUNCTION: SHH 0x10de1180 // FUNCTION: SHH360 0x82af6980
{
	if (IAlex* pAlex = rtti_cast<IAlex>(m_owner))
	{
		IInvestigation* pInvestigation = pAlex->GetInvestigationBound();
		if (pInvestigation)
		{
			pInvestigation->GhostAllPlacedItems();
		}
	}
}



float char_script_BaseCharacter::GetRotationAnimAmountComplete(float targetRotation) // FUNCTION: SHH 0x10de11c0 // FUNCTION: SHH360 0x82af69f8
{
	float targetRad = targetRotation * 0.0174532925f;
#ifdef _XBOX
	ICharacter* pBossChar = rtti_cast<ICharacter>(m_owner);
	ASSERT(pBossChar);
	if (!pBossChar)
		return 0.0f;
#else
	ICharacter* pBossChar = rtti_cast<ICharacter>(m_owner);
	ASSERT(pBossChar);
	if (!pBossChar)
		return 0.0f;
#endif

	TMatrix4 mtx1(true);
	TMatrix4 mtx2(true);
	float animTime = pBossChar->m_pMesh->GetAnimationTime(0);
	TVector origin(TVector::ZERO);
	TQuat curQuat(true);
	TQuat startQuat(true);
	TResource<HavokAnimationAPI::THavokAnimData> animRes = pBossChar->m_pMesh->GetAnimation(0);
	if (animRes.IsPtrValid())
	{
		TAnimationAPI::Skel_GetOriginTRForAnimInModelSpace(animRes, animTime, origin, curQuat);
		TAnimationAPI::Skel_GetOriginTRForAnimInModelSpace(animRes, 0.0f, origin, startQuat);
	}
	else
		return 0.0f;

	float delta = 0.0f;
	TRotation curRot(curQuat);
	TRotation startRot(startQuat);
#ifdef _XBOX
	delta = curRot.angle - startRot.angle;
	float ratio = MAbs(delta) / targetRotation;
#else
	delta = (double)curRot.angle - (double)startRot.angle;
	float ratio = MAbs(delta) / (double)targetRotation;
#endif
	return ratio;
}




void char_script_BaseCharacter::EnableFootLeveling(bool enable) // FUNCTION: SHH 0x10de14a0 // FUNCTION: SHH360 0x82af3738
{
#ifdef _XBOX // Keep the assertion on its recorded line in each build.
	ASSERT(m_owner->IsTypeOf( ICharacterSilentHill::GetRTTI() ));
#else



	ASSERT(m_owner->IsTypeOf( ICharacterSilentHill::GetRTTI() ));
#endif
	ICharacterSilentHill* pCharacter = static_cast<ICharacterSilentHill*>(m_owner);
	if (pCharacter->m_pFootIK)
		pCharacter->m_pFootIK->m_footIKData.m_footPlacementOn = enable;
}
void char_script_BaseCharacter::BloodBoss_TriggerCine(int iCine) // FUNCTION: SHH 0x10de1540 // FUNCTION: SHH360 0x82af6bb0
{
	IBloodBoss* pBloodBoss = rtti_cast<IBloodBoss>(m_owner);
	if (iCine == 1)
	{
		if (pBloodBoss && pBloodBoss->m_pTriggerCine1)
			pBloodBoss->SendTrigger(pBloodBoss->m_pTriggerCine1, false);
	}
	else if (iCine == 2)
	{
		if (pBloodBoss && pBloodBoss->m_pTriggerCine2)
			pBloodBoss->SendTrigger(pBloodBoss->m_pTriggerCine2, false);
	}

}

void char_script_BaseCharacter::Asphyxia_TriggerCine() // FUNCTION: SHH 0x10de1600 // FUNCTION: SHH360 0x82af6c90
{
	IAsphyxia* pAsphyxia = IAsphyxia::GetAsphyxia();
	if (pAsphyxia && pAsphyxia->m_pTriggerCine)
		pAsphyxia->SendTrigger(pAsphyxia->m_pTriggerCine, false);
}

void char_script_BaseCharacter::Amnion_TriggerCine() // FUNCTION: SHH 0x10de1660 // FUNCTION: SHH360 0x82af6cf8
{
	IAmnion* pAmnion = rtti_cast<IAmnion>(m_owner);
	if (pAmnion && pAmnion->m_pTriggerCine1)
		pAmnion->SendTrigger(pAmnion->m_pTriggerCine1, false);
}

bool char_script_BaseCharacter::Swarm_IsTargetSequenceAppropriateForReaction(int target) // FUNCTION: SHH 0x10de16d0 // FUNCTION: SHH360 0x82af8170
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));

	if (pTarget)
	{
		TBitField<96> categories(_sqcat_idle, _sqcat_walk);
		return DoCategoryCheck(pTarget, categories, 0);
	}
	return false;
}








void char_script_BaseCharacter::SetAchievement(unsigned int nAchievementId) // FUNCTION: SHH 0x10de1740 // FUNCTION: SHH360 0x82af2cb8
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RegisterAchievement(nAchievementId);
}


void char_script_BaseCharacter::SetRichPresence(unsigned int nPresenceId, unsigned int nLocationId) // FUNCTION: SHH 0x10de1780 // FUNCTION: SHH360 0x82af2cd8
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RichPresence(nPresenceId, nLocationId, false);
}











































































































































































































































































































































// FUNCTION: SHH 0x10de4fd0 ??$_Insertion_sort@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af8ba8
























// FUNCTION: SHH 0x10de5480 ??$_Med3@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af3c38











// FUNCTION: SHH 0x10de5200 ??$_Median@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af6d90
















// FUNCTION: SHH 0x10de4570 ??$_Unguarded_partition@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YA?AU?$pair@PAUTGTargetProspect@@PAU1@@0@PAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af8228


























































// FUNCTION: SHH 0x10de43e0 ??$_Sort@PAUTGTargetProspect@@HUTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0HUTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af9418

struct TRTTI;

namespace scripting { struct TScriptCharacter; }

// FUNCTION: SHH 0x10de3840 ?Add@?$TArray@PAUTScriptCharacter@scripting@@@@QAEHABQAUTScriptCharacter@scripting@@@Z
// FUNCTION: SHH 0x10de3e80 ?Expand@?$TArray@PAUTScriptCharacter@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x10de3f20 ?MoveToNewBuffer@?$TArray@PAUTScriptCharacter@scripting@@@@AAEXXZ

template int TArray<scripting::TScriptCharacter*>::Add(scripting::TScriptCharacter* const&);
template void TArray<scripting::TScriptCharacter*>::Expand(int);
template void TArray<scripting::TScriptCharacter*>::MoveToNewBuffer();

// FUNCTION: SHH 0x10de3bd0 ??$rtti_cast@UTCamComGrapple@@@@YAPAUTCamComGrapple@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82af3a78
template TCamComGrapple* rtti_cast<TCamComGrapple>(TRTTI*);
// FUNCTION: SHH 0x10de3c40 ??$rtti_cast@UTCamComAlignedMelee@@@@YAPAUTCamComAlignedMelee@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82af3ae8
template TCamComAlignedMelee* rtti_cast<TCamComAlignedMelee>(TRTTI*);


void char_script_BaseCharacter::Hud_DeactivateFlashlightBar() // FUNCTION: SHH 0x10de0180 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af2598
{
}
void char_script_BaseCharacter::Hud_UpdateFlashlightPercentage(float percent) // FUNCTION: SHH 0x10de0190 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af25a0
{
}
void char_script_BaseCharacter::Hud_SetLoadingScreenTip(const char* loadingScreenTip) // FUNCTION: SHH 0x10de01a0 // Pending comparison with the retail body. // FUNCTION: SHH360 0x82af25a8
{
	IStandard->base.pIF->pStaticParams->strLoadingScreenTip = TString(loadingScreenTip);
}
void char_script_BaseCharacter::Hud_TurnOffAmmoCountInstantly() // FUNCTION: SHH 0x10de0210 // Verify the PC-only HUD wrapper.
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->AmmoCount_TurnOffInstantly();
}







// FUNCTION: SHH 0x10de3810 ??_ETRndVisualHint_MotionBlurNudge@@UAEPAXI@Z // FUNCTION: SHH360 0x82af0558
template IElle* rtti_cast<IElle>(TRTTI*); // FUNCTION: SHH 0x10de39a0 // FUNCTION: SHH360 0x82af3848
template INeedler* rtti_cast<INeedler>(TRTTI*); // FUNCTION: SHH 0x10de3a10 // FUNCTION: SHH360 0x82af38b8
template IOrder* rtti_cast<IOrder>(TRTTI*); // FUNCTION: SHH 0x10de3a80 // FUNCTION: SHH360 0x82af3928
template ISepulcher* rtti_cast<ISepulcher>(TRTTI*); // FUNCTION: SHH 0x10de3af0 // FUNCTION: SHH360 0x82af3998
template TWeaponComponentAmmo* rtti_cast<TWeaponComponentAmmo>(TRTTI*); // FUNCTION: SHH 0x10de3b60 // FUNCTION: SHH360 0x82af3a08
template IBloodBoss* rtti_cast<IBloodBoss>(TRTTI*); // FUNCTION: SHH 0x10de3cb0 // FUNCTION: SHH360 0x82af3b58
template IAmnion* rtti_cast<IAmnion>(TRTTI*); // FUNCTION: SHH 0x10de3d20 // FUNCTION: SHH360 0x82af3bc8
// FUNCTION: SHH 0x10de3d90 ?At@?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@QAEAAUTRule_WeaponLayerRule@TCharScript_Navigation@@H@Z // Verify the weapon-layer array instance. // FUNCTION: SHH360 0x82af2cf8
template TCharScript_Navigation::TRule_WeaponLayerRule& TArray<TCharScript_Navigation::TRule_WeaponLayerRule>::At(int);
// FUNCTION: SHH 0x10de3fd0 ??$SortProspects@UTSortProspectsStalkStateSHV@@@TTargetFinder@@IAEXAAU?$TArray@UTGTargetProspect@@@@AAUTSortProspectsStalkStateSHV@@@Z // FUNCTION: SHH360 0x82af9570
template void TTargetFinder::SortProspects<TSortProspectsStalkStateSHV>(TArray<TGTargetProspect>&, TSortProspectsStalkStateSHV&);
// FUNCTION: SHH 0x10de4ed0 ??$make_heap@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af8b80
// FUNCTION: SHH 0x10de5340 ??$_Sort_heap@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af8ca0
// FUNCTION: SHH 0x10de56f0 ??$_Adjust_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af3df0
// FUNCTION: SHH 0x10de5890 ??$_Push_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalkStateSHV@@@Z // Template emission or compiler-generated body remains to be verified. // FUNCTION: SHH360 0x82af2d80

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x82af0318 ?Set_SightRadius@TAIAttributes@@QAAXM@Z
// FUNCTION: SHH360 0x82af0320 ?Set_HearingRadius@TAIAttributes@@QAAXM@Z
// FUNCTION: SHH360 0x82af0328 ?GetHomingTarget@TTargetHomer@@QBAHXZ
// FUNCTION: SHH360 0x82af0330 ?Block@TTC_BlockAllTargeting@@QAAXXZ
// FUNCTION: SHH360 0x82af0340 ?Unblock@TTC_BlockAllTargeting@@QAAXXZ
// FUNCTION: SHH360 0x82af0350 ?GetController_BlockAllTargeting@TCharacterHeadTracker@@QAAAAUTTC_BlockAllTargeting@@XZ
// FUNCTION: SHH360 0x82af0360 ?GetProjectorLight@TFlashlight@@QAAPAUTRndProjectorLight@@XZ
// FUNCTION: SHH360 0x82af0368 ?GetInvestigationBound@IAlex@@QAAPAUIInvestigation@@XZ
// FUNCTION: SHH360 0x82af0370 ?GetAsphyxia@IAsphyxia@@SAPAU1@XZ
// FUNCTION: SHH360 0x82af0380 ?IsCameraInputLocked@ICameraControlManager@@QBA_NXZ
// FUNCTION: SHH360 0x82af0388 ?CurrentIndex@IInvestigation@@QBAHXZ
// FUNCTION: SHH360 0x82af0390 ?IsSequenceTransitionRequested@IInvestigation@@QAA_NXZ
// FUNCTION: SHH360 0x82af03a8 ?IsOverInteractionTarget@IInvestigation@@QAA_NXZ
// FUNCTION: SHH360 0x82af03e8 ?GetRetreatDir@TAIStateFeralStalk@@QAAABUTVector@@XZ
// FUNCTION: SHH360 0x82af03f0 ?IsRetreatEnabled@TAIStateFeralStalk@@QBA_NXZ
// FUNCTION: SHH360 0x82af03f8 ?EnableRetreat@TAIStateFeralStalk@@QAAX_N@Z
// FUNCTION: SHH360 0x82af0400 ?Init@TRndVisualHint_MotionBlurNudge@@AAAXABUTVector@@@Z
// FUNCTION: SHH360 0x82af0428 ??0TRndVisualHint_MotionBlurNudge@@QAA@ABUTVector@@@Z
// FUNCTION: SHH360 0x82af0468 ??0TRndVisualHint_MotionBlurNudge@@QAA@PAU0@@Z
// FUNCTION: SHH360 0x82af04a8 ??1TRndVisualHint_MotionBlurNudge@@UAA@XZ
// FUNCTION: SHH360 0x82af04b8 ??2TRndVisualHint_MotionBlurNudge@@SAPAXI@Z
// FUNCTION: SHH360 0x82af04c0 ??3TRndVisualHint_MotionBlurNudge@@SAXPAX@Z
// FUNCTION: SHH360 0x82af0600 ?DetachMyself@TSwarmAttachmentManager@@QAA_NXZ
// FUNCTION: SHH360 0x82af0608 ?GetFlyingToBone@TSwarmAttachmentManager@@QBAHXZ
// FUNCTION: SHH360 0x82af0610 ?IsAttached@TCommit_FlyToTarget@@QBA_NXZ
// FUNCTION: SHH360 0x82af0618 ?GetTargetObjId@TCommit_FlyToTarget@@QAAHXZ
// FUNCTION: SHH360 0x82af0620 ??0TSortProspectsStalkStateSHV@@QAA@PAUICharacter@@@Z
// FUNCTION: SHH360 0x82af0628 ??RTSortProspectsStalkStateSHV@@QAA_NAAUTGTargetProspect@@0@Z
// FUNCTION: SHH360 0x82af0648 ??0TDualUlongMessage@@QAA@HII@Z
// FUNCTION: SHH360 0x82af37d0 ??A?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@QAAAAUTRule_WeaponLayerRule@TCharScript_Navigation@@H@Z
// FUNCTION: SHH360 0x82af3f08 ??$_Pop_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@00U1@UTSortProspectsStalkStateSHV@@PAH@Z
// FUNCTION: SHH360 0x82af6e50 ??$_Make_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@PAH0@Z
// FUNCTION: SHH360 0x82af6ed0 ??$_Pop_heap_0@PAUTGTargetProspect@@U1@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@0@Z
// FUNCTION: SHH360 0x82af8c80 ??$pop_heap@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z
// FUNCTION: SHH360 0x82af9410 ??$sort_heap@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z
// FUNCTION: SHH360 0x82af9540 ??$sort@PAUTGTargetProspect@@UTSortProspectsStalkStateSHV@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalkStateSHV@@@Z
// FUNCTION: SHH360 0x82af96a8 ??$SortProspects@UTSortProspectsStalkStateSHV@@@TTargetFinder@@QAAXIAAUTSortProspectsStalkStateSHV@@@Z
// FUNCTION: SHH360 0x82af96b8 ??$SortCharacters@UTSortProspectsStalkStateSHV@@@TTargetFinder@@QAAXAAUTSortProspectsStalkStateSHV@@@Z
// FUNCTION: SHH360 0x82af3030 ?GetRTTI@char_script_BaseCharacter@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82af37d8 ??$rtti_cast@Uchar_script_BaseCharacter@@@@YAPAUchar_script_BaseCharacter@@PAUTRTTI@@@Z

// FUNCTION: SHH360 0x832e0630 static ??__Fs_adamCollision@?5??Weapon_GetFirstHitTypeAccurate@char_script_BaseCharacter@@UAAHABUTVector@@0M@Z@YAXXZ
