#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <SrcCore\GCore\GObjects\InstanceManager.h>
#else
#include <InstanceManager.h>
#endif
#include "SHV_MapSystem.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "StdMathTrig.h"
#include "StdMathTransform.h"
#include "XMLDataLoader.h"
#include "TXMLPropertyFormatter.hpp"
#include "GO.h"
#include "IStreamGroup.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint.h"
#include "TInstRenderData.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../SrcCore/GCore/TFontManager.h"
#undef GetObject
// FUNCTION: SHH 0x10d7a7f0 ??1?$IInstancePtr@UIMapCorner@@@@QAE@XZ // FUNCTION: SHH360 0x82ab42d0
template IInstancePtr<IMapCorner>::~IInstancePtr();
// FUNCTION: SHH 0x10d7a800 ??1?$IInstancePtr@UIMapPositionOffset@@@@QAE@XZ // FUNCTION: SHH360 0x82ab4350
template IInstancePtr<IMapPositionOffset>::~IInstancePtr();
const char* g_MapStates[2] = { "Locked", "Unlocked" }; // GLOBAL: SHH 0x118f8bbc
const char* g_MapNotationTypes[10] = { "MapNotation_OpenDoor", "MapNotation_LockedDoor", "MapNotation_DeadDoor", "MapNotation_Barrier", "MapNotation_Impassible", "MapNotation_ActionRequired", "MapNotation_IncompleteObjective", "MapNotation_CompleteObjective", "MapNotation_SavePoint", "MapNotation_Custom" }; // GLOBAL: SHH 0x118f8b64
const char* g_MapNotationFileNames[10] = // GLOBAL: SHH 0x118f8b90
{
	"map_green_arrow",
	"map_key",
	"map_red_x",
	"map_dash_line",
	"map_red_x",
	"map_red_check",
	"map_red_circle",
	"map_red_circle_complete",
	"map_cult_symbol",
	"invalid"
};
ICurrentMap* ICurrentMap::m_spCurrentMap = 0; // GLOBAL: SHH 0x11dea8e8
TSilentHillMapDatabase* ISilentHillMapManager::m_pDatabase; // GLOBAL: SHH 0x11dea8ec
TMapNotation::TMapNotation() : m_xRotation(90.0f), m_yRotation(0.0f), m_zRotation(0.0f), m_scale(1.0f) // FUNCTION: SHH 0x10d754e0 // FUNCTION: SHH360 0x82ab2498
{
}
void TMapNotation::SetScale(float scale) // FUNCTION: SHH 0x10d75540 // Out-of-line PC setter awaits byte verification. // FUNCTION: SHH360 0x82ab2390
{
	m_scale = scale;
}
TMapNotationText::TMapNotationText(const TIDString& notationTextTag) // FUNCTION: SHH 0x10d75560 // FUNCTION: SHH360 0x82ab24d0
{
	m_notationTextTag = notationTextTag;
}
void TMapNotationText::Render(float alphaValue) // FUNCTION: SHH 0x10d755d0 // FUNCTION: SHH360 0x82ab50b8
{
	_UI::ISilentHillUIManager* pUIManager = (_UI::ISilentHillUIManager*)_UI::ISilentHillUIManager::GetSingleton();
	TVector2 renderPosition;
	if (pUIManager->GetCamera()->ProjectWorldToScreen(renderPosition, m_renderPosition))
	{
		TFontRenderParams renderParams(TVector(renderPosition.x, renderPosition.y, 0.0f));
		renderParams.renderList = TRndScene::GetDefaultUI2DPost3DListID();
		renderParams.pUnicodeString = IStandard->base.pIF->pStringTable->GetLocalText(m_notationTextTag, 0).UnicodeString();
		renderParams.fontName = TIDStringLiteral("shv_fontcento01");
		TGO::GetFontManager()->RenderString(renderParams);
	}
}
TMapNotationMesh::TMapNotationMesh(const TString& meshFileName) : m_pMesh(0) // FUNCTION: SHH 0x10d757c0 // Filename assignment awaits byte verification. // FUNCTION: SHH360 0x82ab2580
{
	m_meshFileName = meshFileName;
}
TMapNotationMesh::~TMapNotationMesh() // FUNCTION: SHH 0x10d75840 // FUNCTION: SHH360 0x82ab51d0
{
	if (m_pMesh)
	{
		m_pMesh->m_pModel->VisualHint_RemoveAll();
		delete m_pMesh;
		m_pMesh = 0;
	}
}

void TMapNotationMesh::PreCache() // FUNCTION: SHH 0x10d75910 // FUNCTION: SHH360 0x82ab25f8
{
	IStandard->base.pIF->pRes->PreCache(m_meshFileName, RESOURCETYPE_MODEL, 0);
	TFileName attachmentXMLFile(m_meshFileName, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML
		&& IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_BINARY_GAT))
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_BINARY_GAT, 0);
	else if (IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_GAT))
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_GAT, 0);
}

void TMapNotationMesh::Init() // FUNCTION: SHH 0x10d75a40 // TGMMesh allocation size and the local bounds calculation await byte verification. // FUNCTION: SHH360 0x82ab5270
{
	TGMMeshSpec meshSpec;
	meshSpec.m_file.Set(m_meshFileName);
	m_pMesh = new TGMMesh;
	if (!m_pMesh->Load(meshSpec))
	{
		delete m_pMesh;
		m_pMesh = 0;
		return;
	}

	if (m_pMesh->m_pModel.IsPtrValid())
	{
		TBoundBox bb;
		if (m_pMesh->m_pModel->GetNumMeshes() > 0)
		{
			m_pMesh->GetLocalBounds(0, bb);
			m_center = bb.GetCenter() * m_scale;
		}
	}
}

void TMapNotationMesh::Tick(float elapsed) // FUNCTION: SHH 0x10d75d70 // FUNCTION: SHH360 0x82ab5470
{
	if (!m_pMesh)
		return;

	TMatrix4 meshWorld;
	meshWorld.Identity();
	meshWorld.rl.Set(m_center);
	ApplyRotationToMatrix(meshWorld, TVector(1.0f, 0.0f, 0.0f), m_xRotation * (3.1415927f / 180.0f));
	ApplyRotationToMatrix(meshWorld, TVector(0.0f, 1.0f, 0.0f), m_yRotation * (3.1415927f / 180.0f));
	ApplyRotationToMatrix(meshWorld, TVector(0.0f, 0.0f, 1.0f), m_zRotation * (3.1415927f / 180.0f));
	meshWorld.rl = m_renderPosition - meshWorld.rl;
	m_pMesh->Update_Base(meshWorld, elapsed, m_scale, TVector::ZERO);
}

void TMapNotationMesh::Render(float alphaValue) // FUNCTION: SHH 0x10d75f80 // The UI render-list accessor and alpha comparison await byte verification. // FUNCTION: SHH360 0x82ab55e0
{
	if (!m_pMesh)
		return;

	if (alphaValue < 0.75f)
		return;

	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultUI3DListID(), 1);
}






INSTANCE_IMPLEMENT(IMapCorner, IEntity) // FUNCTION: SHH 0x10d75fe0 // FUNCTION: SHH 0x10d75ff0 // FUNCTION: SHH 0x10d76000 // FUNCTION: SHH 0x10d76010 // FUNCTION: SHH 0x10d76020 // FUNCTION: SHH360 0x82ab2708 // FUNCTION: SHH360 0x82ab2718 // FUNCTION: SHH360 0x82ab2728 // FUNCTION: SHH360 0x82ab2730 // FUNCTION: SHH360 0x82ab2740

IMapCorner::IMapCorner() // FUNCTION: SHH 0x10d76060 // FUNCTION: SHH360 0x82ab2770
{
}





INSTANCE_IMPLEMENT(IMapPositionOffset, IEntity) // FUNCTION: SHH 0x10d76080 // FUNCTION: SHH 0x10d76090 // FUNCTION: SHH 0x10d760a0 // FUNCTION: SHH 0x10d760b0 // FUNCTION: SHH 0x10d760c0 // FUNCTION: SHH360 0x82ab27d8 // FUNCTION: SHH360 0x82ab27e8 // FUNCTION: SHH360 0x82ab27f8 // FUNCTION: SHH360 0x82ab2800 // FUNCTION: SHH360 0x82ab2810

IMapPositionOffset::IMapPositionOffset() // FUNCTION: SHH 0x10d76100 // FUNCTION: SHH360 0x82ab2840
{
}


void IMapPositionOffset::Prop_Serialize() // FUNCTION: SHH 0x10d76120 // FUNCTION: SHH360 0x82ab28b0
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("XOffset", m_offset.x, 0, -1e38f, 1e38f);
	GetClassScriptDef()->Prop_AddFlt("YOffset", m_offset.y, 0, -1e38f, 1e38f);
}
void IMapPositionOffset::Trigger() // FUNCTION: SHH 0x10d761b0 // FUNCTION: SHH360 0x82ab5e20
{
	ICurrentMap::GetCurrentMap()->SetCurrentOffset(this);
}


void IMapPositionOffset::UnTrigger() // FUNCTION: SHH 0x10d76210 // FUNCTION: SHH360 0x82ab5e68
{
	ICurrentMap::GetCurrentMap()->ClearCurrentOffset();
}




INSTANCE_IMPLEMENT(IMapNotation, IEntity) // FUNCTION: SHH 0x10d76230 // FUNCTION: SHH 0x10d76240 // FUNCTION: SHH 0x10d76250 // FUNCTION: SHH 0x10d76260 // FUNCTION: SHH 0x10d76270 // FUNCTION: SHH360 0x82ab2970 // FUNCTION: SHH360 0x82ab2980 // FUNCTION: SHH360 0x82ab2990 // FUNCTION: SHH360 0x82ab2998 // FUNCTION: SHH360 0x82ab29a8





IMapNotation::IMapNotation() : m_pMapNotation(0), m_notationScale(1.0f), m_eNotationType(MapNotation_OpenDoor), m_bGhostAtStartup(true) // FUNCTION: SHH 0x10d762b0 // FUNCTION: SHH360 0x82ab29d8
{
	m_dontAssignToStreamGroup = true;
}
IMapNotation::~IMapNotation() // FUNCTION: SHH 0x10d76360 // FUNCTION: SHH360 0x82ab2a70
{
	delete m_pMapNotation;
	m_pMapNotation = 0;
}
void IMapNotation::Object_Remove() // FUNCTION: SHH 0x10d76410 // FUNCTION: SHH360 0x82ab2ae8
{
	IObject::Object_Remove();
	delete m_pMapNotation;
	m_pMapNotation = 0;
}





void IMapNotation::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10d76470 // Notation construction and setter call await byte verification. // FUNCTION: SHH360 0x82ab5730
{
	IObject::Serialize(aArchive);
	if (m_notationTextTag.IsEmpty())
	{
		TString fileName;
		GetNotationFileName(fileName);
		m_pMapNotation = new TMapNotationMesh(fileName);
		m_pMapNotation->SetScale(m_notationScale);
	}
	else
	{
		m_pMapNotation = new TMapNotationText(m_notationTextTag);
	}
}
















bool IMapNotation::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d765e0 // FUNCTION: SHH360 0x82ab2b40
{
	IObject::SerializePersistentData(aArchive);
	aArchive << m_bGhostAtStartup;
	return true;
}

void IMapNotation::PreCache() // FUNCTION: SHH 0x10d76620 // FUNCTION: SHH360 0x82ab5850
{
	m_tieToStreamGroup = 0;
	if (m_pMapNotation)
	{
		m_pMapNotation->PreCache();
	}
}





bool IMapNotation::Init() // FUNCTION: SHH 0x10d76690 // Base initialization and notation callbacks await byte verification. // FUNCTION: SHH360 0x82ab5880
{
	m_tieToStreamGroup = static_cast<IStreamGroup*>(0);
	if (!IObject::Init())
	{
		return false;
	}
	if (m_pMapNotation)
	{
		m_pMapNotation->Init();
	}
	if (m_bGhostAtStartup)
	{
		Ghost();
	}
	return true;
}












void IMapNotation::Prop_Serialize() // FUNCTION: SHH 0x10d76740 // Notation property declarations await byte verification. // FUNCTION: SHH360 0x82ab2b98
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddDrp("Notation Type", reinterpret_cast<unsigned int&>(m_eNotationType), 0, g_MapNotationTypes, 10);
	GetClassScriptDef()->Prop_AddFlt("Notation Scale", m_notationScale, 0, 0.0f, 1e38f);
	GetClassScriptDef()->Prop_AddStr("Custom Notation Name", m_customNotationFileName, 0)->SetHelpText("The file name of the custom model.");
	GetClassScriptDef()->Prop_AddIDStr("Notation Text", m_notationTextTag, 0)->SetHelpText("The ID of the text in the strings file.");
}






void IMapNotation::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10d76830 // The direction marker constructor and render-data vtable await byte verification. // FUNCTION: SHH360 0x82ab74f8
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
}



void IMapNotation::GetNotationFileName(TString& fileName) // FUNCTION: SHH 0x10d76920 // Notation name table relocations await byte verification. // FUNCTION: SHH360 0x82ab2c80
{
	if (m_eNotationType == MapNotation_Custom)
	{
		fileName = m_customNotationFileName;
	}
	else
	{
		fileName = g_MapNotationFileNames[m_eNotationType];
	}
}





void IMapNotation::Trigger() // FUNCTION: SHH 0x10d76970 // FUNCTION: SHH360 0x82ab2cb0
{
	UnGhost();
	m_bGhostAtStartup = false;
}
void IMapNotation::UnTrigger() // FUNCTION: SHH 0x10d769a0 // FUNCTION: SHH360 0x82ab2cf0
{
	Ghost();
}
#ifndef _XBOX
void IMapNotation::UnGhost() // FUNCTION: SHH 0x10d769c0
{
	IObject::UnGhost();
	m_bGhostAtStartup = false;
}
#endif

INSTANCE_IMPLEMENT(ICurrentMap, IEntity) // FUNCTION: SHH 0x10d769e0 // FUNCTION: SHH 0x10d769f0 // FUNCTION: SHH 0x10d76a00 // FUNCTION: SHH 0x10d76a10 // FUNCTION: SHH 0x10d76a20 // FUNCTION: SHH360 0x82ab2d08 // FUNCTION: SHH360 0x82ab2d18 // FUNCTION: SHH360 0x82ab2d28 // FUNCTION: SHH360 0x82ab2d30 // FUNCTION: SHH360 0x82ab2d40






ICurrentMap::ICurrentMap() : m_pMapNotationMesh(0), m_pUpperLeftCorner(0), m_pLowerRightCorner(0), m_pPositionOffset(0), m_bSetAsCurrentMapAtStartup(false) // FUNCTION: SHH 0x10d76a60 // Member initializers await byte verification. // FUNCTION: SHH360 0x82ab6fd0
{

}


void ICurrentMap::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10d76b30 // Player-arrow allocation and cleanup await byte verification. // FUNCTION: SHH360 0x82ab2d70
{
	IObject::Serialize(aArchive);
	m_pMapNotationMesh = new TMapNotationMesh("map_blue_arrow");
}

void ICurrentMap::PreCache() // FUNCTION: SHH 0x10d76c00 // FUNCTION: SHH360 0x82ab2df8
{
	m_pMapNotationMesh->PreCache();
}








bool ICurrentMap::Init() // FUNCTION: SHH 0x10d76c30 // FUNCTION: SHH360 0x82ab5e80
{
	if (!IObject::Init())
		return false;
	m_pMapNotationMesh->Init();
#ifdef _XBOX
	ASSERTMSG(m_pUpperLeftCorner, TString("UpperLeftCorner not set for ICurrentMap"));
	ASSERTMSG(m_pLowerRightCorner, TString("LowerRightCorner not set for ICurrentMap"));

	if (m_bSetAsCurrentMapAtStartup == true)
	{
		ASSERTMSG(m_spCurrentMap == NULL, TString("Multiple instances of ICurrentMap are set as Current Map At Startup"));
		m_spCurrentMap = this;
	}

	return true;
#else

	ASSERTMSG(m_pUpperLeftCorner, TString("UpperLeftCorner not set for ICurrentMap"));
	ASSERTMSG(m_pLowerRightCorner, TString("LowerRightCorner not set for ICurrentMap"));

	if (m_bSetAsCurrentMapAtStartup == true)
	{
		ASSERTMSG(m_spCurrentMap == NULL, TString("Multiple instances of ICurrentMap are set as Current Map At Startup"));
		m_spCurrentMap = this;
	}
	return true;
#endif
}





















void ICurrentMap::Object_Remove() // FUNCTION: SHH 0x10d76ec0 // Notation mesh deletion and current-map reset await byte verification. // FUNCTION: SHH360 0x82ab2e10
{
	IObject::Object_Remove();
	if (m_pMapNotationMesh)
	{
		delete m_pMapNotationMesh;
		m_pMapNotationMesh = 0;
	}
	if (m_spCurrentMap == this)
	{
		m_spCurrentMap = 0;
	}
}


















void ICurrentMap::SetCurrentOffset(IInstancePtr<IMapPositionOffset> pOffset) // FUNCTION: SHH 0x10d76f40 // FUNCTION: SHH360 0x82ab5920
{
	m_pPositionOffset = pOffset;
}

void ICurrentMap::ClearCurrentOffset() // FUNCTION: SHH 0x10d76f70 // FUNCTION: SHH360 0x82ab5930
{
	m_pPositionOffset = IInstancePtr<IMapPositionOffset>();
}


void ICurrentMap::Trigger() // FUNCTION: SHH 0x10d76fa0 // FUNCTION: SHH360 0x82ab69c8
{
	IObject::Trigger();
	m_spCurrentMap = this;
	StartStreaming();
}










void ICurrentMap::UnTrigger() // FUNCTION: SHH 0x10d76fd0 // FUNCTION: SHH360 0x82ab2e80
{
	IObject::UnTrigger();
	if (m_spCurrentMap == this)
		m_spCurrentMap = 0;
}


void ICurrentMap::StartStreaming() // FUNCTION: SHH 0x10d77000 // FUNCTION: SHH360 0x82ab5fe0
{
	_UI::TUIMeshScreenItem* pItem = rtti_cast<_UI::TUIMeshScreenItem>(static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem(GetMapName()));
	if (pItem)
	{
		_UI::TUIControllerStreamGroup* pGroup = pItem->GetStreamGroup();
		if (pGroup)
			pGroup->Trigger(0);
	}
}


float ICurrentMap::GetMapWidth() const // FUNCTION: SHH 0x10d770e0 // Corner vector copies and absolute width await byte verification. // FUNCTION: SHH360 0x82ab60e0
{
	TVector upperLeft = m_pUpperLeftCorner->Mtx_GetPosition();
	TVector lowerRight = m_pLowerRightCorner->Mtx_GetPosition();
	return MathAbs(upperLeft.x - lowerRight.x);
}



float ICurrentMap::GetMapHeight() const // FUNCTION: SHH 0x10d771f0 // Corner vector copies and absolute height await byte verification. // FUNCTION: SHH360 0x82ab6138
{
	TVector upperLeft = m_pUpperLeftCorner->Mtx_GetPosition();
	TVector lowerRight = m_pLowerRightCorner->Mtx_GetPosition();
	return MathAbs(upperLeft.z - lowerRight.z);
}



void ICurrentMap::GetObjectRatio(IInstancePtr<IObject> pObject, TVector2& ratio) const // FUNCTION: SHH 0x10d77300 // The vector temporaries and inlined absolute values await byte verification. // FUNCTION: SHH360 0x82ab6a08
{
	TVector worldPosition(pObject->Mtx_GetPosition());
	TVector worldOffset;
	GetOffset(worldOffset);
	TVector offsetPosition = worldPosition + worldOffset;
	float mapWidth = GetMapWidth();
	float mapHeight = GetMapHeight();
	float x = MathAbs(m_pUpperLeftCorner->Mtx_GetPosition().x - offsetPosition.x);
	float z = MathAbs(m_pUpperLeftCorner->Mtx_GetPosition().z - offsetPosition.z);
	ratio.x = x / mapWidth;
	ratio.y = z / mapHeight;
}















void ICurrentMap::GetObjectRotation(IInstancePtr<IObject> pObject, const TVector& initialOrientation, float& rotation) const // FUNCTION: SHH 0x10d77500 // STUB: SHH360 0x82ab6190
{
	TVector objectOrientation = pObject->Mtx_GetWorld().GetRZ();
	objectOrientation.Normalize();
	float dot = (objectOrientation.x * initialOrientation.x) + (objectOrientation.y * initialOrientation.y) + (objectOrientation.z * initialOrientation.z);
	rotation = MACos(dot / (initialOrientation.Length() * objectOrientation.Length()));
	if (objectOrientation.x > 0.0f)
		rotation = (2.0f * 3.14159265358979323846f) - rotation;
	rotation *= (float)(180.0 / 3.14159265358979323846);
}












void ICurrentMap::GetOffset(TVector& offset) const // FUNCTION: SHH 0x10d776d0 // FUNCTION: SHH360 0x82ab62c8
{
	if (m_pPositionOffset)
	{
		m_pPositionOffset->GetOffset(offset);
	}
	else
	{
		offset.Zero();
	}
}
void ICurrentMap::Prop_Serialize() // FUNCTION: SHH 0x10d77760 // Corner and linked-notation template calls await byte verification. // FUNCTION: SHH360 0x82ab7d38
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("UpperLeftCorner", m_pUpperLeftCorner, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtr("LowerRightCorner", m_pLowerRightCorner, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtrList("Linked Notations", m_dLinkedNotations, 128, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("CurrentMapName", m_mapName, 0)->SetHelpText("The name of the current map");
	GetClassScriptDef()->Prop_AddBool("SetAsCurrentMapAtStartup", m_bSetAsCurrentMapAtStartup, 0);
}









void ICurrentMap::GetLinkedNotations(TArray<IInstancePtr<IObject> >& dNotationList) const // FUNCTION: SHH 0x10d77870 // FUNCTION: SHH360 0x82ab7f48
{
	dNotationList = m_dLinkedNotations;
}

void ICurrentMap::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10d77890 // FUNCTION: SHH360 0x82ab7658
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (m_pUpperLeftCorner)
		dList.Add(new TInstRenderDataLink(this, m_pUpperLeftCorner, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	if (m_pLowerRightCorner)
		dList.Add(new TInstRenderDataLink(this, m_pLowerRightCorner, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	for (int i = 0; i < m_dLinkedNotations.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dLinkedNotations[i], TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}

















const char* ICurrentMap::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10d77d10 // FUNCTION: SHH360 0x82ab2ec8
{
	return "current_map";
}



INSTANCE_IMPLEMENT(ISilentHillMapEntryTrigger, IEntity) // FUNCTION: SHH 0x10d77d20 // FUNCTION: SHH 0x10d77d30 // FUNCTION: SHH 0x10d77d40 // FUNCTION: SHH 0x10d77d50 // FUNCTION: SHH 0x10d77d60 // FUNCTION: SHH360 0x82ab2ee0 // FUNCTION: SHH360 0x82ab2ef0 // FUNCTION: SHH360 0x82ab2f00 // FUNCTION: SHH360 0x82ab2f08 // FUNCTION: SHH360 0x82ab2f18


ISilentHillMapEntryTrigger::ISilentHillMapEntryTrigger() : m_eMapState(MapState_Locked) // FUNCTION: SHH 0x10d77da0 // FUNCTION: SHH360 0x82ab2f48
{
}


void ISilentHillMapEntryTrigger::Prop_Serialize() // FUNCTION: SHH 0x10d77e10 // Editor drop-down properties await byte verification. // FUNCTION: SHH360 0x82ab9ef8
{
	IObject::Prop_Serialize();
	if (TGO::RunningEditor())
	{
		TArray<TIDString> dMapNameList;
		ISilentHillMapManager::SlayEd_GetMapNameList(dMapNameList);
		if (dMapNameList.Length() == 0)
		{
			dMapNameList.Add(TIDStringLiteral("None"));
		}
		GetClassScriptDef()->Prop_AddDrpIDStr("Entry", m_mapName, 0, dMapNameList);
	}
	else
	{
		GetClassScriptDef()->Prop_AddIDStr("Entry", m_mapName, 0);
	}
	GetClassScriptDef()->Prop_AddDrp("New State", reinterpret_cast<unsigned int&>(m_eMapState), 0, g_MapStates, MapState_Count);
}

















void ISilentHillMapEntryTrigger::Trigger() // FUNCTION: SHH 0x10d77f50 // FUNCTION: SHH360 0x82ab6b18
{
	static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->GetDatabase()->SetMapState(m_mapName, m_eMapState);
}







TSilentHillMap::TSilentHillMap() : m_normalMapDepth(50), m_zoomMapDepth(10), m_eMapState(MapState_Locked) // FUNCTION: SHH 0x10d77fa0 // FUNCTION: SHH360 0x82ab59a0
{
}


TSilentHillMap::~TSilentHillMap() // FUNCTION: SHH 0x10d78000 // FUNCTION: SHH360 0x82ab2ff8
{
}


void TSilentHillMap::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d78020 // Retail calls the out-of-line XML_Attr instances. // FUNCTION: SHH360 0x82ab7f58
{
	f.XML_Attr("Name", m_entryName);
	f.XML_Attr("NormalMapDepth", m_normalMapDepth);
	f.XML_Attr("ZoomMapDepth", m_zoomMapDepth);
}

void TSilentHillMap::PreCache() // FUNCTION: SHH 0x10d78070 // FUNCTION: SHH360 0x82ab3030
{
}


void TSilentHillMap::Init() // FUNCTION: SHH 0x10d78080 // FUNCTION: SHH360 0x82ab3038
{
}


bool TSilentHillMap::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78090 // FUNCTION: SHH360 0x82ab3040
{
	aArchive << reinterpret_cast<int&>(m_eMapState);
	return aArchive.errorMessage == 0;
}

void TSilentHillMap::Destroy() // FUNCTION: SHH 0x10d780c0 // FUNCTION: SHH360 0x82ab3090
{
}





TSilentHillMapDatabase::TSilentHillMapDatabase() // FUNCTION: SHH 0x10d780d0 // FUNCTION: SHH360 0x82ab71a8
{
}


TSilentHillMapDatabase::~TSilentHillMapDatabase() // FUNCTION: SHH 0x10d78100 // FUNCTION: SHH360 0x82ab7240
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].Destroy();
	}
}

void TSilentHillMapDatabase::SetMapState(TIDString entryName, EMapState eState) // FUNCTION: SHH 0x10d78190 // FUNCTION: SHH360 0x82ab6340
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetMapName() == entryName)
		{
			m_dEntries[i].SetMapState(eState);
		}
	}
}

EMapState TSilentHillMapDatabase::GetMapState(TIDString entryName) const // FUNCTION: SHH 0x10d782d0 // FUNCTION: SHH360 0x82ab64b0
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetMapName() == entryName)
		{
			return m_dEntries[i].GetMapState();
		}
	}
	return MapState_Locked;
}

void TSilentHillMapDatabase::GetMapList(TArray<TSilentHillMap>& dMapList) // FUNCTION: SHH 0x10d78420 // FUNCTION: SHH360 0x82ab80c8
{
	dMapList = m_dEntries;
}

void TSilentHillMapDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d78440 // FUNCTION: SHH360 0x82ab87f0
{
	f.XML_ElementList<TSilentHillMap>("Map", m_dEntries, 0x7fffffff);
}

void TSilentHillMapDatabase::PreCache() // FUNCTION: SHH 0x10d78480 // FUNCTION: SHH360 0x82ab6638
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].PreCache();
	}
}





void TSilentHillMapDatabase::Init() // FUNCTION: SHH 0x10d784d0 // FUNCTION: SHH360 0x82ab66d8
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].Init();
	}
}





bool TSilentHillMapDatabase::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78520 // FUNCTION: SHH360 0x82ab6778
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SerializePersistentData(aArchive);
	}

	return aArchive.errorMessage == 0;
}

void TSilentHillMapDatabase::SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList) // FUNCTION: SHH 0x10d78580 // FUNCTION: SHH360 0x82ab7e00
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		dMapNameList.Add(m_dEntries[i].GetMapName());
	}
}

void TSilentHillMapDatabase::Reset() // FUNCTION: SHH 0x10d78620 // FUNCTION: SHH360 0x82ab6850
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SetMapState(MapState_Locked);
	}
}



INSTANCE_IMPLEMENT(ISilentHillMapManager, IEntity) // FUNCTION: SHH 0x10d78670 // FUNCTION: SHH 0x10d78680 // FUNCTION: SHH 0x10d78690 // FUNCTION: SHH 0x10d786a0 // FUNCTION: SHH 0x10d786b0 // FUNCTION: SHH360 0x82ab30a0 // FUNCTION: SHH360 0x82ab30b0 // FUNCTION: SHH360 0x82ab30c0 // FUNCTION: SHH360 0x82ab30c8 // FUNCTION: SHH360 0x82ab30d8




ISilentHillMapManager::ISilentHillMapManager() // FUNCTION: SHH 0x10d786f0 // FUNCTION: SHH360 0x82ab3108
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

void ISilentHillMapManager::PreCache() // FUNCTION: SHH 0x10d78730 // FUNCTION: SHH360 0x82ab9d10
{
	TFileName xmlFile("MapDatabase.xml", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML
		&& IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
	LoadXMLFile();
	m_pDatabase->PreCache();
}













bool ISilentHillMapManager::Init() // FUNCTION: SHH 0x10d78800 // FUNCTION: SHH360 0x82ab9dd0
{
	if (!Parent::Init())
		return false;

	if (!m_pDatabase)
		LoadXMLFile();

	m_pDatabase->Init();
	return true;
}





void ISilentHillMapManager::ResetDatabase() // FUNCTION: SHH 0x10d78840 // FUNCTION: SHH360 0x82ab6908
{
	if (m_pDatabase) m_pDatabase->Reset();
}


bool ISilentHillMapManager::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78860 // FUNCTION: SHH360 0x82ab9e40
{
	if (!m_pDatabase)
		LoadXMLFile();

	return m_pDatabase->SerializePersistentData(aArchive);
}

void ISilentHillMapManager::SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList) // FUNCTION: SHH 0x10d78890 // FUNCTION: SHH360 0x82ab9e90
{
	if (TGO::RunningEditor() && !m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetMapNameList(dMapNameList);
}

void ISilentHillMapManager::Object_Remove() // FUNCTION: SHH 0x10d788d0 // FUNCTION: SHH360 0x82ab7948
{
	delete m_pDatabase;
	m_pDatabase = 0;
}

void ISilentHillMapManager::LoadXMLFile() // FUNCTION: SHH 0x10d78930 // FUNCTION: SHH360 0x82ab9b88
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillMapDatabase;

	TFileName xmlfile(TString("gameinfo\\%s", "MapDatabase.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize(TSilentHillMapDatabase::XML_GetName(), *m_pDatabase, xmlfile, true))
	{
		Warning(WARNING_Programming, TString("Map Database %s did not deserialize correctly", "MapDatabase.xml"));
		delete m_pDatabase;
	}
}



INSTANCE_IMPLEMENT(ISilentHillTriggerMapScreen, IEntity) // FUNCTION: SHH 0x10d78b60 // FUNCTION: SHH 0x10d78b70 // FUNCTION: SHH 0x10d78b80 // FUNCTION: SHH 0x10d78b90 // FUNCTION: SHH 0x10d78ba0 // FUNCTION: SHH360 0x82ab3188 // FUNCTION: SHH360 0x82ab3198 // FUNCTION: SHH360 0x82ab31a8 // FUNCTION: SHH360 0x82ab31b0 // FUNCTION: SHH360 0x82ab31c0


ISilentHillTriggerMapScreen::ISilentHillTriggerMapScreen() // FUNCTION: SHH 0x10d78be0 // FUNCTION: SHH360 0x82ab31f0
{
}


#include "SHV_UIScript.h"
void ISilentHillTriggerMapScreen::Trigger() // FUNCTION: SHH 0x10d78c00 // FUNCTION: SHH360 0x82ab3260
{
	IObject::Trigger();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->MapScreen_Activate();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10d79ba0 ??_GTMapNotation@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab2398
// FUNCTION: SHH 0x10d79c00 ??_GTMapNotationText@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab5058
// FUNCTION: SHH 0x10d79c80 ??_GTMapNotationMesh@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab5dd0
// FUNCTION: SHH 0x10d79de0 ??_GIMapCorner@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab5640
// FUNCTION: SHH 0x10d79f40 ??_GIMapPositionOffset@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab5690
// FUNCTION: SHH 0x10d7a0a0 ??_GIMapNotation@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab56e0
// FUNCTION: SHH 0x10d7a200 ??_GICurrentMap@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab75f0
// FUNCTION: SHH 0x10d7a420 ??_GISilentHillMapEntryTrigger@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab5940
// FUNCTION: SHH 0x10d7a650 ??_GISilentHillMapManager@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab5a00
// FUNCTION: SHH 0x10d7a7b0 ??_GISilentHillTriggerMapScreen@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab5a50
// FUNCTION: SHH 0x10d7ab80 ??$Prop_AddInstPtr@UIMapCorner@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIMapCorner@@@@G@Z // Property-template byte verification is queued. // FUNCTION: SHH360 0x82ab79a0
template TProperty* TScriptDef::Prop_AddInstPtr<IMapCorner>(const char*, IInstancePtr<IMapCorner>&, unsigned short);

// FUNCTION: SHH 0x10d7bc00 ??_G?$TArray@UTSilentHillMap@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab6c68
// FUNCTION: SHH 0x10d7d210 ??4TSilentHillMap@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82ab4700
// FUNCTION: SHH 0x10d7e5c0 ??_G?$TScriptDefTemplate@UIMapCorner@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab4098
// FUNCTION: SHH 0x10d7e960 ??_G?$TScriptDefTemplate@UIMapPositionOffset@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab40e8
// FUNCTION: SHH 0x10d7ed00 ??_G?$TScriptDefTemplate@UIMapNotation@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab4138
// FUNCTION: SHH 0x10d7f0a0 ??_G?$TScriptDefTemplate@UICurrentMap@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab4188
// FUNCTION: SHH 0x10d7f440 ??_G?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab41d8
// FUNCTION: SHH 0x10d7f7e0 ??_G?$TScriptDefTemplate@UISilentHillMapManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab4228
// FUNCTION: SHH 0x10d7fb80 ??_G?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ab4278

// FUNCTION: SHH 0x10d7a810 ??0?$TArray@UTSilentHillMap@@@@QAE@XZ // FUNCTION: SHH360 0x82ab4368
template TArray<TSilentHillMap>::TArray();
// FUNCTION: SHH 0x10d7a890 ??1?$TArray@UTSilentHillMap@@@@UAE@XZ // FUNCTION: SHH360 0x82ab6b38
template TArray<TSilentHillMap>::~TArray();
// FUNCTION: SHH 0x10d7a990 ??4?$TArray@UTSilentHillMap@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82ab7fc8
template TArray<TSilentHillMap>& TArray<TSilentHillMap>::operator=(TArray<TSilentHillMap> const&);
// FUNCTION: SHH 0x10d7aa70 ?OnHeapSwitch@?$TArray@UTSilentHillMap@@@@UAEXXZ // FUNCTION: SHH360 0x82ab43c0
template void TArray<TSilentHillMap>::OnHeapSwitch();
// FUNCTION: SHH 0x10d7aab0 ?OnHeapReset@?$TArray@UTSilentHillMap@@@@UAEXXZ // FUNCTION: SHH360 0x82ab6bd8
template void TArray<TSilentHillMap>::OnHeapReset();
// FUNCTION: SHH 0x10d7bc40 ?Reset@?$TArray@UTSilentHillMap@@@@QAEXXZ // FUNCTION: SHH360 0x82ab6cb8
template void TArray<TSilentHillMap>::Reset();
// FUNCTION: SHH 0x10d7bd00 ?At@?$TArray@UTSilentHillMap@@@@QAEAAUTSilentHillMap@@H@Z // FUNCTION: SHH360 0x82ab4440
template TSilentHillMap& TArray<TSilentHillMap>::At(int);
// FUNCTION: SHH 0x10d7bdf0 ?At@?$TArray@UTSilentHillMap@@@@QBEABUTSilentHillMap@@H@Z // FUNCTION: SHH360 0x82ab44c8
template TSilentHillMap const& TArray<TSilentHillMap>::At(int)const ;
// FUNCTION: SHH 0x10d7bee0 ?Add@?$TArray@UTSilentHillMap@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82ab7ee0
template void TArray<TSilentHillMap>::Add(TArray<TSilentHillMap> const&);
// FUNCTION: SHH 0x10d7bf70 ?Add@?$TArray@UTSilentHillMap@@@@QAEHABUTSilentHillMap@@@Z // FUNCTION: SHH360 0x82ab7a48
template int TArray<TSilentHillMap>::Add(TSilentHillMap const&);
// FUNCTION: SHH 0x10d7c1f0 ?Erase@?$TArray@UTSilentHillMap@@@@QAEXPAUTSilentHillMap@@0@Z // FUNCTION: SHH360 0x82ab6d48
template void TArray<TSilentHillMap>::Erase(TSilentHillMap*, TSilentHillMap*);
// FUNCTION: SHH 0x10d7c2d0 ??$Destroy@PAUTSilentHillMap@@@opt@@YAXPAUTSilentHillMap@@0@Z // FUNCTION: SHH360 0x82ab6920
template void opt::Destroy<TSilentHillMap*>(TSilentHillMap*, TSilentHillMap*);
// FUNCTION: SHH 0x10d7c330 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z // FUNCTION: SHH360 0x82ab80d8
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillMap>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillMap>&, int);
// FUNCTION: SHH 0x10d7c4c0 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z // FUNCTION: SHH360 0x82ab8288
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillMap>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillMap>&, int);
// FUNCTION: SHH 0x10d7c5e0 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z // FUNCTION: SHH360 0x82ab8408
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillMap>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillMap>&, int);
// FUNCTION: SHH 0x10d7d280 ?SetLength@?$TArray@UTSilentHillMap@@@@QAEXHABUTSilentHillMap@@@Z // FUNCTION: SHH360 0x82ab7bc8
template void TArray<TSilentHillMap>::SetLength(int, TSilentHillMap const&);
// FUNCTION: SHH 0x10d7d3f0 ?Expand@?$TArray@UTSilentHillMap@@@@AAEXH@Z // FUNCTION: SHH360 0x82ab7450
template void TArray<TSilentHillMap>::Expand(int);
// FUNCTION: SHH 0x10d7d490 ?MoveToNewBuffer@?$TArray@UTSilentHillMap@@@@AAEXXZ // FUNCTION: SHH360 0x82ab6e48
template void TArray<TSilentHillMap>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d7d550 ??$Add@PBUTSilentHillMap@@@?$TArray@UTSilentHillMap@@@@QAEXPBUTSilentHillMap@@0@Z // FUNCTION: SHH360 0x82ab7cf8
template void TArray<TSilentHillMap>::Add<TSilentHillMap const*>(TSilentHillMap const*, TSilentHillMap const*);
// FUNCTION: SHH 0x10d7da10 ?SetAllocLength@?$TArray@UTSilentHillMap@@@@QAEXH@Z // FUNCTION: SHH360 0x82ab6ed8
template void TArray<TSilentHillMap>::SetAllocLength(int);
// FUNCTION: SHH 0x10d7dbb0 ?Allocate@?$TArray@UTSilentHillMap@@@@CAPAUTSilentHillMap@@H@Z // FUNCTION: SHH360 0x82ab47e8
template TSilentHillMap* TArray<TSilentHillMap>::Allocate(int);
// FUNCTION: SHH 0x10d7e270 ?CreateInstance@?$TScriptDefTemplate@UIMapCorner@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab32d8
template IInstance* TScriptDefTemplate<IMapCorner>::CreateInstance();
// FUNCTION: SHH 0x10d7e3f0 ?GetTypeInfo@?$TScriptDefTemplate@UIMapCorner@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ab5aa0
template TTypeInfoPrim TScriptDefTemplate<IMapCorner>::GetTypeInfo();
// FUNCTION: SHH 0x10d7e420 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapCorner@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab33b0
template IInstance* TScriptDefTemplate<IMapCorner>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d7e610 ?CreateInstance@?$TScriptDefTemplate@UIMapPositionOffset@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab34f8
template IInstance* TScriptDefTemplate<IMapPositionOffset>::CreateInstance();
// FUNCTION: SHH 0x10d7e790 ?GetTypeInfo@?$TScriptDefTemplate@UIMapPositionOffset@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ab5ad8
template TTypeInfoPrim TScriptDefTemplate<IMapPositionOffset>::GetTypeInfo();
// FUNCTION: SHH 0x10d7e7c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapPositionOffset@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab35d0
template IInstance* TScriptDefTemplate<IMapPositionOffset>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d7e9b0 ?CreateInstance@?$TScriptDefTemplate@UIMapNotation@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3718
template IInstance* TScriptDefTemplate<IMapNotation>::CreateInstance();
// FUNCTION: SHH 0x10d7eb30 ?GetTypeInfo@?$TScriptDefTemplate@UIMapNotation@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ab5b10
template TTypeInfoPrim TScriptDefTemplate<IMapNotation>::GetTypeInfo();
// FUNCTION: SHH 0x10d7eb60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapNotation@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab37f0
template IInstance* TScriptDefTemplate<IMapNotation>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d7ed50 ?CreateInstance@?$TScriptDefTemplate@UICurrentMap@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3940
template IInstance* TScriptDefTemplate<ICurrentMap>::CreateInstance();
// FUNCTION: SHH 0x10d7eed0 ?GetTypeInfo@?$TScriptDefTemplate@UICurrentMap@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ab5b48
template TTypeInfoPrim TScriptDefTemplate<ICurrentMap>::GetTypeInfo();
// FUNCTION: SHH 0x10d7ef00 ?CreateDefaultInstance@?$TScriptDefTemplate@UICurrentMap@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab7340
template IInstance* TScriptDefTemplate<ICurrentMap>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d7f0f0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3a60
template IInstance* TScriptDefTemplate<ISilentHillMapEntryTrigger>::CreateInstance();
// FUNCTION: SHH 0x10d7f270 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ab5b80
template TTypeInfoPrim TScriptDefTemplate<ISilentHillMapEntryTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10d7f2a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3b38
template IInstance* TScriptDefTemplate<ISilentHillMapEntryTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d7f490 ?CreateInstance@?$TScriptDefTemplate@UISilentHillMapManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3c90
template IInstance* TScriptDefTemplate<ISilentHillMapManager>::CreateInstance();
// FUNCTION: SHH 0x10d7f610 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillMapManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ab5bb8
template TTypeInfoPrim TScriptDefTemplate<ISilentHillMapManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d7f640 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillMapManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3d68
template IInstance* TScriptDefTemplate<ISilentHillMapManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d7f830 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3ec0
template IInstance* TScriptDefTemplate<ISilentHillTriggerMapScreen>::CreateInstance();
// FUNCTION: SHH 0x10d7f9b0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82ab5bf0
template TTypeInfoPrim TScriptDefTemplate<ISilentHillTriggerMapScreen>::GetTypeInfo();
// FUNCTION: SHH 0x10d7f9e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82ab3f98
template IInstance* TScriptDefTemplate<ISilentHillTriggerMapScreen>::CreateDefaultInstance();

// FUNCTION: SHH 0x10d7de90 ??$Serialize@UTSilentHillMapDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab8830
template void TXMLPropertyTextStreamWriter::Serialize<TSilentHillMapDatabase>(TXMLPropertyFormatter&, char const*, TSilentHillMapDatabase&, TArchive&);

// FUNCTION: SHH 0x10d7ac40 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillMap@@@@H@Z // FUNCTION: SHH360 0x82ab8750
// FUNCTION: SHH 0x10d7de00 ??$Move@PAUTSilentHillMap@@PAU1@@opt@@YAXPAUTSilentHillMap@@00@Z // FUNCTION: SHH360 0x82ab6998
// FUNCTION: SHH 0x10d7e1d0 ??$placement_new@UTSilentHillMap@@U1@@@YAPAUTSilentHillMap@@PAXABU0@@Z // FUNCTION: SHH360 0x82ab4828
// FUNCTION: SHH 0x10d7c7b0 ??$Res_DeserializeBinary@UTSilentHillMapDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82ab8eb8
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TSilentHillMapDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d7cce0 ??$Res_DeserializeText@UTSilentHillMapDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x82ab9290
template void* TXMLDataLoader::Res_DeserializeText<TSilentHillMapDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d7d590 ??$XML_DeserializeBinary@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillMapDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab8b90
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSilentHillMapDatabase>(TSilentHillMapDatabase&, TArchive&);
// FUNCTION: SHH 0x10d7d7e0 ??$XML_DeserializeText@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillMapDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82ab91c8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillMapDatabase>(char const*, TSilentHillMapDatabase&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10d7d910 ??$XML_SerializeBinary@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillMapDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab8d18
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSilentHillMapDatabase>(TSilentHillMapDatabase&, TArchive&);
// FUNCTION: SHH 0x10d7dc00 ??$Serialize@UTSilentHillMapDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillMapDatabase@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82ab89b0
template void TXMLPropertyFormatter::Serialize<TSilentHillMapDatabase>(char const*, TSilentHillMapDatabase&, TArchive&);
// FUNCTION: SHH 0x10d7dd10 ??$XML_DeserializeText@UTSilentHillMapDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillMapDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82ab8df8
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillMapDatabase>(char const*, TSilentHillMapDatabase&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10d7dff0 ??$Deserialize@UTSilentHillMapDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillMapDatabase@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82ab8a60
template void TXMLPropertyFormatter::Deserialize<TSilentHillMapDatabase>(char const*, TSilentHillMapDatabase&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10d7ae40 ??$XML_Deserialize@UTSilentHillMapDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillMapDatabase@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82ab93b0
// FUNCTION: SHH 0x10d7c950 ??$XML_DeserializeDelegate@UTSilentHillMapDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillMapDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82ab4550
// FUNCTION: SHH 0x10d7cea0 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillMapDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillMapDatabase@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x82ab8fb8

// FUNCTION: SHH360 0x82ab2290 ?GetRZ@TMatrix4@@QBAABUTVector@@XZ
// FUNCTION: SHH360 0x82ab23e0 ?GetRTTIName@IMapCorner@@SAPBDXZ
// FUNCTION: SHH360 0x82ab23f0 ?GetOffset@IMapPositionOffset@@QBAXAAUTVector@@@Z
// FUNCTION: SHH360 0x82ab2408 ?GetCurrentMap@ICurrentMap@@SAPAU1@XZ
// FUNCTION: SHH360 0x82ab2438 ?SetMapState@TSilentHillMap@@QAAXW4EMapState@@@Z
// FUNCTION: SHH360 0x82ab2440 ?GetMapState@TSilentHillMap@@QBA?AW4EMapState@@XZ
// FUNCTION: SHH360 0x82ab2468 ?GetDatabase@ISilentHillMapManager@@QBAPAUTSilentHillMapDatabase@@XZ
// FUNCTION: SHH360 0x82ab2478 ?VisualHint_RemoveAll@TRndRenderable@@QAAXXZ
// FUNCTION: SHH360 0x82ab2540 ??1TMapNotationText@@UAA@XZ
// FUNCTION: SHH360 0x82ab2700 ??1?$TScriptDefTemplate@UIMapCorner@@@@UAA@XZ
// FUNCTION: SHH360 0x82ab27c8 ??1IMapCorner@@UAA@XZ
// FUNCTION: SHH360 0x82ab27d0 ??1?$TScriptDefTemplate@UIMapPositionOffset@@@@UAA@XZ
// FUNCTION: SHH360 0x82ab2880 ?GetRTTIName@IMapPositionOffset@@SAPBDXZ
// FUNCTION: SHH360 0x82ab28a8 ??1IMapPositionOffset@@UAA@XZ
// FUNCTION: SHH360 0x82ab2968 ??1?$TScriptDefTemplate@UIMapNotation@@@@UAA@XZ
// FUNCTION: SHH360 0x82ab2a48 ?GetRTTIName@IMapNotation@@SAPBDXZ
// FUNCTION: SHH360 0x82ab2d00 ??1?$TScriptDefTemplate@UICurrentMap@@@@UAA@XZ
// FUNCTION: SHH360 0x82ab2ed8 ??1?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAA@XZ
// FUNCTION: SHH360 0x82ab2f98 ?GetRTTIName@ISilentHillMapEntryTrigger@@SAPBDXZ
// FUNCTION: SHH360 0x82ab2fc0 ??1ISilentHillMapEntryTrigger@@UAA@XZ
// FUNCTION: SHH360 0x82ab3010 ?XML_GetName@TSilentHillMap@@SAPBDXZ
// FUNCTION: SHH360 0x82ab3098 ??1?$TScriptDefTemplate@UISilentHillMapManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82ab3150 ?GetRTTIName@ISilentHillMapManager@@SAPBDXZ
// FUNCTION: SHH360 0x82ab3178 ??1ISilentHillMapManager@@UAA@XZ
// FUNCTION: SHH360 0x82ab3180 ??1?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAA@XZ
// FUNCTION: SHH360 0x82ab3230 ?GetRTTIName@ISilentHillTriggerMapScreen@@SAPBDXZ
// FUNCTION: SHH360 0x82ab3258 ??1ISilentHillTriggerMapScreen@@UAA@XZ
// FUNCTION: SHH360 0x82ab3290 ??0?$TScriptDefTemplate@UIMapCorner@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ab34b0 ??0?$TScriptDefTemplate@UIMapPositionOffset@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ab36d0 ??0?$TScriptDefTemplate@UIMapNotation@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ab38e8 ??0?$TScriptDefTemplate@UICurrentMap@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ab3930 ?GetRTTIName@ICurrentMap@@SAPBDXZ
// FUNCTION: SHH360 0x82ab3a18 ??0?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ab3c48 ??0?$TScriptDefTemplate@UISilentHillMapManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ab3e78 ??0?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82ab42c8 ??0?$IInstancePtr@UIMapCorner@@@@QAA@H@Z
// FUNCTION: SHH360 0x82ab42d8 ?GetPtr@?$IInstancePtr@UIMapCorner@@@@QBAPAUIMapCorner@@XZ
// FUNCTION: SHH360 0x82ab42e0 ??0?$IInstancePtr@UIMapPositionOffset@@@@QAA@H@Z
// FUNCTION: SHH360 0x82ab42e8 ??0?$IInstancePtr@UIMapPositionOffset@@@@QAA@PAUIMapPositionOffset@@@Z
// FUNCTION: SHH360 0x82ab4340 ??0?$IInstancePtr@UIMapPositionOffset@@@@QAA@XZ
// FUNCTION: SHH360 0x82ab4358 ??4?$IInstancePtr@UIMapPositionOffset@@@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82ab43e0 ?Length@?$TArray@UTSilentHillMap@@@@QBAHXZ
// FUNCTION: SHH360 0x82ab43e8 ??$?0UIMapCorner@@@?$IInstancePtr@UIInstance@@@@QAA@ABU?$IInstancePtr@UIMapCorner@@@@@Z
// FUNCTION: SHH360 0x82ab43f8 ?GetPtr@?$IInstancePtr@UIMapPositionOffset@@@@QBAPAUIMapPositionOffset@@XZ
// FUNCTION: SHH360 0x82ab4400 ?Begin@?$TArray@UTSilentHillMap@@@@QAAPAUTSilentHillMap@@XZ
// FUNCTION: SHH360 0x82ab4408 ?Begin@?$TArray@UTSilentHillMap@@@@QBAPBUTSilentHillMap@@XZ
// FUNCTION: SHH360 0x82ab4410 ?End@?$TArray@UTSilentHillMap@@@@QAAPAUTSilentHillMap@@XZ
// FUNCTION: SHH360 0x82ab4428 ?End@?$TArray@UTSilentHillMap@@@@QBAPBUTSilentHillMap@@XZ
// FUNCTION: SHH360 0x82ab46b0 ??0TSilentHillMap@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82ab4768 ?IsPtrType@?$type_utils@UTSilentHillMap@@@@SA_NXZ
// FUNCTION: SHH360 0x82ab4770 ?IsInGlobalHeap@?$type_utils@UTSilentHillMap@@@@SA_NABUTSilentHillMap@@@Z
// FUNCTION: SHH360 0x82ab4778 ??_GTSilentHillMap@@QAAPAXI@Z
// FUNCTION: SHH360 0x82ab47d8 ?Back@?$TArray@UTSilentHillMap@@@@QAAAAUTSilentHillMap@@XZ
// FUNCTION: SHH360 0x82ab4810 ??$Serialize@UTSilentHillMapDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82ab4888 ??$Deserialize@UTSilentHillMapDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82ab48a0 ??$Deserialize@UTSilentHillMapDatabase@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82ab48b8 ??$Deserialize@UTSilentHillMapDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82ab48d0 ?GetRTTI@IMapCorner@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ab4a08 ?GetRTTI@IMapPositionOffset@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ab4b40 ?GetRTTI@IMapNotation@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ab4c78 ?GetRTTI@ICurrentMap@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ab4cb0 ?GetRTTI@ISilentHillMapEntryTrigger@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ab4de8 ?GetRTTI@ISilentHillMapManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ab4f20 ?GetRTTI@ISilentHillTriggerMapScreen@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82ab5c58 ??C?$IInstancePtr@UIMapCorner@@@@QBAPAUIMapCorner@@XZ
// FUNCTION: SHH360 0x82ab5c60 ??B?$IInstancePtr@UIMapPositionOffset@@@@QBAPAUIMapPositionOffset@@XZ
// FUNCTION: SHH360 0x82ab5c68 ??C?$IInstancePtr@UIMapPositionOffset@@@@QBAPAUIMapPositionOffset@@XZ
// FUNCTION: SHH360 0x82ab5c70 ??A?$TArray@UTSilentHillMap@@@@QAAAAUTSilentHillMap@@H@Z
// FUNCTION: SHH360 0x82ab5c78 ??A?$TArray@UTSilentHillMap@@@@QBAABUTSilentHillMap@@H@Z
// FUNCTION: SHH360 0x82ab5c80 ??$DestroyOpt@PAUTSilentHillMap@@@detail@opt@@YAXPAUTSilentHillMap@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ab5cc8 ??$UninitializedCopyOpt@PAUTSilentHillMap@@PAU1@@detail@opt@@YAXPAUTSilentHillMap@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ab5d38 ??$MoveOpt@PAUTSilentHillMap@@PAU1@@detail@opt@@YAXPAUTSilentHillMap@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ab6968 ??$UninitializedCopy@PAUTSilentHillMap@@PAU1@@opt@@YAXPAUTSilentHillMap@@00@Z
// FUNCTION: SHH360 0x82ab7168 ??1ICurrentMap@@UAA@XZ
// FUNCTION: SHH360 0x82ab7220 ?XML_GetName@TSilentHillMapDatabase@@SAPBDXZ
// FUNCTION: SHH360 0x82ab72f0 ??_GTSilentHillMapDatabase@@QAAPAXI@Z
// FUNCTION: SHH360 0x82ab7438 ?Reserve@?$TArray@UTSilentHillMap@@@@QAAXH@Z
// FUNCTION: SHH360 0x82ab7cb8 ?AddAndGet@?$TArray@UTSilentHillMap@@@@QAAAAUTSilentHillMap@@ABU2@@Z
// FUNCTION: SHH360 0x82ab8058 ??$XML_SerializationDelegate@UTSilentHillMap@@@@YAXAAUTSilentHillMap@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82ab8638 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z
// FUNCTION: SHH360 0x82ab8810 ??$Serialize@UTSilentHillMapDatabase@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82ab8918 ??$Serialize@UTSilentHillMapDatabase@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82ab8938 ??$Deserialize@UTSilentHillMapDatabase@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillMapDatabase@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x83196c88 static ??__E__s_IMapCornerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196cf8 static ??__E__s_IMapPositionOffsetScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196d68 static ??__E__s_IMapNotationScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196dd8 static ??__E__s_ICurrentMapScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196e48 static ??__E__s_ISilentHillMapEntryTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196eb8 static ??__E__s_ISilentHillMapManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83196f28 static ??__E__s_ISilentHillTriggerMapScreenScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0570 static ??__F__s_IMapCornerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0580 static ??__F__s_IMapPositionOffsetScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e0590 static ??__F__s_IMapNotationScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e05a0 static ??__F__s_ICurrentMapScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e05b0 static ??__F__s_ISilentHillMapEntryTriggerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e05c0 static ??__F__s_ISilentHillMapManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832e05d0 static ??__F__s_ISilentHillTriggerMapScreenScriptDef@@YAXXZ
// FUNCTION: SHH360 0x82ab2298 static ValidateName
