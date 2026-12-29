#include "../../../Standard/StdDynArray.hpp"
#include "RndTextureProcedure_DynamicWater.h"
#include "RndDynamicTextureManager.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "StdMem_Track.h"

#ifdef _XBOX
static unsigned int gs_ShaderReferenceCount = 0;
static TRndPShader* gs_pUpdateWaterSimPixelShader = NULL;
static TRndPShader* gs_pInitializeTexturesPixelShader = NULL;
static TRndPShader* gs_pUpdateHeightmapPixelShader = NULL;
static TRndPShader* gs_pPerturbWaterPixelShader = NULL;
#else
static unsigned int gs_ShaderReferenceCount;
static TRndPShader* gs_pUpdateWaterSimPixelShader;
static TRndPShader* gs_pInitializeTexturesPixelShader;
static TRndPShader* gs_pUpdateHeightmapPixelShader;
static TRndPShader* gs_pPerturbWaterPixelShader;
#endif

#include "../system/RndCameraState.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "StdStatistics.h"
#include "StdSimple.h"
#include "StdColor.h"
#include "../ViewportFX/RndVFXManager.h"
#include "../Scene/RndCamera.hpp"
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"
#include "../Geometry/RndModel.h"
#include "../../../Standard/StdContainerManager.h"
static TRndCamera gs_projectionCamera;























TRndTextureProcedure_DynamicWater::TRndTextureProcedure_DynamicWater() // FUNCTION: SHH 0x11079900 // STUB: SHH360 0x82891740
	: TRndTextureProcedure(TYPE_DYNAMICWATER, 0, TIDString("UnNamed")), m_bInitialized(false),
	  m_TimeStep(1.0f / 60.0f), m_WaveSpeed(0.1f), m_WaterFriction(0.001f), m_VertexDisplacementScale(1.0f),
	  m_GravityDampening(0.995f), m_ReflectionDampening(1.0f), m_SimulationBounds(30.0f), m_SubframeCount(3),
	  m_waterSimTextureFormat(RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_512x512),
	  m_waterHeightfieldTextureFormat(RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_512x512),
	  m_pPreviousSimTexture(0), m_pCurrentSimTexture(0), m_pCurrentHeightmap(0), m_NumSplats(0)
{ m_pInitializingTexture = TRndTexture::CreateFromAsset("black"); m_pDampeningTexture = TRndTexture::CreateFromAsset("white"); }

TRndTextureProcedure_DynamicWater::~TRndTextureProcedure_DynamicWater() // FUNCTION: SHH 0x11079af0 // FUNCTION: SHH360 0x82894e10
{
	Release();
}



TRndTextureProcedure* TRndTextureProcedure_DynamicWater::CreateInstance() const // FUNCTION: SHH 0x11079b60 // FUNCTION: SHH360 0x82891968
{
	TRndTextureProcedure_DynamicWater* pInstance = new TRndTextureProcedure_DynamicWater;
	CopyBase(this, pInstance);
	return pInstance;
}








void TRndTextureProcedure_DynamicWater::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x110798e0 // FUNCTION: SHH360 0x828913a0
{
	TRndTextureProcedure::XML_Serialize(formatter);
}




void TRndTextureProcedure_DynamicWater::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11079bf0 // FUNCTION: SHH360 0x828913a8
{
#ifdef _XBOX
	// The prototype copies the buffered entries back before publishing the count.
	for (unsigned int i = 0; i < m_NumSplats; ++i)
		m_Splats[i] = m_SplatsBuffered[i];
	m_NumSplatsBuffered = m_NumSplats;
	m_NumSplats = 0;
#endif
}




void TRndTextureProcedure_DynamicWater::SetSimulationTimeStep(float time) // FUNCTION: SHH 0x11079c00 // FUNCTION: SHH360 0x82891408
{
	if (time != 0.0)
		m_TimeStep = 1.0f / 6.0f;
	else
		m_TimeStep = 0.0f;
}













void TRndTextureProcedure_DynamicWater::SetWaterFriction(float friction) // FUNCTION: SHH 0x11079c50 // FUNCTION: SHH360 0x82891428
{
	m_WaterFriction = friction;
}

void TRndTextureProcedure_DynamicWater::SetGravityDampening(float gravity) // FUNCTION: SHH 0x11079c70 // FUNCTION: SHH360 0x82891430
{
	m_GravityDampening = gravity;
}

void TRndTextureProcedure_DynamicWater::SetReflectionDampening(float reflection) // FUNCTION: SHH 0x11079c90 // FUNCTION: SHH360 0x82891438
{
	m_ReflectionDampening = reflection;
}

void TRndTextureProcedure_DynamicWater::SetWaveSpeed(float waveSpeed) // FUNCTION: SHH 0x11079cb0 // FUNCTION: SHH360 0x82891440
{
	m_WaveSpeed = waveSpeed;
}

void TRndTextureProcedure_DynamicWater::SetSimulationSubframeCount(int subframes) // FUNCTION: SHH 0x11079cd0 // FUNCTION: SHH360 0x82891448
{
	m_SubframeCount = subframes < 1 ? 1 : (subframes > 6 ? 6 : subframes);
}


static void ClearSurface(TRndTexture* pDest) // FUNCTION: SHH 0x11079de0 static ClearSurface // FUNCTION: SHH360 0x828919d8 static ?ClearSurface@@YAXPAUTRndTexture@@@Z
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);
	pDest->SetDiscardFlag();
	TRndFrameBuffer fb(pDest, true);
	TRndCameraState::SetRenderTarget(fb, true);
	TRndCameraState::SetViewport(TRectangle(0.0f, 0.0f, pDest->Width(), pDest->Height()), false, 0.0f, 1.0f);
	enum { ClearAllColorTargets = 0xF };
	TRndDriver::ClearFrameBuffer(ClearAllColorTargets, TColor(0, 0, 0, 0), 0.0f, 0);
	TRndCameraState::EndContext();
	TRndCameraState::SetRenderTarget(NULL, true);
	TRndCameraState::PopCurrent();
}







void TRndTextureProcedure_DynamicWater::SetControlTextures(TResource<TRndTexture> initializingTexture, TResource<TRndTexture> dampeningTexture) // FUNCTION: SHH 0x11079d20 // FUNCTION: SHH360 0x82891478
{
	m_pInitializingTexture = initializingTexture;
	m_pDampeningTexture = dampeningTexture;
}



void TRndTextureProcedure_DynamicWater::Init() // FUNCTION: SHH 0x11079d40 // FUNCTION: SHH360 0x828926f0
{
	if (m_bInitialized)
		return;
	m_bInitialized = true;
	LoadShaders();
	m_pPreviousSimTexture = TRndDynamicTextureManager::AcquireTexture(m_waterSimTextureFormat);
	m_pCurrentSimTexture = TRndDynamicTextureManager::AcquireTexture(m_waterSimTextureFormat);
	ClearSurface(m_pPreviousSimTexture->GetTexture());
	ClearSurface(m_pCurrentSimTexture->GetTexture());
	m_pCurrentHeightmap = TRndDynamicTextureManager::AcquireTexture(m_waterHeightfieldTextureFormat);
}








void TRndTextureProcedure_DynamicWater::Release() // FUNCTION: SHH 0x11079f30 // FUNCTION: SHH360 0x82892770
{
	if (!m_bInitialized)
		return;
	m_bInitialized = false;
	if (m_pPreviousSimTexture)
		TRndDynamicTextureManager::ReleaseTexture(m_pPreviousSimTexture);
	if (m_pCurrentSimTexture)
		TRndDynamicTextureManager::ReleaseTexture(m_pCurrentSimTexture);
	if (m_pCurrentHeightmap)
		TRndDynamicTextureManager::ReleaseTexture(m_pCurrentHeightmap);
	UnloadShaders();
}






void TRndTextureProcedure_DynamicWater::LoadShaders() // FUNCTION: SHH 0x11079fa0 // FUNCTION: SHH360 0x82891488
{
	if (gs_ShaderReferenceCount == 0)
	{
		gs_pUpdateWaterSimPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_UpdateWaterSim");
		gs_pInitializeTexturesPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_InitializeTextures");
		gs_pUpdateHeightmapPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_UpdateHeightmap");
		gs_pPerturbWaterPixelShader = TRndShaderLib::GetPShaderByName("Water", "PS_PerturbWater");
	}
	++gs_ShaderReferenceCount;
}



void TRndTextureProcedure_DynamicWater::UnloadShaders() // FUNCTION: SHH 0x1107a020 // FUNCTION: SHH360 0x82891530
{




	ASSERT(gs_ShaderReferenceCount >= 0);
	if (--gs_ShaderReferenceCount == 0)
	{
		TRndShaderLib::ReleasePShader(gs_pUpdateWaterSimPixelShader);
		TRndShaderLib::ReleasePShader(gs_pInitializeTexturesPixelShader);
		TRndShaderLib::ReleasePShader(gs_pUpdateHeightmapPixelShader);
		TRndShaderLib::ReleasePShader(gs_pPerturbWaterPixelShader);
	}
}

TRndTexture* TRndTextureProcedure_DynamicWater::GetCurrentHeightmap() // FUNCTION: SHH 0x1107a0b0 // FUNCTION: SHH360 0x82891590
{
	return m_pCurrentHeightmap->GetTexture();
}



TRndTexture* TRndTextureProcedure_DynamicWater::GetCurrentSimulationTexture() // FUNCTION: SHH 0x1107a0d0 // FUNCTION: SHH360 0x828915a0
{
	return m_pCurrentSimTexture->GetTexture();
}



TRndTexture* TRndTextureProcedure_DynamicWater::GetPreviousSimulationTexture() // FUNCTION: SHH 0x1107a0f0 // FUNCTION: SHH360 0x828915b0
{
	return m_pPreviousSimTexture->GetTexture();
}












void TRndTextureProcedure_DynamicWater::UpdateSimTextures() // FUNCTION: SHH 0x1107a110 // FUNCTION: SHH360 0x828927e0
{

	TRndDynamicTexture* pRenderTarget = TRndDynamicTextureManager::AcquireTexture(m_waterSimTextureFormat);

	{

		TRndCameraState::PushCurrent(0);
		TRndCameraState::BeginContext(0, false);


		pRenderTarget->GetTexture()->SetDiscardFlag();


#ifdef _XBOX
		TRndCameraState::SetRenderTarget(pRenderTarget->GetTexture(), true);
#else
		TRndCameraState::SetRenderTarget(TRndFrameBuffer(pRenderTarget->GetTexture(), true), true);
#endif


		TRndDriver::SetTexture(0, m_pCurrentSimTexture->GetTexture());
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);


		TRndDriver::SetTexture(1, m_pPreviousSimTexture->GetTexture());
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSU, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSV, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(1, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(1, RND_SMP_MINFILTER, D3DTEXF_POINT);


		if (m_pDampeningTexture.IsPtrValid())
			TRndDriver::SetTexture(2, m_pDampeningTexture.GetPtr());
		TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSU, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(2, RND_SMP_ADDRESSV, D3DTADDRESS_WRAP);
		TRndDriver::SetSamplerState(2, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(2, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(2, RND_SMP_MINFILTER, D3DTEXF_LINEAR);


		TRndDriver::BlendEnable_Set(false);
		TRndDriver::AlphaTestEnable_Set(false);
		TRndDriver::CullMode_Set(D3DCULL_NONE);
		TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);


		TRndDriver::SetPixelShader(gs_pUpdateWaterSimPixelShader);


		float invRenderTargetWidthHeight[2];

#ifdef _XBOX
		invRenderTargetWidthHeight[0] = 1.0f / (float)pRenderTarget->GetTexture()->Width();
		invRenderTargetWidthHeight[1] = 1.0f / (float)pRenderTarget->GetTexture()->Height();
#else
		invRenderTargetWidthHeight[0] = 1.0 / (float)pRenderTarget->GetTexture()->Width();
		invRenderTargetWidthHeight[1] = 1.0 / (float)pRenderTarget->GetTexture()->Height();
#endif

		TRndDriver::SetPixelShaderConstant(0x68, invRenderTargetWidthHeight, 0, 1, 1);




		float verletFriction[2];

#ifdef _XBOX
		verletFriction[0] = 2.0f - m_WaterFriction;
		verletFriction[1] = 1.0f - m_WaterFriction;
#else
		verletFriction[0] = 2.0 - m_WaterFriction;
		verletFriction[1] = 1.0 - m_WaterFriction;
#endif

		TRndDriver::SetPixelShaderConstant(0x69, verletFriction, 0, 1, 1);

		float temp = m_GravityDampening;
		TRndDriver::SetPixelShaderConstant(0x6a, &temp, 0, 1, 1);

#ifdef _XBOX
		temp = 1.0f - m_ReflectionDampening;
		temp = (temp < 0.0f) ? 0.0f : ((temp > 1.0f) ? 1.0f : temp);
#else
		temp = 1.0 - m_ReflectionDampening;
		temp = (temp < 0.0) ? 0.0f : ((temp > 1.0) ? 1.0f : temp);
#endif
		TRndDriver::SetPixelShaderConstant(0x6b, &temp, 0, 1, 1);

		TRndDriver::SetPixelShaderConstant(0x6c, &m_WaveSpeed, 0, 1, 1);

		temp = m_TimeStep / m_SubframeCount;
		TRndDriver::SetPixelShaderConstant(0x6d, &temp, 0, 1, 1);

		static const float normalHeightScale = 18.0f;
		TRndDriver::SetPixelShaderConstant(0x70, &normalHeightScale, 0, 1, 1);

		static const float normalHeightClamp = 0.5f;
		TRndDriver::SetPixelShaderConstant(0x71, &normalHeightClamp, 0, 1, 1);

		static const float normalWidth = 1.0f;
		TRndDriver::SetPixelShaderConstant(0x73, &normalWidth, 0, 1, 1);


		static const float scrollSpeed = 0.0f;
		float wind[2];
		wind[0] = scrollSpeed;
		wind[1] = scrollSpeed;

		TRndDriver::SetPixelShaderConstant(0x74, wind, 0, 1, 1);





		static float noiseClampingParameters[3] = { 0.1f, 0.15f, 0.02f };

		TRndDriver::SetPixelShaderConstant(0x6f, noiseClampingParameters, 0, 1, 1);

		TRndDriver::SetPixelShaderConstant(0x72, &m_SimulationBounds, 0, 1, 1);


		TRndDriver::DepthTest_Set(false, false);


		TRndDriver::ColorWrite_Set(0, 0xf);


		TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);


		TRndCameraState::EndContext();
		TRndCameraState::SetRenderTarget(NULL, true);
		TRndCameraState::PopCurrent();


		TRndDynamicTextureManager::ReleaseTexture(m_pPreviousSimTexture);


		m_pPreviousSimTexture = m_pCurrentSimTexture;
		m_pCurrentSimTexture = pRenderTarget;
	}
}



void TRndTextureProcedure_DynamicWater::UpdateHeightmap() // FUNCTION: SHH 0x1107a720 // FUNCTION: SHH360 0x82893db0
{
	TRndCameraState::PushCurrent(0);
	TRndCameraState::BeginContext(0, false);

	TRndDriver::SetTexture(0, m_pCurrentSimTexture->GetTexture());
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);
	TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_POINT);

	m_pCurrentHeightmap->GetTexture()->SetDiscardFlag();
	TRndCameraState::SetRenderTarget(m_pCurrentHeightmap->GetTexture(), true);


	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);
	TRndDriver::SetPixelShader(gs_pUpdateHeightmapPixelShader);
	TRndDriver::SetPixelShaderConstant(0x6e, &m_VertexDisplacementScale, 0, 1, 1);
	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::ColorWrite_Set(0, 0xf);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
	TRndCameraState::SetRenderTarget(NULL, true);
	TRndCameraState::PopCurrent();
}
void TRndTextureProcedure_DynamicWater::PeturbWater(TRndTextureProcedure_DynamicWater::Splat& newSplat) // FUNCTION: SHH 0x1107a920 // STUB: SHH360 0x828915c0
{
	if (m_TimeStep <= 0.0)
		return;












	ASSERTMSG(m_NumSplats < RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS, "Still too many splats!");
	if (m_NumSplats >= RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS)
		return;

	Splat& splat = m_Splats[m_NumSplats];
	splat = newSplat;
	++m_NumSplats;
}























void TRndTextureProcedure_DynamicWater::PeturbWaterPrivate(TRndTextureProcedure_DynamicWater::Splat& splat) // FUNCTION: SHH 0x1107aa20 // STUB: SHH360 0x82894ec8
{
	if (!splat.m_pSplatTexture.IsPtrValid())
		return;
	if (!splat.model.IsPtrValid())
		return;
	if (!(splat.model.GetResourceBase()->m_flags & RESOURCEFLAG_IN_MEMORY))
		return;

	m_projectionOperator.m_Texture = splat.m_pSplatTexture.GetPtr();
	TRndCamera* gs_pCam = &gs_projectionCamera;
	gs_pCam->SetViewport(TRectangle(0.0f, 0.0f, (float)splat.m_pSplatTexture->Width(), (float)splat.m_pSplatTexture->Height()));
	gs_pCam->SetLookAtMatrix(splat.position, splat.position + splat.direction);
	gs_pCam->SetFOV(splat.width);
	m_projectionOperator.m_ProjectionMatrix = gs_pCam->GetShaderTextureMatrix();
	m_projectionOperator.m_TintColor.r = splat.magnitude;
	m_projectionOperator.m_Model = splat.model.GetPtr();

	static TArray<int> meshIndices;
	static TArray<int> materialIndices;
	TStdContainerManager::GetInstance()->Register(&meshIndices);
	TStdContainerManager::GetInstance()->Register(&materialIndices);
	meshIndices.Clear();
	if (splat.meshID != -1)
		meshIndices.Push(splat.meshID);
	m_projectionOperator.ExecuteBatch(meshIndices, materialIndices);
}














void TRndTextureProcedure_DynamicWater::ExecuteUpdate() // FUNCTION: SHH 0x1107aeb0 // FUNCTION: SHH360 0x82895218
{
	if (!m_bInitialized)
		Init();
	if (m_TimeStep <= 0.0)
		return;

	static TStatisticsManager::TStatisticsNode* pStat;
	static TIDString statName("Water Simulation Update");
	pStat = TStatisticsManager::Increment(pStat, statName, ESTATCATEGORY_RENDER_WATERSIMULATIONS, 1);
#ifdef _XBOX
	int numSplats = m_NumSplatsBuffered;
#else
	int numSplats = m_NumSplats;
#endif
	for (int i = 0; i < m_SubframeCount; ++i)
	{
		TRndProfile::BeginGPUSample("Dynamic Water Splats");
		if (numSplats > 0)
		{
			m_projectionOperator.m_RenderTarget = m_pCurrentSimTexture;
			m_projectionOperator.m_BlendType = RND_FINALBLEND_ALPHA;
			m_projectionOperator.m_TintColor.g = 0.0f;
			m_projectionOperator.m_TintColor.b = 0.0f;
			m_projectionOperator.m_TintColor.a = 1.0f;
			m_projectionOperator.BeginBatch();
			for (unsigned int j = 0; j < static_cast<unsigned int>(numSplats); ++j)
				PeturbWaterPrivate(m_Splats[j]);
			m_projectionOperator.EndBatch();
		}
		TRndProfile::EndGPUSample();
		TRndProfile::BeginGPUSample("Dynamic Water Sim");
		UpdateSimTextures();
		TRndProfile::EndGPUSample();
	}
	TRndProfile::BeginGPUSample("Dynamic Water Vertex Texture Copy");
	UpdateHeightmap();
	TRndProfile::EndGPUSample();
#ifdef _XBOX
	m_NumSplatsBuffered = 0;
#else
	m_NumSplats = 0;
#endif
}

















TRndDynamicTexture* TRndTextureProcedure_DynamicWater::GetOutputTextureInternal(int slotIndex) // FUNCTION: SHH 0x1107b0a0 // FUNCTION: SHH360 0x82891690
{
	switch (slotIndex)
	{
	case PixelTextureOutput:
		return m_pCurrentSimTexture;
		break;
	case VertexTextureOutput:
		return m_pCurrentHeightmap;
	}
	return 0;
}



bool TRndTextureProcedure_DynamicWater::SplatsAreAvailable() // FUNCTION: SHH 0x1107b0e0 // FUNCTION: SHH360 0x828916b8
{
	return m_NumSplats < RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS;
}

int TRndTextureProcedure_DynamicWater::GetNumSplats() // FUNCTION: SHH 0x1107b100 // FUNCTION: SHH360 0x828916d0
{
	return m_NumSplats;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1107b770 ??_GTRndTextureProcedure_DynamicWater@@UAEPAXI@Z // FUNCTION: SHH360 0x82894e58
// FUNCTION: SHH 0x1107b720 ?XML_GetInstName@TRndTextureProcedure_DynamicWater@@UBEPBDXZ // FUNCTION: SHH360 0x82891948
// FUNCTION: SHH 0x1107b740 ?GetOutputTextureSlotCount@TRndTextureProcedure_DynamicWater@@MAEIXZ // FUNCTION: SHH360 0x82891958
// FUNCTION: SHH 0x1107b760 ?ExecuteVisible@TRndTextureProcedure_DynamicWater@@UAEXPAUTRndRenderable@@@Z // FUNCTION: SHH360 0x82891960
// FUNCTION: SHH 0x1107b7b0 ?ClearFrameBuffer@TRndDriver@@SAXIUTColor@@MI@Z // FUNCTION: SHH360 0x828910a0
// FUNCTION: SHH 0x1107ba40 ?BeginGPUSample@TRndProfile@@SAXPBD@Z // FUNCTION: SHH360 0x82894cb0
// FUNCTION: SHH 0x1107bb80 ?EndGPUSample@TRndProfile@@SAXXZ // FUNCTION: SHH360 0x82894d80

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82891008 ?Clear@D3DDevice@@QAAJKPBU_D3DRECT@@KKMK@Z
// FUNCTION: SHH360 0x82891030 ?InsertCallback@D3DDevice@@QAAJKP6AXK@ZK@Z
// FUNCTION: SHH360 0x828916d8 ??0Splat@TRndTextureProcedure_DynamicWater@@QAA@XZ

// FUNCTION: SHH360 0x82890c08 static D3DTag_Index
// FUNCTION: SHH360 0x82890c68 static D3DTag_SamplerMask
// FUNCTION: SHH360 0x82890c98 static D3DDevice_SetSamplerState_AddressU_Inline
// FUNCTION: SHH360 0x82890fd8 static D3DDevice_SetPixelShaderConstantF
// FUNCTION: SHH360 0x832dfbd0 static ??__FmaterialIndices@?7??PeturbWaterPrivate@TRndTextureProcedure_DynamicWater@@AAAXAAUSplat@1@@Z@YAXXZ
// FUNCTION: SHH360 0x832dfbe0 static ??__FmeshIndices@?7??PeturbWaterPrivate@TRndTextureProcedure_DynamicWater@@AAAXAAUSplat@1@@Z@YAXXZ
