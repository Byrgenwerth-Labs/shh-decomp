#include "rndWorld.h"
#include "RndSector.h"
#include "RndReflectionPlane.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdSimple.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndPortal.h"
#include "RndPortalAgent.h"
#include "../system/RndDisplayManager.h"
#include "../system/RndDirectory.h"
#include "../../../Standard/StdArchive.h"
#include "../../../Standard/StdFile.h"
#include "../../../StdGlobal/StdGlobalStream.h"
#include "../../../Standard/StdDynArray.hpp"
TResource<TRndWorld> TRndWorld::s_world; // GLOBAL: SHH 0x11e0da90
// flags-x360: /GS-

TRndWorld::TRndWorld() // FUNCTION: SHH 0x110ff750 // FUNCTION: SHH360 0x82928240
{
	m_nSectors = 0;
	m_sectors = 0;
	m_bWorldIsDirty = true;
	m_pSectorIsValid = 0;
	m_type = RND_RENDERABLE_WORLD;
	DisableFrustumCulling();
	DisableSectorable();
}




TRndWorld::~TRndWorld() // FUNCTION: SHH 0x110ff850 // FUNCTION: SHH360 0x82928330
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		if (m_sectors[i].IsPtrValid())
			IStandard->base.pIF->Res()->Unlock(m_sectors[i], true, false);
	}
	delete[] m_pSectorIsValid;
	delete[] m_sectors;
	m_pSectorIsValid = 0;
	m_sectors = 0;
}






void* TRndWorld::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x110ff990 // FUNCTION: SHH360 0x82928448
{
	Mem_PushCategory("World", MEMORYGROUP_ENVIRONMENT_ART);
	TRndWorld* pWorld = new TRndWorld;
	pWorld->m_loadedFilename = filename;
	archive.BeginEIFFMode();
	if (archive.version < 0xb0011)
	{
		int nSector;
		TEIFFFileDependency* dSector;
		archive.FileDependencies(nSector, dSector);
		for (int i = 0; i < nSector; ++i)
		{
			pWorld->m_sectorNames.Add(static_cast<const char*>(dSector[i].name));
		}
		delete[] dSector;
		if (archive.version > 0xb0000)
		{
			float ambientSkydomeIntensity;
			float materialIndirectScale;
			archive << ambientSkydomeIntensity;
			archive << materialIndirectScale;
		}
	}
	else
	{
		archive.ChunkBegin("MYSC", 0xffffffff, 0xff, false);
		float ambientSkydomeIntensity;
		float materialIndirectScale;
		archive << ambientSkydomeIntensity;
		archive << materialIndirectScale;
		if (archive.version > 0xb0017)
		{
			float ambientOcclusionContrast;
			float ambientOcclusionSamplingDistance;
			float ambientOcclusionSharpness;
			archive << ambientOcclusionContrast;
			archive << ambientOcclusionSharpness;
			archive << ambientOcclusionSamplingDistance;
		}
		if (archive.version > 0xb0022)
		{
			unsigned int numIndirectBounces;
			archive << numIndirectBounces;
		}
		if (archive.version > 0xb0019)
		{
			bool enableLightmaps;
			archive << enableLightmaps;
			TRndDisplayManager::s_useLightmaps = enableLightmaps;
			float lightmapTexelRatio;
			archive << lightmapTexelRatio;
			bool lightmapCompression;
			archive << lightmapCompression;
			unsigned int lightmapSuperSamplingFactor;
			archive << lightmapSuperSamplingFactor;
		}
		if (archive.version > 0xb0012 && archive.version < 0xb0017)
		{
			unsigned int nameLength = 0;
			char prefixName[1024];
			archive << nameLength;
			archive.Serialize(prefixName, nameLength);
		}
		archive.ChunkEnd("MYSC");
		archive.ChunkBegin("DPND", 0xffffffff, 0xff, false);
		unsigned int numDependencies = 0;
		archive << numDependencies;
		pWorld->m_nSectors = 0;
		for (unsigned int i = 0; i < numDependencies; ++i)
		{
			unsigned int nameLength = 0;
			unsigned short resourceType;
			char dependencyName[1024];
			archive << resourceType;
			archive << nameLength;
			archive.Serialize(dependencyName, nameLength);
			if (resourceType == RESOURCETYPE_SECTOR)
			{
				pWorld->m_nSectors++;
				pWorld->m_sectorNames.Add(static_cast<const char*>(dependencyName));
			}
		}
		archive.ChunkEnd("DPND");
	}
	archive.EndEIFFMode();
	Mem_PopCategory("World");
	return pWorld;
}

































































void TRndWorld::Resource_Init(void* pData) // FUNCTION: SHH 0x110ffdd0 // FUNCTION: SHH360 0x82924f78
{
	TRndWorld* pWorld = static_cast<TRndWorld*>(pData);
	pWorld->m_nSectors = pWorld->m_sectorNames.Length();
	pWorld->m_sectors = new TResource<TRndSector>[pWorld->m_nSectors];
	pWorld->m_pSectorIsValid = new bool[pWorld->m_nSectors];
	for (unsigned int i = 0; i < pWorld->m_nSectors; ++i)
	{
		int streamGroup = IStandard->base.pIF->Stream()->GetStreamGroupIndexFromSectorName(*pWorld->m_sectorNames[i]);
		IStandard->base.pIF->Res()->BeginStreamGroup(streamGroup);
		IStandard->base.pIF->Res()->GetResource(pWorld->m_sectors[i], pWorld->m_sectorNames[i], RESOURCETYPE_SECTOR);
		IStandard->base.pIF->Res()->Lock(pWorld->m_sectors[i], 0);
		IStandard->base.pIF->Res()->EndStreamGroup();
		pWorld->m_pSectorIsValid[i] = false;
		if (pWorld->m_sectors[i].IsPtrValid())
		{
			pWorld->m_pSectorIsValid[i] = true;
		}
		else if (streamGroup == -1)
		{
			Abort(TErrorString("Scene file '%s' refers to sector file '%s', which could not be found", pWorld->m_loadedFilename.GetFilePath(KEEP_EXT), *pWorld->m_sectorNames[i]));
		}
	}
	TRndSceneList* sceneList = TRndScene::GetSceneList(TRndScene::GetDefaultWorldListID());
	if (sceneList)
	{
		sceneList->AddRenderable(pWorld, 0);
	}
}
void TRndWorld::Resource_InitTool(void* pData) // FUNCTION: SHH 0x111001e0 // FUNCTION: SHH360 0x82925348
{
	TRndWorld* pWorld = static_cast<TRndWorld*>(pData);
	pWorld->m_nSectors = pWorld->m_sectorNames.Length();
	pWorld->m_sectors = new TResource<TRndSector>[pWorld->m_nSectors];
	pWorld->m_pSectorIsValid = new bool[pWorld->m_nSectors];
	for (unsigned int i = 0; i < pWorld->m_nSectors; ++i)
	{
		pWorld->m_pSectorIsValid[i] = true;
		IStandard->base.pIF->Res()->PreCache(pWorld->m_sectors[i], pWorld->m_sectorNames[i], RESOURCETYPE_SECTOR);
		IStandard->base.pIF->Res()->Lock(pWorld->m_sectors[i], 0);
		if (!pWorld->m_sectors[i].IsPtrValid())
		{
			Abort(TErrorString("Scene file '%s' refers to sector file '%s', which could not be found", pWorld->m_loadedFilename.GetFilePath(KEEP_EXT), *pWorld->m_sectorNames[i]));
		}
	}
}
void TRndWorld::Resource_Unload(void* pData) // FUNCTION: SHH 0x11100510 // FUNCTION: SHH360 0x82924730
{
	TRndWorld* pWorld = static_cast<TRndWorld*>(pData);
	if (pWorld)
		TRndDeviceManager::AddDeadRenderable(pWorld);
	s_world.m_pResBase = 0;
}
void TRndWorld::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x11100540 // FUNCTION: SHH360 0x82928bd0
{
	if (archive.IsFileEIFF())
	{
		archive.BeginEIFFMode();
		if (archive.version >= 0xb0015)
		{
			archive.ChunkBegin("MYSC", 0, 0xff, false);
			archive.ChunkEnd("MYSC");
			archive.ChunkBegin("DPND", 0xffffffff, 0xff, false);
			unsigned int numDependencies = 0;
			archive << numDependencies;
			for (unsigned int i = 0; i < numDependencies; ++i)
			{
				unsigned short resourceType = 0xffff;
				archive << resourceType;
				unsigned int nameLength = 0;
				archive << nameLength;
				char nameBuf[1024];
				archive.Serialize(nameBuf, nameLength);
				short streamGroup = -1;
				if (IStandard->base.pIF->Stream() && resourceType == RESOURCETYPE_SECTOR)
				{
					streamGroup = IStandard->base.pIF->Stream()->GetStreamGroupIndexFromSectorName(nameBuf);
				}
				TFileDependency& dependency = fileDependencies.AddAndGet(TFileDependency());
				dependency.m_iStreamGroup = streamGroup;
				dependency.m_iFileType = resourceType;
				dependency.m_strFileName = TIDString(nameBuf);
			}
			archive.ChunkEnd("DPND");
		}
		archive.EndEIFFMode();
	}
}








TResource<TRndSector> TRndWorld::GetSector(unsigned int nIndex, bool bIncludeUnloaded) // FUNCTION: SHH 0x111007b0 // FUNCTION: SHH360 0x82924768
{
	ASSERT(nIndex < m_nSectors);
	if (bIncludeUnloaded || m_pSectorIsValid[nIndex])
		return m_sectors[nIndex];
	return TResource<TRndSector>::Null;
}




const TString& TRndWorld::GetSectorFileName(unsigned int nIndex) // FUNCTION: SHH 0x11100840 // FUNCTION: SHH360 0x829255d8
{
	ASSERT(nIndex < m_nSectors);
	return m_sectorNames.At(nIndex);

}


const TIDString& TRndWorld::GetSectorName(unsigned int nIndex) // FUNCTION: SHH 0x111008a0 // The return-through-sector lookup emits an extra frame slot in retail. // FUNCTION: SHH360 0x82924888
{
	return GetSector(nIndex, false)->m_name;
}


TResource<TRndSector> TRndWorld::GetSectorByName(const TIDString& name) // FUNCTION: SHH 0x111008d0 // FUNCTION: SHH360 0x82925640
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector && m_pSectorIsValid[i] && pSector->m_name == name)
			return m_sectors[i];
	}
	return TResource<TRndSector>::Null;
}






TResource<TRndSector> TRndWorld::GetSectorByFileName(const TIDString& name) // FUNCTION: SHH 0x111009c0 // FUNCTION: SHH360 0x82925718
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector && m_pSectorIsValid[i])
		{
			if (TIDString(pSector->GetFileName()) == name)
				return m_sectors[i];
		}
	}
	return TResource<TRndSector>::Null;
}



void TRndWorld::SynchronizeForMultiThreading() // FUNCTION: SHH 0x11100b40 // FUNCTION: SHH360 0x82925828
{
#ifdef _XBOX
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();

		if (pSector && m_pSectorIsValid[i])
		{
			ASSERTMSG(( pSector->m_numModels > 0 ), TString("Sector %s has no meshes in it. This sector should be removed or have meshes added to it.", pSector->GetName().ToCharPtr()));
			pSector->SynchronizeForMultiThreading();
		}
	}

	m_synchronizeListState = 0;
#endif
}






void TRndWorld::SectorIsInvalid(TRndSector* pInvalidSector) // FUNCTION: SHH 0x11100b50 // FUNCTION: SHH360 0x82925958
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pInvalidSector == pSector)
		{
			m_pSectorIsValid[i] = false;
			break;
		}
	}
	SectorValidityHasChanged();
}





void TRndWorld::SectorIsValid(TRndSector* pValidSector) // FUNCTION: SHH 0x11100c00 // FUNCTION: SHH360 0x829259f0
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pValidSector == pSector)
		{
			m_pSectorIsValid[i] = true;
			break;
		}
	}
	SectorValidityHasChanged();
}





void TRndWorld::PrepareForRendering() // FUNCTION: SHH 0x11100cb0 // FUNCTION: SHH360 0x82928008
{
	if (this && m_bWorldIsDirty)
	{
		for (unsigned int i = 0; i < m_nSectors; ++i)
		{
			TRndSector* pSector = m_sectors[i].GetPtr();
			if (pSector && m_pSectorIsValid[i] && pSector->m_type != RND_SECTOR_SKYBOX)
			{
				TRndSectorType sectorType = pSector->m_type;
				if (sectorType == RND_SECTOR_INDOORIMPOSTOR || sectorType == RND_SECTOR_OUTDOORIMPOSTOR)
				{
					for (unsigned int j = 0; j < pSector->m_numSectorsToImpostor; ++j)
					{
						const char* pName = pSector->m_pSectorsToImpostor[j];
						TResource<TRndSector>& pImpostored = pSector->m_pImpostoredSectors[j];
						// Original bug (R36): checks pName[j] instead of pName[0].
						if (!pImpostored.IsPtrValid() && pName && pName[j] != '\0')
						{
							pSector->m_pImpostoredSectors[j] = GetSectorByFileName(TIDString(pName));
						}
						if (pImpostored.IsPtrValid())
						{
							pImpostored->m_smFlags |= 0x10;
						}
					}
				}
				unsigned int numPortals = pSector->m_numPortals;
				TRndPortal* pPortal = pSector->m_pPortals;
				while (numPortals--)
				{
					if (!pPortal->m_pAdjacentSector.IsPtrValid())
					{
						pPortal->m_pAdjacentSector = GetSectorByFileName(TIDString(pPortal->m_pAdjacentSectorName));
					}
					pPortal++;
				}
			}
		}
		ConstructOcclusionGeometry();
		TRndPortalAgent::InvalidateSectorCache();
		m_bWorldIsDirty = false;
	}
}


#ifdef _XBOX
#include "../Geometry/RndIMM.h"
#include "../Geometry/RndModel.hpp"
#include "../Helpers/Rnd2DPrim.h"
#include "../system/RndMemory.h"
#endif











void TRndWorld::ConstructOcclusionGeometry() // FUNCTION: SHH 0x11100fb0 // FUNCTION: SHH360 0x82925a80
{
#ifdef _XBOX
	enum { MAX_PORTAL_VERTICES = 256, BOX_VERTICES = 18 };
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pReferencedSector = m_sectors[i].GetPtr();

		if (pReferencedSector && pReferencedSector->m_type != RND_SECTOR_SKYBOX)
		{
			TVector* pVertices = static_cast<TVector*>(TRndStackPool::Push(MAX_PORTAL_VERTICES * sizeof(TVector), RND_MEM_ALIGN_16));
			unsigned int numVertices = 0;

			if (pVertices)
			{
				for (unsigned int j = 0; j < m_nSectors; ++j)
				{
					if (i == j)
						continue;

					TRndSector* pSector = m_sectors[j].GetPtr();

					if (pSector)
					{
						unsigned int numPortals = pSector->m_numPortals;
						TRndPortal* pPortal = pSector->m_pPortals;

						while (numPortals--)
						{
							if (!StrICmp(pPortal->m_pAdjacentSectorName, *pReferencedSector->m_fileName))
							{
								// Original code assumes the portal fans fit in the fixed vertex buffer.
								for (unsigned int k = 1; k < pPortal->m_numVertices - 1; ++k)
								{
									pVertices[numVertices++] = pPortal->m_pVertices[0];
									pVertices[numVertices++] = pPortal->m_pVertices[k];
									pVertices[numVertices++] = pPortal->m_pVertices[k + 1];
								}
							}

							++pPortal;
						}
					}
				}



				if (pReferencedSector->m_pPortalGeometry)
				{
					pReferencedSector->m_pPortalGeometry->MarkForDeletion();
					pReferencedSector->m_pPortalGeometry = NULL;
				}


				if (numVertices)
				{
					TRndImmGeometry* pGeometry = TRndImmGeometry::Create(0, numVertices * 2, 0, 1, RND3DCOORD);

					if (pGeometry)
					{

						pGeometry->SetMaterial(NULL, 2, RND_FINALBLEND_REPLACE, RND_ALPHATEST_NONE, 2.0f);

						TRndImmStream& vtxStream = pGeometry->GetStream(IMMSTREAM_VERTEX);

						if (vtxStream.Lock(0, -1))
						{
							for (int j = 0; j < numVertices; ++j)
							{
								vtxStream.SetPosition(pVertices[j]);
								vtxStream.SetColor(255, 255, 255, 255);
								vtxStream.Next();
							}
							// Reverse the winding so the portal occludes from either side.
							for (int j = numVertices - 1; j >= 0; --j)
							{
								vtxStream.SetPosition(pVertices[j]);
								vtxStream.SetColor(255, 255, 255, 255);
								vtxStream.Next();
							}

							vtxStream.Unlock();
						}

						pReferencedSector->m_pPortalGeometry = pGeometry;
					}
				}

				TRndStackPool::Pop();
			}


			if (pReferencedSector->m_type == RND_SECTOR_OUTDOOR)
			{
				unsigned int numVertices = 0;
				unsigned int numModels = pReferencedSector->m_numModels;
				TResource<TRndModel>* ppModel = pReferencedSector->m_pModels;

				while (numModels--)
				{

					TResource<TRndModel> pModel = *ppModel;


					unsigned int numMeshes = pModel->m_numMeshes;
					TRndMeshStatic* pMesh = pModel->m_pMeshes;

					while (numMeshes--)
					{
						numVertices += BOX_VERTICES;
						++pMesh;
					}
					++ppModel;
				}
				if (numVertices && !pReferencedSector->m_pHullGeometry)
				{


					TRndImmGeometry* pGeometry = TRndImmGeometry::Create(0x41, numVertices, 0, 1, RND3DCOORD);

					if (pGeometry)
					{
						pGeometry->SetMaterial(NULL, 2, RND_FINALBLEND_REPLACE, RND_ALPHATEST_NONE, 2.0f);

						TRndImmStream& vtxStream = pGeometry->GetStream(IMMSTREAM_VERTEX);

						if (vtxStream.Lock(0, -1))
						{

							unsigned int numModels = pReferencedSector->m_numModels;
							TResource<TRndModel>* ppModel = pReferencedSector->m_pModels;

							while (numModels--)
							{

								TResource<TRndModel> pModel = *ppModel;
								unsigned int numMeshes = pModel->m_numMeshes;
								TRndMeshStatic* pMesh = pModel->m_pMeshes;


								while (numMeshes--)
								{
									TBoundBox bound;

									pMesh->GetBoundBox(bound);
									TVector minBox = bound.m_vMin;
									TVector maxBox = bound.m_vMax;



									vtxStream.SetPosition(minBox.x, minBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, maxBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, minBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, maxBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();


									vtxStream.SetPosition(maxBox.x, minBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(maxBox.x, maxBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();


									vtxStream.SetPosition(maxBox.x, minBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(maxBox.x, maxBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();


									vtxStream.SetPosition(minBox.x, minBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, maxBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.NextAndBreakStrip();


									vtxStream.SetPosition(maxBox.x, maxBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(maxBox.x, maxBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, maxBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, maxBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.NextAndBreakStrip();


									vtxStream.SetPosition(maxBox.x, minBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(maxBox.x, minBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, minBox.y, maxBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.Next();

									vtxStream.SetPosition(minBox.x, minBox.y, minBox.z);
									vtxStream.SetColor(255, 255, 255, 255);
									vtxStream.NextAndBreakStrip();

									++pMesh;
								}

								++ppModel;
							}

							vtxStream.Unlock();
						}

						pReferencedSector->m_pHullGeometry = pGeometry;
					}
				}
			}
		}
	}
#endif
}















































void TRndWorld::CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale) // FUNCTION: SHH 0x11100fc0 // FUNCTION: SHH360 0x82927c58
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector)
			pSector->CalculateLODAndBlendScale(camMtx, verticalScale);
	}
}






TRndWorld* TRndWorld::LoadFromFileForTool(const char* fileName, bool setGlobal) // FUNCTION: SHH 0x11101070 // STUB: SHH360 0x82928890
{
	if (setGlobal && s_world.IsPtrValid())
	{
		Resource_Unload(s_world.GetPtr());
		s_world.Free(false);
		s_world = TResource<TRndWorld>::Null;
	}
	TRndWorld* pRndWorld = 0;
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fileName, false);
	if (StdFile::GetError(fileHandle) == 0)
	{
		TArchiveReadFile tArchive(fileHandle, false);
		pRndWorld = static_cast<TRndWorld*>(Resource_Load(tArchive, tArchive.Length(), fileName, 0));
		if (pRndWorld)
		{
			pRndWorld->m_nSectors = pRndWorld->m_sectorNames.Length();
			pRndWorld->m_sectors = new TResource<TRndSector>[pRndWorld->m_nSectors];
			pRndWorld->m_pSectorIsValid = new bool[pRndWorld->m_nSectors];
			for (unsigned int i = 0; i < pRndWorld->m_nSectors; ++i)
			{
				pRndWorld->m_pSectorIsValid[i] = false;
				TRndSector* sector = new TRndSector;
				TString sectorFilename(pRndWorld->m_sectorNames[i]);
				sectorFilename.Append(".sct");
				TString fullSectorFileName;
				bool bFound = TRndDirectory::GetPathOfFilename(fullSectorFileName, sectorFilename);
				fullSectorFileName.Append(sectorFilename);
				if (bFound)
				{
					bool bLoadOk = sector->LoadFromFile(*fullSectorFileName, 0);
					if (bLoadOk)
					{
						pRndWorld->m_sectors[i].Allocate(sector, RESOURCETYPE_SECTOR);
						pRndWorld->m_pSectorIsValid[i] = true;
					}
					else
					{
						delete sector;
					}
				}
				else
				{
					pRndWorld->m_pSectorIsValid[i] = false;
				}
			}
			pRndWorld->m_bWorldIsDirty = true;
		}
		StdFile::Close(fileHandle);
	}
	if (setGlobal)
	{
		s_world.Allocate(pRndWorld, RESOURCETYPE_RENDERSCENE);
	}
	return pRndWorld;
}

























































TRndReflectionPlane* TRndWorld::GetReflectionPlane(const TIDString& name) // FUNCTION: SHH 0x11101590 // The resource and validity predicates leave a different stack frame. // FUNCTION: SHH360 0x829248c0
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				return pPlane;
		}
	}
	return 0;
}
void TRndWorld::SetReflectionPlaneMatrix(const TIDString& name, const TMatrix4& orientation) // FUNCTION: SHH 0x11101630 // FUNCTION: SHH360 0x82927d00
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				pPlane->Setup(orientation, pPlane->m_width, pPlane->m_height);
		}
	}
}













TMatrix4 TRndWorld::GetReflectionPlaneMatrix(const TIDString& name) // FUNCTION: SHH 0x11101700 // FUNCTION: SHH360 0x82924998
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				return pPlane->m_matrix;
		}
	}
	return TMatrix4::IDENTITY;
}














void TRndWorld::ClearTemporaryFlags() // FUNCTION: SHH 0x111017c0 // FUNCTION: SHH360 0x82927de8
{
	unsigned int nSectors = m_nSectors;
	for (unsigned int i = 0; i < nSectors; ++i)
	{
		TRndSector* pSector = GetSector(i, false).GetPtr();
		if (pSector)
			pSector->ClearTemporaryFlags();
	}
}




// FUNCTION: SHH 0x111020b0 // FUNCTION: SHH360 0x829283f8
// FUNCTION: SHH 0x11102600 // STUB: SHH360 0x82924ae8
// FUNCTION: SHH 0x11102740 // STUB: SHH360 0x82927eb8
template bool TResource<TRndWorld>::Free(bool);

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82924700 ??_5TRndSMData@@QAAAAU0@I@Z
// FUNCTION: SHH360 0x82924808 ??$Lock@UTRndSector@@@TResourceManager@@QAA_NAAU?$TResource@UTRndSector@@@@PAUTTextReaderParams@@@Z
// FUNCTION: SHH360 0x82924810 ??$GetResource@UTRndSector@@@TResourceManager@@QAAXAAU?$TResource@UTRndSector@@@@ABUTIDString@@I@Z
// FUNCTION: SHH360 0x82924848 ??$PreCache@UTRndSector@@@TResourceManager@@QAAXAAU?$TResource@UTRndSector@@@@ABUTIDString@@II@Z
// FUNCTION: SHH360 0x82924ba0 ??$GetResource@UTRndSector@@@TResourceManager@@QAAXAAU?$TResource@UTRndSector@@@@ABUTFileName@@I@Z
// FUNCTION: SHH360 0x82924bf8 ??$PreCache@UTRndSector@@@TResourceManager@@QAAXAAU?$TResource@UTRndSector@@@@ABUTFileName@@II@Z
