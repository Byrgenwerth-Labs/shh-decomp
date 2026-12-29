#include "nm_area.h"
#include "tnavmesh.h"
#include "../../../Standard/StdDynArray.hpp"

TNMFaceLocater TNMFaceLocater::INVALID_LOCATOR;

void TNMFace::CalcBoundBox(unsigned char& areaidx) // FUNCTION: SHH 0x10072050 // STUB: SHH360 0x829d2f78
{
	if (m_bound != TBoundBox())
		return;

	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TNMArea* pArea = pNavMesh->GetArea(areaidx);

	for (unsigned char faceedge = 0; faceedge < EDGE_COUNT; ++faceedge)
	{
		unsigned short edgeidx = GetEdgeIdx(faceedge);
		const TNMEdge* edge = pArea->GetEdge(edgeidx);

		m_bound.AddPoint(pArea->m_VertList[edge->m_nV[0]]);
		m_bound.AddPoint(pArea->m_VertList[edge->m_nV[1]]);
	}
}

// FUNCTION: SHH 0x10072000 (no PDB evidence: ??2@YAPAXI@Z) // FUNCTION: SHH360 0x82220008

// FUNCTION: SHH 0x10072710 (no PDB evidence: ??1TErrorString@@QAE@XZ) // FUNCTION: SHH360 0x822200d0


// Compiler-generated in this object:
// FUNCTION: SHH 0x10072020 ??_H@YGXPAXIHP6EPAX0@Z@Z

// FUNCTION: SHH 0x100723c0 ?AddPoint@TBoundBox@@QAEXABUTVector@@@Z // FUNCTION: SHH360 0x82320690
// FUNCTION: SHH 0x10072620 ?At@?$TArray@UTVector@@@@QAEAAUTVector@@H@Z // FUNCTION: SHH360 0x8229e3f8
// FUNCTION: SHH 0x10072730 ?At@?$TArray@UTNMEdge@@@@QAEAAUTNMEdge@@H@Z // FUNCTION: SHH360 0x823f6b00

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829d2f48 ??9TBoundBox@@QAA_NABU0@@Z
