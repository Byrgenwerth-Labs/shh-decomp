#include "RndMotionBlurAgent.h"
#ifdef _XBOX
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdAssert.h"
#include "../system/RndRenderTargetGroup.h"
#include "../system/RndDisplayManager.h"
#include <string.h>


static const char* gpMotionBlurVShaderNames[] =
{
	"VS_CalculateMotionS",
	"VS_CalculateMotionU"
};

static const char* gpMotionBlurPShaderNames[] =
{
	"PS_AddCameraVectors",
	"PS_ApplyTextureBlur",
	"PS_ApplyTexBlurNoCam",
	"PS_RenderModelVel",
	"PS_CopyBBufferAndMask",
	"PS_OverlayBlurAlpha"
};

static TRndVShader* gpMotionBlurVShaders[2] = {};
static TRndTexture* s_pMotionBlurBuffer = NULL;
static TRndTexture* s_pBlurRenderTarget = NULL;
static TRndTexture* s_pBackBufferCopy = NULL;
static TRndPShader* gpMotionBlurPShaders[6] = {};
static TRndVShader* gpPassThruVertexShader = NULL;
static TRndPShader* gpPassThruPixelShader = NULL;
float g_MotionBlurCorrectionFactor = 0.0f;
static int s_ActiveVelocityBuffer = 0;
static TRndRenderTargetGroup* s_pRenderTargetGroup = NULL;
static unsigned int gRefCounter = 0;
#endif



#ifdef _XBOX
#include "../system/RndCameraState.hpp"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../../../Standard/StdMathTransform.h"
#include "RndCamera.hpp"
#include "RndScene.h"
#include "../Geometry/RndModel.h"
#include "../Geometry/RndModel.hpp"
#include "../Geometry/RndGeometry.h"
#include "../Geometry/RndVtxFormat.h"
#include "../VisualHints/RndVisualHint_MotionBlurNudge.h"
#include "RndProcGeometryAgent.h"
#include "../../../Standard/StdMathTrig.h"
#endif










void TRndMotionBlurAgent::PreAllocateTextures() // FUNCTION: SHH 0x1110daa0 // STUB: SHH360 0x8292f690 // Half-resolution texture arguments still schedule differently.
{
#ifdef _XBOX
	ASSERTMSG(!s_pRenderTargetGroup, "We already have a texture group!");

	s_pRenderTargetGroup = TRndRenderTargetGroup::CreateAndOpen();
	if (s_pRenderTargetGroup)
	{
		TRndTexture* pBackBuffer = TRndDisplayManager::GetBackBufferRenderTarget();
		unsigned int width = pBackBuffer->Width();
		unsigned int height = pBackBuffer->Height();

		s_pMotionBlurBuffer = s_pRenderTargetGroup->PreAllocate("Motion blur buffer",
			width, height, 1, ST_TEXTUREDIMENSION_2D,
			RND_PIXELFORMAT_32BIT_INTEGER,
			RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);



		s_pBackBufferCopy = s_pRenderTargetGroup->PreAllocate("Motion blur backbuffer copy",
			(unsigned short)(width / 2), (unsigned short)(height / 2), 1, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER,
			RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);

		s_pBlurRenderTarget = s_pRenderTargetGroup->PreAllocate("Motion blur target",
			(unsigned short)(width / 2), (unsigned short)(height / 2), 1, ST_TEXTUREDIMENSION_2D,
			RND_PIXELFORMAT_32BIT_INTEGER,
			RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);

		s_pRenderTargetGroup->Close();
	}
#endif
}










TRndMotionBlurAgent::TRndMotionBlurAgent() // FUNCTION: SHH 0x1110dab0 // FUNCTION: SHH360 0x8292fe78
{
#ifdef _XBOX
	m_matrixCache = NULL;
	m_matrixCacheCount = 0;
	m_nextFreeMatrixCacheMatrix = 0;
	m_matrixCacheEntries = NULL;
	m_matrixCacheEntriesCount = 0;
	m_nextFreeMatrixCacheMatrixEntry = 0;
	m_enabled = false;
	m_cameraBlurMultiplier = 1.0f;
#endif
	InitLists(1, 0, 1);
#ifdef _XBOX
	if (!gRefCounter)
		LoadShaders();
	++gRefCounter;

	m_matrixCacheCount = 1024;
	m_matrixCache = new TMatrix4[m_matrixCacheCount];

	m_matrixCacheEntriesCount = 64;
	m_matrixCacheEntries = new MatrixCacheEntry[m_matrixCacheEntriesCount];
#endif
}


TRndMotionBlurAgent::~TRndMotionBlurAgent() // FUNCTION: SHH 0x1110db10 // FUNCTION: SHH360 0x8292ff58
{
#ifdef _XBOX
	m_matrixCacheCount = m_matrixCacheEntriesCount = 0;
	delete[] m_matrixCacheEntries;
	delete[] m_matrixCache;

	--gRefCounter;
	if (!gRefCounter)
	{
		UnloadShaders();

		delete s_pRenderTargetGroup;
		s_pRenderTargetGroup = NULL;
	}
#endif
}

#ifdef _XBOX
void TRndMotionBlurAgent::LoadShaders() // FUNCTION: SHH360 0x8292f830
{
	for (int i = 0; i < 6; ++i)
		gpMotionBlurPShaders[i] = TRndShaderLib::GetPShaderByName("BFX_FSMOTIONBLUR", gpMotionBlurPShaderNames[i]);

	for (int j = 0; j < 2; ++j)
		gpMotionBlurVShaders[j] = TRndShaderLib::GetVShaderByName("BFX_FSMOTIONBLUR", gpMotionBlurVShaderNames[j]);

	gpPassThruVertexShader = TRndShaderLib::GetVShaderByName("M_Common", "VS_Thru");
	gpPassThruPixelShader = TRndShaderLib::GetPShaderByName("M_Common", "PS_CopyCol");
}






void TRndMotionBlurAgent::UnloadShaders() // FUNCTION: SHH360 0x8292f8d8
{
	for (int i = 0; i < 6; ++i)
	{
		TRndShaderLib::ReleasePShader(gpMotionBlurPShaders[i]);
		gpMotionBlurPShaders[i] = NULL;
	}
	for (int j = 0; j < 2; ++j)
	{
		TRndShaderLib::ReleaseVShader(gpMotionBlurVShaders[j]);
		gpMotionBlurVShaders[j] = NULL;
	}

	TRndShaderLib::ReleaseVShader(gpPassThruVertexShader);
	gpPassThruVertexShader = NULL;
	TRndShaderLib::ReleasePShader(gpPassThruPixelShader);
	gpPassThruPixelShader = NULL;
}
#endif


void TRndMotionBlurAgent::ReadCameraData() // FUNCTION: SHH 0x1110db30 // FUNCTION: SHH360 0x8292ffe0
{
#ifdef _XBOX
	if (!m_enabled)
		return;

	if (TRndCameraState::GetCurrent()->IsReflection())
		return;




	m_oldCameraInfo = m_currentCameraInfo;
	m_currentCameraInfo.m_viewMatrix = TRndCameraState::GetViewMatrix();

	TMatrix4 inverseCurrentView;

	Matrix4Inverse(&inverseCurrentView, &m_currentCameraInfo.m_viewMatrix);
	Matrix4Mul(&m_viewMatrixDelta, &inverseCurrentView, &m_oldCameraInfo.m_viewMatrix);


	float elapsedTime = TRndDeviceManager::GetTimeDeltaSecs();
	float correctionFactor = 0.0f;
	if (elapsedTime > 0.0f)
		correctionFactor = (1.0f / 30.0f) / elapsedTime;
	if (correctionFactor >= 1.0f)
		correctionFactor = 1.0f;

	TVector pos = m_viewMatrixDelta.GetTranslation() * correctionFactor;
	TRotation rot = TQuat(m_viewMatrixDelta);
	rot.angle *= correctionFactor;
	m_viewMatrixDelta = TMatrix4(rot.ToMatrix(), pos);
	g_MotionBlurCorrectionFactor = correctionFactor;

	m_currentCameraInfo.m_projectionMatrix = TRndCameraState::GetProjectionMatrix();
	m_currentCameraInfo.m_viewport = TRndCameraState::GetHardwareViewport();

	TRndCameraState::GetDepthCoefficients(m_currentCameraInfo.m_depthCoefficients[0],
		m_currentCameraInfo.m_depthCoefficients[1],
		m_currentCameraInfo.m_depthCoefficients[2],
		m_currentCameraInfo.m_depthCoefficients[3]);

	m_currentCameraInfo.m_cameraMatrix = TRndCameraState::GetCameraMatrix();
	m_currentCameraInfo.m_transpossedWorldViewProjectionMatrix = TRndCameraState::GetShaderScreenMatrix();
	m_currentCameraInfo.m_transposedProjectionMatrix = TRndCameraState::GetShaderProjMatrix();

	m_currentCameraInfo.m_viewportConstants = TRndCameraState::GetViewportConstants();
	m_currentCameraInfo.m_viewportConstants.x = 1.0f / m_currentCameraInfo.m_viewportConstants.x;
	m_currentCameraInfo.m_viewportConstants.y = 1.0f / m_currentCameraInfo.m_viewportConstants.y;
	m_currentCameraInfo.m_viewportConstants.z = -m_currentCameraInfo.m_viewportConstants.z;
	m_currentCameraInfo.m_viewportConstants.w = -m_currentCameraInfo.m_viewportConstants.w;


	TRndCameraState::GetDepthMinMax(m_currentCameraInfo.m_depthMin, m_currentCameraInfo.m_depthMax);
#endif
}

void TRndMotionBlurAgent::Execute() // FUNCTION: SHH 0x1110db40 // FUNCTION: SHH360 0x82933d98
{
#ifdef _XBOX
	if (TRndCameraState::GetCurrent()->IsReflection())
		return;

	if (!m_enabled)
		return;

	TRndProfile::BeginGPUSample("Motion Blur model render");


	s_pRenderTargetGroup->Enable();


	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);



	ExecuteVelocityBufferConstruction();

	if (TRndDeviceManager::GetTimeDeltaSecs() != 0.0f)
	{


		ExecuteMatrixCopy();
	}

	TRndProfile::EndGPUSample();

	TRndProfile::BeginGPUSample("Motion Blur full screen pass");


	ExecuteFullScreenPass();

	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();


	s_pRenderTargetGroup->Disable();

	TRndProfile::EndGPUSample();
#endif
}


void TRndMotionBlurAgent::ExecuteVelocityBufferConstruction() // FUNCTION: SHH 0x1110db50 // STUB: SHH360 0x829327f8 // Indexed loads and depth mask operands differ.
{
#ifdef _XBOX
	s_pMotionBlurBuffer->BindDepth(TRndDisplayManager::GetDefaultDepthBuffer());
	s_pMotionBlurBuffer->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(s_pMotionBlurBuffer, true), true);


	TRndCameraState::SetViewport(m_currentCameraInfo.m_viewport, false, 0.0f, 1.0f);
	TRndDriver::ClearFrameBuffer(0xf, TColor(0, 0, 0, 0), 0.0f, 0);
	TRndCameraState::SetDepthMinMax(m_currentCameraInfo.m_depthMin, m_currentCameraInfo.m_depthMax);
	TRndCameraState::SetProjectionMtx(m_currentCameraInfo.m_projectionMatrix);
	TRndCameraState::SetCameraMtx(m_currentCameraInfo.m_cameraMatrix);


	TRndDriver::DepthTest_Set(true, true);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_GREATEREQUAL);
	static float depthSlope = -0.0f;
	static float depthBias = -64.0f;
	TRndDriver::ZBias_Set(depthBias, depthSlope);
	TRndDriver::BlendEnable_Set(true);
	TRndDriver::BlendFunc_Set(D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO, D3DBLEND_ONE, D3DBLENDOP_MAX, D3DBLEND_ONE);
	TRndDriver::SeparateAlphaBlendEnable_Set(true);


	TRndDriver::SetPixelShader(gpMotionBlurPShaders[3]);


	for (unsigned int index = 0; index < m_numInputLists; ++index)
	{
		TRndSceneList* pList = m_pInputLists[index];
		if (!pList)
			continue;
		static float modelBlurMultiplier[2] = { 1.0f, 1.0f };
		TRndDriver::SetVertexShaderConstant(10, modelBlurMultiplier, 0, 1, 1);

		for (TRndSceneLink* runner = pList->m_renderableList.GetHead(); runner; runner = runner->m_pNext)
		{
			if (runner->m_type != RND_SCENELINK_RENDERABLE)
				continue;
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
			if (pRenderable->GetRenderableType() != RND_RENDERABLE_MODEL)
				continue;

			static float vertexDisplacement[3] = { 0.0f, 0.0f, 0.0f };
			TRndDriver::SetVertexShaderConstant(1, vertexDisplacement, 0, 1, 1);

			TRndModel* pModel = static_cast<TRndModel*>(pRenderable);
			TRndBoneData* pBoneData = pModel->GetBoneData();
			if (pModel->IsInvisible())
				continue;


			TRndVisualHint* pHint = pModel->m_visualHints[RndOutBufferIndex].GetTemporaryHintHead();
			while (pHint)
			{
				if (pHint->GetType() == RND_VISUALHINT_MOTIONBLURNUDGE)
				{
					TRndVisualHint_MotionBlurNudge* pNudge = static_cast<TRndVisualHint_MotionBlurNudge*>(pHint);
					TRndDriver::SetVertexShaderConstant(1, &pNudge->m_nudge.x, 0, 1, 1);
				}
				pHint = pHint->m_pNext;
			}

























			MatrixCacheEntry* pEntry = GetEntryByRenderable(pModel);
			if (!pEntry)
				continue;


			if (pModel->IsSkinned())
				TRndDriver::SetVertexShader(gpMotionBlurVShaders[0]);
			else
				TRndDriver::SetVertexShader(gpMotionBlurVShaders[1]);

			for (int meshIdx = 0; meshIdx < pModel->GetNumMeshes(); ++meshIdx)
			{
				TRndMeshStatic* pMesh = pModel->GetMesh(meshIdx);
				if (pMesh->IsInvisible())
					continue;

				for (int geometryIdx = 0; geometryIdx < pMesh->GetNumGeometries(); ++geometryIdx)
				{
					TRndGeometry* pGeometry = pMesh->GetGeometry(geometryIdx);
					if (pGeometry->IsInvisible())
						continue;

					pGeometry->PrepareRender();



					unsigned int groupID = pGeometry->GetBoneGroupID();
					bool skip = false;
					if (groupID != 0xffffffff)
					{
						const unsigned int* indices = pBoneData->m_pBoneGroupIndices[groupID];
						int numBones = pBoneData->m_pBoneGroupIndexCounts[groupID];


						TProcessedSkinnedRenderable buffer;
						bool success = TRndProcGeometryAgent::MakeTemporarySkinningMatrixVertexBuffer(buffer, pModel->GetBoneMatrices(), indices, 2 * numBones, numBones);
						if (success)
						{
							TRndProcGeometryAgent::WriteMatricesIntoSkinningMatrixVertexBuffer(buffer,
								&m_matrixCache[pEntry->m_offsetIntoMatrixCache + 1], indices, numBones, numBones);

							unsigned int stream = pGeometry->GetNumVtxStreams();
							TRndDriver::SetStreamSource(stream, buffer.vbHandle, buffer.vbOffset, pGeometry->m_pVtxFormat->CalculateVtxSizeForStream(stream));
							float numBonesFloat = (float)numBones;
							TRndDriver::SetVertexShaderConstant(0, &numBonesFloat, 0, 1, 1);


							TRndCameraState::SetWorldMtx(NULL);
							const TMatrix4x4& screen = TRndCameraState::GetShaderScreenMatrix();
							TRndDriver::SetVertexShaderMatrix4x4(2, &pEntry->m_transposedWorldViewProjectionLastFrame.rx.x, 0, 1);
							TRndDriver::SetVertexShaderMatrix4x4(6, &screen.rx.x, 0, 1);
							const TMatrix4x4& worldView = TRndCameraState::GetShaderWorldViewMatrix();
							TRndDriver::SetVertexShaderMatrix4x4(19, &worldView.rx.x, 0, 1);
							TRndDriver::SetVertexShaderMatrix4x4(23, &pEntry->m_transposedWorldViewLastFrame.rx.x, 0, 1);
						}
						else
						{
							skip = true;
						}
					}
					else
					{

						TRndCameraState::SetWorldMtx(NULL);
						const TMatrix4x4& screen = TRndCameraState::GetShaderScreenMatrix();
						TRndDriver::SetVertexShaderMatrix4x4(2, &pEntry->m_transposedWorldViewProjectionLastFrame.rx.x, 0, 1);
						TRndDriver::SetVertexShaderMatrix4x4(6, &screen.rx.x, 0, 1);
						TMatrix4x4 temp(true), temp2(true);
						temp2 = pModel->GetWorldTransform();
						Matrix4x4Transpose(&temp, &temp2);
						TRndDriver::SetVertexShaderMatrix4x4(11, &temp.rx.x, 0, 1);
						temp2 = m_matrixCache[pEntry->m_offsetIntoMatrixCache];
						Matrix4x4Transpose(&temp, &temp2);
						TRndDriver::SetVertexShaderMatrix4x4(15, &temp.rx.x, 0, 1);
					}

					if (!skip)
						pGeometry->Render();
				}
			}
		}
	}






	TRndDriver::SetStreamSource(0, NULL, 0, 0);
	TRndDriver::SetStreamSource(1, NULL, 0, 0);
	TRndDriver::DisableTexture(0);
	TRndDriver::DisableTexture(1);
	TRndDriver::DisableTexture(2);

















#endif
}

void TRndMotionBlurAgent::ExecuteMatrixCopy() // FUNCTION: SHH 0x1110db60 // STUB: SHH360 0x82930358 // The list lookup reverses the lwzx operands.
{
#ifdef _XBOX

	m_nextFreeMatrixCacheMatrix = 0;
	m_nextFreeMatrixCacheMatrixEntry = 0;

	TRndCameraState::SetProjectionMtx(m_currentCameraInfo.m_projectionMatrix);
	TRndCameraState::SetCameraMtx(m_currentCameraInfo.m_cameraMatrix);






	for (unsigned int index = 0; index < m_numInputLists; ++index)
	{
		TRndSceneList* pList = m_pInputLists[index];
		if (!pList)
			continue;
		TRndSceneLink* runner = pList->m_renderableList.GetHead();
		while (runner)
		{
			if (runner->m_type == RND_SCENELINK_RENDERABLE)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
				if (pRenderable->GetRenderableType() == RND_RENDERABLE_MODEL)
				{
					TRndModel* pModel = static_cast<TRndModel*>(pRenderable);
					MatrixCacheEntry* pEntry = GetNewEntry();
					if (pEntry)
					{
						pEntry->m_associatedRenderable = pRenderable;
						pEntry->m_offsetIntoMatrixCache = m_nextFreeMatrixCacheMatrix;


						TMatrix4 worldTransform = pRenderable->GetTransformParent()->GetWorldTransform();
						PushMatrixOntoCache(&worldTransform, 1);


						TRndBoneData* pBoneData = pModel->GetBoneData();
						if (pBoneData)
						{
							pEntry->m_matrixCacheCount = 1 + pBoneData->m_numBones;
							if (pBoneData->m_numBones)
								PushMatrixOntoCache(pBoneData->m_pBoneMatrices[RndOutBufferIndex], pBoneData->m_numBones);
						}
						else
						{
							pEntry->m_matrixCacheCount = 1;
						}



						if (pModel->IsSkinned())
							TRndCameraState::SetWorldMtx(NULL);


						pEntry->m_transposedWorldViewProjectionLastFrame = TRndCameraState::GetShaderScreenMatrix();
						pEntry->m_transposedWorldViewLastFrame = TRndCameraState::GetShaderWorldViewMatrix();
					}
				}
			}
			runner = runner->m_pNext;
		}
	}
#endif
}

void TRndMotionBlurAgent::ExecuteFullScreenPass() // FUNCTION: SHH 0x1110db70 // STUB: SHH360 0x82930758 // Viewport size conversions and register allocation differ.
{
#ifdef _XBOX
	// Register names inferred from the motion blur shader constants.
	enum
	{
		PS_BLUR_COUNT = 0,
		PS_DEPTH_COEFFICIENTS = 1,
		PS_VIEWPORT = 2,
		PS_INV_PROJECTION_SCALES = 3,
		PS_PROJECTION = 4,
		PS_POSITION_ADJUSTMENT = 8,
		PS_VIEW_DELTA_PROJECTION = 9,
		PS_DEPTH_TOLERANCE = 13,
		PS_CAMERA_BLUR = 17,
		PS_RENDER_TARGET_SIZE = 18
	};

	static bool blurred = true;
	static float depthTestTolerance = -7.5f;
	static float blurCount = 8.0f;





	s_pBackBufferCopy->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(s_pBackBufferCopy, false), true);

	// The shader uses two components. The XDK still transfers a full register.
	float renderTargetSize[2];
	renderTargetSize[0] = (float)s_pBackBufferCopy->Width();
	renderTargetSize[1] = (float)s_pBackBufferCopy->Height();

	TRndDriver::SetPixelShader(gpMotionBlurPShaders[4]);
	TRndDriver::SetVertexShader(gpPassThruVertexShader);
	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::BlendEnable_Set(false);
	TRndDriver::StencilTestEnable_Set(false);
	TRndDriver::SetTexture(0, TRndDisplayManager::GetBackBufferRenderTarget());



	for (int i = 0; i < 3; ++i)
	{
		TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSU, D3DTADDRESS_MIRROR);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSV, D3DTADDRESS_MIRROR);
	}

	TRndDriver::SetPixelShaderConstant(PS_RENDER_TARGET_SIZE, renderTargetSize, 0, 1, 1);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);







	bool cameraBlur = MAbs(m_cameraBlurMultiplier) > 0.05f;





















	renderTargetSize[0] = (float)s_pBlurRenderTarget->Width();
	renderTargetSize[1] = (float)s_pBlurRenderTarget->Height();
	TRndDriver::SetPixelShaderConstant(PS_RENDER_TARGET_SIZE, renderTargetSize, 0, 1, 1);

	TRndDriver::SetPixelShaderConstant(PS_BLUR_COUNT, &blurCount, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_VIEWPORT, &m_currentCameraInfo.m_viewportConstants.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_DEPTH_TOLERANCE, &depthTestTolerance, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_DEPTH_COEFFICIENTS, m_currentCameraInfo.m_depthCoefficients, 0, 1, 1);


	float invProjectionScales[2];
	invProjectionScales[0] = 1.0f / m_currentCameraInfo.m_projectionMatrix.rx.x;
	invProjectionScales[1] = 1.0f / m_currentCameraInfo.m_projectionMatrix.ry.y;
	TRndDriver::SetPixelShaderConstant(PS_INV_PROJECTION_SCALES, invProjectionScales, 0, 1, 1);
	TRndDriver::SetPixelShaderMatrix4x4(PS_PROJECTION, &m_currentCameraInfo.m_transposedProjectionMatrix.rx.x, 0, 1);







	float vPosAdjustmentFactors[2] = { 0.0f, 0.0f };
	TRndDriver::SetPixelShaderConstant(PS_POSITION_ADJUSTMENT, vPosAdjustmentFactors, 0, 1, 1);


	TMatrix4x4 temp, temp2;
	temp2.Set(m_viewMatrixDelta);
	temp2 = temp2 * m_currentCameraInfo.m_projectionMatrix;
	Matrix4x4Transpose(&temp, &temp2);
	TRndDriver::SetPixelShaderMatrix4x4(PS_VIEW_DELTA_PROJECTION, &temp.rx.x, 0, 1);




	float cameraBlurFactors[2] = { blurCount, m_cameraBlurMultiplier };
	TRndDriver::SetPixelShaderConstant(PS_CAMERA_BLUR, cameraBlurFactors, 0, 1, 1);
	s_pBlurRenderTarget->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(TRndFrameBuffer(s_pBlurRenderTarget, false), true);
	if (cameraBlur)
		TRndDriver::SetPixelShader(gpMotionBlurPShaders[1]);
	else
		TRndDriver::SetPixelShader(gpMotionBlurPShaders[2]);
	TRndDriver::BlendEnable_Set(false);

	TRndDriver::SetTexture(0, s_pBackBufferCopy);
	if (cameraBlur)
		TRndDriver::SetDepthTexture(1, TRndDisplayManager::GetDefaultDepthBuffer(), false);

	TRndDriver::SetTexture(2, s_pMotionBlurBuffer);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);



	TRndCameraState::SetRenderTarget(TRndFrameBuffer(TRndDisplayManager::GetBackBufferRenderTarget(), false), true);
	TRndCameraState::SetViewport(m_currentCameraInfo.m_viewport, false, 0.0f, 1.0f);


	if (blurred)
		TRndDriver::SetPixelShader(gpMotionBlurPShaders[5]);
	else
		TRndDriver::SetPixelShader(gpPassThruPixelShader);

	TRndDriver::BlendEnable_Set(true);
	TRndDriver::BlendFunc_Set(D3DBLEND_SRCALPHA, D3DBLENDOP_ADD, D3DBLEND_INVSRCALPHA,
		D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);

	TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);

	TRndDriver::SetTexture(0, s_pBlurRenderTarget);

	for (int i = 0; i < 3; ++i) // The original sets stage zero on every iteration.
	{
		TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_MIRROR);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_MIRROR);
	}
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);

	for (int i = 0; i < 3; ++i)
		TRndDriver::DisableTexture(i);
#endif
}
TRndMotionBlurAgent::MatrixCacheEntry* TRndMotionBlurAgent::GetNewEntry() // FUNCTION: SHH 0x1110db80 // FUNCTION: SHH360 0x8292f960
{
#ifdef _XBOX
	if (m_nextFreeMatrixCacheMatrixEntry >= m_matrixCacheEntriesCount) {
		Warning(WARNING_Programming, "Ran out of space in the motion blur matrix cache entry pool. You're either rendering too many motion blurred models, or the pool size is too conservative");
		return NULL;
	}
	m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry].m_associatedRenderable = NULL;
	m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry].m_matrixCacheCount = 0;
	m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry].m_offsetIntoMatrixCache = -1;
	++m_nextFreeMatrixCacheMatrixEntry;
	return &m_matrixCacheEntries[m_nextFreeMatrixCacheMatrixEntry - 1];
#else
	return 0;
#endif
}
void TRndMotionBlurAgent::PushMatrixOntoCache(const TMatrix4* data, const int count) // FUNCTION: SHH 0x1110db90 // FUNCTION: SHH360 0x8292fa80
{
#ifdef _XBOX
	if (m_nextFreeMatrixCacheMatrix + count > m_matrixCacheCount)
	{
		Warning(WARNING_Programming, "Ran out of space in the motion blur matrix cache. You're either rendering too many motion blurred skinned models, or the pool size is too conservative");
		return;
	}
	memcpy(&m_matrixCache[m_nextFreeMatrixCacheMatrix], data, count * sizeof(TMatrix4));
	m_nextFreeMatrixCacheMatrix += count;
#endif
}
TRndMotionBlurAgent::MatrixCacheEntry* TRndMotionBlurAgent::GetEntryByRenderable(const TRndRenderable* renderable) // FUNCTION: SHH 0x1110dba0 // FUNCTION: SHH360 0x8292fb48
{
#ifdef _XBOX
	for (int i = 0; i < m_nextFreeMatrixCacheMatrixEntry; ++i)
		if (m_matrixCacheEntries[i].m_associatedRenderable == renderable)
			return &m_matrixCacheEntries[i];

#endif
	return 0;
}
// FUNCTION: SHH 0x1110dc00 // FUNCTION: SHH360 0x829327a8

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x8292f7d0 ??0CameraInfo@TRndMotionBlurAgent@@QAA@XZ
// FUNCTION: SHH360 0x8292f490 ?GetTimeDeltaSecs@TRndDeviceManager@@SAMXZ
// FUNCTION: SHH360 0x8292f4a0 ?GetBackBufferRenderTarget@TRndDisplayManager@@SAPAUTRndTexture@@XZ
// FUNCTION: SHH360 0x8292f4b0 ?GetBoneMatrices@TRndDynamicRenderable@@QBAPAUTMatrix4@@XZ
// FUNCTION: SHH360 0x8292f530 ??0TProcessedSkinnedRenderable@@QAA@XZ
// FUNCTION: SHH360 0x8292f548 ?SetCameraMtx@TRndCameraState@@SAXABUTMatrix4@@@Z
// FUNCTION: SHH360 0x8292f5b0 ?GetDepthMinMax@TRndCameraState@@SAXAAM0@Z
// FUNCTION: SHH360 0x8292f5d0 ?GetViewMatrix@TRndCameraState@@SAABUTMatrix4@@XZ
// FUNCTION: SHH360 0x8292f5f0 ?GetViewportConstants@TRndCameraState@@SAABUTVector4@@XZ
// FUNCTION: SHH360 0x8292f600 ?GetProjectionMatrix@TRndCameraState@@SAABUTMatrix4x4@@XZ
// FUNCTION: SHH360 0x8292f7d8 ??0MatrixCacheEntry@TRndMotionBlurAgent@@QAA@XZ
// FUNCTION: SHH360 0x8292fb98 ?CalcDepthRangeCoeffs@TRndCameraState@@CAXXZ
// FUNCTION: SHH360 0x8292fcc8 ?SetProjectionMtx@TRndCameraState@@SAXABUTMatrix4x4@@@Z
// FUNCTION: SHH360 0x8292f038 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x8292f068 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x8292f328 static D3DDevice_SetTexture_Inline
// FUNCTION: SHH360 0x8292f3d0 static D3DDevice_SetPixelShaderConstantF1
// FUNCTION: SHH360 0x8292f430 static D3DDevice_SetVertexShaderConstantF
// FUNCTION: SHH360 0x8292f460 static D3DDevice_SetPixelShaderConstantF
// FUNCTION: SHH360 0x8292f658 static ?GetInternalTextureStageIndex@@YAII@Z
// FUNCTION: SHH360 0x8292f7e0 ??_GTRndRenderTargetGroup@@QAAPAXI@Z
