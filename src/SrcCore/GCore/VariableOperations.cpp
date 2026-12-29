#include "VariableOperations.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "VariableSystem.h"
#include <limits.h>
#include "StdAssert.h"


static const char* s_variableUpdateActionNames[] =
{
	"Set", "Increment", "Decrement", "Multiply", "Divide", 0
};

static const char* s_variableTestOpNames[] =
{
	"Greater Than", "Less Than", "Equal To", "Not Equal To", 0
};






INSTANCE_IMPLEMENT(IVariableTest, IEntity) // FUNCTION: SHH 0x10253e30 // FUNCTION: SHH 0x10253e40 // FUNCTION: SHH 0x10253e50 // FUNCTION: SHH 0x10253e60 // FUNCTION: SHH 0x10253e70 // FUNCTION: SHH360 0x82347c90 // FUNCTION: SHH360 0x82347ca0 // FUNCTION: SHH360 0x82347cb0 // FUNCTION: SHH360 0x82347cb8 // FUNCTION: SHH360 0x82347cc8
INSTANCE_IMPLEMENT(IVariableUpdate, IEntity) // FUNCTION: SHH 0x10253eb0 // FUNCTION: SHH 0x10253ec0 // FUNCTION: SHH 0x10253ed0 // FUNCTION: SHH 0x10253ee0 // FUNCTION: SHH 0x10253ef0 // FUNCTION: SHH360 0x82347d00 // FUNCTION: SHH360 0x82347d10 // FUNCTION: SHH360 0x82347d20 // FUNCTION: SHH360 0x82347d28 // FUNCTION: SHH360 0x82347d38















TUpdateVariable::TUpdateVariable() // FUNCTION: SHH 0x10253f30 // FUNCTION: SHH360 0x82348358
{
	m_nTrait = 0;
}

TUpdateVariable::~TUpdateVariable() // FUNCTION: SHH 0x10253fa0 // FUNCTION: SHH360 0x82349518
{
	delete m_pData;
	m_pData = 0;
	m_nTrait = 0;
}











void IVariableUpdate::Prop_Serialize() // FUNCTION: SHH 0x10254060 // FUNCTION: SHH360 0x8234a6f8
{
	Parent::Prop_Serialize();
	m_varUpdate.Prop_Serialize(GetClassScriptDef());
}

void IVariableUpdate::Trigger() // FUNCTION: SHH 0x10254090 // FUNCTION: SHH360 0x82349580
{
	m_varUpdate.DoUpdate(0);
}


void IVariableUpdate::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x102540b0 // FUNCTION: SHH360 0x82349590
{
	Parent::SerializeProperties(aArchive);
	m_varUpdate.UpdateProps();
}




TUpdateVariableController::TUpdateVariableController(const TIDString& varName) // FUNCTION: SHH 0x102540e0 // FUNCTION: SHH360 0x823483e0
	: m_eUpdateAction(UPDATEACTION_Set), m_bValue(false), m_pSubject(0)
{ m_varNameTemp = varName;
}

void TUpdateVariableController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254170 // FUNCTION: SHH360 0x82349a68
{ TVariableDefinition varDef;
	if (!TVariableSystem::GetInstance()->GetVariableDefinition(m_varNameTemp, varDef))
	{
		return;
	}

	pScriptDef->Prop_AddDrp("Action", m_eUpdateAction, 0, s_variableUpdateActionNames, UPDATEACTION_COUNT);

	switch (varDef.m_eType)
	{
	case VARTYPE_Bool:
		pScriptDef->Prop_AddBool("Value", m_bValue, 0); break;
	case VARTYPE_Float:
		pScriptDef->Prop_AddFlt("Value", m_fValue, 0, -1e38f, 1e38f); break;
	case VARTYPE_Int:
		pScriptDef->Prop_AddInt("Value", m_nValue, 0, INT_MIN, INT_MAX); break;
	case VARTYPE_String:
		pScriptDef->Prop_AddStr("Value", m_sValue, 0); break;
	}

	if (!varDef.m_bGlobal)
	{
		pScriptDef->Prop_AddInstPtr("Subject", m_pSubject, 0);
	}
}


void TUpdateVariable::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254330 // FUNCTION: SHH360 0x82349fc8
{	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	pScriptDef->Prop_AddIDStr("___varUpdateHidden", m_varName, 2);

	pScriptDef->Prop_Controller_Begin_("Variable", reinterpret_cast<TControllerInterface<int, void>&>(*this), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TUpdateVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}


void TUpdateVariable::UpdateProps() // FUNCTION: SHH 0x10254470 // FUNCTION: SHH360 0x82348928
{
	unsigned int nTrait = GetTrait();
	if (nTrait > 0)
	{
		const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();
		const TVariableDefinition& pDef = dVariables[nTrait - 1];
		m_varName = pDef.m_name;
	}
}

void TUpdateVariableArray::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102544c0 // FUNCTION: SHH360 0x8234a1b0
{	pScriptDef->Prop_ControllerList_Begin_("Variable Effects", reinterpret_cast<TArray<TControllerInterface<int, void> >&>(*this), 256, 0, __FILE__, __LINE__);

	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TUpdateVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}


void TUpdateVariableArray::UpdateProps() // FUNCTION: SHH 0x102545e0 // FUNCTION: SHH360 0x82347da8
{
}
















void TUpdateVariable::DoUpdate(ICharacter* pOverrideSubject) // FUNCTION: SHH 0x102545f0 // FUNCTION: SHH360 0x82348988
{


	ASSERTMSG(FALSE, "IVariableUpdate does not work in FINAL! Switch to IVariableQuery.");

	TUpdateVariableController* pController = GetData();
	if (pController)
	{
		if (pOverrideSubject)
			pController->m_pSubject = pOverrideSubject;
		TVariableDefinition varDef;
		if (TVariableSystem::GetInstance()->GetVariableDefinition(m_varName, varDef))
		{
			if (!varDef.m_bGlobal)
			{
				if (!pController->m_pSubject)
				{












					ASSERTMSG(0, "Invalid ICharacter (subject) associated with UpdateVariable.");
					return;
				}
				if (!TVariableSystem::GetInstance()->GetCharacterVariable(pController->m_pSubject->GetID(), m_varName, varDef))
				{


					ASSERTMSG(0, TErrorString("Unable to retrieve character variable %s.", m_varName.ToCharPtr()));
					return;
				}
			}
			switch (pController->m_eUpdateAction)
			{
			case UPDATEACTION_Set:
				switch (varDef.m_eType)
				{
				case VARTYPE_Bool: varDef.m_bValue = pController->m_bValue; break;
				case VARTYPE_Float: varDef.m_fValue = pController->m_fValue; break;
				case VARTYPE_Int: varDef.m_nValue = pController->m_nValue; break;
				case VARTYPE_String: varDef.m_sValue = pController->m_sValue; break;
				}
				break;
			case UPDATEACTION_Increment:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue += pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue += pController->m_fValue; break;
				}
				break;
			case UPDATEACTION_Decrement:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue -= pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue -= pController->m_fValue; break;
				}
				break;
			case UPDATEACTION_Multiply:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue *= pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue *= pController->m_fValue; break;
				}
				break;
			case UPDATEACTION_Divide:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue /= pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue /= pController->m_fValue; break;
				}
				break;
			}
			if (!varDef.m_bGlobal && pController->m_pSubject)
				TVariableSystem::GetInstance()->UpdateCharacterVariable(pController->m_pSubject->GetID(), varDef);
			else
				TVariableSystem::GetInstance()->UpdateGlobalVariable(varDef);
		}
	}
}






























TTestVariable::TTestVariable() // FUNCTION: SHH 0x10254af0 // FUNCTION: SHH360 0x82348430
{
	m_nTrait = 0;
}

TTestVariable::~TTestVariable() // FUNCTION: SHH 0x10254b60 // FUNCTION: SHH360 0x82348480
{
}











void IVariableTest::Trigger() // FUNCTION: SHH 0x10254bb0 // FUNCTION: SHH360 0x823495f8
{
	m_varTest.DoTest(0);
}

void IVariableTest::Prop_Serialize() // FUNCTION: SHH 0x10254bd0 // FUNCTION: SHH360 0x8234a738
{
	Parent::Prop_Serialize();
	m_varTest.Prop_Serialize(GetClassScriptDef());
}

void IVariableTest::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10254c00 // FUNCTION: SHH360 0x82349608
{
	Parent::SerializeProperties(aArchive);
	m_varTest.UpdateProps();
}

void TTestVariable::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254c30 // FUNCTION: SHH360 0x8234a358
{	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	pScriptDef->Prop_AddIDStr("___varTestHidden", m_varName, 2);

	pScriptDef->Prop_Controller_Begin_("Variable", reinterpret_cast<TControllerInterface<int, void>&>(*this), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TTestVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}


void TTestVariable::UpdateProps() // FUNCTION: SHH 0x10254d80 // FUNCTION: SHH360 0x82348d20
{
	unsigned int nTrait = GetTrait();
	if (nTrait > 0)
	{
		const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();
		const TVariableDefinition& pDef = dVariables[nTrait - 1];
		m_varName = pDef.m_name;
	}
}

void TTestVariableArray::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254dd0 // FUNCTION: SHH360 0x8234a548
{	pScriptDef->Prop_ControllerList_Begin_("Variable Conditions", reinterpret_cast<TArray<TControllerInterface<int, void> >&>(*this), 256, 0, __FILE__, __LINE__);

	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TTestVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}


void TTestVariableArray::UpdateProps() // FUNCTION: SHH 0x10254ef0 // FUNCTION: SHH360 0x82347db0
{
}











TTestVariableController::TTestVariableController(const TIDString& varName) // FUNCTION: SHH 0x10254f00 // FUNCTION: SHH360 0x823484c0
	: m_eOp(TESTOP_EqualTo), m_bTestValue(false), m_pSubject(0)
{ m_varNameTemp = varName;
}

void TTestVariableController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254f90 // FUNCTION: SHH360 0x82349c30
{ TVariableDefinition varDef;
	if (!TVariableSystem::GetInstance()->GetVariableDefinition(m_varNameTemp, varDef))
	{
		return;
	}

	pScriptDef->Prop_AddDrp("Op", m_eOp, 0, s_variableTestOpNames, sizeof(s_variableTestOpNames) / sizeof(s_variableTestOpNames[0]) - 1);

	switch (varDef.m_eType)
	{
	case VARTYPE_Bool:
		pScriptDef->Prop_AddBool("Value", m_bTestValue, 0); break;
	case VARTYPE_Float:
		pScriptDef->Prop_AddFlt("Value", m_fTestValue, 0, -1e38f, 1e38f); break;
	case VARTYPE_Int:
		pScriptDef->Prop_AddInt("Value", m_nTestValue, 0, INT_MIN, INT_MAX); break;
	case VARTYPE_String:
		pScriptDef->Prop_AddStr("Value", m_sTestValue, 0); break;
	}

	if (!varDef.m_bGlobal)
	{
		pScriptDef->Prop_AddInstPtr("Subject", m_pSubject, 0);
	}
}












bool TTestVariable::DoTest(ICharacter* pOverrideSubject) // FUNCTION: SHH 0x10255150 // FUNCTION: SHH360 0x82348d80
{


	ASSERTMSG(FALSE, "IVariableUpdate does not work in FINAL! Switch to IVariableQuery.");



	TTestVariableController* pController = GetData();
	ASSERTMSG(pController, "No controller associated.");

	if (pController)
	{
		if (pOverrideSubject)
			pController->m_pSubject = pOverrideSubject;

		TVariableDefinition varDef;
		if (TVariableSystem::GetInstance()->GetVariableDefinition(m_varName, varDef))
		{
			if (!varDef.m_bGlobal)
			{
				if (!pController->m_pSubject)
				{


					ASSERTMSG(0, "Invalid ICharacter (subject) associated with TestVariable.");
					return false;
				}
				if (!TVariableSystem::GetInstance()->GetCharacterVariable(pController->m_pSubject->GetID(), m_varName, varDef))
				{

					ASSERTMSG(0, TErrorString("Unable to retrieve character variable %s.", m_varName.ToCharPtr()));
					return false;
				}
			}





			switch (pController->m_eOp)
			{


			case TESTOP_GreaterThan:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue >= pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue >= pController->m_fTestValue;
				}
				break;

			case TESTOP_LessThan:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue <= pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue <= pController->m_fTestValue;
				}
				break;

			case TESTOP_EqualTo:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue == pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue == pController->m_fTestValue;
				case VARTYPE_Bool:
					return varDef.m_bValue == pController->m_bTestValue;
				case VARTYPE_String:
					return StrICmp(*varDef.m_sValue, *pController->m_sTestValue) == 0;
				}
				break;

			case TESTOP_NotEqualTo:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue != pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue != pController->m_fTestValue;
				case VARTYPE_Bool:
					return varDef.m_bValue != pController->m_bTestValue;
				case VARTYPE_String:
					return StrICmp(*varDef.m_sValue, *pController->m_sTestValue) != 0;
				}
				break;
			}
		}
	}

	return false;
}

// FUNCTION: SHH 0x10256080 ??1TUpdateVariableController@@QAE@XZ // Emission depends on the controller destructor instantiation. // FUNCTION: SHH360 0x823483a8
// FUNCTION: SHH 0x102560f0 ??1TTestVariableController@@QAE@XZ // Emission depends on the controller destructor instantiation. // FUNCTION: SHH360 0x82348488
// FUNCTION: SHH 0x10256170 ??1?$IInstancePtr@UICharacter@@@@QAE@XZ // FUNCTION: SHH360 0x82348138
template IInstancePtr<ICharacter>::~IInstancePtr();
// FUNCTION: SHH 0x10256180 ??$Prop_AddInstPtr@UICharacter@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICharacter@@@@G@Z // FUNCTION: SHH360 0x823499c0
// FUNCTION: SHH 0x10256630 ?At@?$TArray@UTVariableDefinition@@@@QBEABUTVariableDefinition@@H@Z // FUNCTION: SHH360 0x82348198
template const TVariableDefinition& TArray<TVariableDefinition>::At(int) const;
// FUNCTION: SHH 0x10256720 ??$Prop_Controller_Add__@UTUpdateVariableController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTUpdateVariableController@@P6APAXXZP6AXPAX@Z0H@Z // Verify controller registration and sharing. // FUNCTION: SHH360 0x82349df8
// FUNCTION: SHH 0x10256820 ??$Prop_Controller_Add__@UTTestVariableController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTTestVariableController@@P6APAXXZP6AXPAX@Z0H@Z // Verify controller registration and sharing. // FUNCTION: SHH360 0x82349eb8
// FUNCTION: SHH 0x10256dc0 ??_E?$TScriptDefTemplate@UIVariableTest@@@@UAEPAXI@Z // Verify template deleting-destructor emission. // FUNCTION: SHH360 0x82348088
// FUNCTION: SHH 0x10257330 ??_E?$TScriptDefTemplate@UIVariableUpdate@@@@UAEPAXI@Z // Verify template deleting-destructor emission. // FUNCTION: SHH360 0x823480d8
// FUNCTION: SHH 0x10256e10 ??_EIVariableTest@@UAEPAXI@Z // FUNCTION: SHH360 0x82349418
// FUNCTION: SHH 0x10257380 ??_EIVariableUpdate@@UAEPAXI@Z // FUNCTION: SHH360 0x82349948

// FUNCTION: SHH 0x10256150 ??1?$TControllerInterface@IUTUpdateVariableController@@@@QAE@XZ // FUNCTION: SHH360 0x82347dd0
template TControllerInterface<unsigned int, TUpdateVariableController>::~TControllerInterface();
// FUNCTION: SHH 0x10256160 ??1?$TControllerInterface@IUTTestVariableController@@@@QAE@XZ // FUNCTION: SHH360 0x82347e08
template TControllerInterface<unsigned int, TTestVariableController>::~TControllerInterface();
// FUNCTION: SHH 0x10256240 ?PropConstructor@?$TControllerItemInterface@UTUpdateVariableController@@@@SAPAXXZ // FUNCTION: SHH360 0x82349478
template void* TControllerItemInterface<TUpdateVariableController>::PropConstructor();
// FUNCTION: SHH 0x10256260 ?Destructor@?$TControllerItemInterface@UTUpdateVariableController@@@@SAXPAX@Z // FUNCTION: SHH360 0x82349480
template void TControllerItemInterface<TUpdateVariableController>::Destructor(void*);
// FUNCTION: SHH 0x10256310 ?PropConstructor@?$TControllerItemInterface@UTTestVariableController@@@@SAPAXXZ // FUNCTION: SHH360 0x823494c8
template void* TControllerItemInterface<TTestVariableController>::PropConstructor();
// FUNCTION: SHH 0x10256330 ?Destructor@?$TControllerItemInterface@UTTestVariableController@@@@SAXPAX@Z // FUNCTION: SHH360 0x823494d0
template void TControllerItemInterface<TTestVariableController>::Destructor(void*);
// FUNCTION: SHH 0x102563e0 ?Constructor@?$TControllerItemInterface@UTUpdateVariableController@@@@SAPAUTUpdateVariableController@@XZ // FUNCTION: SHH360 0x823487c8
template TUpdateVariableController* TControllerItemInterface<TUpdateVariableController>::Constructor();
// FUNCTION: SHH 0x10256510 ?Constructor@?$TControllerItemInterface@UTTestVariableController@@@@SAPAUTTestVariableController@@XZ // FUNCTION: SHH360 0x82348848
template TTestVariableController* TControllerItemInterface<TTestVariableController>::Constructor();
// FUNCTION: SHH 0x10256920 ?CreateInstance@?$TScriptDefTemplate@UIVariableTest@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82347e80
template IInstance* TScriptDefTemplate<IVariableTest>::CreateInstance();
// FUNCTION: SHH 0x10256aa0 ?GetTypeInfo@?$TScriptDefTemplate@UIVariableTest@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82348510
template TTypeInfoPrim TScriptDefTemplate<IVariableTest>::GetTypeInfo();
// FUNCTION: SHH 0x10256ad0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVariableTest@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82349308
template IInstance* TScriptDefTemplate<IVariableTest>::CreateDefaultInstance();
// FUNCTION: SHH 0x10256e90 ?CreateInstance@?$TScriptDefTemplate@UIVariableUpdate@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82347fb0
template IInstance* TScriptDefTemplate<IVariableUpdate>::CreateInstance();
// FUNCTION: SHH 0x10257010 ?GetTypeInfo@?$TScriptDefTemplate@UIVariableUpdate@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82348548
template TTypeInfoPrim TScriptDefTemplate<IVariableUpdate>::GetTypeInfo();
// FUNCTION: SHH 0x10257040 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVariableUpdate@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82349838
template IInstance* TScriptDefTemplate<IVariableUpdate>::CreateDefaultInstance();

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82347c68 ??0TControllerHandler@@QAA@XZ
// FUNCTION: SHH360 0x82347c78 ??0TControllerHandler@@QAA@P6APAXXZP6AXPAX@Z@Z
// FUNCTION: SHH360 0x82347c88 ??1?$TScriptDefTemplate@UIVariableTest@@@@UAA@XZ
// FUNCTION: SHH360 0x82347cf8 ??1?$TScriptDefTemplate@UIVariableUpdate@@@@UAA@XZ
// FUNCTION: SHH360 0x82347d68 ??1TVariableDefinition@@QAA@XZ
// FUNCTION: SHH360 0x82347db8 ??0?$TControllerInterface@IUTUpdateVariableController@@@@QAA@XZ
// FUNCTION: SHH360 0x82347de0 ?GetTrait@?$TControllerInterface@IUTUpdateVariableController@@@@QAAIXZ
// FUNCTION: SHH360 0x82347de8 ?GetData@?$TControllerInterface@IUTUpdateVariableController@@@@QAAPAUTUpdateVariableController@@XZ
// FUNCTION: SHH360 0x82347df0 ??0?$TControllerInterface@IUTTestVariableController@@@@QAA@XZ
// FUNCTION: SHH360 0x82347e18 ?GetTrait@?$TControllerInterface@IUTTestVariableController@@@@QAAIXZ
// FUNCTION: SHH360 0x82347e20 ?GetData@?$TControllerInterface@IUTTestVariableController@@@@QAAPAUTTestVariableController@@XZ
// FUNCTION: SHH360 0x82347e28 ??0?$TScriptDefTemplate@UIVariableTest@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82347e70 ?GetRTTIName@IVariableTest@@SAPBDXZ
// FUNCTION: SHH360 0x82347f58 ??0?$TScriptDefTemplate@UIVariableUpdate@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82347fa0 ?GetRTTIName@IVariableUpdate@@SAPBDXZ
// FUNCTION: SHH360 0x82348128 ?Length@?$TArray@UTVariableDefinition@@@@QBAHXZ
// FUNCTION: SHH360 0x82348130 ??0?$IInstancePtr@UICharacter@@@@QAA@H@Z
// FUNCTION: SHH360 0x82348140 ??4?$IInstancePtr@UICharacter@@@@QAAAAU0@PAUICharacter@@@Z
// FUNCTION: SHH360 0x82348220 ?GetPtr@?$IInstancePtr@UICharacter@@@@QBAPAUICharacter@@XZ
// FUNCTION: SHH360 0x82348228 ??0TControllerItemData@@QAA@XZ
// FUNCTION: SHH360 0x82348290 ?GetRTTI@IVariableUpdate@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82348320 ?GetRTTI@IVariableTest@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82348580 ??0IVariableTest@@QAA@XZ
// FUNCTION: SHH360 0x823486e8 ??1IVariableTest@@UAA@XZ
// FUNCTION: SHH360 0x82348720 ??A?$TArray@UTVariableDefinition@@@@QBAABUTVariableDefinition@@H@Z
// FUNCTION: SHH360 0x82348728 ??B?$IInstancePtr@UICharacter@@@@QBAPAUICharacter@@XZ
// STUB: SHH360 0x82348730 ??7?$IInstancePtr@UICharacter@@@@QBA_NXZ
// FUNCTION: SHH360 0x82348760 ??C?$IInstancePtr@UICharacter@@@@QBAPAUICharacter@@XZ
// FUNCTION: SHH360 0x82348768 ??_GTTestVariableController@@QAAPAXI@Z
// FUNCTION: SHH360 0x823488c8 ??_GTUpdateVariableController@@QAAPAXI@Z
// FUNCTION: SHH360 0x82349670 ??0IVariableUpdate@@QAA@XZ
// FUNCTION: SHH360 0x823497d8 ??1IVariableUpdate@@UAA@XZ
// FUNCTION: SHH360 0x82349f88 ??$Prop_Controller_Add_@UTUpdateVariableController@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTUpdateVariableController@@0H@Z
// FUNCTION: SHH360 0x82349fa8 ??$Prop_Controller_Add_@UTTestVariableController@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTTestVariableController@@0H@Z

// FUNCTION: SHH360 0x8318d5b8 static ??__E__s_IVariableTestScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318d628 static ??__E__s_IVariableUpdateScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832ddfc0 static ??__F__s_IVariableTestScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832ddfd0 static ??__F__s_IVariableUpdateScriptDef@@YAXXZ
