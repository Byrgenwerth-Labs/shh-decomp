#include "QuadTreeSubdivisionStrategy.h"
#include "StdDynArray.hpp"





















MaxObjectNumberSubdivision::MaxObjectNumberSubdivision(unsigned int maxNum) // FUNCTION: SHH 0x10c9af20 // FUNCTION: SHH360 0x82c05ab8
	: m_maxObjectCount(maxNum)
{
}




MaxObjectNumberSubdivision::~MaxObjectNumberSubdivision() // FUNCTION: SHH 0x10c9af50 // FUNCTION: SHH360 0x82c05ad0
{
}









bool MaxObjectNumberSubdivision::SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed, const TArray<TQuadTreeDataInterface *>& containedObjects) const // FUNCTION: SHH 0x10c9af70 // FUNCTION: SHH360 0x82c05c30
{
	return static_cast<unsigned int>(containedObjects.Length()) > m_maxObjectCount;
}





MaxLevelSubdivision::MaxLevelSubdivision(unsigned int maxLevel) // FUNCTION: SHH 0x10c9afa0 // FUNCTION: SHH360 0x82c05ae0
	: m_maxLevel(maxLevel)
{
}




MaxLevelSubdivision::~MaxLevelSubdivision() // FUNCTION: SHH 0x10c9afd0 // FUNCTION: SHH360 0x82c05af8
{
}









bool MaxLevelSubdivision::SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed, const TArray<TQuadTreeDataInterface *>& containedObjects) const // FUNCTION: SHH 0x10c9aff0 // FUNCTION: SHH360 0x82c05b08
{
	return nodeLevel != m_maxLevel - 1;
}






MaxObjectOrMaxLevelSubdivision::MaxObjectOrMaxLevelSubdivision(unsigned int maxObject, unsigned int maxLevel) // FUNCTION: SHH 0x10c9b010 // FUNCTION: SHH360 0x82c05b28
	: m_maxObjChecker(maxObject), m_maxLevelChecker(maxLevel)
{
}




MaxObjectOrMaxLevelSubdivision::~MaxObjectOrMaxLevelSubdivision() // FUNCTION: SHH 0x10c9b090 // FUNCTION: SHH360 0x82c05b58
{
}








bool MaxObjectOrMaxLevelSubdivision::SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed, const TArray<TQuadTreeDataInterface *>& containedObjects) const // FUNCTION: SHH 0x10c9b100 // FUNCTION: SHH360 0x82c05b70
{
	if ((&m_maxLevelChecker)->SplitNode(nodeLevel, pNodeProcessed, containedObjects))
	{
		return (&m_maxObjChecker)->SplitNode(nodeLevel, pNodeProcessed, containedObjects);
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c9b1e0 ??_GQuadTreeSubdivisionStrategy@@UAEPAXI@Z // FUNCTION: SHH360 0x82c05a70
// FUNCTION: SHH 0x10c9b220 ??_GMaxObjectNumberSubdivision@@UAEPAXI@Z // FUNCTION: SHH360 0x82c05be8
// FUNCTION: SHH 0x10c9b260 ??_EMaxLevelSubdivision@@UAEPAXI@Z // FUNCTION: SHH360 0x82c05c48
// FUNCTION: SHH 0x10c9b2c0 ??_GMaxObjectOrMaxLevelSubdivision@@UAEPAXI@Z // FUNCTION: SHH360 0x82c05c90
// FUNCTION: SHH360 0x82c05a50 ??0QuadTreeSubdivisionStrategy@@QAA@XZ
// FUNCTION: SHH360 0x82c05be0 ?Length@?$TArray@PAUTQuadTreeDataInterface@@@@QBAHXZ
