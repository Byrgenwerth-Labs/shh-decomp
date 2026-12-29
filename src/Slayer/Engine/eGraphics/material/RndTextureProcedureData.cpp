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
