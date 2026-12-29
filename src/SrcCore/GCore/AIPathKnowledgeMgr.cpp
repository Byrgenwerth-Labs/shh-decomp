#include "AIPathKnowledgeMgr.h"
#include "StdDynArray.hpp"




























TAIPathKnowledgeMgr::TAIPathKnowledgeMgr() : m_pAI(0), m_nCachedPathStart(-1), m_nCachedPathEnd(-1) // FUNCTION: SHH 0x106acce0 // FUNCTION: SHH360 0x8264bb18
{

}

TAIPathKnowledgeMgr::~TAIPathKnowledgeMgr() // FUNCTION: SHH 0x106acd70 // FUNCTION: SHH360 0x8264b7c0
{

}









bool TAIPathKnowledgeMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x106acdf0 // FUNCTION: SHH360 0x8264b188
{
	m_pAI = pAI;
	if (!m_pAI)
		return false;
	return true;




}









void TAIPathKnowledgeMgr::RegisterPathKnowledge(int nStartNodeID, int nEndNodeID, EAIPathType ePathType, EAIPathResult ePathResult) // FUNCTION: SHH 0x106ace20 // FUNCTION: SHH360 0x8264be68
{
	unsigned int nHash = GetPairHash(nStartNodeID, nEndNodeID, ePathType);
	m_dCacheMap.Set(nHash, ePathResult);






}









EAIPathResult TAIPathKnowledgeMgr::GetPathKnowledge(int nStartNodeID, int nEndNodeID, EAIPathType ePathType) // FUNCTION: SHH 0x106ace60 // FUNCTION: SHH360 0x8264b808
{
	unsigned int nHash = GetPairHash(nStartNodeID, nEndNodeID, ePathType);
	EAIPathResult eResult;
	if (!m_dCacheMap.Get(nHash, eResult))
		return PATHRESULT_INVALID;
	return eResult;







}









void TAIPathKnowledgeMgr::ClearPathKnowledge() // FUNCTION: SHH 0x106aceb0 // FUNCTION: SHH360 0x8264bb68
{
	m_dCacheMap.Clear();
	m_nCachedPathEnd = -1;
	m_nCachedPathStart = -1;
}








unsigned int TAIPathKnowledgeMgr::GetPairHash(int nStartNodeID, int nEndNodeID, EAIPathType ePathType) // FUNCTION: SHH 0x106acf00 // FUNCTION: SHH360 0x8264b1a0
{











	return ((nStartNodeID << 16) | (nEndNodeID & 0xffff)) * 8 + ePathType;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106acfc0 ??1?$TMap@IW4EAIPathResult@@@@QAE@XZ // FUNCTION: SHH360 0x8264b788
// FUNCTION: SHH 0x106ad020 ??0?$TArray@W4EAIPathResult@@@@QAE@XZ // FUNCTION: SHH360 0x8264b1b0
// FUNCTION: SHH 0x106ad0a0 ??1?$TArray@W4EAIPathResult@@@@UAE@XZ // FUNCTION: SHH360 0x8264b4e0
// FUNCTION: SHH 0x106ad1b0 ?OnHeapSwitch@?$TArray@W4EAIPathResult@@@@UAEXXZ // FUNCTION: SHH360 0x8264b208
// FUNCTION: SHH 0x106ad1f0 ?OnHeapReset@?$TArray@W4EAIPathResult@@@@UAEXXZ // FUNCTION: SHH360 0x8264b558
// FUNCTION: SHH 0x106ad2d0 ?Get@?$TMap@IW4EAIPathResult@@@@QBE_NABIAAW4EAIPathResult@@@Z // FUNCTION: SHH360 0x8264b5c0
template bool TMap<unsigned int, EAIPathResult>::Get(const unsigned int&, EAIPathResult&) const;
// FUNCTION: SHH 0x106ad360 ?Set@?$TMap@IW4EAIPathResult@@@@QAEXABIABW4EAIPathResult@@@Z // FUNCTION: SHH360 0x8264bd30
// FUNCTION: SHH 0x106ad410 ??_G?$TArray@W4EAIPathResult@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8264b690
// FUNCTION: SHH 0x106ad450 ?Clear@?$TArray@W4EAIPathResult@@@@QAEXXZ // FUNCTION: SHH360 0x8264b6e0
// FUNCTION: SHH 0x106ad4f0 ?Add@?$TArray@W4EAIPathResult@@@@QAEHABW4EAIPathResult@@@Z // FUNCTION: SHH360 0x8264bc78
// FUNCTION: SHH 0x106ad640 ?At@?$TArray@W4EAIPathResult@@@@QAEAAW4EAIPathResult@@H@Z // FUNCTION: SHH360 0x8264b248
// FUNCTION: SHH 0x106ad730 ?At@?$TArray@W4EAIPathResult@@@@QBEABW4EAIPathResult@@H@Z // FUNCTION: SHH360 0x8264b2d0
// FUNCTION: SHH 0x106ad820 ?Expand@?$TArray@W4EAIPathResult@@@@AAEXH@Z // FUNCTION: SHH360 0x8264bbd0
// FUNCTION: SHH 0x106ad8c0 ?MoveToNewBuffer@?$TArray@W4EAIPathResult@@@@AAEXXZ // FUNCTION: SHH360 0x8264b948
// FUNCTION: SHH 0x106ad990 ?SetAllocLength@?$TArray@W4EAIPathResult@@@@QAEXH@Z // FUNCTION: SHH360 0x8264b9e0
// FUNCTION: SHH 0x106adbb0 ?Allocate@?$TArray@W4EAIPathResult@@@@CAPAW4EAIPathResult@@H@Z // FUNCTION: SHH360 0x8264b360
// FUNCTION: SHH 0x106adc00 ?Erase@?$TArray@W4EAIPathResult@@@@QAEXPAW4EAIPathResult@@0@Z // FUNCTION: SHH360 0x8264b3d8

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x8264b228 ?Begin@?$TArray@W4EAIPathResult@@@@QAAPAW4EAIPathResult@@XZ
// FUNCTION: SHH360 0x8264b230 ?IsPtrType@?$type_utils@W4EAIPathResult@@@@SA_NXZ
// FUNCTION: SHH360 0x8264b238 ?IsInGlobalHeap@?$type_utils@W4EAIPathResult@@@@SA_NABW4EAIPathResult@@@Z
// FUNCTION: SHH360 0x8264b240 ?Length@?$TArray@W4EAIPathResult@@@@QBAHXZ
// FUNCTION: SHH360 0x8264b358 ??$DestroyOpt@PAW4EAIPathResult@@@detail@opt@@YAXPAW4EAIPathResult@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8264b388 ??$placement_new@W4EAIPathResult@@W41@@@YAPAW4EAIPathResult@@PAXABW40@@Z
// FUNCTION: SHH360 0x8264b3a8 ?End@?$TArray@W4EAIPathResult@@@@QAAPAW4EAIPathResult@@XZ
// FUNCTION: SHH360 0x8264b3c0 ??A?$TArray@W4EAIPathResult@@@@QAAAAW4EAIPathResult@@H@Z
// FUNCTION: SHH360 0x8264b3c8 ??A?$TArray@W4EAIPathResult@@@@QBAABW4EAIPathResult@@H@Z
// FUNCTION: SHH360 0x8264b3d0 ??$Destroy@PAW4EAIPathResult@@@opt@@YAXPAW4EAIPathResult@@0@Z
// FUNCTION: SHH360 0x8264b480 ??$UninitializedCopyOpt@PAW4EAIPathResult@@PAW41@@detail@opt@@YAXPAW4EAIPathResult@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8264b4b0 ??$MoveOpt@PAW4EAIPathResult@@PAW41@@detail@opt@@YAXPAW4EAIPathResult@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8264b728 ??$UninitializedCopy@PAW4EAIPathResult@@PAW41@@opt@@YAXPAW4EAIPathResult@@00@Z
// FUNCTION: SHH360 0x8264b758 ??$Move@PAW4EAIPathResult@@PAW41@@opt@@YAXPAW4EAIPathResult@@00@Z
// FUNCTION: SHH360 0x8264b860 ??0?$TMap@IW4EAIPathResult@@@@QAA@XZ
// FUNCTION: SHH360 0x8264b8d8 ?Clear@?$TMap@IW4EAIPathResult@@@@QAAXXZ
