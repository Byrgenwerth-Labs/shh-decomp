#include "RndWorldAgent.h"
// path: Slayer\Engine\eGraphics\scene\RndWorldAgent.cpp
#include "rndWorld.h"
#include "../system/RndCameraState.h"
#include "../system/RndDisplayManager.h"
#include "../Components/rndWeatherParticleFog.h"
#include "../RndTimers.h"
TRndWorldAgent::TRndWorldAgent() // FUNCTION: SHH 0x11142380 // FUNCTION: SHH360 0x82960660
{
	InitLists(1, 0, 1);
	m_shadowMapAgent.SetProceduralGeometryAgent(&m_procGeometryAgent);
}
#ifdef _XBOX
#include "../system/RndCameraState.hpp"
#endif
#include "StdPlatformGuard.h"

TRndWorldAgent::~TRndWorldAgent() // FUNCTION: SHH 0x111424e0 // FUNCTION: SHH360 0x82960728
{
}




void TRndWorldAgent::PrepareForLightFrustumConditionalRendering(TRndCamera* pCamera, TRndCameraCache* pCache, TRndSceneLinkManager& lightLinks) // FUNCTION: SHH 0x11142610 // FUNCTION: SHH360 0x829607d0
{
}


































































void TRndWorldAgent::ExecuteZPrePassAndLightFrustumConditionalRendering(TRndCameraCache* pCameraCacheRunner) // FUNCTION: SHH 0x11142620 // FUNCTION: SHH360 0x829607d8
{
}










































#include "RndReflectionPlane.h"
#include "RndCamera.hpp"
#include "../ViewportFX/RndVFXManager.h"

void TRndWorldAgent::Execute() // FUNCTION: SHH 0x11142630 // FUNCTION: SHH360 0x82960870
{
	TRndSceneLink* camera = m_pInputLists[0]->m_cameraList.GetHead();

	if (!camera)
		return;

	TRndWorld* pWorld = TRndWorld::GetWorld().GetPtr();
	if (pWorld)
		pWorld->PrepareForRendering();


	m_portalAgent.SetInputList(0, m_pInputLists[0]);
	m_portalAgent.PreCacheStatic();

	m_decalAgent.SetInputList(0, m_pInputLists[0]);
	m_decalAgent.Execute();


	m_portalAgent.PreCacheDynamic();

	TRndReflectionPlaneSectorInfo* pReflectionPlaneSectorInfo = 0;
	TRndCameraCache* pCameraCache = 0;
	TRndCameraCache** ppCameraCache = &pCameraCache;
	TRndSceneList lightList;
	TRndSMData eyeCameraFlags(0);


	while (camera)
	{
		TRndCamera* pCamera = static_cast<TRndCamera*>(camera->m_pData);


		TRndCameraState::PushCurrent(pCamera);

		{
			eyeCameraFlags.SetBit(pCamera->GetID());
#ifdef _XBOX
			RND_PUSH_TIMER("PortalAgent_World");

			m_portalAgent.Execute();
			RND_POP_TIMER();
#else
			RND_PUSH_TIMER("PortalAgent_World");

			m_portalAgent.Execute();
			RND_POP_TIMER();
#endif

			TRndCameraCache* pCache = static_cast<TRndCameraCache*>(TRndStackPool::Alloc(sizeof(TRndCameraCache), RND_MEM_ALIGN_4));

			pCache->m_pCamera = pCamera;
			pCache->m_pDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0);
			pCache->m_pStatic = *m_portalAgent.GetOutputList(RND_PORTALLIST_STATIC, 0);
			pCache->m_pSkybox = *m_portalAgent.GetOutputList(RND_PORTALLIST_SKYBOX, 0);
			pCache->m_pVolumetric = *m_portalAgent.GetOutputList(RND_PORTALLIST_VOLUMETRIC, 0);
			pCache->m_pStaticAndDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_ALL, 0);
			pCache->m_pMotionBlur = *m_portalAgent.GetOutputList(RND_PORTALLIST_MOTIONBLUR, 0);
			pCache->m_pNext = 0;
			pCache->m_complete = true;


			m_procGeometryAgent.AddList(m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));


			lightList.m_lightList.AppendList(m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_lightList);





			*ppCameraCache = pCache;
			ppCameraCache = &pCache->m_pNext;
		}
		TRndCameraState::PopCurrent();

		camera = camera->m_pNext;
	}


	pCameraCache = m_reflectionAgent.InsertReflectionCameras(pCameraCache, &pReflectionPlaneSectorInfo);






	TRndSMData reflectionCameraFlags(0);
	unsigned int currentReflectionPlaneID = 0;
	TRndCameraCache* pCameraCacheRunner = pCameraCache;
	while (pCameraCacheRunner)
	{

		if (!pCameraCacheRunner->m_complete)
		{
			TRndCamera* pCamera = pCameraCacheRunner->m_pCamera;


			TRndCameraState::PushCurrent(pCamera);


			reflectionCameraFlags.SetBit(pCamera->GetID());

			m_portalAgent.SetCameraOverride(&pReflectionPlaneSectorInfo[currentReflectionPlaneID].m_pReflectionPlane->m_pParentSector, 1, &pReflectionPlaneSectorInfo[currentReflectionPlaneID].m_convexHull);
			currentReflectionPlaneID++;

#ifdef _XBOX
			RND_PUSH_TIMER("PortalAgent_World");
			m_portalAgent.Execute();
			RND_POP_TIMER();
#else

			RND_PUSH_TIMER("PortalAgent_World");
			m_portalAgent.Execute();
			RND_POP_TIMER();
#endif
			pCameraCacheRunner->m_pDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0);
			pCameraCacheRunner->m_pStatic = *m_portalAgent.GetOutputList(RND_PORTALLIST_STATIC, 0);
			pCameraCacheRunner->m_pSkybox = *m_portalAgent.GetOutputList(RND_PORTALLIST_SKYBOX, 0);
			pCameraCacheRunner->m_pVolumetric = *m_portalAgent.GetOutputList(RND_PORTALLIST_VOLUMETRIC, 0);
			pCameraCacheRunner->m_pStaticAndDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_ALL, 0);
			pCameraCacheRunner->m_complete = true;


			m_procGeometryAgent.AddList(m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));


			lightList.m_lightList.AppendList(m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_lightList);

			TRndCameraState::PopCurrent();
		}

		pCameraCacheRunner = pCameraCacheRunner->m_pNext;
	}

	STD_XBOX_ONLY(RND_PUSH_TIMER("ShadowMapAgent_SceneManagement");)
	STD_XBOX_ONLY(m_shadowMapAgent.SetInputList(0, m_pInputLists[0]);)
	STD_XBOX_ONLY(m_shadowMapAgent.SetInputList(1, &lightList);)
	STD_XBOX_ONLY(m_shadowMapAgent.SetCameraFlags(eyeCameraFlags, reflectionCameraFlags);)
	STD_XBOX_ONLY(m_shadowMapAgent.ExecuteSceneManagement();)
	STD_XBOX_ONLY(RND_POP_TIMER();) STD_PC_ONLY(RND_PUSH_TIMER("ShadowMapAgent_SceneManagement");)
	STD_PC_ONLY(m_shadowMapAgent.SetInputList(0, m_pInputLists[0]);)
	STD_PC_ONLY(m_shadowMapAgent.SetInputList(1, &lightList);) STD_XBOX_ONLY(RND_PUSH_TIMER("ProcGeometryAgent");)
	STD_PC_ONLY(m_shadowMapAgent.SetCameraFlags(eyeCameraFlags, reflectionCameraFlags);) STD_XBOX_ONLY(m_procGeometryAgent.Execute();)
	STD_PC_ONLY(m_shadowMapAgent.ExecuteSceneManagement();)
	RND_POP_TIMER();
#ifndef _XBOX
	RND_PUSH_TIMER("ProcGeometryAgent");

	m_procGeometryAgent.Execute();
	RND_POP_TIMER();
#endif







	STD_XBOX_ONLY(RND_PUSH_TIMER("ShadowMapAgent_Execute");)

	STD_XBOX_ONLY(m_shadowMapAgent.Execute();)

	STD_XBOX_ONLY(RND_POP_TIMER();)
	STD_PC_ONLY(RND_PUSH_TIMER("ShadowMapAgent_Execute");)
	STD_XBOX_ONLY(RND_PUSH_TIMER("RadianceAgent");)
	STD_PC_ONLY(m_shadowMapAgent.Execute();) STD_XBOX_ONLY(m_radianceAgent.SetInputList(0, m_pInputLists[0]);)
	STD_XBOX_ONLY(m_radianceAgent.SetInputList(1, m_portalAgent.GetOutputList(RND_PORTALLIST_ALLDYNAMIC, 0));)
	STD_PC_ONLY(RND_POP_TIMER();)
	STD_XBOX_ONLY(m_radianceAgent.Execute();)
	STD_PC_ONLY(RND_PUSH_TIMER("RadianceAgent");) STD_XBOX_ONLY(RND_POP_TIMER();)
#ifndef _XBOX
	m_radianceAgent.SetInputList(0, m_pInputLists[0]);
	m_radianceAgent.SetInputList(1, m_portalAgent.GetOutputList(RND_PORTALLIST_ALLDYNAMIC, 0));
	m_radianceAgent.Execute();
	RND_POP_TIMER();
#endif
	pCameraCacheRunner = pCameraCache;
	while (pCameraCacheRunner)
	{
		TRndCamera* pCamera = pCameraCacheRunner->m_pCamera;
		TRndCameraState::PushCurrent(pCamera);
#ifdef _XBOX
		RND_PUSH_TIMER("RainSplashAgent");
		m_rainSplashAgent.SetInputList(0, m_pInputLists[0]);
		m_rainSplashAgent.Execute();
		RND_POP_TIMER();
#endif
		STD_PC_ONLY(RND_PUSH_TIMER("RainSplashAgent");)
		STD_XBOX_ONLY(RND_PUSH_TIMER("SortingAgent_World");)
		STD_PC_ONLY(m_rainSplashAgent.SetInputList(0, m_pInputLists[0]); m_rainSplashAgent.Execute();)
		STD_PC_ONLY(RND_POP_TIMER();)


		STD_PC_ONLY(RND_PUSH_TIMER("SortingAgent_World");)


		unsigned int sortingHints = 0x23000b;
		sortingHints |= 0x100000;

		if (!pCamera->IsReflection())
			sortingHints |= RND_EXEC_CONDITIONAL_CULL;

		m_sortingAgent.SetExecutionHints(sortingHints);

		if (TRndPortalAgent::s_debugEnabledConditionalCull)
		{

			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, &pCameraCacheRunner->m_pStatic);
			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL1, &pCameraCacheRunner->m_pDynamic);
		}
		else
			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, &pCameraCacheRunner->m_pStaticAndDynamic);

		m_sortingAgent.SetInputList(RND_SORTINPUTLIST_SKYBOX, &pCameraCacheRunner->m_pSkybox);
		m_sortingAgent.Execute();

		STD_XBOX_ONLY(RND_POP_TIMER();)



		STD_XBOX_ONLY(RND_PUSH_TIMER("ProcTextureAgent_World");)
		STD_PC_ONLY(RND_POP_TIMER();)
		STD_XBOX_ONLY(m_procTextureAgent.SetInputList(0, &pCameraCacheRunner->m_pStaticAndDynamic); m_procTextureAgent.Execute();)
		STD_XBOX_ONLY(RND_POP_TIMER();)
#ifndef _XBOX
		RND_PUSH_TIMER("ProcTextureAgent_World");
		m_procTextureAgent.SetInputList(0, &pCameraCacheRunner->m_pStaticAndDynamic);
		m_procTextureAgent.Execute();
		RND_POP_TIMER();
#endif


		unsigned int renderingFlags = RND_EXEC_COLOR;






		if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEZPREPASS))

			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_ZPREPASS_OPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_CONCATENATED_ZPREPASS, 0), RND_MODE_ZPREPASS, false);







		if (!pCamera->IsReflection() && !TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEZPREPASS))
		{
			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_CONDITIONALS, m_sortingAgent.GetOutputList(RND_SORTLIST_CONDITIONALPASS, 0), RND_MODE_CONDITIONALPASS, false);

			renderingFlags |= 0x30;
		}


		STD_XBOX_ONLY(RND_PUSH_TIMER("RenderAgent_World");)




		STD_PC_ONLY(RND_PUSH_TIMER("RenderAgent_World");)



		m_renderAgent.SetExecutionHints(renderingFlags | 0x40);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_OPAQUES, m_sortingAgent.GetOutputList(RND_SORTLIST_OPAQUE, 0), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_SKYBOXOPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_SKYBOX_OPAQUE, 0), RND_MODE_NORMAL, true);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_SKYBOXTRANSPARENT, m_sortingAgent.GetOutputList(RND_SORTLIST_SKYBOX_TRANSLUCENT, 0), RND_MODE_NORMAL, true);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 0), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();
		renderingFlags = (renderingFlags & ~0x10) | 1;


		m_renderAgent.SetExecutionHints(renderingFlags);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 1), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();




		m_renderAgent.SetExecutionHints(renderingFlags);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 2), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_OPAQUE_ZPREPASS, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_OPAQUE, 2), RND_MODE_ZPREPASS, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_OPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_OPAQUE, 2), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_TRANSPARENT_ZPREPASS, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_TRANSPARENT, 2), RND_MODE_ZPREPASS, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_TRANSPARENT, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_TRANSPARENT, 2), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();
		STD_XBOX_ONLY(RND_POP_TIMER();)




		STD_PC_ONLY(RND_POP_TIMER();)


		m_motionBlurAgent.ReadCameraData();



		TRndCameraState::GetDepthCoefficients(TRndVFX::s_currentDepthCoeffs[0], TRndVFX::s_currentDepthCoeffs[1], TRndVFX::s_currentDepthCoeffs[2], TRndVFX::s_currentDepthCoeffs[3]);



		m_volumetricAgent.SetInputList(0, &pCameraCacheRunner->m_pVolumetric);
		m_volumetricAgent.Execute();
		m_motionBlurAgent.SetInputList(0, &pCameraCacheRunner->m_pMotionBlur);
		m_motionBlurAgent.Execute();



		STD_XBOX_ONLY(RND_PUSH_TIMER("ReflectionAgent_World");)

		STD_XBOX_ONLY(m_reflectionAgent.Execute();)

		STD_XBOX_ONLY(RND_POP_TIMER();)
		STD_PC_ONLY(RND_PUSH_TIMER("ReflectionAgent_World");)

		STD_PC_ONLY(m_reflectionAgent.Execute();)

		STD_PC_ONLY(RND_POP_TIMER();)

		if (!pCamera->IsReflection())
		{

			TRndDisplayManager::RenderBlurredBackBufferBands();



			m_weatherAgent.SetInputList(0, m_pInputLists[0]);
			m_weatherAgent.Execute();



			TRndWeatherParticleFog::DoAllRendering(pCamera);



			m_renderAgent.SetExecutionHints(1);
			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_OPAQUES, m_sortingAgent.GetOutputList(RND_SORTLIST_OPAQUE, 3), RND_MODE_NORMAL, false);
			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 3), RND_MODE_NORMAL, false);
			m_renderAgent.Execute();
		}


		TRndCameraState::PopCurrent();

		pCameraCacheRunner = pCameraCacheRunner->m_pNext;
	}


	m_reflectionAgent.CleanupData(pCameraCache, &pReflectionPlaneSectorInfo);


	CleanTemporaryRenderableFlags();
}
// FUNCTION: SHH 0x11143a70 // FUNCTION: SHH360 0x829607e0
