#ifdef _XBOX
#include "StdHash.h"
#endif
#include "rndParticleSynthImplement.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdMemory.h"
#include "StdSimple.h"
#include "../material/RndTexture.h"
// flags-x360: /D RND_HINT_INTERNAL /GS-
#include "StdDynArray.hpp"
// include-x360: c:\slayer\main\Slayer\Standard
namespace { enum { TEMPLATE_CACHE_DIVISOR = 1009 }; }

// GLOBAL: SHH 0x11dfc824
TRndParticleGroup* TParticleSynthSlayerInterface::s_particleGroup;
#include "../Geometry/RndModel.hpp"
#include "StdAssert.h"
#include "RndParticle.h"
#include "../Geometry/RndParticleGeom.h"
#include "../material/RndMaterial_Particle.h"
#include "../RndTimers.h"
#include "StdPlatformGuard.h"
const TRndParticleInstanceAttributes* TParticleSynthSlayerInterface::s_pInstanceAttributes;
bool TParticleSynthSlayerInterface::s_shouldApplyNoSectoringHint;














TParticleSynthSlayerInterface::TParticleSynthSlayerInterface() // FUNCTION: SHH 0x10fe5070 // FUNCTION: SHH360 0x8282a640
{
	Mem_PushCategory("Particle synth", MEMORYGROUP_PROGRAMMING);

	SetInterface(this);



	m_nMatrixSeries = 0;
	m_pMatrixSeries = 0;
	m_hCachedTemplates.SetDivisor(TEMPLATE_CACHE_DIVISOR);
	s_particleGroup = 0;
	Mem_PopCategory("Particle synth");

}


TParticleSynthSlayerInterface::~TParticleSynthSlayerInterface() // FUNCTION: SHH 0x10fe5180 // FUNCTION: SHH360 0x8282a750
{
}



void TParticleSynthSlayerInterface::SetMatrixSeries(TMatrix4* pMatrices, int nMatrices) // FUNCTION: SHH 0x10fe5210 // FUNCTION: SHH360 0x82826960
{
	m_pMatrixSeries = pMatrices;
	m_nMatrixSeries = nMatrices;
}



TResource<TFXTemplate> TParticleSynthSlayerInterface::Template_Lock(const char* pszTemplateName, TFXType aTemplateType) // FUNCTION: SHH 0x10fe5230 // STUB: SHH360 0x82827740
{
	TResource_Base* pResource = 0;

	switch (aTemplateType)
	{
	case FXNONE:
	case FXPARTICLE:
		pResource = ReadThroughTemplateCache(pszTemplateName, RESOURCETYPE_PARTICLE_TEMPLATE, true);
		break;
	case FXMESH:
		pResource = ReadThroughTemplateCache(pszTemplateName, RESOURCETYPE_MESHFX_TEMPLATE, true);
		break;
	}

	return TResource<TFXTemplate>(pResource);
}



TResource<TFXGroupTemplate> TParticleSynthSlayerInterface::Group_Lock(const char* pszGroupName) // FUNCTION: SHH 0x10fe52a0 // FUNCTION: SHH360 0x828277a8
{

	TResource<TFXGroupTemplate> hGroup(ReadThroughTemplateCache(pszGroupName, RESOURCETYPE_PARTICLE_GROUP, true));

	return hGroup;
}

bool TParticleSynthSlayerInterface::Group_IsLocked(const char* pszGroupName) // FUNCTION: SHH 0x10fe52e0 // FUNCTION: SHH360 0x8282a8b8
{
	char lookupName[256];

	StrCpy(lookupName, IStandard->base.pIF->Res()->QueryResourceTypeExtension(RESOURCETYPE_PARTICLE_GROUP));
	StrCat(lookupName, pszGroupName);

	return m_hCachedTemplates.Find(TString::GetBetterHash(lookupName)) != 0;
}



TResource_Base* TParticleSynthSlayerInterface::ReadThroughTemplateCache(const char* filename, unsigned int type, bool bUseDefault) // FUNCTION: SHH 0x10fe5360 // STUB: SHH360 0x82826970
{
	TResource_Base* pTemplate = 0;
	Mem_PushCategory("Particles", MEMORYGROUP_FX_UI);
	if (!pTemplate)
	{
		if (type == RESOURCETYPE_TEXTURE)
		{
			if (IStandard->base.pIF->Res()->IsPreCaching())
				pTemplate = IStandard->base.pIF->Res()->PreCache(filename, type, 0);
			// Retail creates the texture in both the precache and runtime paths.
			pTemplate = TRndTexture::CreateFromAsset(filename).m_pResBase;
		}
		else
		{
			if (IStandard->base.pIF->Res()->IsPreCaching())
				pTemplate = IStandard->base.pIF->Res()->PreCache(filename, type, 0);
			else
				pTemplate = IStandard->base.pIF->Res()->GetResource(filename, type);
			IStandard->base.pIF->Res()->Lock(pTemplate, 0);
		}
	}
	Mem_PopCategory("Particles");
	return pTemplate;
}







int TParticleSynthSlayerInterface::Render(const TParticle* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe, bool linear) // FUNCTION: SHH 0x10fe55a0 // FUNCTION: SHH360 0x82828b48
{
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOPARTICLES)) return 0;
	if (!pList) return 0;
	if (!attributes.m_ParticleCount) return 0;
	if (!attributes.m_pParticleGeom) return 0;

	STD_XBOX_ONLY(TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_FX);)
	STD_XBOX_ONLY(RND_PUSH_TIMER("ParticleSynthRender");)



	STD_PC_ONLY(TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_FX);)
	STD_PC_ONLY(RND_PUSH_TIMER("ParticleSynthRender");)

	TRndParticleGeom* pGeom = attributes.m_pParticleGeom;

	if (pGeom)
	{
		TResource<TRndMaterial> pMaterial;
		TVector minPos, maxPos;
		TRndMaterialType materialType;
		switch (attributes.m_AlignMode)
		{

		default:
			materialType = RND_MATERIAL_PARTICLE_BILLBOARD;
			break;
		case 1:
			materialType = RND_MATERIAL_PARTICLE_VELOCITY;
			break;
		case 2:
			materialType = RND_MATERIAL_PARTICLE_NORMAL;
		}


		TRndParticleDepthCase bZTest = static_cast<TRndParticleDepthCase>(!(attributes.m_renderFlags & 4));
		TRndParticleBlendCase bBlendAdd = static_cast<TRndParticleBlendCase>(attributes.m_BlendMode == 0);
		unsigned int shaderType = RND_PARTICLE_SHADER_NORMAL;

		if (attributes.m_pHeightMap.IsPtrValid())
			shaderType |= RND_PARTICLE_SHADER_VOLUMETRIC;

		if (attributes.m_renderFlags & 0x80)
		{

			TRndDisplayManager::RequestBlurredBackBufferBands();

			shaderType |= RND_PARTICLE_SHADER_REFRACTION;

			pGeom->SetRenderPassHint_PostBackBufferBlur();
		}
		else
			pGeom->SetRenderPassHint_Particles();

		pMaterial = TRndMaterial_Particle::GetMaterial(materialType, bZTest, bBlendAdd, static_cast<TRndParticleShaderCase>(shaderType));

		pGeom->SetMaterial(pMaterial);
		pGeom->SetTexture(attributes.m_TextureHandle);
		pGeom->SetNormalMap(attributes.m_pNormalMap);
		pGeom->SetDensityMap(attributes.m_pHeightMap);
		pGeom->SetSpinOffset(attributes.m_SpinCenter);
		pGeom->SetFrameCount(attributes.m_nTexFrameCount);
		pGeom->SetFrameCountAcross(attributes.m_nTexFrameCountAcross);
		pGeom->SetFrameCountDown(attributes.m_nTexFrameCountDown);
		pGeom->SetFadeMult(attributes.m_fFadeMult);

		pGeom->SetDiffuseMultiplier(TRndColorConvert(attributes.m_diffuseTint));
		pGeom->SetSpecularMultiplier(TRndColorConvert(attributes.m_specularTint));
		pGeom->SetSpecularPower(attributes.m_specularPower);
		pGeom->m_bLocalLightIsSunlight = (attributes.m_renderFlags & 0x40) != 0;

		pGeom->SetRefractionScale(attributes.m_refractionScale);


		if (s_pInstanceAttributes)
		{
			pGeom->m_instanceAttributes = *s_pInstanceAttributes;
			pGeom->m_sortBias = s_pInstanceAttributes->m_sortBias;
			pGeom->m_sortingGroup = s_pInstanceAttributes->m_sortingGroup;
		}




		TParticle* pParticle = const_cast<TParticle*>(pList);

		TParticle* pool = pParticle->GetPoolPointer();


		TRndImmStream& vtx2 = pGeom->GetStream(IMMSTREAM_CONTROL);



		Mem_PushCategory("ParticleIMMBuffers", MEMORYGROUP_FX_UI);


		bool status = vtx2.Lock(0, -1);


		Mem_PopCategory("ParticleIMMBuffers");

		if (status)
		{
			if (attributes.m_ParticleCount)
			{
				float size = pParticle->wsSize * TRndScalar(0.5);

				minPos = pParticle->wsPt - size;
				maxPos = pParticle->wsPt + size;


				TParticleStream control;

				control.Set(*pParticle);

				if (bWireframe)
					control.m_vColor = PARTICLE_STREAM_COLOR(TColor(255, 0, 255, 0));

				unsigned char alpha = static_cast<unsigned char>(pParticle->wsColor.a * attributes.m_fFadeMult);
				control.m_vColor = (alpha << 24) | (pParticle->wsColor.b << 16) | (pParticle->wsColor.g << 8) | pParticle->wsColor.r;

				vtx2.SetData(&control);
				vtx2.Next();


				int requiredElements;

				if (attributes.m_ParticleCount > vtx2.GetElementCount()) requiredElements = vtx2.GetElementCount();
				else requiredElements = attributes.m_ParticleCount;

				while (--requiredElements > 0)
				{
					pParticle = pParticle->Next();

					if (pParticle)
					{

						TParticleStream control;

						control.Set(*pParticle);

						if (bWireframe)
							control.m_vColor = PARTICLE_STREAM_COLOR(TColor(255, 0, 255, 0));

						unsigned char alpha = static_cast<unsigned char>(pParticle->wsColor.a * attributes.m_fFadeMult);
						control.m_vColor = (alpha << 24) | (pParticle->wsColor.b << 16) | (pParticle->wsColor.g << 8) | pParticle->wsColor.r;

						vtx2.SetData(&control);
						vtx2.Next();


						float psize = pParticle->wsSize * TRndScalar(0.5);
						TVector pos(pParticle->wsPt);
						TVector posmin = pos - psize;
						TVector posmax = pos + psize;


						if (posmin.x < minPos.x) minPos.x = posmin.x;
						else if (posmin.x > maxPos.x) maxPos.x = posmin.x;
						if (posmin.y < minPos.y) minPos.y = posmin.y;
						else if (posmin.y > maxPos.y) maxPos.y = posmin.y;
						if (posmin.z < minPos.z) minPos.z = posmin.z;
						else if (posmin.z > maxPos.z) maxPos.z = posmin.z;

						if (posmax.x < minPos.x) minPos.x = posmax.x;
						else if (posmax.x > maxPos.x) maxPos.x = posmax.x;
						if (posmax.y < minPos.y) minPos.y = posmax.y;
						else if (posmax.y > maxPos.y) maxPos.y = posmax.y;
						if (posmax.z < minPos.z) minPos.z = posmax.z;
						else if (posmax.z > maxPos.z) maxPos.z = posmax.z;
					}
					else
						break;
				}
			}

			vtx2.Unlock();
		}


		TVector centre = (maxPos + minPos) * 0.5f;
		TVector corner = maxPos - centre;
		TBoundSphere bound;
		bool bLocallySectored = (attributes.m_renderFlags & 0x20) != 0;

		bound.m_center = centre;
		bound.m_radius = corner.Length();


		if (m_nMatrixSeries)
		{

			for (int i = 0; i < m_nMatrixSeries; i++)
			{
				TRndInstancedImmGeometry* pInstancedParticle = new TRndInstancedImmGeometry;
				TMatrix4& refWorldMtx = pInstancedParticle->GetWorldTransform();


				pInstancedParticle->m_pTemplateGeometry = pGeom;


				if (attributes.m_renderFlags & 2)
					refWorldMtx = m_pMatrixSeries[i] * tmObject;
				else
					refWorldMtx = m_pMatrixSeries[i];


				bound.m_center = refWorldMtx * centre;

				if (bLocallySectored)
					pInstancedParticle->MakeSectorable();

				if (attributes.m_renderFlags & 0x80)
					pInstancedParticle->SetRenderPassHint_PostBackBufferBlur();
				else
					pInstancedParticle->SetRenderPassHint_Particles();
				pInstancedParticle->SetBoundSphere(bound);
				pInstancedParticle->AddToRenderList(renderList);
			}
		}
		else
		{
			if (bLocallySectored) pGeom->MakeSectorable();
			pGeom->SetBoundSphere(bound);
			TRndParticleGroup* fxGroup = GetParticleGroup();
			if (fxGroup)
				fxGroup->AddToGroup(pGeom, renderList);
			else
				pGeom->AddToRenderList(renderList, -1);
		}
	}
	STD_XBOX_ONLY(RND_POP_TIMER();)




	STD_PC_ONLY(RND_POP_TIMER();)
	TTimerManager::PopGroup(TIMERCAT_FX);

	return attributes.m_ParticleCount;
}






int TParticleSynthSlayerInterface::Render(const TParticlePage* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe) // FUNCTION: SHH 0x10fe6bd0 // FUNCTION: SHH360 0x82826a70
{
	return 0;
}





int TParticleSynthSlayerInterface::Render(TVector& center, float radius, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList) // FUNCTION: SHH 0x10fe6be0 // FUNCTION: SHH360 0x82829968
{


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOPARTICLES) || attributes.m_ParticleCount <= 0 || attributes.m_pParticleGeom <= 0)
		return 0;
#ifdef _XBOX
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_FX);
	RND_PUSH_TIMER("ParticleSynthRender");
#else


	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_FX);
	RND_PUSH_TIMER("ParticleSynthRender");
#endif
	TRndParticleGeom* pGeom = attributes.m_pParticleGeom;
	int nParticles = 0;
	if (pGeom)
	{
		TResource<TRndMaterial> pMaterial;
		if (s_shouldApplyNoSectoringHint)
		{
			pGeom->DisableFrustumCulling();
			pGeom->DisableSectorable();
			pGeom->m_smFlags = 0xffffffff;
		}

		TRndMaterialType materialType;
		switch (attributes.m_AlignMode)
		{
		default:
			materialType = RND_MATERIAL_PARTICLE_BILLBOARD;
			break;
		case 1:
			materialType = RND_MATERIAL_PARTICLE_VELOCITY;
			break;
		case 2:
			materialType = RND_MATERIAL_PARTICLE_NORMAL;
			break;
		}
		TRndParticleDepthCase depthCase = static_cast<TRndParticleDepthCase>(!(attributes.m_renderFlags & 4));
		TRndParticleBlendCase blendCase = static_cast<TRndParticleBlendCase>(attributes.m_BlendMode == 0);
		unsigned int shaderCase = RND_PARTICLE_SHADER_NORMAL;
		if (attributes.m_pHeightMap.IsPtrValid())
			shaderCase |= RND_PARTICLE_SHADER_VOLUMETRIC;
		if (attributes.m_renderFlags & 0x80)
		{
			TRndDisplayManager::RequestBlurredBackBufferBands();
			shaderCase |= RND_PARTICLE_SHADER_REFRACTION;
			pGeom->SetRenderPassHint_PostBackBufferBlur();
		}
		else
		{
			pGeom->SetRenderPassHint_Particles();
		}
		pMaterial = TRndMaterial_Particle::GetMaterial(materialType, depthCase, blendCase, static_cast<TRndParticleShaderCase>(shaderCase));
		pGeom->SetMaterial(pMaterial);

		pGeom->SetTexture(attributes.m_TextureHandle);
		pGeom->SetNormalMap(attributes.m_pNormalMap);
		pGeom->SetDensityMap(attributes.m_pHeightMap);
		pGeom->SetSpinOffset(attributes.m_SpinCenter);
		pGeom->SetFrameCount(attributes.m_nTexFrameCount);
		pGeom->SetFrameCountAcross(attributes.m_nTexFrameCountAcross);
		pGeom->SetFrameCountDown(attributes.m_nTexFrameCountDown);
		pGeom->SetFadeMult(attributes.m_fFadeMult);
		pGeom->SetDiffuseMultiplier(TRndColorConvert(attributes.m_diffuseTint));
		pGeom->SetSpecularMultiplier(TRndColorConvert(attributes.m_specularTint));
		pGeom->SetSpecularPower(attributes.m_specularPower);
		pGeom->m_bLocalLightIsSunlight = (attributes.m_renderFlags & 0x40) != 0;
		pGeom->SetRefractionScale(attributes.m_refractionScale);
		if (s_pInstanceAttributes)
		{
			pGeom->m_instanceAttributes = *s_pInstanceAttributes;
			pGeom->m_sortBias = s_pInstanceAttributes->m_sortBias;
			pGeom->m_sortingGroup = s_pInstanceAttributes->m_sortingGroup;
		}

		TBoundSphere bound;
		bool bSectorable = (attributes.m_renderFlags & 0x20) != 0;
		bound.m_center = center;
		bound.m_radius = radius;
		nParticles += attributes.m_ParticleCount;

		if (m_nMatrixSeries)
		{
			for (int i = 0; i < m_nMatrixSeries; i++)
			{
				TRndInstancedImmGeometry* pInstance = new TRndInstancedImmGeometry;
				TMatrix4& mtx = pInstance->GetWorldTransform();
				pInstance->m_pTemplateGeometry = pGeom;
				if (attributes.m_renderFlags & 2)
					mtx = m_pMatrixSeries[i] * tmObject;
				else
					mtx = m_pMatrixSeries[i];
				bound.m_center = mtx * center;
				if (bSectorable)
					pInstance->MakeSectorable();
				if (attributes.m_renderFlags & 0x80)
					pInstance->SetRenderPassHint_PostBackBufferBlur();
				else
					pInstance->SetRenderPassHint_Particles();
				pInstance->SetBoundSphere(bound);
				pInstance->AddToRenderList(renderList);
			}
		}
		else
		{
			if (bSectorable)
				pGeom->MakeSectorable();
			pGeom->SetBoundSphere(bound);
			TRndParticleGroup* pGroup = GetParticleGroup();
			if (pGroup)
				pGroup->AddToGroup(pGeom, renderList);
			else
				pGeom->AddToRenderList(renderList, -1);
		}
	}



























#ifdef _XBOX
	RND_POP_TIMER();
	TTimerManager::PopGroup(TIMERCAT_FX);
#else


	RND_POP_TIMER();
	TTimerManager::PopGroup(TIMERCAT_FX);
#endif
	return nParticles;
}

TResource<TRndTexture> TParticleSynthSlayerInterface::Texture_Precache(const char* pszTextureName, bool bUseDefault) // FUNCTION: SHH 0x10fe7630 // STUB: SHH360 0x828277f0
{
	return TResource<TRndTexture>(ReadThroughTemplateCache(pszTextureName, RESOURCETYPE_TEXTURE, bUseDefault));
}



void TParticleSynthSlayerInterface::Texture_Uncache(TResource<TRndTexture>& hTexture) // FUNCTION: SHH 0x10fe7660 // FUNCTION: SHH360 0x8282a3f8
{
	if (IStandard->base.pIF->Res())
		IStandard->base.pIF->Res()->Unlock(hTexture.m_pResBase, false, false);
	else
		hTexture.Free(false);
}





int TParticleSynthSlayerInterface::Texture_FrameCount(TResource<TRndTexture>& hndTexture) // FUNCTION: SHH 0x10fe76b0 // The texture accessor call reserves a different stack frame. // FUNCTION: SHH360 0x82827848
{
	if (hndTexture.IsPtrValid())
	{
		return hndTexture->NumFrames();
	}
	else
		return 0;
}



void TParticleSynthSlayerInterface::Texture_GetSize(TResource<TRndTexture>& hndTexture, int& nWidth, int& nHeight) // FUNCTION: SHH 0x10fe7710 // The width and height accessor calls reserve different stack slots. // FUNCTION: SHH360 0x828278b0
{
	if (hndTexture.IsPtrValid())
	{
		nWidth = hndTexture->Width();
		nHeight = hndTexture->Height();
	}
	else
	{
		nWidth = 0;
		nHeight = 0;
	}
}







TResource<TRndModel> TParticleSynthSlayerInterface::AllocMeshModelInst(const TString& strFilename) // FUNCTION: SHH 0x10fe77a0 // FUNCTION: SHH360 0x8282a288
{
	TResource<TRndModel> pModel;
	bool lowresMesh = false;

	TFileName resName(strFilename, LOWERCASE);


	unsigned int flags = 0;

	TResource<TRndModel> pTemplate;
	IStandard->base.pIF->Res()->PreCache(pTemplate, resName, RESOURCETYPE_MODEL, flags);
	IStandard->base.pIF->Res()->Lock(pTemplate);

	if (pTemplate.IsPtrValid())
	{
		pModel.Allocate(RESOURCETYPE_MODEL);
		pModel->CreateFromTemplate(pTemplate, 0);
	}

	// Nothing reads the flag; both builds still store false here.
	lowresMesh = false;




	return pModel;
}



void TParticleSynthSlayerInterface::FreeMeshModelInst(TResource<TRndModel>& pRndModel) // FUNCTION: SHH 0x10fe78e0 // FUNCTION: SHH360 0x8282a430
{
#ifdef _XBOX
	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#else



	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#endif
	TResource_Base* pTemplate = pRndModel->m_pTemplate.m_pResBase;

	pRndModel.Free(false);

	IStandard->base.pIF->Res()->Unlock(pTemplate, false, false);
}
bool TParticleSynthSlayerInterface::GetMeshVector(TResource<TRndModel>& pRndModel, const TMatrix4& tmObject, TVector& vPosition, TVector& vNormal) // FUNCTION: SHH 0x10fe7a10 // FUNCTION: SHH360 0x82826a78
{
	return false;












}



int TParticleSynthSlayerInterface::QueryMeshCount(TResource<TRndModel>& pRndModel) const // FUNCTION: SHH 0x10fe7a20 // FUNCTION: SHH360 0x82827938
{
#ifdef _XBOX
	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#else



	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#endif
	return pRndModel->GetNumMeshes();
}

const char* TParticleSynthSlayerInterface::QueryMeshName(TResource<TRndModel>& pRndModel, int idx) const // FUNCTION: SHH 0x10fe7b30 // FUNCTION: SHH360 0x82827a08
{
#ifdef _XBOX
	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#else



	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#endif
	return pRndModel->GetMesh(static_cast<unsigned short>(idx))->GetName();
}

int TParticleSynthSlayerInterface::QueryBlendShapeCount(TResource<TRndModel>& pRndModel) const // FUNCTION: SHH 0x10fe7c50 // FUNCTION: SHH360 0x82827bc0
{
#ifdef _XBOX
	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#else



	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
#endif
	const TRndBlendShapeData* pBlendShapeData = pRndModel->GetBlendShapeData();
	if (pBlendShapeData)
		return pBlendShapeData->m_numBlendShapes;
	return 0;
}


const char* TParticleSynthSlayerInterface::QueryBlendShapeName(TResource<TRndModel>& pRndModel, int idx) const // FUNCTION: SHH 0x10fe7d70 // FUNCTION: SHH360 0x82827ca0
{
#ifdef _XBOX
	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));
	const TRndBlendShapeData* pBlendShapeData = pRndModel->GetBlendShapeData();
	if (pBlendShapeData)
	{
#endif
	STD_PC_ONLY(ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));) STD_XBOX_ONLY(ASSERTMSG(idx < pBlendShapeData->m_numBlendShapes, TString("Blend shape name query out of bounds."));)
#ifndef _XBOX
	const TRndBlendShapeData* pBlendShapeData = pRndModel->GetBlendShapeData();
	if (pBlendShapeData)
	{
		ASSERTMSG(idx < pBlendShapeData->m_numBlendShapes, TString("Blend shape name query out of bounds."));
#endif
		return pBlendShapeData->m_pBlendShapeNames[idx];
	}
	return 0;
}
// Compiler-generated in this object:
// FUNCTION: SHH 0x10fe8b50 ??_ETParticleSynthInterface@@UAEPAXI@Z // FUNCTION: SHH360 0x828268f8
// FUNCTION: SHH 0x10fe8c10 ??_GTParticleSynthSlayerInterface@@UAEPAXI@Z // FUNCTION: SHH360 0x8282a848
// FUNCTION: SHH 0x10fe99e0 ??_GTRndVisualHintQueue@@UAEPAXI@Z // FUNCTION: SHH360 0x82826148
// FUNCTION: SHH 0x10fe9ae0 ??_GTRndRenderable@@UAEPAXI@Z // FUNCTION: SHH360 0x828275d8
// FUNCTION: SHH 0x10fe9d50 ??_GTRndStaticRenderable@@UAEPAXI@Z // FUNCTION: SHH360 0x82828760
// FUNCTION: SHH 0x10fe9d90 ??1TRndStaticRenderable@@UAE@XZ // FUNCTION: SHH360 0x82827730
// FUNCTION: SHH 0x10fe9db0 ??_GTRndDynamicRenderable@@UAEPAXI@Z // FUNCTION: SHH360 0x82828978
// FUNCTION: SHH 0x10fe9df0 ??1TRndDynamicRenderable@@UAE@XZ // FUNCTION: SHH360 0x82827738
// FUNCTION: SHH 0x10fe9e20 ??_GTRndInstancedImmGeometry@@UAEPAXI@Z // FUNCTION: SHH360 0x82828b08



































// FUNCTION: SHH 0x10fe9e50 ?SetData@TRndImmStreamAPI@@QAEXPAX@Z // FUNCTION: SHH360 0x82826658
// FUNCTION: SHH 0x10fe9ed0 ?Set@TParticleStream@@QAEXABUTParticle@@@Z // FUNCTION: SHH360 0x82826768
// FUNCTION: SHH 0x10fea090 ?SetBits@TRndSMData@@AAEXI@Z // FUNCTION: SHH360 0x828262a0

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82826018 ??HTVectorP@@QBA?AU0@M@Z
// FUNCTION: SHH360 0x82826040 ??GTVectorP@@QBA?AU0@M@Z
// FUNCTION: SHH360 0x82826280 ??0TRndPlaneCache@@QAA@XZ
// FUNCTION: SHH360 0x828262b8 ??4TRndSMData@@QAAAAU0@I@Z
// FUNCTION: SHH360 0x828262d0 ??0TRndSMData@@QAA@XZ
// FUNCTION: SHH360 0x828262e8 ??4TRndThreadSafeFlags32@@QAAAAU0@I@Z
// FUNCTION: SHH360 0x82826328 ??0TRndThreadSafeFlags32@@QAA@XZ
// FUNCTION: SHH360 0x828265e8 ??0TRndSectorList@@QAA@XZ
// FUNCTION: SHH360 0x828265f8 ?GetWorldTransform@TRndDynamicRenderable@@QAAAAUTMatrix4@@XZ
// FUNCTION: SHH360 0x82826648 ?GetElementCount@TRndImmStream@@QAAIXZ
// FUNCTION: SHH360 0x82826650 ??2TRndInstancedImmGeometry@@SAPAXI@Z
// FUNCTION: SHH360 0x828268c0 ?SetInterface@TParticleSynthInterface@@SAXPAU1@@Z
// FUNCTION: SHH360 0x82826940 ?GetParticleGroup@TParticleSynthSlayerInterface@@SAPAUTRndParticleGroup@@XZ
// FUNCTION: SHH360 0x82826950 ??0TParticleSynthInterface@@QAA@XZ
// FUNCTION: SHH360 0x82826a68 ??0TParticleStream@@QAA@XZ
// FUNCTION: SHH360 0x82826a80 ??0?$TRndMergeableFlags@I@@QAA@XZ
// FUNCTION: SHH360 0x82826a98 ??4?$TRndMergeableFlags@I@@QAAAAU0@I@Z
// FUNCTION: SHH360 0x82826ab0 ??0?$TRndMergeableFlags@G@@QAA@XZ
// FUNCTION: SHH360 0x82826ac8 ??4?$TRndMergeableFlags@G@@QAAAAU0@G@Z
// FUNCTION: SHH360 0x82826ae0 ??0?$TResource@UTFXTemplate@@@@QAA@PAUTResource_Base@@@Z
// FUNCTION: SHH360 0x82826ae8 ??0?$TResource@UTFXGroupTemplate@@@@QAA@PAUTResource_Base@@@Z
// FUNCTION: SHH360 0x82826af0 ??Y?$TRndMergeableFlags@G@@QAAAAU0@G@Z
// FUNCTION: SHH360 0x82826b20 ??Z?$TRndMergeableFlags@G@@QAAAAU0@G@Z
// FUNCTION: SHH360 0x82826b50 ??0?$THash@PAUTResource_Base@@@@QAA@XZ
// FUNCTION: SHH360 0x82826cb0 ?second@iterator@?$THash@PAUTResource_Base@@@@QBAAAPAUTResource_Base@@XZ
// FUNCTION: SHH360 0x82826cc0 ??8iterator@?$THash@PAUTResource_Base@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x82826cf0 ??0iterator@?$THash@PAUTResource_Base@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82826d10 ??Eiterator@?$THash@PAUTResource_Base@@@@QAAAAU01@XZ
// FUNCTION: SHH360 0x82826da0 ??$PreCache@UTRndModel@@@TResourceManager@@QAAXAAU?$TResource@UTRndModel@@@@ABUTIDString@@II@Z
// FUNCTION: SHH360 0x82826de0 ??0iterator@?$THash@PAUTResource_Base@@@@QAA@PBU1@PAUTHashNode@1@H@Z
// FUNCTION: SHH360 0x82826df0 ?FreeNode@?$THash@PAUTResource_Base@@@@IAAXPAUTHashNode@1@@Z
// FUNCTION: SHH360 0x828273d8 ?Merge@?$TRndThreadSafeMergeableFlags@I@@QAAAAU1@XZ
// FUNCTION: SHH360 0x82827420 ?Merge@?$TRndThreadSafeMergeableFlags@G@@QAAAAU1@XZ
// FUNCTION: SHH360 0x82827628 ??0?$TRndThreadSafeMergeableFlags@G@@QAA@XZ
// FUNCTION: SHH360 0x82827648 ??0?$TRndThreadSafeMergeableFlags@I@@QAA@XZ
// FUNCTION: SHH360 0x82827dd0 ??Y?$TRndThreadSafeMergeableFlags@G@@QAAAAU0@G@Z
// FUNCTION: SHH360 0x82827e40 ??Z?$TRndThreadSafeMergeableFlags@G@@QAAAAU0@G@Z
// FUNCTION: SHH360 0x82827eb8 ??$PreCache@UTRndModel@@@TResourceManager@@QAAXAAU?$TResource@UTRndModel@@@@ABUTFileName@@II@Z
// FUNCTION: SHH360 0x82827f18 ??Eiterator@?$THash@PAUTResource_Base@@@@QAA?AU01@H@Z
// FUNCTION: SHH360 0x82827f68 ?Clear@?$THash@PAUTResource_Base@@@@QAAXXZ
// FUNCTION: SHH360 0x82828af8 ??1TRndInstancedImmGeometry@@UAA@XZ
// FUNCTION: SHH360 0x8282a370 ??0iterator@?$THash@PAUTResource_Base@@@@QAA@PBU1@@Z
// FUNCTION: SHH360 0x8282a3b8 ?Purge@?$THash@PAUTResource_Base@@@@QAAXXZ
// FUNCTION: SHH360 0x8282a530 ??1?$THash@PAUTResource_Base@@@@QAA@XZ
// FUNCTION: SHH360 0x8282a570 ?end@?$THash@PAUTResource_Base@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x8282a5b8 ?FindItem@?$THash@PAUTResource_Base@@@@QBA?AUiterator@1@I@Z
// FUNCTION: SHH360 0x8282a7b8 ?Find@?$THash@PAUTResource_Base@@@@QAAPAUTResource_Base@@I@Z

// FUNCTION: SHH360 0x82826b78 ?SetDivisor@?$THash@PAUTResource_Base@@@@QAAXI@Z
