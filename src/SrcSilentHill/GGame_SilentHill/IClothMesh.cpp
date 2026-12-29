#include "StdDynArray.hpp"
#include "IClothMesh.h"
#include "InstanceManager.h"
#include "GO.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndClothMeshInterface.h"
#include "StdAssert.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
INSTANCE_IMPLEMENT(IClothMesh, IMesh) // FUNCTION: SHH 0x10ed9b50 // FUNCTION: SHH 0x10ed9b60 // FUNCTION: SHH 0x10ed9b70 // FUNCTION: SHH 0x10ed9b80 // FUNCTION: SHH 0x10ed9b90 // FUNCTION: SHH360 0x82b9e0a0 // FUNCTION: SHH360 0x82b9e0b0 // FUNCTION: SHH360 0x82b9e0c0 // FUNCTION: SHH360 0x82b9e0c8 // FUNCTION: SHH360 0x82b9e0d8




IClothMesh::IClothMesh() // FUNCTION: SHH 0x10ed9bd0 // FUNCTION: SHH360 0x82b9fc48
	: m_bReleaseVertsRandomly(false), m_bAttachVertsRamdomly(false),
	  m_releaseTime(0.00001f), m_attachTime(0.0f), m_bTriggered(false), m_pLinkedObject(0),
	  m_bEnableAtStartup(true), m_bEnableWhenTriggered(false), m_bDisableWhenUntriggered(false), m_bAttachVertsOnUntrigger(true), m_bReleaseVertsOnTrigger(true)
{
	m_dClothMeshes.Reset();
	m_dSubMeshNames.Reset();
	m_timerGroup = 7;
#ifndef _XBOX
	unk40C.Reset();
	if (TGO::RunningEditor())
	{
		TString none("None");
		unk40C.Add(none);
	}
#endif
}

void IClothMesh::Trigger() // FUNCTION: SHH 0x10ed9d70 // FUNCTION: SHH360 0x82b9ee80
{
	Parent::Trigger();
	m_bTriggered = true;
	for (int i = 0, clothMeshCount = m_dClothMeshes.Length(); i < clothMeshCount; ++i)
	{
		m_dClothMeshes[i].Trigger(m_bEnableWhenTriggered);

	}
}

void IClothMesh::UnTrigger() // FUNCTION: SHH 0x10ed9de0 // FUNCTION: SHH360 0x82b9f1d8
{
	Parent::UnTrigger();
	m_bTriggered = false;
	for (int i = 0, clothMeshCount = m_dClothMeshes.Length(); i < clothMeshCount; ++i)
	{
		m_dClothMeshes[i].Untrigger(m_bDisableWhenUntriggered);

	}
}

void IClothMesh::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ed9e50 // FUNCTION: SHH360 0x82b9ef40
{
	Parent::Tick(params);
	for (int i = 0, clothMeshCount = m_dClothMeshes.Length(); i < clothMeshCount; ++i)
	{
		m_dClothMeshes[i].Tick(params.elapsed);
	}
}
void IClothMesh::Prop_Serialize() // FUNCTION: SHH 0x10ed9ec0 // FUNCTION: SHH360 0x82b9f690
{
	GetClassScriptDef()->Prop_AddBool("Release Random Vertices", m_bReleaseVertsRandomly, 0);
	GetClassScriptDef()->Prop_AddBool("Attach Random Vertices", m_bAttachVertsRamdomly, 0);
	GetClassScriptDef()->Prop_AddFlt("Release Time", m_releaseTime, 0, 0.00001f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Attach Time", m_attachTime, 0, 0.00001f, 1.0e38f);
	GetClassScriptDef()->Prop_AddInstPtr("Linked Object", m_pLinkedObject, 0);
	GetClassScriptDef()->Prop_AddBool("Enable when triggered", m_bEnableWhenTriggered, 0);
	GetClassScriptDef()->Prop_AddBool("Release vertices when triggered", m_bReleaseVertsOnTrigger, 0);
	GetClassScriptDef()->Prop_AddBool("Disable when untriggered", m_bDisableWhenUntriggered, 0);
	GetClassScriptDef()->Prop_AddBool("Attach vertices when untriggered", m_bAttachVertsOnUntrigger, 0);
	GetClassScriptDef()->Prop_AddBool("Enable at startup", m_bEnableAtStartup, 0);






#ifndef _XBOX
	if (TGO::RunningEditor())
	{
		GetClassScriptDef()->Prop_AddDataDrpStrList("Sub Mesh Names", m_dSubMeshNames, 256, 0, unk40C);
	}

	else
#endif
		GetClassScriptDef()->Prop_AddStrList("Sub Mesh Names", m_dSubMeshNames, 256, 0);
	Parent::Prop_Serialize();
}
bool IClothMesh::Init() // FUNCTION: SHH 0x10eda0e0 // FUNCTION: SHH360 0x82b9e898
{
	if (m_pLinkedObject.GetPtr())
	{
		if (!IObject::Init())
			return false;
	}
	else if (!Parent::Init())
		return false;
	SetManagerFlags(MANAGERFLAG_UNK8);
	return true;
}
#include "../../Slayer/StdGlobal/EGInterface.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#ifndef _XBOX
void IClothMesh::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10eda160
{
	Parent::SlayEd_QueryDrawInfo(dList);
	TRndModel* pModel = (TRndModel*)IEngine()->Res()->Lock(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
	if (pModel)
	{
		unk40C.Clear();
		bool bFound = false;
		for (int i = pModel->GetNumMeshes() - 1; i >= 0; --i)
		{
			TRndMeshStatic* pRndMesh = pModel->GetMesh(i);
			if (IsClothMesh(pRndMesh))
			{
				bFound = true;
				unk40C.Add(pRndMesh->GetName());
			}
		}
		if (!bFound)
		{
			unk40C.Add(TString("None"));
		}
	}
}
#endif





































bool IClothMesh::IsClothMesh(TRndMeshStatic* pRndMesh) // FUNCTION: SHH 0x10eda140 // FUNCTION: SHH360 0x82b9e108
{
	return pRndMesh->GetClothMeshInterface() != 0;
}































TRndMeshStatic* IClothMesh::FindRndClothMeshByName(const TRndModel* pRndModel, const TString& meshName) // FUNCTION: SHH 0x10eda300 // FUNCTION: SHH360 0x82b9e680
{
	for (int i = 0, count = pRndModel->GetNumMeshes(); i < count; ++i)
	{
		TRndMeshStatic* pMesh = pRndModel->GetMesh(i);
		if (TString(pMesh->GetName()) == meshName && IsClothMesh(pMesh))
			return pMesh;
	}
	return 0;
}



IClothMesh::~IClothMesh() // FUNCTION: SHH 0x10eda440 // FUNCTION: SHH360 0x82b9fe78
{
	delete m_pMesh;
	m_pMesh = 0;
}

void IClothMesh::SetupMeshes() // FUNCTION: SHH 0x10eda520 // FUNCTION: SHH360 0x82ba0438
{
	Parent::SetupMeshes();

	if (m_pLinkedObject.GetPtr())
	{

		ASSERTMSG(m_pLinkedObject->Mesh(), TString("IClothMesh cannot link to object %s that object has no mesh", m_pLinkedObject->m_instanceName.ToCharPtr()));



		m_pMesh = m_pLinkedObject->Mesh();
	}

	if (m_dSubMeshNames.Length())
	{


		for (int i = 0, subMeshCount = m_dSubMeshNames.Length(); i < subMeshCount; ++i)
		{
			TRndMeshStatic* pRndMesh = FindRndClothMeshByName(m_pMesh->m_pModel.GetPtr(), m_dSubMeshNames[i]);
			if (pRndMesh)
			{
				TClothMesh& newClothMesh = m_dClothMeshes.AddAndGet(TClothMesh());
				TClothMeshInitInfo initInfo;
				initInfo.m_pParent = this;
				initInfo.m_pRndMesh = pRndMesh;
				initInfo.m_bEnable = m_bEnableAtStartup;
				newClothMesh.Init(initInfo);
			}
		}
	}
	else
	{


		for (int i = 0, subMeshCount = m_pMesh->m_pModel->GetNumMeshes(); i < subMeshCount; ++i)
		{
			TRndMeshStatic* pRndMesh = m_pMesh->m_pModel->GetMesh(i);
			if (IsClothMesh(pRndMesh))
			{
				TClothMesh& newClothMesh = m_dClothMeshes.AddAndGet(TClothMesh());
				TClothMeshInitInfo initInfo;
				initInfo.m_pParent = this;
				initInfo.m_pRndMesh = pRndMesh;
				initInfo.m_bEnable = m_bEnableAtStartup;
				newClothMesh.Init(initInfo);
			}
		}
	}


	if (!m_dClothMeshes.Length())
	{
		Warning(WARNING_LevelDesign, TString("Trying To Create an IClothMesh with a model that has no cloth meshes"));
	}
}
void IClothMesh::DeleteMeshes() // FUNCTION: SHH 0x10edaa80 // FUNCTION: SHH360 0x82b9fef8
{
	m_dClothMeshes.Clear();
}



TClothMesh::TClothMesh() // FUNCTION: SHH 0x10edaaa0 // FUNCTION: SHH360 0x82b9f000
	: m_pParent(0), m_pRndMesh(0), m_numberOfVerticesReleased(0), m_numberOfVerticesToAlterPerSecond(0.0f)
{}


TClothMesh::TClothMesh(const TClothMesh& other) // FUNCTION: SHH 0x10edaaf0 // FUNCTION: SHH360 0x82b9f068
{
	m_pParent = other.m_pParent;
	m_pRndMesh = other.m_pRndMesh;
	m_numberOfVerticesReleased = other.m_numberOfVerticesReleased;
	m_numberOfVerticesToAlterPerSecond = other.m_numberOfVerticesToAlterPerSecond;
}

bool TClothMesh::Init(const TClothMeshInitInfo& initInfo) // FUNCTION: SHH 0x10edab40 // FUNCTION: SHH360 0x82b9f500
{
	m_pRndMesh = initInfo.m_pRndMesh;

	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pParent = initInfo.m_pParent;
	m_numberOfVerticesReleased = 0;
	m_dbReleasedVertexList.SetLength(GetNumberOfVertices(), false);
	m_numberOfVerticesToAlterPerSecond =
		static_cast<float>(m_dbReleasedVertexList.Length()) / m_pParent->GetReleaseTime();
	Enable(initInfo.m_bEnable);
	return true;
}



void TClothMesh::Tick(float elapsed) // FUNCTION: SHH 0x10edac20 // FUNCTION: SHH360 0x82b9e938
{
	if ((!m_pParent->Triggered() && m_numberOfVerticesReleased == 0) ||
		(m_pParent->Triggered() && m_numberOfVerticesReleased >= m_dbReleasedVertexList.Length()))
		return;

	if (m_pParent->Triggered() && m_pParent->ReleaseVerts())
	{
		int numberOfVerticesToAlter = MMin(Ceil(elapsed * m_numberOfVerticesToAlterPerSecond), m_dbReleasedVertexList.Length() - m_numberOfVerticesReleased);
		while (numberOfVerticesToAlter > 0)
		{
			int vertex = TGO::RandInt(m_dbReleasedVertexList.Length());
			if (m_dbReleasedVertexList[vertex])
			{
				bool bLookForward = TGO::RandInt(2) == 1;
				int startVertex = vertex;
				while (m_dbReleasedVertexList[vertex])
				{
					if (bLookForward)
					{
						++vertex;
						if (vertex >= m_dbReleasedVertexList.Length())
						{
							bLookForward = false;
							vertex = startVertex;
						}
					}
					else
					{
						--vertex;
						if (vertex < 0)
						{
							bLookForward = true;
							vertex = startVertex;
						}
					}
				}
			}

			m_dbReleasedVertexList.At(vertex) = true;
			++m_numberOfVerticesReleased;
			ReleaseVertex(vertex);
			--numberOfVerticesToAlter;
		}
	}


	else if (!m_pParent->Triggered() && m_pParent->AttachVerts())
	{
		int numberOfVerticesToAlter = MMin(Ceil(elapsed * m_numberOfVerticesToAlterPerSecond), m_numberOfVerticesReleased);
		while (numberOfVerticesToAlter > 0)
		{
			int vertex = TGO::RandInt(m_dbReleasedVertexList.Length());
			if (!m_dbReleasedVertexList[vertex])
			{
				bool bLookForward = TGO::RandInt(2) == 1;
				int startVertex = vertex;
				while (!m_dbReleasedVertexList[vertex])
				{
					if (bLookForward)
					{
						++vertex;
						if (vertex >= m_dbReleasedVertexList.Length())
						{
							bLookForward = false;
							vertex = startVertex;
						}
					}
					else
					{
						--vertex;
						if (vertex < 0)
						{
							bLookForward = true;
							vertex = startVertex;
						}
					}
				}
			}

			m_dbReleasedVertexList.At(vertex) = false;
			--m_numberOfVerticesReleased;
			BindVertex(vertex);
			--numberOfVerticesToAlter;
		}
	}
}



void TClothMesh::Trigger(bool bEnable) // FUNCTION: SHH 0x10edb020 // FUNCTION: SHH360 0x82b9ecc8
{
	if (bEnable)
	{
		Enable(true);
	}

	if (!m_pParent->GetReleaseVertsRandomly() &&
		m_numberOfVerticesReleased != m_dbReleasedVertexList.Length() && m_pParent->ReleaseVerts())
	{
		for (int i = 0, nVertices = m_dbReleasedVertexList.Length(); i < nVertices; ++i)
		{
			if (!m_dbReleasedVertexList[i])
			{
				ReleaseVertex(i);
				m_dbReleasedVertexList.At(i) = true;
				++m_numberOfVerticesReleased;
			}
		}
	}
}
void TClothMesh::Untrigger(bool bDisable) // FUNCTION: SHH 0x10edb100 // FUNCTION: SHH360 0x82b9f0e0
{
	if (!m_pParent->GetAttachVertsRandomly() && m_numberOfVerticesReleased && m_pParent->AttachVerts())
	{
		Reset();
	}
	if (bDisable)
	{
		Enable(false);
	}
}


void TClothMesh::Reset() // FUNCTION: SHH 0x10edb160 // FUNCTION: SHH360 0x82b9ed98
{
	m_numberOfVerticesReleased = 0;

	for (int i = 0, count = m_dbReleasedVertexList.Length(); i < count; ++i)
	{
		m_dbReleasedVertexList.At(i) = false;
	}
	ResetVertices();
}


unsigned int TClothMesh::GetNumberOfVertices() // FUNCTION: SHH 0x10edb1c0 // FUNCTION: SHH360 0x82b9e138
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	return m_pRndMesh->GetClothMeshInterface()->GetNumberOfAttachmentBindings();

}
void TClothMesh::ReleaseVertex(unsigned int vertex) // FUNCTION: SHH 0x10edb230 // FUNCTION: SHH360 0x82b9e1a0
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pRndMesh->GetClothMeshInterface()->SetEnableAttachmentBinding(vertex, false);

}
void TClothMesh::BindVertex(unsigned int vertex) // FUNCTION: SHH 0x10edb2a0 // FUNCTION: SHH360 0x82b9e220
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pRndMesh->GetClothMeshInterface()->SetEnableAttachmentBinding(vertex, true);

}
void TClothMesh::ResetVertices() // FUNCTION: SHH 0x10edb310 // FUNCTION: SHH360 0x82b9e2a0
{
	ASSERT(IClothMesh::IsClothMesh(m_pRndMesh));
	m_pRndMesh->GetClothMeshInterface()->Reset();

}
void TClothMesh::Enable(bool bEnable) // FUNCTION: SHH 0x10edb380 // FUNCTION: SHH360 0x82b9e308
{
	m_pRndMesh->GetClothMeshInterface()->SetEnabled(bEnable);

}



// Compiler-generated in this object:
// FUNCTION: SHH 0x10edbb00 ??_EIClothMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x82ba0100
// FUNCTION: SHH 0x10edbb40 ??1TClothMesh@@QAE@XZ // FUNCTION: SHH360 0x82b9eff8

// FUNCTION: SHH 0x10edc730 ??4TClothMesh@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82b9fbe0
// FUNCTION: SHH 0x10edce10 ??_G?$TScriptDefTemplate@UIClothMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b9e480

struct TClothMesh;

// FUNCTION: SHH 0x10edc940 ?Reset@?$TArray@_N@@QAEXXZ
// FUNCTION: SHH 0x10edca80 ??$Add@PB_N@?$TArray@_N@@QAEXPB_N0@Z

template void TArray<bool>::Reset();
template void TArray<bool>::Add<bool const*>(bool const*, bool const*);
// FUNCTION: SHH 0x10edbb60 ??0?$TArray@UTClothMesh@@@@QAE@XZ // FUNCTION: SHH360 0x82b9e4d0
template TArray<TClothMesh>::TArray();
// FUNCTION: SHH 0x10edbbe0 ??1?$TArray@UTClothMesh@@@@UAE@XZ // FUNCTION: SHH360 0x82b9f888
template TArray<TClothMesh>::~TArray();
// FUNCTION: SHH 0x10edbce0 ?Clear@?$TArray@UTClothMesh@@@@QAEXXZ // FUNCTION: SHH360 0x82b9f930
template void TArray<TClothMesh>::Clear();
// FUNCTION: SHH 0x10edbd70 ?Reset@?$TArray@UTClothMesh@@@@QAEXXZ // FUNCTION: SHH360 0x82b9f9c0
template void TArray<TClothMesh>::Reset();
// FUNCTION: SHH 0x10edbe30 ?OnHeapSwitch@?$TArray@UTClothMesh@@@@UAEXXZ // FUNCTION: SHH360 0x82b9e528
template void TArray<TClothMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10edbe70 ?OnHeapReset@?$TArray@UTClothMesh@@@@UAEXXZ // FUNCTION: SHH360 0x82b9fa58
template void TArray<TClothMesh>::OnHeapReset();
// FUNCTION: SHH 0x10edbf80 ?At@?$TArray@UTClothMesh@@@@QAEAAUTClothMesh@@H@Z // FUNCTION: SHH360 0x82b9e578
template TClothMesh& TArray<TClothMesh>::At(int);
// FUNCTION: SHH 0x10edc070 ?Add@?$TArray@UTClothMesh@@@@QAEHABUTClothMesh@@@Z // FUNCTION: SHH360 0x82ba0318
template int TArray<TClothMesh>::Add(TClothMesh const&);
// FUNCTION: SHH 0x10edc230 ??$Destroy@PAUTClothMesh@@@opt@@YAXPAUTClothMesh@@0@Z // FUNCTION: SHH360 0x82b9f600
template void opt::Destroy<TClothMesh*>(TClothMesh*, TClothMesh*);
// FUNCTION: SHH 0x10edc2a0 ?Expand@?$TArray@UTClothMesh@@@@AAEXH@Z // FUNCTION: SHH360 0x82ba0270
template void TArray<TClothMesh>::Expand(int);
// FUNCTION: SHH 0x10edc340 ?MoveToNewBuffer@?$TArray@UTClothMesh@@@@AAEXXZ // FUNCTION: SHH360 0x82b9fb40
template void TArray<TClothMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x10edc3c0 ?SetAllocLength@?$TArray@UTClothMesh@@@@QAEXH@Z // FUNCTION: SHH360 0x82ba0150
template void TArray<TClothMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x10edc530 ?Allocate@?$TArray@UTClothMesh@@@@CAPAUTClothMesh@@H@Z // FUNCTION: SHH360 0x82b9e618
template TClothMesh* TArray<TClothMesh>::Allocate(int);
// FUNCTION: SHH 0x10edc640 ?Erase@?$TArray@UTClothMesh@@@@QAEXPAUTClothMesh@@0@Z // FUNCTION: SHH360 0x82b9fff8
template void TArray<TClothMesh>::Erase(TClothMesh*, TClothMesh*);
// FUNCTION: SHH 0x10edbf40 ??_E?$TArray@UTClothMesh@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82b9faf0
// FUNCTION: SHH 0x10edc9f0 ?Add@?$TArray@_N@@QAEXABU1@@Z
template void TArray<bool>::Add(TArray<bool> const&);
// FUNCTION: SHH 0x10edc870 ??4?$TArray@_N@@QAEAAU0@ABU0@@Z
template TArray<bool>& TArray<bool>::operator=(TArray<bool> const&);
// FUNCTION: SHH 0x10edb9d0 ?GetTypeInfo@IClothMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b9fd78
// FUNCTION: SHH 0x10edba00 ?IsTypeOf@IClothMesh@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82b9fdb0
// FUNCTION: SHH 0x10edbaa0 ?GetParentTypeInfo@IClothMesh@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b9fe40
// FUNCTION: SHH 0x10edbad0 ?GetTypeName@IClothMesh@@UAEPBDXZ // FUNCTION: SHH360 0x82b9fd60
// FUNCTION: SHH 0x10edbaf0 ?IsEditorType@IClothMesh@@UBE_NXZ // FUNCTION: SHH360 0x82b9fd70
// FUNCTION: SHH 0x10edcac0 ?CreateInstance@?$TScriptDefTemplate@UIClothMesh@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b9e3a8
// FUNCTION: SHH 0x10edcc40 ?GetTypeInfo@?$TScriptDefTemplate@UIClothMesh@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82b9e848
// FUNCTION: SHH 0x10edcc70 ?CreateDefaultInstance@?$TScriptDefTemplate@UIClothMesh@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82b9ff00

// FUNCTION: SHH 0x10edc580 ??$UninitializedCopy@PAUTClothMesh@@PAU1@@opt@@YAXPAUTClothMesh@@00@Z // FUNCTION: SHH360 0x82b9f630
template void opt::UninitializedCopy<TClothMesh*, TClothMesh*>(TClothMesh*, TClothMesh*, TClothMesh*);
// FUNCTION: SHH 0x10edc7a0 ??$MoveOpt@PAUTClothMesh@@PAU1@@detail@opt@@YAXPAUTClothMesh@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82b9f410
template void opt::detail::MoveOpt<TClothMesh*, TClothMesh*>(TClothMesh*, TClothMesh*, TClothMesh*, opt::detail::IsPODTag<false>);

// FUNCTION: SHH360 0x82b9e068 ?GetReleaseTime@IClothMesh@@QAAMXZ
// FUNCTION: SHH360 0x82b9e070 ?GetReleaseVertsRandomly@IClothMesh@@QAA_NXZ
// FUNCTION: SHH360 0x82b9e078 ?GetAttachVertsRandomly@IClothMesh@@QAA_NXZ
// FUNCTION: SHH360 0x82b9e080 ?Triggered@IClothMesh@@QAA_NXZ
// FUNCTION: SHH360 0x82b9e088 ?ReleaseVerts@IClothMesh@@QAA_NXZ
// FUNCTION: SHH360 0x82b9e090 ?AttachVerts@IClothMesh@@QAA_NXZ
// FUNCTION: SHH360 0x82b9e098 ??1?$TScriptDefTemplate@UIClothMesh@@@@UAA@XZ
// FUNCTION: SHH360 0x82b9e350 ??0?$TScriptDefTemplate@UIClothMesh@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82b9e398 ?GetRTTIName@IClothMesh@@SAPBDXZ
// FUNCTION: SHH360 0x82b9e548 ?Length@?$TArray@UTClothMesh@@@@QBAHXZ
// FUNCTION: SHH360 0x82b9e550 ?Begin@?$TArray@UTClothMesh@@@@QAAPAUTClothMesh@@XZ
// FUNCTION: SHH360 0x82b9e558 ?End@?$TArray@UTClothMesh@@@@QAAPAUTClothMesh@@XZ
// FUNCTION: SHH360 0x82b9e608 ?IsPtrType@?$type_utils@UTClothMesh@@@@SA_NXZ
// FUNCTION: SHH360 0x82b9e610 ?IsInGlobalHeap@?$type_utils@UTClothMesh@@@@SA_NABUTClothMesh@@@Z
// FUNCTION: SHH360 0x82b9e648 ?GetRTTI@IClothMesh@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82b9e880 ??A?$TArray@UTClothMesh@@@@QAAAAUTClothMesh@@H@Z
// FUNCTION: SHH360 0x82b9e888 ?Back@?$TArray@UTClothMesh@@@@QAAAAUTClothMesh@@XZ
// FUNCTION: SHH360 0x82b9f168 ??_GTClothMesh@@QAAPAXI@Z
// FUNCTION: SHH360 0x82b9f1c0 ??$placement_new@UTClothMesh@@U1@@@YAPAUTClothMesh@@PAXABU0@@Z
// FUNCTION: SHH360 0x82b9f2e8 ??$DestroyOpt@PAUTClothMesh@@@detail@opt@@YAXPAUTClothMesh@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b9f378 ??$UninitializedCopyOpt@PAUTClothMesh@@PAU1@@detail@opt@@YAXPAUTClothMesh@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82b9f660 ??$Move@PAUTClothMesh@@PAU1@@opt@@YAXPAUTClothMesh@@00@Z
// FUNCTION: SHH360 0x82ba03f8 ?AddAndGet@?$TArray@UTClothMesh@@@@QAAAAUTClothMesh@@ABU2@@Z

// FUNCTION: SHH360 0x831986f0 static ??__E__s_IClothMeshScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0ae8 static ??__F__s_IClothMeshScriptDef@@YAXXZ
