// include: c:\slayer\pc\srccore\gcore
#include "SHV_AIMovementControllerFormationScript.h"
#include "AI.h"
#include "AIXML.h"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"

























void TAIMovementControllerFormationScript::DefineFormation() // FUNCTION: SHH 0x10e0c3d0 // FUNCTION: SHH360 0x82b16ea0
{






	TMovementControllerEntry& xmlData = m_xmlData;



	const TXMLCustomField* pFieldScript = xmlData.GetCustomField(TIDStringLiteral("SetupScript"));
	const TXMLCustomField* pFieldFormationName = xmlData.GetCustomField(TIDStringLiteral("FormationName"));
	if (pFieldScript && pFieldFormationName)
	{
		TIDString scriptFunc(pFieldScript->GetAsString());
		TIDString formationName(pFieldFormationName->GetAsString());
		if (!scriptFunc.ToUlong() || !formationName.ToUlong())
			return;


		TScriptData_FormationSector sectorInfo;


		sectorInfo.m_formationName = formationName;
		sectorInfo.m_nPositionID = 1;
		sectorInfo.m_flags = 3;
		sectorInfo.m_continue = false;

		while (m_pAI->GetCharacter()->m_script->Script_ExecuteScript(scriptFunc, &sectorInfo) && sectorInfo.m_continue)
		{
			TFormationSector newSector;
			newSector.m_vCenter = sectorInfo.m_vCenter;
			newSector.m_fSectorWidth = sectorInfo.m_fWidth;
			newSector.m_fSectorLength = sectorInfo.m_fLength;
			newSector.m_flags = sectorInfo.m_flags;

			m_dFormationSectors.Add(newSector);

			sectorInfo.m_continue = false;
			sectorInfo.m_nPositionID++;
			sectorInfo.m_flags = 3;
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e0c8e0 ??1TScriptData_FormationSector@@QAE@XZ // FUNCTION: SHH360 0x82b16858

#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e0c900 // FUNCTION: SHH360 0x82b16d60
template int TArray<TAIMovementControllerFormationBase::TFormationSector>::Add(const TAIMovementControllerFormationBase::TFormationSector&);
// FUNCTION: SHH 0x10e0cb10 // FUNCTION: SHH360 0x82b16cb8
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::Expand(int);
// FUNCTION: SHH 0x10e0cbb0 // FUNCTION: SHH360 0x82b16b30
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e0cc30 // FUNCTION: SHH360 0x82b16bc0
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::SetAllocLength(int);
// FUNCTION: SHH 0x10e0cd90 // FUNCTION: SHH360 0x82b16870
template TAIMovementControllerFormationBase::TFormationSector* TArray<TAIMovementControllerFormationBase::TFormationSector>::Allocate(int);
// FUNCTION: SHH 0x10e0cde0 // FUNCTION: SHH360 0x82b16ad0
// FUNCTION: SHH 0x10e0cea0 // FUNCTION: SHH360 0x82b16898
template void TArray<TAIMovementControllerFormationBase::TFormationSector>::Erase(TAIMovementControllerFormationBase::TFormationSector*, TAIMovementControllerFormationBase::TFormationSector*);
// FUNCTION: SHH 0x10e0cfa0 // FUNCTION: SHH360 0x82b16b00

// FUNCTION: SHH360 0x82b16808 ??0TFormationSector@TAIMovementControllerFormationBase@@QAA@XZ
// FUNCTION: SHH360 0x82b16820 ??0TScriptData_FormationSector@@QAA@XZ
// FUNCTION: SHH360 0x82b16860 ?IsPtrType@?$type_utils@UTFormationSector@TAIMovementControllerFormationBase@@@@SA_NXZ
// FUNCTION: SHH360 0x82b16868 ?IsInGlobalHeap@?$type_utils@UTFormationSector@TAIMovementControllerFormationBase@@@@SA_NABUTFormationSector@TAIMovementControllerFormationBase@@@Z
// FUNCTION: SHH360 0x82b16958 ??$placement_new@UTFormationSector@TAIMovementControllerFormationBase@@U12@@@YAPAUTFormationSector@TAIMovementControllerFormationBase@@PAXABU01@@Z
// FUNCTION: SHH360 0x82b169c0 ??$UninitializedCopyOpt@PAUTFormationSector@TAIMovementControllerFormationBase@@PAU12@@detail@opt@@YAXPAUTFormationSector@TAIMovementControllerFormationBase@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b16a48 ??$MoveOpt@PAUTFormationSector@TAIMovementControllerFormationBase@@PAU12@@detail@opt@@YAXPAUTFormationSector@TAIMovementControllerFormationBase@@00U?$IsPODTag@$0A@@01@@Z
