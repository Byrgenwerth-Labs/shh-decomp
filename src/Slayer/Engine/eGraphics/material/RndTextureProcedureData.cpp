#include "RndTextureProcedureData.h"
















void TRndTextureProcedureDataList::ClearList() // FUNCTION: SHH 0x1106e8f0 // FUNCTION: SHH360 0x82883cd8
{
	for (iterator iter = begin(); iter != end(); ++iter)
	{



		TRndTextureProcedureData* pData = *iter;
		delete pData;
	}


	Clear();
}

// FUNCTION: SHH 0x1106e9a0 ?Clear@?$TSList@PAUTRndTextureProcedureData@@@@QAEXXZ // FUNCTION: SHH360 0x82883c38
template void TSList<TRndTextureProcedureData*>::Clear();

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82883bf0 ??Diterator@?$TSList@PAUTRndTextureProcedureData@@@@QBAPAUTRndTextureProcedureData@@XZ
// FUNCTION: SHH360 0x82883c00 ??9iterator@?$TSList@PAUTRndTextureProcedureData@@@@QBAHU01@@Z
// FUNCTION: SHH360 0x82883c20 ??0iterator@?$TSList@PAUTRndTextureProcedureData@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82883c30 ??0iterator@?$TSList@PAUTRndTextureProcedureData@@@@QAA@PAU?$TNodeS_@PAUTRndTextureProcedureData@@@@@Z
// FUNCTION: SHH360 0x82883ca0 ?begin@?$TSList@PAUTRndTextureProcedureData@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82883cb0 ?end@?$TSList@PAUTRndTextureProcedureData@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x82883cc0 ??Eiterator@?$TSList@PAUTRndTextureProcedureData@@@@QAA?AU01@XZ
