// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#else
#include "Slayer/standard/StdBitField.h"
#endif
// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "StdAssert.h"
#include "AIWorldState.h"
#include "AITools.h"






const char* const GetAIWorldStatePropertyName(EAIWorldStatePropKey eKey) // FUNCTION: SHH 0x1061f5f0 // FUNCTION: SHH360 0x825e5ae8
{
	if (eKey < WSK_INVALID || eKey >= TAITools::GetNumWorldStateProps())
	{
		return "OutOfRange";
	}
	if (eKey == WSK_INVALID)
	{
		return "InvalidKey";
	}
	return s_worldStatePropertyKeyNames[eKey];
}





















TAIWorldStateProperty::TAIWorldStateProperty() // FUNCTION: SHH 0x1061f630 // FUNCTION: SHH360 0x825e5b78
	: m_eWSKey(WSK_INVALID), m_eWSType(WST_INVALID), m_hSubject(0), m_nWSValue(-1)
{
}









TAIWorldStateProperty& TAIWorldStateProperty::operator=(const TAIWorldStateProperty& otherProp) // FUNCTION: SHH 0x1061f680 // FUNCTION: SHH360 0x825e5ba0
{


	m_eWSKey = otherProp.m_eWSKey;
	m_eWSType = otherProp.m_eWSType;
	m_nWSValue = otherProp.m_nWSValue;
	return *this;
}









void TAIWorldStateProperty::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x1061f6c0 // FUNCTION: SHH360 0x825e5bc0
{
}









void TAIWorldStateProperty::DebugText(TString& text, TAI* pAI) const // FUNCTION: SHH 0x1061f6d0 // FUNCTION: SHH360 0x825e5bc8
{
}














TAIWorldState::TAIWorldState() // FUNCTION: SHH 0x1061f6e0 // FUNCTION: SHH360 0x825e7380
{
	m_maskPropsSet.Clear();
	m_WSProps.SetLength(TAITools::GetNumWorldStateProps(), TAIWorldStateProperty());
}

TAIWorldState::~TAIWorldState() // FUNCTION: SHH 0x1061f7a0 // FUNCTION: SHH360 0x825e6f80
{
}









void TAIWorldState::Save() // FUNCTION: SHH 0x1061f800 // FUNCTION: SHH360 0x825e5bd0
{

}

void TAIWorldState::Load() // FUNCTION: SHH 0x1061f810 // FUNCTION: SHH360 0x825e5bd8
{

}









void TAIWorldState::AddWSProp(TAIWorldStateProperty& prop) // FUNCTION: SHH 0x1061f820 // FUNCTION: SHH360 0x825e61b8
{
	m_WSProps[prop.m_eWSKey] = prop;
	m_maskPropsSet.Set(prop.m_eWSKey);
}









void TAIWorldState::SetWSProp(TAIWorldStateProperty* pProp) // FUNCTION: SHH 0x1061f870 // FUNCTION: SHH360 0x825e6240
{
	if (pProp)
	{
		m_WSProps[pProp->m_eWSKey] = *pProp;
		m_maskPropsSet.Set(pProp->m_eWSKey, true); // original quirk: 2-arg Set(a, b) sets bits a and 1
	}
}

void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, TAIWorldStateProperty* pProp) // FUNCTION: SHH 0x1061f8d0 // FUNCTION: SHH360 0x825e62b8
{



	if (pProp)
	{
		m_WSProps[eKey] = *pProp;
		m_WSProps[eKey].m_eWSKey = eKey;
		m_maskPropsSet.Set(eKey);
	}
}






void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, bool bValue) // FUNCTION: SHH 0x1061f930 // FUNCTION: SHH360 0x825e6360
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;



	m_WSProps[eKey].m_nWSValue = -1;
	m_WSProps[eKey].m_bWSValue = bValue;

	m_maskPropsSet.Set(eKey);
}






void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, int nValue) // FUNCTION: SHH 0x1061f9b0 // FUNCTION: SHH360 0x825e6418
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;
	m_WSProps[eKey].m_hSubject = hSubject;




	m_WSProps[eKey].m_nWSValue = nValue;
	if (eType == WST_Bool)
	{
		m_WSProps[eKey].m_bWSValue = (nValue > 0);
	}

	m_maskPropsSet.Set(eKey);
}






void TAIWorldState::SetWSProp(EAIWorldStatePropKey eKey, unsigned int hSubject, EAIWorldStatePropType eType, unsigned int hObject) // FUNCTION: SHH 0x1061fa50 // FUNCTION: SHH360 0x825e6500
{
	m_WSProps[eKey].m_eWSKey = eKey;
	m_WSProps[eKey].m_eWSType = eType;
	m_WSProps[eKey].m_hWSValue = hObject;
	m_WSProps[eKey].m_hSubject = hSubject;

	m_maskPropsSet.Set(eKey);
}









void TAIWorldState::ClearWSProp(EAIWorldStatePropKey ePropKey, unsigned int hSubject) // FUNCTION: SHH 0x1061fad0 // FUNCTION: SHH360 0x825e5f98
{
	m_maskPropsSet.Set(ePropKey); // original quirk: calls Set instead of Unset
}









unsigned int TAIWorldState::GetNumWSProps() const // FUNCTION: SHH 0x1061faf0 // FUNCTION: SHH360 0x825e5be0
{
	return TAITools::GetNumWorldStateProps();
}










bool TAIWorldState::HasWSProp(EAIWorldStatePropKey eKey, unsigned int __formal) // FUNCTION: SHH 0x1061fb00 // FUNCTION: SHH360 0x825e5ff8
{
	return m_maskPropsSet.IsSet(eKey);
}









TAIWorldStateProperty* TAIWorldState::GetWSProp(EAIWorldStatePropKey eKey, unsigned int __formal) // FUNCTION: SHH 0x1061fb20 // FUNCTION: SHH360 0x825e65b8
{
	if (m_maskPropsSet.IsSet(eKey))
	{
		return &m_WSProps[eKey];
	}

	return 0;
}










TAIWorldStateProperty* TAIWorldState::DereferenceWSProp(EAIWorldStatePropKey eKey) // FUNCTION: SHH 0x1061fb60 // FUNCTION: SHH360 0x825e6638
{

	TAIWorldStateProperty* pEvaluatedProp = GetWSProp(eKey, 0);

	int nRecursionCount = 0;
	while (pEvaluatedProp && pEvaluatedProp->m_eWSType == WST_Variable)
	{
		if (nRecursionCount >= TAITools::GetNumWorldStateProps())
		{
			ASSERTMSG(0, "TAIWorldState::EvaluateWSProp: Recursive properties detected.");
			pEvaluatedProp = 0;
			break;
		}

		++nRecursionCount;
		pEvaluatedProp = GetWSProp(pEvaluatedProp->m_eVariableWSKey, 0);
	}

	return pEvaluatedProp;
}










TAIWorldStateProperty* TAIWorldState::GetWSProp(unsigned int iProp) // FUNCTION: SHH 0x1061fc60 // FUNCTION: SHH360 0x825e67a0
{
	if (iProp >= (unsigned int)TAITools::GetNumWorldStateProps())
	{
		return 0;
	}




	if (m_maskPropsSet.IsSet(iProp) && m_WSProps[iProp].m_eWSKey != WSK_INVALID)
	{
		return &m_WSProps[iProp];
	}

	return 0;
}









void TAIWorldState::CopyWorldState(TAIWorldState& worldState) // FUNCTION: SHH 0x1061fcd0 // FUNCTION: SHH360 0x825e6828
{
	m_maskPropsSet.Clear();

	for (int iProp = 0; iProp < TAITools::GetNumWorldStateProps(); ++iProp)
	{
		if (worldState.m_maskPropsSet.IsSet(iProp))
		{
			m_maskPropsSet.Set(iProp);
			m_WSProps[iProp] = worldState.m_WSProps[iProp];
		}
	}
}










unsigned int TAIWorldState::GetNumWorldStateDifferences(const TAIWorldState& worldStateB) // FUNCTION: SHH 0x1061fd70 // FUNCTION: SHH360 0x825e6928
{
	unsigned int nDifferences = 0;
	bool bIsASet;
	bool bIsBSet;
	for (int iProp = 0; iProp < TAITools::GetNumWorldStateProps(); ++iProp)
	{
		bIsASet = m_maskPropsSet.IsSet(iProp);
		bIsBSet = worldStateB.m_maskPropsSet.IsSet(iProp);

		if (bIsASet && bIsBSet)
		{
#ifdef _XBOX
			if (m_WSProps[iProp].m_hWSValue != worldStateB.m_WSProps[iProp].m_hWSValue ||
#else
			if (m_WSProps[iProp].m_nWSValue != worldStateB.m_WSProps[iProp].m_nWSValue ||
#endif
				m_WSProps[iProp].m_eWSType != worldStateB.m_WSProps[iProp].m_eWSType)
			{
				++nDifferences;
			}
		}
		else if (bIsASet || bIsBSet)
		{
			++nDifferences;
		}
	}

	return nDifferences;
}










unsigned int TAIWorldState::GetNumUnsatisfiedWorldStateProps(const TAIWorldState& worldStateB) // FUNCTION: SHH 0x1061fe70 // FUNCTION: SHH360 0x825e6a80
{
	unsigned int nUnsatisfied = 0;
	for (int iProp = 0; iProp < TAITools::GetNumWorldStateProps(); ++iProp)
	{
		if (!m_maskPropsSet.IsSet(iProp))
		{
			continue;
		}

		if (!worldStateB.m_maskPropsSet.IsSet(iProp))
		{
			++nUnsatisfied;
		}
#ifdef _XBOX
		else if (m_WSProps[iProp].m_hWSValue != worldStateB.m_WSProps[iProp].m_hWSValue ||
#else
		else if (m_WSProps[iProp].m_nWSValue != worldStateB.m_WSProps[iProp].m_nWSValue ||
#endif
			m_WSProps[iProp].m_eWSType != worldStateB.m_WSProps[iProp].m_eWSType)
		{
			++nUnsatisfied;
		}
	}

	return nUnsatisfied;
}









void TAIWorldState::RenderDebug() // FUNCTION: SHH 0x1061ff60 // FUNCTION: SHH360 0x825e5be8
{

}









void TAIWorldState::DebugText(TString& text) // FUNCTION: SHH 0x1061ff70 // FUNCTION: SHH360 0x825e5bf0
{

}


// FUNCTION: SHH 0x106202e0 ??0?$TArray@UTAIWorldStateProperty@@@@QAE@XZ // FUNCTION: SHH360 0x825e5cf8
// FUNCTION: SHH 0x10620360 ??1?$TArray@UTAIWorldStateProperty@@@@UAE@XZ // FUNCTION: SHH360 0x825e6ba0
// FUNCTION: SHH 0x10620490 ?OnHeapSwitch@?$TArray@UTAIWorldStateProperty@@@@UAEXXZ // FUNCTION: SHH360 0x825e5d50
// FUNCTION: SHH 0x106204d0 ?OnHeapReset@?$TArray@UTAIWorldStateProperty@@@@UAEXXZ // FUNCTION: SHH360 0x825e6c48
// FUNCTION: SHH 0x106205d0 ?SetLength@?$TArray@UTAIWorldStateProperty@@@@QAEXHABUTAIWorldStateProperty@@@Z // FUNCTION: SHH360 0x825e7260
// FUNCTION: SHH 0x106206d0 ??_G?$TArray@UTAIWorldStateProperty@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825e6ce0
// FUNCTION: SHH 0x106207e0 ?At@?$TArray@UTAIWorldStateProperty@@@@QAEAAUTAIWorldStateProperty@@H@Z // FUNCTION: SHH360 0x825e5da0
// FUNCTION: SHH 0x106208d0 ?At@?$TArray@UTAIWorldStateProperty@@@@QBEABUTAIWorldStateProperty@@H@Z // FUNCTION: SHH360 0x825e5e30
// FUNCTION: SHH 0x106209c0 ?Erase@?$TArray@UTAIWorldStateProperty@@@@QAEXPAUTAIWorldStateProperty@@0@Z // FUNCTION: SHH360 0x825e6d30
// FUNCTION: SHH 0x10620ae0 ?Expand@?$TArray@UTAIWorldStateProperty@@@@AAEXH@Z // FUNCTION: SHH360 0x825e71b8
// FUNCTION: SHH 0x10620b80 ?SetAllocLength@?$TArray@UTAIWorldStateProperty@@@@QAEXH@Z // FUNCTION: SHH360 0x825e7098
// FUNCTION: SHH 0x10620ce0 ?Allocate@?$TArray@UTAIWorldStateProperty@@@@CAPAUTAIWorldStateProperty@@H@Z // FUNCTION: SHH360 0x825e5f20

// Compiler-generated and template instantiations in this object:
// FUNCTION: SHH 0x106201e0 ??_ETAIWorldStateProperty@@UAEPAXI@Z // FUNCTION: SHH360 0x825e5f50
// FUNCTION: SHH 0x10620220 ??_GTAIWorldState@@UAEPAXI@Z // FUNCTION: SHH360 0x825e7028
// FUNCTION: SHH 0x10620710 ??0TAIWorldStateProperty@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825e60a8
// FUNCTION: SHH 0x10620d30 ??$UninitializedCopy@PAUTAIWorldStateProperty@@PAU1@@opt@@YAXPAUTAIWorldStateProperty@@00@Z // FUNCTION: SHH360 0x825e6fc8
// FUNCTION: SHH 0x10620db0 ??$Move@PAUTAIWorldStateProperty@@PAU1@@opt@@YAXPAUTAIWorldStateProperty@@00@Z // FUNCTION: SHH360 0x825e6ff8
// FUNCTION: SHH 0x10620260 ?Set@?$TBitField@$0IA@@@QAEXI@Z // FUNCTION: SHH360 0x825e5bf8

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x825e5c58 ?Set@?$TBitField@$0IA@@@QAAXII@Z
// FUNCTION: SHH360 0x825e5d70 ?Length@?$TArray@UTAIWorldStateProperty@@@@QBAHXZ
// FUNCTION: SHH360 0x825e5d78 ?Begin@?$TArray@UTAIWorldStateProperty@@@@QAAPAUTAIWorldStateProperty@@XZ
// FUNCTION: SHH360 0x825e5d80 ?End@?$TArray@UTAIWorldStateProperty@@@@QAAPAUTAIWorldStateProperty@@XZ
// FUNCTION: SHH360 0x825e5ec0 ??$DestroyOpt@PAUTAIWorldStateProperty@@@detail@opt@@YAXPAUTAIWorldStateProperty@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825e6060 ??0?$TBitField@$0IA@@@QAA@XZ
// FUNCTION: SHH360 0x825e6098 ??A?$TArray@UTAIWorldStateProperty@@@@QAAAAUTAIWorldStateProperty@@H@Z
// FUNCTION: SHH360 0x825e60a0 ??A?$TArray@UTAIWorldStateProperty@@@@QBAABUTAIWorldStateProperty@@H@Z
// FUNCTION: SHH360 0x825e6110 ??$Destroy@PAUTAIWorldStateProperty@@@opt@@YAXPAUTAIWorldStateProperty@@0@Z
// FUNCTION: SHH360 0x825e6140 ??$placement_new@UTAIWorldStateProperty@@U1@@@YAPAUTAIWorldStateProperty@@PAXABU0@@Z
// FUNCTION: SHH360 0x825e6e38 ??$UninitializedCopyOpt@PAUTAIWorldStateProperty@@PAU1@@detail@opt@@YAXPAUTAIWorldStateProperty@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825e6ec0 ??$MoveOpt@PAUTAIWorldStateProperty@@PAU1@@detail@opt@@YAXPAUTAIWorldStateProperty@@00U?$IsPODTag@$0A@@01@@Z
