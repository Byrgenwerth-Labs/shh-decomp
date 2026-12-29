#include "RndTextureProcedure.h"
#include "RndTextureProcedureManager.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdString.h"



namespace
{
	struct ProcedureTypeStringMapping
	{
		TRndTextureProcedure::ProcedureType type;
		const char* name;

		ProcedureTypeStringMapping(TRndTextureProcedure::ProcedureType type, const char* name) // FUNCTION: SHH360 0x82882f78
			: type(type), name(name)
		{
		}
	};

	const ProcedureTypeStringMapping s_procedureTypeMapping[] =
	{
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_BASE, "RND_TEXTUREPROCEDURE_TYPE_BASE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_DAMAGE, "RND_TEXTUREPROCEDURE_TYPE_DAMAGE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_TEXTUREHINT, "RND_TEXTUREPROCEDURE_TYPE_TEXTUREHINT"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_PROJECTEDDAMAGE, "RND_TEXTUREPROCEDURE_TYPE_PROJECTEDDAMAGE"),
		ProcedureTypeStringMapping(TRndTextureProcedure::TYPE_DYNAMICWATER, "RND_TEXTUREPROCEDURE_TYPE_DYNAMICWATER")
	};
}






















TRndTextureProcedure::TRndTextureProcedure(ProcedureType type, unsigned int numberOfInputs, TIDString name) // FUNCTION: SHH 0x1106d880 // FUNCTION: SHH360 0x82883aa0
	: m_Flags(0), m_Type(type), m_Name(name), m_ReferenceCount(0)
{
	m_InputMapping.Reserve(numberOfInputs);
	for (unsigned int i = 0; i < numberOfInputs; ++i)
	{
		InputMapping mapping;
		m_InputMapping.Add(mapping);
	}
#ifdef _XBOX
	m_BufferedInputMapping.Reserve(numberOfInputs);
	for (unsigned int i = 0; i < numberOfInputs; ++i)
		m_BufferedInputMapping.Add(InputMapping());
#endif
	TRndTextureProcedureManager::RegisterTextureProcedure(this);
}
TRndTextureProcedure::~TRndTextureProcedure() // FUNCTION: SHH 0x1106d980 // FUNCTION: SHH360 0x82883660
{}

void TRndTextureProcedure::SetInputProcedure(unsigned int inputSlot, TRndTextureProcedure* procedure, int sourceOutputTextureSlot) // FUNCTION: SHH 0x1106d9e0 // FUNCTION: SHH360 0x82883400
{
	ASSERTMSG(inputSlot < GetInputProcedureSlotCount(), "Trying to set an out of bounds input procedure on a procedure");

	if (inputSlot < GetInputProcedureSlotCount())
	{
#ifdef _XBOX
		m_BufferedInputMapping.At(inputSlot).procedure = procedure;
		m_BufferedInputMapping.At(inputSlot).outputSlot = sourceOutputTextureSlot;
#else
		m_InputMapping.At(inputSlot).procedure = procedure;
		m_InputMapping.At(inputSlot).outputSlot = sourceOutputTextureSlot;
#endif
	}
}
unsigned int TRndTextureProcedure::GetInputProcedureSlotCount() // FUNCTION: SHH 0x1106dac0 // FUNCTION: SHH360 0x828832c8
{
	return m_InputMapping.Length();
}

TRndDynamicTexture* TRndTextureProcedure::GetOutputTexture(unsigned int slotIndex) // FUNCTION: SHH 0x1106dae0 // FUNCTION: SHH360 0x82882f88
{
	ASSERTMSG(slotIndex < GetOutputTextureSlotCount(), "Trying to fetch an out of bounds output texture from a procedure");

	if (slotIndex < GetOutputTextureSlotCount())
		return GetOutputTextureInternal(slotIndex);
	return 0;
}
void TRndTextureProcedure::SetFlag(Flags flag, bool value) // FUNCTION: SHH 0x1106dbb0 // FUNCTION: SHH360 0x82883048
{
#ifdef _XBOX
	if (value)
		m_BufferedFlags |= 1 << flag;
	else
		m_BufferedFlags &= ~(1 << flag);
#else
	if (value)
		m_Flags |= 1 << flag;
	else
		m_Flags &= ~(1 << flag);
#endif
}

bool TRndTextureProcedure::GetFlag(TRndTextureProcedure::Flags flag) // FUNCTION: SHH 0x1106dc00 // FUNCTION: SHH360 0x82883078
{
#ifdef _XBOX
	return (m_BufferedFlags & (1 << flag)) != 0;
#else
	return (m_Flags & (1 << flag)) != 0;
#endif
}







void TRndTextureProcedure::CopyBase(const TRndTextureProcedure* pBase, TRndTextureProcedure* pInstance) // FUNCTION: SHH 0x1106dc30 // FUNCTION: SHH360 0x82883098
{
	pInstance->m_Name = pBase->m_Name;
}


TRndTextureProcedure::ProcedureType TRndTextureProcedure::GetProcedureTypeFromString(const char* pStrProcedureType) // FUNCTION: SHH 0x1106dc50 // FUNCTION: SHH360 0x828830a8
{
	TString typeName(pStrProcedureType);
	typeName.ToUpper();
	for (unsigned int i = 0; i < sizeof(s_procedureTypeMapping) / sizeof(s_procedureTypeMapping[0]); ++i)
	{
		if (typeName == s_procedureTypeMapping[i].name)
		{
			return s_procedureTypeMapping[i].type;
		}
	}
	return TYPE_INVALID;
}



void TRndTextureProcedure::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x1106dd10 // FUNCTION: SHH360 0x82883130
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1106de70 ??_ETRndTextureProcedure@@UAEPAXI@Z // FUNCTION: SHH360 0x82883950
// FUNCTION: SHH 0x1106e160 ??_G?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82883590
// FUNCTION: SHH 0x1106deb0 ??0?$TArray@UInputMapping@TRndTextureProcedure@@@@QAE@XZ // FUNCTION: SHH360 0x82883138
// FUNCTION: SHH 0x1106df30 ??1?$TArray@UInputMapping@TRndTextureProcedure@@@@UAE@XZ // FUNCTION: SHH360 0x828834b0
// FUNCTION: SHH 0x1106e040 ?OnHeapSwitch@?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEXXZ // FUNCTION: SHH360 0x82883190
// FUNCTION: SHH 0x1106e080 ?OnHeapReset@?$TArray@UInputMapping@TRndTextureProcedure@@@@UAEXXZ // FUNCTION: SHH360 0x82883528
// FUNCTION: SHH 0x1106e1a0 ?At@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEAAUInputMapping@TRndTextureProcedure@@H@Z // FUNCTION: SHH360 0x828831d8
// FUNCTION: SHH 0x1106e290 ?Add@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEHABUInputMapping@TRndTextureProcedure@@@Z // FUNCTION: SHH360 0x828839d8
// FUNCTION: SHH 0x1106e3f0 ?SetAllocLength@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEXH@Z // FUNCTION: SHH360 0x828836c0
// FUNCTION: SHH 0x1106e620 ?Erase@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAEXPAUInputMapping@TRndTextureProcedure@@0@Z // FUNCTION: SHH360 0x828832e0
// FUNCTION: SHH 0x1106e720 ?Expand@?$TArray@UInputMapping@TRndTextureProcedure@@@@AAEXH@Z // FUNCTION: SHH360 0x82883808
// FUNCTION: SHH 0x1106e7c0 ?Allocate@?$TArray@UInputMapping@TRndTextureProcedure@@@@CAPAUInputMapping@TRndTextureProcedure@@H@Z // FUNCTION: SHH360 0x82883270
// FUNCTION: SHH 0x1106e810 ?MoveToNewBuffer@?$TArray@UInputMapping@TRndTextureProcedure@@@@AAEXXZ // FUNCTION: SHH360 0x828838b0

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82882f68 ??0InputMapping@TRndTextureProcedure@@QAA@XZ
// FUNCTION: SHH360 0x828831b0 ?Length@?$TArray@UInputMapping@TRndTextureProcedure@@@@QBAHXZ
// FUNCTION: SHH360 0x828831b8 ?Begin@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAAPAUInputMapping@TRndTextureProcedure@@XZ
// FUNCTION: SHH360 0x828831c0 ?End@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAAPAUInputMapping@TRndTextureProcedure@@XZ
// FUNCTION: SHH360 0x82883260 ?IsPtrType@?$type_utils@UInputMapping@TRndTextureProcedure@@@@SA_NXZ
// FUNCTION: SHH360 0x82883268 ?IsInGlobalHeap@?$type_utils@UInputMapping@TRndTextureProcedure@@@@SA_NABUInputMapping@TRndTextureProcedure@@@Z
// FUNCTION: SHH360 0x82883298 ??$DestroyOpt@PAUInputMapping@TRndTextureProcedure@@@detail@opt@@YAXPAUInputMapping@TRndTextureProcedure@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x828832a0 ??$placement_new@UInputMapping@TRndTextureProcedure@@U12@@@YAPAUInputMapping@TRndTextureProcedure@@PAXABU01@@Z
// FUNCTION: SHH360 0x828832d8 ??$Destroy@PAUInputMapping@TRndTextureProcedure@@@opt@@YAXPAUInputMapping@TRndTextureProcedure@@0@Z
// FUNCTION: SHH360 0x82883390 ??$UninitializedCopyOpt@PAUInputMapping@TRndTextureProcedure@@PAU12@@detail@opt@@YAXPAUInputMapping@TRndTextureProcedure@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x828833c8 ??$MoveOpt@PAUInputMapping@TRndTextureProcedure@@PAU12@@detail@opt@@YAXPAUInputMapping@TRndTextureProcedure@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x828835e0 ??$UninitializedCopy@PAUInputMapping@TRndTextureProcedure@@PAU12@@opt@@YAXPAUInputMapping@TRndTextureProcedure@@00@Z
// FUNCTION: SHH360 0x82883620 ??$Move@PAUInputMapping@TRndTextureProcedure@@PAU12@@opt@@YAXPAUInputMapping@TRndTextureProcedure@@00@Z
// FUNCTION: SHH360 0x828839c0 ?Reserve@?$TArray@UInputMapping@TRndTextureProcedure@@@@QAAXH@Z
