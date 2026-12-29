#include "RndTextureProcedure_ProjectedDamage.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../Scene/RndCamera.hpp"
#include "../system/RndCameraState.hpp"
#include "../system/RndDriver.h"
#include "../Geometry/RndImm.h"
#include "../Geometry/RndImm.hpp"
#include "../Helpers/Rnd2DPrim.h"
#include "../Scene/RndScene.h"
#include "RndDynamicTextureManager.h"
#include "../Geometry/RndModel.h"
#include "RndTexture.h"






TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage() // FUNCTION: SHH 0x1107bc60 // FUNCTION: SHH360 0x82897240
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_ResultRenderTarget(0), m_RenderInstructionsIndex(0)
{
}




TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage(TResource<TRndModel> model, TRndDynamicTexture* renderTarget) // FUNCTION: SHH 0x1107bd70 // FUNCTION: SHH360 0x82897458
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_Model(model), m_ResultRenderTarget(renderTarget), m_RenderInstructionsIndex(0)
{
}






TRndTextureProcedure_ProjectedDamage::TRndTextureProcedure_ProjectedDamage(TResource<TRndModel> model, TArray<int> meshIndices, TArray<int> materialIndices, TRndDynamicTexture* renderTarget) // FUNCTION: SHH 0x1107be70 // FUNCTION: SHH360 0x82897b20
	: TRndTextureProcedure(TYPE_PROJECTEDDAMAGE, 1, TIDString("UnNamed")), m_Model(model), m_MeshIndices(meshIndices), m_MaterialIndices(materialIndices), m_ResultRenderTarget(renderTarget), m_RenderInstructionsIndex(0)
{
}

TRndTextureProcedure_ProjectedDamage::~TRndTextureProcedure_ProjectedDamage() // FUNCTION: SHH 0x1107bf90 // FUNCTION: SHH360 0x82897578
{
}



void TRndTextureProcedure_ProjectedDamage::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x1107c030 // FUNCTION: SHH360 0x828956e0
{
#ifdef _XBOX
	m_RenderInstructionsIndex = !m_RenderInstructionsIndex;
#endif
}



void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionClear(const TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c040 // FUNCTION: SHH360 0x82895990
{
	static TRndCamera camera2D(0xC);
	TRndCameraState::PushCurrent(&camera2D);
	TRndCameraState::BeginContext(0, false);
	TRndFrameBuffer fb(m_ResultRenderTarget->GetTexture(), true);
	TRndCameraState::SetRenderTarget(fb, true);
	TRndDriver::ClearFrameBuffer(1, instruction.m_ClearColor, 0.0f, 0);
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
}

void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionRectangle(TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c140 // FUNCTION: SHH360 0x828961e8
{
	static TRndCamera camera2D(0xC);
	TRndCameraState::PushCurrent(&camera2D);
	TRndCameraState::BeginContext(0, false);
#ifdef _XBOX
	TRndCameraState::SetRenderTarget(m_ResultRenderTarget->GetTexture(), true);
#else
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(m_ResultRenderTarget->GetTexture(), true), true);
#endif
	TRndImm::SetMaterial(instruction.m_Texture, 7, RND_FINALBLEND_ADD_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
	TRndImmStreamAPI* pStream = TRndImm::Begin(TRndScene::GetDefaultUI2DListID(), 1, 4, RND2DCOORD_VIRTUAL, 3);
	if (pStream)
	{
		TVector verts[4] =
		{
			TVector(instruction.m_Rectangle.x, instruction.m_Rectangle.y, 0.0f),
			TVector(instruction.m_Rectangle.x + instruction.m_Rectangle.width, instruction.m_Rectangle.y, 0.0f),
			TVector(instruction.m_Rectangle.x, instruction.m_Rectangle.y + instruction.m_Rectangle.height, 0.0f),
			TVector(instruction.m_Rectangle.x + instruction.m_Rectangle.width, instruction.m_Rectangle.y + instruction.m_Rectangle.height, 0.0f)
		};
		static TVector2 uvs[4] =
		{
			TVector2(0.0f, 0.0f),
			TVector2(1.0f, 0.0f),
			TVector2(0.0f, 1.0f),
			TVector2(1.0f, 1.0f)
		};
		for (int i = 0; i < 4; ++i)
		{
			pStream->SetPosition(verts[i]);
			pStream->SetColor(TColor(255, 255, 255, 255));
			pStream->SetUV(uvs[i]);
			pStream->Next();
		}
		TRndImm::EndAndRenderNow();
	}
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
}





void TRndTextureProcedure_ProjectedDamage::ExecuteInstructionProjection(TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c560 // FUNCTION: SHH360 0x82896da0
{
	ASSERTMSG(m_Model.IsPtrValid(), "Attempted to execute a TRndTextureProcedure_ProjectedDamage Projection instruction without a valid model");
	if (!m_Model.IsPtrValid())
		return;
	m_ModelRenderer.m_Model = m_Model.GetPtr();
	m_ModelRenderer.m_MappingChannel = 2;
	m_ModelRenderer.m_RenderTarget = m_ResultRenderTarget;
	m_ModelRenderer.m_Texture = instruction.m_Texture.GetPtr();
	m_ModelRenderer.m_ProjectionMatrix = instruction.m_ProjectionMatrix;
	m_ModelRenderer.m_BlendType = instruction.m_BlendType;
	m_ModelRenderer.Execute(m_MeshIndices, m_MaterialIndices);
}



void TRndTextureProcedure_ProjectedDamage::ExecuteUpdate() // FUNCTION: SHH 0x1107c770 // FUNCTION: SHH360 0x82897628
{
	ASSERTMSG(m_ResultRenderTarget != NULL, "TRndTextureProcedure_ProjectedDamage asked to execute without a valid render target");


	if (m_ResultRenderTarget == 0)
	{
		return;
	}
	for (Instruction* pInstruction = m_Instructions[m_RenderInstructionsIndex].Begin();
		 pInstruction != m_Instructions[m_RenderInstructionsIndex].End(); ++pInstruction)
	{
		switch (pInstruction->m_InstructionType)
		{
		case Instruction::Projection:
			ExecuteInstructionProjection(*pInstruction);
			break;
		case Instruction::Clear:
			ExecuteInstructionClear(*pInstruction);
			break;
		case Instruction::Rectangle:
			ExecuteInstructionRectangle(*pInstruction);
			break;
		}
	}
	m_Instructions[m_RenderInstructionsIndex].Clear();


}


void TRndTextureProcedure_ProjectedDamage::PushInstruction(const TRndTextureProcedure_ProjectedDamage::Instruction& instruction) // FUNCTION: SHH 0x1107c8e0 // FUNCTION: SHH360 0x82897c70
{
#ifdef _XBOX
	int index = !m_RenderInstructionsIndex;
#else
	int index = m_RenderInstructionsIndex;
#endif
	
	if (m_Instructions[index].Length() > 128)
	{
		Warning(WARNING_Programming, "TRndTextureProcedure_ProjectedDamage Instruction list growing very large, is this intentional?");
	}
	m_Instructions[index].Add(instruction);
}





// Compiler-generated in this object:
// FUNCTION: SHH 0x1107ced0 ??_ETRndTextureProcedure_ProjectedDamage@@UAEPAXI@Z // FUNCTION: SHH360 0x828977e0
// FUNCTION: SHH 0x1107d7a0 ??_E?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82897050

// FUNCTION: SHH 0x1107d050 ??0?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAE@XZ // FUNCTION: SHH360 0x828956f8
// FUNCTION: SHH 0x1107d0d0 ??1?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAE@XZ // FUNCTION: SHH360 0x82896f28
// FUNCTION: SHH 0x1107d1e0 ?Clear@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXXZ // FUNCTION: SHH360 0x82896fa0
// FUNCTION: SHH 0x1107d280 ?OnHeapSwitch@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEXXZ // FUNCTION: SHH360 0x82895750
// FUNCTION: SHH 0x1107d2c0 ?OnHeapReset@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@UAEXXZ // FUNCTION: SHH360 0x82896fe8
// FUNCTION: SHH 0x1107d3a0 ?Add@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEHABVInstruction@TRndTextureProcedure_ProjectedDamage@@@Z // FUNCTION: SHH360 0x82897a60
// FUNCTION: SHH 0x1107d7e0 ?Expand@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@AAEXH@Z // FUNCTION: SHH360 0x828979b8
// FUNCTION: SHH 0x1107d880 ?MoveToNewBuffer@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@AAEXXZ // FUNCTION: SHH360 0x82897830
// FUNCTION: SHH 0x1107d900 ?SetAllocLength@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXH@Z // FUNCTION: SHH360 0x828978c0
// FUNCTION: SHH 0x1107da60 ?Allocate@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@CAPAVInstruction@TRndTextureProcedure_ProjectedDamage@@H@Z // FUNCTION: SHH360 0x828957a8
// FUNCTION: SHH 0x1107dab0 ??$UninitializedCopy@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00@Z // FUNCTION: SHH360 0x82897780
// FUNCTION: SHH 0x1107dc40 ?Erase@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAEXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@0@Z // FUNCTION: SHH360 0x82896108
// FUNCTION: SHH 0x1107dd50 ??$Move@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00@Z // FUNCTION: SHH360 0x828977b0

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82895630 ?GetMaterial@TRndImmGeometry@@QAAAAU?$TResource@UTRndMaterial@@@@XZ
// FUNCTION: SHH360 0x82895770 ?Length@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QBAHXZ
// FUNCTION: SHH360 0x82895778 ?Begin@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAAPAVInstruction@TRndTextureProcedure_ProjectedDamage@@XZ
// FUNCTION: SHH360 0x82895780 ?End@?$TArray@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@QAAPAVInstruction@TRndTextureProcedure_ProjectedDamage@@XZ
// FUNCTION: SHH360 0x82895798 ?IsPtrType@?$type_utils@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@SA_NXZ
// FUNCTION: SHH360 0x828957a0 ?IsInGlobalHeap@?$type_utils@VInstruction@TRndTextureProcedure_ProjectedDamage@@@@SA_NABVInstruction@TRndTextureProcedure_ProjectedDamage@@@Z
// FUNCTION: SHH360 0x828957d0 ??$DestroyOpt@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@@detail@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82896100 ??$Destroy@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@0@Z
// FUNCTION: SHH360 0x828961d0 ??$placement_new@VInstruction@TRndTextureProcedure_ProjectedDamage@@V12@@@YAPAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAXABV01@@Z
// FUNCTION: SHH360 0x828970a0 ??$UninitializedCopyOpt@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@detail@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82897170 ??$MoveOpt@PAVInstruction@TRndTextureProcedure_ProjectedDamage@@PAV12@@detail@opt@@YAXPAVInstruction@TRndTextureProcedure_ProjectedDamage@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH360 0x82895618 static D3DDevice_SetRenderState
// FUNCTION: SHH360 0x82895638 ?SetUV@TRndImmStreamAPI@@QAAXABUTVector2@@@Z
// FUNCTION: SHH360 0x832dfbf0 static ??__Fcamera2D@?1??ExecuteInstructionClear@TRndTextureProcedure_ProjectedDamage@@AAAXABVInstruction@1@@Z@YAXXZ
// FUNCTION: SHH360 0x832dfc00 static ??__Fcamera2D@?1??ExecuteInstructionRectangle@TRndTextureProcedure_ProjectedDamage@@AAAXAAVInstruction@1@@Z@YAXXZ
