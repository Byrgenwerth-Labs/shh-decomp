#include "RndProcTextureAgent.h"
#include "../material/RndTextureProcedureManager.h"




TRndDynamicTextureAgent::TRndDynamicTextureAgent() // FUNCTION: SHH 0x11123050 // FUNCTION: SHH360 0x82942bb0
{
	InitLists(1, 0, 1);
}


TRndDynamicTextureAgent::~TRndDynamicTextureAgent() // FUNCTION: SHH 0x111230b0 // FUNCTION: SHH360 0x82942c00
{
}




void TRndDynamicTextureAgent::ExecuteProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x111230d0 // FUNCTION: SHH360 0x82942c10
{
}



















void TRndDynamicTextureAgent::ProcessProcedureList(TRndTextureProcedureList* pProcedureList, TRndRenderable* pRenderable, TRndTextureProcedureSharingType sharingLevel) // FUNCTION: SHH 0x111230e0 // FUNCTION: SHH360 0x82942c18
{
}









































void TRndDynamicTextureAgent::ProcessProceduralTexturesForMaterial(TRndMaterial* pMaterial, TRndRenderable* pRenderable) // FUNCTION: SHH 0x111230f0 // FUNCTION: SHH360 0x82942c20
{
}











void TRndDynamicTextureAgent::ProcessProceduralTextures(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11123100 // FUNCTION: SHH360 0x82942c28
{
}
























void TRndDynamicTextureAgent::ProcessProceduralTextures(TRndModel* pModel) // FUNCTION: SHH 0x11123110 // FUNCTION: SHH360 0x82942c30
{
}




















void TRndDynamicTextureAgent::Execute() // FUNCTION: SHH 0x11123120 // FUNCTION: SHH360 0x82942c38
{
	TRndTextureProcedureManager::Update();
}



























































// FUNCTION: SHH 0x11123180 // FUNCTION: SHH360 0x82942c60
