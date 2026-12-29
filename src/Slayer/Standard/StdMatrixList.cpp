#include "StdMatrixList.h"

TParticlePool<TMatrix4List::TMatrix4Data> TMatrix4List::s_FixedMatrix4PoolMgr;
TMatrix4List::TMatrix4Data* TMatrix4List::s_pFixedMatrix4Pool = 0;
int TMatrix4List::s_nFixedMatrix4Count = 0;
int TMatrix4List::s_nPeakUsed = 0;
int TMatrix4List::s_nActive = 0;
// FUNCTION: SHH360 0x827cef30 ??1?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@QAA@XZ
// FUNCTION: SHH360 0x827cef88 ??0?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@QAA@H@Z

// FUNCTION: SHH360 0x83193b38 static ??__E?s_FixedMatrix4PoolMgr@TMatrix4List@@2U?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@A@@YAXXZ
// FUNCTION: SHH360 0x832df740 static ??__F?s_FixedMatrix4PoolMgr@TMatrix4List@@2U?$TParticlePool@UTMatrix4Data@TMatrix4List@@@@A@@YAXXZ
