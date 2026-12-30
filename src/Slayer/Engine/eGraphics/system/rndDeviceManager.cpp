#include "rndDeviceManager.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../MoviePlayer/RndMoviePlayer.h"
#include "../material/RndMaterial_SingleTexture.h"
#include "../../../StdOS/StdThreading.h"
#include "../../../StdOS/PC/StdThreading_PCXbox.h"
#include "../../../Standard/StdAssert.h"
#ifdef _XBOX
#include <xtl.h>
#else
#include <windows.h>
#endif
#include "../Geometry/RndRenderable.h"
bool (*TRndDeviceManager::RayTrace)(const TVector&, const TVector&);
float TRndDeviceManager::s_currentTimeMs; float TRndDeviceManager::s_currentTimeSecs;
float TRndDeviceManager::s_currentTimeDeltaMs;
float TRndDeviceManager::s_gammaAdjustment;
float TRndDeviceManager::s_lastGammaAdjNeg1To1;
unsigned int TRndDeviceManager::s_renderThreadID;
unsigned int TRndDeviceManager::s_ownerThreadID;
volatile bool TRndDeviceManager::s_bActivated = true; // volatile: retail decorated name and X360 type
unsigned int g_renderThreadID; unsigned int g_loadingThreadID;
unsigned int g_mainThreadID; float TRndDeviceManager::s_absToVirtualWidthScale = 1.0f; float TRndDeviceManager::s_absToVirtualHeightScale = 1.0f; bool TRndDeviceManager::s_bEnableMovieSynchronization = true; char TRndDeviceManager::s_shaderPath[272]; bool TRndDeviceManager::s_bInitialized; bool TRndDeviceManager::s_bDoingSafeDelete; bool TRndDeviceManager::s_bReadyForRendering; TRndDeviceManagerParams TRndDeviceManager::s_clientParams;
float TRndDeviceManager::s_currentTimeDeltaSecs = 0.0f;
#ifdef _XBOX
bool TRndDeviceManager::s_renderTargetsWereReset = true;
static bool s_bDisableRendering = false; static bool s_bRenderThreadActive = false;
static volatile bool s_bShuttingDown = false; // volatile: X360 PDB
#else
volatile bool TRndDeviceManager::s_renderTargetsWereReset = true; volatile bool TRndDeviceManager::s_resetRenderTargets; // volatile: PC decorated names (0_NC)
#endif
static bool s_bMovieThreadActive = false;
enum { RND_MAX_END_FRAME_CALLBACKS = 3 };
void (*TRndDeviceManager::s_EndFrameCallbacks[3])() = { NULL };
int TRndDeviceManager::s_numEndFrameCallbacks = 0;
#ifdef _XBOX
static TThread* s_pThreadHandle = NULL; static TSynchronizationEvent* s_pThreadStart = NULL;
#endif
static TSynchronizationEvent* s_pThreadSync = NULL;
static unsigned int s_deleteListIndex = 0;
static TThread* s_pMovieThreadHandle = NULL;
static TSynchronizationEvent* s_pMovieThreadStart = NULL;
static TSynchronizationEvent* s_pMovieThreadSync = NULL;
static volatile bool s_bShuttingDownMoviePlayer = false; // volatile: X360 PDB
static bool s_bEnableStreamingSynchronization = false;
static bool s_bMapUnloading;
#ifdef _XBOX
unsigned int g_currentOwnerThreadID = 0;
enum { RND_DEFERRED_DEAD_LISTS = 4 };
#else
enum { RND_DEFERRED_DEAD_LISTS = 1 };
#endif
#include "../../../Standard/StdCriticalSection.h"
#include "../../../Standard/StdDynArray.h"
static TArray<TRndRenderable*> s_pendingDeadList;
static TArray<TRndRenderable*> s_deleteList[RND_DEFERRED_DEAD_LISTS];
// The PC-only device lock precedes the renderer categories in STD_CRITSEC_CATEGORY.
#ifdef _XBOX
static const STD_CRITSEC_CATEGORY RND_CRITSEC_RENDERABLEDEADLIST = static_cast<STD_CRITSEC_CATEGORY>(24);
static const STD_CRITSEC_CATEGORY RND_CRITSEC_DEFERREDDEADLIST = static_cast<STD_CRITSEC_CATEGORY>(22);
#else
static const STD_CRITSEC_CATEGORY RND_CRITSEC_RENDERABLEDEADLIST = STD_CRITSEC_RENDERABLEDEADLIST;
static const STD_CRITSEC_CATEGORY RND_CRITSEC_DEFERREDDEADLIST = static_cast<STD_CRITSEC_CATEGORY>(23);
#endif
#include "../Components/rndWeatherFog.h"
#include "../Components/rndWeatherParticleFog.h"
#include "../Scene/RndRadianceAgent.h"
#include "../Scene/RndReflectionAgent.h"
#include "../Scene/RndVolumetricAgent.h"
#include "../ViewportFX/RndVFXCinemaFilters.h"
#include "../ViewportFX/RndVFXDepthOfField.h"
#include "../ViewportFX/RndVFXHeatHaze.h"
#include "../ViewportFX/RndVFXManager.h"
#include "../material/RndMaterial_BRDF.h"
#include "../material/RndMaterial_DisplacedNormalMap.h"
#include "../material/RndMaterial_DualNormalMap.h"
#include "../material/RndMaterial_DualRibbonNormalMapWithBRDF.h"
#include "../material/RndMaterial_DualTexturedNormalMap.h"
#include "../material/RndMaterial_DualTexturedNormalMapWithBlendTexture.h"
#include "../material/RndMaterial_DualTexturedReflCubeNormalMap.h"
#include "../material/RndMaterial_DynamicWater.h"
#include "../material/RndMaterial_GroundFog.h"
#include "../material/RndMaterial_IMM.h"
#include "../material/RndMaterial_LerpMaskBRDF.h"
#include "../material/RndMaterial_LerpMaskNormalMap.h"
#include "../material/RndMaterial_LerpMaskNormalMapWithBRDF.h"
#include "../material/RndMaterial_LerpMaskSkin.h"
#include "../material/RndMaterial_LerpNormalMap.h"
#include "../material/RndMaterial_LerpNormalMapWithBRDF.h"
#include "../material/RndMaterial_Mirror.h"
#include "../material/RndMaterial_NormalMap.h"
#include "../material/RndMaterial_NormalMapWithBRDF.h"
#include "../material/RndMaterial_NormalMapWithDualBRDF.h"
#include "../material/RndMaterial_Particle.h"
#include "../material/RndMaterial_ReflCubeNormalMap.h"
#include "../material/RndMaterial_ReflCubeNormalMapWithBRDF.h"
#include "../material/RndMaterial_Skin.h"
#include "../material/RndMaterial_Specular.h"
#include "../material/RndMaterial_TripleTexturedNormalMap.h"
#include "../material/RndMaterial_UVsOpacityNormalMap.h"
#include "../material/RndTextureOperator_BlendBlit.h"
#include "../material/RndTextureOperator_RenderImmToTexture.h"
#include "../material/RndTextureOperator_RenderProjectionToUV.h"
#include "../material/RndTextureProcedure_DynamicWater.h"
#include "RndDisplayManager.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../Scene/RndCamera.hpp"
#include "../Scene/RndDecalAgent.h"
#include "../Scene/RndProcGeometryAgent.h"
#include "../Components/rndComponent.h"
#include "../MoviePlayer/RndPlaybackInterface.h"
#include "../Scene/RndScene.h"
#include "../material/RndTextureProcedureManager.h"
#include "../material/RndDynamicTextureManager.h"
#include "../Geometry/RndIMM.h"
#include "../Scene/RndVolumetric.h"
#include "RndMemory.h"
#include "RndResourceManager.h"
#include "../Geometry/RndClothMeshInterface.h"
#include "../Geometry/RndParticleGeom.h"
#include "../particles/FXParticleInstance.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
// The PC renderer guards the deferred-deletion lists with category 23.
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "../../../StdGlobal/StdGlobalStream.h"
#include "../../../Standard/StdMemory.h"
#include "../Scene/RndShadowMapAgent.h"
#include "RndShaderPak.h"
#include "../Geometry/RndVtxFormat.h"
#include "../Scene/RndLight.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "../Helpers/RndFont.h"
#include "RndMemImage.h"
#include "../VisualHints/RndVisualHint.h"
#include "../VisualHints/RndVisualHint_Debug.h"
#include "RndCameraState.h"
#include "../../../Standard/StdStatistics.h"
#include "../RndTimers.h"
#include "RndRenderTargetGroup.h"
#include "RndParser.h"
#include "../Scene/RndRainSplashAgent.h"
#include "../Scene/RndMotionBlurAgent.h"
#include "RndResourceManagerStub.h"
#include "../Scene/RndScene.h"
#include "../Scene/RndCamera.h"
#include "../Scene/RndConvexHull.h"
#include "../Geometry/RndMesh.h"
#include "../Geometry/rndModel.h"
#include "../Geometry/RndClothMesh.h"
bool DummyCollisionCallback(const TVector& srcPos, const TVector& destPos) // FUNCTION: SHH 0x11145d70 // FUNCTION: SHH360 0x82964818
{
	return false;
}
#include "../Geometry/RndGeometry.h"
void VerifyStructSizesCorrect() // FUNCTION: SHH 0x11145d80 // FUNCTION: SHH360 0x82964820
{
	unsigned int sizeofFloat = sizeof(float);
	unsigned int sizeofUlong = sizeof(unsigned long);
	unsigned int sizeofSlong = sizeof(signed long);
	unsigned int sizeofUShort = sizeof(unsigned short);
	unsigned int sizeofSShort = sizeof(signed short);
	unsigned int sizeofByte = sizeof(unsigned char);
	unsigned int sizeofBool = sizeof(bool);
	unsigned int sizeofTArray = sizeof(TArray<int>);
	unsigned int sizeofTIDString = sizeof(TIDString);
	unsigned int sizeofTResource = sizeof(TResource<TRndModel>);
	unsigned int sizeofTVector = sizeof(TVector);
	unsigned int sizeofTMatrix4 = sizeof(TMatrix4);
	unsigned int sizeofTBoundBox = sizeof(TBoundBox);
	unsigned int sizeofTBoundSphere = sizeof(TBoundSphere);
	unsigned int sizeofTRndBlendVector = sizeof(TRndBlendVector);
	unsigned int sizeofTRndRenderableType = sizeof(TRndRenderableType);
	unsigned int sizeofTRndSMData = sizeof(TRndSMData);
	unsigned int sizeofTRndConvexHull = sizeof(TRndConvexHull);
	unsigned int sizeofTRndPlaneCache = sizeof(TRndPlaneCache);
	unsigned int sizeofTRndSectorList = sizeof(TRndSectorList);
	unsigned int sizeofTRndBlendShapeMapper = sizeof(TRndBlendShapeMapper);
	unsigned int sizeofTRndVertexBufferHandle = sizeof(TRndVertexBufferHandle);
	unsigned int sizeofTRndGeometryBoundData = sizeof(TRndGeometryBoundData);
	unsigned int sizeofTRndThreadSafeFlags32 = sizeof(TRndThreadSafeFlags32);
	unsigned int sizeofTRndThreadSafeMergeableFlags16 = sizeof(TRndThreadSafeMergeableFlags<unsigned short>);
	unsigned int sizeofTRndThreadSafeMergeableFlags32 = sizeof(TRndThreadSafeMergeableFlags<unsigned int>);
	unsigned int sizeofTRndVisualHintManager = sizeof(TRndVisualHintManager);
	unsigned int sizeofTRndVtxStream = sizeof(TRndVtxStream);
	unsigned int sizeofTRndVtxAttribute = sizeof(TRndVtxAttribute);
	unsigned int sizeofTRndVtxFormat = sizeof(TRndVtxFormat);
	unsigned int sizeofTRndRenderable = sizeof(TRndRenderable);
	unsigned int sizeofTRndStaticRenderable = sizeof(TRndStaticRenderable);
	unsigned int sizeofTRndDynamicRenderable = sizeof(TRndDynamicRenderable);
	unsigned int sizeofTRndGeometry = sizeof(TRndGeometry);
	unsigned int sizeofTRndGeometryRef = sizeof(TRndGeometryRef);
	unsigned int sizeofTRndMesh = sizeof(TRndMesh);
	unsigned int sizeofTRndMeshStatic = sizeof(TRndMeshStatic);
	unsigned int sizeofTRndMeshDynamic = sizeof(TRndMeshDynamic);
	unsigned int sizeofTRndMeshRef = sizeof(TRndMeshRef);
	unsigned int sizeofTRndModel = sizeof(TRndModel);
	ASSERTMSG(sizeofFloat == 4, "The Float datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofUlong == 4, "The Ulong datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofSlong == 4, "The Slong datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofUShort == 2, "The Ushort datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofSShort == 2, "The Sshort datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofByte == 1, "The Byte datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofBool == 1, "The Bool datatype changed in size. Its used in mem images and the size change will invalidate them");

	ASSERTMSG(sizeofTArray == 32, "The TArray datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTIDString == 12, "The TIDString datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTResource == 4, "The TResource datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTVector == 16, "The TVector datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTMatrix4 == 64, "The TMatrix4 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTBoundBox == 24, "The TBoundBox datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTBoundSphere == 16, "The TBoundSphere datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndBlendVector == 32, "The TBoundSphere datatype changed in size. Its used in mem images and the size change will invalidate them");

	ASSERTMSG(sizeofTRndSMData == 16, "The TRndSMData datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndConvexHull == 44, "The TRndConvexHull datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndPlaneCache == 64, "The TRndPlaneCache datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndSectorList == 8, "The TRndSectorList datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndBlendShapeMapper == 24, "The TRndBlendShapeMapper datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndVertexBufferHandle == 4, "The TRndVertexBufferHandle datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometryBoundData == 48, "The TRndGeometryBoundData datatype changed in size. Its used in mem images and the size change will invalidate them");



#ifdef _XBOX
	ASSERTMSG(sizeofTRndThreadSafeFlags32 == 8, "The TRndThreadSafeFlags32 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndThreadSafeMergeableFlags16 == 12, "The TRndThreadSafeMergableFlags16 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndThreadSafeMergeableFlags32 == 24, "The TRndThreadSafeMergableFlags32 datatype changed in size. Its used in mem images and the size change will invalidate them");
#else
	ASSERTMSG(sizeofTRndThreadSafeFlags32 == 4, "The TRndThreadSafeFlags32 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndThreadSafeMergeableFlags16 == 2, "The TRndThreadSafeMergableFlags16 datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndThreadSafeMergeableFlags32 == 4, "The TRndThreadSafeMergableFlags32 datatype changed in size. Its used in mem images and the size change will invalidate them");
#endif

	ASSERTMSG(sizeofTRndVisualHintManager == 44, "The TRndVisualHintManager datatype changed in size. Its used in mem images and the size change will invalidate them");

	ASSERTMSG(sizeofTRndVtxStream == 28, "The TRndVtxStream datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndVtxAttribute == 8, "The TRndVtxAttribute datatype changed in size. Its used in mem images and the size change will invalidate them");





#ifdef _XBOX
	ASSERTMSG(sizeofTRndRenderable == 184, "The TRndRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndStaticRenderable == 356, "The TRndStaticRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndDynamicRenderable == 528, "The TRndDynamicRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometryRef == 188, "The TRndGeometryRef datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometry == 308, "The TRndGeometry datatype changed in size. Its used in mem images and the size change will invalidate them");
#else
	ASSERTMSG(sizeofTRndRenderable == 100, "The TRndRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndStaticRenderable == 232, "The TRndStaticRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndDynamicRenderable == 336, "The TRndDynamicRenderable datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometryRef == 104, "The TRndGeometryRef datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndGeometry == 228, "The TRndGeometry datatype changed in size. Its used in mem images and the size change will invalidate them");
#endif











	ASSERTMSG(sizeofTRndMesh == 52, "The TRndMesh datatype changed in size. Its used in mem images and the size change will invalidate them");








#ifdef _XBOX
	ASSERTMSG(sizeofTRndMeshStatic == 456, "The TRndMeshStatic datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndMeshDynamic == 592, "The TRndMeshDynamic datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndMeshRef == 544, "The TRndMeshRef datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndModel == 704, "The TRndModel datatype changed in size. Its used in mem images and the size change will invalidate them");
#else
	ASSERTMSG(sizeofTRndMeshStatic == 332, "The TRndMeshStatic datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndMeshDynamic == 400, "The TRndMeshDynamic datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndMeshRef == 352, "The TRndMeshRef datatype changed in size. Its used in mem images and the size change will invalidate them");
	ASSERTMSG(sizeofTRndModel == 512, "The TRndModel datatype changed in size. Its used in mem images and the size change will invalidate them");
#endif





	TRndClothMesh::VerifyStructSizesCorrect();
}
#define MEM_VERIFY(description) \
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG); \
	RND_PUSH_TIMER("\"MemVerify\""); \
	Mem_Verify_Ext(__FILE__, __LINE__, description, 0); \
	RND_POP_TIMER(); \
	TTimerManager::PopGroup(TIMERCAT_DEBUG)
static bool s_bD3DOwnedByMain = true; // X360 PDB name; the PC build only sets it in Init
bool TRndDeviceManager::Init(const TRndDeviceManagerParams& params, TRndWindowManager* pWinMgr, bool useResourceManager) // FUNCTION: SHH 0x111470f0 // STUB: SHH360 0x82965b18
{
	ASSERTMSG(s_bInitialized==FALSE, TString("Renderer was attempted to be initialized more than once"));

	s_bInitialized = true;
	s_ownerThreadID = s_renderThreadID = g_renderThreadID = g_mainThreadID = Threading_GetCurrentThreadId();

	VerifyStructSizesCorrect();

	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, "Renderer - Scene Management", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_LIGHTING, "Renderer - Lighting", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_MATERIALS, "Renderer - Materials", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_IMM, "Renderer - Immediate mode", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_GEOMETRY, "Renderer - Geometry", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_DECALS, "Renderer - Decals", false);
	TStatisticsManager::SetupCategory(ESTATCATEGORY_RENDER_WATERSIMULATIONS, "Renderer - Water Simulations", false);

	TRndResourceManagerStub::SetUseResourceManagerFlag(IStandard->base.pIF->Res() && useResourceManager);

	Mem_PushCategory("GraphicsSystemInit", MEMORYGROUP_RENDERER_SYSTEM);

	s_clientParams = params;

	TRndStackPool::Init(params.m_maxStackPoolMem, params.m_maxStackPoolPreAllocMem);
	TRndHeap::InitPreAllocated(params.m_preAllocRndHeapHandles);

	s_shaderPath[0] = 0;




	s_renderTargetsWereReset = true;

	s_currentTimeMs = 0.0f;
	s_currentTimeDeltaMs = 0.0f;
	s_renderThreadID = 0;
	s_bDoingSafeDelete = false;
	s_deleteListIndex = 0;

	s_pendingDeadList.Reserve(64);
	for (int i = 0; i < RND_DEFERRED_DEAD_LISTS; ++i)
		s_deleteList[i].Reserve(64);





	Mem_PushCategory("VRAM", MEMORYGROUP_RENDERER_SYSTEM);
	TRndRenderTargetGroup::Init();
	if (pWinMgr)
		TRndDisplayManager::Init(params.m_screenWidth, params.m_screenHeight, params.m_buffFmt, !pWinMgr->m_fullscreen, pWinMgr->m_hWnd);
	else
		TRndDisplayManager::Init(params.m_screenWidth, params.m_screenHeight, params.m_buffFmt, false, NULL);
	s_absToVirtualWidthScale = (float)params.m_virtualWidth / (float)s_clientParams.m_screenWidth;
	s_absToVirtualHeightScale = (float)params.m_virtualHeight / (float)s_clientParams.m_screenHeight;
	Mem_PopCategory("VRAM");

	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
		TRndShaderPak::Load(".");





	LoadStartupShaders();
	LoadShaders();


	if (!params.m_enableBlendShapes)
		TRndDisplayManager::EnableDebugRenderMode(RND_DEBUGMODE_NOBLENDSHAPES);

	MEM_VERIFY("TRndDeviceManager::Init");

	TRndDisplayManager::InitDefaultCameras();
	TRndDisplayManager::s_currentFrameCount = 0;
	TRndVtxFormat::Init();
	TRndSortingAgent::Init(params.m_maxSortingNodes);
	TRndCameraState::Init();
	TRndCamID::Init();
	TRndLight::Init();
	TRndScene::Init();
	TRndImmGeometry::Init(s_clientParams.m_maxImmHandles, s_clientParams.m_maxImmPreAllocHandles, s_clientParams.m_maxImmPreAllocMaterials, s_clientParams.m_maxImmMem, s_clientParams.m_screenWidth, s_clientParams.m_screenHeight, s_clientParams.m_virtualWidth, s_clientParams.m_virtualHeight);
	TRndParser::Init();
	TRndComponentManager::Init();
	TRndVisualHintManager::Init();
	TRndVFX::Init();
	TRndVisualHintP_Debug::Init();
	TRndMaterial_Particle::Init();
	TRndRadianceAgent::Init();
	TRndParticleGeom::Init(params.m_maxParticles);
	TRndDisplayManager::CreateDebugTextures();
	TRndFont::Init();
	TRndMoviePlayer::Init();
	TRndPlaybackInterface::Init();
	TRndTextureProcedureManager::Initialize();
	TRndDynamicTextureManager::Initialize();
	TRndMemImage::Init();
	TRndClothMeshInterface::Init();






	TRndDisplayManager::PreAllocateTextures();
	TRndRainSplashAgent::PreAllocateTextures();
	TRndReflectionAgent::PreAllocateTextures();
	TRndVolumetricAgent::PreAllocateTextures();
	TRndMotionBlurAgent::PreAllocateTextures();
	TRndVFXCinemaFilters::PreAllocateTextures();
	TRndVFXDepthOfField::PreAllocateTextures();
	TRndShadowMapAgent::PreAllocateTexturesAndShaders();
	TRndWeatherParticleFog::PreAllocateTexturesAndShaders();


	TRndRenderTargetGroup::ConsolidateAndAllocate();




	RayTrace = DummyCollisionCallback;

	Mem_PopCategory("GraphicsSystemInit");

	s_bD3DOwnedByMain = true;










































	SetOwnerThread();

	s_bReadyForRendering = false;
	MEM_VERIFY("TRndDeviceManager::Init");
	return true;
}


void TRndDeviceManager::AddDeadRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x111476d0 // FUNCTION: SHH360 0x82966278
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(RND_CRITSEC_RENDERABLEDEADLIST));
	s_pendingDeadList.Add(pRenderable);

}

void TRndDeviceManager::DeleteDeadRenderables() // FUNCTION: SHH 0x11147740 // FUNCTION: SHH360 0x829662c8
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(RND_CRITSEC_RENDERABLEDEADLIST));

	s_deleteListIndex = (s_deleteListIndex + 1) & (RND_DEFERRED_DEAD_LISTS - 1);

	unsigned int numEntries = s_pendingDeadList.Length();
	unsigned int numDeleted = 0;
	unsigned int numSeen = 0;
	for (unsigned int i = 0; i < numEntries; ++i)
	{
		TRndRenderable* pRenderable = s_pendingDeadList.At(i);

		if (pRenderable)
		{
			++numSeen;

			if (pRenderable->RemoveFromAllRenderLists())
			{
				++numDeleted;

				s_deleteList[s_deleteListIndex].Add(pRenderable);
				s_pendingDeadList.At(i) = 0;
			}
		}
	}



	if (numDeleted == numSeen)
		s_pendingDeadList.Clear();
}


static void DeleteDeferredDeadRenderables() // FUNCTION: SHH 0x11147d70 static DeleteDeferredDeadRenderables // FUNCTION: SHH360 0x829656c8 static DeleteDeferredDeadRenderables
{

	TArray<TRndRenderable*>& deadList = s_deleteList[(s_deleteListIndex + 1) & (RND_DEFERRED_DEAD_LISTS - 1)];





	unsigned int numEntries = deadList.Length();
	TCriticalSection::StdCriticalSection(RND_CRITSEC_DEFERREDDEADLIST).Enter();
	for (unsigned int i = 0; i < numEntries; ++i)
	{
		delete deadList.At(i);
	}

	TCriticalSection::StdCriticalSection(RND_CRITSEC_DEFERREDDEADLIST).Exit();

	deadList.Clear();
}


void TRndDeviceManager::SetOwnerThread() // FUNCTION: SHH 0x11147870 // FUNCTION: SHH360 0x82964828
{
#ifdef _XBOX
	if (s_bRenderThreadActive)
	{
		s_pThreadSync->WaitDone();
		s_pThreadSync->Reset();
		TRndScene::PostProcessRenderListsForMultiThreading(s_ownerThreadID);
		s_bRenderThreadActive = false;
	}
	g_currentOwnerThreadID = Threading_GetCurrentThreadId();

	if (s_bMovieThreadActive)
	{
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();
		s_bMovieThreadActive = false;
	}

	s_ownerThreadID = Threading_GetCurrentThreadId();
	if (s_ownerThreadID == g_mainThreadID || s_ownerThreadID == g_loadingThreadID)
#else
	s_renderThreadID = Threading_GetCurrentThreadId();
	s_ownerThreadID = Threading_GetCurrentThreadId();
	if (s_ownerThreadID == g_mainThreadID)
#endif
	{
		s_bEnableStreamingSynchronization = true;
	}
	else
	{
		s_bEnableStreamingSynchronization = false;
	}

}
#ifdef _XBOX
#include "../Components/rndWeatherMgr.h"
#endif
#include "StdPlatformGuard.h"

bool TRndDeviceManager::BeginFrame() // FUNCTION: SHH 0x111478b0 // FUNCTION: SHH360 0x82966438
{
#ifdef _XBOX
	ASSERTMSG(s_ownerThreadID == RndCurrentThreadID(), "Cannot render from this thread!");
	Mem_PushCategory("UNKNOWN", (TMemoryGroup)8);

	if (s_bRenderThreadActive)
	{
#endif
	STD_PC_ONLY(ASSERTMSG(s_ownerThreadID == RndCurrentThreadID(), "Cannot render from this thread!");)
		STD_XBOX_ONLY(RND_PUSH_TIMER("WaitForRenderThreadToFinish");)
#ifdef _XBOX
		s_pThreadSync->WaitDone();
		s_pThreadSync->Reset();
		RND_POP_TIMER();

		s_bRenderThreadActive = false;

		RND_PUSH_TIMER("PostProcessRenderList");
		TRndScene::PostProcessRenderListsForMultiThreading(0);
		RND_POP_TIMER();
	}

	if (!s_bDisableRendering)
	{
		TRndDisplayManager::RefreshDebugModes();
		TStatisticsManager::MergeRenderThreadStatistics();

		if (g_pRndWeatherMgr)
			g_pRndWeatherMgr->SynchronizeForMultithreading();
	}




	if (s_bMovieThreadActive && !s_bDisableRendering)
	{
		RND_PUSH_TIMER("WaitForBinkThreadToFinish");
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();

		RND_POP_TIMER();
		s_bMovieThreadActive = false;
	}







#else
	Mem_PushCategory("UNKNOWN", (TMemoryGroup)8);
	ASSERT(IsActivated()==TRUE);
#endif
	if (IStandard->base.pIF->Stream() && s_bEnableStreamingSynchronization)
		IStandard->base.pIF->Stream()->SynchronizeWithRender();
#ifndef _XBOX
	if (s_bEnableStreamingSynchronization)
#endif
		TRndLight::SychronizeRenderableAssociation();
	TRndLight::DeleteDeferredLights();
#ifndef _XBOX
	if (s_bEnableStreamingSynchronization)
#endif
		TRndShadowMapAgent::SynchronizeRegisteredProjectors();
	TRndCamera::DeleteDeferredCameras();
	DeleteDeadRenderables();
	TRndClothMeshInterface::SynchronizeAllForMultithreading();
	TRndVFX::PrepareAllForRendering();

#ifdef _XBOX
	TRndTextureProcedureManager::SynchronizeForMultithreading();







	RND_PUSH_TIMER("PreProcessRenderList");
	TRndScene::PreProcessRenderListsForMultiThreading();
	RND_POP_TIMER();

	TRndVisualHintManager::Clean();
	TRndDisplayManager::SynchronizeForMultithreading();
#else
	TRndScene::PatchReflectionPlanePointers();
	ScanManagedTexturesForConsistency();
#endif
	++TRndDisplayManager::s_currentFrameCount;
	if (s_bEnableMovieSynchronization)
		TRndPlaybackInterface::SynchronizeForMultithreading();
#ifndef _XBOX
	TRndMoviePlayer::DecodeNextFrame();
#endif
	if (s_bEnableMovieSynchronization)
		TRndMoviePlayer::SynchronizeAndUpdateMovies();
#ifndef _XBOX
	TRndDriver::RenderStates_SetToDefault();
	TRndProcGeometryAgent::BeginFrame();
	TRndTextureProcedureManager::BeginFrame();
	TRndReflectionAgent::BeginFrame();
	if (!s_bMapUnloading)
		TRndMoviePlayer::RenderAllCompositeFrames();
#endif
	s_bReadyForRendering = true;
	Mem_PopCategory("UNKNOWN");
	return true;




































}


void TRndDeviceManager::SetTimeDeltaMs(float currentTimeDeltaMs) // FUNCTION: SHH 0x11147a90 // FUNCTION: SHH360 0x829648f0
{
	s_currentTimeDeltaMs = currentTimeDeltaMs;
	s_currentTimeDeltaSecs = currentTimeDeltaMs * 0.001f;
	s_currentTimeMs += currentTimeDeltaMs;
	s_currentTimeSecs = s_currentTimeMs * 0.001f;
}

void TRndDeviceManager::AddEndFrameCallback(void (*pCallback)()) // FUNCTION: SHH 0x11147b00 // FUNCTION: SHH360 0x82964930
{
#ifdef _XBOX
	ASSERT(s_numEndFrameCallbacks < RND_MAX_END_FRAME_CALLBACKS);
	ASSERT(pCallback != NULL);


	for (int i = 0; i < s_numEndFrameCallbacks; ++i)
		ASSERT(pCallback != s_EndFrameCallbacks[i]);
#else
	ASSERT(s_numEndFrameCallbacks < RND_MAX_END_FRAME_CALLBACKS);
	ASSERT(pCallback != NULL);

	for (int i = 0; i < s_numEndFrameCallbacks; ++i)

		ASSERT(pCallback != s_EndFrameCallbacks[i]);
#endif
	s_EndFrameCallbacks[s_numEndFrameCallbacks] = pCallback;
	++s_numEndFrameCallbacks;
}

void TRndDeviceManager::RemoveEndFrameCallback(void (*pCallback)()) // FUNCTION: SHH 0x11147be0 // STUB: SHH360 0x829649f8
{


	ASSERT(pCallback != NULL);
	int removeCallbackAt = -1;

	for (int i = 0; i < s_numEndFrameCallbacks; ++i)
	{
		if (s_EndFrameCallbacks[i] == pCallback)
		{
			removeCallbackAt = i;
			break;
		}
	}


	ASSERT(removeCallbackAt != -1);
	if (removeCallbackAt == -1)
	{
		return;
	}
	for (int i = removeCallbackAt; i < RND_MAX_END_FRAME_CALLBACKS; ++i)
	{
		s_EndFrameCallbacks[i] = (i == RND_MAX_END_FRAME_CALLBACKS - 1) ? NULL : s_EndFrameCallbacks[i + 1];
	}
}

bool TRndDeviceManager::EndFrame() // FUNCTION: SHH 0x11147cd0 // FUNCTION: SHH360 0x82964ae8
{
	Mem_PushCategory("UNKNOWN", MEMORYGROUP_RENDERER_SYSTEM);
	s_bReadyForRendering = false;
#ifndef _XBOX
	DeleteDeferredDeadRenderables();
	TRndMoviePlayer::DeleteDeferredTextures();
	TRndProfile::OutputStats();
#endif
	TRndStackPool::Clear();
	TRndImmGeometry::SwapBuffers();
	TRndScene::CleanAll();
	for (int i = 0; i < s_numEndFrameCallbacks; ++i)
	{
		if (s_EndFrameCallbacks[i])
			s_EndFrameCallbacks[i]();
	}
	Mem_PopCategory("UNKNOWN");
#ifdef _XBOX
	s_pMovieThreadStart->Set();
	s_bMovieThreadActive = true;
	s_pThreadStart->Set();
	s_bRenderThreadActive = true;
	s_renderTargetsWereReset = false;
#else
	s_renderTargetsWereReset = s_resetRenderTargets;
	s_resetRenderTargets = false;
#endif
	return true;
}


















static void SyncRenderThreads() // FUNCTION: SHH 0x11147fe0 static SyncRenderThreads // FUNCTION: SHH360 0x82964bb0 static SyncRenderThreads
{
#ifdef _XBOX
	if (s_bRenderThreadActive)
	{
		s_pThreadSync->WaitDone();
		s_pThreadSync->Reset();

		s_bRenderThreadActive = false;
	}

	if (s_bMovieThreadActive)
	{
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();

		s_bMovieThreadActive = false;
	}
#endif




}


bool RenderablesPendingDeletion() // FUNCTION: SHH 0x11147e20 // FUNCTION: SHH360 0x82965628
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(RND_CRITSEC_RENDERABLEDEADLIST));

	if (s_pendingDeadList.Length() > 0)
		return true;

	for (int i = 0; i < RND_DEFERRED_DEAD_LISTS; ++i)
	{
		if (s_deleteList[i].Length() > 0)
			return true;
	}

	return false;
}


void TRndDeviceManager::OnMapLoad() // FUNCTION: SHH 0x11147ef0 // FUNCTION: SHH360 0x82964c28
{
	TRndMoviePlayer::OnMapLoad();
}



void TRndDeviceManager::OnMapUnload() // FUNCTION: SHH 0x11147f00 // FUNCTION: SHH360 0x829666c0
{
#ifdef _XBOX
	s_bDisableRendering = true;
#else
	s_bMapUnloading = true;
#endif

	SyncRenderThreads();
	TRndDecalAgent::OnMapUnload();
	TRndProcGeometryAgent::OnMapUnload();
	TRndComponentManager::OnMapUnload();
#ifdef _XBOX
	TRndDynamicTextureManager::OnMapUnload();
#endif
	TRndPlaybackInterface::OnMapUnload();
	TRndMoviePlayer::OnMapUnload();

#ifdef _XBOX
	unsigned int i = 0;
#else
	int i = 0;
#endif
	while (RenderablesPendingDeletion())
	{
		BeginFrame();
		EndFrame();
		if (i == 0)
		{
			SyncRenderThreads();
			TRndScene::OnMapUnload();
		}
		++i;
	}

	SyncRenderThreads();
#ifndef _XBOX
	TRndTextureProcedureManager::OnMapUnload();
	TRndDynamicTextureManager::OnMapUnload();
#endif
	TRndImmGeometry::OnMapUnload();
	TRndVolumetric::OnMapUnload();
	TRndMemory::OnMapUnload();
	TRndResourceManager::OnMapUnload();
	TRndClothMeshInterface::OnMapUnload();
#ifndef _XBOX
	TRndParticleGeom::OnMapUnload();
	TFXParticleInstance::OnMapUnload();
#endif

	s_currentTimeMs = 0.0f;
	s_currentTimeSecs = 0.0f;
	s_currentTimeDeltaMs = 0.0f;
	s_currentTimeDeltaSecs = 0.0f;

#ifdef _XBOX
	s_bDisableRendering = false;
#else
	s_bMapUnloading = false;
#endif











}


unsigned long XboxRenderThread(void* pData) // FUNCTION: SHH 0x11147ff0 // FUNCTION: SHH360 0x829657e0
{
#ifdef _XBOX
	gpD3DDevice->AcquireThreadOwnership();


	g_renderThreadID = Threading_GetCurrentThreadId();
	TRndDeviceManager::SetRenderThreadID(g_renderThreadID);

	RND_PUSH_TIMER("RenderThreadSynchronize");

	s_pThreadStart->WaitDone();
	s_pThreadStart->Reset();
	RND_POP_TIMER();


	while (!s_bShuttingDown)
	{
		TStatisticsManager::ResetStandard();
		TTimerManager::Update(-1);

		Mem_PushCategory("UNKNOWN", MEMORYGROUP_RENDERER_SYSTEM);
		TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_RENDERTHREAD);




		TRndDeviceManager::SetReadyForRendering(true);
		TRndVisualHintManager::BeginFrame();


		TRndDriver::RenderStates_SetToDefault();


		TRndProcGeometryAgent::BeginFrame();


		TRndTextureProcedureManager::BeginFrame();


		TRndReflectionAgent::BeginFrame();


		TRndPlatformDriver::FreeOldSurfaces();

		if (!s_bDisableRendering)
		{

			TRndDisplayManager::BeginRendering();

			TRndProfile::BeginGPUSample("UNKNOWN");


			TRndMoviePlayer::RenderAllCompositeFrames();


			TRndScene::ExecuteAll();

			TRndProfile::EndGPUSample();


			TRndProcGeometryAgent::EndFrame();
			TRndDisplayManager::EndRendering(NULL, NULL, NULL);
		}
		TRndDeviceManager::SetReadyForRendering(false);


		TRndVisualHintManager::EndFrame();
		TRndProfile::OutputStats();



		TRndDriver::InsertFence();

		TRndStackPool::Clear();


		TRndImmGeometry::SwapBuffers();


		DeleteDeferredDeadRenderables();


		TRndMoviePlayer::DeleteDeferredTextures();







		TTimerManager::PopGroup(TIMERCAT_RENDERTHREAD);
		Mem_PopCategory("UNKNOWN");

		s_pThreadSync->Set();

		Threading_Sleep(0.0f, false);

		RND_PUSH_TIMER("RenderThreadSynchronize");

		s_pThreadStart->WaitDone();
		s_pThreadStart->Reset();
		RND_POP_TIMER();
	}



	gpD3DDevice->SetVertexDeclaration(NULL);

	gpD3DDevice->BlockUntilIdle();
	gpD3DDevice->ReleaseThreadOwnership();

#endif

	s_pThreadSync->Set();

	return 1;
}




unsigned long BinkVideoThread(void* pData) // FUNCTION: SHH 0x11148010 // STUB: SHH360 0x82964c30
{
	return 1;










































































































}



void TRndDeviceManager::ShutdownMovieThread() // FUNCTION: SHH 0x11148020 // FUNCTION: SHH360 0x82964e90
{
	if (s_pMovieThreadHandle)
	{
#ifndef _XBOX
		s_pMovieThreadStart->Set();
#endif
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();
		s_bShuttingDownMoviePlayer = true;
		s_pMovieThreadStart->Set();
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();
		s_bMovieThreadActive = false;
	}



}





















































void TRndDeviceManager::ShutdownMovieSystem() // FUNCTION: SHH 0x11148080 // FUNCTION: SHH360 0x82964f08
{
#ifndef _XBOX
	ASSERT(s_bMovieThreadActive == FALSE);
#endif
	TRndPlaybackInterface::Shutdown();
	TRndMoviePlayer::Shutdown();
}

bool TRndDeviceManager::ShutDown() // FUNCTION: SHH 0x111480d0 // STUB: SHH360 0x829667e8
{

	ASSERTMSG(s_bInitialized==TRUE, TString("Renderer was attempted to be shutdown without being initialized first (or was already shutdown)"));
	if (!s_bInitialized)
		return false;
	s_bInitialized = false;
	ShutdownMovieSystem();
	TRndClothMeshInterface::Shutdown();
	TRndParticleGeom::ShutDown();
	TRndFont::ShutDown();
	TRndComponentManager::ShutDown();
	DeleteDeadRenderables();
	for (unsigned int i = 0; i < RND_DEFERRED_DEAD_LISTS; ++i)
	{
		DeleteDeferredDeadRenderables();
		s_deleteListIndex = (s_deleteListIndex + 1) & (RND_DEFERRED_DEAD_LISTS - 1);
	}
	TRndVFX::ShutDown();
	TRndImmGeometry::ShutDown();
	TRndLight::Shutdown();
	TRndScene::Shutdown();
	TRndStackPool::Shutdown();
	TRndVisualHintManager::Clean();
	TRndVisualHintP_Debug::ShutDown();
	TRndMaterial_Particle::ShutDown();
	UnloadStartupShaders();
	UnloadShaders();
	if (IStandard && IEngine() && IEngine()->pStaticParams && IEngine()->pStaticParams->setPackMode)
		TRndShaderPak::ShutDown();
	TRndDisplayManager::DeleteDebugTextures();
	TRndDisplayManager::DeallocateTextures();
	TRndDisplayManager::ShutDown();
	TRndTextureProcedureManager::Deinitialize();
	TRndDynamicTextureManager::Deinitialize();
	TRndCameraState::ShutDown();
	TRndCamID::Shutdown();
	TRndVtxFormat::ShutDown();
	TRndMemImage::Shutdown();
	s_pendingDeadList.Reset();
	for (int j = 0; j < RND_DEFERRED_DEAD_LISTS; ++j)
		s_deleteList[j].Reset();
	TRndHeap::ShutdownPreAllocated();
	return true;
}












































bool TRndDeviceManager::IsActivated() // FUNCTION: SHH 0x11148300 // FUNCTION: SHH360 0x82964f30
{
#ifdef _XBOX
	return true;
#else
	return s_bActivated;
#endif
}


void TRndDeviceManager::GetDisplayResolution(float& width, float& height, TRndCamera* pCamera) // FUNCTION: SHH 0x11148310 // FUNCTION: SHH360 0x82964f38
{
	TRectangle viewport;

	width = static_cast<float>(s_clientParams.m_screenWidth);
	height = static_cast<float>(s_clientParams.m_screenHeight);




	if (pCamera && pCamera->GetViewport(viewport))
	{
		width = viewport.width;
		height = viewport.height;
	}

}


void TRndDeviceManager::GetCanvasResolution(float& width, float& height, TRndCamera* pCamera) // FUNCTION: SHH 0x111483b0 // FUNCTION: SHH360 0x82964fe0
{
	TRectangle viewport;

	width = static_cast<float>(s_clientParams.m_virtualWidth);
	height = static_cast<float>(s_clientParams.m_virtualHeight);




	if (pCamera && pCamera->GetViewport(viewport))
	{
		width = viewport.width * s_absToVirtualWidthScale;
		height = viewport.height * s_absToVirtualHeightScale;
	}


}


void TRndDeviceManager::SetRayTraceCallback(bool (*pCallback)(const TVector&, const TVector&)) // FUNCTION: SHH 0x11148470 // FUNCTION: SHH360 0x829650a0
{
	RayTrace = pCallback;
}











void TRndDeviceManager::SetGammaAdjustment(float adjNeg1To1) // FUNCTION: SHH 0x11148480 // FUNCTION: SHH360 0x829650b0
{
	if (adjNeg1To1 < -1.0)
	{
		adjNeg1To1 = -1.0f;
	}
	if (adjNeg1To1 > 1.0)
	{
		adjNeg1To1 = 1.0f;
	}
	if (adjNeg1To1 < 0.0)
	{
		s_gammaAdjustment = adjNeg1To1 * -1.0f * -0.3f;
	}
	else
	{
		s_gammaAdjustment = adjNeg1To1 * 3.0f;
	}

	TRndGammaRamp ramp(s_gammaAdjustment + 1.0f);
	TRndPlatformDriver::m_lastGammaRamp = ramp;
	TRndPlatformDriver::m_gammaRampChanged = true;
	s_lastGammaAdjNeg1To1 = adjNeg1To1;
}

void TRndDeviceManager::GetGammaRamp(TRndGammaRamp& output) // FUNCTION: SHH 0x11148570 // FUNCTION: SHH360 0x82965178
{
	output = TRndPlatformDriver::m_lastGammaRamp;
}













































































































































































#ifdef _XBOX
void TRndDeviceManager::AddManagedTexture(TRndTexture* texture) // FUNCTION: SHH360 0x82965188
{
	ASSERTMSG(NULL, TString("AddManagedTexture() shouldnt be called from any platform other than PC"));
}

void TRndDeviceManager::RemoveManagedTexture(TRndTexture* texture) // FUNCTION: SHH360 0x82965210
{
	ASSERTMSG(NULL, TString("RemoveManagedTexture() shouldnt be called from any platform other than PC"));
}

void TRndDeviceManager::OnActivate() // FUNCTION: SHH360 0x82965298
{
	ASSERTMSG(NULL, TString("OnActivate() shouldnt be called from any platform other than PC"));
}

void TRndDeviceManager::OnDeactivate() // FUNCTION: SHH360 0x82965320
{
	ASSERTMSG(NULL, TString("OnDeactivate() shouldnt be called from any platform other than PC"));
}

void TRndDeviceManager::ScanManagedTexturesForConsistency() // FUNCTION: SHH360 0x829653a8
{
	ASSERTMSG(NULL, TString("ScanManagedTexturesForConsistency() shouldnt be called from any platform other than PC"));
}
#endif











void TRndDeviceManager::LoadShaders() // FUNCTION: SHH 0x11148590 // FUNCTION: SHH360 0x82965430
{
	TRndDisplayManager::LoadShaders();
	TRndMaterial_Specular::LoadShaders();
	TRndMaterial_BRDF::LoadShaders();
	TRndMaterial_DisplacedNormalMap::LoadShaders();
	TRndMaterial_DualNormalMap::LoadShaders();
	TRndMaterial_DualRibbonNormalMapWithBRDF::LoadShaders();
	TRndMaterial_DualTexturedNormalMap::LoadShaders();
	TRndMaterial_DualTexturedNormalMapWithBlendTexture::LoadShaders();
	TRndMaterial_DualTexturedReflCubeNormalMap::LoadShaders();
	TRndMaterial_DynamicWater::LoadShaders();
	TRndMaterial_GroundFog::LoadShaders();
	TRndMaterial_LerpMaskBRDF::LoadShaders();
	TRndMaterial_LerpMaskNormalMap::LoadShaders();
	TRndMaterial_LerpMaskNormalMapWithBRDF::LoadShaders();
	TRndMaterial_LerpMaskSkin::LoadShaders();
	TRndMaterial_LerpNormalMap::LoadShaders();
	TRndMaterial_LerpNormalMapWithBRDF::LoadShaders();
	TRndMaterial_Mirror::LoadShaders();
	TRndMaterial_NormalMap::LoadShaders();
	TRndMaterial_NormalMapWithBRDF::LoadShaders();
	TRndMaterial_NormalMapWithDualBRDF::LoadShaders();
	TRndMaterial_ReflCubeNormalMap::LoadShaders();
	TRndMaterial_ReflCubeNormalMapWithBRDF::LoadShaders();
	TRndMaterial_Skin::LoadShaders();
	TRndMaterial_TripleTexturedNormalMap::LoadShaders();
	TRndMaterial_UVsOpacityNormalMap::LoadShaders();
	TRndVFX::LoadShaders();
	TRndVFXCinemaFilters::LoadShaders();
	TRndVFXDepthOfField::LoadShaders();
	TRndVFXHeatHaze::LoadShaders();
	TRndWeatherFog::LoadShaders();
	TRndWeatherParticleFog::LoadShaders();
	TRndMaterial_IMM::LoadShaders();
	TRndMaterial_Particle::LoadShaders();
	TRndTextureOperator_BlendBlit::LoadShaders();
	TRndTextureOperator_RenderImmToTexture::LoadShaders();
	TRndTextureOperator_OverrideModelRenderToTexture::LoadShaders();
	TRndTextureProcedure_DynamicWater::LoadShaders();
	TRndMoviePlayer::LoadShaders();
#ifdef _XBOX
	TRndMotionBlurAgent::LoadShaders();
#endif
	TRndRadianceAgent::LoadShaders();
	TRndVolumetricAgent::LoadShaders();
	TRndReflectionAgent::LoadShaders();
}

void TRndDeviceManager::UnloadShaders() // FUNCTION: SHH 0x11148670 // FUNCTION: SHH360 0x829654f8
{
	TRndDisplayManager::UnloadShaders();
	TRndMaterial_Specular::UnloadShaders();
	TRndMaterial_BRDF::UnloadShaders();
	TRndMaterial_DisplacedNormalMap::UnloadShaders();
	TRndMaterial_DualNormalMap::UnloadShaders();
	TRndMaterial_DualRibbonNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_DualTexturedNormalMap::UnloadShaders();
	TRndMaterial_DualTexturedNormalMapWithBlendTexture::UnloadShaders();
	TRndMaterial_DualTexturedReflCubeNormalMap::UnloadShaders();
	TRndMaterial_DynamicWater::UnloadShaders();
	TRndMaterial_GroundFog::UnloadShaders();
	TRndMaterial_LerpMaskBRDF::UnloadShaders();
	TRndMaterial_LerpMaskNormalMap::UnloadShaders();
	TRndMaterial_LerpMaskNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_LerpMaskSkin::UnloadShaders();
	TRndMaterial_LerpNormalMap::UnloadShaders();
	TRndMaterial_LerpNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_Mirror::UnloadShaders();
	TRndMaterial_NormalMap::UnloadShaders();
	TRndMaterial_NormalMapWithBRDF::UnloadShaders();
	TRndMaterial_NormalMapWithDualBRDF::UnloadShaders();
	TRndMaterial_ReflCubeNormalMap::UnloadShaders();
	TRndMaterial_ReflCubeNormalMapWithBRDF::UnloadShaders();
	TRndMaterial_Skin::UnloadShaders();
	TRndMaterial_TripleTexturedNormalMap::UnloadShaders();
	TRndMaterial_UVsOpacityNormalMap::UnloadShaders();
	TRndVFX::UnloadShaders();
	TRndVFXCinemaFilters::UnloadShaders();
	TRndVFXDepthOfField::UnloadShaders();
	TRndVFXHeatHaze::UnloadShaders();
	TRndWeatherFog::UnloadShaders();
	TRndWeatherParticleFog::UnloadShaders();
	TRndMaterial_IMM::UnloadShaders();
	TRndMaterial_Particle::UnloadShaders();
	TRndTextureOperator_BlendBlit::UnloadShaders();
	TRndTextureOperator_RenderImmToTexture::UnloadShaders();
	TRndTextureOperator_OverrideModelRenderToTexture::UnloadShaders();
	TRndTextureProcedure_DynamicWater::UnloadShaders();
	TRndMoviePlayer::UnloadShaders();
#ifdef _XBOX
	TRndMotionBlurAgent::UnloadShaders();
#endif
	TRndRadianceAgent::UnloadShaders();
	TRndVolumetricAgent::UnloadShaders();
	TRndReflectionAgent::UnloadShaders();
}

void TRndDeviceManager::LoadStartupShaders() // FUNCTION: SHH 0x11148750 // FUNCTION: SHH360 0x829655c0
{
	TRndMaterial_SingleTexture::LoadShaders();
}


void TRndDeviceManager::UnloadStartupShaders() // FUNCTION: SHH 0x11148760 // FUNCTION: SHH360 0x829655c8
{
	TRndMaterial_SingleTexture::UnloadShaders();
}


bool TRndDeviceManager::CreateShaderPak() // FUNCTION: SHH 0x11148770 // FUNCTION: SHH360 0x829655d0
{
	return true;
}
// FUNCTION: SHH360 0x83195228 static ??__Es_pendingDeadList@@YAXXZ
// FUNCTION: SHH360 0x83195298 static ??__Es_deleteList@@YAXXZ
// FUNCTION: SHH360 0x832dff88 static ??__Fs_pendingDeadList@@YAXXZ
// FUNCTION: SHH360 0x832dff98 static ??__Fs_deleteList@@YAXXZ
