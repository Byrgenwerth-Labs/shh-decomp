#ifndef SHV_ORDERCHARACTER_H
#define SHV_ORDERCHARACTER_H

#include "SHV_HumanCharacter.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../../SrcCore/GCore/AIAttributes.h"

struct char_script_Order : public char_script_Human
{
	SCRIPT_RTTI_DECLARE(char_script_Order, char_script_Human) // FUNCTION: SHH 0x108fc250 // FUNCTION: SHH 0x108fc280 // FUNCTION: SHH 0x108fc300 // FUNCTION: SHH 0x108fc330 // FUNCTION: SHH360 0x82c8d2c8 // FUNCTION: SHH360 0x82c8d300 // FUNCTION: SHH360 0x82c8d390 // FUNCTION: SHH360 0x82c8d270 // FUNCTION: SHH360 0x82c8d260 // FUNCTION: SHH360 0x82c8d290
	typedef char_script_Human parent;
	char_script_Order(scripting::TScriptCharacterDef* scriptDef) : parent(scriptDef) {} // FUNCTION: SHH360 0x82c8d220
	virtual const char* GetScriptName() const { return "Order"; } // FUNCTION: SHH 0x108fc350 // FUNCTION: SHH360 0x82c8d280
	virtual void GetHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x108fc370 // FUNCTION: SHH360 0x82c8da20
	{
		names.Add("Order");
		names.Add("Human");
		names.Add("BaseCharacter");
		names.Add("base");
	}
	virtual void PreCache();
	virtual void SetupClassInfo();
	virtual void InitClassInfo();
	virtual void InitScript();
	virtual void InitInLevel();
	virtual void StartFX();
	virtual void StopFX();
	virtual void TickScript(float elapsed);
	virtual void ExecuteCommonMoves(float elapsed);
	virtual bool IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun);
	virtual void HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted);
	virtual bool CheckActionPreconditions(EAIActionType action, TAIBrain& Brain);
	virtual void DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel);
	virtual void HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel);
	virtual void AddStates();
	virtual void InitLocals();
	virtual void TickStateManager(float elapsed);
	virtual void UpdateVariables(float elapsed);
	virtual void ExecuteFirstScriptTick(float elapsed);
	virtual void ExecuteConditionalScripts(float elapsed);
	virtual bool Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData);
	static bool m_unDeadStripped;
};

#endif
