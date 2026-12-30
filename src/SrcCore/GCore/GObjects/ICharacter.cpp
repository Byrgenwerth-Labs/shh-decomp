#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdHashString.h>
#else
#include "Slayer/standard/StdHashString.h"
#endif
// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "../IInstancePtr.hpp"
#include "ITeleport.h"
#include "TInstRenderData.h"
#include "StdRTTI.h"
#include "../../GScriptCore/Scripting.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "StdContainerManager.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "CharScriptImplement.h"
#include "TXMLPropertyFormatter.hpp"
#undef GetObject
#include "GO.h"
#include "ICharacterParameters.h"
#include "TMeshInfo.h"
#include "DialogueEngine.h"
#include "CharEventManager.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
struct TReactionGenericTable;
struct TDodgeTable;
struct TTargetConditionBase;
#include "../../../SrcSilentHill/GScript_SilentHill/SHV_ScriptMessage.h"
struct TReactionTable;
struct TRTTI;
struct TCharacterLoadInfo;
struct TCharacterBoneInfo;
#include "Footsteps.h"
#include "StdAssert.h"
// GLOBAL: SHH 0x11a9c928
ICharacterParams ICharacter::m_characterParams;
#include "ICharacterCapsules.h"
#include "CommandManager.h"
#include "ITriggerSequence.h"
#include "AI.h"
#include "TargetFinder.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "ICharacterProfile.h"
#include "../../../SrcSilentHill/GScript_SilentHill/AutoGenCharSeq.h"
#include "IRumbleRecorder.h"
#include "../../GHavokPhysics/HavokRigidBodyApi.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "CharacterInventory.h"
#include "../../GScriptCore/ScriptBind.h"
#include "../ScriptSequenceEditor.h"
#include "ICharacterPhysics.h"
#undef GetClassInfo
#include "IPickup.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokCharacterPhysics.h"
#include "../SequenceUsageTracker.h"
#include "TCinematics.h"
#include "../gameexec.h"
#include "../GameMapManager.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../AIBrain.h"
#include "../AIAttributes.h"
static const TIDString g_idsDefault = TIDStringLiteral("Default");
#include "../../GHavokPhysics/HavokPhantom.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GScriptCore/ScriptTimer.h"
#include "Slayer/standard/StdBitField.h"
#include "IStreamedCinematicManager.h"
#include "GAttackCollision.h"
#include "ScriptFX.h"
#include "GameCharState.h"
#include "ReactionSystem.h"
#include "XMLDataLoader.hpp"
static const char* g_pCharacterTextureSuffix = 0;
#include "DodgeTable.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "GCharGrappling.h"
#include "IProjectileManager.h"
#include "../../GScriptCore/ProjectileMacro.h"
#include "IWeapon.h"
#include "IInteractiveMesh.h"
#include "PC/StdMathMatrix_pc.hpp"
#include "../../GScriptCore/ScriptAPIDefs.h"
#include "../AIAttackMgr.h"
#include "HitLocations.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "../../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "GCoreReal.h"
#ifdef _XBOX
static const char* pTeleportBehaviorDesc[] = { "Sequential", "Random", "Closest to player", "Farthest from player", NULL };
#endif
const char* pWatchDesc[] =
{
	"Standard",
	"Script Variables 1",
	"Script Variables 2",
	"Script Variables 3",
	"Script Variables 4",
	"Script Variables 5",
	"Mesh Data",
	"Health",
	"Lighting",
	"Cinematics",
	"Capsules",
	"Path Nodes",
	"Object States",
	"Bounds",
	"Physics",
	NULL
};
#ifdef _XBOX
static const char* pControllerDesc[] = { "Input Stream 1", "Input Stream 2", "Input Stream 3", "Input Stream 4", "Null", NULL };
#endif
#include "../GCoreTimers.h"
#include "StdPlatformGuard.h"












TVector ICharacter::g_initialCharacterBoundOffset = TVector::ZERO;





template<class T>
struct TDataCache
{
	typedef THashString<const T*, 37> TCache;
	TCache m_cache;

	bool Find(const char* fileName, const T*& res);
	void Add(const char* fileName, const T* res);
	void OnMapUnload();
};
template<class T>
inline bool TDataCache<T>::Find(const char* fileName, const T*& res)
{
	if (m_cache.Find(res, fileName))
		return true;

	res = 0;
	return false;
}
template<class T>
inline void TDataCache<T>::Add(const char* fileName, const T* res)
{
	const T* entry;
	if (!m_cache.Find(entry, fileName))
		m_cache.Insert(fileName, res);
}
template<class T>
inline void TDataCache<T>::OnMapUnload()
{

	TArray<const T*> dPointers;
	m_cache.AccumulateData(dPointers);

	for (unsigned int i = 0, nPointers = dPointers.Length(); i < nPointers; ++i)
	{
		if (!Mem_DataIsInGlobalHeap(dPointers[i]))
			delete dPointers[i];
	}



	m_cache.OnMapUnload();
}

// GLOBAL: SHH 0x11a9c690
TDataCache<TCharacterLoadInfo> g_CharacterLoadInfoCache;
// GLOBAL: SHH 0x11a9c880
TDataCache<TCharacterBoneInfo> g_CharacterBoneInfoCache;




TCharacterLoadInfo::TCharacterLoadInfo() // FUNCTION: SHH 0x10512200 // FUNCTION: SHH360 0x825458f0
{
}

TCharacterLoadInfo::~TCharacterLoadInfo() // FUNCTION: SHH 0x10512280 // FUNCTION: SHH360 0x82545988
{
}

void TCharacterLoadInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10512300 // FUNCTION: SHH360 0x8254e408
{
	f.XML_ChildValue("FootstepRuleFile", m_customFootstepRuleFile);
	f.XML_ChildValueList("EventFile", m_eventFiles);
	f.XML_ChildValueList("CapsuleFile", m_capsuleFiles);
	f.XML_ChildValue("BoneInfoFile", m_customBoneInfoFile);
}

void TCharacterLoadInfo::PreCache() // FUNCTION: SHH 0x10512380 // FUNCTION: SHH360 0x8253a828
{
	if (!m_customFootstepRuleFile.IsEmpty())
	{
		TFileName xmlFile(m_customFootstepRuleFile, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_FOOTSTEP_RULES))
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_FOOTSTEP_RULES, 0);
		else
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_FOOTSTEP_RULES, 0);
	}

	if (!m_customBoneInfoFile.IsEmpty())
	{
		TFileName xmlFile(m_customBoneInfoFile, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
		else
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
	}

	for (int i = 0; i < m_capsuleFiles.Length(); ++i)
	{
		TFileName xmlFile(m_capsuleFiles[i], LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_CAP))
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_CAP, 0);
		else
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_CAP, 0);
	}

	for (int i = 0; i < m_eventFiles.Length(); ++i)
	{
		TFileName xmlFile(m_eventFiles[i], LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
		else
			IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);

		TCharEventManager::PreCache(xmlFile);
	}
}






TCharacterBoneInfo::TCharacterBoneInfo() // FUNCTION: SHH 0x105127b0 // FUNCTION: SHH360 0x825301e0
{
}

TCharacterBoneInfo::~TCharacterBoneInfo() // FUNCTION: SHH 0x10512840 // FUNCTION: SHH360 0x82530240
{
}

void TCharacterBoneInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105128d0 // FUNCTION: SHH360 0x82548118
{
	f.XML_ChildValue("HeadBone", m_headBoneName);
	f.XML_ChildValue("ChestBone", m_chestBoneName);
	f.XML_ChildValue("TargetingBone", m_targetingBone);
	f.XML_ChildValue("RightWeaponAttachment", m_rightWeaponAttachment);
	f.XML_ChildValue("LeftWeaponAttachment", m_leftWeaponAttachment);
}

void TCharacterBoneInfo::PreCache() // FUNCTION: SHH 0x10512950 // FUNCTION: SHH360 0x825302a0
{
}















































































































static bool CheckTeleportOK(ICharacter* pTarget, ICharacter* pTeleporter, const TVector& vTargetDestination) // FUNCTION: SHH 0x105251d0 static CheckTeleportOK // FUNCTION: SHH360 0x82536b58 static CheckTeleportOK
{



	TVector delta = vTargetDestination - pTarget->Mtx_GetPosition();
	delta.y = 0.0f;
	float length = delta.Length();
	if (length == 0.0f)
		return true;

	float mag = length - MMax(pTeleporter->GetPrimaryBoundRadius(), pTarget->GetPrimaryBoundRadius());
	delta *= mag / length;

	TVector base1 = pTarget->Mtx_GetPosition();
	TVector base2 = vTargetDestination;
	float y = MMax(base1.y, base2.y);
	y += 3.0f;
	base1.y = y;
	base2.y = y;

	TCollision coll1, coll2;

	ASSERTMSG((base1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (base1).x, (base1).y, (base1).z, __LINE__, __FILE__));
	ASSERTMSG((base2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (base2).x, (base2).y, (base2).z, __LINE__, __FILE__));

	if (!TGO::TestCollision_CylinderTrace(coll1, base1, base1 + delta, pTeleporter->GetPrimaryBoundRadius(), pTeleporter->GetPrimaryBoundHeight(), 0x6001c, 0, 0) &&
		!TGO::TestCollision_CylinderTrace(coll2, base2, base2 - delta, pTeleporter->GetPrimaryBoundRadius(), pTeleporter->GetPrimaryBoundHeight(), 0x6001c, 0, 0))
	{

		TCollision aTraceResult;
		ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
		if (TGO::TestCollision_LineTrace(aTraceResult, vTargetDestination + TVector(0.0f, 2.0f, 0.0f), vTargetDestination - TVector(0.0f, 48.0f, 0.0f), 0.0f, 0x6001c, 0, 0))
			return true;
	}

	return false;
}


INSTANCE_IMPLEMENT(IModifyCharacter, IEntity) // FUNCTION: SHH 0x10512960 // FUNCTION: SHH 0x10512970 // FUNCTION: SHH 0x10512980 // FUNCTION: SHH 0x10512990 // FUNCTION: SHH 0x105129a0 // FUNCTION: SHH360 0x825302b0 // FUNCTION: SHH360 0x825302c0 // FUNCTION: SHH360 0x825302d0 // FUNCTION: SHH360 0x825302d8 // FUNCTION: SHH360 0x825302e8

IModifyCharacter::IModifyCharacter() // FUNCTION: SHH 0x105129e0 // FUNCTION: SHH360 0x825459e0
{
}


IModifyCharacter::TCharacterModification::TCharacterModification() // FUNCTION: SHH 0x10512a40 // FUNCTION: SHH360 0x82537078
{
	m_bEnable = true;
}

const char* IModifyCharacter::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10512aa0 // FUNCTION: SHH360 0x82530318
{
	return "modifycharacter";
}


void IModifyCharacter::TCharacterModification::SlayEd_QueryDrawInfo(IModifyCharacter* pIModifyCharacter, TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10512ab0 // FUNCTION: SHH360 0x82530328
{
#ifndef _XBOX
	if (m_pCharacter)
	{
		dList.Add(new TInstRenderDataLink(pIModifyCharacter, m_pCharacter, TRGB(0.5f, 0.5f, 0.0f), true, 1.0f, false));
	}
#endif
}
void IModifyCharacter::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10512c10 // FUNCTION: SHH360 0x82530330
{
#ifndef _XBOX
	IEntity::SlayEd_QueryDrawInfo(dList);
	for (unsigned int i = 0; i < m_dModifications.Length(); ++i)
		m_dModifications[i].SlayEd_QueryDrawInfo(this, dList);
#endif
}


void IModifyCharacter::TCharacterModification::Prop_Serialize(TScriptDef* pScriptdef) // FUNCTION: SHH 0x10512c80 // FUNCTION: SHH360 0x8254a7b8
{
	pScriptdef->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("Set this to the character you want to modify. Leave Blank for the Player.")->nSlayEdPropType = 2;
	pScriptdef->Prop_AddIDStr("MeshPart", m_idsPart, 0);
	pScriptdef->Prop_AddBool("Enable", m_bEnable, 0)->SetHelpText("Set to True to turn the part on, False to turn it off.");
}

void IModifyCharacter::Prop_Serialize() // FUNCTION: SHH 0x10512d00 // FUNCTION: SHH360 0x825525b8
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("Character Modifications", m_dModifications, 32, 0, __FILE__, __LINE__)->SetHelpText("Character Modification Entries.")->nSlayEdPropType = 2;
}


bool IModifyCharacter::TCharacterModification::Init() // FUNCTION: SHH 0x10512d70 // FUNCTION: SHH360 0x8253ab80
{
	if (!m_pCharacter)
		m_pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());

	return true;
}
bool IModifyCharacter::Init() // FUNCTION: SHH 0x10512de0 // FUNCTION: SHH360 0x8253abf0
{
	for (unsigned int i = 0; i < m_dModifications.Length(); ++i)
		m_dModifications[i].Init();

	return IObject::Init();
}

void IModifyCharacter::TCharacterModification::Trigger() // FUNCTION: SHH 0x10512e40 // FUNCTION: SHH360 0x82542d80
{
	ICharacterVariationManager* pVariationManager = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());
	if (m_bEnable)
		pVariationManager->TurnPartOn(m_pCharacter, m_idsPart);
	else
		pVariationManager->TurnPartOff(m_pCharacter, m_idsPart);
}

void IModifyCharacter::Trigger() // FUNCTION: SHH 0x10512ee0 // FUNCTION: SHH360 0x82542e30
{
	for (unsigned int i = 0; i < m_dModifications.Length(); ++i)
		m_dModifications[i].Trigger();
}




INSTANCE_IMPLEMENT(ICharacterVariationManager, IObject) // FUNCTION: SHH 0x10512f30 // FUNCTION: SHH 0x10512f40 // FUNCTION: SHH 0x10512f50 // FUNCTION: SHH 0x10512f60 // FUNCTION: SHH 0x10512f70 // FUNCTION: SHH360 0x82530340 // FUNCTION: SHH360 0x82530350 // FUNCTION: SHH360 0x82530360 // FUNCTION: SHH360 0x82530368 // FUNCTION: SHH360 0x82530378




ICharacterVariationManager::ICharacterVariationManager() // FUNCTION: SHH 0x10512fb0 // FUNCTION: SHH360 0x8255b6c8
{
	m_bInited = false;
	managerFlags |= MANAGERFLAG_SINGLETON;
	managerFlags |= 0x800;
}
ICharacterVariationManager::~ICharacterVariationManager() // FUNCTION: SHH 0x10513070 // FUNCTION: SHH360 0x8255b488
{
}

bool ICharacterVariationManager::Init() // FUNCTION: SHH 0x105130f0 // FUNCTION: SHH360 0x825623c0
{
	if (!m_bInited && !InitXML())
		return false;

	return IObject::Init();
}


void ICharacterVariationManager::PreCache() // FUNCTION: SHH 0x10513130 // FUNCTION: SHH360 0x82545b70
{
	TFileName finalFile("gameinfo\\FinalCharacterVariations.xml");
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(finalFile, RESOURCETYPE_BINARY_XML, 0);
		if (!IStandard->base.pIF->pStaticParams->genBinaryXML && !IStandard->base.pIF->pStaticParams->forceGenBinaryXML)
			return;
	}

	TFileName fileName("gameinfo\\CharacterVariations.xml");
	IStandard->base.pIF->pRes->PreCache("CharacterVariations.xml", RESOURCETYPE_XML, 0);

	TArray<TFileName> dSearch;
	TFileName PathFilename("gameinfo\\CharacterVariations\\*.*");
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
	{
		for (int i = 0; i < dSearch.Length(); ++i)
		{
			IStandard->base.pIF->pRes->PreCache(dSearch[i], RESOURCETYPE_XML, 0);
		}
	}
}












bool ICharacterVariationManager::InitXML() // FUNCTION: SHH 0x10513330 // FUNCTION: SHH360 0x82560828
{
	m_bInited = true;
	bool bForceGen = false;
	TFileName fileName("gameinfo\\CharacterVariations.xml");
	TFileName PathFilename("gameinfo\\CharacterVariations\\*.*");
	TFileName finalFile("gameinfo\\FinalCharacterVariation.xmb");


	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		bForceGen = IStandard->base.pIF->pStaticParams->forceGenBinaryXML;
		if (!bForceGen && IStandard->base.pIF->pStaticParams->genBinaryXML)
		{
			unsigned int binTime = 0;
			if (const TStdFileHandle* pFinalFile = StdFile::Open(ReadAccess, finalFile.GetFullFilePath(), false))
			{
				binTime = StdFile::TimeAndDate(pFinalFile);
				StdFile::Close(pFinalFile);
			}
			unsigned int fileTime = 0;
			if (const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fileName.GetFullFilePath(), false))
			{
				fileTime = StdFile::TimeAndDate(fileHandle);
				if (fileTime > binTime)
					bForceGen = true;
				StdFile::Close(fileHandle);
			}


			if (!bForceGen)
			{
				TArray<TFileName> dSearch;
				if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
				{
					for (int i = 0; !bForceGen && i < dSearch.Length(); i++)
					{
						const TStdFileHandle* pSearchFile = StdFile::Open(ReadAccess, dSearch[i].GetFullFilePath(), false);
						if (pSearchFile)
						{
							fileTime = StdFile::TimeAndDate(pSearchFile);
							if (fileTime > binTime)
								bForceGen = true;
							StdFile::Close(pSearchFile);
						}
					}
				}
			}
		}
		if (!bForceGen && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
		{
			if (!TXMLDataLoader::XML_Deserialize("CharacterList", m_XML, finalFile, true))
			{
				Warning((TWarningCategory)7, TString("CharacterVariationManager: Parse failed for %s file", finalFile));
			}
			return true;
		}
	}
	if (!TXMLDataLoader::XML_Deserialize("CharacterList", m_XML, fileName, false))
	{
		Warning((TWarningCategory)7, "Parse failed for CharacterVariations.xml file");
	}







	TArray<TFileName> dSearch;

	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
	{


		for (int i = 0; i < dSearch.Length(); i++)
		{

			if (!TXMLDataLoader::XML_Deserialize("CharacterList", m_XML, dSearch[i], false))
			{
				Warning((TWarningCategory)7, TString("CharacterVariationManager: Parse failed for %s file", dSearch[i]));
			}
		}
	}




	if (bForceGen)
		TXMLDataLoader::XML_SerializeBinary(m_XML, finalFile);
	return true;
}
void ICharacterVariationManager::SlayEd_SetVariation(ICharacter* pChar, TInstRenderDataMesh* pMesh, TIDString) // FUNCTION: SHH 0x105139d0 // FUNCTION: SHH360 0x825303a8
{
}



void ICharacterVariationManager::GetVariationNamesForCharacter(ICharacter* pChar, TArray<TIDString>& dVariatonNames) // FUNCTION: SHH 0x105139f0 // FUNCTION: SHH360 0x82560d78
{
	if (!m_bInited && !InitXML())
		return;
	if (!pChar || !pChar->pBaseInformation)
		return;

	TIDString name = TIDStringLiteral(pChar->pBaseInformation->m_ScriptName);
	dVariatonNames.Clear();
	for (unsigned int i = 0, num = m_XML.m_dCharacter.Length(); i < num; ++i)
	{
		TXML::TCharacter& charVar = m_XML.m_dCharacter.At(i);
		if (charVar.m_idsCharacterName == name)
		{
			for (unsigned int j = 0, numj = charVar.m_dVariation.Length(); j < numj; ++j)
				dVariatonNames.Add(charVar.m_dVariation.At(j).m_idsVariationName);
			return;
		}
	}
	dVariatonNames.Add(g_idsDefault);
}




bool ICharacterVariationManager::InitCharacterVariation(ICharacter* pChar) // FUNCTION: SHH 0x10513bc0 // FUNCTION: SHH360 0x82560f08
{
	if (!m_bInited)
		if (!InitXML())
			return false;

	TIDString name = TIDStringLiteral(pChar->pBaseInformation->m_ScriptName);
	return m_XML.InitCharacterVariation(pChar, name);
}

bool ICharacterVariationManager::TXML::InitCharacterVariation(ICharacter* pChar, TIDString name) // FUNCTION: SHH 0x10513c70 // FUNCTION: SHH360 0x8255ab18
{
	for (unsigned int i = 0, nCharacters = m_dCharacter.Length(); i < nCharacters; i++)
	{
		ICharacterVariationManager::TXML::TCharacter& character = m_dCharacter[i];
		if (name == character.m_idsCharacterName)
		{
			if (!character.m_meshNames.Contains(pChar->m_pMesh->GetNameID()))
				character.CreateLodNames(pChar);
			character.InitCharacterVariation(pChar);
			return true;
		}
	}
	return false;
}

void ICharacterVariationManager::TXML::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10513dd0 // FUNCTION: SHH360 0x8255f390
{
	f.XML_ElementList("Character", m_dCharacter, INT_MAX);
	f.XML_ElementList("CharacterBoneMap", m_dBoneMap, INT_MAX);
	f.XML_Element("IKTuningParameters", m_IK_TuningParams, 0, "id");
}

bool ICharacterVariationManager::TXML::TCharacter::InitCharacterVariation(ICharacter* pChar) // FUNCTION: SHH 0x10513e50 // FUNCTION: SHH360 0x82545dc8
{


	pChar->m_pCharacterVarition = this;

	m_sharedVariation.InitCharacterVariation(pChar);

	for (unsigned int i = 0, nVariations = m_dVariation.Length(); i < nVariations; i++) {
		ICharacterVariationManager::TXML::TCharacter::TVariation& variation = m_dVariation[i];
		if (pChar->m_idsVariationName == variation.m_idsVariationName) {
			variation.InitCharacterVariation(pChar);
			return true;
		}
	}
	return false;
}

void ICharacterVariationManager::TXML::TCharacter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10513ef0 // FUNCTION: SHH360 0x8255e6c8
{
	f.XML_Attr("Name", m_idsCharacterName);
	f.XML_Element("SharedCharacterVariation", m_sharedVariation, 0, "id");
	f.XML_ElementList("CharacterVariation", m_dVariation, INT_MAX);
	f.XML_ElementList("CharacterBoneMap", m_dBoneMap, INT_MAX);
	f.XML_ElementList("IKTuningParameters", m_IK_TuningParams, INT_MAX);
}



void ICharacterVariationManager::TXML::TCharacter::CreateLodNames(ICharacter* pChar) // FUNCTION: SHH 0x10513fa0 // FUNCTION: SHH360 0x8255a048
{
	m_meshNames.Add(pChar->m_pMesh->GetNameID());
	for (unsigned short i = 0, numi = pChar->m_pMesh->m_pModel->GetNumMeshes(); i < numi; ++i)
	{
		TRndMeshStatic* pRndMesh = 0;
		pRndMesh = pChar->m_pMesh->m_pModel->GetMesh(i);
		if (pRndMesh)
		{
			const char* pName = pRndMesh->GetName();
			TString name(pName);
			int place = name.InStr("_LOD");
#ifdef _XBOX
			if (place == -1)
			{
				TLod& lod = m_dCharacterParts.AddAndGet(TLod());
				lod.m_idsMeshPartName = TIDStringLiteral(pName);
				lod.m_dMeshPartLodNames.Add(lod.m_idsMeshPartName);
			}
			else
			{
				name.SetLength(place);
				TIDString idsName(name);
				bool bFound = false;
				for (unsigned int j = 0, numj = m_dCharacterParts.Length(); !bFound && j < numj; ++j)
				{
					if (idsName == m_dCharacterParts[j].m_idsMeshPartName)
					{
						bFound = true;
						m_dCharacterParts[j].m_dMeshPartLodNames.Add(TIDStringLiteral(pName));
					}
				}
				if (!bFound)
				{
					TLod& lod = m_dCharacterParts.AddAndGet(TLod());
					lod.m_idsMeshPartName = idsName;
					lod.m_dMeshPartLodNames.Add(TIDStringLiteral(pName));
				}
			}
#else
			if (place == -1) place = name.InStr("LOD");
			if (place == -1)
			{
				TIDString idsName(pName);
				bool bFound = false;
				for (unsigned int j = 0, numj = m_dCharacterParts.Length(); !bFound && j < numj; j++)
					if (idsName == m_dCharacterParts[j].m_idsMeshPartName) bFound = true;
				if (!bFound)
				{
					TLod& lod = m_dCharacterParts.AddAndGet(TLod());
					lod.m_idsMeshPartName = TIDString(idsName);
					lod.m_dMeshPartLodNames.Add(lod.m_idsMeshPartName);
				}
			}
			else
			{
				name.SetLength(place);
				TIDString idsName(name.GetBufPtr());
				bool bFound = false;
				for (unsigned int j = 0, numj = m_dCharacterParts.Length(); !bFound && j < numj; j++)
					if (idsName == m_dCharacterParts[j].m_idsMeshPartName) { bFound = true; TIDString idsLodName(pName); m_dCharacterParts[j].m_dMeshPartLodNames.Add(idsLodName); }
				if (!bFound)
				{
					TLod& lod = m_dCharacterParts.AddAndGet(TLod());
					lod.m_idsMeshPartName = idsName;
					TIDString idsLodName(pName); lod.m_dMeshPartLodNames.Add(idsLodName);
				}
			}
#endif
		}
	}
}

bool ICharacterVariationManager::PartExists(ICharacter* pChar, TIDString idsMeshPartName) // FUNCTION: SHH 0x105145a0 // FUNCTION: SHH360 0x8253ad18
{
	if (!pChar->m_pCharacterVarition)
		return false;

	for (unsigned int i = 0, count = pChar->m_pCharacterVarition->m_dCharacterParts.Length(); i < count; i++)
	{
		ICharacterVariationManager::TXML::TCharacter::TLod& lod = pChar->m_pCharacterVarition->m_dCharacterParts[i];
		if (lod.m_idsMeshPartName == idsMeshPartName)
			return true;
	}

	return false;
}

void ICharacterVariationManager::GetPartList(ICharacter* pChar, TArray<TIDString>& dPartList) // FUNCTION: SHH 0x10514700 // FUNCTION: SHH360 0x8254a858
{
	if (!pChar->m_pCharacterVarition)
		return;

	for (unsigned int i = 0, count = pChar->m_pCharacterVarition->m_dCharacterParts.Length(); i < count; i++)
	{
		ICharacterVariationManager::TXML::TCharacter::TLod& lod = pChar->m_pCharacterVarition->m_dCharacterParts[i];
		dPartList.Add(lod.m_idsMeshPartName);
	}
}


void ICharacterVariationManager::GetPartList(TIDString idsCharName, TArray<TIDString>& dPartList) // FUNCTION: SHH 0x10514780 // FUNCTION: SHH360 0x8254a920
{
	for (unsigned int i = 0, numi = m_XML.m_dCharacter.Length(); i < numi; ++i)
	{
		TXML::TCharacter& Character = m_XML.m_dCharacter.At(i);
		if (Character.m_idsCharacterName == idsCharName)
		{
			for (unsigned int j = 0, numj = Character.m_dCharacterParts.Length(); j < numj; ++j)
			{
				TXML::TCharacter::TLod& lod = Character.m_dCharacterParts.At(j);
				dPartList.Add(lod.m_idsMeshPartName);
			}
			return;
		}
	}
}

bool ICharacterVariationManager::IsPartOn(ICharacter* pChar, TIDString idsMeshPartName) // FUNCTION: SHH 0x105148f0 // FUNCTION: SHH360 0x8253ae38
{
	if (!pChar->m_pCharacterVarition)
		return false;

	for (unsigned int j = 0, numj = pChar->m_pCharacterVarition->m_dCharacterParts.Length(); j < numj; ++j)
	{
		TXML::TCharacter::TLod& lod = pChar->m_pCharacterVarition->m_dCharacterParts[j];
		if (lod.m_idsMeshPartName == idsMeshPartName)
		{
			for (unsigned int k = 0, numk = lod.m_dMeshPartLodNames.Length(); k < numk; ++k)
			{
				unsigned short index;
				if (pChar->m_pMesh->m_pModel->GetMesh(lod.m_dMeshPartLodNames[k], index))
				{
					TRndMeshStatic* pRndMesh = pChar->m_pMesh->m_pModel->GetMesh(index);
					if (pRndMesh && !pRndMesh->IsGhosted())
						return true;
				}
			}
		}
	}
	return false;
}


void ICharacterVariationManager::TurnPartOn(ICharacter* pChar, TIDString idsMeshPartName) // FUNCTION: SHH 0x10514b20 // FUNCTION: SHH360 0x8253b160
{
	if (!pChar->m_pCharacterVarition)
		return;

	for (unsigned int j = 0, numj = pChar->m_pCharacterVarition->m_dCharacterParts.Length(); j < numj; ++j)
	{
		TXML::TCharacter::TLod& lod = pChar->m_pCharacterVarition->m_dCharacterParts[j];
		if (lod.m_idsMeshPartName == idsMeshPartName)
		{
			for (unsigned int k = 0, numk = lod.m_dMeshPartLodNames.Length(); k < numk; ++k)
			{
				unsigned short index;
				if (pChar->m_pMesh->m_pModel->GetMesh(lod.m_dMeshPartLodNames[k], index))
				{
					TRndMeshStatic* pRndMesh = pChar->m_pMesh->m_pModel->GetMesh(index);
					if (pRndMesh)
						pRndMesh->ClearGhostingStateFlag();
				}
			}
		}
	}
}


void ICharacterVariationManager::TurnPartOff(ICharacter* pChar, TIDString idsMeshPartName) // FUNCTION: SHH 0x10514d20 // FUNCTION: SHH360 0x8253b480
{
	if (!pChar->m_pCharacterVarition)
		return;

	for (unsigned int j = 0, numj = pChar->m_pCharacterVarition->m_dCharacterParts.Length(); j < numj; ++j)
	{
		TXML::TCharacter::TLod& lod = pChar->m_pCharacterVarition->m_dCharacterParts[j];
		if (lod.m_idsMeshPartName == idsMeshPartName)
		{
			for (unsigned int k = 0, numk = lod.m_dMeshPartLodNames.Length(); k < numk; ++k)
			{
				unsigned short index;
				if (pChar->m_pMesh->m_pModel->GetMesh(lod.m_dMeshPartLodNames[k], index))
				{
					TRndMeshStatic* pRndMesh = pChar->m_pMesh->m_pModel->GetMesh(index);
					if (pRndMesh)
						pRndMesh->SetGhostingStateFlag();
				}
			}
		}
	}
}

bool ICharacterVariationManager::TXML::TCharacter::TVariation::InitCharacterVariation(ICharacter* pChar) // FUNCTION: SHH 0x10514f20 // FUNCTION: SHH360 0x82542ee0
{
	ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());

	for (unsigned int i = 0, num = m_dTurnPartOff.Length(); i < num; ++i)
		pCharVarMan->TurnPartOff(pChar, m_dTurnPartOff[i]);

	for (unsigned int i = 0, num = m_dTurnPartOn.Length(); i < num; ++i)
		pCharVarMan->TurnPartOn(pChar, m_dTurnPartOn[i]);

	for (unsigned int i = 0, num = m_dRandomPartOnOff.Length(); i < num; ++i)
	{
		if (TGO::Rand(1.0f) > 0.5)
			pCharVarMan->TurnPartOff(pChar, m_dRandomPartOnOff[i]);
		else
			pCharVarMan->TurnPartOn(pChar, m_dRandomPartOnOff[i]);
	}

	for (unsigned int i = 0, num = m_dRandomPickPartOff.Length(); i < num; ++i)
		m_dRandomPickPartOff[i].InitCharacterVariation(pChar);

	for (unsigned int i = 0, num = m_dRandomPickPartOn.Length(); i < num; ++i)
		m_dRandomPickPartOn[i].InitCharacterVariation(pChar);

	for (unsigned int i = 0, num = m_dIfPartOff.Length(); i < num; ++i)
		m_dIfPartOff[i].InitCharacterVariation(pChar);

	for (unsigned int i = 0, num = m_dIfPartOn.Length(); i < num; ++i)
		m_dIfPartOn[i].InitCharacterVariation(pChar);

	return true;
}







void ICharacterVariationManager::TXML::TCharacter::TVariation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105151f0 // FUNCTION: SHH360 0x8255d380
{
	f.XML_Attr("Name", m_idsVariationName);
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
	f.XML_ChildValueList("RandomPartOnOff", m_dRandomPartOnOff);
	f.XML_ElementList("RandomPickPartOff", m_dRandomPickPartOff, INT_MAX);
	f.XML_ElementList("RandomPickPartOn", m_dRandomPickPartOn, INT_MAX);
	f.XML_ElementList("IfPartOff", m_dIfPartOff, INT_MAX);
	f.XML_ElementList("IfPartOn", m_dIfPartOn, INT_MAX);
}

bool ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn::InitCharacterVariation(ICharacter* pChar) // FUNCTION: SHH 0x105152c0 // FUNCTION: SHH360 0x8253b7a0
{
	if (m_dTurnPartOn.IsEmpty())
		return true;

	int pick = TGO::RandInt(m_dTurnPartOn.Length());

	ICharacterVariationManager* pManager = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());

	for (unsigned int i = 0, nParts = m_dTurnPartOn.Length(); i < nParts; i++)
	{
		if (pick == i)
			pManager->TurnPartOn(pChar, m_dTurnPartOn[i]);
		else
			pManager->TurnPartOff(pChar, m_dTurnPartOn[i]);
	}
	return true;
}

void ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105153b0 // FUNCTION: SHH360 0x8254e490
{
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
}
bool ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff::InitCharacterVariation(ICharacter* pChar) // FUNCTION: SHH 0x105153e0 // FUNCTION: SHH360 0x8253b888
{
	if (m_dTurnPartOff.IsEmpty())
		return true;

	int pick = TGO::RandInt(m_dTurnPartOff.Length());

	ICharacterVariationManager* pManager = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());

	for (unsigned int i = 0, nParts = m_dTurnPartOff.Length(); i < nParts; i++)
	{
		if (pick == i)
			pManager->TurnPartOff(pChar, m_dTurnPartOff[i]);
		else
			pManager->TurnPartOn(pChar, m_dTurnPartOff[i]);
	}
	return true;
}

void ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105154d0 // FUNCTION: SHH360 0x8254e4a8
{
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
}


bool ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn::InitCharacterVariation(ICharacter* pChar) // FUNCTION: SHH 0x10515500 // FUNCTION: SHH360 0x8253b970
{
	if (m_name.IsEmpty())
		return false;

	ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());

	if (pCharVarMan->IsPartOn(pChar, m_name))
	{
		for (unsigned int i = 0, num = m_dTurnPartOff.Length(); i < num; ++i)
			pCharVarMan->TurnPartOff(pChar, m_dTurnPartOff[i]);

		for (unsigned int i = 0, num = m_dTurnPartOn.Length(); i < num; ++i)
			pCharVarMan->TurnPartOn(pChar, m_dTurnPartOn[i]);

		for (unsigned int i = 0, num = m_dRandomPartOnOff.Length(); i < num; ++i)
		{
			if (TGO::Rand(1.0f) > 0.5)
				pCharVarMan->TurnPartOn(pChar, m_dRandomPartOnOff[i]);
			else
				pCharVarMan->TurnPartOff(pChar, m_dRandomPartOnOff[i]);
		}

		for (unsigned int i = 0, num = m_dRandomPickPartOff.Length(); i < num; ++i)
			m_dRandomPickPartOff[i].InitCharacterVariation(pChar);

		for (unsigned int i = 0, num = m_dRandomPickPartOn.Length(); i < num; ++i)
			m_dRandomPickPartOn[i].InitCharacterVariation(pChar);

		for (unsigned int i = 0, num = m_dIfPartOff.Length(); i < num; ++i)
			m_dIfPartOff[i].InitCharacterVariation(pChar);

		for (unsigned int i = 0, num = m_dIfPartOn.Length(); i < num; ++i)
			m_dIfPartOn[i].InitCharacterVariation(pChar);
	}

	return true;
}






void ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10515830 // FUNCTION: SHH360 0x8255a4b8
{
	f.XML_Attr("Name", m_name);
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
	f.XML_ChildValueList("RandomPartOnOff", m_dRandomPartOnOff);
	f.XML_ElementList("RandomPickPartOff", m_dRandomPickPartOff, INT_MAX);
	f.XML_ElementList("RandomPickPartOn", m_dRandomPickPartOn, INT_MAX);
	f.XML_ElementList("IfPartOff", m_dIfPartOff, INT_MAX);
	f.XML_ElementList("IfPartOn", m_dIfPartOn, INT_MAX);
}


bool ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff::InitCharacterVariation(ICharacter* pChar) // FUNCTION: SHH 0x10515900 // FUNCTION: SHH360 0x8253be40
{
	ICharacterVariationManager* pCharVarMan = static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton());

	if (!pCharVarMan->IsPartOn(pChar, m_name))
	{
		for (unsigned int i = 0, num = m_dTurnPartOff.Length(); i < num; ++i)
			pCharVarMan->TurnPartOff(pChar, m_dTurnPartOff[i]);

		for (unsigned int i = 0, num = m_dTurnPartOn.Length(); i < num; ++i)
			pCharVarMan->TurnPartOn(pChar, m_dTurnPartOn[i]);

		for (unsigned int i = 0, num = m_dRandomPartOnOff.Length(); i < num; ++i)
		{
			if (TGO::Rand(1.0f) > 0.5)
				pCharVarMan->TurnPartOn(pChar, m_dRandomPartOnOff[i]);
			else
				pCharVarMan->TurnPartOff(pChar, m_dRandomPartOnOff[i]);
		}

		for (unsigned int i = 0, num = m_dRandomPickPartOff.Length(); i < num; ++i)
			m_dRandomPickPartOff[i].InitCharacterVariation(pChar);

		for (unsigned int i = 0, num = m_dRandomPickPartOn.Length(); i < num; ++i)
			m_dRandomPickPartOn[i].InitCharacterVariation(pChar);

		for (unsigned int i = 0, num = m_dIfPartOff.Length(); i < num; ++i)
			m_dIfPartOff[i].InitCharacterVariation(pChar);

		for (unsigned int i = 0, num = m_dIfPartOn.Length(); i < num; ++i)
			m_dIfPartOn[i].InitCharacterVariation(pChar);
	}

	return true;
}






void ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10515c00 // FUNCTION: SHH360 0x8255c148
{
	f.XML_Attr("Name", m_name);
	f.XML_ChildValueList("TurnPartOn", m_dTurnPartOn);
	f.XML_ChildValueList("TurnPartOff", m_dTurnPartOff);
	f.XML_ChildValueList("RandomPartOnOff", m_dRandomPartOnOff);
	f.XML_ElementList("RandomPickPartOff", m_dRandomPickPartOff, INT_MAX);
	f.XML_ElementList("RandomPickPartOn", m_dRandomPickPartOn, INT_MAX);
	f.XML_ElementList("IfPartOff", m_dIfPartOff, INT_MAX);
	f.XML_ElementList("IfPartOn", m_dIfPartOn, INT_MAX);
}


void ICharacterVariationManager::GetMappedBoneName(TIDString& idsMappedBoneName, TIDString idsScriptName, TIDString idsGenericName) // FUNCTION: SHH 0x10515cd0 // FUNCTION: SHH360 0x82560f98
{
	static TIDString idsError1 = TIDStringLiteral("CharacterVariationXMLnotLoaded");
	static TIDString idsError2 = TIDStringLiteral("BoneNotLocated");
	idsMappedBoneName = idsError1;
	if (!m_bInited && !InitXML())
		return;

	for (unsigned int i = 0, num = m_XML.m_dCharacter.Length(); i < num; ++i)
	{
		TXML::TCharacter& character = m_XML.m_dCharacter[i];
		if (character.m_idsCharacterName == idsScriptName)
		{
			for (unsigned int j = 0; j < (unsigned int)character.m_dBoneMap.Length(); ++j)
			{
				TXML::TBoneMap& boneMap = character.m_dBoneMap[j];
				if (boneMap.m_idsGenericBoneName == idsGenericName)
				{
					idsMappedBoneName = boneMap.m_idsCharacterBoneName;
					return;
				}
			}
		}
	}

	for (unsigned int i = 0; i < (unsigned int)m_XML.m_dBoneMap.Length(); ++i)
	{
		TXML::TBoneMap& boneMap = m_XML.m_dBoneMap[i];
		if (boneMap.m_idsGenericBoneName == idsGenericName)
		{
			idsMappedBoneName = boneMap.m_idsCharacterBoneName;
			return;
		}
	}

	Log(TString("ERROR: Global bone mappings from generic bone %s missing from the character %s in CharacterVariations.xml", idsGenericName.ToCharPtr(), idsScriptName.ToCharPtr()));
	idsMappedBoneName = idsError2;
	return;
}





void ICharacterVariationManager::GetIKTuningParameters(ICharacterVariationManager::TXML::TIKTuningParameters& IKParams, TIDString idsScriptName) // FUNCTION: SHH 0x10516160 // FUNCTION: SHH360 0x82561360
{
	if (!m_bInited && !InitXML())
	{
		IKParams = m_XML.m_IK_TuningParams;
		return;
	}
	for (unsigned int i = 0, num = m_XML.m_dCharacter.Length(); i < num; ++i)
	{
		TXML::TCharacter& charVar = m_XML.m_dCharacter.At(i);
		if (charVar.m_idsCharacterName == idsScriptName && charVar.m_IK_TuningParams.Length())
		{
			IKParams = charVar.m_IK_TuningParams[0];
			return;
		}
	}
	IKParams = m_XML.m_IK_TuningParams;
	return;
}







void ICharacterVariationManager::TXML::TIKTuningParameters::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10516310 // FUNCTION: SHH360 0x8254e4c0
{
	f.XML_Attr("toeBoneScalar", m_toeBoneScalar);
	f.XML_Attr("invertKneeRtVector", m_KneeTmInvertRtVec);
	f.XML_Attr("minAnkleHeightMS", m_minAnkleHeightMS);
	f.XML_Attr("maxAnkleHeightMS", m_maxAnkleHeightMS);
	f.XML_Attr("footPlantedAnkleHeightMS", m_footPlantedAnkleHeightMS);
	f.XML_Attr("footRaisedAnkleHeightMS", m_footRaisedAnkleHeightMS);
	f.XML_Attr("MinKneeAngle", m_MinKneeAngle);
	f.XML_Attr("MaxKneeAngle", m_MaxKneeAngle);
	f.XML_Attr("raycastDistanceUp", m_raycastDistanceUp);
	f.XML_Attr("raycastDistanceDown", m_raycastDistanceDown);
	f.XML_Attr("groundDescendingGain", m_groundDescendingGain);
	f.XML_Attr("groundAscendingGain", m_groundAscendingGain);
	f.XML_Attr("footPlantedGain", m_footPlantedGain);
	f.XML_Attr("footRaisedGain", m_footRaisedGain);
	f.XML_Attr("onOffGain", m_onOffGain);
	f.XML_Attr("footPlacementOn", m_footPlacementOn);
}





















ICharacterVariationManager::TXML::TIKTuningParameters::TIKTuningParameters() // FUNCTION: SHH 0x10516460 // FUNCTION: SHH360 0x825303d8
	: m_toeBoneScalar(0.75f), m_KneeTmInvertRtVec(true), m_minAnkleHeightMS(-15.748f), m_maxAnkleHeightMS(47.2f),
	  m_footPlantedAnkleHeightMS(4.72f), m_footRaisedAnkleHeightMS(27.559f), m_MaxKneeAngle(180.0f), m_MinKneeAngle(0.0f),
	  m_raycastDistanceUp(20.0f), m_raycastDistanceDown(20.0f), m_groundAscendingGain(0.5f), m_groundDescendingGain(0.5f),
	  m_footPlantedGain(0.6f), m_footRaisedGain(0.3f), m_onOffGain(0.2f), m_footPlacementOn(true)
{
}

void ICharacterVariationManager::TXML::TBoneMap::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10516560 // FUNCTION: SHH360 0x8254e638
{
	f.XML_Attr("GenericName", lowercase);
	if (f.XML_IsReading())
	{
		lowercase.ToLower();
		m_idsGenericBoneName = TIDString(lowercase.GetBufPtr());
	}
	f.XML_Attr("CharacterName", m_idsCharacterBoneName);
}






INSTANCE_IMPLEMENT(ICharacter, IEntity) // FUNCTION: SHH 0x10516630 // FUNCTION: SHH 0x10516640 // FUNCTION: SHH 0x10516650 // FUNCTION: SHH 0x10516660 // FUNCTION: SHH 0x10516670 // FUNCTION: SHH360 0x82530488 // FUNCTION: SHH360 0x82530498 // FUNCTION: SHH360 0x825304a8 // FUNCTION: SHH360 0x825304b0 // FUNCTION: SHH360 0x825304c0



const char* ICharacter::ClassName() // FUNCTION: SHH 0x105166b0 // FUNCTION: SHH360 0x825304f0
{
	return m_script->GetScriptName();
}



float ICharacter::GetDefaultHeight() // FUNCTION: SHH 0x105166e0 // FUNCTION: SHH360 0x82530508
{
	return pBaseInformation ? (float)pBaseInformation->m_characterBoundDefaultHeight : 0.0f;
}

float ICharacter::GetDefaultRadius() // FUNCTION: SHH 0x10516720 // FUNCTION: SHH360 0x82530540
{
	return pBaseInformation ? (float)pBaseInformation->m_characterBoundDefaultRadius : 0.0f;
}





























































ICharacter::ICharacter() // FUNCTION: SHH 0x10516760 // FUNCTION: SHH360 0x82552618
	: m_pAttachedPhantom(0),
	  m_pTextureSuffixOverride(0),
	  m_animationTranslationLastApplied(0.0f, 0.0f, 0.0f),
	  m_targetScale(1.0f),
	  m_timeToTargetScale(0.0f),
	  m_UseCharacterCapsules(true),
	  m_UseHiResShadows(false),
	  m_templateForCharacterManager(false),
	  m_worldCollisionRep(0),
	  m_excludeCombatAnims(false),
	  m_firstFixedTickPassTimeElapse(0.0f),
	  m_bFallingDeath(false),
	  m_AllowPhysicsControllerToDelete(true),
	  m_DeletePhysicsController(false),
	  m_PrevPhysicsControl(0),
	  m_bTickDisabledViaCinematics(false),
	  m_canBeATarget(true),
	  m_bStrickToGround(false),
	  m_characterPhantomRadius(0.0f),
	  m_combatBoundFilter(PHYSICS_CLASS_COMBATBOUND),
	  m_characterBoundsFilter(PHYSICS_CLASS_AI),
	  m_objectBoundsFilter(PHYSICS_CLASS_DYNAMICBOUND),
	  m_characterBoundType(BOUND_TYPE_CAPSULE),
	  m_combatBoundType(BOUND_TYPE_INVALID),
	  m_characterBoundHandle(-1),
	  m_characterBoundSecondaryHandle(-1),
	  m_bUsingSecondaryCharacterHandle(false),
	  m_combatBoundHandle(-1),
	  m_combatBoundSecondaryHandle(-1),
	  m_fPrimaryBoundRadius(10.0f),
	  m_fPrimaryBoundHeight(69.0f),
	  m_bUsingSecondaryCombatHandle(false),
	  m_bCombatBoundEnabled(true),
	  m_bOverridePrimaryBoundRadius(false),
	  m_primaryBoundHeight(0.0f),
	  m_lastReactionPowerLevel(1),
	  m_onSceneGeometryLastFrame(false),
	  m_DistanceToGround(0.0f),
	  m_applyAutoMinTween(true),
	  m_hackInitialized(false),
	  m_bUpdateProspects(true),
	  m_hitScriptTarget(0),
	  m_weaponTarget(0.0f, 0.0f, 0.0f),
	  m_animateHeadMaxCamDist(800.0f),
	  m_idTargetingBone(-1),
	  m_pLoadInfo(0),
	  m_pBoneInfo(0),
	  m_pFootstepManager(0),
	  m_pLastInteractiveMesh(0),
	  m_pInteractiveMesh(0),
	  m_bScriptOverride(false),
	  m_growingBoundSet(-1),
	  m_growingBound(-1),
	  m_growingBoundTimer(0.0f),
	  m_growingBoundTime(0.0f),
	  m_notifiedKillerOfDeath(false),
	  m_UnlimitedAmmo(false),
	  m_animTranslationOnlyScalingFactor(1.0f),
	  m_StunCurrentPoints(100.0f),
	  m_StunMaxPoints(100.0f),
	  m_StunRegenRate(10.0f),
	  m_StunBlockDamagePercent(0.25f),
	  m_StunDamageMultiplier(1.0f)
{
	m_bDrawDebugLines = false;
	m_script = 0;

	m_unconvertedMomentumVector.Zero();
	m_unconvertedMomentumBlockValue = 0.0f;
	m_unconvertedMomentumAttackerMatrix.Identity();
	m_timerGroup = 3;

	m_bInitialCapsuleDefensiveEnabled = false;
	m_profile = new TCharacterProfile(this);

	m_bCinematicApplySpeedScale = true;
	m_deathCountdown = 0.0f;
	m_delayDestroy = 0.0f;
	m_fadeTime = 1.2f;
	m_timeSinceDeathInitiated = 0.0f;

	m_lastHitBy = 0;
	m_lastGuyIHit = 0;
	m_bHitByFallingBody = false;
	m_bReactionsInCinematics = true;

	m_lastDieDialogThread = 0;
	m_lowHealthLevel = 0.0f;
	m_fCriticalHealth = 100.0f;

	m_bCinematicDeath = false;
	m_bInvincible = false;
	m_initialHealthPercent = 1.0f;

	m_elapsedSinceTick = 0.0f;
	m_minTween = 0;

	m_bIgnoreCharacterCollisions = false;
	m_openLevel = 1;

	m_pTriggerSequence = 0;
	m_PhysicsOffset.Zero();
	m_idleOffsetPositionTarget.Zero();
	m_idleOffsetPositionCurrent.Zero();
	m_parentMovement.Zero();

	for (int i = 0; i < 4; ++i)
	{
		m_scriptInterpCurrent[i] = 1.0f;
		m_scriptInterpTarget[i] = 1.0f;
		m_scriptInterpDelta[i] = 0.0f;
	}
	pBaseInformation = 0;

	m_bSerializedData = false;
	m_renderOffsetIntendedPosition.Zero();
	m_renderOffsetPosition.Zero();

	m_pMesh = new TGMAnimMeshAHO;
	m_meshSpec.m_file.SetPath("Chars");

	m_pInventory = 0;
	m_nTickZeroTranslation = 0;

	m_intendedFacingDir.Zero();
	m_floorNormal.Set(0.0f, 1.0f, 0.0f);
	m_lowresMesh = false;
	m_MeshIdentifier = 0;
	m_TextureIndexStart = 0;
	m_TextureIndexTrigger = 0;

	m_renderClassify = 2;
	managerFlags |= MANAGERFLAG_UNK8 | 0x80000;
	managerFlags |= MANAGERFLAG_UNK100;
	managerFlags |= MANAGERFLAG_UNK40;
	managerFlags |= MANAGERFLAG_UNK80;
	managerFlags |= 0x40000;
	managerFlags |= 0x800000;
	managerFlags |= 0x1000000;
	managerSortOrder = 1;
	m_debugInputMode = false;
	m_triggerFlags |= 0x2;
	m_pTriggerWhenHit = 0;
	m_pTriggerWhenDying = 0;
	m_pTriggerWhenDyingFromPlayer = 0;
	m_pTriggerWhenNoHealth = 0;
	m_pTriggerWhenStunned = 0;
	pScriptData = 0;
	pState = 0;
	pCapsules = 0;
	m_pPhysicsControl = 0;
	m_physicsControlDone = false;
	m_enabledEnvironCollisions = true;
	m_enabledCharacterCollisions = true;
	initialized = false;
#ifdef _XBOX
	inputId = INPUT_STREAM_INVALID;
#else
	inputId = INPUT_STREAM_COUNT;
#endif
	ai = 0;
	m_bAIEnabledDuringCutscenes = false;

	m_lastReaction = 0;
	Ghost();

	m_disallowNearFade = false;
	m_unconvertedMomentumVector.Zero();
	m_unconvertedMomentumBlockValue = 0.0f;
	m_unconvertedMomentumAttacker = 0;

	pCapsules = 0;
	m_health.max = 0.0f;
	m_health.current = 0.0f;

	m_soundHandle = 0;
	m_timeSinceLastUpdate = 0.0f;

	m_friction = 1.0f;
	m_linearDamping = 0.0f;
	m_bFrictionSnap = true;
	m_antiHoming = 0.0f;

	m_bExternalCineControlled = false;
	m_bExternalCineControlledOnSpline = false;
	m_SpeakerTag = "NPC";

	m_chestBoneIndex = -1;
	m_setAttackPowerLevel = 0;
	m_setAttackRankFlags = 0;
	m_shiftAttackPowerLevel = 0;
	m_shiftDefensePowerLevel = 0;
	m_shiftDefenseBlockPowerLevel = 0;
	m_shiftAttackBlockPowerLevel = 0;
	m_storedAttackPowerLevel = 0;

	m_bIsPlayer = false;
	m_aTeleportTargetRelativeData.nTargetID = 0;
	m_nTeleportBehavior = TELEPORT_SEQUENTIAL;
	m_nLastTeleportIx = -1;

	m_fTickDuringStreamedCinematic = true;
	m_buddyCharacterID = 0;

	m_pHordeManager = 0;
	m_bHordeShutdown = false;
	m_nIdleTransitionCountdown = 0;
	m_vRndBoundOffset.Zero();

	if (m_pNavMeshBlocker)
	{
		m_pNavMeshBlocker->UpdateOnce();
		m_pNavMeshBlocker->UpdateOn();
	}
	m_dVariationNames.Add(g_idsDefault);
	m_pCharacterVarition = 0;
}
ICharacter::~ICharacter() // FUNCTION: SHH 0x10517bf0 // FUNCTION: SHH360 0x8254e708
{
	if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);

	TAITools::HandleDeadAI(GetAI(), true);

	if (pCapsules)
		pCapsules->m_pOwner = 0;

	delete m_lastReaction;
	delete m_pInventory;

	m_pAttachedPhantom = 0;
	m_worldCollisionRep = 0;

	if (pScriptData)
	{
		for (int i = 0; i < pScriptData->interact.pDodgeTable.Length(); ++i)
			TDodgeTable::Uncache(pScriptData->interact.pDodgeTable[i], true);
		pScriptData->interact.pDodgeTable.Clear();

		for (int i = 0; i < pScriptData->interact.pReactTable.Length(); ++i)
			TReactionTable::Uncache(pScriptData->interact.pReactTable[i], true);
		pScriptData->interact.pReactTable.Clear();

		for (int i = 0; i < pScriptData->interact.pAttackTable.Length(); ++i)
			TAttackTable::Uncache(pScriptData->interact.pAttackTable[i], true);
		pScriptData->interact.pAttackTable.Clear();

		TReactionTable::Uncache(pScriptData->interact.pGrappleTable, true);
		TReactionTable::Uncache(pScriptData->interact.pBodyTable, true);
	}

	delete pState;
	delete pScriptData;
	delete m_pMesh;
	delete m_pFootstepManager;

	m_pBoneInfo = 0;
	m_pLoadInfo = 0;

	if (DLG.m_charTable)
	{
		delete [] DLG.m_charTable;
		DLG.m_charTable = 0;
	}

	delete m_profile;
	delete m_script;
}





#include "../../../Slayer/StdGlobal/EGlobalPhysicsClasses.h"
#include "../TGCoreInterface.h"
#include "GWatchState.h"

bool ICharacter::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10518400 // FUNCTION: SHH360 0x8254aaa8
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);

	TWatchText text;
	text.color = TColor(255, 255, 255, 255);
	int watchGroup = 0;

	worldOrigin = Mtx_GetWorld().rl + TVector(0.0f, GetPrimaryBoundHeight(), 0.0f);

	if (Disabled())
	{
		text.string = TString("(Disabled/Deleted)");
		dList.Add(text);
	}
	else
	{
	bool bShowDefault = true;
	switch (mode)
	{
	case 0:
	{
		text.color = TColor(255, 255, 255, 0);
		text.string = TString("Seq TickNum: %d'", m_script->GetSequenceTick(0));
		dList.Add(text);
		text.string = TString("Sect: %d  Slp: %d", m_sleepData.inSector, m_sleepData.Asleep());
		dList.Add(text);
		text.string = TString("Grav: %.2f (%s)", m_scaleGravity, m_enableGravity ? "Enabled" : "Disabled");
		dList.Add(text);
		TVector pos(Mtx_GetWorld().rl);
		TVector look(Mtx_GetWorld().rz);
		text.string = TString("rndr: <%7.2f,%7.2f,%7.2f>", pos.x, pos.y, pos.z);
		dList.Add(text);
		text.string = TString("look: <%7.3f,%7.3f,%7.3f>", look.x, look.y, look.z);
		dList.Add(text);
		text.string = TString("<No physics>");
		dList.Add(text);
		text.string = TString("Script alpha: %6.3f (%.2f,%.2f,%.2f)", m_scriptInterpCurrent[0], m_scriptInterpCurrent[1], m_scriptInterpCurrent[2], m_scriptInterpCurrent[3]);
		dList.Add(text);
		text.string = TString("Health: %.1f / %.1f", m_health.current, m_health.max);
		dList.Add(text);
		break;
	}
	case 6:
		bShowDefault = false;
		break;
	case 7:
		text.string = TString("health: %4.2f / %4.2f", Health_Get(), Health_GetMax());
		dList.Add(text);
		break;
	case 5:
		++watchGroup;
	case 4:
		++watchGroup;
	case 3:
		++watchGroup;
	case 2:
		++watchGroup;
	case 1:
	{
		++watchGroup;
		const TArray<TScrWatch>& dWatch = m_script->m_watchList;
		for (int i = 0; i < dWatch.Length(); ++i)
		{
			const TScrWatch& w = dWatch.At(i);
			if (w.index == watchGroup)
			{
				text.string = TString("%s ", w.pDesc);
				switch (w.type)
				{
				case TScrWatch::type_string:
					text.string.Append(TString("(str): %s", *reinterpret_cast<const char**>(reinterpret_cast<char*>(pState->pLocals) + w.offset)));
					break;
				case TScrWatch::type_slong:
					text.string.Append(TString("(int): %d", *reinterpret_cast<int*>(reinterpret_cast<char*>(pState->pLocals) + w.offset)));
					break;
				case TScrWatch::type_float:
					text.string.Append(TString("(real): %8.3f", *reinterpret_cast<float*>(reinterpret_cast<char*>(pState->pLocals) + w.offset)));
					break;
				case TScrWatch::type_bool:
					text.string.Append(TString("(bool): %s", *reinterpret_cast<bool*>(reinterpret_cast<char*>(pState->pLocals) + w.offset) ? "TRUE" : "FALSE"));
					break;
				case TScrWatch::type_timer:
					text.string.Append(TString("(timer): %d", *reinterpret_cast<int*>(reinterpret_cast<char*>(pState->pLocals) + w.offset)));
					break;
				default:
					text.string.Append(TString("(ptr): ?"));
					break;
				}
				dList.Add(text);
			}
		}
		if (!dList.Length())
		{
			text.string = "<no variables>";
			dList.Add(text);
		}
		break;
	}
	case 9:
		break;
	case 14:
		if (m_pPhysicsControl)
			m_pPhysicsControl->GetDebugWatchInfo(dList, worldOrigin);
		break;
	default:
		return false;
	}

	if (mode == 0)
	{
		text.color = TColor(255, 255, 255, 0);
		for (int slot = 0; slot < m_pMesh->GetNumSlots(); ++slot)
		{
			if (m_pMesh->GetSlotState(slot).m_active)
			{
				scripting::TSequence* pSeq = m_script->GetSeqPtrAtSlot(slot);
				if (pSeq)
				{
					TBitField<96> defaultCats = pSeq->GetDefaultSequenceCategory();
					TBitField<96> currentCats = m_script->m_scriptData->pState->CategoryWithOverrides(pSeq);
					text.string = TString("slt %d current cats: %s", slot, *TGCoreInterface::GetGCoreInterface()->BitsToSequenceCategoryString(currentCats));
					dList.Add(text);
					text.string = TString("slt %d default cats: %s", slot, *TGCoreInterface::GetGCoreInterface()->BitsToSequenceCategoryString(defaultCats));
					dList.Add(text);
				}
			}
		}

		text.string = TString("sequence: %s", pScriptData->pState->GetCurrentSequence()->GetName());
		dList.Add(text);
		text.string = TString("animation: %s", pScriptData->pState->GetCurrentSequence()->GetAnimName());
		dList.Add(text);
		text.string = TString("state: %s", m_script->GetCurrentState()->GetName());
		dList.Add(text);

		TCollision coll;
		TMatrix4 mtx(Mtx_GetWorld());
		TVector up(Mtx_GetWorld().ry);
		if (TGO::TestCollision_LineTrace(coll, mtx.rl + up * 32.0f, mtx.rl + up * -32.0f, 0.0f, 0x6001c, 0, 0))
		{
			const TBaseProperty* pProp = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(coll.m_surfaceMaterialId);
			text.string = TString("on surface: %s", pProp->m_name.ToCharPtr());
			dList.Add(text);
		}
		text.string = TString("World bound type : %s", GetCollisionFilterMapName(m_characterBoundsFilter));
		dList.Add(text);
		text.string = TString("Combat bound type : %s", GetCollisionFilterMapName(m_combatBoundFilter));
		dList.Add(text);
		text.string = TString("Dynamic bound type : %s", GetCollisionFilterMapName(m_objectBoundsFilter));
		dList.Add(text);
	}
	}

	return true;
}


































bool ICharacter::Sleep_AttemptToSleep() // FUNCTION: SHH 0x10519d70 // FUNCTION: SHH360 0x82530700
{
	if (this == TGO::GetPlayer())
		return false;

	if (AI())
		return false;

	return IObject::Sleep_AttemptToSleep();
}


void ICharacter::LockToTriggerSequence(ITriggerSequence* pTriggerSequence) // FUNCTION: SHH 0x10519db0 // FUNCTION: SHH360 0x82530770
{
	if (pTriggerSequence == m_pTriggerSequence)
	{
		return;
	}

	if (m_pTriggerSequence)
	{
		m_pTriggerSequence->Unlock();
	}

	m_pTriggerSequence = pTriggerSequence;
}


void ICharacter::SlayEd_Init() // FUNCTION: SHH 0x10519e10
{
	static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->GetVariationNamesForCharacter(this, m_dVariationNames);
	if (m_idsVariationName.IsEmpty())
		m_idsVariationName = g_idsDefault;
}




void ICharacter::Prop_ConstructDefaults() // FUNCTION: SHH 0x10519e80 // FUNCTION: SHH360 0x82537128
{
	SetupAIControllers();
}


void ICharacter::DefineControllers() // FUNCTION: SHH 0x10519ea0 // FUNCTION: SHH360 0x825307d0
{
}


void ICharacter::SetupAIControllers() // FUNCTION: SHH 0x10519eb0 // FUNCTION: SHH360 0x825307d8
{
	DefineControllers();
}


bool ICharacter::CanDieFromDamage(const TGDamage* damage) // FUNCTION: SHH 0x10519ed0 // FUNCTION: SHH360 0x825307e8
{
	return false;
}


void ICharacter::Prop_Serialize() // FUNCTION: SHH 0x10519ee0 // FUNCTION: SHH360 0x8254b620
{
	IObject::Prop_Serialize();

	if (TGO::RunningEditor() && pBaseInformation)
	{
		m_animPreview.Prop_Serialize(GetClassScriptDef(), (const char*)pBaseInformation->m_ScriptName);
	}

	GetClassScriptDef()->Prop_AddDataDrpIDStr("Character Variations", m_idsVariationName, 0, m_dVariationNames)->SetHelpText("Select the Character Variation")->nSlayEdPropType = 2;

	GetClassScriptDef()->Prop_AddBool("Disable Occlusion Fading?", m_disallowNearFade, 0)->SetHelpText("Stop this particular character from fading when occluding player.");

	GetClassScriptDef()->Prop_AddClr("Ambient light", reinterpret_cast<TRGB&>(m_ambient.r), 0)->SetHelpText("This is the ambient color applied to the materials of this entity (only applies to meshes)");
#ifndef _XBOX
	static const char* pControllerDesc[] = { "Input Stream 1", "Input Stream 2", "Input Stream 3", "Input Stream 4", "Null" };
#endif
	GetClassScriptDef()->Prop_AddDrp("Controller Id", (unsigned int&)inputId, 0, pControllerDesc, 5);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Hit", m_pTriggerWhenHit, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Dying", m_pTriggerWhenDying, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Dying From Player", m_pTriggerWhenDyingFromPlayer, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When No Health", m_pTriggerWhenNoHealth, 0)->SetHelpText("Use Low Health Level below to determine when this trigger goes off.");
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Stunned", m_pTriggerWhenStunned, 0)->SetHelpText("Triggered when character is stunned.");
	GetClassScriptDef()->Prop_AddFlt("Low Health Level", m_lowHealthLevel, 0, 0.0f, 1000.0f)->SetHelpText("Determines when Trigger When No Health above is activated");
	GetClassScriptDef()->Prop_AddFlt("Initial Health Percent", m_initialHealthPercent, 0, 0.0f, 1.0f)->SetHelpText("Starting health is this percentage of max.");
	GetClassScriptDef()->Prop_AddBool("AI Enabled During Cutscenes", m_bAIEnabledDuringCutscenes, 0)->SetHelpText("When set, this character will be under ai control during cutscenes.");
	GetClassScriptDef()->Prop_AddBool("Cinematic Death?", m_bCinematicDeath, 0)->SetHelpText("Don't do the regular death - let a cinematic handle it.");
	GetClassScriptDef()->Prop_AddBool("Invincible?", m_bInvincible, 0)->SetHelpText("Can't be stunned or die.");
	GetClassScriptDef()->Prop_AddBool("Unlimited Ammo", m_UnlimitedAmmo, 0)->SetHelpText("If this is true then the character will use no ammo when reloading");
	GetClassScriptDef()->Prop_AddBool("Apply min anim tween?", m_applyAutoMinTween, 0)->SetHelpText("If FALSE, then all tween times are literal - otherwise, each char's 'minimum' tween will be used, which varies based on character, sequence type, and game state");
	GetClassScriptDef()->Prop_AddBool("Exclude combat anims?", m_excludeCombatAnims, 0)->SetHelpText("If the character can never get into a combat situation, this will not take up the memory");
	GetClassScriptDef()->Prop_AddBool("Reactions in cinematics?", m_bReactionsInCinematics, 0)->SetHelpText("Should we allow reactions when playing cinematics for this character.");
	GetClassScriptDef()->Prop_AddInstPtr("Triggered when spawned", m_pTriggerWhenSpawned, 0)->SetHelpText("When this character is spawned by the character manager it will trigger this.");
	GetClassScriptDef()->Prop_AddInstPtrList("Triggered from script 0", m_ddScriptTriggerEventList[0], 256, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Triggered from script 1", m_ddScriptTriggerEventList[1], 256, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Triggered from script 2", m_ddScriptTriggerEventList[2], 256, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Triggered from script 3", m_ddScriptTriggerEventList[3], 256, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Triggered from script 4", m_ddScriptTriggerEventList[4], 256, 0);
	GetClassScriptDef()->Prop_AddFlt("Delay Destroy", m_delayDestroy, 0, -1.0f, 1e38f)->SetHelpText("How long the character stays around after death.  Leave at 0 to use script defaults. Set to -1 to keep it around forever (not recommended).");
#ifdef _XBOX
	GetClassScriptDef()->Prop_AddDrp("Teleport Target Determination", (unsigned int&)m_nTeleportBehavior, 0, pTeleportBehaviorDesc, 4);
#else
	static const char* pTeleportDesc[] = { "Sequential", "Random", "Closest to player", "Farthest from player" };
	GetClassScriptDef()->Prop_AddDrp("Teleport Target Determination", (unsigned int&)m_nTeleportBehavior, 0, pTeleportDesc, 4);
#endif
	GetClassScriptDef()->Prop_AddInstPtrList("Teleport Targets", m_dTeleportTarget, 32, 0, ITeleportTarget::GetRTTI());
	GetClassScriptDef()->Prop_AddFlt("Stun Override", m_StunMaxPoints, 0, 1.0f, 100000.0f)->SetHelpText("This is the stun points the character");

	if (pBaseInformation)
	{
		const char* dropDesc[1024];
		int count = pBaseInformation->Get_StringList(dropDesc);
		GetClassScriptDef()->Prop_AddDrp("Mesh Choice", m_MeshIdentifier, 0, dropDesc, count)->nSlayEdPropType = 2;
	}

	GetClassScriptDef()->Prop_AddBool("Use HiRes Shadows", m_UseHiResShadows, 0)->SetHelpText("TRUE means the character has much higher res shadows. Only use this for cinematic characters!");
}







































































bool ICharacter::Set_Mesh(int index) // FUNCTION: SHH 0x1051b220 // FUNCTION: SHH360 0x82537138
{
	if (!pBaseInformation)
	{
		Warning(WARNING_Scripting, TString("This character class '%s' has not set up the 'base information' pointer!", GetScriptName()));
		return false;
	}
	m_className = pBaseInformation->m_ScriptName;
	bool found = false;
	int i;
	for (i = 0; pBaseInformation->m_dMeshData[i].m_Description; ++i)
	{
		if (i == index)
		{
			found = true;
			break;
		}
	}
	if (!found)
		return false;
	m_MeshIdentifier = index;
	pBaseInformation->CreateMeshSpec(m_meshSpec, "Chars", m_MeshIdentifier, m_lowresMesh);
	if (m_SpeakerTag == "NPC")
		m_SpeakerTag = pBaseInformation->Get_DialogueTag(m_MeshIdentifier);
	return true;
}












bool ICharacter::Load_Mesh() // FUNCTION: SHH 0x1051b440 // FUNCTION: SHH360 0x825307f0
{
	if (m_pMesh) {
		return m_pMesh->Load(m_meshSpec);
	}
	return false;
}
bool ICharacter::IsPlayingDieDialog() // FUNCTION: SHH 0x1051b480 // FUNCTION: SHH360 0x82537300
{
	return IsThreadPlaying(m_lastDieDialogThread);
}

bool ICharacter::IsMatchForDialogName(const char* pName) // FUNCTION: SHH 0x1051b4a0 // FUNCTION: SHH360 0x82530820
{
	if (StrICmp(pName, m_script->GetClassInfo()->m_charType1) == 0)
		return true;

	if (StrICmp(pName, m_script->GetClassInfo()->m_charType2) == 0)
		return true;

	return false;
}


int ICharacter::PlayDialogLine(const char* type, const char* tag, bool bForceTime, bool bPlayDuringCine, const char* conditionOverride) // FUNCTION: SHH 0x1051b510 // FUNCTION: SHH360 0x82530898
{
	if (DLG.m_bDisabled)
		return 0;
	bool bDieDialog = false;
	if (StrICmp("DIE", type) == 0)
		bDieDialog = true;
	if (!bDieDialog && !bPlayDuringCine && TGO::Cine_IsCutsceneRunning())
		return 0;
	TString sType(type);
	TString sTag(tag);
	if (bForceTime)
		TGO::Interface_DialogueEngine()->ClearTypeTimer(this, sType);
	if (bDieDialog && m_lastDieDialogThread != 0)
		return m_lastDieDialogThread;
	if (conditionOverride)
		TGO::Interface_DialogueEngine()->SetConditionOverride(conditionOverride);
	TString sDummy;
	int thread = TGO::Interface_DialogueEngine()->PlayDialog(this, sType, sTag, sDummy, m_SpeakerTag, sDummy);
	if (conditionOverride)
		TGO::Interface_DialogueEngine()->SetConditionOverride(NULL);
	if (bDieDialog)
		m_lastDieDialogThread = thread;
	return thread;
}


















void ICharacter::BufferDialogLine(TString type, int bufferTicks) // FUNCTION: SHH 0x1051b6d0 // FUNCTION: SHH360 0x82530a00
{
	DLG.m_bufferDialog = type;
	DLG.m_bufferTicks = bufferTicks;
}


bool ICharacter::Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh) // FUNCTION: SHH 0x1051b730 // FUNCTION: SHH360 0x82530a38
{
	spec = &m_meshSpec;
	mesh = m_pMesh;
	return true;
}

bool ICharacter::ForceToSequence(const char* pSeqName, float tween, float offset, TString& resultError) // FUNCTION: SHH 0x1051b760 // FUNCTION: SHH360 0x82530a58
{	scripting::TSequence* pSeq = m_script->FindSequence(pSeqName);
	if (pSeq)
	{	int nTween = static_cast<int>(tween / TTickTime::m_tickTime);
		int nOffset = static_cast<int>(offset / TTickTime::m_tickTime);
		m_script->ExecuteTransition(pSeq, nTween, nOffset, 0, 6, 0.0f, false, false);
		return true;
	}
	resultError = TString("Sequence does not exist for character %s", ClassName());
	return false;
}

void ICharacter::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1051b860 // FUNCTION: SHH360 0x82558170
{
	IObject::Serialize(aArchive);

	TScriptBindInstanceCounter* pCounter = TScriptBindSystem::GetSingleton()->GetInstanceCounter();
	if (pCounter)
		pCounter->m_CharacterNames.AddName(pBaseInformation->m_ScriptName);
}

bool ICharacter::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x1051b8b0 // FUNCTION: SHH360 0x82537338
{
	if (!IObject::SerializePersistentData(aArchive))
		return false;

	aArchive << m_health.isDead;
	aArchive << m_health.current;
	aArchive << m_isDeathInitiated;

	if (aArchive.IsReading())
	{
		TMatrix4 mat(Mtx_GetWorld());
		aArchive << mat.rl;
		Mtx_SetWorld(mat, true);
	}
	else
	{
		TVector position(Mtx_GetPosition());
		aArchive << position;
	}

	return aArchive.errorMessage == 0;
}
#ifdef _XBOX
TRegisterCapsule* ICharacter::QueryCapsule(int index) // FUNCTION: SHH360 0x8253c348
{
	ASSERT(pCapsules);
	ASSERTMSG(index >= 0 && index < pCapsules->m_dList.Length(), TErrorString("Your capsule index is out of bounds!"));
	return &pCapsules->m_dList[index];
}

TRegisterCapsule* ICharacter::QueryCapsule(const physics::TCollisionRep* rep) // FUNCTION: SHH360 0x82530b60
{
	ASSERT(pCapsules);
	return pCapsules->GetRegisterCapsule(rep);
}
#else






TRegisterCapsule* ICharacter::QueryCapsule(int index) // FUNCTION: SHH 0x1051b9d0
{
	ASSERT(pCapsules);
	ASSERTMSG(index >= 0 && index < pCapsules->m_dList.Length(), TErrorString("Your capsule index is out of bounds!"));
	return &pCapsules->m_dList[index];
}

TRegisterCapsule* ICharacter::QueryCapsule(const physics::TCollisionRep* rep) // FUNCTION: SHH 0x1051bae0
{
	ASSERT(pCapsules);
	return pCapsules->GetRegisterCapsule(rep);
}
#endif



bool ICharacter::InitMinimal() // FUNCTION: SHH 0x1051bb40 // STUB: SHH360 0x8253c400
{	if (initialized) return true;
	TTimerManager::PushTimer(__FILE__, __LINE__, "InitCharMin");
	if (!pBaseInformation) return false;
	m_className = pBaseInformation->m_ScriptName;
	if (!Set_Mesh(m_MeshIdentifier))





	{
		TTimerManager::PopTimer(__FILE__, __LINE__);
		return false;
	}

	TTimerManager::PushTimer(__FILE__, __LINE__, "InitCharMesh");
	Mem_PushCategory("Char", (TMemoryGroup)1);
	if (m_TextureIndexStart)
		g_pCharacterTextureSuffix = pBaseInformation->m_textureSet[m_TextureIndexStart - 1];
	if (m_pTextureSuffixOverride)
		g_pCharacterTextureSuffix = m_pTextureSuffixOverride;
	bool loaded = Load_Mesh();
	g_pCharacterTextureSuffix = 0;








	TTimerManager::PopTimer(__FILE__, __LINE__);
	if (!loaded)
	{
		TFileName name;
		m_meshSpec.GetResourceLockName(name);
		Warning((TWarningCategory)3, TString("Character mesh failed to load from filespec '%s'", name.GetFile((AppendFileType)1)));

		TTimerManager::PopTimer(__FILE__, __LINE__);
		Mem_PopCategory("Char");
		return false;
	}
	if (m_pBoneInfo)
	{
		SetHeadBoneIndex(m_pBoneInfo->m_headBoneName);
		SetChestBoneIndex(m_pBoneInfo->m_chestBoneName);
		SetTargetingBoneIndex(m_pBoneInfo->m_targetingBone);
	}
	if (Mem_IsInLevelHeap())
		InitCharacterAndCombatBounds();
	if (!InitScriptMinimal())
	{
		Mem_PopCategory("Char");
		return false;
	}
	const scripting::TScriptCharacterInfo* pInfo = m_script->GetClassInfo();
	for (int i = 0; i < pInfo->m_boneGroups.Length(); ++i)
		m_pMesh->RegisterBoneGroup(pInfo->m_boneGroups[i].slot, pInfo->m_boneGroups[i].boneGroupName);
	m_pMesh->FacialAnimation_Setup(pInfo->m_facialAnims[0] ? pInfo->m_facialAnims[0] : "", pInfo->m_facialAnims[1] ? pInfo->m_facialAnims[1] : "", pInfo->m_facialAnims[2] ? pInfo->m_facialAnims[2] : "", pInfo->m_facialAnims[3] ? pInfo->m_facialAnims[3] : "", pInfo->m_facialAnims[4] ? pInfo->m_facialAnims[4] : "");
	m_pMesh->FacialAnimation_SetupHeadTracking(pInfo->m_sightbone, pInfo->m_headbone, pInfo->m_lshoulderbone, pInfo->m_rshoulderbone);
	m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), m_vRndBoundOffset);
	if (this == TGO::GetPlayer())
		m_renderClassify = 3;
	initialized = true;
	Mem_PopCategory("Char");


































	TTimerManager::PopTimer(__FILE__, __LINE__);
	return true;
}

bool ICharacter::SetHeadBoneIndex(const TIDString& bonename) // FUNCTION: SHH 0x1051c0d0 // FUNCTION: SHH360 0x825374b8
{
	if (m_headtrackmgr.HeadBoneIndex() == -1)
	{
		short headBoneIndex;
		GetBoneIndex(bonename, headBoneIndex);
		m_headtrackmgr.HeadBoneIndex(headBoneIndex);
	}
#ifdef _XBOX
	return -1 != m_headtrackmgr.HeadBoneIndex();
#else
	return m_headtrackmgr.HeadBoneIndex() != -1;
#endif
}
bool ICharacter::SetChestBoneIndex(const TIDString& bonename) // FUNCTION: SHH 0x1051c140 // FUNCTION: SHH360 0x82537518
{
	if (m_chestBoneIndex == -1)
		GetBoneIndex(bonename, m_chestBoneIndex);
#ifdef _XBOX
	return -1 != m_chestBoneIndex;
#else
	return m_chestBoneIndex != -1;
#endif
}
bool ICharacter::SetTargetingBoneIndex(const TIDString& bonename) // FUNCTION: SHH 0x1051c190 // FUNCTION: SHH360 0x82537570
{
	if (m_idTargetingBone == -1)
		GetBoneIndex(bonename, m_idTargetingBone);
	return m_idTargetingBone != -1;
}
TCharacterInventory* ICharacter::SpawnInventory() // FUNCTION: SHH 0x1051c1e0 // FUNCTION: SHH360 0x82530bc8
{
	return new TCharacterInventory(this);
}



void ICharacter::PreCache() // FUNCTION: SHH 0x1051c260 // FUNCTION: SHH360 0x82552e40
{
	if (!pBaseInformation)
		return;

	if (!m_pLoadInfo)
	{
		const char* charName = pBaseInformation->m_ScriptName;
		TString infoFilePath("Meshes\\Chars\\Common\\%s.xml", charName);
		if (!g_CharacterLoadInfoCache.Find(*infoFilePath, m_pLoadInfo))
		{
			bool LoadInfo = false;
			TFileName characterInfoXMLFile(infoFilePath, LOWERCASE);
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
				IStandard->base.pIF->pRes->QueryResourceExists(characterInfoXMLFile, RESOURCETYPE_BINARY_XML))
			{
				IStandard->base.pIF->pRes->PreCache(characterInfoXMLFile, RESOURCETYPE_BINARY_XML, 0);
				LoadInfo = true;
			}
			else if (IStandard->base.pIF->pRes->QueryResourceExists(characterInfoXMLFile, RESOURCETYPE_XML))
			{
				IStandard->base.pIF->pRes->PreCache(characterInfoXMLFile, RESOURCETYPE_XML, 0);
				LoadInfo = true;
			}
			if (LoadInfo)
			{
				TCharacterLoadInfo* pLoadInfo = CreateLoadInfo();
				if (!TXMLDataLoader::XML_Deserialize("CharacterLoadInfo", *pLoadInfo, characterInfoXMLFile, true))
				{
					DestroyLoadInfo(pLoadInfo);
				}
				else
				{
					g_CharacterLoadInfoCache.Add(*infoFilePath, pLoadInfo);
					m_pLoadInfo = pLoadInfo;
					pLoadInfo->PreCache();
				}
			}
		}
	}

	if (m_pLoadInfo && !m_pBoneInfo && !m_pLoadInfo->m_customBoneInfoFile.IsEmpty())
	{
		if (!g_CharacterBoneInfoCache.Find(*m_pLoadInfo->m_customBoneInfoFile, m_pBoneInfo))
		{
			bool LoadInfo = false;
			TFileName characterBoneXMLFile(m_pLoadInfo->m_customBoneInfoFile, LOWERCASE);
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
				IStandard->base.pIF->pRes->QueryResourceExists(characterBoneXMLFile, RESOURCETYPE_BINARY_XML))
			{
				LoadInfo = true;
			}
			else if (IStandard->base.pIF->pRes->QueryResourceExists(characterBoneXMLFile, RESOURCETYPE_XML))
			{
				LoadInfo = true;
			}
			if (LoadInfo)
			{
				TCharacterBoneInfo* pBoneInfo = CreateBoneInfo();
				if (!TXMLDataLoader::XML_Deserialize("CharacterBoneInfo", *pBoneInfo, characterBoneXMLFile, true))
				{
					DestroyBoneInfo(pBoneInfo);
				}
				else
				{
					g_CharacterBoneInfoCache.Add(*m_pLoadInfo->m_customBoneInfoFile, pBoneInfo);
					m_pBoneInfo = pBoneInfo;
					pBoneInfo->PreCache();
				}
			}
		}
	}

	const char* charName = pBaseInformation->m_ScriptName;
	TString boneGroupFile("%s_bonegroup", charName);
	TFileName characterBoneGroupXMLFile(boneGroupFile, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(characterBoneGroupXMLFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(characterBoneGroupXMLFile, RESOURCETYPE_BINARY_XML, 0);
	else if (IStandard->base.pIF->pRes->QueryResourceExists(characterBoneGroupXMLFile, RESOURCETYPE_XML))
		IStandard->base.pIF->pRes->PreCache(characterBoneGroupXMLFile, RESOURCETYPE_XML, 0);

	int initialMeshIdentifier = m_MeshIdentifier;
#ifndef _XBOX
	unsigned int numMeshes = 0;
	for (int i = 0; i < MAX_MESHES; ++i)
	{
		if (!pBaseInformation->m_dMeshData[i].m_Description)
			continue;
		++numMeshes;
	}
#endif
	for (int i = 0; i < MAX_MESHES; ++i)
	{
		if (!pBaseInformation->m_dMeshData[i].m_Description)
			continue;
		Set_Mesh(i);
#ifdef _XBOX
		IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0x2000);
#else
		unsigned int precacheFlags = 0;
		if (numMeshes > 1 && i > 0)
			precacheFlags |= 0x2000;
		TResource_Base* pModel = IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, precacheFlags);
#endif
		IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_HAVOK_COLLISION, 0);
		IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_HAVOK_DATA, 0);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_GAT))
			IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_GAT, 0);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_GAT))
			IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_GAT, 0);
		IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL, 0);
		if (IStandard->base.pIF->pRes->QueryResourceExists(TString("%s_psddrivers", m_meshSpec.m_file.GetFile(REMOVE_EXT)), RESOURCETYPE_STANDARDTEXT))
			IStandard->base.pIF->pRes->PreCache(TString("%s_psddrivers", m_meshSpec.m_file.GetFile(REMOVE_EXT)), RESOURCETYPE_STANDARDTEXT, 0);
		if (m_meshSpec.m_ragdollName)
			IStandard->base.pIF->pRes->PreCache(m_meshSpec.m_ragdollName, RESOURCETYPE_HAVOK_DATA, 0);
	}
	m_MeshIdentifier = initialMeshIdentifier;
	Set_Mesh(initialMeshIdentifier);

	{ scripting::TScriptCharacter* pTempScript = scripting::CreateScript(this);
	if (!pTempScript)
		Warning(WARNING_Programming, "Unable to create script for ICharacter");
	else
	{
		pTempScript->SetupClassInfo();
		if (!pTempScript->GetClassInfo()->m_initialized)
			pTempScript->InitClassInfo();
	}

	scripting::TScriptCharacterDef* scriptDef = pTempScript->m_scriptDef;
	if (!scriptDef->m_precached || !Mem_DataIsInGlobalHeap(this))
	{
		scriptDef->m_precached = true;
		pTempScript->PreCache();
	}

	for (int i = 0; i < pTempScript->GetClassInfo()->m_boneGroups.Length(); ++i)
	{
		TString boneGroupTextFile("%s_%s", m_meshSpec.m_file.GetFile(REMOVE_EXT), pTempScript->GetClassInfo()->m_boneGroups[i].boneGroupName);
		IStandard->base.pIF->pRes->PreCache(boneGroupTextFile, RESOURCETYPE_STANDARDTEXT, 0);
	}

	for (int i = 0; i < 5; ++i)
	{
		if (pTempScript->GetClassInfo()->m_facialAnims[i])
			IStandard->base.pIF->pRes->PreCache(pTempScript->GetClassInfo()->m_facialAnims[i], RESOURCETYPE_SKELETON_ANIM, 0);
	}

	IStandard->base.pIF->pRes->PreCache(pTempScript->GetClassInfo()->m_bodyTable, RESOURCETYPE_CSVFILE, 0);
	TReactionTable* pTempReactionTbl = TReactionTable::Cache(pTempScript->GetClassInfo()->m_bodyTable, 1);
	TReactionTable::Uncache(pTempReactionTbl, false);

	for (int i = 0; i < pTempScript->GetClassInfo()->m_reactionTable.Length(); ++i)
	{
		IStandard->base.pIF->pRes->PreCache(pTempScript->GetClassInfo()->m_reactionTable[i], RESOURCETYPE_CSVFILE, 0);
		pTempReactionTbl = TReactionTable::Cache(pTempScript->GetClassInfo()->m_reactionTable[i], 0);
		TReactionTable::Uncache(pTempReactionTbl, false);
	}

	for (int i = 0; i < pTempScript->GetClassInfo()->m_attackTable.Length(); ++i)
	{
		IStandard->base.pIF->pRes->PreCache(pTempScript->GetClassInfo()->m_attackTable[i], RESOURCETYPE_CSVFILE, 0);
		TAttackTable* pTempAtkTbl = TAttackTable::Cache(pTempScript->GetClassInfo()->m_attackTable[i], pTempScript, i);
		TAttackTable::Uncache(pTempAtkTbl, false);
	}

	for (int i = 0; i < pTempScript->GetClassInfo()->m_dodgeTable.Length(); ++i)
	{
		IStandard->base.pIF->pRes->PreCache(pTempScript->GetClassInfo()->m_dodgeTable[i], RESOURCETYPE_CSVFILE, 0);
		TDodgeTable* pTempDodgeTbl = TDodgeTable::Cache(pTempScript->GetClassInfo()->m_dodgeTable[i], pTempScript, i);
		TDodgeTable::Uncache(pTempDodgeTbl, false);
	}

	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->PreCacheCharacterWounds(pTempScript);
	delete pTempScript; }
}







































#ifdef _XBOX
void ICharacter::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH360 0x82530c30
{
	Mem_PushCategory("Stream_CharLoad", MEMORYGROUP_PROGRAMMING);
	ICharacter* pCharacter = static_cast<ICharacter*>(pThisInstance);
	ASSERT(pCharacter != NULL);
	ASSERTMSG(pCharacter->m_pMesh != NULL, TErrorString("Invalid mesh for character \"%s\"", pCharacter->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);



	IStandard->base.pIF->pRes->BeginStreamGroup(pMasterResource->m_streamGroup);
	pCharacter->Load_Mesh();
	IStandard->base.pIF->pRes->EndStreamGroup();
	Mem_PopCategory("Stream_CharLoad");
}



void ICharacter::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH360 0x825614d8
{
	Mem_PushCategory("Stream_CharAct", MEMORYGROUP_PROGRAMMING);
	ICharacter* pCharacter = static_cast<ICharacter*>(pThisInstance); ASSERT(pCharacter != NULL);
	ASSERTMSG(pCharacter->m_pMesh != NULL, TErrorString("Invalid mesh for character \"%s\"", pCharacter->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
#else







void ICharacter::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1051d490
{
	Mem_PushCategory("Stream_CharLoad", MEMORYGROUP_PROGRAMMING);
	ICharacter* pCharacter = static_cast<ICharacter*>(pThisInstance);
	ASSERT(pCharacter != NULL);
	ASSERTMSG(pCharacter->m_pMesh != NULL, TErrorString("Invalid mesh for character \"%s\"", pCharacter->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);



	IStandard->base.pIF->pRes->BeginStreamGroup(pMasterResource->m_streamGroup);
	pCharacter->Load_Mesh();
	IStandard->base.pIF->pRes->EndStreamGroup();
	Mem_PopCategory("Stream_CharLoad");
}



void ICharacter::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1051d600
{
	Mem_PushCategory("Stream_CharAct", MEMORYGROUP_PROGRAMMING);
	ICharacter* pCharacter = static_cast<ICharacter*>(pThisInstance); ASSERT(pCharacter != NULL);
	ASSERTMSG(pCharacter->m_pMesh != NULL, TErrorString("Invalid mesh for character \"%s\"", pCharacter->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
#endif
	pCharacter->m_pMesh->m_pModel.m_pResBase->m_flags |= (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2;

	if (pCharacter->m_pMesh->m_pModel.IsPtrValid())
	{
		pCharacter->m_pMesh->m_pModel->SetAsCharacter();
		pCharacter->m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
		if (pCharacter->Ghosted())
			pCharacter->m_pMesh->m_pModel->SetVisible(false);
	}

	if (!pCharacter->pCapsules)
		pCharacter->SpawnCapsules();

	if (pCharacter->m_idsVariationName.IsEmpty())
		pCharacter->m_idsVariationName = g_idsDefault;

	static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(pCharacter);
#ifdef _XBOX
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(pCharacter);
#else
	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(pCharacter, false);
#endif

	Mem_PopCategory("Stream_CharAct");
}












void ICharacter::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1051d8d0 // STUB: SHH360 0x825375c8
{
	Mem_PushCategory("Stream_CharDeact", MEMORYGROUP_PROGRAMMING);
	ICharacter* pCharacter = static_cast<ICharacter*>(pThisInstance); ASSERT(pCharacter != NULL);
	ASSERTMSG(pCharacter->m_pMesh != NULL, TErrorString("Invalid mesh for character \"%s\"", pCharacter->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
	pCharacter->m_pMesh->HandleStreamingUnload();
	pCharacter->m_pMesh->m_pModel->RemoveFromAllRenderLists();
	pCharacter->m_pMesh->m_pModel.InvalidateMemory();
	pCharacter->m_pMesh->m_pModel.GetResourceBase()->m_pStreamedData = NULL;
	Mem_PopCategory("Stream_CharDeact");
}




















void ICharacter::StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1051da70 // STUB: SHH360 0x825376f0
{	Mem_PushCategory("Stream_CharUnload", MEMORYGROUP_PROGRAMMING); ICharacter* pCharacter = static_cast<ICharacter*>(pThisInstance);
	ASSERT(pCharacter != NULL);
	ASSERTMSG(pCharacter->m_pMesh != NULL, TErrorString("Invalid mesh for character \"%s\"", pCharacter->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
	TResource_Base* pBase = pCharacter->m_pMesh->m_pModel.m_pResBase;
	static_cast<TRndModel*>(pBase->m_pData)->ReleaseStreamingInstance();
	Mem_PopCategory("Stream_CharUnload");
}
void ICharacter::RegisterStreamingCharacter() // FUNCTION: SHH 0x1051dbc0 // FUNCTION: SHH360 0x82561748
{	TResource<TRndModel> pTemplate;
	TFileName fileName;
	m_meshSpec.GetResourceLockName(fileName);
	IStandard->base.pIF->pRes->GetResource(pTemplate, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);

	if (pTemplate.CanBeStreamed())
		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pTemplate.m_pResBase, this, 0, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
}
bool ICharacter::InitRequest() // FUNCTION: SHH 0x1051dd20 // FUNCTION: SHH360 0x82530d40
{	IStandard->base.pIF->pRes->SuspendStreamGroup(true); physics::SetAllocationMark(5);
	bool bResult = IObject::InitRequest();
	physics::ClearAllocationMark(); IStandard->base.pIF->pRes->SuspendStreamGroup(false); return bResult;
}
bool ICharacter::Init() // FUNCTION: SHH 0x1051dd70 // FUNCTION: SHH360 0x82561868
{
	SetManagerFlags(managerFlags);
	if (TGO::GetPlayer() == this)
	{
		m_fadeTime = -1.0f;
		if (initialized && m_pMesh)
		{
			m_pMesh->m_facialAnimation.EnableHeadTracking();
		}
	}
	if (initialized)
		return true;
	TMatrix4 myMatrix(Mtx_GetWorld());
	MatrixNormalize(myMatrix);
	Mtx_SetWorld(myMatrix, true);
	if (TGO::GetPlayer() != this && !m_sleepData.neverSleep)
		Sleep_Set(true);
	m_pInventory = SpawnInventory();
#ifdef _XBOX
	if (inputId >= INPUT_STREAM_COUNT || inputId < INPUT_STREAM_INVALID)
		inputId = INPUT_STREAM_INVALID;
	if (inputId != INPUT_STREAM_INVALID)
#else
	if (inputId >= INPUT_STREAM_COUNT)
		inputId = INPUT_STREAM_COUNT;
	if (inputId < INPUT_STREAM_COUNT)
#endif
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->BindToStream(this, TInputStreamId(inputId));
	if (!TGO::Object_IsPersistent(this))
	{
		if (IStandard->base.pIF->pStaticParams->disableNPC)
		{
			Warning((TWarningCategory)10, TString("ICharacter(%s)::Init : NPCs are disabled, object will not load.", m_instanceName.ToCharPtr()));
			return false;
		}
	}



	Mem_PushCategory("Misc Char Assets", (TMemoryGroup)1);



	if (!m_pLoadInfo)
	{
		bool LoadInfo = false;

		const char* charName = pBaseInformation->m_ScriptName;
		TString infoFilePath("Meshes\\Chars\\Common\\%s.xml", charName);

		if (!g_CharacterLoadInfoCache.Find(*infoFilePath, m_pLoadInfo))
		{
			TFileName characterInfoXMLFile(infoFilePath, LOWERCASE);

			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(characterInfoXMLFile, RESOURCETYPE_BINARY_XML))
			{
				LoadInfo = true;
			}
			else if (IStandard->base.pIF->pRes->QueryResourceExists(characterInfoXMLFile, RESOURCETYPE_XML))
			{
				LoadInfo = true;
			}

			if (LoadInfo)
			{
				TCharacterLoadInfo* pLoadInfo = CreateLoadInfo();

				if (!TXMLDataLoader::XML_Deserialize(TCharacterLoadInfo::XML_GetRootName(), *pLoadInfo, characterInfoXMLFile, true))
				{
					Warning((TWarningCategory)7, TString("CharacterLoadInfo: Parse failed for %s file", characterInfoXMLFile));
					DestroyLoadInfo(pLoadInfo);
				}
				else
				{
					g_CharacterLoadInfoCache.Add(*infoFilePath, pLoadInfo);
					m_pLoadInfo = pLoadInfo;
				}
			}
		}
	}

	if (m_pLoadInfo)
	{
		if (!m_pLoadInfo->m_capsuleFiles.IsEmpty())
			m_pMesh->m_capsuleInfoFiles.Add(m_pLoadInfo->m_capsuleFiles);


		if (!m_pBoneInfo && !m_pLoadInfo->m_customBoneInfoFile.IsEmpty())
		{
			if (!g_CharacterBoneInfoCache.Find(*m_pLoadInfo->m_customBoneInfoFile, m_pBoneInfo))
			{
				bool LoadInfo = false;

				TFileName characterBoneGroupXMLFile(m_pLoadInfo->m_customBoneInfoFile, LOWERCASE);

				if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(characterBoneGroupXMLFile, RESOURCETYPE_BINARY_XML))
				{
					LoadInfo = true;
				}
				else if (IStandard->base.pIF->pRes->QueryResourceExists(characterBoneGroupXMLFile, RESOURCETYPE_XML))
				{
					LoadInfo = true;
				}

				if (LoadInfo)
				{
					TCharacterBoneInfo* pBoneInfo = CreateBoneInfo();
					if (!TXMLDataLoader::XML_Deserialize(TCharacterBoneInfo::XML_GetRootName(), *pBoneInfo, characterBoneGroupXMLFile, true))
					{
						DestroyBoneInfo(pBoneInfo);
					}
					else
					{
						g_CharacterBoneInfoCache.Add(*m_pLoadInfo->m_customBoneInfoFile, pBoneInfo);

						m_pBoneInfo = pBoneInfo;



						pBoneInfo->PreCache();
					}
				}
			}
		}
	}

	IObject::Init();



	Mem_PopCategory("Misc Char Assets");







	if (!InitMinimal())
		return false;

	RegisterStreamingCharacter();







	m_profile->Init();




	m_dFadeSequence.Clear();
	InitPhysics();




	if (!InitScript())
		return false;







	FX_Init();



	m_cineSaveInfo.bInitialized = false;

	if (TGO::GetPlayer() == this)
	{
		SetupAIControllers();
	}


	if (TGO::Interface_DialogueEngine())
		TGO::Interface_DialogueEngine()->InitializeSpeakerTag(this);

	if (pBaseInformation)
	{
		if (pBaseInformation->m_dMeshData[m_MeshIdentifier].m_pDialogueTag)
		{
			m_speakerID = TIDString(*TString("IDS_SPEAKER_%s", pBaseInformation->m_dMeshData[m_MeshIdentifier].m_pDialogueTag));
			m_pSpeakerName = IStandard->base.pIF->pStringTable->GetLocalText(m_speakerID, 0);
		}
		if (m_pSpeakerName.Length() == 0)
		{
			m_speakerID = TIDString(*TString("IDS_SPEAKER_%s", pBaseInformation->m_ScriptName));
			m_pSpeakerName = IStandard->base.pIF->pStringTable->GetLocalText(m_speakerID, 0);
		}
	}
	if (m_pMesh->m_pModel.IsPtrValid() && (!m_pMesh->m_pModel.CanBeStreamed() || m_pMesh->m_pModel.IsLoaded()))
	{
		m_pMesh->m_pModel->SetAsCharacter();
		m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
#ifdef _XBOX
		m_pMesh->m_pModel->EnableMotionBlur();
#else
		m_pMesh->m_pModel->AddStateFlag(0x2000000, 0);
#endif
		if (Ghosted())
			m_pMesh->m_pModel->SetVisible(false);
		SpawnCapsules();
		if (m_idsVariationName.IsEmpty())
			m_idsVariationName = g_idsDefault;
		static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(this);


#ifdef _XBOX
		static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(this);
#else
		static_cast<IWoundManager*>(IWoundManager::GetSingleton())->ResetCharacterWounds(this, false);
#endif
	}


	static_cast<IWoundManager*>(IWoundManager::GetSingleton())->InitCharacterWounds(this);


	GetAI()->PostInitValidate(this);




	if (!Ghosted())
	{
		Ghost();
		UnGhost();
	}

	AI_Init();

	if (!Mem_IsInLevelHeap())
	{
		if (m_pMesh)
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.01f, Render_GetScale(), m_vRndBoundOffset);
	}


	if (m_health.isDead || m_health.current <= 0.0 || m_isDeathInitiated)
	{
		Ghost();
		SetDisabled(2);
		InstantKill(NULL);
	}

	return true;
}


bool ICharacter::InitScriptMinimal() // FUNCTION: SHH 0x1051ee50 // FUNCTION: SHH360 0x825377d0
{
	delete pScriptData;
	pScriptData = NULL;
	ScriptTimer::elapsed = 0.0f;
	pScriptData = new TCharScriptData(this);
	m_script = scripting::CreateScript(this);
	if (!m_script)
		return false;
	if (!m_script->Init())
	{
		TGO::UIMessage(*TString("Failed to initialize script '%s' for '%s_%d'", m_className.GetBufPtr(), GetScriptName(), GetID()), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return false;
	}
	pScriptData->nav.pOmniFace = &TGO::GetCamera()->Mtx_GetWorld().rz;
	pState = new TCharState(m_script, m_pMesh, pScriptData, m_meshSpec.m_file);
	return true;
}











bool ICharacter::InitScript() // FUNCTION: SHH 0x1051f0c0 // FUNCTION: SHH360 0x8254f3b0
{
	STD_XBOX_ONLY(GCORE_PUSH_TIMER("InitCharCSVTables");)































	STD_PC_ONLY(GCORE_PUSH_TIMER("InitCharCSVTables");)
	TReactionTable *pBodyTable = 0, *pGrappleTable = 0;
	TArray<TReactionTable*> pReactionTable;
	TArray<TAttackTable*> pAttackTable;
	TArray<TDodgeTable*> pDodgeTable;
	if (!TGO::InShellMode()) {
		pBodyTable = TReactionTable::Cache(m_script->GetClassInfo()->m_bodyTable, 1);
		for (int i = 0; i < m_script->GetClassInfo()->m_reactionTable.Length(); ++i)
			pReactionTable.Add(TReactionTable::Cache(m_script->GetClassInfo()->m_reactionTable[i], 0));
		pGrappleTable = TReactionTable::Cache(m_script->GetClassInfo()->m_grappleTable, 0);
		for (int i = 0; i < m_script->GetClassInfo()->m_attackTable.Length(); ++i)
			pAttackTable.Add(TAttackTable::Cache(m_script->GetClassInfo()->m_attackTable[i], m_script, (unsigned char)i));
		for (int i = 0; i < m_script->GetClassInfo()->m_dodgeTable.Length(); ++i)
			pDodgeTable.Add(TDodgeTable::Cache(m_script->GetClassInfo()->m_dodgeTable[i], m_script, (unsigned char)i));
	}
	if (m_pLoadInfo) {
		TTimerManager::SetTimer("InitCharXMLTables");
		for (int i = 0, num = m_pLoadInfo->m_eventFiles.Length(); i < num; ++i) {
			TCharEventManager* pEventManager = TCharEventManager::Create(m_pLoadInfo->m_eventFiles[i], this);
			if (pEventManager) m_eventManagers.Add(pEventManager);
		}
		Mem_PushCategory("Footsteps", (TMemoryGroup)7);
		m_pFootstepManager = new TFootstepManager(this, m_pLoadInfo->m_customFootstepRuleFile);
		Mem_PopCategory("Footsteps");
	}	STD_XBOX_ONLY(GCORE_POP_TIMER();)































	STD_PC_ONLY(GCORE_POP_TIMER();)
	m_script->m_attackTable = pAttackTable;
	for (int i = 0; i < pReactionTable.Length(); ++i) m_script->m_reactTable.Add(pReactionTable[i]);
	m_script->m_dodgeTable = pDodgeTable;
	pScriptData->InitState(pState, pBodyTable, pReactionTable, pGrappleTable, pAttackTable, pDodgeTable);
	if (!Ghosted()) m_script->StartFX();
	m_script->InitSequencePoseBlendViewMappers();
	return true;
}
void ICharacter::SpawnCapsules() // FUNCTION: SHH 0x1051f740 // FUNCTION: SHH360 0x82530db8
{
	if (!m_UseCharacterCapsules) return;
	if (!pCapsules)
	{
		pCapsules = static_cast<ICharacterCapsules*>(TGO::Object_SpawnBegin(ICharacterCapsules::GetClassScriptDef()));
		pCapsules->Mtx_SetWorld(Mtx_GetWorld(), true);
		pCapsules->m_pOwner = this;
		if (Ghosted())
			pCapsules->Ghost();
		else pCapsules->UnGhost();
		pScriptData->pCapsules = pCapsules;
		TGO::Object_SpawnEnd(pCapsules, this, m4Identity, true);
		if (m_bInitialCapsuleDefensiveEnabled) pCapsules->Cap_DefenseStatusAll(true);
	}
}
void ICharacter::DumpCapsules() // FUNCTION: SHH 0x1051f860 // FUNCTION: SHH360 0x82530ea0
{
	if (pCapsules)
		TGO::Object_Delete(pCapsules);
	pCapsules = 0;
}
void ICharacter::ToggleInputStreamId() // FUNCTION: SHH 0x1051f8a0 // FUNCTION: SHH360 0x82537988
{
#ifdef _XBOX
	if (QueryInputStreamId() == INPUT_STREAM_INVALID)
#else
	if (QueryInputStreamId() >= 4)
#endif
	{
		if (TGO::GetPrimaryCharacter() == this && IStandard->base.pIF->pStaticParams->debugInputStream1 >= 0)
			SetInputStreamId(IStandard->base.pIF->pStaticParams->debugInputStream1);
		else if (IStandard->base.pIF->pStaticParams->debugInputStream2 >= 0)
			SetInputStreamId(IStandard->base.pIF->pStaticParams->debugInputStream2);
		else if (IStandard->base.pIF->pStaticParams->debugInputStream1 >= 0)
			SetInputStreamId(IStandard->base.pIF->pStaticParams->debugInputStream1);
		else
			SetInputStreamId(0);
	}
	else
#ifdef _XBOX
		SetInputStreamId(INPUT_STREAM_INVALID);
#else
		SetInputStreamId(4);
#endif
}
void ICharacter::InitPhysics() // FUNCTION: SHH 0x1051f980 // FUNCTION: SHH360 0x82537a58
{
	if (pBaseInformation)
		m_primaryBoundHeight = (float)pBaseInformation->m_characterBoundDefaultHeight;
	else
		m_primaryBoundHeight = 69.0f;
	if (pBaseInformation)
	{
		physics::TCylinderProps phantomCylinderProps((float)pBaseInformation->m_characterPhantomRadius, m_primaryBoundHeight);
		physics::TPhantomProps phantomProps(this == TGO::GetPlayer() ? PHYSICS_CLASS_CHARACTER_PHANTOM : PHYSICS_CLASS_NPC_CHARACTER_PHANTOM);
		m_pAttachedPhantom = physics::collision::CreatePhantom(this, phantomProps, physics::CreateShape(phantomCylinderProps, physics::TShapeProps()));
		if (Ghosted())
			m_pAttachedPhantom->Disable();
		else
			m_pAttachedPhantom->Enable();
	}
}
void ICharacter::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x1051fbc0 // FUNCTION: SHH360 0x82530ee0
{
}
void ICharacter::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x1051fbd0 // FUNCTION: SHH360 0x82530ee8
{
}
void ICharacter::DynamicSpawnSetIndex(int index) // FUNCTION: SHH 0x1051fbe0 // FUNCTION: SHH360 0x82530ef0
{
}
void ICharacter::SetPlayerHealth(void* lpvData) // FUNCTION: SHH 0x1051fbf0 // FUNCTION: SHH360 0x82530ef8
{
	ICharacter* pChar;
	int value = *(int*)lpvData;
	pChar = TGO::GetPrimaryCharacter();
	pChar->m_health.current = (float)value;
}

void ICharacter::SetPlayerMaxHealth(void* lpvData) // FUNCTION: SHH 0x1051fc20 // FUNCTION: SHH360 0x82530f40
{
	ICharacter* pChar;
	int value = *(int*)lpvData;
	pChar = TGO::GetPrimaryCharacter();
	pChar->m_health.current = (float)value;
	pChar->m_health.max = pChar->m_health.current;
}
void ICharacter::SetTargetHealth(void* lpvData) // FUNCTION: SHH 0x1051fc60 // FUNCTION: SHH360 0x82530f88
{
	ICharacter* pChar;
	int value = *(int*)lpvData;
	pChar = TGO::GetSecondaryCharacter();
	if (pChar)
		pChar->m_health.current = (float)value;
}
void ICharacter::SetTargetMaxHealth(void* lpvData) // FUNCTION: SHH 0x1051fc90 // FUNCTION: SHH360 0x82530fd8
{
	ICharacter* pChar;
	int value = *(int*)lpvData;
	pChar = TGO::GetSecondaryCharacter();
	if (pChar)
	{
		pChar->m_health.current = (float)value;
		pChar->m_health.max = pChar->m_health.current;
	}
}
void ICharacter::SetPlayerUnlimitedAmmo(void* lpvData) // FUNCTION: SHH 0x1051fce0 // FUNCTION: SHH360 0x82531028
{
	ICharacter* pChar;
	int nValue = *static_cast<int*>(lpvData);
	pChar = static_cast<ICharacter*>(TGO::GetPlayer());
	pChar->SetUnlimitedAmmo(nValue == 1);
}

#ifdef _XBOX
IPickup* ICharacter::LoadInventoryItem(TTypeInfoPrim inventoryID, unsigned int state, bool bDrop) // FUNCTION: SHH360 0x8253c7d0
{
	IObject* pObject = TGO::Object_Spawn(inventoryID, NULL, TMatrix4(true));
	if (!pObject)
	{
		Warning(WARNING_EnvironmentalArt, TString("Could not spawn object - maybe mesh is missing."));
		return NULL;
	}
	IPickup* pPickup = rtti_cast<IPickup>(pObject);
	if (!pPickup)
	{
		ASSERTMSG(FALSE, TErrorString("You are trying to load an inventory item which is not an IPickup."));
#else



















IPickup* ICharacter::LoadInventoryItem(TTypeInfoPrim inventoryID, unsigned int state, bool bDrop) // FUNCTION: SHH 0x1051fd10
{
	IObject* pObject = TGO::Object_Spawn(inventoryID, NULL, TMatrix4(true));
	if (!pObject)
	{
		Warning(WARNING_EnvironmentalArt, TString("Could not spawn object - maybe mesh is missing."));
		return NULL;
	}
	IPickup* pPickup = rtti_cast<IPickup>(pObject);
	if (!pPickup)
	{
		ASSERTMSG(FALSE, TErrorString("You are trying to load an inventory item which is not an IPickup."));
#endif
		return NULL;
	}
	if (pPickup->ExceedsMaximum(this)) { IPickup* pOther = Inventory()->Find(pPickup->GetTypeInfo()); if (pOther) { if (state == 2) Inventory()->Equip(pOther, false, false); TGO::Object_Delete(pPickup); return NULL; } }
	pPickup->SetDroppable(bDrop); switch (state) { case 2: Inventory()->Equip(pPickup, false, false); break; case 0: Inventory()->Pack(pPickup); break; case 1: Inventory()->Wear(pPickup, false); break; } return pPickup; }
void ICharacter::SetInputStreamId(int id) // FUNCTION: SHH 0x10520070 // FUNCTION: SHH360 0x82531068
{
	inputId = id;
#ifdef _XBOX
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->BindToStream(this, INPUT_STREAM(id));
#else
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->BindToStream(this, id);
#endif
}
void ICharacter::InitInLevel() // FUNCTION: SHH 0x105200a0 // FUNCTION: SHH360 0x8254bb28
{
	if (Disabled())
		return;
	physics::SetAllocationMark(6);
	if (GetAI())
		GetAI()->InitInLevel();
	TArray<TString> dList;
	dList.Add(m_meshSpec.m_file.GetFile(REMOVE_EXT));

	TString scriptName("%s:%s", pBaseInformation ? pBaseInformation->m_ScriptName : "<Unknown script>", m_meshSpec.m_file.GetFile(REMOVE_EXT));

	for (int i = 0; i < pScriptData->interact.pReactTable.Length(); ++i)
		pScriptData->interact.pReactTable[i]->InitAfterLoad();

	if (pScriptData->interact.pGrappleTable)
		pScriptData->interact.pGrappleTable->InitAfterLoad();

	if (pScriptData->interact.pBodyTable)
		pScriptData->interact.pBodyTable->InitAfterLoad();

	pScriptData->Activate();

	if (m_script)
		m_script->InitInLevel();

	for (int i = 0; i < m_eventManagers.Length(); ++i)
		m_eventManagers[i]->InitInLevel();

	if (m_pNavMeshBlocker)
		m_pNavMeshBlocker->UseRigidBodyVelocity(false);

	IObject::InitInLevel();
	UpdateDistanceToGround();
	m_health.current *= m_initialHealthPercent;
	physics::ClearAllocationMark();

	if (m_UseHiResShadows && m_pMesh && TGO::GetPlayer() == this && m_pMesh->m_pModel.IsPtrValid())
		m_pMesh->m_pModel->EnableHiResSunLighting();
}















void ICharacter::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x10520440 // FUNCTION: SHH360 0x82548210
{
	IObject::GatherSequences(pSequences);

	if (m_initialAnimationDesc.Length())
	{
		TString sequence;
		if (GetSequenceByDescription(sequence, m_initialAnimationDesc))
		{
			pSequences->Mesh_Begin(this);
			pSequences->Mesh_InsertSequence(sequence.GetBufPtr());
			pSequences->Mesh_End();
		}
	}


	pSequences->Mesh_Begin(this);
	if (m_pCinematics)
		m_pCinematics->GatherSequences(pSequences);
	if (!m_excludeCombatAnims)
		pSequences->Mesh_RequireCombatAnims();
	pSequences->Mesh_End();
}

void ICharacter::OfferCounterToTarget(const char* key, bool activate, float chanceToCounterOverride, bool failBlockOnCounterRollFail) // FUNCTION: SHH 0x10520530 // FUNCTION: SHH360 0x8253caa8
{
	if (!IStandard->base.pIF->pDynamicParams->counters)
		return;

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pScriptData->m_pTargetFinder->GetTarget(), false));

	if (pTarget && pTarget->GetAI())
	{

		pTarget->GetAI()->OfferCounter(this, key, activate, 0, chanceToCounterOverride);
	}
}






























void ICharacter::OfferCounterToGroup(const char* key, bool activate, float Radius, bool checkHalfCircle, int coolDownTicks, float chanceToCounterOverride, bool failBlockOnCounterRollFail) // FUNCTION: SHH 0x105205c0 // MATCH-PENDING: R17, two code-free statements (line 3459, else branch) at X360 _d lines 3449-3450 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x82537bb0
{
	if (!IStandard->base.pIF->pDynamicParams->counters)
		return;

	float RadiusSquared = Radius * Radius;
	const TArray<unsigned int>& dEnemies = ai->GetWorkingMemory()->GetCachedEnemies(ai);
	const TMatrix4& MyWorld = Mtx_GetWorld();
	for (const unsigned int* Index = dEnemies.Begin(), *End = dEnemies.End(); Index != End; ++Index)
	{
		IObject* pObject = TGO::GetObject(*Index, false);
		if (!pObject || pObject->m_health.isDead)
			continue;

		ICharacter* pCharacter = static_cast<ICharacter*>(pObject);
		if (!pCharacter->GetAI())
			continue;

		const TMatrix4& World = pCharacter->Mtx_GetWorld();
		TVector ThreatDirection = World.rl - MyWorld.rl;
		float DistanceSquared = ThreatDirection.LengthSquared();
		if (DistanceSquared < RadiusSquared)
		{
			if (checkHalfCircle)
			{
				float Dot = MyWorld.rz ^ ThreatDirection;
				if (Dot > 0.0f)
				{
					pCharacter->GetAI()->OfferCounter(this, key, activate, coolDownTicks, chanceToCounterOverride);
				}
			}
			else
			{ if (0) {} if (0) {}
				pCharacter->GetAI()->OfferCounter(this, key, activate, coolDownTicks, chanceToCounterOverride);
			}
		}
	}
}


void ICharacter::OfferDodgeToTarget(const char* key, bool activate, int index) // FUNCTION: SHH 0x105207b0 // FUNCTION: SHH360 0x8253cb38
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pScriptData->m_pTargetFinder->GetTarget(), false));
	if (pTarget)
	{
		if (pTarget->GetAI())
		{
			pTarget->GetAI()->OfferDodge(this, key, activate, index);
		}
	}
	else if (this == TGO::GetPlayer())
	{
		const TArray<unsigned int>& dChar = GetAI()->GetWorkingMemory()->GetCachedFriendlies(GetAI());
		for (int i = 0; i < dChar.Length(); ++i)
		{
			ICharacter* pFriend = rtti_cast<ICharacter>(TGO::GetObject(dChar[i], false));
			if (pFriend)
			{
				TVector toTarget = pFriend->Mtx_GetPosition() - Mtx_GetPosition();
				if (toTarget.LengthHorizSquared() < 90000.0)
				{
					if ((toTarget.Normal() ^ Mtx_GetWorld().rz) > 0.5)
					{
						pFriend->GetAI()->OfferDodge(this, key, activate, index);
					}
				}
			}
		}
	}
}



void ICharacter::InformLoopedSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x105209a0 // FUNCTION: SHH360 0x825310b0
{
	if (m_pTriggerSequence)
	{
		m_pTriggerSequence->InformLoopedSequence(pSequence);
	}
}

void ICharacter::InformEnteredSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x105209e0 // FUNCTION: SHH360 0x825433a0
{
	UpdateLayerRule();
}






void ICharacter::UpdateLayerRule() // FUNCTION: SHH 0x10520a00 // MATCH-PENDING: R17, one code-free statement (line 3543) at X360 _d lines 3550-3558 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x8253cd50
{
	for (int n = 0; n < pScriptData->nav.dRule_LayerRule.Length(); ++n)
	{
		TRule_LayerRule& rule = pScriptData->nav.dRule_LayerRule[n];
		if (rule.m_animSlot > 0)
		{
			bool bMatchedAnim = false;
			if (rule.m_bStatus)
			{
				for (int x = 0; x < rule.m_dData.Length(); ++x)
				{
					const TRule_LayerRuleData& data = rule.m_dData.At(x);
					if ((data.m_requiredCategory.IsZero() || pState->IsCurCategory(data.m_requiredCategory)) &&
						(data.m_preventCategory.IsZero() || !pState->IsCurCategory(data.m_preventCategory)))
					{
						if (data.m_pAnimName)
						{
							int optionalFrameMatch = (data.m_speed > 0.0f) ? data.m_startFrame : -1;
							bMatchedAnim = true;
						}
						break;
					}
				}
			}
			if (0) {}
			if (!rule.m_bStatus)
				rule.m_animSlot = -1;
		}
	}
}


















void ICharacter::InformEnteringSequence(const scripting::TSequence* pSequence, int tweenTicks, int skipTicks, int slot) // FUNCTION: SHH 0x10520c20 // MATCH-PENDING: R17, one code-free statement (line 3626) at X360 _d lines 3654-3665 (no code there; owner ruling 2026-12-11) // FUNCTION: SHH360 0x825482d0
{
	if (IStandard->base.pIF->pStaticParams->logTransitions)
	{
		Log(TString("[Trans] [Char %s:%s, id 0x%08X], -> (tw %2d  skip %2d) %s  [anim %s] [at %6.1f %6.1f %6.1f with y veloc %6.1f]",
			GetScriptName(), m_meshSpec.m_file.GetFile((AppendFileType)1), id, tweenTicks, skipTicks,
			pSequence->GetName(), pSequence->GetAnimName(),
			Mtx_GetPosition().x, Mtx_GetPosition().y, Mtx_GetPosition().z, GetVelocity().y));
	}

	pScriptData->flags |= 8;
	m_hitsThisSequence = 0;
	m_hitsGivenThisSequence = 0;

	if (pScriptData->pState->IsCategory(pSequence, 2) && !pScriptData->m_grappleManager->IsFollower())
	{
		m_lastHitBy = 0;
		m_bHitByFallingBody = false;
	}

	if (pScriptData->pState->IsCategory(pSequence, 1))
	{
		m_lastReactionPowerLevel = 1;
	}

	bool bCanStickToGround = !pScriptData->pState->IsCategory(pSequence, 9, 5, 10);
	m_bStrickToGround = bCanStickToGround;
	if (!pScriptData->pState->IsCategory(pSequence, 31) && bCanStickToGround)
		SnapFriction();

	m_linearDamping = 0.0f;

	bool bIsJump = pScriptData->pState->IsCategory(pSequence, 15, 16);

	if (!pScriptData->pState->IsCategory(pSequence, 1, 10) && !TGO::Cine_IsCutsceneRunning() && Inventory() && Inventory()->HeldItem() && Inventory()->HeldItem()->Faded())
	{
		Inventory()->HeldItem()->FadeUp(1.0f, tweenTicks);
	}

	if (pScriptData->pState->IsCategory(pSequence, 2) && pState->IsCurCategory(10) && !TGO::Cine_IsCutsceneRunning() && Inventory() && Inventory()->HeldItem())
	{
		if (Inventory()->HeldItem()->Faded() || !Inventory()->HeldItem()->IsVisible())
		{
			TMatrix4 m(Inventory()->HeldItem()->Mtx_GetWorld());
			m.rl = Mtx_GetPosition();
			Inventory()->HeldItem()->SetVisible(true);
			Inventory()->HeldItem()->FadeUp(1.0f, 0);
			Inventory()->HeldItem()->Mtx_SetWorld(m, true);
		}
	}

	if (AI())
		GetAI()->InformEnteringSequence(pSequence);

	if (m_pPhysicsControl && !m_pPhysicsControl->ChangeSequence(pSequence))
		m_physicsControlDone = true;

	if ((pScriptData->flags & 1) && pState->IsCurCategory(5))
		pState->pLocals->impactSpeed = 1.0f;
	if (0) {}
	m_setAttackPowerLevel = 0;
	if (!(pScriptData->flags & 0x1000))
		m_shiftAttackPowerLevel = 0;
	if (!(pScriptData->flags & 0x800))
		m_shiftDefensePowerLevel = 0;
	if (!(pScriptData->flags & 0x2000))
		m_shiftDefenseBlockPowerLevel = 0;
	if (!(pScriptData->flags & 0x4000))
		m_shiftAttackBlockPowerLevel = 0;

	if (slot == 0)
		Immunity_Clear(0xA0000000);

	CheckSequenceEnterTriggers(pSequence);

	for (int i = 0; i < m_eventManagers.Length(); ++i)
		m_eventManagers[i]->EnterSequence(pSequence, slot);
}

















































void ICharacter::InformLeavingSequence(const scripting::TSequence* pSequence, int slot) // FUNCTION: SHH 0x10521720 // FUNCTION: SHH360 0x8254be20
{
	m_hitScriptExecute = TIDString();
	m_script->wallSplat = 0;
#ifdef _XBOX
	if (pCapsules && slot == 0)
#else
	if (pCapsules && slot == 0 && !PlayingCinematic() && !Ghosted())
#endif
	{
		pCapsules->Cap_OffenseStatusAll(false);
		pCapsules->Cap_DefenseStatusAll(true);
	}
	pScriptData->physical.dQueuedMomentum.Clear();
	pScriptData->pState->pLocals->fallingMode = 1;
	m_antiHoming = 0.0f;
	if (m_pTriggerSequence)
		m_pTriggerSequence->InformLeavingSequence(pSequence);
	if (Inventory())
		Inventory()->InformLeavingSequence(pSequence);
	while (pScriptData->nav.dRule_WallSplat.Length() && pScriptData->nav.dRule_WallSplat[0].m_bTempRule)
		pScriptData->nav.dRule_WallSplat.Remove(0);
	CheckSequenceExitTriggers(pSequence);
	for (int i = 0; i < m_eventManagers.Length(); ++i)
		m_eventManagers[i]->ExitSequence(slot);
	m_buddyCharacterID = 0;
}














void ICharacter::Event_HearNoise(TEventParams_HearNoise& params) // FUNCTION: SHH 0x105219a0 // FUNCTION: SHH360 0x825310f0
{
}


void ICharacter::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x105219b0 // FUNCTION: SHH360 0x8253cfc8
{
	if (m_bInvincible)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
		return;
	}
	if (AI())
		AI()->Event_TakeDamage(params);
	if (!CanDieFromDamage(params.m_pDamage))
		params.m_bDestroyObject = false;
}





void ICharacter::Event_ScriptFrame(int frame) // FUNCTION: SHH 0x10521960 // FUNCTION: SHH360 0x825310d8
{
	STD_XBOX_ONLY(ASSERT(0);)































	STD_PC_ONLY(ASSERT(0);)
}





void ICharacter::Event_DestroyedObject(IObject* pObject) // FUNCTION: SHH 0x10521a60 // FUNCTION: SHH360 0x825310f8
{
}











void ICharacter::Event_KilledEnemy(ICharacter* pEnemy) // FUNCTION: SHH 0x10521a70 // FUNCTION: SHH360 0x82531100
{
	PlayDialogLine("KIL", 0, false, false, 0);
}



bool ICharacter::IsThreadPlaying(int thread) // FUNCTION: SHH 0x10521aa0 // FUNCTION: SHH360 0x82531128
{
	return TGO::Interface_DialogueEngine()->IsThreadPlaying(thread);
}



void ICharacter::Event_InitiateDeathFade() // FUNCTION: SHH 0x10521ac0 // FUNCTION: SHH360 0x8253d078
{
	m_health.isDead = true;






	ICharacter* pKiller = rtti_cast<ICharacter>(TGO::GetObject(DLG.m_lastHitBy, false));
	if (pKiller)
	{
		pKiller->Event_KilledEnemy(this);
		if (!m_notifiedKillerOfDeath)
		{
			m_notifiedKillerOfDeath = true;
		}
	}

	if (!m_bCinematicDeath)
	{
		if (m_fadeTime >= 0.0f)
		{
			Render_InitiateFadeSequence(1.0f, 0.0f, m_fadeTime, 1);
		}

		if (GetAI())
			GetAI()->Enable(false);
		if (m_pInventory && TGO::GetPlayer() != this)
			Inventory()->DropAll();
	}



}




void ICharacter::Event_InitiateDeath(TEventParams_InitiateDeath& params) // FUNCTION: SHH 0x10521be0 // FUNCTION: SHH360 0x8253d190
{
	if (m_isDeathInitiated)
		return;
	if (m_bCinematicDeath)
	{
		params.m_disallow = true;
		SendTrigger(m_pTriggerWhenDead, false);
	}
	IObject::Event_InitiateDeath(params);
	if (m_pTriggerWhenNoHealth)
	{
		SendTrigger(m_pTriggerWhenNoHealth, false);
		m_pTriggerWhenNoHealth = NULL;
	}
	if (m_pTriggerWhenDying)
		SendTrigger(m_pTriggerWhenDying, false);
	if (TGO::GetPlayer() && DLG.m_lastHitBy == TGO::GetPlayer()->GetID())
	{
		if (m_pTriggerWhenDyingFromPlayer)
			SendTrigger(m_pTriggerWhenDyingFromPlayer, false);
	}
}






void ICharacter::Respawn(TEventParams_Die& params) // FUNCTION: SHH 0x10521d80 // FUNCTION: SHH360 0x82537d18
{
	TMatrix4 newPosition; newPosition = Mtx_GetWorld();
	newPosition.rl.Set(0.0f, 0.0f, 0.0f);
	Teleport(newPosition, false, true, true, false, true, true);
	m_script->Anim_SetSpeed(1.0f, 0);
	TriggerToSequence(this, "Idle", 0.0f, 0, false, 1.0f, false);
	m_health.current = 25.0f;
	m_health.isDead = false;
	params.m_allowDeath = false;
	Render_InitiateFadeSequence(0.0f, 1.0f, 1.0f, 1);
	m_isDeathInitiated = false;
	m_delayDestroy = 0.0f;
	m_deathCountdown = 0.0f;
	m_script->Phys_ScaleMyGravity(1.0f);
	m_script->CharacterBound_ResetParams();
	Phys_SetDeathCollision(false);
}









void ICharacter::KilledByDebugCommand() // FUNCTION: SHH 0x10521ee0 // FUNCTION: SHH360 0x8253d2e8
{
	if (m_pTriggerWhenDying)
		SendTrigger(m_pTriggerWhenDying, false);
}



void ICharacter::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x10521f30 // FUNCTION: SHH360 0x8254f9e8
{

	if (TGO::MPServerOrClient())
	{
		Respawn(params);
		return;
	}



	Phys_RemoveController();

	m_health.isDead = true;

	IObject::Event_Die(params);

	ExecuteScript(TIDStringLiteral("Killed"), 0.0f, 0);

	if (TGO::GetPlayer() == this && !TGO::GodMode())
		DieAsPlayer(params);
}
void ICharacter::Event_Delete() // FUNCTION: SHH 0x10522020 // FUNCTION: SHH360 0x82531160
{

	TAITools::HandleDeadAI(GetAI(), false);



	if (Inventory())
		Inventory()->DeleteAll();

	Phys_RemoveController();




#ifdef _XBOX
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->BindToStream(this, INPUT_STREAM_INVALID);
#else
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->BindToStream(this, 4);
#endif

	IObject::Event_Delete();
}


void ICharacter::Object_Remove() // FUNCTION: SHH 0x105220b0 // FUNCTION: SHH360 0x82537e50
{
	if (m_pMesh && m_pMesh->m_pModel.CanBeStreamed())
	{
		TResource_Base* pResourceInstance = m_pMesh->m_pModel.GetResourceBase();
		pResourceInstance->m_filename = TIDString("");
	}

	IObject::Object_Remove();

	if (!m_templateForCharacterManager || gGame->m_pManager_Map->IsReinitializing())
	{
		Warning(WARNING_Programming, TErrorString("Character '%s' (id=%d) is being destroyed in-level, but this is used as a template for the character manager!  If the character manager using this template tries to spawn a character it will cause trouble.", GetScriptName(), id));
	}

	if (IStandard->base.pIF->pStaticParams->dumpData)
	{
		if (GetAI())
			GetAI()->Event_Delete();

		if (!pState || pState->m_idxCinematic == -1)
			DumpData();
	}
}


void ICharacter::DumpData() // FUNCTION: SHH 0x10522280 // FUNCTION: SHH360 0x82548a20
{
	if (TGO::GetPlayer() == this)
		return;

	if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);

	TAITools::HandleDeadAI(GetAI(), true);

	m_wounds.Reset();

	delete m_lastReaction;
	m_lastReaction = 0;

	delete m_pInventory;
	m_pInventory = 0;

	m_pBoneInfo = 0;
	m_pLoadInfo = 0;

	DumpCapsules();

	m_worldCollisionRep = 0;

	if (pScriptData)
	{
		for (int i = 0; i < pScriptData->interact.pDodgeTable.Length(); ++i)
			TDodgeTable::Uncache(pScriptData->interact.pDodgeTable[i], true);
		pScriptData->interact.pDodgeTable.Clear();

		for (int i = 0; i < pScriptData->interact.pReactTable.Length(); ++i)
			TReactionTable::Uncache(pScriptData->interact.pReactTable[i], true);
		pScriptData->interact.pReactTable.Clear();

		for (int i = 0; i < pScriptData->interact.pAttackTable.Length(); ++i)
			TAttackTable::Uncache(pScriptData->interact.pAttackTable[i], true);
		pScriptData->interact.pAttackTable.Clear();

		TReactionTable::Uncache(pScriptData->interact.pGrappleTable, true);
		TReactionTable::Uncache(pScriptData->interact.pBodyTable, true);
	}

	if (pState)
	{
		delete pState;
		pState = 0;
	}

	delete pScriptData;
	pScriptData = 0;

	delete m_pFootstepManager;
	m_pFootstepManager = 0;

	IFXHandleManager::ReleaseOwnedHandles(GetID());

	if (m_pMesh)
	{
		if (!PlayingCinematic())
		{
			delete m_pMesh;
			m_pMesh = 0;
		}
		else
		{
			IStreamedCinematicManager::AddDeletableMesh(m_pMesh);
			m_pMesh = 0;
		}
	}

	ClearAndDelete(m_eventManagers);
	m_eventManagers.Reset();

	if (DLG.m_charTable)
	{
		delete [] DLG.m_charTable;
		DLG.m_charTable = 0;
	}

	delete m_profile;
	m_profile = 0;
}











void ICharacter::PlayFootstep(const char* footstepType, const char* option, const TIDString& boneName, float volume, float range, const float pitch) // FUNCTION: SHH 0x10522880 // STUB: SHH360 0x82537fb8
{
	if (m_pFootstepManager)
	{
		static const TBaseProperty* pMaterial = 0;
		static TVector vPositionAtLastLinetrace = TVector::ZERO;

		float distSq = (Mtx_GetPosition() - vPositionAtLastLinetrace).LengthSquared();
		if (distSq > 576.0)
		{
			TCollision coll;
			TMatrix4 boneWTM;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), TAnimationAPI::Skel_GetBoneIndex(m_pMesh->GetSkelInst(), boneName), boneWTM);

			TVector up = Mtx_GetWorld().ry;
			if (TGO::TestCollision_LineTrace(coll, boneWTM.rl + up * 32.0f, boneWTM.rl + up * -32.0f, 0.0f, 4, 0, 0))
			{
				pMaterial = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(coll.m_surfaceMaterialId);
			}
			if (pMaterial)
			{
				m_pFootstepManager->Play(pMaterial->m_name, *m_footstepState, option, boneName, volume, range, pitch);
			}
			vPositionAtLastLinetrace = Mtx_GetPosition();
		}
	}
}

















void ICharacter::PlayLoopingFootstep(const char* loopID, const char* footstepType, const char* option, const TIDString& boneName, float volume, float range) // FUNCTION: SHH 0x10522dc0 // FUNCTION: SHH360 0x82531200
{
	if (m_pFootstepManager)
		m_pFootstepManager->PlayLooping(loopID, TIDStringLiteral("Default"), footstepType, option, boneName, volume, range);
}

void ICharacter::StopLoopingFootstep(const char* loopID) // FUNCTION: SHH 0x10522e60 // FUNCTION: SHH360 0x82531288
{
	if (m_pFootstepManager)
		m_pFootstepManager->StopLooping(loopID);
}

void ICharacter::Event_Footstep(unsigned int nType) // FUNCTION: SHH 0x10522e90 // FUNCTION: SHH360 0x825312a0
{
}

























bool ICharacter::Event_Timer(const TEventParams_Timer& params) // FUNCTION: SHH 0x10522ea0 // FUNCTION: SHH360 0x825433a8
{
	switch (params.handle)
	{
	case CHARTIMER_TELEPORT_TARGETRELATIVE:

		UnGhost();
		Teleport_TargetRelative(m_aTeleportTargetRelativeData.nTargetID, m_aTeleportTargetRelativeData.fDistance, m_aTeleportTargetRelativeData.fAngle, m_aTeleportTargetRelativeData.fAngleFOV, 0);
		m_aTeleportTargetRelativeData.nTargetID = 0;
		break;

	case CHARTIMER_TELEPORT_TARGETPOINT:

		UnGhost();
		Teleport_ToTargetPoint(0.0f);
		break;
	}


	return false;
}








#ifdef _XBOX
void ICharacter::Event_ReceivedMessage_Script(TScriptMessage* pMessage) // FUNCTION: SHH360 0x825312a8
{
	ASSERTMSG(pMessage->m_Size, TErrorString("Size of message structure must be initialized"));
}
#endif


const char* ICharacter::Cine_GetScriptName() // FUNCTION: SHH 0x10522ff0 // FUNCTION: SHH360 0x82531328
{	return pBaseInformation ? pBaseInformation->m_ScriptName : ""; }
bool ICharacter::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x10523030 // FUNCTION: SHH360 0x82531348
{	return nType == 20007 || nType == 20005 || nType == 1007 || nType == 20004 || nType == 20003 || nType == 20006 || nType == 10001 || IObject::Cine_IsEventTypeSupported(nType); }
bool ICharacter::Cine_IsPlaying() // FUNCTION: SHH 0x105230b0 // FUNCTION: SHH360 0x825313b8
{	return m_bExternalCineControlled || IObject::Cine_IsPlaying(); }
bool ICharacter::Cine_IsOnSpline() // FUNCTION: SHH 0x105230f0 // FUNCTION: SHH360 0x82531400
{	return m_bExternalCineControlledOnSpline || IObject::Cine_IsOnSpline(); }
bool ICharacter::IsAICinematicDisabled() // FUNCTION: SHH 0x10523130 // FUNCTION: SHH360 0x82531448
{	return Cine_IsPlaying() || (!m_bAIEnabledDuringCutscenes && TGO::Cine_IsCutsceneRunning()); }
bool ICharacter::IsAIGotoAllowed() // FUNCTION: SHH 0x10523190 // FUNCTION: SHH360 0x825314b8
{	return !Cine_IsPlaying(); }
TVector ICharacter::GetTranslation(scripting::TSequence* pSequence) // FUNCTION: SHH 0x10523270 // FUNCTION: SHH360 0x82538220
{	TVector translation(0.0f, 0.0f, 0.0f); return translation; }










#ifndef _XBOX
void ICharacter::Event_ReceivedMessage_Script(TScriptMessage* pMessage) // FUNCTION: SHH 0x10522f40
{
	ASSERTMSG(pMessage->m_Size, TErrorString("Size of message structure must be initialized"));
}
#endif
void ICharacter::Cine_AdjustAnimationSpeed(float fElapsed) { // FUNCTION: SHH 0x105231c0 // FUNCTION: SHH360 0x825314f0
	STD_XBOX_ONLY(ASSERTMSG(m_pCinematics, TErrorString("NULL m_pCinematics. Internal Error. Tell Michel."));)































	STD_PC_ONLY(ASSERTMSG(m_pCinematics, TErrorString("NULL m_pCinematics. Internal Error. Tell Michel."));)
}

void ICharacter::Cine_Tick(float fElapsed) // FUNCTION: SHH 0x105232e0 // FUNCTION: SHH360 0x82538238
{
	if (IStandard->base.pIF->pStaticParams->disableNPC && TGO::GetPlayer() != this)
		return;
	IObject::Cine_Tick(fElapsed);
	if (Cine_IsPlaying() && !Ghosted() && !Disabled())
	{
		if (m_pCinematics && m_pCinematics->IsTransformationApplicable())
			Cine_AdjustAnimationSpeed(fElapsed);
		if (m_cineSaveInfo.bInitialized)
		{
			m_scaleGravity = 0.0f;
			Phys_SetEnvironCollisions(false);
			pScriptData->m_pTargetFinder->SetTarget(0);
			SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		}
	}
}








void ICharacter::Event_CutSceneStart() // FUNCTION: SHH 0x10523440 // FUNCTION: SHH360 0x8254fad0
{
	if (pState->IsCurCategory(7))
		if (!pState->IsCurCategory(2))
			if (TGO::GetPlayer() != this)
			{


				ExecuteScript(TIDStringLiteral("CallReturnFromCommittedState"), 0.0f, 0);
			}
}




void ICharacter::Event_CutSceneStop() // FUNCTION: SHH 0x10523500 // FUNCTION: SHH360 0x82531570
{
}


void ICharacter::Event_CineStart(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x10523510 // FUNCTION: SHH360 0x82538350
{
	if (!m_cineSaveInfo.bInitialized)
	{
		m_cineSaveInfo.bInitialized = true;
		m_cineSaveInfo.bAnimTranslate = (pScriptData->flags & 8) != 0;
		m_cineSaveInfo.fScaleGravity = m_scaleGravity;
		m_scaleGravity = 0.0f;
		m_cineSaveInfo.bEnvironCollisions = Phys_SetEnvironCollisions(false);
	}
	if (m_UseHiResShadows && m_pMesh && m_pMesh->m_pModel.IsPtrValid())
		m_pMesh->m_pModel->EnableHiResSunLighting();
	if (pCapsules)
		pCapsules->Ghost();
	IObject::Event_CineStart(cine);
}

















void ICharacter::Event_CineEnd() // FUNCTION: SHH 0x10523640 // FUNCTION: SHH360 0x82538448
{
	if (pCapsules)
		pCapsules->UnGhost();
	if (m_cineSaveInfo.bInitialized)
	{
		m_scaleGravity = m_cineSaveInfo.fScaleGravity;
		Phys_SetEnvironCollisions(m_cineSaveInfo.bEnvironCollisions || TGO::GetPlayer() == this);
		m_cineSaveInfo.bInitialized = false;
	}
	m_intendedFacingDir = Mtx_GetWorld().rz;
	if (m_UseHiResShadows && m_pMesh && TGO::GetPlayer() != this && m_pMesh->m_pModel.IsPtrValid())
		m_pMesh->m_pModel->DisableHiResSunLighting();
	IObject::Event_CineEnd();
}



























void ICharacter::DieAsPlayer(TEventParams_Die& params) // FUNCTION: SHH 0x10523790 // FUNCTION: SHH360 0x82531578
{
	if (m_physicsRep && m_physicsRep->GetCharacterProxy())
		m_physicsRep->GetCharacterProxy()->SetEnabled(false);

	TGO::PlayerDeathReload("");
}



void ICharacter::DeathBegin(float delayTime) // FUNCTION: SHH 0x10523800 // FUNCTION: SHH360 0x825315c8
{
	if (m_bInvincible)
		return;

	m_health.current = 0.0f;
	m_deathCountdown = delayTime;
}

void ICharacter::InstantKill(IObject* pKilledBy) // FUNCTION: SHH 0x10523840 // FUNCTION: SHH360 0x8253d348
{
	if (m_bInvincible)
		return;
	m_health.current = 0.0f;
	if (m_script)
		m_script->StopFX();
	if (this == TGO::GetPlayer())
	{
		TEventParams_Die params;
		params.m_pKilledBy = NULL;
		params.m_allowDeath = true;
		params.m_pDamage = NULL;
		Event_Die(params);
		return;
	}
	float fadeTime = m_fadeTime;
	for (int i = 0; i < m_dFadeSequence.Length(); ++i)
	{
		if (m_dFadeSequence[i].flags & 1)
		{
			fadeTime = m_dFadeSequence[i].total - m_dFadeSequence[i].elapsed;
			if (fadeTime > m_fadeTime)
				fadeTime = m_fadeTime;
		}
	}
	if (m_physicsRep && m_physicsRep->GetCharacterProxy())
		m_physicsRep->GetCharacterProxy()->SetEnabled(false);
#ifndef _XBOX
	TAITools::HandleDeadAI(GetAI(), false);
#endif
	if (m_delayDestroy != -1.0)
	{
		TGO::Object_DestroyDelayed(this, m_delayDestroy + fadeTime + 0.1f, TGDamage());
	}
}

















void ICharacter::Teleport(const TMatrix4& matrix, bool affectRotation, bool affectCamera, bool bClearSequence, bool onGround, bool removeController, bool bNotifyAI) // FUNCTION: SHH 0x10523ab0 // FUNCTION: SHH360 0x8254fb60
{
	if (GetInteractiveMesh())
		Event_IMSInterrupt();

	if (pScriptData->m_pTargetHomer)
		pScriptData->m_pTargetHomer->UnlockTarget();

	TVector origPos = Mtx_GetWorld().rl;
	SetAverageVelocity(TVector(0.0f, 0.0f, 0.0f));
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));

	TMatrix4 finalMatrix;
	if (affectRotation)
	{
		finalMatrix = matrix;
		m_intendedFacingDir = matrix.rz;
	}
	else
	{
		finalMatrix = Mtx_GetWorld();
		finalMatrix.rl = matrix.rl;
	}

	SetOldLocation(finalMatrix.rl);
	SetAverageVelocity(TVector(0.0f, 0.0f, 0.0f));
	Mtx_SetWorldNoInterp(finalMatrix, true);

	if (m_worldCollisionRep)
		m_worldCollisionRep->Teleport(Mtx_GetWorld().rl);

	if (removeController)
		Phys_RemoveController();

	if (affectCamera && this == TGO::GetPlayer())
		TGO::ResetCamera(0.0f);

	if (bNotifyAI && ai)
		ai->Event_Teleport();

	if (bClearSequence)
	{
		pScriptData->Activation_Push("ICharacter::Teleport");
		ExecuteScript(TIDStringLiteral("TeleportedToGround"), 0.0f, 0);
		pScriptData->Activation_Pop();
	}

	if (m_pMesh)
		m_pMesh->StopPositioningUsingAHO();

	if (!Ghosted())
		UpdateDistanceToGround();

	if (m_DistanceToGround < 2.0f)
	{
		m_DistanceToGround = 0.0f;
		pScriptData->flags |= 1;
		pScriptData->pState->pLocals->bOnSolidGround = true;
		pScriptData->pState->pLocals->bOnSlopingGround = false;
	}
	else
	{
		pScriptData->flags &= ~1;
		pScriptData->flags &= ~0x400;
	}

	if (m_physicsRep)
	{
		const TArray<physics::TPhantom*>& phantoms = GetPhysics()->GetPhantoms();
		for (int i = 0; i < phantoms.Length(); ++i)
		{
			physics::TPhantom* pPhantom = phantoms[i];
			pPhantom->Teleport(Mtx_GetWorld(), true);
		}
	}
}


















void ICharacter::Teleport_TargetRelative(unsigned int nTargetID, float distance, float targetAngle, float angleFOV, int nDelayTicks) // FUNCTION: SHH 0x10524050 // FUNCTION: SHH360 0x8253d4f0
{
	if (nDelayTicks)
	{
		m_aTeleportTargetRelativeData.nTargetID = nTargetID;
		m_aTeleportTargetRelativeData.fDistance = distance;
		m_aTeleportTargetRelativeData.fAngle = targetAngle;
		m_aTeleportTargetRelativeData.fAngleFOV = angleFOV;

		TGO::CreateObjectTimer(this, 1, (int)(TTickTime::TicksToTime(nDelayTicks) * 1000.0f), false);
		Ghost();
		return;
	}

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(nTargetID, false));
	if (pTarget)
	{

		TVector vTargetFacing = pTarget->Mtx_GetWorld().rz;
		vTargetFacing.y = 0.0f;
		vTargetFacing = vTargetFacing.Normal();

		float angle = targetAngle + (TGO::Rand(1.0f) - 0.5f) * angleFOV;

		TRotation rot(TVector(0.0f, 1.0f, 0.0f), targetAngle);
		TMatrix3 tmFacing = TRotation(TVector(0.0f, 1.0f, 0.0f), angle).ToMatrix();


		TVector vTargetDestination = pTarget->Mtx_GetPosition() + (tmFacing * vTargetFacing) * distance;


		vTargetDestination = Phys_GetGroundPosition(vTargetDestination);





		bool bTeleportOK = false;
#ifdef _XBOX
		ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
		if (CheckTeleportOK(pTarget, this, vTargetDestination))
		{
			bTeleportOK = true;
		}
		else
		{

			tmFacing = TRotation(TVector(0.0f, 1.0f, 0.0f), angle + 90.0f).ToMatrix();
			vTargetDestination = Phys_GetGroundPosition(pTarget->Mtx_GetPosition() + (tmFacing * vTargetFacing) * distance);






			ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
			if (CheckTeleportOK(pTarget, this, vTargetDestination))
			{
				bTeleportOK = true;
			}
			else
			{

				tmFacing = TRotation(TVector(0.0f, 1.0f, 0.0f), angle - 90.0f).ToMatrix();
				vTargetDestination = Phys_GetGroundPosition(pTarget->Mtx_GetPosition() + (tmFacing * vTargetFacing) * distance);






				ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
#else

		ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
		if (CheckTeleportOK(pTarget, this, vTargetDestination)) {
			bTeleportOK = true;
		}
		else {
			tmFacing = TRotation(TVector(0.0f, 1.0f, 0.0f), angle + 90.0f).ToMatrix();
			vTargetDestination = Phys_GetGroundPosition(pTarget->Mtx_GetPosition() + (tmFacing * vTargetFacing) * distance);
#endif
#ifdef _XBOX
				if (CheckTeleportOK(pTarget, this, vTargetDestination)) {
					bTeleportOK = true;
				} else {
					tmFacing = TRotation(TVector(0.0f, 1.0f, 0.0f), angle + 180.0f).ToMatrix();
					vTargetDestination = Phys_GetGroundPosition(pTarget->Mtx_GetPosition() + (tmFacing * vTargetFacing) * distance);
					ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
#else
			ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
			if (CheckTeleportOK(pTarget, this, vTargetDestination))
			{
				bTeleportOK = true;
			}
			else
			{

				tmFacing = TRotation(TVector(0.0f, 1.0f, 0.0f), angle - 90.0f).ToMatrix();
				vTargetDestination = Phys_GetGroundPosition(pTarget->Mtx_GetPosition() + (tmFacing * vTargetFacing) * distance);






				ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
				if (CheckTeleportOK(pTarget, this, vTargetDestination))
				{
					bTeleportOK = true;
				}
				else
				{


					tmFacing = TRotation(TVector(0.0f, 1.0f, 0.0f), angle + 180.0f).ToMatrix();
					vTargetDestination = Phys_GetGroundPosition(pTarget->Mtx_GetPosition() + (tmFacing * vTargetFacing) * distance);






					ASSERTMSG((vTargetDestination).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (vTargetDestination).x, (vTargetDestination).y, (vTargetDestination).z, __LINE__, __FILE__));
#endif
					bTeleportOK = CheckTeleportOK(pTarget, this, vTargetDestination);
				}
			}
		}
		if (bTeleportOK)
		{

			TMatrix4 tmTeleport(true);
			tmTeleport.rl = vTargetDestination;
			tmTeleport.rz = pTarget->Mtx_GetPosition() - vTargetDestination;
			tmTeleport.rz.y = 0.0f;
			tmTeleport.rz.Normalize();
			tmTeleport.rx = tmTeleport.ry % tmTeleport.rz;
			Teleport(tmTeleport, true, false, false, false, true, true);
		}
	}
}

void ICharacter::Teleport_ToTargetPoint(float fDelayTime) // FUNCTION: SHH 0x10525a60 // FUNCTION: SHH360 0x8253de60
{
	if (fDelayTime > 0.0)
	{
#ifdef _XBOX
		TGO::CreateObjectTimer(this, 2, (int)(fDelayTime * 1000.0f), false);
#else
		TGO::CreateObjectTimer(this, 2, (int)(fDelayTime * 1000.0), false);
#endif
		Ghost();
		return;
	}

	if (m_dTeleportTarget.Length() == 0)
		return;

	int nIx = -1;
	switch (m_nTeleportBehavior)
	{
	case TELEPORT_SEQUENTIAL:
		m_nLastTeleportIx++;
		if (m_nLastTeleportIx >= m_dTeleportTarget.Length())
			m_nLastTeleportIx = 0;
		nIx = m_nLastTeleportIx;
		break;

	case TELEPORT_RANDOM:
		nIx = TGO::RandInt(m_dTeleportTarget.Length());
		break;

	case TELEPORT_CLOSEST_TO_PLAYER:
		{
			float fNearest = 1e38f;
			for (int ii = 0; ii < m_dTeleportTarget.Length(); ii++)
			{
				float fDist = (Mtx_GetPosition() - m_dTeleportTarget[ii]->Mtx_GetPosition()).Length();
				if (fNearest > fDist)
				{
					fNearest = fDist;
					nIx = ii;
				}
			}
		}
		break;

	case TELEPORT_FARTHEST_FROM_PLAYER:
		{
			float fNearest = -1.0f;
			for (int ii = 0; ii < m_dTeleportTarget.Length(); ii++)
			{
				float fDist = (Mtx_GetPosition() - m_dTeleportTarget[ii]->Mtx_GetPosition()).Length();
				if (fNearest > fDist)
				{
					fNearest = fDist;
					nIx = ii;
				}
			}
		}
		break;
	}

	if (nIx >= 0)
		m_dTeleportTarget[nIx]->TeleportCharacter(this, false);
}

bool ICharacter::GetSequenceByDescription(TString& output, const TString& input) // FUNCTION: SHH 0x10525d80 // FUNCTION: SHH360 0x82545fe0
{
	if (input.IsEmpty() || !pBaseInformation)
		return false;

	TArray<TString> names;
	TArray<const char*> desc;
	for (int i = 0; i < names.Length(); ++i)
	{
		if (input == TString(desc[i]))
		{
			output = names.At(i);
			return true;
		}
	}
	return false;
}

void ICharacter::Ghost() // FUNCTION: SHH 0x10525f10 // FUNCTION: SHH360 0x825315e8
{
	if (Ghosted())
		return;

	if (m_script)
		m_script->StopFX();

	IObject::Ghost();

	if (pCapsules)
		pCapsules->Ghost();

	if (Inventory())
		Inventory()->Ghost();
	SetCombatBoundsEnabled(false);

	if (m_worldCollisionRep)
		m_worldCollisionRep->Disable();
}

void ICharacter::UnGhost() // FUNCTION: SHH 0x10525ff0 // FUNCTION: SHH360 0x825460f8
{
	if (!Ghosted())
		return;

	IObject::UnGhost();

	if (m_pNavMeshBlocker)
	{
		m_pNavMeshBlocker->UpdateOnce();
		m_pNavMeshBlocker->UpdateOn();
	}

	if (m_initialAnimationDesc.IsEmpty())
	{
	}
	else
	{
		TString sequence;
		if (GetSequenceByDescription(sequence, m_initialAnimationDesc))
			TriggerToSequence(this, sequence.GetBufPtr(), 0.0f, 0, false, 1.0f, false);
	}
	m_initialAnimationDesc = "";

	if (pCapsules && !Cine_IsPlaying() && !IStreamedCinematicManager::IsStreamingCinePlaying())
	{
		if (m_pMesh)
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), m_vRndBoundOffset);
		pCapsules->UnGhost();
	}

	if (ai)
		ai->Event_UnGhost();

	if (Inventory())
		Inventory()->UnGhost();

	if (m_script)
		m_script->StartFX();

	SetCombatBoundsEnabled(true);

	if (!m_health.isDead && !(m_health.current <= 0.0))
	{
		if (m_physicsRep)
			GetPhysics()->EnableAllCollision(true);
#ifdef _XBOX
	}
	if (m_worldCollisionRep)
		m_worldCollisionRep->Enable();
#else
		if (m_worldCollisionRep)
			m_worldCollisionRep->Enable();
	}
#endif
}

void ICharacter::Trigger() // FUNCTION: SHH 0x105262a0 // FUNCTION: SHH360 0x825316c8
{
	IObject::Trigger();
	if (m_sleepData.Asleep())
	{
		Sleep_Set(false);
	}
}

scripting::TSequence* ICharacter::FindSequence(const char* name) const // FUNCTION: SHH 0x105262e0 // FUNCTION: SHH360 0x82531710
{
	return m_script->FindSequence(name);
}

scripting::TSequence* ICharacter::FindSequence(const TIDString name) const // FUNCTION: SHH 0x10526300 // FUNCTION: SHH360 0x82531718
{
	return m_script->FindSequence(name);
}

bool ICharacter::IsInSequence(const TIDString name) const // FUNCTION: SHH 0x10526360 // FUNCTION: SHH360 0x82531760
{
	return pState->IsInSequence(name);
}

bool ICharacter::TriggerToSequence(IInstance* pCaller, const char* pSequenceName, float tweenTime, unsigned int skip, bool bDelayTransition, float speedScale, bool allowSelfTrans) // FUNCTION: SHH 0x105263d0 // FUNCTION: SHH360 0x825317b0
{
	if (Disabled())
		return false;

	scripting::TSequence* pSequence = FindSequence(pSequenceName);

	if (!pSequence)
		return false;


	int nTweenTicks = (int)(tweenTime * TTickTime::m_tps);

	m_script->ExecuteTransition(pSequence, nTweenTicks, skip, 0, 6, 0.0f, false, allowSelfTrans);
	return true;
}

bool TGCharConditionChecker::Check(const TAttackInfo* pAttack, const TReactionRule* pReaction, unsigned int hitLoc) const // FUNCTION: SHH 0x1053b290 // FUNCTION: SHH360 0x82538748
{	return pChar->m_script->IsMoveConditionMet(pReaction->flagConditions, pReaction->GetDamage(pAttack), hitLoc, pAttack->stunDamage); }
float ICharacter::GetScriptEditorTick() const // FUNCTION: SHH 0x10526570 // FUNCTION: SHH360 0x82531978
{	return TInGameSequenceEditor::Instance()->GetTickTime(); }
void ICharacter::Momentum_Clear() // FUNCTION: SHH 0x105265a0 // FUNCTION: SHH360 0x82543448
{	pScriptData->physical.dQueuedMomentum.Clear(); }












bool ICharacter::TriggerToSequence(scripting::TSequence* pSequence, float tweenTime, unsigned int skip, bool bDelayTransition, float speedScale) // FUNCTION: SHH 0x10526460 // STUB: SHH360 0x82531868
{	if (Disabled())
		return false;
	ASSERTMSG(tweenTime <= 1.01f, TErrorString("Tween Time (%.2f) is greater than 1 second - you probably are thinking that this is ticks.", tweenTime));
	int nTween = static_cast<int>(tweenTime * TTickTime::m_tps);
	m_script->ExecuteTransition(pSequence, nTween, skip, 0, 6, 0.0f, false, false);
	return true;
}

void ICharacter::Momentum_ConvertOldSystem(bool horiz, bool vert) // FUNCTION: SHH 0x105265d0 // FUNCTION: SHH360 0x8254c078
{
	IObject* pAttacker = TGO::GetObject(m_unconvertedMomentumAttacker, false);
	if (!pAttacker)
		return;
	if (m_unconvertedMomentumVector.IsZero())
		return;
	if (pState->IsCurCategory(4))
	{
		m_unconvertedMomentumVector.Normalize();
		m_unconvertedMomentumVector *= m_unconvertedMomentumBlockValue;
	}
	if (!(pScriptData->flags & 1) || (vert && m_unconvertedMomentumVector.y > 0.0f))
	{
		const TMatrix4& attackerMatrix = pAttacker->Mtx_GetWorld();
		AddVelocity(attackerMatrix.rx * m_unconvertedMomentumVector.x +
			attackerMatrix.ry * m_unconvertedMomentumVector.y +
			attackerMatrix.rz * m_unconvertedMomentumVector.z);
		STD_XBOX_ONLY(ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (GetVelocity()).x, (GetVelocity()).y, (GetVelocity()).z, __LINE__, __FILE__));)


































		STD_PC_ONLY(ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (GetVelocity()).x, (GetVelocity()).y, (GetVelocity()).z, __LINE__, __FILE__));)
	}
	else
	{
		TVector momentum_z = Mtx_GetWorld().rl - pAttacker->Mtx_GetWorld().rl;
		momentum_z.y = 0.0f;
		momentum_z.Normalize();
		TVector momentum_y(0.0f, 1.0f, 0.0f);
		TVector momentum_x = momentum_y % momentum_z;


		TVector momentum_sum = momentum_x * m_unconvertedMomentumVector.x + momentum_z * m_unconvertedMomentumVector.z;

		float magnitude = momentum_sum.Normalize();


		float tStrength = magnitude / m_characterParams.nMomentum_Strong_Veloc;
		if (tStrength > 1.0f)
			tStrength = 1.0f;

		int iTickStart = (int)((m_characterParams.nMomentum_Delay_Max - m_characterParams.nMomentum_Delay_Min) * tStrength) + m_characterParams.nMomentum_Delay_Min;
		int iTickDuration = (int)((m_characterParams.nMomentum_Time_Max - m_characterParams.nMomentum_Time_Min) * tStrength) + m_characterParams.nMomentum_Time_Min - iTickStart;

		TArray<TVector> dMotion;
		for (int i = 0; i < iTickStart; i++)
			dMotion.Add(TVector(0.0f, 0.0f, 0.0f));

		for (int i = 0; i < iTickDuration; i++)
		{
			float tRelative = (float)i / (float)iTickDuration;
			float tUse;
			if (tRelative >= m_characterParams.nMomentum_Peak_Veloc_Time)
				tUse = (1.0f - tRelative) / (1.0f - m_characterParams.nMomentum_Peak_Veloc_Time);
			else
				tUse = tRelative / m_characterParams.nMomentum_Peak_Veloc_Time;

			float velocity = magnitude * MSqrt(tUse);
			dMotion.Add(momentum_sum * (velocity * TTickTime::m_tickTime));
		}


		int iDst = pScriptData->physical.dQueuedMomentum.Length() - 1;
		int iSrc = 0;
		while (iSrc < dMotion.Length())
		{
			if (iDst >= 0)
			{
				pScriptData->physical.dQueuedMomentum[iDst] += dMotion[iSrc];
				iDst--;
			}
			else
				pScriptData->physical.dQueuedMomentum.InsertAtIndex(0, dMotion[iSrc]);

			iSrc++;
		}
	}
	m_unconvertedMomentumVector.Zero();
	m_unconvertedMomentumBlockValue = 0.0f;
	m_unconvertedMomentumAttacker = 0;
}

void ICharacter::Rumble(const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range) // FUNCTION: SHH 0x105273b0 // FUNCTION: SHH360 0x825319a0
{
	static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->PlayRumble(TInputStreamId(inputId), pName, time, fadeUpTime, fadeDownTime, bLoop, rumbleSource, range);
}
void ICharacter::StopRumble(const char* pName) // FUNCTION: SHH 0x10527410 // FUNCTION: SHH360 0x82531a18
{
	static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->StopRumble(TInputStreamId(inputId), pName);
}
bool ICharacter::GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info) // FUNCTION: SHH 0x10527450 // FUNCTION: SHH360 0x8253e090
{
	if (!pSequence)
		return false;
	scripting::TScrSequenceInstanceData* pData = m_script->GetSequenceData(pSequence->GetSeqIndex());
	return GetInfoByTable(pSequence, info, m_script->m_attackTable[pData->tableIndex]);
}
void ICharacter::Stun_Change(float amount) // FUNCTION: SHH 0x105274e0 // FUNCTION: SHH360 0x82531a68
{
	if (amount < 0.0)
	{
		amount *= m_StunDamageMultiplier;
	}
	m_StunCurrentPoints += amount;
	if (m_StunCurrentPoints > m_StunMaxPoints)
	{
		m_StunCurrentPoints = m_StunMaxPoints;
	}
}
bool ICharacter::GetInfoByTable(const scripting::TSequence* pSequence, TAttackInfo& info, TAttackTable* pTable) // FUNCTION: SHH 0x10527570 // FUNCTION: SHH360 0x82531aa0
{
	if (!pTable)
		return false;
	scripting::TScrSequenceInstanceData* pData = m_script->GetSequenceData(pSequence->GetSeqIndex());
	if (pData->attackTableEntry == -1)
		return false;
	return pTable->Get(info, pData->attackTableEntry);
}
bool ICharacter::ModifyAttackerPowerLevel(ICharacter* pAttacker, int& powerLevel) // FUNCTION: SHH 0x105275e0 // FUNCTION: SHH360 0x82538560
{
	int newPower = powerLevel;
	if (pAttacker && pAttacker->m_setAttackPowerLevel)
		newPower = pAttacker->m_setAttackPowerLevel;
	if (pState->IsCurCategory(4))
	{
		newPower -= m_shiftDefenseBlockPowerLevel;
		if (pAttacker)
			newPower += pAttacker->m_shiftAttackBlockPowerLevel;
	}
	else
	{
		newPower -= m_shiftDefensePowerLevel;
		if (pAttacker)
			newPower += pAttacker->m_shiftAttackPowerLevel;
	}
	bool bModified = false;
	if (newPower != powerLevel)
	{
		newPower = MClamp(newPower, 1, 255);
		powerLevel = newPower;
		bModified = true;
	}
	return bModified;
}
enum { IMMUNITY_KEEP_ON_CLEAR = 0x10000000 };
void ICharacter::Immunity_Clear(unsigned int options) // FUNCTION: SHH 0x105276e0 // FUNCTION: SHH360 0x82546340
{
	for (int n = m_dImmunity.Length() - 1; n >= 0; --n)
	{
		if (options == 0)
		{
			if (!(m_dImmunity[n].m_immunityOptions & IMMUNITY_KEEP_ON_CLEAR))
				m_dImmunity.Remove(n);
		}
		else
		{
			if (m_dImmunity[n].m_immunityOptions & options)
				m_dImmunity.Remove(n);
		}
	}
}
TImmunityEntry* ICharacter::Immunity_Check(int powerLevel, int rankFlags, ICharacter* pAttacker) // FUNCTION: SHH 0x10527790 // FUNCTION: SHH360 0x8253e128
{
	TImmunityEntry* pResult = NULL;
	float minDamage = 1.0e38f;
	for (int i = 0; i < m_dImmunity.Length(); ++i)
	{
		if (powerLevel <= m_dImmunity[i].m_immunityLevel &&
			(!m_dImmunity[i].m_immunityRankFlags || (m_dImmunity[i].m_immunityRankFlags & rankFlags)) &&
			(!pAttacker || !m_dImmunity[i].m_immuneToSpecificObject || m_dImmunity[i].m_immuneToSpecificObject == pAttacker->GetID()) &&
			m_dImmunity[i].m_immunityDamagePercent <= minDamage)
		{
			pResult = &m_dImmunity[i];
			minDamage = pResult->m_immunityDamagePercent;
		}
	}
	return pResult;
}
void ICharacter::Immunity_Add(const TImmunityEntry& immunity) // FUNCTION: SHH 0x105278f0 // FUNCTION: SHH360 0x8254c790
{
	for (int i = 0; i < m_dImmunity.Length(); ++i)
	{
		TImmunityEntry& entry = m_dImmunity[i];
		if (m_dImmunity[i].m_immunityLevel == immunity.m_immunityLevel &&
			m_dImmunity[i].m_immunityRankFlags == immunity.m_immunityRankFlags &&
			m_dImmunity[i].m_immunityOptions == immunity.m_immunityOptions)
		{
			m_dImmunity[i].m_immunityDamagePercent = immunity.m_immunityDamagePercent;
			m_dImmunity[i].m_immunityMomentumPercent = immunity.m_immunityMomentumPercent;
			m_dImmunity[i].m_pScript = immunity.m_pScript;
			m_dImmunity[i].m_bPlayReactions = immunity.m_bPlayReactions;
			return;
		}
	}
	m_dImmunity.Add(immunity);
}
bool ICharacter::QueryAttackerClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x10527a40 // FUNCTION: SHH360 0x8254fee8
{
	dList.Add(m_script->GetClassificationList());
	return false;
}

bool ICharacter::Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence) // FUNCTION: SHH 0x10527a70 // FUNCTION: SHH360 0x82555bb0
{

	if (m_bInvincible)
		return true;


	if (pState->IsCurCategory(26))
		return true;


	if (IStandard->base.pIF->pDynamicParams->noReactions)
		return true;


	if (!m_bReactionsInCinematics && TGO::Cine_IsCutsceneRunning())
		return true;

#ifdef _XBOX
	ASSERT(data.m_pDefender == this);

	if (TGO::GetPrimaryCharacter() == this && TGO::GodMode())
		return true;



	ICharacter* pAttacker = rtti_cast<ICharacter>(data.m_pAttacker);




	if (pAttacker && pAttacker != this && !pAttacker->pState->IsCurCategory(30) && IsAIControlled())
	{

		TAIBrain* pBrain = GetAI()->GetBrain();

		if (TAITools::CheckGuardLogic(GetAI()))
		{

			if (pState->IsCurCategory(18))
				return false;


			pBrain->Increment_BlockCount();
			if (pBrain->Get_BlockCount() < pBrain->Get_HitCountBeforeBlowback())
			{
				scripting::TSequence* guardSequence = m_script->FindSequence(GetAI()->GetAttributes()->Get_GuardSequence());
				ASSERTMSG(guardSequence != NULL, TErrorString("Guard Sequence %s can't be found.", GetAI()->GetAttributes()->Get_GuardSequence().ToCharPtr()));
				if (guardSequence)
					m_script->ExecuteTransition(guardSequence, 4, 4, 0, 6, 1.0f, false, true);
				pBrain->Increment_GuardErosionTimer(GetAI()->GetAttributes()->Get_GuardResetIncrementTime());
				if (pBrain->Get_GuardErosionTimer() > GetAI()->GetAttributes()->Get_GuardErosionTimeCap())
					pBrain->Set_GuardErosionTimer(GetAI()->GetAttributes()->Get_GuardErosionTimeCap());
#else
	ASSERT(data.m_pDefender == this);
	if (TGO::GetPrimaryCharacter() == this && TGO::GodMode())
		return true;
	ICharacter* pAttacker = rtti_cast<ICharacter>(data.m_pAttacker);
	if (pAttacker && pAttacker != this && !pAttacker->pState->IsCurCategory(30) && IsAIControlled())
	{
		TAIBrain* pBrain = GetAI()->GetBrain();
		if (TAITools::CheckGuardLogic(GetAI()))
		{
			if (pState->IsCurCategory(18))
				return false;
			pBrain->Increment_BlockCount();
			if (pBrain->Get_BlockCount() < pBrain->Get_HitCountBeforeBlowback())
			{
				scripting::TSequence* guardSequence = m_script->FindSequence(GetAI()->GetAttributes()->Get_GuardSequence());
#endif
#ifdef _XBOX
				return false;
			}
		}
		if (TAITools::CheckBlowbackLogic(GetAI())) {
			if (pState->IsCurCategory(18)) return false;
			GetAI()->GetAttackMgr()->ResetAutoBlockVars();
			scripting::TSequence* blowbackSequence = m_script->FindSequence(GetAI()->GetAttributes()->Get_BlowbackSequence());
			ASSERTMSG(blowbackSequence != NULL, TErrorString("Blowback Sequence %s can't be found.", GetAI()->GetAttributes()->Get_BlowbackSequence().ToCharPtr()));
#else


				ASSERTMSG(guardSequence != NULL, TErrorString("Guard Sequence %s can't be found.", GetAI()->GetAttributes()->Get_GuardSequence().ToCharPtr()));


				if (guardSequence)
					m_script->ExecuteTransition(guardSequence, 4, 4, 0, 6, 1.0f, false, true);





				pBrain->Increment_GuardErosionTimer(GetAI()->GetAttributes()->Get_GuardResetIncrementTime());


				if (pBrain->Get_GuardErosionTimer() > GetAI()->GetAttributes()->Get_GuardErosionTimeCap())
					pBrain->Set_GuardErosionTimer(GetAI()->GetAttributes()->Get_GuardErosionTimeCap());





				return false;
			}
		}


		if (TAITools::CheckBlowbackLogic(GetAI()))
		{
			if (pState->IsCurCategory(18))
				return false;
			GetAI()->GetAttackMgr()->ResetAutoBlockVars();
			scripting::TSequence* blowbackSequence = m_script->FindSequence(GetAI()->GetAttributes()->Get_BlowbackSequence());
			ASSERTMSG(blowbackSequence != NULL, TErrorString("Blowback Sequence %s can't be found.", GetAI()->GetAttributes()->Get_BlowbackSequence().ToCharPtr()));
#endif
			if (blowbackSequence) m_script->ExecuteTransition(blowbackSequence, 4, 4, 0, 6, 1.0f, false, true);
			return false;
		}
	}
	ICharacter* pAttackerCharacter = data.m_pAttacker ? data.m_pAttacker->GetAttackOwningCharacter() : NULL;
	if (!data.m_pAttackerCharacter) data.m_pAttackerCharacter = pAttackerCharacter;
	if (pAttackerCharacter && pAttackerCharacter->Cine_IsPlaying()) pAttackerCharacter->pScriptData->m_pTargetFinder->SetTarget(GetID());
	if (++m_hitsThisSequence > 1 && pState->IsCurCategory(20, 15)) return false;
	TMatrix4 transform; Matrix4Inverse(&transform, &data.m_pDefender->Mtx_GetWorld());
	TVector defenderLocalHitPos; Matrix4Transform(&defenderLocalHitPos, &transform, &data.m_attackerWorldPoint);
	TVector defenderLocalHitVelocity; Matrix3Transform(&defenderLocalHitVelocity, transform.Get_Matrix3(), &data.m_attackerWorldVelocity);
	const TRegisterCapsule* pDefenderCapsule = data.m_boneData.m_pDefenderCapsule;
	SetDialogHitZone(defenderLocalHitPos, pDefenderCapsule);
	unsigned int reactionPosition = data.m_pDefender->Reaction_QueryHitLocation(pAttackerCharacter, defenderLocalHitPos, defenderLocalHitVelocity, pDefenderCapsule);
	STD_XBOX_ONLY(ASSERTMSG(reactionPosition, TErrorString("Internal Error - Tell Michel Bad reactionPosition."));)


































	STD_PC_ONLY(ASSERTMSG(reactionPosition, TErrorString("Internal Error - Tell Michel Bad reactionPosition."));)

	data.m_reactionPosition = reactionPosition;




	TReactionExt reaction;
	reaction.Clear();


	TReactionDescDetailed saveState(TGO::GetDetailedReaction());
	TGO::GetDetailedReaction().Clear();



	bool bFound = false;
	TArray<TReactionGenericTable*> dTables;
	TArray<TString> dClassAttacker;








	if (data.m_pUseWeaponTable)
		dTables.Add(data.m_pUseWeaponTable);


	if (pAttackerCharacter)
	{
		for (int i = pAttackerCharacter->m_script->m_reactTable.Length() - 1; i >= 0; --i)
			dTables.Add(pAttackerCharacter->m_script->m_reactTable[i]);
	}





	if (data.m_pUseGrappleTable)
		dTables.Add(data.m_pUseGrappleTable);







	if (data.m_pSpecialReactionTable)
		dTables.Add(data.m_pSpecialReactionTable);
	if (pScriptData->interact.pBodyTable)
		dTables.Add(pScriptData->interact.pBodyTable);





	if (data.m_pAttacker)
		data.m_pAttacker->QueryReactionClassify(data.m_dReactionEntryNames);



	if (data.m_pAttacker)
		data.m_pAttacker->QueryAttackerClassify(dClassAttacker);


	if (data.m_pAttacker != pAttackerCharacter && pAttackerCharacter)
		pAttackerCharacter->QueryAttackerClassify(dClassAttacker);




	if (data.m_forceReactionName.Length())
		dClassAttacker.Add(data.m_forceReactionName);
















	TGCharConditionChecker aChecker;
	aChecker.pChar = this;


	TAttackInfo attackInfo;
	TAttackTable* pAttackTable = NULL;

	if (pAttackerCharacter && data.m_pAttackSequence)
	{
		const scripting::TScriptCharacter* pAttackerScript = pAttackerCharacter->m_script;






		int attackIndex = data.m_pAttackSequence ? data.m_pAttackerCharacter->pState->pInterpreter->GetSequenceData(data.m_pAttackSequence->GetSeqIndex())->attackTableEntry : -1;
		int tableIndex = data.m_pAttackSequence ? data.m_pAttackerCharacter->pState->pInterpreter->GetSequenceData(data.m_pAttackSequence->GetSeqIndex())->tableIndex : 0;




		int labelTable = 0;
		if (!data.m_attackerLabel.IsEmpty())
		{
			data.m_forceReactionName = data.m_attackerLabel;



			for (int i = pAttackerScript->m_attackTable.Length() - 1; i >= 0; --i)
			{
				attackIndex = pAttackerScript->m_attackTable[i]->GetIndexOf(TIDStringLiteral(data.m_attackerLabel.GetBufPtr()));
				if (attackIndex != -1)
				{
					labelTable = i; // never read: the attack table below comes from the sequence data (retail bytes)
					break;
				}
			}
		}


		{ TString sequenceName(data.m_pAttackSequence->GetName()); data.m_dReactionEntryNames.Add(sequenceName); }













		if (attackIndex != -1)
		{
			pAttackTable = pAttackerScript->m_attackTable.At(tableIndex);
			pAttackTable->Get(attackInfo, attackIndex);
		}
		else
		{
			attackInfo.damage = (short)data.m_damageOverride;
			data.m_damageOverride = 0.0f;
		}

		if (pAttackerCharacter && pAttackerCharacter->Inventory() && pAttackerCharacter->Inventory()->HeldItem() && pAttackerCharacter->Inventory()->HeldItem()->m_bIsUpgraded)
			attackInfo.damage += attackInfo.damage * 0.25f;


		attackInfo.rankFlags |= pAttackerCharacter->m_setAttackRankFlags;
		pAttackerCharacter->m_openLevel = attackInfo.aiTrans.open;






		for (int i = 0; i < dTables.Length(); ++i)
		{
			if (dTables[i]->Detect(data, reaction, reactionPosition, pScriptData->pState->CurCategoryWithOverrides(), &pAttackerCharacter->pScriptData->pState->CurCategoryWithOverrides(), dClassAttacker, m_script->GetClassificationList(), &attackInfo, aChecker))
				bFound = true;
		}



		if (dTables.Length() == 0)
			TGO::UIMessage(*TString("Object %s attacks character %s: no reaction table for attacker or body table for defender!", data.m_pAttacker->GetScriptName(), *m_script->GetClassificationList()[1]), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
	}
	else
	{
		for (int i = 0; i < dTables.Length(); ++i)
		{
			if (dTables[i]->Detect(data, reaction, reactionPosition, pScriptData->pState->CurCategoryWithOverrides(), NULL, dClassAttacker, m_script->GetClassificationList(), NULL, aChecker))
				bFound = true;
		}
	}





	pScriptData->Activation_Pop();


	ICharacter* pDefender = data.m_pDefender;


	if (!reaction.defender.reaction.IsEmpty())
	{
		const char* reactionName = *reaction.defender.reaction;
		scripting::TSequence* pSequence = FindSequence(reactionName);
		if (pSequence && pDefender->m_script->m_scriptData->pState->IsCategory(pSequence, 16) && pAttackerCharacter && pAttackerCharacter->GetAI() && !pAttackerCharacter->GetAI()->Targets(this, true))
		{
			TGO::GetDetailedReaction() = saveState;
			return false;
		}
	}








	if (reaction.defender.homing.nTicks == 0xFF)
		reaction.defender.homing.nTicks = 0;



	data.m_attackPowerLevel = attackInfo.powerLevel;
	int modifiedPowerLevel = attackInfo.powerLevel;
	bool bModifiedPowerLevel = ModifyAttackerPowerLevel(pAttackerCharacter, modifiedPowerLevel);

	if (!pAttackTable)
		modifiedPowerLevel = 2;



	pDefender->m_storedAttackPowerLevel = modifiedPowerLevel;





	int rankFlags = attackInfo.rankFlags;
	if (pAttackerCharacter)
		rankFlags |= pAttackerCharacter->m_setAttackRankFlags;




	TImmunityEntry* pImmunity = Immunity_Check(modifiedPowerLevel, rankFlags, pAttackerCharacter);

	if (pAttackerCharacter)
	{
		if (pAttackerCharacter->pState->IsCurCategory(3))
		{

			if (data.m_pAttacker->IsTypeOf(ICharacter::GetRTTI()) || data.m_pAttacker->IsTypeOf(ICharacterCapsules::GetRTTI()))
			{
				if (!TProjectileManager::GetInstance() || !TProjectileManager::GetInstance()->GetCollidingProjectileTemplate() || TProjectileManager::GetInstance()->GetCollidingObject() != pDefender)
				{


					if (pAttackerCharacter->m_lastHitBy == GetID() && !pAttackerCharacter->pState->IsCurCategory(39))
					{
						TGO::GetDetailedReaction() = saveState;
						return true;
					}
				}
			}
		}





		if (!pImmunity || pImmunity->m_bPlayReactions)
		{
			m_lastHitBy = pAttackerCharacter->GetID();
			pAttackerCharacter->m_lastGuyIHit = GetID();
		}





		if (pAttackerCharacter->m_bHitByFallingBody)
		{
			TGO::GetDetailedReaction() = saveState;
			return true;
		}




		if (pAttackerCharacter->pState->IsCurCategory(2) && pAttackerCharacter->pState->IsCurCategory(7))
			m_bHitByFallingBody = true;
	}





	if (pState->IsCurCategory(4))
		TGO::GetDetailedReaction().bHitBlockingCharacter = true;


	if (reaction.defender.damage == -1)
	{
		reaction.defender.damage = attackInfo.damage;
		reaction.defender.damageTicks = attackInfo.damageTicks;
		TGO::GetDetailedReaction().damage = attackInfo.damage;
		TGO::GetDetailedReaction().damageTicks = attackInfo.damageTicks;
		TGO::GetDetailedReaction().damage_table = pAttackTable;
	}
	else if (reaction.defender.damage < -1)
	{
		reaction.defender.damage = attackInfo.damage * -(reaction.defender.damage + 1) / 100;
		TGO::GetDetailedReaction().damage = reaction.defender.damage;
		TGO::GetDetailedReaction().damage_table = pAttackTable;
	}










	if (reaction.defender.stunDamage == -1)
	{
		reaction.defender.stunDamage = attackInfo.stunDamage;
		TGO::GetDetailedReaction().stunDamage = reaction.defender.stunDamage;
	}




	if (!reaction.defender.momentumData.bSpecified)
	{
		reaction.defender.momentumData = attackInfo.momentumData;
		TGO::GetDetailedReaction().momentumVector.Set(attackInfo.momentumData.x, attackInfo.momentumData.y, attackInfo.momentumData.z);
		TGO::GetDetailedReaction().momentumBlockValue = attackInfo.momentumData.block;
		TGO::GetDetailedReaction().momentum_table = pAttackTable;
	}



	if (reaction.defender.timingLengthMod < 0)
	{
		reaction.defender.timingLengthMod = attackInfo.timingLengthMod;
		TGO::GetDetailedReaction().lengthMod = attackInfo.timingLengthMod;
		TGO::GetDetailedReaction().lengthMod_table = pAttackTable;
	}
	if (reaction.defender.timingLengthMod2 < 0)
	{
		reaction.defender.timingLengthMod2 = attackInfo.timingLengthMod2;
		TGO::GetDetailedReaction().lengthModBlock = attackInfo.timingLengthMod2;
		TGO::GetDetailedReaction().lengthModBlock_table = pAttackTable;
	}

	if (reaction.effect.IsEmpty())
	{
		reaction.effect = attackInfo.fx;
		TGO::GetDetailedReaction().effect = reaction.effect;
		TGO::GetDetailedReaction().effect_table = pAttackTable;
	}
	if (reaction.woundDamageType.IsEmpty())
	{
		reaction.woundDamageType = attackInfo.woundDamageType;
		TGO::GetDetailedReaction().woundDamageType = reaction.woundDamageType;
		TGO::GetDetailedReaction().effect_woundDamageType = pAttackTable;
	}





	TGO::GetDetailedReaction().powerLevel = attackInfo.powerLevel;
	TGO::GetDetailedReaction().rankFlags = attackInfo.rankFlags;
	if (pAttackerCharacter)
		TGO::GetDetailedReaction().rankFlags |= pAttackerCharacter->m_setAttackRankFlags;
	TGO::GetDetailedReaction().powerLevel_table = pAttackTable;
	if (data.m_attackPowerLevel)
		TGO::GetDetailedReaction().powerLevel = data.m_attackPowerLevel;
	if (data.m_attackRankFlags)
		TGO::GetDetailedReaction().rankFlags |= data.m_attackRankFlags;
	if (bModifiedPowerLevel)
		TGO::GetDetailedReaction().modifiedPowerLevel = modifiedPowerLevel;
	if (data.m_forceReactionName.Length())
		TGO::GetDetailedReaction().moveTypes.Add(data.m_forceReactionName);
	else
		TGO::GetDetailedReaction().moveTypes = data.m_dReactionEntryNames;
	TGO::GetDetailedReaction().attackerClassTypes = dClassAttacker;
	TGO::GetDetailedReaction().defenderClassTypes = m_script->GetClassificationList();










	if (reaction.attacker.homing.nTicks == 0xFF)
		reaction.attacker.homing.nTicks = 0;
	if (reaction.attacker.tween < 0)
		reaction.attacker.tween = 0;
	if (reaction.attacker.skip < 0)
		reaction.attacker.skip = 0;
	if (reaction.attacker.damage < 0)
		reaction.attacker.damage = 0;
	if (reaction.attacker.timingLengthMod < 0)
		reaction.attacker.timingLengthMod = 0;
	if (reaction.attacker.timingLengthMod2 < 0)
		reaction.attacker.timingLengthMod2 = 0;
	if (reaction.defender.tween < 0)
		reaction.defender.tween = 0;
	if (reaction.defender.skip < 0)
		reaction.defender.skip = 0;
	if (reaction.defender.damage < 0)
		reaction.defender.damage = 0;
	if (reaction.defender.timingLengthMod < 0)
		reaction.defender.timingLengthMod = 0;
	if (reaction.defender.timingLengthMod2 < 0)
		reaction.defender.timingLengthMod2 = 0;
	if (reaction.defender.stunDamage < 0)
		reaction.defender.stunDamage = 0;
	if (!reaction.defender.momentumData.x && !reaction.defender.momentumData.y && !reaction.defender.momentumData.z)
		reaction.defender.momentumData.z = 1;




	if (!bFound)
	{
		TString errorMessage("Failed to find reaction in rule. Searches these tables: ");
		for (int i = 0; i < dTables.Length(); ++i)
		{
			TReactionGenericTable* pTable = dTables.At(i);
			errorMessage.Append(*pTable->pLockInfo->lockName);
			if (i < dTables.Length() - 1)
				errorMessage.Append(", ");
		}
		TGO::UIMessage(errorMessage, false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		TGO::GetDetailedReaction() = saveState;
		return false;
	}
	if (ppSequence)
		*ppSequence = m_script->FindSequence(*reaction.defender.reaction);
	reaction.pAttacker = data.m_pAttacker;
	reaction.pDefender = data.m_pDefender;
	TReactionDesc desc;
	const char* pHitLocation = THitLocations::FlagToName(reactionPosition);
	if (pHitLocation)
		desc.hitLocation = pHitLocation;
	else
		desc.hitLocation = THitLocations::FlagToNames(reactionPosition);
	if (data.m_forceReactionName.Length())
		desc.dReactionEntryNames.Add(data.m_forceReactionName);
	else
		desc.dReactionEntryNames = data.m_dReactionEntryNames;
	desc.attacker = dClassAttacker.Length() ? dClassAttacker[dClassAttacker.Length() - 1] : TString("None");
	desc.defender = m_script->GetClassificationList().Length() ? m_script->GetClassificationList()[m_script->GetClassificationList().Length() - 1] : TString("None");
	desc.reaction = reaction.defender.reaction;
	desc.reactionAttacker = reaction.attacker.reaction;
	desc.momentumX = reaction.defender.momentumData.x;
	desc.momentumY = reaction.defender.momentumData.y;
	desc.momentumZ = reaction.defender.momentumData.z;
	desc.momentumBlock = reaction.defender.momentumData.block;
	desc.damage = reaction.defender.damage;
	desc.damageTicks = reaction.defender.damageTicks;
	desc.stunDamage = reaction.defender.stunDamage;
	if (pAttackerCharacter)
	{
		TTableRep_MomentumAttack momentum = reaction.defender.momentumData; // the momentum and side vector below are computed and dropped (retail bytes)
		TVector dir = Mtx_GetPosition() - pAttackerCharacter->Mtx_GetPosition();
		dir.y = 0.0f;
		dir.Normalize();
		TVector up(0.0f, 1.0f, 0.0f);
		TVector side = up % dir;
		if (!momentum.x && !momentum.y && !momentum.z)
		{
			momentum.x = (short)dir.x;
			momentum.z = (short)dir.z;
		}
	}
	if (pImmunity && !pImmunity->m_bPlayReactions)
	{
		TGO::GetDetailedReaction().reaction = "--IMMUNE--";
		desc.reaction = "--IMMUNE--";
	}
	Reaction_Handle(params, reaction, reactionPosition, &data, pImmunity, data.m_damageType);
	if (!pImmunity || pImmunity->m_bPlayReactions)
	{
		if (!reaction.cueName.IsEmpty())
		{
			TString bank_name;
			TSoundAPI::GetSingleton()->PlayAndForget(bank_name, reaction.cueName, 0, &Mtx_GetWorld(), NULL);
		}
	}
	desc.modifiedDamage = TGO::GetDetailedReaction().modifiedDamage;
	TGO::UIAddReaction(desc);
	if (reaction.attacker.reaction.Length() && !pImmunity)
	{
		TReactionExt ext(reaction);
		ext.SwapDefenderAttacker();
		if (pAttackerCharacter)
			pAttackerCharacter->Reaction_Handle(params, ext, 0, NULL, NULL, 0);
	}
	if (pAttackerCharacter && !pAttackerCharacter->m_hitScriptExecute.IsEmpty())
	{
		if (!pAttackerCharacter->m_hitScriptTarget || (reaction.pDefender == TGO::GetObject(pAttackerCharacter->m_hitScriptTarget, false) && (!pImmunity || pImmunity->m_bPlayReactions)))
		{
			if (TAITools::ShouldAttack(pAttackerCharacter->GetAI(), reaction.pDefender->GetID(), true))
				pAttackerCharacter->ExecuteScript(pAttackerCharacter->m_hitScriptExecute, 0.0f, NULL);
		}
	}
	return true;


















}

void ICharacter::QueryAdditionalSimpleDebugInfo(TArray<TString>& dInfo) // FUNCTION: SHH 0x1052a760 // FUNCTION: SHH360 0x8254c990
{
	TAIBrain* brain = GetAI()->GetBrain();
	TString guardInfo("Guard Erosion Timer: %f [%f]", brain->Get_GuardErosionTimer(), GetAI()->GetAttributes()->Get_GuardErosionTimeCap());
	TString hitsInfo("Guard Hits: %d [%d]", brain->Get_HitsBlocked(), brain->Get_HitCountBeforeBlocking());
	TString blocksInfo("Blocks: %d [%d]", brain->Get_BlockCount(), brain->Get_HitCountBeforeBlowback());
	TString stunInfo("Stun %f", m_StunCurrentPoints);
	dInfo.Add(guardInfo);
	dInfo.Add(hitsInfo);
	dInfo.Add(blocksInfo);
	dInfo.Add(stunInfo);
}






void ICharacter::DoTableEffect(const TEventParams_Bump* params, const TReactionExt& reaction, const TAttackCollision* pAttackCollision) // FUNCTION: SHH 0x1052a900 // FUNCTION: SHH360 0x82538868
{
	const TAttackCollisionBoneData* pBoneData = pAttackCollision ? &pAttackCollision->m_boneData : NULL;

	TScriptFX::TCollisionInfo info;
	MemSet(&info, 0, sizeof(info));
	info.dataValid = params != NULL;
	if (params)
	{
		info.contactPoint = params->m_contactPoint;
		info.collisionNormal = params->m_normal;
	}

	if (!TScriptFX::SpawnParticleFX(reaction, pBoneData, info))
	{
		TString msg;
		TString msgError;
		TScriptFX::GetErrorMessage(msg);
		msgError.Set("ICharacter::DoTableEffect() IFXGroup Error: '%s': '%s'", reaction.effect.ToString().GetBufPtr(), msg.GetBufPtr());
		TGO::UIMessage(msgError, true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
	}
}




bool ICharacter::Reaction_Handle(const TEventParams_Bump* params, const TReactionExt& reaction, unsigned int hitLocation, const TAttackCollision* pAttackCollision, TImmunityEntry* pImmunity, int damageType) // FUNCTION: SHH 0x1052aae0 // STUB: SHH360 0x8254ff20
{
	if (!GetInteractiveMesh())
	{
		scripting::TSequence* pSeq = m_script->GetPrimarySequence();
		if (m_script->m_scriptData->pState->IsCategory(pSeq, 4))
			m_StunCurrentPoints -= reaction.defender.stunDamage * m_StunBlockDamagePercent * m_StunDamageMultiplier;
		else
			m_StunCurrentPoints -= reaction.defender.stunDamage * m_StunDamageMultiplier;
	}
	if (GetInteractiveMesh() && (!pImmunity || pImmunity->m_bPlayReactions))
		GetInteractiveMesh()->Interrupt();
	m_randomMomentumDirection = false;
	if (!m_lastReaction)
		m_lastReaction = new TReactionExt;
	*m_lastReaction = reaction;
	m_lastReactionPowerLevel = 1;
	scripting::TScriptCharacter* pScriptChar = m_script;
	TCharState* pCharState = pScriptData->pState;
	IObject* pAttacker = reaction.pAttacker;
	ICharacter* pAttackerChar = NULL;
	IObject* pAttackerOwner = NULL;
	if (reaction.pAttacker && reaction.pAttacker->GetAttackOwningCharacter())
		pAttackerOwner = reaction.pAttacker->GetAttackOwningCharacter();
	pAttackerChar = rtti_cast<ICharacter>(pAttackerOwner);
	if (pAttackerChar && pAttackerChar != this && pAttackerChar->pState->GetCurrentSequence())
	{
		TAttackInfo info;
		if (pAttackerChar->GetInfo(pAttackerChar->pState->GetCurrentSequence(), info))
			m_lastReactionPowerLevel = info.powerLevel;
		if (IsAIControlled())
		{
			TAIBrain* pBrain = GetAI()->GetBrain();
			pBrain->Increment_HitsBlocked(1);
			if (pBrain->Get_GuardErosionTimer() <= 0.0f)
				pBrain->Set_GuardErosionTimer(GetAI()->GetAttributes()->Get_GuardErosionTime());
			else
			{
				pBrain->Increment_GuardErosionTimer(GetAI()->GetAttributes()->Get_GuardResetIncrementTime());
				if (pBrain->Get_GuardErosionTimer() > GetAI()->GetAttributes()->Get_GuardErosionTimeCap())
					pBrain->Set_GuardErosionTimer(GetAI()->GetAttributes()->Get_GuardErosionTimeCap());
			}
		}
	}
	TString reactionString = reaction.defender.reaction;
	if (reactionString.Contains(','))
	{
		TArray<TString> dString;
		reactionString.GetDelimited(dString, ',', false);








































































		ASSERT(dString.Length()>= 2);





		int iRandom = rand() % dString.Length();
		reactionString = dString.At(iRandom);
	}
	scripting::TSequence* pReactSeq = m_script->FindSequence(reactionString.GetBufPtr());



	if (reaction.defender.homing.nTicks && pAttackerOwner && pReactSeq)
	{
		THoming homing;

		homing.idTarget = pAttackerOwner->id;



		homing.m_homeTime = reaction.defender.homing.nTicks * TTickTime::m_tickTime;
		homing.nDegsOffset = (reaction.defender.homing.offset * 360) / 256;

		if ((!pImmunity || pImmunity->m_immunityMomentumPercent > 0.0f || pImmunity->m_bPlayReactions) && homing.idTarget != reaction.pDefender->GetID())
		{



			reaction.pDefender->pScriptData->m_pTargetFinder->SetTarget(homing.idTarget);
			reaction.pDefender->pScriptData->m_pTargetHomer->LockOnTarget(homing);
		}
	}


	int lengthMod = reaction.defender.timingLengthMod;
	if (pReactSeq && m_script->m_scriptData->pState->IsCategory(pReactSeq, 4) && reaction.defender.timingLengthMod2 > 0)
		lengthMod = reaction.defender.timingLengthMod2;

	if (IsAIControlled() && pReactSeq && reaction.pDefender->m_script->m_scriptData->pState->IsCategory(pReactSeq, 4))
	{
		TAIBrain* pBrain = GetAI()->GetBrain();
		pBrain->Increment_BlockCount(1);
	}
	if (pReactSeq && reaction.pDefender->m_script->m_scriptData->pState->IsCategory(pReactSeq, 4) && Inventory() && Inventory()->HeldItem())
	{
		if (Inventory()->HeldItem())
		{
			IPickup* pHeldItem = Inventory()->HeldItem();
			TGDamage damage;

			damage.pObject = pAttackerChar;
			damage.pObjectAttacker = pAttackerChar;
			damage.damage = (float)reaction.defender.damage;





			TGO::Object_Damage(pHeldItem, damage);
		}
	}
	TGO::GetDetailedReaction().modifiedMomentumVector = TGO::GetDetailedReaction().momentumVector;


	TGO::GetDetailedReaction().modifiedMomentumBlockValue = TGO::GetDetailedReaction().momentumBlockValue;
	if (!pImmunity || pImmunity->m_immunityMomentumPercent > 0.0f || pImmunity->m_bPlayReactions)
	{



		m_unconvertedMomentumVector.Set((float)reaction.defender.momentumData.x, (float)reaction.defender.momentumData.y, (float)reaction.defender.momentumData.z);

		m_unconvertedMomentumBlockValue = (float)reaction.defender.momentumData.block;

		m_unconvertedMomentumAttacker = pAttackerOwner ? pAttackerOwner->GetID() : 0;
		if (pAttackerOwner)


			m_unconvertedMomentumAttackerMatrix = pAttackerOwner->Mtx_GetWorld();


		else


			m_randomMomentumDirection = true;


		if (pImmunity)
		{



			m_unconvertedMomentumVector *= pImmunity->m_immunityMomentumPercent;

			m_unconvertedMomentumBlockValue *= pImmunity->m_immunityMomentumPercent;



			TGO::GetDetailedReaction().modifiedMomentumVector = TGO::GetDetailedReaction().momentumVector * pImmunity->m_immunityMomentumPercent;
		}
	}

	bool bRet = true;


	if (reactionString.Length() && StrICmp(reactionString.GetBufPtr(), "NULL") != 0)
	{




		if (!pAttackCollision || pAttackCollision->m_haltTargetVelocity)


			SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		ICharacter* pDefender = reaction.pDefender;



		if (pAttackerChar)




			pAttackerChar->Event_GaveHit(pReactSeq, pDefender);
		if (reactionString.GetBufPtr()[0] == '*')
		{
			if (!pImmunity || pImmunity->m_bPlayReactions)
				ExecuteScript(TIDString(&reactionString[1]), 0.0f, NULL);
		}
		else if (pReactSeq && Event_PlayReaction(pAttackCollision, pReactSeq))
		{
			if (!pImmunity || pImmunity->m_bPlayReactions)
			{
				pScriptData->m_grappleManager->OnReaction(reaction);
				if (pReactSeq->GetBoneGroup())
					m_script->PlayLayeredSequence(pReactSeq->GetSeqIndex(), pReactSeq->GetBoneGroup(), reaction.defender.tween, reaction.defender.tween, 0, 0.0f, true);
				else
				{
					if (m_script->ExecuteTransition(pReactSeq, reaction.defender.tween, reaction.defender.skip, 0, 6, reaction.defender.blendWeight, false, true))
					{
						Event_ReactionTrans(pReactSeq);
						if (lengthMod > 0)
						{
							int modRange = pReactSeq->GetLengthModEnd() - pReactSeq->GetLengthModBegin();
							if (modRange > 0)
							{
								float trimTicks = (float)pReactSeq->GetSequenceTicks() / pReactSeq->GetDefaultSpeed() - (float)lengthMod;
								int maxTrim = modRange - pReactSeq->GetLengthModMin();
								if (trimTicks > (float)maxTrim)
									trimTicks = (float)maxTrim;
								float newModRange = (float)modRange - trimTicks;
								m_script->SetLengthModSpeed((float)modRange / newModRange);
							}
						}
					}
					else
						bRet = false;
				}
			}
		}
		else
		{
			TGO::UIMessage(TString("Couldn't find reaction sequence %s for character %s",
				reactionString.Length() ? reactionString.GetBufPtr() : "< UNKNOWN >",
				m_script->GetClassificationList().Length() >= 2 ? m_script->GetClassificationList().At(1).GetBufPtr() : "< UNKNOWN >").GetBufPtr(), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		}
	}






	if (pImmunity && pImmunity->m_pScript)


		ExecuteScript(TIDString(pImmunity->m_pScript), 0.0f, NULL);
	bool bDamageOverride = false;


	float damage = (float)reaction.defender.damage;


	if (pAttackCollision && pAttackCollision->m_damageOverride > 0.0f)
	{


		damage = pAttackCollision->m_damageOverride;














		bDamageOverride = true;
	}
	ModifyDamage(damage, pAttacker, pAttackerChar, damageType, hitLocation);















	if (pImmunity)
		damage *= pImmunity->m_immunityDamagePercent;
	DLG.m_lastHitDamage = damage;




	TGO::GetDetailedReaction().modifiedDamage = damage;
	int damageTicks = reaction.defender.damageTicks;
	if (bDamageOverride || damageTicks <= 0)
	{
		if (TGO::GetPlayer() != this || !(IStandard->base.pIF->pStaticParams->cheatsEnabled & 0x10))


			Health_Change(-damage, false, pAttacker);
	}


	if (damage > 0.0f && pAttackerChar)
	{
		TEventParams_CausedDamage causedParams;
		causedParams.m_pVictim = this;
		causedParams.m_pDamage = NULL;
		causedParams.m_amount = damage;
	}
	const TAttackCollisionBoneData* pBoneData = pAttackCollision ? &pAttackCollision->m_boneData : NULL;

	if (pBoneData && pScriptData->m_pLocalHealthManager && pBoneData->m_pDefenderCapsule && damage > 0.0f)
		pScriptData->m_pLocalHealthManager->UpdateHitPoints(pBoneData->m_pDefenderCapsule->pCreatedFrom->m_name, -damage);


	TScriptData_Damage damageData;
	damageData.m_attackerID = pAttackerChar ? pAttackerChar->GetID() : 0;
	damageData.m_defenderID = GetID();
	damageData.m_damage = (float)reaction.defender.damage;
	damageData.m_defenderCurrentHealth = m_health.current;
	damageData.m_willKill = (m_health.current - damage) <= 0.0f;
	damageData.m_hitLocation = hitLocation;
	damageData.m_pAttackCollision = pAttackCollision;
	m_script->Script_ExecuteScript(TIDString("DamageReceived"), &damageData);



	if (m_pTriggerWhenHit && reaction.defender.damage)
		SendTrigger(m_pTriggerWhenHit, false);

	DLG.m_lastHitBy = pAttackerChar ? pAttackerChar->GetID() : 0;
	if (pAttackCollision)
		Event_HitBy(*pAttackCollision);
	if (pAttackerChar)
		Event_HitBy(pAttackerChar);
	if (!pImmunity || pImmunity->m_bPlayReactions)
		DoTableEffect(params, reaction, pAttackCollision);

	if (!pAttackCollision)

		return bRet;
	bool bIsProjectile = pAttackCollision->m_pSpecialReactionTable && pAttackCollision->m_pSpecialReactionTable == TProjectileManager::GetInstance()->GetReactionTable();
	TVector impactNormal = -pAttackCollision->m_attackerWorldVelocity;
	impactNormal.Normalize();
	if (pAttackCollision->m_boneData.m_pDefenderCapsule)
	{
		if (bIsProjectile)
		{

			m_script->HandleWound((EAICharClass)-1, TIDString(TProjectileManager::GetInstance()->GetCollidingProjectileTemplate()->m_strName), pAttackCollision->m_reactionPosition, !reaction.woundDamageType.IsEmpty() ? reaction.woundDamageType : TIDStringLiteral("Undetermined"), pAttackCollision->m_boneData.m_pDefenderCapsule->boneIndex, pAttackCollision->m_attackerWorldPoint, impactNormal, pAttackCollision->m_attackPowerLevel);
		}
		else
		{
			ICharacter* pAttackerCharacter = rtti_cast<ICharacter>(pAttackCollision->m_pAttacker);
			if (pAttackerCharacter)
			{
				EAICharClass eClass = pAttackerCharacter->GetAI()->GetAttributes()->Get_CharClass();
				m_script->HandleWound(eClass, TIDString(), pAttackCollision->m_reactionPosition, !reaction.woundDamageType.IsEmpty() ? reaction.woundDamageType : TIDStringLiteral("Undetermined"), pAttackCollision->m_boneData.m_pDefenderCapsule->boneIndex, pAttackCollision->m_attackerWorldPoint, impactNormal, pAttackCollision->m_attackPowerLevel);
			}
			else
			{
				IWeapon* pWeapon = rtti_cast<IWeapon>(pAttackCollision->m_pAttacker);
				if (pWeapon)
				{
					ICharacter* pOwner = rtti_cast<ICharacter>(pWeapon->CharacterOwner());
					EAICharClass eClass = (EAICharClass)-1;
					if (pOwner)
						eClass = pOwner->GetAI()->GetAttributes()->Get_CharClass();
					m_script->HandleWound(eClass, TIDString(pWeapon->GetName()), pAttackCollision->m_reactionPosition, !reaction.woundDamageType.IsEmpty() ? reaction.woundDamageType : TIDStringLiteral("Undetermined"), pAttackCollision->m_boneData.m_pDefenderCapsule->boneIndex, pAttackCollision->m_attackerWorldPoint, impactNormal, pAttackCollision->m_attackPowerLevel);
				}
			}
		}
	}



























	return bRet;
}
void ICharacter::HandleRumble(IObject* pAttackObject, ICharacter* pAttackerCharacter, float damage) // FUNCTION: SHH 0x1052cbe0 // FUNCTION: SHH360 0x82531b98
{
#ifdef _XBOX
	if (pAttackerCharacter && pAttackerCharacter->inputId != INPUT_STREAM_INVALID && m_lastReactionPowerLevel > 1)
#else
	if (pAttackerCharacter && pAttackerCharacter->inputId < 4 && m_lastReactionPowerLevel > 1)
#endif
	{
		switch (m_lastReactionPowerLevel)
		{
		case 1:
		case 2:
			pAttackerCharacter->Rumble("Attack1", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
			break;
		case 3:
			pAttackerCharacter->Rumble("Attack2", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
			break;
		case 4:
		case 5:
			pAttackerCharacter->Rumble("Attack3", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
			break;
		}
	}
#ifdef _XBOX
	if (pAttackerCharacter != this && inputId != INPUT_STREAM_INVALID)
#else
	if (pAttackerCharacter != this && inputId < 4)
#endif
	{
		switch (m_lastReactionPowerLevel)
		{
		case 1:
			Rumble("Hit1", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
			break;
		case 2:
			Rumble("Hit2", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
			break;
		case 3:
			Rumble("Hit3", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
			break;
		case 4:
		case 5:
			Rumble("Hit4", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
			break;
		}
	}
}



void ICharacter::Event_HitByProjectile(IScriptProjectile* pProjectile, TImmunityEntry* pImmunity) // FUNCTION: SHH 0x1052cde0 // FUNCTION: SHH360 0x82531d10
{
}





unsigned int ICharacter::SetDialogHitZone(const TVector& defenderLocalHitPos, const TRegisterCapsule* pCapsule) // FUNCTION: SHH 0x1052cdf0 // FUNCTION: SHH360 0x82531d18
{
	unsigned int zone = (pCapsule && pCapsule->m_scriptDef) ? pCapsule->m_scriptDef->m_zone : 4;
	if (zone & 1)
	{
		if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p1)
			DLG.m_lastHitZone = HZ_Low;
		else if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p2)
			DLG.m_lastHitZone = HZ_Middle;
		else
			DLG.m_lastHitZone = HZ_Head;
	}
	else if (zone & 0xc0)
		DLG.m_lastHitZone = HZ_Head;
	else if (zone & 0x10)
		DLG.m_lastHitZone = HZ_Middle;
	else if (zone & 0x20)
		DLG.m_lastHitZone = HZ_Low;
	return DLG.m_lastHitZone;
}


bool ICharacter::Blocking() // FUNCTION: SHH 0x1052cf00 // FUNCTION: SHH360 0x8253e300
{
	if (pState->IsCurCategory(2) && !pState->IsCurCategory(4))
		return false;

	if (IsAIControlled() && AI() && !AI()->Blocking())
		return false;

	if (pState->IsCurCategory(4))
		return true;

	return false;
}


unsigned int ICharacter::Reaction_QueryHitLocation(ICharacter* attacker, const TVector& defenderLocalHitPos, const TVector& defenderLocalHitVelocity, const TRegisterCapsule* pCapsule) // FUNCTION: SHH 0x1052cfd0 // FUNCTION: SHH360 0x8253e3f8
{
	TVector normDefenderLocalHitPos(defenderLocalHitPos);
	normDefenderLocalHitPos.Normalize();
	TVector incomingVector = defenderLocalHitVelocity - normDefenderLocalHitPos;

	unsigned int zoneInfo = (pCapsule && pCapsule->m_scriptDef) ? pCapsule->m_scriptDef->m_zone : 0x10;
	unsigned int hitLocation = zoneInfo;

	if (zoneInfo & 1)
	{
		hitLocation &= ~1;
		if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p1)
		{
			m_dynamicHeightData.debugHitCount[0] = 60;
			hitLocation |= 0x20;
		}
		else if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p2)
		{
			m_dynamicHeightData.debugHitCount[1] = 60;
			hitLocation |= 0x10;
		}
		else
		{
			m_dynamicHeightData.debugHitCount[2] = 60;
			hitLocation |= 0x40;
		}
	}

	TVector n = TVector(incomingVector.x, 0.0f, incomingVector.z).Normal();
	hitLocation |= ConvertIncomingNormalToSide(n);

	if (Blocking())
		hitLocation |= 2;

	if (pState->IsCurCategory(9, 10))
	{
		hitLocation |= 4;
		if (defenderLocalHitVelocity.z < 0.0)
			hitLocation |= 0x80100;
		else
			hitLocation |= 0x800800;
	}

	return hitLocation;
}

















int ICharacter::ConvertIncomingNormalToSide(const TVector& n) // FUNCTION: SHH 0x1052d240 // FUNCTION: SHH360 0x82531df0
{

	unsigned int side = 0;
	if (n.z < -0.707f) side |= 0x100;
	else if (n.z > 0.707f) side |= 0x800;
	else if (n.x > 0.0f) side |= 0x200;
	else side |= 0x400;

	if (n.z < 0.0f) side |= 0x80000;
	else side |= 0x800000;
	return side;
}
bool ICharacter::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x1052d300 // FUNCTION: SHH360 0x82531e58
{
	return false;
}

void ICharacter::DeleteEventManagers() // FUNCTION: SHH 0x1052d310 // FUNCTION: SHH360 0x82546498
{
	ClearAndDelete(m_eventManagers);
}

bool ICharacter::Script_QueryDrawInfo(TString& dstName, int indexSubcategory, const TString& className) // FUNCTION: SHH 0x1052d330 // FUNCTION: SHH360 0x82531e60
{
	return true;
}




void ICharacter::Dynamic_Spawn(ICharacter* pSource) // FUNCTION: SHH 0x1052d340 // FUNCTION: SHH360 0x8253e620
{

	m_soundHandle = pSource->m_soundHandle;

	if (m_pTriggerWhenSpawned)
		SendTrigger(m_pTriggerWhenSpawned, false);
}

bool ICharacter::ObjectInFOV(IObject* pObject, float angleDirection, float angleRange, bool bUseHeadAlignment) // FUNCTION: SHH 0x1052d3b0 // FUNCTION: SHH360 0x825464a0
{
	if (!pObject)
		return false;
	TVector l = pObject->Mtx_GetWorld().rl;
	return VectorInFOVForScript(l, angleDirection, angleRange, bUseHeadAlignment);
}



#ifdef _XBOX
#define RADIANS_TO_DEGREES (57.29577951308232f)
#else
static const double RADIANS_TO_DEGREES = 57.29577951308232f;
#endif
bool ICharacter::VectorInFOVForScript(const TVector& target, float angleDirection, float angleRange, bool bUseHeadAlignment) // FUNCTION: SHH 0x1052d430 // FUNCTION: SHH360 0x82543490
{
	if (angleRange >= GCORE_REAL(360.0))
		return true;

	float hAngleRange = angleRange * GCORE_REAL(0.5);
	float minAngle = -hAngleRange;
	float maxAngle = hAngleRange;

	TVector delta = target - Mtx_GetWorld().rl;
	float angle = MATan(delta.x, delta.z) * RADIANS_TO_DEGREES;

	TVector path(Mtx_GetWorld().rz);
	if (bUseHeadAlignment)
	{
		TMatrix4 m;
		GetHeadBoneWorldMatrix(m);
		path = m.rz * -1.0f;
		path.y = 0.0f;
		path.Normalize();
	}

	float charAngle = MATan(path.x, path.z) * RADIANS_TO_DEGREES;
	float diffAngle = angle - charAngle;
	diffAngle = GCORE_REAL(360.0) - diffAngle;
	diffAngle -= angleDirection;

	while (diffAngle > GCORE_REAL(180.0))
		diffAngle -= GCORE_REAL(360.0);
	while (diffAngle < -GCORE_REAL(180.0))
		diffAngle += GCORE_REAL(360.0);

	if (minAngle <= diffAngle && maxAngle >= diffAngle)
		return true;

	return false;
}



















































TMatrix4 ICharacter::GetSightMatrix() // FUNCTION: SHH 0x1052d790 // FUNCTION: SHH360 0x82543668
{
	TMatrix4 headBone;
	if (!GetHeadBoneWorldMatrix(headBone))
		return Mtx_GetWorld();

	TMatrix4 sightMatrix;
	sightMatrix.rl = headBone.rl;
	sightMatrix.rz = headBone.rz * -1.0f;
	sightMatrix.rx = headBone.ry * -1.0f;
	sightMatrix.ry = headBone.rx * -1.0f;

	sightMatrix.rz += sightMatrix.ry * 0.24f;
	sightMatrix.rz.Normalize();
	sightMatrix.ry = sightMatrix.rz % sightMatrix.rx;
	sightMatrix.ry.Normalize();
	sightMatrix.rx = sightMatrix.ry % sightMatrix.rz;

	sightMatrix.rl += sightMatrix.ry * 5.0f;
	sightMatrix.rl += sightMatrix.rz * 2.0f;

	return sightMatrix;
}


bool ICharacter::VectorInFOV(const TVector& target, float horizontalFOV, float verticalFOV, bool bUseHeadAlignment) // FUNCTION: SHH 0x1052da10 // STUB: SHH360 0x82543958
{
	TVector toVector = target - Mtx_GetWorld().rl;
	toVector.Normalize();

	TVector sightPathZ(Mtx_GetWorld().rz);
	TVector sightPathX(Mtx_GetWorld().rx);
	TVector sightPathY(Mtx_GetWorld().ry);

	if (bUseHeadAlignment)
	{
		TMatrix4 sightMatrix = GetSightMatrix();
		toVector = target - sightMatrix.rl;
		toVector.Normalize();
		sightPathZ = sightMatrix.rz;
		sightPathX = sightMatrix.rx;
		sightPathY = sightMatrix.ry;
	}

	TVector toVectorInXZPlane = toVector & sightPathY;
	toVectorInXZPlane.Normalize();

	float horizontalDotP = toVectorInXZPlane ^ sightPathZ;
	float maxHorizontalDotP = MCos(horizontalFOV * 0.5 * (double)0.017453292519943295f);

	if (horizontalDotP < maxHorizontalDotP)
		return false;

	float XZLength = toVectorInXZPlane.Length();
	TVector YComponent = toVector | sightPathY;
	float YLength = YComponent.Length();
	float verticalAngle = tanf(YLength / XZLength) * (double)57.29577951308232f;

	if (verticalFOV * 0.5 < verticalAngle)
		return false;

	return true;
}

















void ICharacter::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x1052dd40 // FUNCTION: SHH360 0x82531e68
{
	IObject::GetAsTarget(aProspect, pTriggerer, aTransform);
	aProspect.type = GTARGETTYPE_CHARACTER;
}




bool ICharacter::GetCameraShotLocation(TMatrix4& m) // FUNCTION: SHH 0x1052dd70 // FUNCTION: SHH360 0x82543c90
{
	if (!pCapsules)
		return false;
	if (!pCapsules->GetCameraShotLocation(m))
		return GetHeadBoneWorldMatrix(m);
	return true;
}

#ifdef _XBOX
bool ICharacter::SetTargetingBone(short boneIndex) // FUNCTION: SHH360 0x82531ea0
{
	ASSERTMSG(boneIndex >= 0, TErrorString("Cannot find targeting bone %d. Targeting bone will not be changed!", boneIndex));

	if (boneIndex >= 0)

		m_idTargetingBone = boneIndex;


	return boneIndex >= 0;
}

bool ICharacter::SetTargetingBone(const char* name) // FUNCTION: SHH360 0x825389f8
{
	short boneIndex;

	GetBoneIndex(TIDStringLiteral(name), boneIndex);

	ASSERTMSG(boneIndex >= 0, TErrorString("Cannot find targeting bone %s. Targeting bone will not be changed!", name));

	if (boneIndex >= 0)

		m_idTargetingBone = boneIndex;


	return boneIndex >= 0;
}

void ICharacter::ResetTargetingBone() // FUNCTION: SHH360 0x82538aa8
{
	ASSERTMSG(m_pBoneInfo != NULL, "No bone info to reset the targeting bone to!");
#else



bool ICharacter::SetTargetingBone(short boneIndex) // FUNCTION: SHH 0x1052ddb0
{
	ASSERTMSG(boneIndex >= 0, TErrorString("Cannot find targeting bone %d. Targeting bone will not be changed!", boneIndex));

	if (boneIndex >= 0)

		m_idTargetingBone = boneIndex;


	return boneIndex >= 0;
}

bool ICharacter::SetTargetingBone(const char* name) // FUNCTION: SHH 0x1052de70
{
	short boneIndex;

	GetBoneIndex(TIDStringLiteral(name), boneIndex);

	ASSERTMSG(boneIndex >= 0, TErrorString("Cannot find targeting bone %s. Targeting bone will not be changed!", name));

	if (boneIndex >= 0)

		m_idTargetingBone = boneIndex;


	return boneIndex >= 0;
}

void ICharacter::ResetTargetingBone() // FUNCTION: SHH 0x1052df70
{
	ASSERTMSG(m_pBoneInfo != NULL, "No bone info to reset the targeting bone to!");
#endif
	if (m_pBoneInfo)

		GetBoneIndex(m_pBoneInfo->m_targetingBone, m_idTargetingBone);

}

bool ICharacter::GetBoneIndex(const TIDString& pBoneName, short& boneOut) // FUNCTION: SHH 0x1052e040 // FUNCTION: SHH360 0x82531f28
{

	if (!m_pMesh)
		return false;


	boneOut = static_cast<short>(TAnimationAPI::Skel_GetBoneIndex(m_pMesh->GetSkelInst(), pBoneName));
	return boneOut != -1;
}

bool ICharacter::GetBoneWorldMatrixByName(const TIDString& pBoneName, TMatrix4& m) // FUNCTION: SHH 0x1052e0a0 // FUNCTION: SHH360 0x8253e688
{
	short index;

	if (!m_pMesh || !m_pMesh->m_pModel.IsResourceValid() || !GetBoneIndex(pBoneName, index))
	{
		m = Mtx_GetWorld();
		return false;
	}

	return GetBoneWorldMatrixByIndex(index, m);
}

bool ICharacter::GetBoneWorldMatrixByIndex(short index, TMatrix4& m) // FUNCTION: SHH 0x1052e120 // FUNCTION: SHH360 0x8253e738
{
	if (!m_pMesh || !m_pMesh->m_pModel.IsResourceValid())
	{
		m = Mtx_GetWorld();
		return false;
	}



	int boneCount = 0;


	boneCount = TAnimationAPI::Skel_GetBoneCount(m_pMesh->GetSkelInst());

	if (index < 0 || index >= boneCount)
	{
		m = Mtx_GetWorld();
		return false;
	}

	TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), index, m);




	return true;
}
bool ICharacter::GetHeadBoneWorldMatrix(TMatrix4& m) // FUNCTION: SHH 0x1052e200 // FUNCTION: SHH360 0x8253e838
{

	short headBone = m_headtrackmgr.HeadBoneIndex();
	if (headBone >= 0 && m_pMesh && m_pMesh->m_pModel.IsResourceValid())
	{
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), headBone, m);
		return true;
	}
	else
	{

		m = Mtx_GetWorld();
		m.rl.y += m_primaryBoundHeight;
	}






	return false;
}
bool ICharacter::GetChestBoneWorldMatrix(TMatrix4& m) // FUNCTION: SHH 0x1052e2c0 // FUNCTION: SHH360 0x8253e8f0
{

	if (m_chestBoneIndex >= 0 && m_pMesh && m_pMesh->m_pModel.IsResourceValid())
	{
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), m_chestBoneIndex, m);
		return true;
	}
	else
	{

		m = Mtx_GetWorld();
		m.rl = TGO::GetEyeLocation(this);
	}

	return false;
}
bool ICharacter::GetTargetingBoneWorldMatrix(TMatrix4& m) // FUNCTION: SHH 0x1052e390 // FUNCTION: SHH360 0x8253e9d8
{
	if (m_pMesh && m_idTargetingBone >= 0 && m_pMesh->m_pModel.IsResourceValid())
	{
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), m_idTargetingBone, m);
		return true;
	}
	else
	{

		m = Mtx_GetWorld();
		m.rl = TGO::GetEyeLocation(this);
	}

	return false;
}

bool ICharacter::IsMoving(bool ignoreParent) // FUNCTION: SHH 0x1052e460 // FUNCTION: SHH360 0x8253eac0
{
	if (!ignoreParent)
	{

		if (Hier_GetParent() && m_parentMovement.IsNonZero())
			return true;


		if (GetAverageVelocity().LengthSquared() > 10.0)
			return true;
	}


	if (pState->IsCurCategory(_sqcat_idle, _sqcat_idletrans, _sqcat_notmoving))
		return false;

	return true;
}



bool ICharacter::CanPlayAmbientDialogue() // FUNCTION: SHH 0x1052e550 // FUNCTION: SHH360 0x82531fa8
{
	return !GetEnemy(true) || GetEnemy(true)->m_health.isDead || GetEnemy(true)->IsDeathInitiated();
}

bool ICharacter::IsCurrentState(const char* pszState) const // FUNCTION: SHH 0x1052e5d0 // FUNCTION: SHH360 0x8253ebb0
{
	if (!pState)
		return false;

	return StrICmp(m_script->GetCurrentState()->GetName(), pszState) == 0;
}
bool ICharacter::Condition_IsValid(const char* val) const // FUNCTION: SHH 0x1052e650 // FUNCTION: SHH360 0x82532040
{
	return false;
}

TAI* ICharacter::AI() // FUNCTION: SHH 0x1052e660 // FUNCTION: SHH360 0x8253ec38
{
	if (!ai) {
		return 0;
	}
	if (!ai->Enabled()) {
		return 0;
	}
	if (!IsAIControlled()) {
		return 0;
	}
	return ai;
}
bool ICharacter::IsAIControlled() const // FUNCTION: SHH 0x1052e6c0 // FUNCTION: SHH360 0x82538b50
{
#ifdef _XBOX
	if (inputId == INPUT_STREAM_INVALID)
#else
	if (inputId >= INPUT_STREAM_COUNT)
#endif
		return true;
	if (ExecutingGoto(0))
		return true;
	return false;
}


void ICharacter::EnableAI(bool fEnable) // FUNCTION: SHH 0x1052e700 // FUNCTION: SHH360 0x82532048
{
	if (ai) {
		ai->Enable(fEnable);
	}
}
bool ICharacter::ExecutingGoto(IObject* pGotoPt) const // FUNCTION: SHH 0x1052e730 // FUNCTION: SHH360 0x82532060
{
	if (!ai)
		return false;

	return ai->ExecutingGoto(pGotoPt);
}


bool ICharacter::AI_Init() // FUNCTION: SHH 0x1052e760 // STUB: SHH360 0x82532078
{





	ASSERTMSG(ai, "No AI was assigned for this character.");

	ai->Initialize(this);

	return true;
}
unsigned int ICharacter::GetTargetTypes() // FUNCTION: SHH 0x1052e820 // FUNCTION: SHH360 0x82532120
{
	if (TGO::GetPlayer() == this)
	{
		return GTARGETTYPE_CHARACTER | GTARGETTYPE_BREAKABLE;
	}
	else
	{
		return GTARGETTYPE_CHARACTER;
	}
}



void ICharacter::Health_InitialSetup(float health) // FUNCTION: SHH 0x1052e850 // FUNCTION: SHH360 0x82532160
{
	Health_InitialSetup(health, health);
}

void ICharacter::Health_InitialSetup(float Health, float Max) // FUNCTION: SHH 0x1052e880 // FUNCTION: SHH360 0x82532178
{
	if (m_health.isDead || m_isDeathInitiated)
		return;

	if (m_health.current == 0.0)
	{
		m_health.max = Max;
		m_health.current = Health;
	}
}



float ICharacter::Health_Get() const // FUNCTION: SHH 0x1052e8f0 // FUNCTION: SHH360 0x825321b0
{
	return m_health.current;
}

float ICharacter::Health_GetMax() const // FUNCTION: SHH 0x1052e910 // FUNCTION: SHH360 0x825321b8
{
	return m_health.max;
}

void ICharacter::Health_SetMax(float max) // FUNCTION: SHH 0x1052e930 // FUNCTION: SHH360 0x825321c0
{
	m_health.max = max;
}

void ICharacter::Health_SetAmount(float amt) // FUNCTION: SHH 0x1052e950 // FUNCTION: SHH360 0x825321c8
{
	if (m_bInvincible)
		return;

	if (amt < 0.0)
		amt = 0.0f;
	m_health.current = amt;
}

void ICharacter::Health_Change(float delta, bool overrideGodeMode, IObject* pAttacker) // FUNCTION: SHH 0x1052e9a0 // FUNCTION: SHH360 0x8253ecb0
{
	if (m_bInvincible)
		return;

	if (delta > 0.0)
	{
		m_health.current += delta;
		if (m_health.current > m_health.max)
			m_health.current = m_health.max;
	}
	else if (delta < 0.0)
	{
		if (!(TGO::GodMode() && TGO::GetPrimaryCharacter() == this))
		{
			delta *= pState->pLocals->damageScale;
			m_health.current += delta;

			TGDamage dmgAmount;
			dmgAmount.damage = -delta;
			dmgAmount.pObject = this;
			dmgAmount.pObjectAttacker = pAttacker;

			TEventParams_TakeDamage dmgParams;
			dmgParams.m_pAttacker = pAttacker;
			dmgParams.m_healthBefore = &m_health;
			dmgParams.m_healthAfter = &m_health;
			dmgParams.m_pDamage = &dmgAmount;
			dmgParams.m_bDestroyObject = false;

			if (GetAI())
				GetAI()->Event_TakeDamage(dmgParams);
		}
	}

	if (m_health.current <= m_lowHealthLevel && m_pTriggerWhenNoHealth)
	{
		SendTrigger(m_pTriggerWhenNoHealth, false);
		m_pTriggerWhenNoHealth = NULL;
	}
}

#ifdef _XBOX
TGMAttachment* ICharacter::Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition) // FUNCTION: SHH360 0x825321f0
{
	ASSERTMSG(0, "ICharacter::Attachment_Add is horribly broken.");
	return 0;
}

























TGMAttachment* ICharacter::Attachment_AddWorld(const TIDString& strName, const TMatrix4& worldPosition, short boneIndex) // FUNCTION: SHH360 0x82532268
{
	ASSERTMSG(0, "ICharacter::Attachment_AddWorld is horribly broken.");
#else

TGMAttachment* ICharacter::Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition) // FUNCTION: SHH 0x1052ebf0
{
	ASSERTMSG(0, "ICharacter::Attachment_Add is horribly broken.");
#endif
	return 0;
}

#ifdef _XBOX
TGMAttachment* ICharacter::Attachment_AddLocal(const TIDString& strName, const TMatrix4& localPosition, short boneIndex) // FUNCTION: SHH360 0x825322e0
{














	ASSERTMSG(0, "ICharacter::Attachment_AddLocal is horribly broken.");
	return 0;
}
#else


TGMAttachment* ICharacter::Attachment_AddWorld(const TIDString& strName, const TMatrix4& worldPosition, short boneIndex) // FUNCTION: SHH 0x1052ec90
{
	ASSERTMSG(0, "ICharacter::Attachment_AddWorld is horribly broken.");
	return 0;
}
#endif

ICharacter* ICharacter::GetEnemy(bool bIncludeSearchEnemy) // FUNCTION: SHH 0x1052ede0 // FUNCTION: SHH360 0x8253ee28
{
	if (TGO::GetPlayer() == this)
	{
		ICharacter* pEnemy = pScriptData->m_pTargetFinder->GetCharacterTarget();
		if (!AI() || !GetAI()->Targets(pEnemy, false))
		{
			pEnemy = NULL;
			const TArray<unsigned int>& dID = GetAI()->GetWorkingMemory()->GetCachedEnemies(GetAI());
			if (dID.Length())
				pEnemy = static_cast<ICharacter*>(TGO::GetObject(dID[0], false));
		}
		return pEnemy;
	}
	ICharacter* pEnemy = AI() ? GetAI()->Enemy() : NULL;
	return pEnemy;
}


#ifndef _XBOX
TGMAttachment* ICharacter::Attachment_AddLocal(const TIDString& strName, const TMatrix4& localPosition, short boneIndex) // FUNCTION: SHH 0x1052ed30
{
	ASSERTMSG(0, "ICharacter::Attachment_AddLocal is horribly broken.");
	return 0;
}
#endif
void ICharacter::FX_Init() // FUNCTION: SHH 0x1052edd0 // FUNCTION: SHH360 0x82532358
{
}


void ICharacter::GetCharacterAnimationData(const TString& scriptName, TArray<TString>& dName, TResourceManager* pRes) // FUNCTION: SHH 0x1052efa0 // FUNCTION: SHH360 0x82532360
{
}





void ICharacter::GetCharacterSequences(const TString& scriptName, TArray<const char*>& sequenceNames, TArray<const char*>& animationNames) // FUNCTION: SHH 0x1052efb0 // FUNCTION: SHH360 0x82548e50
{
	const scripting::TScriptCharacterSequenceInfo* info = GetScriptCharacterSequenceInfo();
	if (info)
	{
		int i = 0;
		while (info[i].name)
		{
			if (StrICmp(scriptName.GetBufPtr(), info[i].name) == 0)
			{
				int j = 0;
				if (info[i].sequences)
				{
					while (info[i].sequences[j])
					{
						sequenceNames.Add(info[i].sequences[j]);
						j++;
					}
				}
				else
				{
					sequenceNames.Add("None");
				}
			}
			i++;
		}
	}
	if (sequenceNames.Length() == 0)
	{
		sequenceNames.Add("None");
	}
	animationNames.Add("None");
}








void ICharacter::GetCharacterNames(TArray<const char*>& names) // FUNCTION: SHH 0x1052f0b0 // FUNCTION: SHH360 0x82548f48
{
	scripting::TScriptCharacterSequenceInfo* seqInfo = GetScriptCharacterSequenceInfo();
	if (seqInfo)
	{
		int i = 0;
		while (seqInfo[i].name)
		{
			names.Add(seqInfo[i].name);
			++i;
		}
	}
}





void ICharacter::GetScriptCharacterHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x1052f100 // FUNCTION: SHH360 0x82532368
{
	m_script->GetHierarchyNames(names);
}
void ICharacter::GetMeshAnimExpressionList(TArray<char const *>& names) // FUNCTION: SHH 0x1052f130 // FUNCTION: SHH360 0x82532380
{
}

bool ICharacter::GetMeshAnimFrameDescriptions(const TString& animName, TArray<char const *>& names) // FUNCTION: SHH 0x1052f140 // FUNCTION: SHH360 0x82532388
{
	return false;
}
bool ICharacter::Mtx_GetCapsuleMatrix(TMatrix4& world) // FUNCTION: SHH 0x1052f150 // FUNCTION: SHH360 0x82532390
{
	world = Mtx_GetWorld();
	return false;
}
bool ICharacter::BlockVelocityChanges() // FUNCTION: SHH 0x1052f180 // FUNCTION: SHH360 0x825323e8
{
#ifdef _XBOX
	if (inputId != INPUT_STREAM_INVALID)
#else
	if (inputId < INPUT_STREAM_COUNT)
#endif
		return false;

	if (!GetAI())
		return false;

	if (m_pPhysicsControl && m_pPhysicsControl->BlockVelocityChanges())
		return true;

	return false;
}


void ICharacter::ExecuteScript(const TIDString& ScriptName, float delayTime, void* pData) // FUNCTION: SHH 0x1052f1f0 // FUNCTION: SHH360 0x8254ca80
{
	if (ScriptName.IsEmpty())
		return;

	if (delayTime > 0.0f)
	{

		m_dDelayedScripts.Add(TDelayedScript(ScriptName, delayTime));
	}
	else
	{
		pState->ExecuteScript(ScriptName, pData);
	}
}

int ICharacter::FindCapsuleIndex(const TIDString& name) const // FUNCTION: SHH 0x1052f2c0 // FUNCTION: SHH360 0x8253eff0
{
	if (name.IsEmpty())
		return -1;

	const TArray<TRegisterCapsule>& capsules = pCapsules->m_dList;
	for (int i = 0; i < capsules.Length(); i++)
	{
		if (capsules[i].pCreatedFrom->m_name == name)
			return i;
	}
	return -1;
}
TRegisterCapsule* ICharacter::FindCapsule(const TIDString& name) // FUNCTION: SHH 0x1052f370 // FUNCTION: SHH360 0x8253f118
{
	if (name.IsEmpty())
		return 0;

	if (!pCapsules)
		return 0;

	TArray<TRegisterCapsule>& capsules = pCapsules->m_dList;
	for (int i = 0; i < capsules.Length(); i++)
	{
		if (capsules[i].pCreatedFrom->m_name == name)
			return &capsules.At(i);
	}

	return 0;
}
void ICharacter::RegisterBoneGroup(int slot, const char* boneGroupName) // FUNCTION: SHH 0x1052f430 // FUNCTION: SHH360 0x82532458
{
	m_pMesh->RegisterBoneGroup(slot, boneGroupName);
}



void ICharacter::UpdateCarryRule(int tween, bool bForceLayer) // FUNCTION: SHH 0x1052f460 // FUNCTION: SHH360 0x8253f1f0
{
	TMatrix4 tmAttachment;
	bool bLogCarryRules = IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->bDebugCarryRules;

	if (!Inventory())
		return;

	IPickup* pPickup = Inventory()->HeldItem();

	if (!pPickup)
		return;

	if (!pPickup->IsVisible())
		return;
	// Original quirk (R36): tmAttachment belongs to the disabled root-relative attachment code and is never used.
























	if (bLogCarryRules)
		Log(TString("Root Rel information missing on animation, picking a pickup Rule:"));

	if (!pPickup->Faded() && !pState->IsCurCategory(24))
	{
		for (int i = 0; i < pScriptData->nav.dRule_CarryRule.Length(); ++i)
		{
			TCharScript_Navigation::TRule_CarryRule& rule = pScriptData->nav.dRule_CarryRule[i];
			if (bLogCarryRules)
				Log(TString("evaluating rule: %s (anim: %s) ", rule.m_pItemName, rule.m_pSequence->GetAnimName()));



			const TBitField<96>& category = (pState->GetCurrentSequence() != pState->NextSequence()) ? pState->CategoryWithOverrides(pState->NextSequence()) : pState->CurCategoryWithOverrides();

			bool bMatch = false;
			// Script names compare without their class prefix letter (IPickup -> Pickup).
			if (rule.m_bRecursive)
			{
				for (TScriptDef* pDef = pPickup->GetScriptDef(); pDef; pDef = pDef->m_pScriptDefParent)
				{
					if (StrICmp(rule.m_pItemName, pDef->m_szScript + 1) == 0)
					{
						if (bLogCarryRules)
							Log(TString("\tMATCHED %s!", pDef->m_szScript + 1));

						bMatch = true;
					}
					else
					{
						if (bLogCarryRules)
							Log(TString("\tFAIL MATCH %s!", pDef->m_szScript + 1));
					}


					if (pDef->GetTypeInfo() == IPickup::GetRTTI())
						break;
				}
			}
			else if (StrICmp(rule.m_pItemName, pPickup->GetPickupRuleName()) == 0)
			{
				if (bLogCarryRules)
					Log(TString("\tMATCHED pPickup->GetPickupRuleName() %s!", pPickup->GetPickupRuleName()));

				bMatch = true;
			}
			else
			{
				if (bLogCarryRules)
					Log(TString("FAIL MATCH pPickup->GetPickupRuleName() %s!", pPickup->GetPickupRuleName()));
			}

			if (bMatch &&
				(rule.m_requiredCat.IsZero() || category.IsSet(rule.m_requiredCat)) &&
				(!rule.m_requiredState || (pScriptData->pState->GetCurrentStateId() & rule.m_requiredState)))
			{



				TCBoneGroup boneGroup = rule.m_boneGroup;


				if (boneGroup == CBG_UPPERBODY)
					boneGroup = CBG_BOTHARMS;

				if (bLogCarryRules)
					Log(TString("Playing Animation: %s boneGroup %d, speed: %.3f", rule.m_pSequence->GetAnimName(), boneGroup, rule.m_pSequence->GetDefaultSpeed()));


				break;
			}
		}
	}
}

localization::TText ICharacter::GetSpeakerName() // FUNCTION: SHH 0x1052fff0 // FUNCTION: SHH360 0x8253f720
{
	return m_pSpeakerName;
}

TVector ICharacter::GetAimAtPosition() // FUNCTION: SHH 0x10530060 // FUNCTION: SHH360 0x8253f748
{
	TMatrix4 aimMat;


	GetTargetingBoneWorldMatrix(aimMat);

	return aimMat.rl;
}


void ICharacter::GetAnimTime(float& time) const // FUNCTION: SHH 0x105300b0 // FUNCTION: SHH360 0x82532460
{
	pState->GetAnimTime(time);
#ifdef _XBOX
	float tickFraction = m_elapsedSinceTick / TTickTime::m_tickTime;
#else
	float tickFraction = (double)m_elapsedSinceTick / (double)TTickTime::m_tickTime;
#endif
	if ((int)time >= 0)
	{
		time = (int)time + tickFraction;
	}
	else if (m_script->GetTweenLength(0) != 0.0)
	{
		time = (int)time + (m_script->GetTweenElapsed(0) + tickFraction) / m_script->GetTweenLength(0);
	}
}


void ICharacter::Cinematic_Play(short idxBoneAnim) // FUNCTION: SHH 0x105301c0 // FUNCTION: SHH360 0x82538bb0
{


	TMatrix4 mWorld(true);

	Mtx_SetWorld(mWorld, true);

	pState->m_idxCinematic = idxBoneAnim;
	pScriptData->flags |= 8;
	pState->PushRunMode(3);
	m_applyGravity = false;
}
void ICharacter::Cinematic_Stop() // FUNCTION: SHH 0x10530250 // FUNCTION: SHH360 0x82532530
{
	pState->m_idxCinematic = -1;
	pState->PopRunMode();
	m_applyGravity = true;

	if (IStandard->base.pIF->pStaticParams->dumpData)
		if (WaitingForDeletion())
			DumpData();
}


void ICharacter::ApplyMomentumDistance(bool horiz, bool vert, float time, float power, float scale) // FUNCTION: SHH 0x105302d0 // STUB: SHH360 0x8253f798
{
	if (m_unconvertedMomentumVector.IsZero())
		return;

	if (pState->IsCurCategory(4))
	{
		m_unconvertedMomentumVector.Normalize();
		m_unconvertedMomentumVector *= m_unconvertedMomentumBlockValue;
	}

	m_unconvertedMomentumVector *= scale;

	TVector momentum_z;
	if (m_randomMomentumDirection)
		momentum_z = TGO::RandNormal();
	else
		momentum_z = Mtx_GetPosition() - m_unconvertedMomentumAttackerMatrix.rl;

	momentum_z.y = 0.0f;
	momentum_z.Normalize();

	TVector momentum_y(0.0f, 1.0f, 0.0f);
	TVector momentum_x = momentum_y % momentum_z;

	if (m_unconvertedMomentumVector.y > 0.0 && vert)
	{
		float gravity = m_scaleGravity * 384.0;
		float t = MSqrt(m_unconvertedMomentumVector.y * 2.0 / gravity);
		float vx = m_unconvertedMomentumVector.x * 0.5 / t;
		float vz = m_unconvertedMomentumVector.z * 0.5 / t;
		float vy = gravity * t;
		AddVelocity(momentum_x * vx + momentum_y * vy + momentum_z * vz);











































		ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", GetVelocity().x, GetVelocity().y, GetVelocity().z, __LINE__, __FILE__));
	}
	else
	{
		TVector applyVelocity = momentum_x * m_unconvertedMomentumVector.x + momentum_z * m_unconvertedMomentumVector.z;
		SetupPowerSlide(applyVelocity, time, power);
	}
}

void ICharacter::SetupPowerSlide(const TVector& distance, float time, float power) // FUNCTION: SHH 0x10530d60 // STUB: SHH360 0x82538c68
{
	ASSERTMSG((distance).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", distance.x, distance.y, distance.z, __LINE__, __FILE__));

	float totalDistance = distance.Length();
	if (totalDistance > 0.0)
	{
		TVector path = distance * (1.0 / totalDistance);
		float S = totalDistance;



























		ASSERT(time > 0.0f && power > 0.0f);
		float T = time;
		float n = power;
		float vo = (n + 1.0) * S / (T * n);
		AddVelocity(path * vo);
	}
	else
	{
		AddVelocity(TVector::ZERO);
	}
}
void ICharacter::BeginScriptProfiler(const char* name) // FUNCTION: SHH 0x10531030 // FUNCTION: SHH360 0x825325b0
{
	m_profile->m_scriptProfiler.BeginProfiler(name);
}
void ICharacter::EndScriptProfiler(const char* name) // FUNCTION: SHH 0x10531060 // FUNCTION: SHH360 0x825325c0
{
	m_profile->m_scriptProfiler.EndProfiler(name);
}
void ICharacter::Event_HeldItemPutAway(IPickup* pPickup) // FUNCTION: SHH 0x10531090 // FUNCTION: SHH360 0x825325d0
{
}
void ICharacter::Event_GaveHit(const scripting::TSequence* pSequence, ICharacter* pDefender) // FUNCTION: SHH 0x105310a0 // FUNCTION: SHH360 0x825325d8
{
	++m_hitsGivenThisSequence;
}
void ICharacter::BindSequenceTrigger(int objID, const scripting::TSequence* pSequence, int onAnimTick, int offAnimTick, bool onEnter, bool onExit) // FUNCTION: SHH 0x105310d0 // FUNCTION: SHH360 0x8254cb30
{
	m_dSeqBoundTriggers.Add(TObjectTriggerSeqBind(objID, pSequence, onAnimTick, offAnimTick, onEnter, onExit));
}
void ICharacter::CheckSequenceTriggers(int tick) // FUNCTION: SHH 0x10531120 // FUNCTION: SHH360 0x8253fb38
{
	for (int i = 0; i < m_dSeqBoundTriggers.Length(); ++i)
	{
		int startObjID = 0;
		int stopObjID = 0;
		const TObjectTriggerSeqBind& bind = m_dSeqBoundTriggers.At(i);
		if (pState->GetCurrentSequence() == bind.m_pSequence)
		{
			if (bind.m_onAnimTick == tick)
				startObjID = bind.m_objectID;
			if (bind.m_offAnimTick == tick)
				stopObjID = bind.m_objectID;
		}
		IObject* pObj = NULL;
		if (startObjID)
		{
			pObj = TGO::GetObject(startObjID, false);
			if (pObj)
				pObj->Trigger();
		}
		if (stopObjID)
		{
			pObj = TGO::GetObject(stopObjID, false);
			if (pObj)
				pObj->UnTrigger();
		}
	}
}
void ICharacter::CheckSequenceEnterTriggers(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x10531230 // FUNCTION: SHH360 0x8253fc80
{
	for (int i = 0; i < m_dSeqBoundTriggers.Length(); ++i)
	{
		TObjectTriggerSeqBind& objBind = m_dSeqBoundTriggers[i];
		if (objBind.m_onEnter && pSequence == objBind.m_pSequence)
		{
			IObject* pObject = TGO::GetObject(objBind.m_objectID, false);
			if (pObject)
			{
				pObject->Trigger();
			}
		}
	}
}
void ICharacter::CheckSequenceExitTriggers(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x105312c0 // FUNCTION: SHH360 0x8253fd70
{
	for (int i = 0; i < m_dSeqBoundTriggers.Length(); ++i)
	{
		TObjectTriggerSeqBind& objBind = m_dSeqBoundTriggers[i];
		if (objBind.m_onExit && pSequence == objBind.m_pSequence)
		{
			IObject* pObject = TGO::GetObject(objBind.m_objectID, false);
			if (pObject)
			{
				pObject->UnTrigger();
			}
		}
	}
}
bool ICharacter::CanSeeCharacter(ICharacter* pCheckAgainst) // FUNCTION: SHH 0x10531350 // FUNCTION: SHH360 0x825325e8
{
	if (!pCheckAgainst)
	{
		return false;
	}
	if (this == pCheckAgainst)
	{
		return true;
	}
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Character, 1.0f);
	factQuery.SetTargetObject(pCheckAgainst->GetID(), 1.0f);
	TAIWMFact* pFact = GetAI()->GetWorkingMemory()->FindWMFact(factQuery);
	if (pFact && pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) >= 0.9f)
	{
		return true;
	}
	return false;
}
void ICharacter::PlayFacialAnimation(int facialAnimId, float time, float weight, int facialAnimOldId, float timeOld, float weightOld) // FUNCTION: SHH 0x10531480 // FUNCTION: SHH360 0x825326c8
{
	m_pMesh->PlayFacialAnimation(facialAnimId, time, weight, facialAnimOldId, timeOld, weightOld, 0.0f, -1.0f, false);
}
void ICharacter::Event_PlayStreamedCinematic() // FUNCTION: SHH 0x105314e0 // FUNCTION: SHH360 0x82532748
{
	m_nIdleTransitionCountdown = 1;
	TGO::TimeScaleReset();
}
void ICharacter::EnableFootstepsHACK() // FUNCTION: SHH 0x10531500 // FUNCTION: SHH360 0x82532758
{
	if (m_pFootstepManager)
	{
		m_pFootstepManager->EnableHACK();
	}
}
void ICharacter::DisableFootstepsHACK() // FUNCTION: SHH 0x10531530 // FUNCTION: SHH360 0x82532770
{
	if (m_pFootstepManager)
	{
		m_pFootstepManager->DisableHACK();
	}
}
bool ICharacter::AddLightExclusion(TRndLight* pLight) // FUNCTION: SHH 0x10531560 // FUNCTION: SHH360 0x82532788
{
	if (IObject::AddLightExclusion(pLight))
	{
		TCharacterInventory* unk1 = Inventory();
		IPickup* unk2 = unk1->HeldItem();
		if (unk2)
			unk2->AddLightExclusion(pLight);
		return true;
	}
	return false;
}
bool ICharacter::RemoveLightExclusion(TRndLight* pLight) // FUNCTION: SHH 0x105315c0 // FUNCTION: SHH360 0x82532810
{
	if (IObject::RemoveLightExclusion(pLight))
	{
		TCharacterInventory* unk1 = Inventory();
		IPickup* unk2 = unk1->HeldItem();
		if (unk2)
			unk2->RemoveLightExclusion(pLight);
		return true;
	}
	return false;
}
TGameFacialAnimation& ICharacter::GetFA() // FUNCTION: SHH 0x10531620 // FUNCTION: SHH360 0x82532898
{
	return m_pMesh->m_facialAnimation;
}
void ICharacter::SetPlayerStun(void* lpvData) // FUNCTION: SHH 0x10531640 // FUNCTION: SHH360 0x825328a8
{
	ICharacter* pChar;
	int value = *static_cast<int*>(lpvData);
	pChar = TGO::GetPrimaryCharacter();
	pChar->m_StunCurrentPoints = (float)value;
}
void ICharacter::SetPlayerMaxStun(void* lpvData) // FUNCTION: SHH 0x10531670 // FUNCTION: SHH360 0x825328f0
{
	ICharacter* pChar;
	int value = *static_cast<int*>(lpvData);
	pChar = TGO::GetPrimaryCharacter();
	pChar->m_StunCurrentPoints = (float)value;
	pChar->m_StunMaxPoints = pChar->m_StunCurrentPoints;
}
void ICharacter::SetTargetStun(void* lpvData) // FUNCTION: SHH 0x105316b0 // FUNCTION: SHH360 0x82532938
{
	ICharacter* pChar;
	int value = *static_cast<int*>(lpvData);
	pChar = TGO::GetSecondaryCharacter();
	if (pChar)
		pChar->m_StunCurrentPoints = (float)value;
}
void ICharacter::SetTargetMaxStun(void* lpvData) // FUNCTION: SHH 0x105316e0 // FUNCTION: SHH360 0x82532988
{
	ICharacter* pChar;
	int value = *static_cast<int*>(lpvData);
	pChar = TGO::GetSecondaryCharacter();
	if (pChar)
	{
		pChar->m_StunCurrentPoints = (float)value;
		pChar->m_StunMaxPoints = pChar->m_StunCurrentPoints;
	}
}
void ICharacter::Event_IMSBegin(IInteractiveMesh* pInteractiveMesh) // FUNCTION: SHH 0x10531730 // FUNCTION: SHH360 0x8254cb78
{
	m_pLastInteractiveMesh = pInteractiveMesh;
	m_pInteractiveMesh = pInteractiveMesh;
	ExecuteScript(TIDStringLiteral("IMS_Begin"), 0.0f, 0);
}
void ICharacter::Event_IMSInterrupt() // FUNCTION: SHH 0x105317c0 // FUNCTION: SHH360 0x8254cbe8
{
	ExecuteScript(TIDStringLiteral("IMS_Interrupt"), 0.0f, 0);
}
void ICharacter::Event_IMSEnd() // FUNCTION: SHH 0x10531830 // FUNCTION: SHH360 0x8254cc50
{
	ExecuteScript(TIDStringLiteral("IMS_End"), 0.0f, 0);
	m_pInteractiveMesh = 0;
	if (AI())
		GetAI()->GetBrain()->Set_InvalidatePath(true);
}
void ICharacter::Event_IMSEquip() // FUNCTION: SHH 0x105318e0 // FUNCTION: SHH360 0x8254cce8
{
	ExecuteScript(TIDStringLiteral("IMS_EquipEvent"), 0.0f, 0);
}
void ICharacter::EnableAllIK(bool bEnable) // FUNCTION: SHH 0x10531950 // FUNCTION: SHH360 0x825329d8
{
	if (m_pMesh)
		m_pMesh->m_updateIK = bEnable;
}
void ICharacter::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10531980 // FUNCTION: SHH360 0x82551090
{
	if (eEvent == MAPEVENT_Unload)
	{
		if (this != TGO::GetPlayer())
			DumpCapsules();
		else
		{
			g_CharacterLoadInfoCache.OnMapUnload();
			g_CharacterBoneInfoCache.OnMapUnload();
		}
		if (m_physicsRep)
		{
			delete m_physicsRep->GetCharacterProxy();
			m_physicsRep->SetCharacterProxy(0);
			m_worldCollisionRep = 0;
		}
		m_ddGrowingBound.Reset();
#ifndef _XBOX
		m_deathCountdown = 0.0f;
		m_delayDestroy = 0.0f;
#endif
		if (ai)
			ai->CleanupLevelData();
		Phys_RemoveController();
	}
}
void ICharacter::Script_Setup() // FUNCTION: SHH 0x10531ac0 // FUNCTION: SHH360 0x825329f0
{
}
void ICharacter::SendTriggerEvent(int idx, bool untrigger) // FUNCTION: SHH 0x1052ef00 // FUNCTION: SHH360 0x8253ef70
{
	if (idx >= 5 || idx < 0)
		return;
	for (int i = 0; i < m_ddScriptTriggerEventList[idx].Length(); i++)
		SendTrigger(m_ddScriptTriggerEventList[idx].At(i), untrigger);
}
// FUNCTION: SHH 0x1053d210 ?Remove@?$TArray@PAUTInstRenderData@@@@QAE_NH@Z
// FUNCTION: SHH 0x1053d3f0 ??1?$TArray@PAUTAttackTable@@@@UAE@XZ // FUNCTION: SHH360 0x82540160
// FUNCTION: SHH 0x1053d5c0 ?Clear@?$TArray@PAUTAttackTable@@@@QAEXXZ // FUNCTION: SHH360 0x825401d8
// FUNCTION: SHH 0x1053d640 ?OnHeapSwitch@?$TArray@PAUTAttackTable@@@@UAEXXZ // FUNCTION: SHH360 0x82533420
// FUNCTION: SHH 0x1053d680 ?OnHeapReset@?$TArray@PAUTAttackTable@@@@UAEXXZ // FUNCTION: SHH360 0x82540220
// FUNCTION: SHH 0x1053d740 ?Add@?$TArray@PAUTAttackTable@@@@QAEHABQAUTAttackTable@@@Z // FUNCTION: SHH360 0x82546720
// FUNCTION: SHH 0x1053d8a0 ??0?$TArray@PAUTReactionGenericTable@@@@QAE@XZ // FUNCTION: SHH360 0x82533440
// FUNCTION: SHH 0x1053d920 ??1?$TArray@PAUTReactionGenericTable@@@@UAE@XZ // FUNCTION: SHH360 0x82540288
// FUNCTION: SHH 0x1053da10 ?OnHeapSwitch@?$TArray@PAUTReactionGenericTable@@@@UAEXXZ // FUNCTION: SHH360 0x82533498
// FUNCTION: SHH 0x1053da50 ?OnHeapReset@?$TArray@PAUTReactionGenericTable@@@@UAEXXZ // FUNCTION: SHH360 0x82540300
// FUNCTION: SHH 0x1053db10 ?Add@?$TArray@PAUTReactionGenericTable@@@@QAEHABQAUTReactionGenericTable@@@Z // FUNCTION: SHH360 0x82546800
// FUNCTION: SHH 0x1053dc70 ??1?$TArray@PAUTDodgeTable@@@@UAE@XZ // FUNCTION: SHH360 0x82540368
// FUNCTION: SHH 0x1053de40 ?Clear@?$TArray@PAUTDodgeTable@@@@QAEXXZ // FUNCTION: SHH360 0x825403e0
// FUNCTION: SHH 0x1053dec0 ?OnHeapSwitch@?$TArray@PAUTDodgeTable@@@@UAEXXZ // FUNCTION: SHH360 0x82533518
// FUNCTION: SHH 0x1053df00 ?OnHeapReset@?$TArray@PAUTDodgeTable@@@@UAEXXZ // FUNCTION: SHH360 0x82540428
// FUNCTION: SHH 0x1053dfc0 ?Add@?$TArray@PAUTDodgeTable@@@@QAEHABQAUTDodgeTable@@@Z // FUNCTION: SHH360 0x825468e0
// FUNCTION: SHH 0x1053e120 ??1?$TArray@PAUTTargetConditionBase@@@@UAE@XZ // FUNCTION: SHH360 0x82540490
// FUNCTION: SHH 0x1053e210 ?OnHeapSwitch@?$TArray@PAUTTargetConditionBase@@@@UAEXXZ // FUNCTION: SHH360 0x82540508
// FUNCTION: SHH 0x1053e250 ?OnHeapReset@?$TArray@PAUTTargetConditionBase@@@@UAEXXZ // FUNCTION: SHH360 0x82540528
// FUNCTION: SHH 0x1053ef50 ??0?$TArray@PAUTCharEventManager@@@@QAE@XZ // FUNCTION: SHH360 0x82533748
// FUNCTION: SHH 0x1053efd0 ??1?$TArray@PAUTCharEventManager@@@@UAE@XZ // FUNCTION: SHH360 0x82540670
// FUNCTION: SHH 0x1053f0c0 ?Reset@?$TArray@PAUTCharEventManager@@@@QAEXXZ // FUNCTION: SHH360 0x825406e8
// FUNCTION: SHH 0x1053f170 ?OnHeapSwitch@?$TArray@PAUTCharEventManager@@@@UAEXXZ // FUNCTION: SHH360 0x825337a0
// FUNCTION: SHH 0x1053f1b0 ?OnHeapReset@?$TArray@PAUTCharEventManager@@@@UAEXXZ // FUNCTION: SHH360 0x82540750
// FUNCTION: SHH 0x1053f270 ?Add@?$TArray@PAUTCharEventManager@@@@QAEHABQAUTCharEventManager@@@Z // FUNCTION: SHH360 0x825469c0
// FUNCTION: SHH 0x1053f3d0 ??0?$TArray@U?$TArray@H@@@@QAE@XZ // FUNCTION: SHH360 0x825337c8
// FUNCTION: SHH 0x1053f450 ??1?$TArray@U?$TArray@H@@@@UAE@XZ // FUNCTION: SHH360 0x825407b8
// FUNCTION: SHH 0x1053f580 ?Reset@?$TArray@U?$TArray@H@@@@QAEXXZ // FUNCTION: SHH360 0x82540858
// FUNCTION: SHH 0x1053f670 ?OnHeapSwitch@?$TArray@U?$TArray@H@@@@UAEXXZ // FUNCTION: SHH360 0x82533820
// FUNCTION: SHH 0x1053f6b0 ?OnHeapReset@?$TArray@U?$TArray@H@@@@UAEXXZ // FUNCTION: SHH360 0x825408e8
// FUNCTION: SHH 0x105403c0 ??0?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QAE@XZ // FUNCTION: SHH360 0x825339c0
// FUNCTION: SHH 0x10540440 ??1?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAE@XZ // FUNCTION: SHH360 0x82546aa0
// FUNCTION: SHH 0x10540570 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAEXXZ // FUNCTION: SHH360 0x82533a18
// FUNCTION: SHH 0x105405b0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAEXXZ // FUNCTION: SHH360 0x82546b18
// FUNCTION: SHH 0x10540720 ??1?$TArray@PAUTReactionTable@@@@UAE@XZ // FUNCTION: SHH360 0x82540c60
// FUNCTION: SHH 0x105408f0 ?Clear@?$TArray@PAUTReactionTable@@@@QAEXXZ // FUNCTION: SHH360 0x82540cd8
// FUNCTION: SHH 0x10540970 ?OnHeapSwitch@?$TArray@PAUTReactionTable@@@@UAEXXZ // FUNCTION: SHH360 0x82533ac0
// FUNCTION: SHH 0x105409b0 ?OnHeapReset@?$TArray@PAUTReactionTable@@@@UAEXXZ // FUNCTION: SHH360 0x82540d20
// FUNCTION: SHH 0x10540a70 ?Add@?$TArray@PAUTReactionTable@@@@QAEHABQAUTReactionTable@@@Z // FUNCTION: SHH360 0x82546b80
// FUNCTION: SHH 0x10542e00 ??$rtti_cast@UTInstRenderDataDefault@@@@YAPAUTInstRenderDataDefault@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10544ad0 ??0?$TArray@PBUTCharacterLoadInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82533ae8
// FUNCTION: SHH 0x10544b50 ??1?$TArray@PBUTCharacterLoadInfo@@@@UAE@XZ // FUNCTION: SHH360 0x82540d88
// FUNCTION: SHH 0x10544c40 ?OnHeapSwitch@?$TArray@PBUTCharacterLoadInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82533b40
// FUNCTION: SHH 0x10544c80 ?OnHeapReset@?$TArray@PBUTCharacterLoadInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82540e00
// FUNCTION: SHH 0x10544d40 ?Add@?$TArray@PBUTCharacterLoadInfo@@@@QAEHABQBUTCharacterLoadInfo@@@Z // FUNCTION: SHH360 0x82546c60
// FUNCTION: SHH 0x10544ea0 ??0?$TArray@PBUTCharacterBoneInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82533b68
// FUNCTION: SHH 0x10544f20 ??1?$TArray@PBUTCharacterBoneInfo@@@@UAE@XZ // FUNCTION: SHH360 0x82540e68
// FUNCTION: SHH 0x10545010 ?OnHeapSwitch@?$TArray@PBUTCharacterBoneInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82533bc0
// FUNCTION: SHH 0x10545050 ?OnHeapReset@?$TArray@PBUTCharacterBoneInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82540ee0
// FUNCTION: SHH 0x10545110 ?Add@?$TArray@PBUTCharacterBoneInfo@@@@QAEHABQBUTCharacterBoneInfo@@@Z // FUNCTION: SHH360 0x82546d40
// FUNCTION: SHH 0x10545270 ??_E?$TArray@PAUTAttackTable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82540f48
// FUNCTION: SHH 0x105452b0 ??_E?$TArray@PAUTReactionGenericTable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82540f98
// FUNCTION: SHH 0x105452f0 ??_G?$TArray@PAUTDodgeTable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82540fe8
// FUNCTION: SHH 0x10545330 ??_G?$TArray@PAUTTargetConditionBase@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82541038
// FUNCTION: SHH 0x10545470 ??_G?$TArray@PAUTCharEventManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825410d8
// FUNCTION: SHH 0x105454b0 ??_G?$TArray@U?$TArray@H@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82541128
// FUNCTION: SHH 0x105455b0 ??_E?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82546e20
// FUNCTION: SHH 0x105455f0 ??_G?$TArray@PAUTReactionTable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82541268
// FUNCTION: SHH 0x10545630 ??_E?$TArray@PBUTCharacterLoadInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825412b8
// FUNCTION: SHH 0x10545670 ??_E?$TArray@PBUTCharacterBoneInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82541308
// FUNCTION: SHH 0x10545a10 ?At@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QBEABUTBoneGroup@TScriptCharacterInfo@scripting@@H@Z // FUNCTION: SHH360 0x82533cd8
// FUNCTION: SHH 0x10545c90 ?At@?$TArray@UTScrWatch@@@@QBEABUTScrWatch@@H@Z // FUNCTION: SHH360 0x82533d80
// FUNCTION: SHH 0x10545d80 ?Reset@?$TArray@PAUTAttackTable@@@@QAEXXZ // FUNCTION: SHH360 0x82541358
// FUNCTION: SHH 0x10545e30 ?At@?$TArray@PAUTAttackTable@@@@QAEAAPAUTAttackTable@@H@Z // FUNCTION: SHH360 0x82533e48
// FUNCTION: SHH 0x10545fb0 ?Erase@?$TArray@PAUTAttackTable@@@@QAEXPAPAUTAttackTable@@0@Z // FUNCTION: SHH360 0x825413c0
// FUNCTION: SHH 0x10546090 ?Expand@?$TArray@PAUTAttackTable@@@@AAEXH@Z // FUNCTION: SHH360 0x82544258
// FUNCTION: SHH 0x10546130 ?MoveToNewBuffer@?$TArray@PAUTAttackTable@@@@AAEXXZ // FUNCTION: SHH360 0x82541468
// FUNCTION: SHH 0x105461e0 ?At@?$TArray@PAUTReactionGenericTable@@@@QAEAAPAUTReactionGenericTable@@H@Z // FUNCTION: SHH360 0x82533ef0
// FUNCTION: SHH 0x105462d0 ?Expand@?$TArray@PAUTReactionGenericTable@@@@AAEXH@Z // FUNCTION: SHH360 0x82544300
// FUNCTION: SHH 0x10546370 ?MoveToNewBuffer@?$TArray@PAUTReactionGenericTable@@@@AAEXXZ // FUNCTION: SHH360 0x825414f8
// FUNCTION: SHH 0x10546420 ?Reset@?$TArray@PAUTDodgeTable@@@@QAEXXZ // FUNCTION: SHH360 0x82541588
// FUNCTION: SHH 0x105464d0 ?At@?$TArray@PAUTDodgeTable@@@@QAEAAPAUTDodgeTable@@H@Z // FUNCTION: SHH360 0x82533fb8
// FUNCTION: SHH 0x10546650 ?Erase@?$TArray@PAUTDodgeTable@@@@QAEXPAPAUTDodgeTable@@0@Z // FUNCTION: SHH360 0x825415f0
// FUNCTION: SHH 0x10546730 ?Expand@?$TArray@PAUTDodgeTable@@@@AAEXH@Z // FUNCTION: SHH360 0x825443a8
// FUNCTION: SHH 0x105467d0 ?MoveToNewBuffer@?$TArray@PAUTDodgeTable@@@@AAEXXZ // FUNCTION: SHH360 0x82541698
// FUNCTION: SHH 0x10547790 ?Clear@?$TArray@PAUTCharEventManager@@@@QAEXXZ // FUNCTION: SHH360 0x82541788
// FUNCTION: SHH 0x10547810 ?At@?$TArray@PAUTCharEventManager@@@@QAEAAPAUTCharEventManager@@H@Z // FUNCTION: SHH360 0x825346e8
// FUNCTION: SHH 0x10547900 ?Expand@?$TArray@PAUTCharEventManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82544500
// FUNCTION: SHH 0x105479a0 ?MoveToNewBuffer@?$TArray@PAUTCharEventManager@@@@AAEXXZ // FUNCTION: SHH360 0x825417d0
// FUNCTION: SHH 0x10548130 ?At@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QAEAAU?$IInstancePtr@UITeleportTarget@@@@H@Z // FUNCTION: SHH360 0x825349b0
// FUNCTION: SHH 0x10548820 ?Reset@?$TArray@PAUTReactionTable@@@@QAEXXZ // FUNCTION: SHH360 0x82541920
// FUNCTION: SHH 0x105488d0 ?At@?$TArray@PAUTReactionTable@@@@QAEAAPAUTReactionTable@@H@Z // FUNCTION: SHH360 0x82534d40
// FUNCTION: SHH 0x10548a50 ?Erase@?$TArray@PAUTReactionTable@@@@QAEXPAPAUTReactionTable@@0@Z // FUNCTION: SHH360 0x82541988
// FUNCTION: SHH 0x10548b30 ?Expand@?$TArray@PAUTReactionTable@@@@AAEXH@Z // FUNCTION: SHH360 0x82544750
// FUNCTION: SHH 0x10548bd0 ?MoveToNewBuffer@?$TArray@PAUTReactionTable@@@@AAEXXZ // FUNCTION: SHH360 0x82541a30
// FUNCTION: SHH 0x1054db00 ?At@?$TArray@PBUTCharacterLoadInfo@@@@QAEAAPBUTCharacterLoadInfo@@H@Z // FUNCTION: SHH360 0x82535210
// FUNCTION: SHH 0x1054dbf0 ?Expand@?$TArray@PBUTCharacterLoadInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x825447f8
// FUNCTION: SHH 0x1054dc90 ?MoveToNewBuffer@?$TArray@PBUTCharacterLoadInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82541ac0
// FUNCTION: SHH 0x1054dd40 ?At@?$TArray@PBUTCharacterBoneInfo@@@@QAEAAPBUTCharacterBoneInfo@@H@Z // FUNCTION: SHH360 0x825352b8
// FUNCTION: SHH 0x1054de30 ?Expand@?$TArray@PBUTCharacterBoneInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x825448a0
// FUNCTION: SHH 0x1054ded0 ?MoveToNewBuffer@?$TArray@PBUTCharacterBoneInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82541b50
// FUNCTION: SHH 0x10550950 ?SetAllocLength@?$TArray@PAUTAttackTable@@@@QAEXH@Z // FUNCTION: SHH360 0x82541be0
// FUNCTION: SHH 0x10550b00 ?Allocate@?$TArray@PAUTAttackTable@@@@CAPAPAUTAttackTable@@H@Z // FUNCTION: SHH360 0x82535498
// FUNCTION: SHH 0x10550b50 ??$Add@PBQAUTAttackTable@@@?$TArray@PAUTAttackTable@@@@QAEXPBQAUTAttackTable@@0@Z // FUNCTION: SHH360 0x82547798
// FUNCTION: SHH 0x10550b90 ?SetAllocLength@?$TArray@PAUTReactionGenericTable@@@@QAEXH@Z // FUNCTION: SHH360 0x82541cf8
// FUNCTION: SHH 0x10550d40 ?Allocate@?$TArray@PAUTReactionGenericTable@@@@CAPAPAUTReactionGenericTable@@H@Z // FUNCTION: SHH360 0x825354c8
// FUNCTION: SHH 0x10550d90 ?SetAllocLength@?$TArray@PAUTDodgeTable@@@@QAEXH@Z // FUNCTION: SHH360 0x82541e10
// FUNCTION: SHH 0x10550f40 ?Allocate@?$TArray@PAUTDodgeTable@@@@CAPAPAUTDodgeTable@@H@Z // FUNCTION: SHH360 0x825354f8
// FUNCTION: SHH 0x10550f90 ??$Add@PBQAUTDodgeTable@@@?$TArray@PAUTDodgeTable@@@@QAEXPBQAUTDodgeTable@@0@Z // FUNCTION: SHH360 0x825477d8
// FUNCTION: SHH 0x10552720 ?SetAllocLength@?$TArray@PAUTCharEventManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82541f78
// FUNCTION: SHH 0x105528d0 ?Allocate@?$TArray@PAUTCharEventManager@@@@CAPAPAUTCharEventManager@@H@Z // FUNCTION: SHH360 0x82535940
// FUNCTION: SHH 0x10552e50 ?SetAllocLength@?$TArray@PAUTReactionTable@@@@QAEXH@Z // FUNCTION: SHH360 0x82542188
// FUNCTION: SHH 0x10553000 ?Allocate@?$TArray@PAUTReactionTable@@@@CAPAPAUTReactionTable@@H@Z // FUNCTION: SHH360 0x82535a48
// FUNCTION: SHH 0x10553050 ??$Add@PBQAUTReactionTable@@@?$TArray@PAUTReactionTable@@@@QAEXPBQAUTReactionTable@@0@Z // FUNCTION: SHH360 0x82547a40
// FUNCTION: SHH 0x10553e20 ?SetAllocLength@?$TArray@PBUTCharacterLoadInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x825422a0
// FUNCTION: SHH 0x10553fd0 ?Allocate@?$TArray@PBUTCharacterLoadInfo@@@@CAPAPBUTCharacterLoadInfo@@H@Z // FUNCTION: SHH360 0x82535a78
// FUNCTION: SHH 0x10554020 ?SetAllocLength@?$TArray@PBUTCharacterBoneInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x825423b8
// FUNCTION: SHH 0x105541d0 ?Allocate@?$TArray@PBUTCharacterBoneInfo@@@@CAPAPBUTCharacterBoneInfo@@H@Z // FUNCTION: SHH360 0x82535aa8
// FUNCTION: SHH 0x10554810 ?Erase@?$TArray@PAUTReactionGenericTable@@@@QAEXPAPAUTReactionGenericTable@@0@Z // FUNCTION: SHH360 0x82539be0
// FUNCTION: SHH 0x10558480 ?Erase@?$TArray@PAUTCharEventManager@@@@QAEXPAPAUTCharEventManager@@0@Z // FUNCTION: SHH360 0x82539da8
// FUNCTION: SHH 0x10558cf0 ?Erase@?$TArray@PBUTCharacterLoadInfo@@@@QAEXPAPBUTCharacterLoadInfo@@0@Z // FUNCTION: SHH360 0x82539ff8
// FUNCTION: SHH 0x10558dd0 ?Erase@?$TArray@PBUTCharacterBoneInfo@@@@QAEXPAPBUTCharacterBoneInfo@@0@Z // FUNCTION: SHH360 0x8253a0c0
// FUNCTION: SHH 0x1055c8b0 ?Free@?$THashAllocator@PBUTCharacterLoadInfo@@@@QAEPAU?$THashNode@PBUTCharacterLoadInfo@@@@PAU2@@Z // FUNCTION: SHH360 0x82533298
// FUNCTION: SHH 0x1055cc60 ?Free@?$THashAllocator@PBUTCharacterBoneInfo@@@@QAEPAU?$THashNode@PBUTCharacterBoneInfo@@@@PAU2@@Z // FUNCTION: SHH360 0x82533370
// FUNCTION: SHH 0x1055d5a0 ?GetTypeInfo@?$TScriptDefTemplate@UICharacter@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82538ec0
template bool TArray<TInstRenderData*>::Remove(int);
template TArray<TAttackTable*>::~TArray();
template void TArray<TAttackTable*>::Clear();
template void TArray<TAttackTable*>::OnHeapSwitch();
template void TArray<TAttackTable*>::OnHeapReset();
template int TArray<TAttackTable*>::Add(TAttackTable* const&);
template TArray<TReactionGenericTable*>::TArray();
template TArray<TReactionGenericTable*>::~TArray();
template void TArray<TReactionGenericTable*>::OnHeapSwitch();
template void TArray<TReactionGenericTable*>::OnHeapReset();
template int TArray<TReactionGenericTable*>::Add(TReactionGenericTable* const&);
template TArray<TDodgeTable*>::~TArray();
template void TArray<TDodgeTable*>::Clear();
template void TArray<TDodgeTable*>::OnHeapSwitch();
template void TArray<TDodgeTable*>::OnHeapReset();
template int TArray<TDodgeTable*>::Add(TDodgeTable* const&);
template TArray<TTargetConditionBase*>::~TArray();
template void TArray<TTargetConditionBase*>::OnHeapSwitch();
template void TArray<TTargetConditionBase*>::OnHeapReset();
template TArray<TCharEventManager*>::TArray();
template TArray<TCharEventManager*>::~TArray();
template void TArray<TCharEventManager*>::Reset();
template void TArray<TCharEventManager*>::OnHeapSwitch();
template void TArray<TCharEventManager*>::OnHeapReset();
template int TArray<TCharEventManager*>::Add(TCharEventManager* const&);
template TArray<TArray<int> >::TArray();
template TArray<TArray<int> >::~TArray();
template void TArray<TArray<int> >::Reset();
template void TArray<TArray<int> >::OnHeapSwitch();
template void TArray<TArray<int> >::OnHeapReset();
template TArray<IInstancePtr<ITeleportTarget> >::TArray();
template TArray<IInstancePtr<ITeleportTarget> >::~TArray();
template void TArray<IInstancePtr<ITeleportTarget> >::OnHeapSwitch();
template void TArray<IInstancePtr<ITeleportTarget> >::OnHeapReset();
template TArray<TReactionTable*>::~TArray();
template void TArray<TReactionTable*>::Clear();
template void TArray<TReactionTable*>::OnHeapSwitch();
template void TArray<TReactionTable*>::OnHeapReset();
template int TArray<TReactionTable*>::Add(TReactionTable* const&);
template TInstRenderDataDefault* rtti_cast<TInstRenderDataDefault>(TRTTI*);
template TArray<TCharacterLoadInfo const*>::TArray();
template TArray<TCharacterLoadInfo const*>::~TArray();
template void TArray<TCharacterLoadInfo const*>::OnHeapSwitch();
template void TArray<TCharacterLoadInfo const*>::OnHeapReset();
template int TArray<TCharacterLoadInfo const*>::Add(TCharacterLoadInfo const* const&);
template TArray<TCharacterBoneInfo const*>::TArray();
template TArray<TCharacterBoneInfo const*>::~TArray();
template void TArray<TCharacterBoneInfo const*>::OnHeapSwitch();
template void TArray<TCharacterBoneInfo const*>::OnHeapReset();
template int TArray<TCharacterBoneInfo const*>::Add(TCharacterBoneInfo const* const&);
template scripting::TScriptCharacterInfo::TBoneGroup const& TArray<scripting::TScriptCharacterInfo::TBoneGroup>::At(int)const ;
template TScrWatch const& TArray<TScrWatch>::At(int)const ;
template void TArray<TAttackTable*>::Reset();
template TAttackTable*& TArray<TAttackTable*>::At(int);
template void TArray<TAttackTable*>::Erase(TAttackTable**, TAttackTable**);
template void TArray<TAttackTable*>::Expand(int);
template void TArray<TAttackTable*>::MoveToNewBuffer();
template TReactionGenericTable*& TArray<TReactionGenericTable*>::At(int);
template void TArray<TReactionGenericTable*>::Expand(int);
template void TArray<TReactionGenericTable*>::MoveToNewBuffer();
template void TArray<TDodgeTable*>::Reset();
template TDodgeTable*& TArray<TDodgeTable*>::At(int);
template void TArray<TDodgeTable*>::Erase(TDodgeTable**, TDodgeTable**);
template void TArray<TDodgeTable*>::Expand(int);
template void TArray<TDodgeTable*>::MoveToNewBuffer();
template void TArray<TCharEventManager*>::Clear();
template TCharEventManager*& TArray<TCharEventManager*>::At(int);
template void TArray<TCharEventManager*>::Expand(int);
template void TArray<TCharEventManager*>::MoveToNewBuffer();
template IInstancePtr<ITeleportTarget>& TArray<IInstancePtr<ITeleportTarget> >::At(int);
template void TArray<TReactionTable*>::Reset();
template TReactionTable*& TArray<TReactionTable*>::At(int);
template void TArray<TReactionTable*>::Erase(TReactionTable**, TReactionTable**);
template void TArray<TReactionTable*>::Expand(int);
template void TArray<TReactionTable*>::MoveToNewBuffer();
template TCharacterLoadInfo const*& TArray<TCharacterLoadInfo const*>::At(int);
template void TArray<TCharacterLoadInfo const*>::Expand(int);
template void TArray<TCharacterLoadInfo const*>::MoveToNewBuffer();
template TCharacterBoneInfo const*& TArray<TCharacterBoneInfo const*>::At(int);
template void TArray<TCharacterBoneInfo const*>::Expand(int);
template void TArray<TCharacterBoneInfo const*>::MoveToNewBuffer();
template void TArray<TAttackTable*>::SetAllocLength(int);
template TAttackTable** TArray<TAttackTable*>::Allocate(int);
template void TArray<TAttackTable*>::Add<TAttackTable* const*>(TAttackTable* const*, TAttackTable* const*);
template void TArray<TReactionGenericTable*>::SetAllocLength(int);
template TReactionGenericTable** TArray<TReactionGenericTable*>::Allocate(int);
template void TArray<TDodgeTable*>::SetAllocLength(int);
template TDodgeTable** TArray<TDodgeTable*>::Allocate(int);
template void TArray<TDodgeTable*>::Add<TDodgeTable* const*>(TDodgeTable* const*, TDodgeTable* const*);
template void TArray<TCharEventManager*>::SetAllocLength(int);
template TCharEventManager** TArray<TCharEventManager*>::Allocate(int);
template void TArray<TReactionTable*>::SetAllocLength(int);
template TReactionTable** TArray<TReactionTable*>::Allocate(int);
template void TArray<TReactionTable*>::Add<TReactionTable* const*>(TReactionTable* const*, TReactionTable* const*);
template void TArray<TCharacterLoadInfo const*>::SetAllocLength(int);
template TCharacterLoadInfo const** TArray<TCharacterLoadInfo const*>::Allocate(int);
template void TArray<TCharacterBoneInfo const*>::SetAllocLength(int);
template TCharacterBoneInfo const** TArray<TCharacterBoneInfo const*>::Allocate(int);
template void TArray<TReactionGenericTable*>::Erase(TReactionGenericTable**, TReactionGenericTable**);
template void TArray<TCharEventManager*>::Erase(TCharEventManager**, TCharEventManager**);
template void TArray<TCharacterLoadInfo const*>::Erase(TCharacterLoadInfo const**, TCharacterLoadInfo const**);
template void TArray<TCharacterBoneInfo const*>::Erase(TCharacterBoneInfo const**, TCharacterBoneInfo const**);
template THashNode<TCharacterLoadInfo const*>* THashAllocator<TCharacterLoadInfo const*>::Free(THashNode<TCharacterLoadInfo const*>*);
template THashNode<TCharacterBoneInfo const*>* THashAllocator<TCharacterBoneInfo const*>::Free(THashNode<TCharacterBoneInfo const*>*);
template TTypeInfoPrim TScriptDefTemplate<ICharacter>::GetTypeInfo();
// FUNCTION: SHH 0x1053cdf0 ?HashKey@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QBEIPBD@Z // FUNCTION: SHH360 0x82533008
template unsigned int THashString<TCharacterLoadInfo const*, 37>::HashKey(char const*)const ;
// FUNCTION: SHH 0x1053cec0 ?HashKey@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QBEIPBD@Z // FUNCTION: SHH360 0x82533108
template unsigned int THashString<TCharacterBoneInfo const*, 37>::HashKey(char const*)const ;
// FUNCTION: SHH 0x1055c640 ??1?$THashString@PBUTCharacterLoadInfo@@$0CF@@@UAE@XZ // FUNCTION: SHH360 0x8253ff10
template THashString<TCharacterLoadInfo const*, 37>::~THashString();
// FUNCTION: SHH 0x1055c700 ?Clear@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x82539248
template void THashString<TCharacterLoadInfo const*, 37>::Clear();
// FUNCTION: SHH 0x1055c850 ??1?$THashAllocator@PBUTCharacterLoadInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82532f58
template THashAllocator<TCharacterLoadInfo const*>::~THashAllocator();
// FUNCTION: SHH 0x1055c9f0 ??1?$THashString@PBUTCharacterBoneInfo@@$0CF@@@UAE@XZ // FUNCTION: SHH360 0x82540040
template THashString<TCharacterBoneInfo const*, 37>::~THashString();
// FUNCTION: SHH 0x1055cab0 ?Clear@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x825395b0
template void THashString<TCharacterBoneInfo const*, 37>::Clear();
// FUNCTION: SHH 0x1055cc00 ??1?$THashAllocator@PBUTCharacterBoneInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82532fb0
template THashAllocator<TCharacterBoneInfo const*>::~THashAllocator();
// FUNCTION: SHH 0x1055c600 ??_E?$THashString@PBUTCharacterLoadInfo@@$0CF@@@UAEPAXI@Z // FUNCTION: SHH360 0x825400c0
// FUNCTION: SHH 0x1055c9b0 ??_E?$THashString@PBUTCharacterBoneInfo@@$0CF@@@UAEPAXI@Z // FUNCTION: SHH360 0x82540110
// FUNCTION: SHH 0x10545f20 ?Add@?$TArray@PAUTAttackTable@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82549540
template void TArray<TAttackTable*>::Add(TArray<TAttackTable*> const&);
// FUNCTION: SHH 0x105465c0 ?Add@?$TArray@PAUTDodgeTable@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825495a8
template void TArray<TDodgeTable*>::Add(TArray<TDodgeTable*> const&);
// FUNCTION: SHH 0x105489c0 ?Add@?$TArray@PAUTReactionTable@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82549670
template void TArray<TReactionTable*>::Add(TArray<TReactionTable*> const&);
// FUNCTION: SHH 0x1053d4e0 ??4?$TArray@PAUTAttackTable@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8254d0c0
template TArray<TAttackTable*>& TArray<TAttackTable*>::operator=(TArray<TAttackTable*> const&);
// FUNCTION: SHH 0x1053dd60 ??4?$TArray@PAUTDodgeTable@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8254d150
template TArray<TDodgeTable*>& TArray<TDodgeTable*>::operator=(TArray<TDodgeTable*> const&);
// FUNCTION: SHH 0x10540810 ??4?$TArray@PAUTReactionTable@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8254d440
template TArray<TReactionTable*>& TArray<TReactionTable*>::operator=(TArray<TReactionTable*> const&);
// FUNCTION: SHH 0x10539a70 ??_GTCharacterLoadInfo@@UAEPAXI@Z // FUNCTION: SHH360 0x825480a0
// FUNCTION: SHH 0x10539ab0 ??_GTCharacterBoneInfo@@UAEPAXI@Z // FUNCTION: SHH360 0x82536ad8
// FUNCTION: SHH 0x10539c10 ??_EIModifyCharacter@@UAEPAXI@Z // FUNCTION: SHH360 0x825481b0
// FUNCTION: SHH 0x10539db0 ??_GICharacterVariationManager@@UAEPAXI@Z // FUNCTION: SHH360 0x8255b720
// FUNCTION: SHH 0x1053c2e0 ??1TDelayedScript@@QAE@XZ // The generated destructor still needs an out-of-line use in this unit. // FUNCTION: SHH360 0x82532450
// FUNCTION: SHH 0x1053e310 ??0?$TArray@UTCharacterModification@IModifyCharacter@@@@QAE@XZ // FUNCTION: SHH360 0x82533540
template TArray<IModifyCharacter::TCharacterModification>::TArray();
// FUNCTION: SHH 0x1053e390 ??1?$TArray@UTCharacterModification@IModifyCharacter@@@@UAE@XZ
template TArray<IModifyCharacter::TCharacterModification>::~TArray();
// FUNCTION: SHH 0x1053e490 ?OnHeapSwitch@?$TArray@UTCharacterModification@IModifyCharacter@@@@UAEXXZ
template void TArray<IModifyCharacter::TCharacterModification>::OnHeapSwitch();
// FUNCTION: SHH 0x1053e4d0 ?OnHeapReset@?$TArray@UTCharacterModification@IModifyCharacter@@@@UAEXXZ
template void TArray<IModifyCharacter::TCharacterModification>::OnHeapReset();
// FUNCTION: SHH 0x1053e5a0 ??0?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x825335c0
template TArray<ICharacterVariationManager::TXML::TBoneMap>::TArray();
// FUNCTION: SHH 0x1053e620 ??1?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x82543ca8
template TArray<ICharacterVariationManager::TXML::TBoneMap>::~TArray();
// FUNCTION: SHH 0x1053e740 ?OnHeapSwitch@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82533618
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::OnHeapSwitch();
// FUNCTION: SHH 0x1053e780 ?OnHeapReset@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82543d48
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::OnHeapReset();
// FUNCTION: SHH 0x1053e870 ??0?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x82533650
template TArray<ICharacterVariationManager::TXML::TCharacter>::TArray();
// FUNCTION: SHH 0x1053e8f0 ??1?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x8255b0b0
template TArray<ICharacterVariationManager::TXML::TCharacter>::~TArray();
// FUNCTION: SHH 0x1053e9f0 ?OnHeapSwitch@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x825336a8
template void TArray<ICharacterVariationManager::TXML::TCharacter>::OnHeapSwitch();
// FUNCTION: SHH 0x1053ea30 ?OnHeapReset@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x8255b150
template void TArray<ICharacterVariationManager::TXML::TCharacter>::OnHeapReset();
// FUNCTION: SHH 0x1053eb00 ??0?$TArray@UTDelayedScript@@@@QAE@XZ // FUNCTION: SHH360 0x825336d0
template TArray<TDelayedScript>::TArray();
// FUNCTION: SHH 0x1053eb80 ??1?$TArray@UTDelayedScript@@@@UAE@XZ // FUNCTION: SHH360 0x82543dd8
template TArray<TDelayedScript>::~TArray();
// FUNCTION: SHH 0x1053ec80 ?OnHeapSwitch@?$TArray@UTDelayedScript@@@@UAEXXZ // FUNCTION: SHH360 0x82533728
template void TArray<TDelayedScript>::OnHeapSwitch();
// FUNCTION: SHH 0x1053ecc0 ?OnHeapReset@?$TArray@UTDelayedScript@@@@UAEXXZ // FUNCTION: SHH360 0x82543e78
template void TArray<TDelayedScript>::OnHeapReset();
// FUNCTION: SHH 0x1053ed90 ?Add@?$TArray@UTDelayedScript@@@@QAEHABUTDelayedScript@@@Z // FUNCTION: SHH360 0x825490f0
template int TArray<TDelayedScript>::Add(TDelayedScript const&);
// FUNCTION: SHH 0x1053f7b0 ??0?$TArray@UTImmunityEntry@@@@QAE@XZ // FUNCTION: SHH360 0x82533840
template TArray<TImmunityEntry>::TArray();
// FUNCTION: SHH 0x1053f830 ??1?$TArray@UTImmunityEntry@@@@UAE@XZ // FUNCTION: SHH360 0x82540978
template TArray<TImmunityEntry>::~TArray();
// FUNCTION: SHH 0x1053f940 ?OnHeapSwitch@?$TArray@UTImmunityEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82533898
template void TArray<TImmunityEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x1053f980 ?OnHeapReset@?$TArray@UTImmunityEntry@@@@UAEXXZ // FUNCTION: SHH360 0x825409f0
template void TArray<TImmunityEntry>::OnHeapReset();
// FUNCTION: SHH 0x1053fa60 ?Add@?$TArray@UTImmunityEntry@@@@QAEHABUTImmunityEntry@@@Z // FUNCTION: SHH360 0x82549208
template int TArray<TImmunityEntry>::Add(TImmunityEntry const&);
// FUNCTION: SHH 0x1053fbb0 ?Remove@?$TArray@UTImmunityEntry@@@@QAE_NH@Z // FUNCTION: SHH360 0x82543f08
template bool TArray<TImmunityEntry>::Remove(int);
// FUNCTION: SHH 0x10545370 ??_E?$TArray@UTCharacterModification@IModifyCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105453b0 ??_E?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825440b0
// FUNCTION: SHH 0x105453f0 ??_G?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8255b1e0
// FUNCTION: SHH 0x10545430 ??_G?$TArray@UTDelayedScript@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82544100
// FUNCTION: SHH 0x105454f0 ??_E?$TArray@UTImmunityEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82541178
// FUNCTION: SHH 0x10546880 ?At@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAEAAUTCharacterModification@IModifyCharacter@@H@Z // FUNCTION: SHH360 0x82534048
template IModifyCharacter::TCharacterModification& TArray<IModifyCharacter::TCharacterModification>::At(int);
// FUNCTION: SHH 0x10546970 ??$Destroy@PAUTCharacterModification@IModifyCharacter@@@opt@@YAXPAUTCharacterModification@IModifyCharacter@@0@Z
template void opt::Destroy<IModifyCharacter::TCharacterModification*>(IModifyCharacter::TCharacterModification*, IModifyCharacter::TCharacterModification*);
// FUNCTION: SHH 0x10546a10 ?At@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x825340f8
template ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::At(int);
// FUNCTION: SHH 0x10546b00 ?At@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x825341a0
template ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::At(int);
// FUNCTION: SHH 0x10546bf0 ?At@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82534248
template ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::At(int);
// FUNCTION: SHH 0x10546cf0 ?At@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x825342f0
template ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::At(int);
// FUNCTION: SHH 0x10546df0 ?At@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82534398
template ICharacterVariationManager::TXML::TCharacter::TVariation& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::At(int);
// FUNCTION: SHH 0x10546ef0 ?At@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEAAUTBoneMap@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82534440
template ICharacterVariationManager::TXML::TBoneMap& TArray<ICharacterVariationManager::TXML::TBoneMap>::At(int);
// FUNCTION: SHH 0x10546fe0 ?At@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEAAUTIKTuningParameters@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x825344e8
template ICharacterVariationManager::TXML::TIKTuningParameters& TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::At(int);
// FUNCTION: SHH 0x105470d0 ?At@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAUTLod@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82534590
template ICharacterVariationManager::TXML::TCharacter::TLod& TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::At(int);
// FUNCTION: SHH 0x105471c0 ?Add@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEHABUTLod@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x82559428
template int TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::Add(ICharacterVariationManager::TXML::TCharacter::TLod const&);
// FUNCTION: SHH 0x10547420 ?At@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEAAUTCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82534638
template ICharacterVariationManager::TXML::TCharacter& TArray<ICharacterVariationManager::TXML::TCharacter>::At(int);
// FUNCTION: SHH 0x10547520 ??$Destroy@PAUTCharacter@TXML@ICharacterVariationManager@@@opt@@YAXPAUTCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255aff0
template void opt::Destroy<ICharacterVariationManager::TXML::TCharacter*>(ICharacterVariationManager::TXML::TCharacter*, ICharacterVariationManager::TXML::TCharacter*);
// FUNCTION: SHH 0x105475a0 ?Expand@?$TArray@UTDelayedScript@@@@AAEXH@Z // FUNCTION: SHH360 0x82546f98
template void TArray<TDelayedScript>::Expand(int);
// FUNCTION: SHH 0x10547640 ?MoveToNewBuffer@?$TArray@UTDelayedScript@@@@AAEXXZ // FUNCTION: SHH360 0x82544450
template void TArray<TDelayedScript>::MoveToNewBuffer();
// FUNCTION: SHH 0x10547730 ??$Destroy@PAUTDelayedScript@@@opt@@YAXPAUTDelayedScript@@0@Z // FUNCTION: SHH360 0x82541758
template void opt::Destroy<TDelayedScript*>(TDelayedScript*, TDelayedScript*);
// FUNCTION: SHH 0x10547a50 ?At@?$TArray@UTImmunityEntry@@@@QAEAAUTImmunityEntry@@H@Z // FUNCTION: SHH360 0x82534798
template TImmunityEntry& TArray<TImmunityEntry>::At(int);
// FUNCTION: SHH 0x10547b40 ?Erase@?$TArray@UTImmunityEntry@@@@QAEXPAUTImmunityEntry@@0@Z // FUNCTION: SHH360 0x82541860
template void TArray<TImmunityEntry>::Erase(TImmunityEntry*, TImmunityEntry*);
// FUNCTION: SHH 0x10547c40 ?Expand@?$TArray@UTImmunityEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x82547040
template void TArray<TImmunityEntry>::Expand(int);
// FUNCTION: SHH 0x10547ce0 ?MoveToNewBuffer@?$TArray@UTImmunityEntry@@@@AAEXXZ // FUNCTION: SHH360 0x825445a8
template void TArray<TImmunityEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10548310 ?At@?$TArray@UTRule_LayerRuleData@@@@QAEAAUTRule_LayerRuleData@@H@Z // FUNCTION: SHH360 0x82534ac0
template TRule_LayerRuleData& TArray<TRule_LayerRuleData>::At(int);
// FUNCTION: SHH 0x10548640 ?At@?$TArray@UTRule_LayerRule@@@@QAEAAUTRule_LayerRule@@H@Z // FUNCTION: SHH360 0x82534bf0
template TRule_LayerRule& TArray<TRule_LayerRule>::At(int);
// FUNCTION: SHH 0x10549b40 ??$XML_ElementList@UTCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255f1a8
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter>&, int);
// FUNCTION: SHH 0x10549d10 ??$XML_ElementList@UTCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255f050
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter>&, int);
// FUNCTION: SHH 0x10549e70 ??$XML_ElementList@UTCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255e930
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TCharacter>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter>&, int);
// FUNCTION: SHH 0x1054a040 ??$XML_ElementList@UTBoneMap@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x825541d8
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TBoneMap>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TBoneMap>&, int);
// FUNCTION: SHH 0x1054a220 ??$XML_ElementList@UTBoneMap@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82554340
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TBoneMap>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TBoneMap>&, int);
// FUNCTION: SHH 0x1054a390 ??$XML_ElementList@UTBoneMap@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82554478
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TBoneMap>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TBoneMap>&, int);
// FUNCTION: SHH 0x1054aaa0 ??$XML_ElementList@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255e190
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>&, int);
// FUNCTION: SHH 0x1054ac70 ??$XML_ElementList@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255df98
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>&, int);
// FUNCTION: SHH 0x1054add0 ??$XML_ElementList@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255d758
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>&, int);
// FUNCTION: SHH 0x1054afa0 ??$XML_ElementList@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82554950
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TIKTuningParameters>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TIKTuningParameters>&, int);
// FUNCTION: SHH 0x1054b0e0 ??$XML_ElementList@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82554b38
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TIKTuningParameters>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TIKTuningParameters>&, int);
// FUNCTION: SHH 0x1054b1b0 ??$XML_ElementList@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82554c40
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TIKTuningParameters>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TIKTuningParameters>&, int);
// FUNCTION: SHH 0x1054b380 ??$XML_ElementList@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82559500
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>&, int);
// FUNCTION: SHH 0x1054b510 ??$XML_ElementList@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82558940
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>&, int);
// FUNCTION: SHH 0x1054b630 ??$XML_ElementList@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82554f00
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>&, int);
// FUNCTION: SHH 0x1054b800 ??$XML_ElementList@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82559728
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>&, int);
// FUNCTION: SHH 0x1054b990 ??$XML_ElementList@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82558b20
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>&, int);
// FUNCTION: SHH 0x1054bab0 ??$XML_ElementList@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82555278
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>&, int);
// FUNCTION: SHH 0x1054bc80 ??$XML_ElementList@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255cdb8
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>&, int);
// FUNCTION: SHH 0x1054be50 ??$XML_ElementList@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255cf38
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>&, int);
// FUNCTION: SHH 0x1054bfb0 ??$XML_ElementList@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255c308
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>&, int);
// FUNCTION: SHH 0x1054c180 ??$XML_ElementList@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255bbb0
template void TXMLPropertyTextStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>&, int);
// FUNCTION: SHH 0x1054c350 ??$XML_ElementList@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255bd30
template void TXMLPropertyBinaryStreamReader::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>&, int);
// FUNCTION: SHH 0x1054c4b0 ??$XML_ElementList@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255ac60
template void TXMLPropertyTextStreamWriter::XML_ElementList<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>(TXMLPropertyFormatter&, char const*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>&, int);
// FUNCTION: SHH 0x1054e0d0 ??1?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UAE@XZ // FUNCTION: SHH360 0x82549918
template TProperty_GroupList<IModifyCharacter::TCharacterModification>::~TProperty_GroupList();
// FUNCTION: SHH 0x1054e230 ??1?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x8255a598
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::~TArray();
// FUNCTION: SHH 0x1054e330 ?OnHeapSwitch@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x825357f8
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::OnHeapSwitch();
// FUNCTION: SHH 0x1054e370 ?OnHeapReset@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x8255a638
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::OnHeapReset();
// FUNCTION: SHH 0x1054e440 ??1?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x82540590
template TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::~TArray();
// FUNCTION: SHH 0x1054e550 ?OnHeapSwitch@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82535870
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::OnHeapSwitch();
// FUNCTION: SHH 0x1054e590 ?OnHeapReset@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82540608
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::OnHeapReset();
// FUNCTION: SHH 0x1054e670 ??_G?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8255a6c8
// FUNCTION: SHH 0x1054e6b0 ??_G?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82541088
// FUNCTION: SHH 0x1054e6f0 ??$Destroy@PAUTVariation@TCharacter@TXML@ICharacterVariationManager@@@opt@@YAXPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82559d98
template void opt::Destroy<ICharacterVariationManager::TXML::TCharacter::TVariation*>(ICharacterVariationManager::TXML::TCharacter::TVariation*, ICharacterVariationManager::TXML::TCharacter::TVariation*);
// FUNCTION: SHH 0x1054e870 ??1?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x82551170
template TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::~TArray();
// FUNCTION: SHH 0x1054e970 ?OnHeapSwitch@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x825358f0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::OnHeapSwitch();
// FUNCTION: SHH 0x1054e9b0 ?OnHeapReset@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82551210
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::OnHeapReset();
// FUNCTION: SHH 0x1054ea80 ??_G?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82552258
// FUNCTION: SHH 0x1054eac0 ??$Destroy@PAUTLod@TCharacter@TXML@ICharacterVariationManager@@@opt@@YAXPAUTLod@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8254d570
template void opt::Destroy<ICharacterVariationManager::TXML::TCharacter::TLod*>(ICharacterVariationManager::TXML::TCharacter::TLod*, ICharacterVariationManager::TXML::TCharacter::TLod*);
// FUNCTION: SHH 0x1054ecc0 ??1?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x8254d1e0
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::~TArray();
// FUNCTION: SHH 0x1054edc0 ?OnHeapSwitch@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82535618
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::OnHeapSwitch();
// FUNCTION: SHH 0x1054ee00 ?OnHeapReset@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x8254d280
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::OnHeapReset();
// FUNCTION: SHH 0x1054eed0 ??1?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x8254d310
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::~TArray();
// FUNCTION: SHH 0x1054efd0 ?OnHeapSwitch@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82535690
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::OnHeapSwitch();
// FUNCTION: SHH 0x1054f010 ?OnHeapReset@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x8254d3b0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::OnHeapReset();
// FUNCTION: SHH 0x1054f0e0 ??1?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x825587c0
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::~TArray();
// FUNCTION: SHH 0x1054f1e0 ?OnHeapSwitch@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82535708
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::OnHeapSwitch();
// FUNCTION: SHH 0x1054f220 ?OnHeapReset@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82558860
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::OnHeapReset();
// FUNCTION: SHH 0x1054f2f0 ??_G?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8254d4d0
// FUNCTION: SHH 0x1054f330 ??_E?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8254d520
// FUNCTION: SHH 0x1054f370 ??_G?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825588f0
// FUNCTION: SHH 0x1054f3b0 ??$Destroy@PAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@opt@@YAXPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82549610
template void opt::Destroy<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff*, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff*);
// FUNCTION: SHH 0x1054f410 ??$Destroy@PAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@opt@@YAXPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82549640
template void opt::Destroy<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn*, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn*);
// FUNCTION: SHH 0x1054f470 ??$Destroy@PAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@opt@@YAXPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x825581c0
template void opt::Destroy<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff*, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff*);
// FUNCTION: SHH 0x1054f600 ??1?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAE@XZ // FUNCTION: SHH360 0x825574f0
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::~TArray();
// FUNCTION: SHH 0x1054f700 ?OnHeapSwitch@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82535780
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::OnHeapSwitch();
// FUNCTION: SHH 0x1054f740 ?OnHeapReset@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEXXZ // FUNCTION: SHH360 0x82557590
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::OnHeapReset();
// FUNCTION: SHH 0x1054f810 ??_E?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82557840
// FUNCTION: SHH 0x1054f850 ??$Destroy@PAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@opt@@YAXPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x825541a8
template void opt::Destroy<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn*, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn*);
// FUNCTION: SHH 0x1054fdf0 ?GetTypeInfo@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82549b58
template TTypeInfoPrim TProperty_GroupList<IModifyCharacter::TCharacterModification>::GetTypeInfo()const ;
// FUNCTION: SHH 0x1054fe20 ?IsTypeOf@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82549b90
template bool TProperty_GroupList<IModifyCharacter::TCharacterModification>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1054fea0 ?GetParentTypeInfo@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82549b20
template TTypeInfoPrim TProperty_GroupList<IModifyCharacter::TCharacterModification>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1054fed0 ?GetTypeName@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UAEPBDXZ // FUNCTION: SHH360 0x825499b0
template char const* TProperty_GroupList<IModifyCharacter::TCharacterModification>::GetTypeName();
// FUNCTION: SHH 0x1054fef0 ?NewProperty@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82549cc0
template TProperty* TProperty_GroupList<IModifyCharacter::TCharacterModification>::NewProperty()const ;
// FUNCTION: SHH 0x1054ffd0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x825499c0
template void* TProperty_GroupList<IModifyCharacter::TCharacterModification>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10550000 ?GetValue@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UBEPAUTCharacterModification@IModifyCharacter@@QAXF@Z // FUNCTION: SHH360 0x825499d0
template IModifyCharacter::TCharacterModification* TProperty_GroupList<IModifyCharacter::TCharacterModification>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x105500a0 ?SetValue@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UAEXPAXABQAUTCharacterModification@IModifyCharacter@@F@Z // FUNCTION: SHH360 0x82549c20
template void TProperty_GroupList<IModifyCharacter::TCharacterModification>::SetValue(void*, IModifyCharacter::TCharacterModification* const&, short);
// FUNCTION: SHH 0x105501c0 ?SerializeList@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x8254de38
template void TProperty_GroupList<IModifyCharacter::TCharacterModification>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10550300 ?SerializeItem@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82549a68
template void TProperty_GroupList<IModifyCharacter::TCharacterModification>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10550360 ?ConstrainItem@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82549ad8
template void TProperty_GroupList<IModifyCharacter::TCharacterModification>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x105503a0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x8254df40
template TProperty* TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::NewProperty()const ;
// FUNCTION: SHH 0x10550450 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z // FUNCTION: SHH360 0x8254dfb8
template int TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10550520 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z // FUNCTION: SHH360 0x825476b0
template void TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10550560 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z // FUNCTION: SHH360 0x825472f0
template int TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x105505a0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x82547320
template void TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10550600 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82547380
template void TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10550680 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z // FUNCTION: SHH360 0x825473b8
template void TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::Constrain(void*, short);
// FUNCTION: SHH 0x10550730 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTCharacterModification@IModifyCharacter@@@@QAX@Z // FUNCTION: SHH360 0x82547458
template TArray<IModifyCharacter::TCharacterModification>& TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10550790 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTCharacterModification@IModifyCharacter@@QAXF@Z // FUNCTION: SHH360 0x825474d8
template IModifyCharacter::TCharacterModification& TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10550850 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82547600
template bool TPropertyTemplateBase<TProperty_GroupList<IModifyCharacter::TCharacterModification>, IModifyCharacter::TCharacterModification, TProperty_GroupInterface, IModifyCharacter::TCharacterModification*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x105508d0 ??_E?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82549d30
// FUNCTION: SHH 0x10550fd0 ?SetLength@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAEXHABUTCharacterModification@IModifyCharacter@@@Z // FUNCTION: SHH360 0x82549df0
template void TArray<IModifyCharacter::TCharacterModification>::SetLength(int, IModifyCharacter::TCharacterModification const&);
// FUNCTION: SHH 0x10551110 ?Add@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAEHABUTCharacterModification@IModifyCharacter@@@Z // FUNCTION: SHH360 0x82549ed8
template int TArray<IModifyCharacter::TCharacterModification>::Add(IModifyCharacter::TCharacterModification const&);
// FUNCTION: SHH 0x10551350 ?Remove@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAE_NH@Z // FUNCTION: SHH360 0x82544a38
template bool TArray<IModifyCharacter::TCharacterModification>::Remove(int);
// FUNCTION: SHH 0x105513c0 ??0?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x825355c0
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::TArray();
// FUNCTION: SHH 0x10551440 ?SetLength@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXHABUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x825581f0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::SetLength(int, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff const&);
// FUNCTION: SHH 0x10551590 ??0?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x82535638
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::TArray();
// FUNCTION: SHH 0x10551610 ?SetLength@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXHABUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x825582b0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::SetLength(int, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn const&);
// FUNCTION: SHH 0x10551760 ??0?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x825356b0
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::TArray();
// FUNCTION: SHH 0x105517e0 ?SetLength@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXHABUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255cc90
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::SetLength(int, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff const&);
// FUNCTION: SHH 0x10551930 ??0?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x82535728
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::TArray();
// FUNCTION: SHH 0x105519b0 ?SetLength@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXHABUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255ba88
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::SetLength(int, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn const&);
// FUNCTION: SHH 0x10551b00 ??0?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x825357a0
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::TArray();
// FUNCTION: SHH 0x10551b80 ?SetLength@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXHABUTVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255ddc8
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::SetLength(int, ICharacterVariationManager::TXML::TCharacter::TVariation const&);
// FUNCTION: SHH 0x10551cd0 ??4?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8254e1b8
template TArray<ICharacterVariationManager::TXML::TBoneMap>& TArray<ICharacterVariationManager::TXML::TBoneMap>::operator=(TArray<ICharacterVariationManager::TXML::TBoneMap> const&);
// FUNCTION: SHH 0x10551db0 ?SetLength@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEXHABUTBoneMap@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x825478b8
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::SetLength(int, ICharacterVariationManager::TXML::TBoneMap const&);
// FUNCTION: SHH 0x10551f60 ??0?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x82535818
template TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::TArray();
// FUNCTION: SHH 0x10551fe0 ?SetLength@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEXHABUTIKTuningParameters@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x82547978
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::SetLength(int, ICharacterVariationManager::TXML::TIKTuningParameters const&);
// FUNCTION: SHH 0x105520f0 ??0?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAE@XZ // FUNCTION: SHH360 0x82535898
template TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::TArray();
// FUNCTION: SHH 0x10552170 ?Expand@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82559220
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::Expand(int);
// FUNCTION: SHH 0x10552210 ?MoveToNewBuffer@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x82558370
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::MoveToNewBuffer();
// FUNCTION: SHH 0x10552290 ??4?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z
template TArray<ICharacterVariationManager::TXML::TCharacter>& TArray<ICharacterVariationManager::TXML::TCharacter>::operator=(TArray<ICharacterVariationManager::TXML::TCharacter> const&);
// FUNCTION: SHH 0x105523a0 ?SetLength@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEXHABUTCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255eec0
template void TArray<ICharacterVariationManager::TXML::TCharacter>::SetLength(int, ICharacterVariationManager::TXML::TCharacter const&);
// FUNCTION: SHH 0x105524f0 ?SetAllocLength@?$TArray@UTDelayedScript@@@@QAEXH@Z // FUNCTION: SHH360 0x82544aa0
template void TArray<TDelayedScript>::SetAllocLength(int);
// FUNCTION: SHH 0x105526d0 ?Allocate@?$TArray@UTDelayedScript@@@@CAPAUTDelayedScript@@H@Z // FUNCTION: SHH360 0x82535918
template TDelayedScript* TArray<TDelayedScript>::Allocate(int);
// FUNCTION: SHH 0x10552920 ?SetAllocLength@?$TArray@UTImmunityEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x82544bd8
template void TArray<TImmunityEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10552b50 ?Allocate@?$TArray@UTImmunityEntry@@@@CAPAUTImmunityEntry@@H@Z // FUNCTION: SHH360 0x825359d8
template TImmunityEntry* TArray<TImmunityEntry>::Allocate(int);
// FUNCTION: SHH 0x10554220 ??$rtti_cast@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@@@YAPAU?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82547590
template TProperty_GroupList<IModifyCharacter::TCharacterModification>* rtti_cast<TProperty_GroupList<IModifyCharacter::TCharacterModification> >(TRTTI*);
// FUNCTION: SHH 0x105548f0 ?Erase@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAEXPAUTCharacterModification@IModifyCharacter@@0@Z // FUNCTION: SHH360 0x825424d0
template void TArray<IModifyCharacter::TCharacterModification>::Erase(IModifyCharacter::TCharacterModification*, IModifyCharacter::TCharacterModification*);
// FUNCTION: SHH 0x10554a00 ?Expand@?$TArray@UTCharacterModification@IModifyCharacter@@@@AAEXH@Z // FUNCTION: SHH360 0x82547c70
template void TArray<IModifyCharacter::TCharacterModification>::Expand(int);
// FUNCTION: SHH 0x10554aa0 ?MoveToNewBuffer@?$TArray@UTCharacterModification@IModifyCharacter@@@@AAEXXZ // FUNCTION: SHH360 0x82544f98
template void TArray<IModifyCharacter::TCharacterModification>::MoveToNewBuffer();
// FUNCTION: SHH 0x10554b20 ??0?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825599d8
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::TArray(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff> const&);
// FUNCTION: SHH 0x10554bf0 ?Add@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEHABUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x82558400
template int TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::Add(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff const&);
// FUNCTION: SHH 0x10554dc0 ?Erase@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82555668
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::Erase(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff*, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff*);
// FUNCTION: SHH 0x10554ea0 ?SetAllocLength@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82557cb0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::SetAllocLength(int);
// FUNCTION: SHH 0x10555010 ?Expand@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82557da8
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::Expand(int);
// FUNCTION: SHH 0x105550b0 ??0?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82559a48
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::TArray(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn> const&);
// FUNCTION: SHH 0x10555180 ?Add@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEHABUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x825584d0
template int TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::Add(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn const&);
// FUNCTION: SHH 0x10555350 ?Erase@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82555730
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::Erase(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn*, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn*);
// FUNCTION: SHH 0x10555430 ?SetAllocLength@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82557e50
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::SetAllocLength(int);
// FUNCTION: SHH 0x105555a0 ?Expand@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82557f48
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::Expand(int);
// FUNCTION: SHH 0x10555640 ??0?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8255d088
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::TArray(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff> const&);
// FUNCTION: SHH 0x10555710 ?Add@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEHABUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255c6d8
template int TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::Add(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff const&);
// FUNCTION: SHH 0x10555980 ?Erase@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255c9d8
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::Erase(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff*, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff*);
// FUNCTION: SHH 0x10555a80 ?SetAllocLength@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x8255caa8
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::SetAllocLength(int);
// FUNCTION: SHH 0x10555c40 ?Expand@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82535d28
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::Expand(int);
// FUNCTION: SHH 0x10555ce0 ??0?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8255be80
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::TArray(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn> const&);
// FUNCTION: SHH 0x10555db0 ?Add@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEHABUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255b230
template int TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::Add(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn const&);
// FUNCTION: SHH 0x10556020 ?Erase@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255b8a0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::Erase(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn*, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn*);
// FUNCTION: SHH 0x10556120 ?SetAllocLength@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x8255b970
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::SetAllocLength(int);
// FUNCTION: SHH 0x105562e0 ?Expand@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82535de0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::Expand(int);
// FUNCTION: SHH 0x10556380 ??0?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8255e310
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::TArray(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation> const&);
// FUNCTION: SHH 0x10556450 ?Add@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEHABUTVariation@TCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255de88
template int TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::Add(ICharacterVariationManager::TXML::TCharacter::TVariation const&);
// FUNCTION: SHH 0x105566c0 ?Erase@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255cbc0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::Erase(ICharacterVariationManager::TXML::TCharacter::TVariation*, ICharacterVariationManager::TXML::TCharacter::TVariation*);
// FUNCTION: SHH 0x105567c0 ?SetAllocLength@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x8255db78
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::SetAllocLength(int);
// FUNCTION: SHH 0x10556980 ?Expand@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x8255dc90
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::Expand(int);
// FUNCTION: SHH 0x10556a20 ??0?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8254e0d8
template TArray<ICharacterVariationManager::TXML::TBoneMap>::TArray(TArray<ICharacterVariationManager::TXML::TBoneMap> const&);
// FUNCTION: SHH 0x10556af0 ?Reset@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x82542c10
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::Reset();
// FUNCTION: SHH 0x10556bd0 ?Add@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8254a5c8
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::Add(TArray<ICharacterVariationManager::TXML::TBoneMap> const&);
// FUNCTION: SHH 0x10556c60 ?Add@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEHABUTBoneMap@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x82547d18
template int TArray<ICharacterVariationManager::TXML::TBoneMap>::Add(ICharacterVariationManager::TXML::TBoneMap const&);
// FUNCTION: SHH 0x10556f40 ?Erase@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEXPAUTBoneMap@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x825425c8
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::Erase(ICharacterVariationManager::TXML::TBoneMap*, ICharacterVariationManager::TXML::TBoneMap*);
// FUNCTION: SHH 0x10557060 ?SetAllocLength@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x82545038
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::SetAllocLength(int);
// FUNCTION: SHH 0x105571d0 ?Expand@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x82545130
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::Expand(int);
// FUNCTION: SHH 0x10557270 ??0?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8254e148
template TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::TArray(TArray<ICharacterVariationManager::TXML::TIKTuningParameters> const&);
// FUNCTION: SHH 0x10557340 ?Add@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEHABUTIKTuningParameters@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x82547df8
template int TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::Add(ICharacterVariationManager::TXML::TIKTuningParameters const&);
// FUNCTION: SHH 0x10557490 ?Erase@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEXPAUTIKTuningParameters@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82539cc8
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::Erase(ICharacterVariationManager::TXML::TIKTuningParameters*, ICharacterVariationManager::TXML::TIKTuningParameters*);
// FUNCTION: SHH 0x10557590 ?SetAllocLength@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x825451d8
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::SetAllocLength(int);
// FUNCTION: SHH 0x105577c0 ?Expand@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x825452c8
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::Expand(int);
// FUNCTION: SHH 0x10557860 ??0?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8255a938
template TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::TArray(TArray<ICharacterVariationManager::TXML::TCharacter::TLod> const&);
// FUNCTION: SHH 0x10557930 ?SetAllocLength@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x825585a0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::SetAllocLength(int);
// FUNCTION: SHH 0x10557aa0 ?Allocate@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@CAPAUTLod@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82535eb8
template ICharacterVariationManager::TXML::TCharacter::TLod* TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::Allocate(int);
// FUNCTION: SHH 0x10557be0 ?Reset@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEXXZ
template void TArray<ICharacterVariationManager::TXML::TCharacter>::Reset();
// FUNCTION: SHH 0x10557ca0 ?Add@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z
template void TArray<ICharacterVariationManager::TXML::TCharacter>::Add(TArray<ICharacterVariationManager::TXML::TCharacter> const&);
// FUNCTION: SHH 0x10557d40 ?Add@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEHABUTCharacter@TXML@ICharacterVariationManager@@@Z // FUNCTION: SHH360 0x8255ef80
template int TArray<ICharacterVariationManager::TXML::TCharacter>::Add(ICharacterVariationManager::TXML::TCharacter const&);
// FUNCTION: SHH 0x10557fb0 ?Erase@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEXPAUTCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255e770
template void TArray<ICharacterVariationManager::TXML::TCharacter>::Erase(ICharacterVariationManager::TXML::TCharacter*, ICharacterVariationManager::TXML::TCharacter*);
// FUNCTION: SHH 0x105580b0 ?SetAllocLength@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEXH@Z // FUNCTION: SHH360 0x8255ec70
template void TArray<ICharacterVariationManager::TXML::TCharacter>::SetAllocLength(int);
// FUNCTION: SHH 0x10558230 ?Expand@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@AAEXH@Z // FUNCTION: SHH360 0x8255ed88
template void TArray<ICharacterVariationManager::TXML::TCharacter>::Expand(int);
// FUNCTION: SHH 0x105582d0 ?Erase@?$TArray@UTDelayedScript@@@@QAEXPAUTDelayedScript@@0@Z // FUNCTION: SHH360 0x825426b0
template void TArray<TDelayedScript>::Erase(TDelayedScript*, TDelayedScript*);
// FUNCTION: SHH 0x10559270 ?SetAllocLength@?$TArray@UTCharacterModification@IModifyCharacter@@@@QAEXH@Z // FUNCTION: SHH360 0x825454f0
template void TArray<IModifyCharacter::TCharacterModification>::SetAllocLength(int);
// FUNCTION: SHH 0x105593e0 ?Allocate@?$TArray@UTCharacterModification@IModifyCharacter@@@@CAPAUTCharacterModification@IModifyCharacter@@H@Z // FUNCTION: SHH360 0x82536130
template IModifyCharacter::TCharacterModification* TArray<IModifyCharacter::TCharacterModification>::Allocate(int);
// FUNCTION: SHH 0x105594f0 ??4?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82559ab8
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::operator=(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff> const&);
// FUNCTION: SHH 0x105595d0 ?Add@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82559358
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::Add(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff> const&);
// FUNCTION: SHH 0x10559660 ?Allocate@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@CAPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82536160
template ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff* TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::Allocate(int);
// FUNCTION: SHH 0x105596b0 ?MoveToNewBuffer@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x82558020
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::MoveToNewBuffer();
// FUNCTION: SHH 0x105597f0 ??4?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82559b48
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::operator=(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn> const&);
// FUNCTION: SHH 0x105598d0 ?Add@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x825593c0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::Add(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn> const&);
// FUNCTION: SHH 0x10559960 ?Allocate@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@CAPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82536188
template ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn* TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::Allocate(int);
// FUNCTION: SHH 0x105599b0 ?MoveToNewBuffer@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x825580b0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::MoveToNewBuffer();
// FUNCTION: SHH 0x10559af0 ??4?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8255c7a8
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::operator=(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff> const&);
// FUNCTION: SHH 0x10559be0 ?Add@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8255cd50
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::Add(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff> const&);
// FUNCTION: SHH 0x10559c80 ?Allocate@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@CAPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x825361b0
template ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff* TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::Allocate(int);
// FUNCTION: SHH 0x10559cd0 ?MoveToNewBuffer@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x8255c648
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::MoveToNewBuffer();
// FUNCTION: SHH 0x10559e20 ??4?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8255b300
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::operator=(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn> const&);
// FUNCTION: SHH 0x10559f10 ?Add@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8255bb48
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::Add(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn> const&);
// FUNCTION: SHH 0x10559fb0 ?Allocate@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@CAPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x825361d8
template ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn* TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::Allocate(int);
// FUNCTION: SHH 0x1055a000 ?MoveToNewBuffer@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x8255b020
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::MoveToNewBuffer();
// FUNCTION: SHH 0x1055a150 ??4?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8255e380
template TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>& TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::operator=(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation> const&);
// FUNCTION: SHH 0x1055a260 ?Add@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8255e128
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::Add(TArray<ICharacterVariationManager::TXML::TCharacter::TVariation> const&);
// FUNCTION: SHH 0x1055a300 ?Allocate@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@CAPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82536200
template ICharacterVariationManager::TXML::TCharacter::TVariation* TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::Allocate(int);
// FUNCTION: SHH 0x1055a350 ?MoveToNewBuffer@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x8255dd38
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::MoveToNewBuffer();
// FUNCTION: SHH 0x1055a4a0 ?Allocate@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@CAPAUTBoneMap@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82536228
template ICharacterVariationManager::TXML::TBoneMap* TArray<ICharacterVariationManager::TXML::TBoneMap>::Allocate(int);
// FUNCTION: SHH 0x1055a4f0 ?MoveToNewBuffer@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x82545610
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::MoveToNewBuffer();
// FUNCTION: SHH 0x1055a570 ??$Add@PBUTBoneMap@TXML@ICharacterVariationManager@@@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAEXPBUTBoneMap@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82548020
template void TArray<ICharacterVariationManager::TXML::TBoneMap>::Add<ICharacterVariationManager::TXML::TBoneMap const*>(ICharacterVariationManager::TXML::TBoneMap const*, ICharacterVariationManager::TXML::TBoneMap const*);
// FUNCTION: SHH 0x1055a6d0 ??4?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8254e248
template TArray<ICharacterVariationManager::TXML::TIKTuningParameters>& TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::operator=(TArray<ICharacterVariationManager::TXML::TIKTuningParameters> const&);
// FUNCTION: SHH 0x1055a7b0 ?Add@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8254a630
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::Add(TArray<ICharacterVariationManager::TXML::TIKTuningParameters> const&);
// FUNCTION: SHH 0x1055a840 ?Allocate@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@CAPAUTIKTuningParameters@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82536250
template ICharacterVariationManager::TXML::TIKTuningParameters* TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::Allocate(int);
// FUNCTION: SHH 0x1055a890 ?MoveToNewBuffer@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x825456a0
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::MoveToNewBuffer();
// FUNCTION: SHH 0x1055a970 ??4?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8255a9a8
template TArray<ICharacterVariationManager::TXML::TCharacter::TLod>& TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::operator=(TArray<ICharacterVariationManager::TXML::TCharacter::TLod> const&);
// FUNCTION: SHH 0x1055aa50 ?Add@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82559f38
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::Add(TArray<ICharacterVariationManager::TXML::TCharacter::TLod> const&);
// FUNCTION: SHH 0x1055aae0 ?Erase@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPAUTLod@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x825524b0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::Erase(ICharacterVariationManager::TXML::TCharacter::TLod*, ICharacterVariationManager::TXML::TCharacter::TLod*);
// FUNCTION: SHH 0x1055abe0 ?Allocate@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@CAPAUTCharacter@TXML@ICharacterVariationManager@@H@Z // FUNCTION: SHH360 0x82536278
template ICharacterVariationManager::TXML::TCharacter* TArray<ICharacterVariationManager::TXML::TCharacter>::Allocate(int);
// FUNCTION: SHH 0x1055ac30 ?MoveToNewBuffer@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@AAEXXZ // FUNCTION: SHH360 0x8255ee30
template void TArray<ICharacterVariationManager::TXML::TCharacter>::MoveToNewBuffer();
// FUNCTION: SHH 0x1055acb0 ??$Add@PBUTCharacter@TXML@ICharacterVariationManager@@@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAEXPBUTCharacter@TXML@ICharacterVariationManager@@0@Z
template void TArray<ICharacterVariationManager::TXML::TCharacter>::Add<ICharacterVariationManager::TXML::TCharacter const*>(ICharacterVariationManager::TXML::TCharacter const*, ICharacterVariationManager::TXML::TCharacter const*);
// FUNCTION: SHH 0x1055b620 ?Reset@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x8254a698
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::Reset();
// FUNCTION: SHH 0x1055b6e0 ??$Add@PBUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPBUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82558698
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>::Add<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff const*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff const*, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff const*);
// FUNCTION: SHH 0x1055b7f0 ?Reset@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x8254a728
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::Reset();
// FUNCTION: SHH 0x1055b8b0 ??$Add@PBUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPBUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x825586d8
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>::Add<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn const*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn const*, ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn const*);
// FUNCTION: SHH 0x1055b9c0 ?Reset@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x82558718
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::Reset();
// FUNCTION: SHH 0x1055ba80 ??$Add@PBUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPBUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255c838
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>::Add<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff const*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff const*, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff const*);
// FUNCTION: SHH 0x1055bba0 ?Reset@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x82555b08
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::Reset();
// FUNCTION: SHH 0x1055bc60 ??$Add@PBUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPBUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255b390
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>::Add<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn const*>(ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn const*, ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn const*);
// FUNCTION: SHH 0x1055bd80 ?Reset@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x82559fa0
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::Reset();
// FUNCTION: SHH 0x1055be40 ??$Add@PBUTVariation@TCharacter@TXML@ICharacterVariationManager@@@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPBUTVariation@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x8255df58
template void TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>::Add<ICharacterVariationManager::TXML::TCharacter::TVariation const*>(ICharacterVariationManager::TXML::TCharacter::TVariation const*, ICharacterVariationManager::TXML::TCharacter::TVariation const*);
// FUNCTION: SHH 0x1055c070 ?Reset@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x8253a400
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::Reset();
// FUNCTION: SHH 0x1055c140 ??$Add@PBUTIKTuningParameters@TXML@ICharacterVariationManager@@@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAEXPBUTIKTuningParameters@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82548060
template void TArray<ICharacterVariationManager::TXML::TIKTuningParameters>::Add<ICharacterVariationManager::TXML::TIKTuningParameters const*>(ICharacterVariationManager::TXML::TIKTuningParameters const*, ICharacterVariationManager::TXML::TIKTuningParameters const*);
// FUNCTION: SHH 0x1055c180 ?Reset@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEXXZ // FUNCTION: SHH360 0x8254e320
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::Reset();
// FUNCTION: SHH 0x1055c240 ??$Add@PBUTLod@TCharacter@TXML@ICharacterVariationManager@@@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAEXPBUTLod@TCharacter@TXML@ICharacterVariationManager@@0@Z // FUNCTION: SHH360 0x82559bd8
template void TArray<ICharacterVariationManager::TXML::TCharacter::TLod>::Add<ICharacterVariationManager::TXML::TCharacter::TLod const*>(ICharacterVariationManager::TXML::TCharacter::TLod const*, ICharacterVariationManager::TXML::TCharacter::TLod const*);
// FUNCTION: SHH 0x1055cce0 ?CreateInstance@?$TScriptDefTemplate@UIModifyCharacter@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82532b40
template IInstance* TScriptDefTemplate<IModifyCharacter>::CreateInstance();
// FUNCTION: SHH 0x1055ce60 ?GetTypeInfo@?$TScriptDefTemplate@UIModifyCharacter@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82538e50
template TTypeInfoPrim TScriptDefTemplate<IModifyCharacter>::GetTypeInfo();
// FUNCTION: SHH 0x1055ce90 ?CreateDefaultInstance@?$TScriptDefTemplate@UIModifyCharacter@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82546538
template IInstance* TScriptDefTemplate<IModifyCharacter>::CreateDefaultInstance();
// FUNCTION: SHH 0x1055d080 ?CreateInstance@?$TScriptDefTemplate@UICharacterVariationManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82532c70
template IInstance* TScriptDefTemplate<ICharacterVariationManager>::CreateInstance();
// FUNCTION: SHH 0x1055d200 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterVariationManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82538e88
template TTypeInfoPrim TScriptDefTemplate<ICharacterVariationManager>::GetTypeInfo();
// FUNCTION: SHH 0x1055d230 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterVariationManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8255b780
template IInstance* TScriptDefTemplate<ICharacterVariationManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x1053a660 ??_EICharacter@@UAEPAXI@Z // FUNCTION: SHH360 0x82552df0
// FUNCTION: SHH 0x1053fc20 ??0?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAE@XZ // FUNCTION: SHH360 0x825338c0
template TArray<ICharacter::TObjectTriggerSeqBind>::TArray();
// FUNCTION: SHH 0x1053fca0 ??1?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@UAE@XZ // FUNCTION: SHH360 0x82540a58
template TArray<ICharacter::TObjectTriggerSeqBind>::~TArray();
// FUNCTION: SHH 0x1053fdb0 ?OnHeapSwitch@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@UAEXXZ // FUNCTION: SHH360 0x82533918
template void TArray<ICharacter::TObjectTriggerSeqBind>::OnHeapSwitch();
// FUNCTION: SHH 0x1053fdf0 ?OnHeapReset@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@UAEXXZ // FUNCTION: SHH360 0x82540ad0
template void TArray<ICharacter::TObjectTriggerSeqBind>::OnHeapReset();
// FUNCTION: SHH 0x1053fed0 ?Add@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAEHABUTObjectTriggerSeqBind@ICharacter@@@Z // FUNCTION: SHH360 0x82549318
template int TArray<ICharacter::TObjectTriggerSeqBind>::Add(ICharacter::TObjectTriggerSeqBind const&);
// FUNCTION: SHH 0x10540070 ??0?$TArray@UTFadeSequence@ICharacter@@@@QAE@XZ // FUNCTION: SHH360 0x82533940
template TArray<ICharacter::TFadeSequence>::TArray();
// FUNCTION: SHH 0x105400f0 ??1?$TArray@UTFadeSequence@ICharacter@@@@UAE@XZ // FUNCTION: SHH360 0x82540b38
template TArray<ICharacter::TFadeSequence>::~TArray();
// FUNCTION: SHH 0x10540200 ?Clear@?$TArray@UTFadeSequence@ICharacter@@@@QAEXXZ // FUNCTION: SHH360 0x82540bb0
template void TArray<ICharacter::TFadeSequence>::Clear();
// FUNCTION: SHH 0x105402a0 ?OnHeapSwitch@?$TArray@UTFadeSequence@ICharacter@@@@UAEXXZ // FUNCTION: SHH360 0x82533998
template void TArray<ICharacter::TFadeSequence>::OnHeapSwitch();
// FUNCTION: SHH 0x105402e0 ?OnHeapReset@?$TArray@UTFadeSequence@ICharacter@@@@UAEXXZ // FUNCTION: SHH360 0x82540bf8
template void TArray<ICharacter::TFadeSequence>::OnHeapReset();
// FUNCTION: SHH 0x10545530 ??_G?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@UAEPAXI@Z // FUNCTION: SHH360 0x825411c8
// FUNCTION: SHH 0x10545570 ??_G?$TArray@UTFadeSequence@ICharacter@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82541218
// FUNCTION: SHH 0x10547dc0 ?At@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAEAAUTObjectTriggerSeqBind@ICharacter@@H@Z // FUNCTION: SHH360 0x82534848
// FUNCTION: SHH 0x10547eb0 ?Expand@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@AAEXH@Z // FUNCTION: SHH360 0x825470e8
template void TArray<ICharacter::TObjectTriggerSeqBind>::Expand(int);
// FUNCTION: SHH 0x10547f50 ?MoveToNewBuffer@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@AAEXXZ // FUNCTION: SHH360 0x82544658
template void TArray<ICharacter::TObjectTriggerSeqBind>::MoveToNewBuffer();
// FUNCTION: SHH 0x10548040 ?At@?$TArray@UTFadeSequence@ICharacter@@@@QAEAAUTFadeSequence@ICharacter@@H@Z // FUNCTION: SHH360 0x82534900
// FUNCTION: SHH 0x10552ba0 ?SetAllocLength@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAEXH@Z // FUNCTION: SHH360 0x82544d48
template void TArray<ICharacter::TObjectTriggerSeqBind>::SetAllocLength(int);
// FUNCTION: SHH 0x10552e00 ?Allocate@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@CAPAUTObjectTriggerSeqBind@ICharacter@@H@Z // VC8 rejects the protected nested return type in an explicit instantiation. // FUNCTION: SHH360 0x82535a08
// FUNCTION: SHH 0x10558560 ?Erase@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAEXPAUTObjectTriggerSeqBind@ICharacter@@0@Z // FUNCTION: SHH360 0x82539eb8
template void TArray<ICharacter::TObjectTriggerSeqBind>::Erase(ICharacter::TObjectTriggerSeqBind*, ICharacter::TObjectTriggerSeqBind*);
// FUNCTION: SHH 0x1055d420 ?CreateInstance@?$TScriptDefTemplate@UICharacter@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82532d90
template IInstance* TScriptDefTemplate<ICharacter>::CreateInstance();
// FUNCTION: SHH 0x1055d5d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacter@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x825540b0
template IInstance* TScriptDefTemplate<ICharacter>::CreateDefaultInstance();
// FUNCTION: SHH 0x10539df0 ??0TLod@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82545ed8
// FUNCTION: SHH 0x10539e60 ??1TLod@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82545f48
// FUNCTION: SHH 0x1053a6a0 ??1TDialogueData@@QAE@XZ // FUNCTION: SHH360 0x82530578
// FUNCTION: SHH 0x1053a720 ??1TCharacterHeadTracker@@QAE@XZ // FUNCTION: SHH360 0x82545f80
// FUNCTION: SHH 0x1053a7d0 ??1TWounds@IWoundManager@@QAE@XZ // FUNCTION: SHH360 0x8254e6d0
// FUNCTION: SHH 0x1053a830 ??1TAnimPreview@@QAE@XZ // FUNCTION: SHH360 0x82545fa8
// FUNCTION: SHH 0x1053d110 ?InsertAtIndex@?$TArray@UTVector@@@@QAEXHABUTVector@@@Z // FUNCTION: SHH360 0x82549058
template void TArray<TVector>::InsertAtIndex(int, const TVector&);
// FUNCTION: SHH 0x1054e0f0 ??1TCharacterModification@IModifyCharacter@@QAE@XZ
// FUNCTION: SHH 0x1054e150 ??0TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x8255a718
// FUNCTION: SHH 0x1054e770 ??1TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x8255a838
// FUNCTION: SHH 0x1054eb70 ??1TBoneMap@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82535440
// FUNCTION: SHH 0x1054ebe0 ??0TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82558d00
// FUNCTION: SHH 0x1054f4f0 ??1TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82558e68
// FUNCTION: SHH 0x1054f8d0 ??1TRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x825449a0
// FUNCTION: SHH 0x1054f8f0 ??1TRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82544a00
// FUNCTION: SHH 0x1054f910 ??0TIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82558ed0
// FUNCTION: SHH 0x1054f9f0 ??1TIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82557890
// FUNCTION: SHH 0x1054fb00 ??0TIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x82559038
// FUNCTION: SHH 0x1054fbe0 ??1TIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@XZ // FUNCTION: SHH360 0x8254ddd0
// FUNCTION: SHH 0x1054fcf0 ??4TCharacterLoadInfo@@QAEAAU0@ABU0@@Z // Needs a cache loading caller that emits the implicit record assignment.
// FUNCTION: SHH 0x1054fd60 ??4TCharacterBoneInfo@@QAEAAU0@ABU0@@Z // Needs a cache loading caller that emits the implicit record assignment.
// FUNCTION: SHH 0x10550910 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // FUNCTION: SHH360 0x82547718
// FUNCTION: SHH 0x10554290 ??0TIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@ABU01234@@Z // FUNCTION: SHH360 0x8255bf90
// FUNCTION: SHH 0x105543d0 ??0TIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@ABU01234@@Z // FUNCTION: SHH360 0x82559dc8
// FUNCTION: SHH 0x10554510 ??0TVariation@TCharacter@TXML@ICharacterVariationManager@@QAE@ABU0123@@Z // FUNCTION: SHH360 0x8255d198
// FUNCTION: SHH 0x10554650 ??_GTBoneMap@TXML@ICharacterVariationManager@@QAEPAXI@Z // FUNCTION: SHH360 0x82535b88
// FUNCTION: SHH 0x105546e0 ??0TCharacter@TXML@ICharacterVariationManager@@QAE@ABU012@@Z // FUNCTION: SHH360 0x8255e4b0
// FUNCTION: SHH 0x10558eb0 ??4TIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAEAAU01234@ABU01234@@Z // FUNCTION: SHH360 0x8255c8b8
// FUNCTION: SHH 0x10558f90 ??4TIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAEAAU01234@ABU01234@@Z // FUNCTION: SHH360 0x8255b638
// FUNCTION: SHH 0x10559070 ??4TVariation@TCharacter@TXML@ICharacterVariationManager@@QAEAAU0123@ABU0123@@Z // FUNCTION: SHH360 0x8255c948
// FUNCTION: SHH 0x10559150 ??4TBoneMap@TXML@ICharacterVariationManager@@QAEAAU012@ABU012@@Z // FUNCTION: SHH360 0x82535fb0
// FUNCTION: SHH 0x105591a0 ??4TCharacter@TXML@ICharacterVariationManager@@QAEAAU012@ABU012@@Z // FUNCTION: SHH360 0x8255e628
// FUNCTION: SHH 0x1055d030 ??_E?$TScriptDefTemplate@UIModifyCharacter@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82532e68
// FUNCTION: SHH 0x1055d3d0 ??_E?$TScriptDefTemplate@UICharacterVariationManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82532eb8
// FUNCTION: SHH 0x1055d770 ??_G?$TScriptDefTemplate@UICharacter@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82532f08
// FUNCTION: SHH 0x105406b0 ?Remove@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAE_NH@Z // FUNCTION: SHH360 0x82549438
template bool TArray<TCharScript_Navigation::TRule_WallSplat>::Remove(int);
// FUNCTION: SHH 0x105449f0 ??$ClearAndDelete@U?$TArray@PAUTCharEventManager@@@@@@YAXAAU?$TArray@PAUTCharEventManager@@@@@Z // FUNCTION: SHH360 0x82543f68
template void ClearAndDelete<TArray<TCharEventManager*> >(TArray<TCharEventManager*>&);
// FUNCTION: SHH 0x10548400 ?At@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAEAAUTRule_WallSplat@TCharScript_Navigation@@H@Z // FUNCTION: SHH360 0x82534b68
template TCharScript_Navigation::TRule_WallSplat& TArray<TCharScript_Navigation::TRule_WallSplat>::At(int);
// FUNCTION: SHH 0x105484f0 ?Erase@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAEXPAUTRule_WallSplat@TCharScript_Navigation@@0@Z // FUNCTION: SHH360 0x82547190
template void TArray<TCharScript_Navigation::TRule_WallSplat>::Erase(TCharScript_Navigation::TRule_WallSplat*, TCharScript_Navigation::TRule_WallSplat*);
// FUNCTION: SHH 0x105485d0 ??$Destroy@PAUTRule_WallSplat@TCharScript_Navigation@@@opt@@YAXPAUTRule_WallSplat@TCharScript_Navigation@@0@Z // FUNCTION: SHH360 0x82544720
template void opt::Destroy<TCharScript_Navigation::TRule_WallSplat*>(TCharScript_Navigation::TRule_WallSplat*, TCharScript_Navigation::TRule_WallSplat*);
// FUNCTION: SHH 0x10548730 ?At@?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@QAEAAUTRule_CarryRule@TCharScript_Navigation@@H@Z // FUNCTION: SHH360 0x82534c78
template TCharScript_Navigation::TRule_CarryRule& TArray<TCharScript_Navigation::TRule_CarryRule>::At(int);
inline TGCharConditionChecker::~TGCharConditionChecker()
{
}
// FUNCTION: SHH 0x1053ac40 ??_GTGReactionConditionChecker@@UAEPAXI@Z // FUNCTION: SHH360 0x8252fe50
// FUNCTION: SHH 0x1053b3d0 ??1TGCharConditionChecker@@UAE@XZ // FUNCTION: SHH360 0x82531968
// FUNCTION: SHH 0x1053b400 ??_GTGCharConditionChecker@@UAEPAXI@Z // FUNCTION: SHH360 0x825387b0
void ICharacter::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1051a710
{
	if (pBaseInformation)
	{
		bool found = false;
		for (int i = 0; pBaseInformation->m_dMeshData[i].m_Description; ++i)
		{
			if (i == m_MeshIdentifier)
			{
				found = true;
				break;
			}
		}
		if (!found)
			m_MeshIdentifier = 0;
		pBaseInformation->CreateMeshSpec(m_meshSpec, "Chars", m_MeshIdentifier, true);
		if (m_SpeakerTag == "NPC")
			m_SpeakerTag = pBaseInformation->Get_DialogueTag(m_MeshIdentifier);
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
	for (int i = dList.Length() - 1; i >= 0; --i)
	{
		if (rtti_cast<TInstRenderDataDefault>(dList[i]))
		{
			delete dList[i];
			dList.Remove(i);
		}
		else
		{
			TInstRenderDataMesh* pMeshData = rtti_cast<TInstRenderDataMesh>(dList[i]);
			if (pMeshData)
				pMeshData->pTextureSetSuffix = pBaseInformation->Get_TextureSuffix(m_TextureIndexStart);
		}
	}
	if (m_pTriggerWhenHit.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenHit, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));
	if (m_pTriggerWhenDying.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenDying, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));
	if (m_pTriggerWhenDyingFromPlayer.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenDyingFromPlayer, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));
	if (m_pTriggerWhenStunned.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenStunned, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));
	if (m_pTriggerWhenNoHealth.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenNoHealth, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));
	if (ai)
		ai->GetAttributes()->SlayEd_QueryDrawInfo(dList, this);
}
int ICharacter::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x1051b1e0
{
	IInstance::SlayEd_Tick(fElapsed);
	m_animPreview.Tick(fElapsed);
	return 0;
}
// FUNCTION: SHH 0x10548220 ?At@?$TArray@UTRegisterCapsule@@@@QBEABUTRegisterCapsule@@H@Z // FUNCTION: SHH360 0x82534a38
template TRegisterCapsule const& TArray<TRegisterCapsule>::At(int)const ;
// FUNCTION: SHH 0x10558770 ??$Serialize@UTXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8255f428
template void TXMLPropertyTextStreamWriter::Serialize<ICharacterVariationManager::TXML>(TXMLPropertyFormatter&, char const*, ICharacterVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x1055afa0 ??$Serialize@UTCharacterLoadInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82545720
template void TXMLPropertyTextStreamWriter::Serialize<TCharacterLoadInfo>(TXMLPropertyFormatter&, char const*, TCharacterLoadInfo&, TArchive&);
// FUNCTION: SHH 0x1055b2e0 ??$Serialize@UTCharacterBoneInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82545808
template void TXMLPropertyTextStreamWriter::Serialize<TCharacterBoneInfo>(TXMLPropertyFormatter&, char const*, TCharacterBoneInfo&, TArchive&);
// FUNCTION: SHH 0x1054df80 ??4TRule_WallSplat@TCharScript_Navigation@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82535340
// FUNCTION: SHH 0x10557af0 ??$UninitializedCopy@PAUTLod@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@opt@@YAXPAUTLod@TCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x82557ff0
// FUNCTION: SHH 0x105583c0 ??$Move@PAUTDelayedScript@@PAU1@@opt@@YAXPAUTDelayedScript@@00@Z // FUNCTION: SHH360 0x82542780
// FUNCTION: SHH 0x10559430 ??$UninitializedCopy@PAUTCharacterModification@IModifyCharacter@@PAU12@@opt@@YAXPAUTCharacterModification@IModifyCharacter@@00@Z // FUNCTION: SHH360 0x82542850
// FUNCTION: SHH 0x10559730 ??$UninitializedCopy@PAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x82557988
// FUNCTION: SHH 0x10559a30 ??$UninitializedCopy@PAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x825579e8
// FUNCTION: SHH 0x10559d50 ??$UninitializedCopy@PAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x8255c5c8
// FUNCTION: SHH 0x1055a080 ??$UninitializedCopy@PAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x8255af70
// FUNCTION: SHH 0x1055a3d0 ??$UninitializedCopy@PAUTVariation@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@opt@@YAXPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x8255da18
// FUNCTION: SHH 0x1055a5b0 ??$UninitializedCopy@PAUTBoneMap@TXML@ICharacterVariationManager@@PAU123@@opt@@YAXPAUTBoneMap@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x82542880
// FUNCTION: SHH 0x1055acf0 ??$UninitializedCopy@PAUTCharacter@TXML@ICharacterVariationManager@@PAU123@@opt@@YAXPAUTCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x8255ebf0
// FUNCTION: SHH 0x1055b720 ??$MoveOpt@PAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x825558b8
// FUNCTION: SHH 0x1055b8f0 ??$MoveOpt@PAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82555a40
// FUNCTION: SHH 0x1055bac0 ??$MoveOpt@PAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8255c278
// FUNCTION: SHH 0x1055bca0 ??$MoveOpt@PAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8255aa88
// FUNCTION: SHH 0x1055be80 ??$MoveOpt@PAUTVariation@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@detail@opt@@YAXPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8255d4b0
// FUNCTION: SHH 0x1055bf60 ??$MoveOpt@PAUTBoneMap@TXML@ICharacterVariationManager@@PAU123@@detail@opt@@YAXPAUTBoneMap@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8253a360
// FUNCTION: SHH 0x1055c280 ??$MoveOpt@PAUTLod@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@detail@opt@@YAXPAUTLod@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82557b30
// FUNCTION: SHH 0x1055c3a0 ??$MoveOpt@PAUTCharacter@TXML@ICharacterVariationManager@@PAU123@@detail@opt@@YAXPAUTCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8255e8d8
// FUNCTION: SHH 0x1055c480 ??$MoveOpt@PAUTCharacterModification@IModifyCharacter@@PAU12@@detail@opt@@YAXPAUTCharacterModification@IModifyCharacter@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8253a5e8
// FUNCTION: SHH 0x1053c350 ?OnMapUnload@?$TDataCache@UTCharacterLoadInfo@@@@QAEXXZ // FUNCTION: SHH360 0x8254cd50
template void TDataCache<TCharacterLoadInfo>::OnMapUnload();
// FUNCTION: SHH 0x1053c4d0 ?OnMapUnload@?$TDataCache@UTCharacterBoneInfo@@@@QAEXXZ // FUNCTION: SHH360 0x8254cf08
template void TDataCache<TCharacterBoneInfo>::OnMapUnload();
// FUNCTION: SHH 0x1053c650 ?OnMapUnload@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x82538fe8
template void THashString<TCharacterLoadInfo const*, 37>::OnMapUnload();
// FUNCTION: SHH 0x1053c7a0 ?Find@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QBE_NAAPBUTCharacterLoadInfo@@PBD@Z // FUNCTION: SHH360 0x825390a8
template bool THashString<TCharacterLoadInfo const*, 37>::Find(TCharacterLoadInfo const*&, const char*) const;
// FUNCTION: SHH 0x1053c860 ?Insert@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QAEXPBDPBUTCharacterLoadInfo@@@Z // FUNCTION: SHH360 0x82539140
template void THashString<TCharacterLoadInfo const*, 37>::Insert(const char*, TCharacterLoadInfo const*);
// FUNCTION: SHH 0x1053ca20 ?OnMapUnload@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QAEXXZ // FUNCTION: SHH360 0x82539350
template void THashString<TCharacterBoneInfo const*, 37>::OnMapUnload();
// FUNCTION: SHH 0x1053cb70 ?Find@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QBE_NAAPBUTCharacterBoneInfo@@PBD@Z // FUNCTION: SHH360 0x82539410
template bool THashString<TCharacterBoneInfo const*, 37>::Find(TCharacterBoneInfo const*&, const char*) const;
// FUNCTION: SHH 0x1053cc30 ?Insert@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QAEXPBDPBUTCharacterBoneInfo@@@Z // FUNCTION: SHH360 0x825394a8
template void THashString<TCharacterBoneInfo const*, 37>::Insert(const char*, TCharacterBoneInfo const*);
// FUNCTION: SHH 0x1053cf90 ?Allocate@?$THashAllocator@PBUTCharacterLoadInfo@@@@QAEPAU?$THashNode@PBUTCharacterLoadInfo@@@@XZ // FUNCTION: SHH360 0x82533220
template THashNode<TCharacterLoadInfo const*>* THashAllocator<TCharacterLoadInfo const*>::Allocate();
// FUNCTION: SHH 0x1053d050 ?Allocate@?$THashAllocator@PBUTCharacterBoneInfo@@@@QAEPAU?$THashNode@PBUTCharacterBoneInfo@@@@XZ // FUNCTION: SHH360 0x825332f8
template THashNode<TCharacterBoneInfo const*>* THashAllocator<TCharacterBoneInfo const*>::Allocate();
// FUNCTION: SHH 0x10541b80 ??$XML_ElementList@UTCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255f2f0
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TCharacter>&, int);
// FUNCTION: SHH 0x10541d80 ??$XML_ElementList@UTBoneMap@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82557620
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TBoneMap>&, int);
// FUNCTION: SHH 0x10541f80 ??$XML_Element@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAUTIKTuningParameters@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x825576c0
template void TXMLPropertyFormatter::XML_Element(const char*, ICharacterVariationManager::TXML::TIKTuningParameters&, const char*, const char*);
// FUNCTION: SHH 0x105420c0 ??$XML_Element@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z // FUNCTION: SHH360 0x8255da98
template void TXMLPropertyFormatter::XML_Element(const char*, ICharacterVariationManager::TXML::TCharacter::TVariation&, const char*, const char*);
// FUNCTION: SHH 0x10542200 ??$XML_ElementList@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255e410
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation>&, int);
// FUNCTION: SHH 0x10542400 ??$XML_ElementList@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x825577a0
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TIKTuningParameters>&, int);
// FUNCTION: SHH 0x10542600 ??$XML_ElementList@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82559c58
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOff>&, int);
// FUNCTION: SHH 0x10542800 ??$XML_ElementList@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x82559cf8
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TRandomPickPartOn>&, int);
// FUNCTION: SHH 0x10542a00 ??$XML_ElementList@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255d0f8
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOff>&, int);
// FUNCTION: SHH 0x10542c00 ??$XML_ElementList@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z // FUNCTION: SHH360 0x8255bef0
template void TXMLPropertyFormatter::XML_ElementList(const char*, TArray<ICharacterVariationManager::TXML::TCharacter::TVariation::TIfPartOn>&, int);
// FUNCTION: SHH 0x10548c80 ??$Prop_AddGrpList__@UTCharacterModification@IModifyCharacter@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCharacterModification@IModifyCharacter@@@@FG0H@Z // FUNCTION: SHH360 0x8254d5a0
// FUNCTION: SHH 0x1055c580 ??0?$TDataCache@UTCharacterLoadInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82542ca0
// FUNCTION: SHH 0x1055c930 ??0?$TDataCache@UTCharacterBoneInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82542d10
// FUNCTION: SHH 0x1053d280 ??$XML_ChildValue@UTString@@@TXMLPropertyFormatter@@QAEXPBDAAUTString@@@Z // FUNCTION: SHH360 0x82546630
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ChildValue<TString>(char const*, TString&);
// FUNCTION: SHH 0x10541990 ??$XML_SerializeBinary@UTXML@ICharacterVariationManager@@@TXMLDataLoader@@SA_NAAUTXML@ICharacterVariationManager@@ABUTFileName@@@Z // FUNCTION: SHH360 0x8255fa60
template bool TXMLDataLoader::XML_SerializeBinary<ICharacterVariationManager::TXML>(ICharacterVariationManager::TXML&, TFileName const&);
// FUNCTION: SHH 0x10545b00 ??$XML_ChildValue@UTString@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z // FUNCTION: SHH360 0x82544150
template void TXMLPropertyTextStreamWriter::XML_ChildValue<TString>(TXMLPropertyFormatter&, char const*, TString&);
// FUNCTION: SHH 0x10548fb0 ??$Res_DeserializeBinary@UTXML@ICharacterVariationManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8255fb58
template void* TXMLDataLoader::Res_DeserializeBinary<ICharacterVariationManager::TXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10549510 ??$Res_DeserializeText@UTXML@ICharacterVariationManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8255ff30
template void* TXMLDataLoader::Res_DeserializeText<ICharacterVariationManager::TXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10549a40 ??$XML_SerializeBinary@UTXML@ICharacterVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXML@ICharacterVariationManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8255f738
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<ICharacterVariationManager::TXML>(ICharacterVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x1054a560 ??$XML_Element@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTIKTuningParameters@TXML@ICharacterVariationManager@@11@Z // FUNCTION: SHH360 0x82554798
template void TXMLPropertyTextStreamWriter::XML_Element<ICharacterVariationManager::TXML::TIKTuningParameters>(TXMLPropertyFormatter&, char const*, ICharacterVariationManager::TXML::TIKTuningParameters&, char const*, char const*);
// FUNCTION: SHH 0x1054a800 ??$XML_Element@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@11@Z // FUNCTION: SHH360 0x8255d5a0
template void TXMLPropertyTextStreamWriter::XML_Element<ICharacterVariationManager::TXML::TCharacter::TVariation>(TXMLPropertyFormatter&, char const*, ICharacterVariationManager::TXML::TCharacter::TVariation&, char const*, char const*);
// FUNCTION: SHH 0x1054c680 ??$Res_DeserializeBinary@UTCharacterLoadInfo@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8254d7b0
template void* TXMLDataLoader::Res_DeserializeBinary<TCharacterLoadInfo>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1054cb90 ??$Res_DeserializeText@UTCharacterLoadInfo@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x825496d8
template void* TXMLDataLoader::Res_DeserializeText<TCharacterLoadInfo>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1054d0c0 ??$Res_DeserializeBinary@UTCharacterBoneInfo@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8254dac0
template void* TXMLDataLoader::Res_DeserializeBinary<TCharacterBoneInfo>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1054d5d0 ??$Res_DeserializeText@UTCharacterBoneInfo@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x825497f8
template void* TXMLDataLoader::Res_DeserializeText<TCharacterBoneInfo>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10553090 ??$XML_DeserializeBinary@UTXML@ICharacterVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXML@ICharacterVariationManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8255f818
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<ICharacterVariationManager::TXML>(ICharacterVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x105532e0 ??$XML_DeserializeText@UTXML@ICharacterVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXML@ICharacterVariationManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8255fe68
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<ICharacterVariationManager::TXML>(char const*, ICharacterVariationManager::TXML&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10553410 ??$Serialize@UTXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXML@ICharacterVariationManager@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8255f570
template void TXMLPropertyFormatter::Serialize<ICharacterVariationManager::TXML>(char const*, ICharacterVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x10553520 ??$XML_DeserializeBinary@UTCharacterLoadInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharacterLoadInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8254a0f8
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TCharacterLoadInfo>(TCharacterLoadInfo&, TArchive&);
// FUNCTION: SHH 0x10553770 ??$XML_DeserializeText@UTCharacterLoadInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharacterLoadInfo@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82547a80
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCharacterLoadInfo>(char const*, TCharacterLoadInfo&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x105538a0 ??$XML_SerializeBinary@UTCharacterLoadInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharacterLoadInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8254a280
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TCharacterLoadInfo>(TCharacterLoadInfo&, TArchive&);
// FUNCTION: SHH 0x105539a0 ??$XML_DeserializeBinary@UTCharacterBoneInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharacterBoneInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8254a360
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TCharacterBoneInfo>(TCharacterBoneInfo&, TArchive&);
// FUNCTION: SHH 0x10553bf0 ??$XML_DeserializeText@UTCharacterBoneInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharacterBoneInfo@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82547b48
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCharacterBoneInfo>(char const*, TCharacterBoneInfo&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10553d20 ??$XML_SerializeBinary@UTCharacterBoneInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharacterBoneInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8254a4e8
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TCharacterBoneInfo>(TCharacterBoneInfo&, TArchive&);
// FUNCTION: SHH 0x10558680 ??$XML_DeserializeText@UTXML@ICharacterVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXML@ICharacterVariationManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8255f9a0
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<ICharacterVariationManager::TXML>(char const*, ICharacterVariationManager::TXML&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x105588d0 ??$Serialize@UTCharacterLoadInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharacterLoadInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82547ec0
template void TXMLPropertyFormatter::Serialize<TCharacterLoadInfo>(char const*, TCharacterLoadInfo&, TArchive&);
// FUNCTION: SHH 0x105589f0 ??$XML_DeserializeText@UTCharacterLoadInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharacterLoadInfo@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82545370
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCharacterLoadInfo>(char const*, TCharacterLoadInfo&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10558ae0 ??$Serialize@UTCharacterBoneInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharacterBoneInfo@@AAUTArchive@@@Z // FUNCTION: SHH360 0x82547f70
template void TXMLPropertyFormatter::Serialize<TCharacterBoneInfo>(char const*, TCharacterBoneInfo&, TArchive&);
// FUNCTION: SHH 0x10558c00 ??$XML_DeserializeText@UTCharacterBoneInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharacterBoneInfo@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x82545430
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCharacterBoneInfo>(char const*, TCharacterBoneInfo&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1055adc0 ??$Deserialize@UTXML@ICharacterVariationManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXML@ICharacterVariationManager@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x8255f608
template void TXMLPropertyFormatter::Deserialize<ICharacterVariationManager::TXML>(char const*, ICharacterVariationManager::TXML&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1055b100 ??$Deserialize@UTCharacterLoadInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharacterLoadInfo@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82542980
template void TXMLPropertyFormatter::Deserialize<TCharacterLoadInfo>(char const*, TCharacterLoadInfo&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1055b440 ??$Deserialize@UTCharacterBoneInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharacterBoneInfo@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x82542ab0
template void TXMLPropertyFormatter::Deserialize<TCharacterBoneInfo>(char const*, TCharacterBoneInfo&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10540bd0 ??$XML_Deserialize@UTXML@ICharacterVariationManager@@@TXMLDataLoader@@SA_NPBDAAUTXML@ICharacterVariationManager@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82560050
template bool TXMLDataLoader::XML_Deserialize<ICharacterVariationManager::TXML>(const char*, ICharacterVariationManager::TXML&, const TFileName&, bool);
// FUNCTION: SHH 0x10549150 ??$XML_DeserializeDelegate@UTXML@ICharacterVariationManager@@@TXMLDataLoader@@SA_NPBDAAUTXML@ICharacterVariationManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82534dc8
template bool TXMLDataLoader::XML_DeserializeDelegate<ICharacterVariationManager::TXML>(const char*, ICharacterVariationManager::TXML&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x105496d0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXML@ICharacterVariationManager@@@TXMLDataLoader@@SAXAAUTXML@ICharacterVariationManager@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x8255fc58
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<ICharacterVariationManager::TXML>(ICharacterVariationManager::TXML&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x10542e70 ??$XML_Deserialize@UTCharacterLoadInfo@@@TXMLDataLoader@@SA_NPBDAAUTCharacterLoadInfo@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x825512a8
template bool TXMLDataLoader::XML_Deserialize<TCharacterLoadInfo>(const char*, TCharacterLoadInfo&, const TFileName&, bool);
// FUNCTION: SHH 0x1054c820 ??$XML_DeserializeDelegate@UTCharacterLoadInfo@@@TXMLDataLoader@@SA_NPBDAAUTCharacterLoadInfo@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82534f28
template bool TXMLDataLoader::XML_DeserializeDelegate<TCharacterLoadInfo>(const char*, TCharacterLoadInfo&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x1054cd50 ??$XML_SerializeBinaryOnlyIfNeeded@UTCharacterLoadInfo@@@TXMLDataLoader@@SAXAAUTCharacterLoadInfo@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x8254d8b0
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TCharacterLoadInfo>(TCharacterLoadInfo&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x10543c30 ??$XML_Deserialize@UTCharacterBoneInfo@@@TXMLDataLoader@@SA_NPBDAAUTCharacterBoneInfo@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x82551a80
template bool TXMLDataLoader::XML_Deserialize<TCharacterBoneInfo>(const char*, TCharacterBoneInfo&, const TFileName&, bool);
// FUNCTION: SHH 0x1054d260 ??$XML_DeserializeDelegate@UTCharacterBoneInfo@@@TXMLDataLoader@@SA_NPBDAAUTCharacterBoneInfo@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x82535088
template bool TXMLDataLoader::XML_DeserializeDelegate<TCharacterBoneInfo>(const char*, TCharacterBoneInfo&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x1054d790 ??$XML_SerializeBinaryOnlyIfNeeded@UTCharacterBoneInfo@@@TXMLDataLoader@@SAXAAUTCharacterBoneInfo@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x8254dbc0
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TCharacterBoneInfo>(TCharacterBoneInfo&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x105456b0 ?Insert@?$TArray@UTVector@@@@QAEPAUTVector@@PAU2@ABU2@@Z // FUNCTION: SHH360 0x82546e70
// FUNCTION: SHH 0x1053a890 ??1TReaction@@QAE@XZ // FUNCTION: SHH360 0x825306a8
// FUNCTION: SHH 0x1053a950 ??1TApplyData@TReaction@@QAE@XZ // FUNCTION: SHH360 0x8252ffd8
// FUNCTION: SHH 0x1053b040 ??4TApplyData@TReaction@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x8252ffe0
// FUNCTION: SHH 0x1053c130 ??4TReaction@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82531b08
// FUNCTION: SHH 0x1053b250 ??1TReactionExt@@QAE@XZ // FUNCTION: SHH360 0x825370c0
// FUNCTION: SHH 0x1053b450 ??0TReactionDescDetailed@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82553bb0
// FUNCTION: SHH 0x1053ba10 ??4TReactionDescDetailed@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82553e78
// FUNCTION: SHH 0x1053bf30 ??0TReactionExt@@QAE@ABU0@@Z // FUNCTION: SHH360 0x825387f8
inline TReaction::TReaction(const TReaction& source) // FUNCTION: SHH 0x1053bfb0 // FUNCTION: SHH360 0x82536988
{
	cueName = source.cueName;
	soundVolume = source.soundVolume;
	pitchVariation = source.pitchVariation;
	pitch = source.pitch;
	attacker = source.attacker;
	defender = source.defender;
	effect = source.effect;
	woundDamageType = source.woundDamageType;
}
inline void TReaction::TApplyData::Clear() // FUNCTION: SHH 0x1053ae40 // FUNCTION: SHH360 0x8252fec8
{
	reaction = "";
	damage = -1;
	skip = -1;
	tween = -1;
	blendWeight = 0.0f;
	timingLengthMod = -1;
	timingLengthMod2 = -1;
	MemSet(&momentumData, 0, sizeof(momentumData));
	homing.Clear();
	homing.nTicks = 0xff;
	stunDamage = -1;
}
inline void TReaction::Clear() // FUNCTION: SHH 0x1053ad50 // FUNCTION: SHH360 0x8252ff60
{
	cueName.Empty();
	effect = TIDString();
	woundDamageType = TIDString();
	attacker.Clear();
	defender.Clear();
}
inline void TReaction::SwapDefenderAttacker() // FUNCTION: SHH 0x1053af20 // FUNCTION: SHH360 0x82536a38
{
	TApplyData temp(attacker);
	attacker = defender;
	defender = temp;
	cueName.Empty();
	effect = TIDString();
	woundDamageType = TIDString();
}
// FUNCTION: SHH 0x1053b140 ??0TApplyData@TReaction@@QAE@ABU01@@Z // FUNCTION: SHH360 0x825300b8
// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x8252f8b0 ?SetEnabled@TCollisionRep@physics@@QAAX_N@Z
// FUNCTION: SHH360 0x8252f8d8 ?UseRigidBodyVelocity@TNavMeshOccupier@@QAAX_N@Z
// FUNCTION: SHH360 0x8252f8e0 ?EnableHACK@TFootstepManager@@QAAXXZ
// FUNCTION: SHH360 0x8252f8f0 ?DisableHACK@TFootstepManager@@QAAXXZ
// FUNCTION: SHH360 0x8252f948 ?Get_RagdollName@TCharacterInformation@@QAAPADH@Z
// FUNCTION: SHH360 0x8252fa50 ?GetTween@TAnimFrameManager@scripting@@QBAMXZ
// FUNCTION: SHH360 0x8252fa58 ?GetTweenLength@TAnimFrameManager@scripting@@QBAMXZ
// FUNCTION: SHH360 0x8252fa60 ?GetAnimName@TSequence@scripting@@QBAPBDXZ
// FUNCTION: SHH360 0x8252fa68 ?GetDefaultSpeed@TSequence@scripting@@QBAMXZ
// FUNCTION: SHH360 0x8252fa70 ?GetLengthModBegin@TSequence@scripting@@QAAHXZ
// FUNCTION: SHH360 0x8252fa78 ?GetLengthModEnd@TSequence@scripting@@QAAHXZ
// FUNCTION: SHH360 0x8252fa80 ?GetLengthModMin@TSequence@scripting@@QAAHXZ
// FUNCTION: SHH360 0x8252fa88 ?GetBoneGroup@TSequence@scripting@@QAAHXZ
// FUNCTION: SHH360 0x8252fa90 ?Get_GuardErosionTimer@TAIBrain@@QBAMXZ
// FUNCTION: SHH360 0x8252fa98 ?Set_GuardErosionTimer@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x8252faa0 ?Increment_GuardErosionTimer@TAIBrain@@QAAXM@Z
// FUNCTION: SHH360 0x8252fab0 ?Get_HitsBlocked@TAIBrain@@QBAHXZ
// FUNCTION: SHH360 0x8252fab8 ?Increment_HitsBlocked@TAIBrain@@QAAXH@Z
// FUNCTION: SHH360 0x8252fac8 ?Get_HitCountBeforeBlocking@TAIBrain@@QBAHXZ
// FUNCTION: SHH360 0x8252fad0 ?Get_BlockCount@TAIBrain@@QBAHXZ
// FUNCTION: SHH360 0x8252fad8 ?Increment_BlockCount@TAIBrain@@QAAXH@Z
// FUNCTION: SHH360 0x8252fae8 ?Get_HitCountBeforeBlowback@TAIBrain@@QBAHXZ
// FUNCTION: SHH360 0x8252faf0 ?Length@TText@localization@@QBAHXZ
// FUNCTION: SHH360 0x8252fb10 ?Get_GuardErosionTime@TAIAttributes@@QAAMXZ
// FUNCTION: SHH360 0x8252fb18 ?Get_GuardResetIncrementTime@TAIAttributes@@QAAMXZ
// FUNCTION: SHH360 0x8252fb20 ?Get_GuardErosionTimeCap@TAIAttributes@@QAAMXZ
// FUNCTION: SHH360 0x8252fb28 ?Get_GuardSequence@TAIAttributes@@QAAAAUTIDString@@XZ
// FUNCTION: SHH360 0x8252fb30 ?Get_BlowbackSequence@TAIAttributes@@QAAAAUTIDString@@XZ
// FUNCTION: SHH360 0x8252fb38 ?UnlockTarget@TTargetHomer@@QAAXXZ
// FUNCTION: SHH360 0x8252fb60 ?GetTweenElapsed@TScriptCharacter@scripting@@QBAMH@Z
// FUNCTION: SHH360 0x8252fb70 ?GetTweenLength@TScriptCharacter@scripting@@QBAMH@Z
// FUNCTION: SHH360 0x8252fb80 ?SetLengthModSpeed@TScriptCharacter@scripting@@QAAXM@Z
// FUNCTION: SHH360 0x8252fb88 ?GetClassInfo@TScriptCharacter@scripting@@QBAPBUTScriptCharacterInfo@2@XZ
// FUNCTION: SHH360 0x8252fb98 ??1TTargetConditionBase@@UAA@XZ
// FUNCTION: SHH360 0x8252fba8 ??1TTC_BlockAllTargeting@@UAA@XZ
// FUNCTION: SHH360 0x8252fbb8 ??1TTC_CheckPlayerHealth@@UAA@XZ
// FUNCTION: SHH360 0x8252fbc8 ??1TTC_AnimStateDisabler@@UAA@XZ
// FUNCTION: SHH360 0x8252fbd8 ??1TTC_DialogDirectorControl@@UAA@XZ
// FUNCTION: SHH360 0x8252fbe8 ??1TTC_DialogTalkerListener@@UAA@XZ
// FUNCTION: SHH360 0x8252fbf8 ??1TTC_NothingToLookAt@@UAA@XZ
// FUNCTION: SHH360 0x8252fc08 ?HeadBoneIndex@TCharacterHeadTracker@@QAAXF@Z
// FUNCTION: SHH360 0x8252fc10 ?XML_GetRootName@TCharacterLoadInfo@@SAPBDXZ
// FUNCTION: SHH360 0x8252fc20 ?XML_GetRootName@TCharacterBoneInfo@@SAPBDXZ
// FUNCTION: SHH360 0x8252fc30 ??0TDynamicHeightData@@QAA@XZ
// FUNCTION: SHH360 0x8252fc60 ??0TCinematicsSaveInfo@@QAA@XZ
// FUNCTION: SHH360 0x8252fc70 ??0TDelayedScript@@QAA@ABUTIDString@@M@Z
// FUNCTION: SHH360 0x8252fca0 ?SetUnlimitedAmmo@ICharacter@@QAAX_N@Z
// FUNCTION: SHH360 0x8252fca8 ??0TObjectTriggerSeqBind@ICharacter@@QAA@HPBUTSequence@scripting@@HH_N1@Z
// FUNCTION: SHH360 0x8252fcc8 ?GetCameraShotLocation@ICharacterCapsules@@QBA_NAAUTMatrix4@@@Z
// FUNCTION: SHH360 0x8252fd60 ?IsCategory@TCharState@@QBA_NPBUTSequence@scripting@@II@Z
// FUNCTION: SHH360 0x8252fdb8 ?IsCategory@TCharState@@QBA_NPBUTSequence@scripting@@III@Z
// FUNCTION: SHH360 0x8252fe40 ??1TGReactionConditionChecker@@UAA@XZ
// FUNCTION: SHH360 0x8252fe98 ??0TApplyData@TReaction@@QAA@XZ
// FUNCTION: SHH360 0x82530190 ?SetConditionOverride@TDialogueEngine@@QAAXPBD@Z
// FUNCTION: SHH360 0x82530198 ?IsFollower@TGrappleManager@@QBA_NXZ
// FUNCTION: SHH360 0x825301c0 ?GetCollidingProjectileTemplate@TProjectileManager@@QBAPBUTProjectileTemplate@@XZ
// FUNCTION: SHH360 0x825301c8 ?GetCollidingObject@TProjectileManager@@QBAPBUIObject@@XZ
// FUNCTION: SHH360 0x825301d0 ?GetTickTime@TInGameSequenceEditor@@QAAMXZ
// FUNCTION: SHH360 0x825301d8 ?IsReinitializing@TGameMapManager@@QAA_NXZ
// FUNCTION: SHH360 0x825302a8 ??1?$TScriptDefTemplate@UIModifyCharacter@@@@UAA@XZ
// FUNCTION: SHH360 0x82530338 ??1?$TScriptDefTemplate@UICharacterVariationManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82530480 ??1?$TScriptDefTemplate@UICharacter@@@@UAA@XZ
// FUNCTION: SHH360 0x825305b8 ??_GTCharState@@QAAPAXI@Z
// FUNCTION: SHH360 0x82530608 ??_GTFootstepManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82530658 ??_GTCharacterProfile@@QAAPAXI@Z
// FUNCTION: SHH360 0x82531af0 ??0TGReactionConditionChecker@@QAA@XZ
// FUNCTION: SHH360 0x82531b00 ??0TCollisionInfo@TScriptFX@@QAA@XZ
// FUNCTION: SHH360 0x825329f8 ??0?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QAA@_NPAU?$THashAllocator@PBUTCharacterLoadInfo@@@@@Z
// FUNCTION: SHH360 0x82532a70 ??0?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QAA@_NPAU?$THashAllocator@PBUTCharacterBoneInfo@@@@@Z
// FUNCTION: SHH360 0x82532ae8 ??0?$TScriptDefTemplate@UIModifyCharacter@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82532b30 ?GetRTTIName@IModifyCharacter@@SAPBDXZ
// FUNCTION: SHH360 0x82532c18 ??0?$TScriptDefTemplate@UICharacterVariationManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82532c60 ?GetRTTIName@ICharacterVariationManager@@SAPBDXZ
// FUNCTION: SHH360 0x82532d48 ??0?$TScriptDefTemplate@UICharacter@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x825330a8 ?Compare@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x825331a8 ?Compare@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QBA_NPBD0@Z
// FUNCTION: SHH360 0x82533208 ??0?$THashNode@PBUTCharacterLoadInfo@@@@QAA@XZ
// FUNCTION: SHH360 0x825332e0 ??0?$THashNode@PBUTCharacterBoneInfo@@@@QAA@XZ
// FUNCTION: SHH360 0x825333b8 ?Length@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QBAHXZ
// FUNCTION: SHH360 0x825333c0 ?Length@?$TArray@UTScrWatch@@@@QBAHXZ
// FUNCTION: SHH360 0x825333c8 ??0?$TArray@PAUTAttackTable@@@@QAA@XZ
// FUNCTION: SHH360 0x825334b8 ?Length@?$TArray@PAUTReactionGenericTable@@@@QBAHXZ
// FUNCTION: SHH360 0x825334c0 ??0?$TArray@PAUTDodgeTable@@@@QAA@XZ
// FUNCTION: SHH360 0x82533538 ?Length@?$TArray@PAUTDodgeTable@@@@QBAHXZ
// FUNCTION: SHH360 0x82533598 ?Length@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x825335a0 ?Length@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x825335a8 ?Length@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x825335b0 ?Length@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x825335b8 ?Length@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82533638 ?Length@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82533640 ?Length@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x82533648 ?Length@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x825336c8 ?Length@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QBAHXZ
// FUNCTION: SHH360 0x825337c0 ?Length@?$TArray@PAUTCharEventManager@@@@QBAHXZ
// FUNCTION: SHH360 0x825338b8 ?Length@?$TArray@UTImmunityEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x82533938 ?Length@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QBAHXZ
// FUNCTION: SHH360 0x825339b8 ?Length@?$TArray@UTFadeSequence@ICharacter@@@@QBAHXZ
// FUNCTION: SHH360 0x82533a38 ?Length@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QBAHXZ
// FUNCTION: SHH360 0x82533a40 ?Length@?$TArray@UTRegisterCapsule@@@@QBAHXZ
// FUNCTION: SHH360 0x82533a48 ?Length@?$TArray@UTRule_LayerRuleData@@@@QBAHXZ
// FUNCTION: SHH360 0x82533a50 ?Length@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QBAHXZ
// FUNCTION: SHH360 0x82533a58 ?Length@?$TArray@UTRule_LayerRule@@@@QBAHXZ
// FUNCTION: SHH360 0x82533a60 ?Length@?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@QBAHXZ
// FUNCTION: SHH360 0x82533a68 ??0?$TArray@PAUTReactionTable@@@@QAA@XZ
// FUNCTION: SHH360 0x82533ae0 ?Length@?$TArray@PAUTReactionTable@@@@QBAHXZ
// FUNCTION: SHH360 0x82533b60 ?Length@?$TArray@PBUTCharacterLoadInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82533be0 ?Length@?$TArray@PBUTCharacterBoneInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82533be8 ??_GTCharEventManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82533c38 ?IsPtrType@?$type_utils@PAUTAttackTable@@@@SA_NXZ
// FUNCTION: SHH360 0x82533c40 ?IsInGlobalHeap@?$type_utils@PAUTAttackTable@@@@SA_NPBUTAttackTable@@@Z
// FUNCTION: SHH360 0x82533c48 ?IsPtrType@?$type_utils@PAUTReactionGenericTable@@@@SA_NXZ
// FUNCTION: SHH360 0x82533c50 ?IsInGlobalHeap@?$type_utils@PAUTReactionGenericTable@@@@SA_NPBUTReactionGenericTable@@@Z
// FUNCTION: SHH360 0x82533c58 ?IsPtrType@?$type_utils@PAUTDodgeTable@@@@SA_NXZ
// FUNCTION: SHH360 0x82533c60 ?IsInGlobalHeap@?$type_utils@PAUTDodgeTable@@@@SA_NPBUTDodgeTable@@@Z
// FUNCTION: SHH360 0x82533c68 ?IsPtrType@?$type_utils@UTDelayedScript@@@@SA_NXZ
// FUNCTION: SHH360 0x82533c70 ?IsInGlobalHeap@?$type_utils@UTDelayedScript@@@@SA_NABUTDelayedScript@@@Z
// FUNCTION: SHH360 0x82533c78 ?IsPtrType@?$type_utils@PAUTCharEventManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82533c80 ?IsInGlobalHeap@?$type_utils@PAUTCharEventManager@@@@SA_NPBUTCharEventManager@@@Z
// FUNCTION: SHH360 0x82533c88 ?IsPtrType@?$type_utils@UTImmunityEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x82533c90 ?IsInGlobalHeap@?$type_utils@UTImmunityEntry@@@@SA_NABUTImmunityEntry@@@Z
// FUNCTION: SHH360 0x82533c98 ?IsPtrType@?$type_utils@UTObjectTriggerSeqBind@ICharacter@@@@SA_NXZ
// FUNCTION: SHH360 0x82533ca0 ?IsInGlobalHeap@?$type_utils@UTObjectTriggerSeqBind@ICharacter@@@@SA_NABUTObjectTriggerSeqBind@ICharacter@@@Z
// FUNCTION: SHH360 0x82533ca8 ?IsPtrType@?$type_utils@PAUTReactionTable@@@@SA_NXZ
// FUNCTION: SHH360 0x82533cb0 ?IsInGlobalHeap@?$type_utils@PAUTReactionTable@@@@SA_NPBUTReactionTable@@@Z
// FUNCTION: SHH360 0x82533cb8 ?IsPtrType@?$type_utils@PBUTCharacterLoadInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82533cc0 ?IsInGlobalHeap@?$type_utils@PBUTCharacterLoadInfo@@@@SA_NPBUTCharacterLoadInfo@@@Z
// FUNCTION: SHH360 0x82533cc8 ?IsPtrType@?$type_utils@PBUTCharacterBoneInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82533cd0 ?IsInGlobalHeap@?$type_utils@PBUTCharacterBoneInfo@@@@SA_NPBUTCharacterBoneInfo@@@Z
// FUNCTION: SHH360 0x82533d60 ??$XML_ChildValue@UTString@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH360 0x82533d70 ??$XML_ChildValue@UTString@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH360 0x82533e08 ?Begin@?$TArray@PAUTAttackTable@@@@QAAPAPAUTAttackTable@@XZ
// FUNCTION: SHH360 0x82533e10 ?Begin@?$TArray@PAUTAttackTable@@@@QBAPBQAUTAttackTable@@XZ
// FUNCTION: SHH360 0x82533e18 ?End@?$TArray@PAUTAttackTable@@@@QAAPAPAUTAttackTable@@XZ
// FUNCTION: SHH360 0x82533e30 ?End@?$TArray@PAUTAttackTable@@@@QBAPBQAUTAttackTable@@XZ
// FUNCTION: SHH360 0x82533ed0 ?Begin@?$TArray@PAUTReactionGenericTable@@@@QAAPAPAUTReactionGenericTable@@XZ
// FUNCTION: SHH360 0x82533ed8 ?End@?$TArray@PAUTReactionGenericTable@@@@QAAPAPAUTReactionGenericTable@@XZ
// FUNCTION: SHH360 0x82533f78 ?Begin@?$TArray@PAUTDodgeTable@@@@QAAPAPAUTDodgeTable@@XZ
// FUNCTION: SHH360 0x82533f80 ?Begin@?$TArray@PAUTDodgeTable@@@@QBAPBQAUTDodgeTable@@XZ
// FUNCTION: SHH360 0x82533f88 ?End@?$TArray@PAUTDodgeTable@@@@QAAPAPAUTDodgeTable@@XZ
// FUNCTION: SHH360 0x82533fa0 ?End@?$TArray@PAUTDodgeTable@@@@QBAPBQAUTDodgeTable@@XZ
// FUNCTION: SHH360 0x82534040 ?Begin@?$TArray@PAUTTargetConditionBase@@@@QAAPAPAUTTargetConditionBase@@XZ
// FUNCTION: SHH360 0x825340d8 ?Begin@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825340e0 ?End@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534180 ?Begin@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534188 ?End@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534228 ?Begin@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534230 ?End@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825342d0 ?Begin@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825342d8 ?End@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534378 ?Begin@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534380 ?End@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534420 ?Begin@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAAPAUTBoneMap@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534428 ?End@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAAPAUTBoneMap@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825344c8 ?Begin@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAAPAUTIKTuningParameters@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825344d0 ?End@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAAPAUTIKTuningParameters@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534570 ?Begin@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTLod@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534578 ?End@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTLod@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534618 ?Begin@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82534620 ?End@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAAPAUTCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825346c0 ?Begin@?$TArray@UTDelayedScript@@@@QAAPAUTDelayedScript@@XZ
// FUNCTION: SHH360 0x825346c8 ?Begin@?$TArray@PAUTCharEventManager@@@@QAAPAPAUTCharEventManager@@XZ
// FUNCTION: SHH360 0x825346d0 ?End@?$TArray@PAUTCharEventManager@@@@QAAPAPAUTCharEventManager@@XZ
// FUNCTION: SHH360 0x82534770 ?Begin@?$TArray@U?$TArray@H@@@@QAAPAU?$TArray@H@@XZ
// FUNCTION: SHH360 0x82534778 ?Begin@?$TArray@UTImmunityEntry@@@@QAAPAUTImmunityEntry@@XZ
// FUNCTION: SHH360 0x82534780 ?End@?$TArray@UTImmunityEntry@@@@QAAPAUTImmunityEntry@@XZ
// FUNCTION: SHH360 0x82534820 ?Begin@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAAPAUTObjectTriggerSeqBind@ICharacter@@XZ
// FUNCTION: SHH360 0x82534828 ?End@?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAAPAUTObjectTriggerSeqBind@ICharacter@@XZ
// FUNCTION: SHH360 0x825348d8 ?Begin@?$TArray@UTFadeSequence@ICharacter@@@@QAAPAUTFadeSequence@ICharacter@@XZ
// FUNCTION: SHH360 0x825348e0 ?End@?$TArray@UTFadeSequence@ICharacter@@@@QAAPAUTFadeSequence@ICharacter@@XZ
// FUNCTION: SHH360 0x82534990 ?Begin@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QAAPAU?$IInstancePtr@UITeleportTarget@@@@XZ
// FUNCTION: SHH360 0x82534998 ?End@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QAAPAU?$IInstancePtr@UITeleportTarget@@@@XZ
// FUNCTION: SHH360 0x82534b48 ?Begin@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAAPAUTRule_WallSplat@TCharScript_Navigation@@XZ
// FUNCTION: SHH360 0x82534b50 ?End@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAAPAUTRule_WallSplat@TCharScript_Navigation@@XZ
// FUNCTION: SHH360 0x82534d00 ?Begin@?$TArray@PAUTReactionTable@@@@QAAPAPAUTReactionTable@@XZ
// FUNCTION: SHH360 0x82534d08 ?Begin@?$TArray@PAUTReactionTable@@@@QBAPBQAUTReactionTable@@XZ
// FUNCTION: SHH360 0x82534d10 ?End@?$TArray@PAUTReactionTable@@@@QAAPAPAUTReactionTable@@XZ
// FUNCTION: SHH360 0x82534d28 ?End@?$TArray@PAUTReactionTable@@@@QBAPBQAUTReactionTable@@XZ
// FUNCTION: SHH360 0x825351e8 ?GetPtr@?$IInstancePtr@UITeleportTarget@@@@QBAPAUITeleportTarget@@XZ
// FUNCTION: SHH360 0x825351f0 ?Begin@?$TArray@PBUTCharacterLoadInfo@@@@QAAPAPBUTCharacterLoadInfo@@XZ
// FUNCTION: SHH360 0x825351f8 ?End@?$TArray@PBUTCharacterLoadInfo@@@@QAAPAPBUTCharacterLoadInfo@@XZ
// FUNCTION: SHH360 0x82535298 ?Begin@?$TArray@PBUTCharacterBoneInfo@@@@QAAPAPBUTCharacterBoneInfo@@XZ
// FUNCTION: SHH360 0x825352a0 ?End@?$TArray@PBUTCharacterBoneInfo@@@@QAAPAPBUTCharacterBoneInfo@@XZ
// FUNCTION: SHH360 0x82535400 ??0TBoneMap@TXML@ICharacterVariationManager@@QAA@XZ
// FUNCTION: SHH360 0x82535480 ?IsPtrType@?$type_utils@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82535488 ?IsInGlobalHeap@?$type_utils@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@SA_NABUTLod@TCharacter@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x82535490 ?Capacity@?$TArray@UTVector@@@@QBAHXZ
// FUNCTION: SHH360 0x825354c0 ??$DestroyOpt@PAPAUTAttackTable@@@detail@opt@@YAXPAPAUTAttackTable@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825354f0 ??$DestroyOpt@PAPAUTReactionGenericTable@@@detail@opt@@YAXPAPAUTReactionGenericTable@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535520 ??$DestroyOpt@PAPAUTDodgeTable@@@detail@opt@@YAXPAPAUTDodgeTable@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535528 ?Length@?$TArray@PAUTTargetConditionBase@@@@QBAHXZ
// FUNCTION: SHH360 0x82535530 ??$DestroyOpt@PAPAUTTargetConditionBase@@@detail@opt@@YAXPAPAUTTargetConditionBase@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535890 ??$DestroyOpt@PAUTIKTuningParameters@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTIKTuningParameters@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82535910 ?Length@?$TArray@UTDelayedScript@@@@QBAHXZ
// FUNCTION: SHH360 0x82535968 ??$DestroyOpt@PAPAUTCharEventManager@@@detail@opt@@YAXPAPAUTCharEventManager@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535970 ?Length@?$TArray@U?$TArray@H@@@@QBAHXZ
// FUNCTION: SHH360 0x82535978 ??$DestroyOpt@PAU?$TArray@H@@@detail@opt@@YAXPAU?$TArray@H@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82535a00 ??$DestroyOpt@PAUTImmunityEntry@@@detail@opt@@YAXPAUTImmunityEntry@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82535a38 ??$DestroyOpt@PAUTObjectTriggerSeqBind@ICharacter@@@detail@opt@@YAXPAUTObjectTriggerSeqBind@ICharacter@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82535a40 ??$DestroyOpt@PAUTFadeSequence@ICharacter@@@detail@opt@@YAXPAUTFadeSequence@ICharacter@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82535a70 ??$DestroyOpt@PAPAUTReactionTable@@@detail@opt@@YAXPAPAUTReactionTable@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535aa0 ??$DestroyOpt@PAPBUTCharacterLoadInfo@@@detail@opt@@YAXPAPBUTCharacterLoadInfo@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535ad0 ??$DestroyOpt@PAPBUTCharacterBoneInfo@@@detail@opt@@YAXPAPBUTCharacterBoneInfo@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535ad8 ??0TCharacterModification@IModifyCharacter@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82535b10 ??0TBoneMap@TXML@ICharacterVariationManager@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x82535bf0 ??_GTDelayedScript@@QAAPAXI@Z
// FUNCTION: SHH360 0x82535c40 ??1TRule_WallSplat@TCharScript_Navigation@@QAA@XZ
// FUNCTION: SHH360 0x82535c48 ?IsPtrType@?$type_utils@UTCharacterModification@IModifyCharacter@@@@SA_NXZ
// FUNCTION: SHH360 0x82535c50 ?IsInGlobalHeap@?$type_utils@UTCharacterModification@IModifyCharacter@@@@SA_NABUTCharacterModification@IModifyCharacter@@@Z
// FUNCTION: SHH360 0x82535c58 ??$MoveBackwardsOpt@UTVector@@@detail@opt@@YAXPAUTVector@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535c80 ??$UninitializedCopyOpt@PAPAUTAttackTable@@PAPAU1@@detail@opt@@YAXPAPAUTAttackTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535ca8 ??$UninitializedCopyOpt@PAPAUTReactionGenericTable@@PAPAU1@@detail@opt@@YAXPAPAUTReactionGenericTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535cd0 ??$UninitializedCopyOpt@PAPAUTDodgeTable@@PAPAU1@@detail@opt@@YAXPAPAUTDodgeTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535cf8 ?Back@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535d08 ?Back@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535d18 ?Back@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535dd0 ?Back@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535e88 ?Back@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535e98 ?Back@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAAAAUTBoneMap@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535ea8 ?Back@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAAAAUTIKTuningParameters@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535ee0 ?Back@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82535ef0 ??$UninitializedCopyOpt@PAPAUTCharEventManager@@PAPAU1@@detail@opt@@YAXPAPAUTCharEventManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535f18 ??1?$IInstancePtr@UITeleportTarget@@@@QAA@XZ
// FUNCTION: SHH360 0x82535f20 ??$UninitializedCopyOpt@PAPAUTReactionTable@@PAPAU1@@detail@opt@@YAXPAPAUTReactionTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535f48 ??$Serialize@UTXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82535f60 ??$UninitializedCopyOpt@PAPBUTCharacterLoadInfo@@PAPBU1@@detail@opt@@YAXPAPBUTCharacterLoadInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82535f88 ??$UninitializedCopyOpt@PAPBUTCharacterBoneInfo@@PAPBU1@@detail@opt@@YAXPAPBUTCharacterBoneInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82536008 ??4TDelayedScript@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82536050 ?IsPtrType@?$type_utils@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82536058 ?IsInGlobalHeap@?$type_utils@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NABUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x82536060 ?IsPtrType@?$type_utils@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82536068 ?IsInGlobalHeap@?$type_utils@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NABUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x82536070 ?IsPtrType@?$type_utils@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82536078 ?IsInGlobalHeap@?$type_utils@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NABUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x82536080 ?IsPtrType@?$type_utils@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82536088 ?IsInGlobalHeap@?$type_utils@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NABUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x82536090 ?IsPtrType@?$type_utils@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x82536098 ?IsInGlobalHeap@?$type_utils@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@SA_NABUTVariation@TCharacter@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x825360a0 ?IsPtrType@?$type_utils@UTBoneMap@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x825360a8 ?IsInGlobalHeap@?$type_utils@UTBoneMap@TXML@ICharacterVariationManager@@@@SA_NABUTBoneMap@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x825360b0 ?IsPtrType@?$type_utils@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x825360b8 ?IsInGlobalHeap@?$type_utils@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@SA_NABUTIKTuningParameters@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x825360c0 ?IsPtrType@?$type_utils@UTCharacter@TXML@ICharacterVariationManager@@@@SA_NXZ
// FUNCTION: SHH360 0x825360c8 ?IsInGlobalHeap@?$type_utils@UTCharacter@TXML@ICharacterVariationManager@@@@SA_NABUTCharacter@TXML@ICharacterVariationManager@@@Z
// FUNCTION: SHH360 0x825360d0 ??$MoveOpt@PAUTAttackTable@@@detail@opt@@YAXPAPAUTAttackTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825360f0 ??$MoveOpt@PAUTReactionGenericTable@@@detail@opt@@YAXPAPAUTReactionGenericTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82536110 ??$MoveOpt@PAUTDodgeTable@@@detail@opt@@YAXPAPAUTDodgeTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825362a0 ??$placement_new@UTDelayedScript@@U1@@@YAPAUTDelayedScript@@PAXABU0@@Z
// FUNCTION: SHH360 0x825362d8 ??$MoveOpt@PAUTCharEventManager@@@detail@opt@@YAXPAPAUTCharEventManager@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x825362f8 ??$placement_new@UTImmunityEntry@@U1@@@YAPAUTImmunityEntry@@PAXABU0@@Z
// FUNCTION: SHH360 0x82536330 ??$placement_new@UTObjectTriggerSeqBind@ICharacter@@U12@@@YAPAUTObjectTriggerSeqBind@ICharacter@@PAXABU01@@Z
// FUNCTION: SHH360 0x82536368 ??$MoveOpt@PAUTReactionTable@@@detail@opt@@YAXPAPAUTReactionTable@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82536388 ??$Serialize@UTCharacterLoadInfo@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825363a0 ??$Serialize@UTCharacterLoadInfo@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825363b8 ??$Serialize@UTCharacterLoadInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825363d0 ??$Serialize@UTCharacterBoneInfo@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x825363e8 ??$Serialize@UTCharacterBoneInfo@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82536400 ??$Serialize@UTCharacterBoneInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82536418 ??$MoveOpt@PBUTCharacterLoadInfo@@@detail@opt@@YAXPAPBUTCharacterLoadInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82536438 ??$MoveOpt@PBUTCharacterBoneInfo@@@detail@opt@@YAXPAPBUTCharacterBoneInfo@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82536458 ?Begin@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536460 ?End@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536478 ?Begin@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536480 ?End@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536498 ?Begin@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825364a0 ?End@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825364b8 ?Begin@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825364c0 ?End@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825364d8 ?Begin@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825364e0 ?End@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTVariation@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x825364f8 ?Begin@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QBAPBUTBoneMap@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536500 ?End@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QBAPBUTBoneMap@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536518 ?Begin@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QBAPBUTIKTuningParameters@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536520 ?End@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QBAPBUTIKTuningParameters@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536538 ?Begin@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTLod@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536540 ?End@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QBAPBUTLod@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82536558 ??$Deserialize@UTXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82536570 ??$Deserialize@UTXML@ICharacterVariationManager@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82536588 ??$Deserialize@UTXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825365a0 ??$Deserialize@UTCharacterLoadInfo@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825365b8 ??$Deserialize@UTCharacterLoadInfo@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825365d0 ??$Deserialize@UTCharacterLoadInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x825365e8 ??$Deserialize@UTCharacterBoneInfo@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82536600 ??$Deserialize@UTCharacterBoneInfo@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82536618 ??$Deserialize@UTCharacterBoneInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82536630 ??$placement_new@UTCharacterModification@IModifyCharacter@@U12@@@YAPAUTCharacterModification@IModifyCharacter@@PAXABU01@@Z
// FUNCTION: SHH360 0x82536678 ??$placement_new@UTBoneMap@TXML@ICharacterVariationManager@@U123@@@YAPAUTBoneMap@TXML@ICharacterVariationManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x82536690 ??$placement_new@UTIKTuningParameters@TXML@ICharacterVariationManager@@U123@@@YAPAUTIKTuningParameters@TXML@ICharacterVariationManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x82536800 ?GetRTTI@IModifyCharacter@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82536838 ?GetRTTI@ICharacterVariationManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82536870 ??0TPhysicsData@ICharacter@@QAA@XZ
// FUNCTION: SHH360 0x82538600 ??0TReactionExt@@QAA@XZ
// FUNCTION: SHH360 0x82538680 ??0TGCharConditionChecker@@QAA@XZ
// FUNCTION: SHH360 0x82538998 ??4TReactionExt@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82538ef8 ??_G?$THashAllocator@PBUTCharacterLoadInfo@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82538f70 ??_G?$THashAllocator@PBUTCharacterBoneInfo@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x825396b8 ??A?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QBAABUTBoneGroup@TScriptCharacterInfo@scripting@@H@Z
// FUNCTION: SHH360 0x825396c8 ??A?$TArray@PAUTAttackTable@@@@QAAAAPAUTAttackTable@@H@Z
// FUNCTION: SHH360 0x825396d0 ??A?$TArray@PAUTReactionGenericTable@@@@QAAAAPAUTReactionGenericTable@@H@Z
// FUNCTION: SHH360 0x825396d8 ??A?$TArray@PAUTDodgeTable@@@@QAAAAPAUTDodgeTable@@H@Z
// FUNCTION: SHH360 0x825396e0 ??A?$TArray@UTCharacterModification@IModifyCharacter@@@@QAAAAUTCharacterModification@IModifyCharacter@@H@Z
// FUNCTION: SHH360 0x825396e8 ??A?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x825396f0 ??A?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x825396f8 ??A?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x82539700 ??A?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x82539708 ??A?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x82539710 ??A?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAAAAUTBoneMap@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x82539718 ??A?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAAAAUTIKTuningParameters@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x82539720 ??A?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTLod@TCharacter@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x82539728 ??A?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTCharacter@TXML@ICharacterVariationManager@@H@Z
// FUNCTION: SHH360 0x82539730 ??A?$TArray@PAUTCharEventManager@@@@QAAAAPAUTCharEventManager@@H@Z
// FUNCTION: SHH360 0x82539738 ??A?$TArray@UTImmunityEntry@@@@QAAAAUTImmunityEntry@@H@Z
// FUNCTION: SHH360 0x82539740 ??A?$TArray@UTObjectTriggerSeqBind@ICharacter@@@@QAAAAUTObjectTriggerSeqBind@ICharacter@@H@Z
// FUNCTION: SHH360 0x82539748 ??A?$TArray@UTFadeSequence@ICharacter@@@@QAAAAUTFadeSequence@ICharacter@@H@Z
// FUNCTION: SHH360 0x82539750 ??A?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QAAAAU?$IInstancePtr@UITeleportTarget@@@@H@Z
// FUNCTION: SHH360 0x82539758 ??A?$TArray@UTRegisterCapsule@@@@QBAABUTRegisterCapsule@@H@Z
// FUNCTION: SHH360 0x82539768 ??A?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAAAAUTRule_WallSplat@TCharScript_Navigation@@H@Z
// FUNCTION: SHH360 0x82539770 ??A?$TArray@UTRule_LayerRule@@@@QAAAAUTRule_LayerRule@@H@Z
// FUNCTION: SHH360 0x82539778 ??A?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@QAAAAUTRule_CarryRule@TCharScript_Navigation@@H@Z
// FUNCTION: SHH360 0x82539780 ??A?$TArray@PAUTReactionTable@@@@QAAAAPAUTReactionTable@@H@Z
// FUNCTION: SHH360 0x82539788 ??C?$IInstancePtr@UITeleportTarget@@@@QBAPAUITeleportTarget@@XZ
// FUNCTION: SHH360 0x82539790 ??A?$TArray@PBUTCharacterLoadInfo@@@@QAAAAPBUTCharacterLoadInfo@@H@Z
// FUNCTION: SHH360 0x82539798 ??A?$TArray@PBUTCharacterBoneInfo@@@@QAAAAPBUTCharacterBoneInfo@@H@Z
// FUNCTION: SHH360 0x825397a0 ??$XML_ChildValue@UTString@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTString@@@Z
// FUNCTION: SHH360 0x825397f8 ??$Destroy@PAPAUTAttackTable@@@opt@@YAXPAPAUTAttackTable@@0@Z
// FUNCTION: SHH360 0x82539800 ??$Destroy@PAPAUTReactionGenericTable@@@opt@@YAXPAPAUTReactionGenericTable@@0@Z
// FUNCTION: SHH360 0x82539808 ??$Destroy@PAPAUTDodgeTable@@@opt@@YAXPAPAUTDodgeTable@@0@Z
// FUNCTION: SHH360 0x82539810 ?End@?$TArray@PAUTTargetConditionBase@@@@QAAPAPAUTTargetConditionBase@@XZ
// FUNCTION: SHH360 0x82539828 ??$Destroy@PAPAUTTargetConditionBase@@@opt@@YAXPAPAUTTargetConditionBase@@0@Z
// FUNCTION: SHH360 0x82539830 ??$Destroy@PAUTIKTuningParameters@TXML@ICharacterVariationManager@@@opt@@YAXPAUTIKTuningParameters@TXML@ICharacterVariationManager@@0@Z
// FUNCTION: SHH360 0x82539838 ?Back@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTLod@TCharacter@TXML@ICharacterVariationManager@@XZ
// FUNCTION: SHH360 0x82539848 ?End@?$TArray@UTDelayedScript@@@@QAAPAUTDelayedScript@@XZ
// FUNCTION: SHH360 0x82539860 ??$Destroy@PAPAUTCharEventManager@@@opt@@YAXPAPAUTCharEventManager@@0@Z
// FUNCTION: SHH360 0x82539868 ?End@?$TArray@U?$TArray@H@@@@QAAPAU?$TArray@H@@XZ
// FUNCTION: SHH360 0x82539880 ??$Destroy@PAU?$TArray@H@@@opt@@YAXPAU?$TArray@H@@0@Z
// FUNCTION: SHH360 0x825398b0 ??$Destroy@PAUTImmunityEntry@@@opt@@YAXPAUTImmunityEntry@@0@Z
// FUNCTION: SHH360 0x825398b8 ??$Destroy@PAUTObjectTriggerSeqBind@ICharacter@@@opt@@YAXPAUTObjectTriggerSeqBind@ICharacter@@0@Z
// FUNCTION: SHH360 0x825398c0 ??$Destroy@PAUTFadeSequence@ICharacter@@@opt@@YAXPAUTFadeSequence@ICharacter@@0@Z
// FUNCTION: SHH360 0x825398c8 ??$Destroy@PAPAUTReactionTable@@@opt@@YAXPAPAUTReactionTable@@0@Z
// FUNCTION: SHH360 0x825398d0 ??$Destroy@PAPBUTCharacterLoadInfo@@@opt@@YAXPAPBUTCharacterLoadInfo@@0@Z
// FUNCTION: SHH360 0x825398d8 ??$Destroy@PAPBUTCharacterBoneInfo@@@opt@@YAXPAPBUTCharacterBoneInfo@@0@Z
// FUNCTION: SHH360 0x825398e0 ??4TCharacterModification@IModifyCharacter@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82539938 ??$MoveBackwards@PAUTVector@@PAU1@@opt@@YAXPAUTVector@@00@Z
// FUNCTION: SHH360 0x82539960 ??$UninitializedCopy@PAPAUTAttackTable@@PAPAU1@@opt@@YAXPAPAUTAttackTable@@00@Z
// FUNCTION: SHH360 0x82539988 ??$UninitializedCopy@PAPAUTReactionGenericTable@@PAPAU1@@opt@@YAXPAPAUTReactionGenericTable@@00@Z
// FUNCTION: SHH360 0x825399b0 ??$UninitializedCopy@PAPAUTDodgeTable@@PAPAU1@@opt@@YAXPAPAUTDodgeTable@@00@Z
// FUNCTION: SHH360 0x825399d8 ??$DestroyOpt@PAUTBoneMap@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTBoneMap@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82539a38 ??$DestroyOpt@PAUTDelayedScript@@@detail@opt@@YAXPAUTDelayedScript@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82539a88 ??$UninitializedCopy@PAPAUTCharEventManager@@PAPAU1@@opt@@YAXPAPAUTCharEventManager@@00@Z
// FUNCTION: SHH360 0x82539ab0 ??$UninitializedCopy@PAPAUTReactionTable@@PAPAU1@@opt@@YAXPAPAUTReactionTable@@00@Z
// FUNCTION: SHH360 0x82539ad8 ??$UninitializedCopy@PAPBUTCharacterLoadInfo@@PAPBU1@@opt@@YAXPAPBUTCharacterLoadInfo@@00@Z
// FUNCTION: SHH360 0x82539b00 ??$UninitializedCopy@PAPBUTCharacterBoneInfo@@PAPBU1@@opt@@YAXPAPBUTCharacterBoneInfo@@00@Z
// FUNCTION: SHH360 0x82539b28 ??_G?$IInstancePtr@UITeleportTarget@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82539b68 ??_GTRule_WallSplat@TCharScript_Navigation@@QAAPAXI@Z
// FUNCTION: SHH360 0x82539bc0 ??$Move@PAPAUTAttackTable@@PAPAU1@@opt@@YAXPAPAUTAttackTable@@00@Z
// FUNCTION: SHH360 0x82539c88 ??$Move@PAPAUTReactionGenericTable@@PAPAU1@@opt@@YAXPAPAUTReactionGenericTable@@00@Z
// FUNCTION: SHH360 0x82539ca8 ??$Move@PAPAUTDodgeTable@@PAPAU1@@opt@@YAXPAPAUTDodgeTable@@00@Z
// FUNCTION: SHH360 0x82539d60 ??$UninitializedCopyOpt@PAUTDelayedScript@@PAU1@@detail@opt@@YAXPAUTDelayedScript@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82539e50 ??$Move@PAPAUTCharEventManager@@PAPAU1@@opt@@YAXPAPAUTCharEventManager@@00@Z
// FUNCTION: SHH360 0x82539e70 ??$UninitializedCopyOpt@PAUTImmunityEntry@@PAU1@@detail@opt@@YAXPAUTImmunityEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82539f90 ??$UninitializedCopyOpt@PAUTObjectTriggerSeqBind@ICharacter@@PAU12@@detail@opt@@YAXPAUTObjectTriggerSeqBind@ICharacter@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82539fd8 ??$Move@PAPAUTReactionTable@@PAPAU1@@opt@@YAXPAPAUTReactionTable@@00@Z
// FUNCTION: SHH360 0x8253a0a0 ??$Move@PAPBUTCharacterLoadInfo@@PAPBU1@@opt@@YAXPAPBUTCharacterLoadInfo@@00@Z
// FUNCTION: SHH360 0x8253a168 ??$Move@PAPBUTCharacterBoneInfo@@PAPBU1@@opt@@YAXPAPBUTCharacterBoneInfo@@00@Z
// FUNCTION: SHH360 0x8253a188 ??$MoveOpt@PAUTDelayedScript@@PAU1@@detail@opt@@YAXPAUTDelayedScript@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8253a1f0 ??$MoveOpt@PAUTImmunityEntry@@PAU1@@detail@opt@@YAXPAUTImmunityEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8253a238 ??$MoveOpt@PAUTObjectTriggerSeqBind@ICharacter@@PAU12@@detail@opt@@YAXPAUTObjectTriggerSeqBind@ICharacter@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8253a280 ??$UninitializedCopyOpt@PAUTCharacterModification@IModifyCharacter@@PAU12@@detail@opt@@YAXPAUTCharacterModification@IModifyCharacter@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8253a2d8 ??$UninitializedCopyOpt@PAUTBoneMap@TXML@ICharacterVariationManager@@PAU123@@detail@opt@@YAXPAUTBoneMap@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8253a468 ??$UninitializedCopyOpt@PAUTIKTuningParameters@TXML@ICharacterVariationManager@@PAU123@@detail@opt@@YAXPAUTIKTuningParameters@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8253a4b8 ??$MoveOpt@PAUTIKTuningParameters@TXML@ICharacterVariationManager@@PAU123@@detail@opt@@YAXPAUTIKTuningParameters@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8253a508 ??$Deserialize@UTCharacterLoadInfo@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterLoadInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8253a578 ??$Deserialize@UTCharacterBoneInfo@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCharacterBoneInfo@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x8253c2d0 ??_GTReactionExt@@QAAPAXI@Z
// FUNCTION: SHH360 0x8253fe60 ?Find@?$TDataCache@UTCharacterLoadInfo@@@@QAA_NPBDAAPBUTCharacterLoadInfo@@@Z
// FUNCTION: SHH360 0x8253fec8 ?Add@?$TDataCache@UTCharacterLoadInfo@@@@QAAXPBDPBUTCharacterLoadInfo@@@Z
// FUNCTION: SHH360 0x8253ff90 ?Find@?$TDataCache@UTCharacterBoneInfo@@@@QAA_NPBDAAPBUTCharacterBoneInfo@@@Z
// FUNCTION: SHH360 0x8253fff8 ?Add@?$TDataCache@UTCharacterBoneInfo@@@@QAAXPBDPBUTCharacterBoneInfo@@@Z
// FUNCTION: SHH360 0x82541728 ??$Destroy@PAUTBoneMap@TXML@ICharacterVariationManager@@@opt@@YAXPAUTBoneMap@TXML@ICharacterVariationManager@@0@Z
// FUNCTION: SHH360 0x82541f28 ??$UninitializedCopy@PAUTDelayedScript@@PAU1@@opt@@YAXPAUTDelayedScript@@00@Z
// FUNCTION: SHH360 0x82542090 ??$UninitializedCopy@PAUTImmunityEntry@@PAU1@@opt@@YAXPAUTImmunityEntry@@00@Z
// FUNCTION: SHH360 0x825420e0 ??$UninitializedCopy@PAUTObjectTriggerSeqBind@ICharacter@@PAU12@@opt@@YAXPAUTObjectTriggerSeqBind@ICharacter@@00@Z
// FUNCTION: SHH360 0x82542130 ??$DestroyOpt@PAU?$IInstancePtr@UITeleportTarget@@@@@detail@opt@@YAXPAU?$IInstancePtr@UITeleportTarget@@@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82542138 ??$DestroyOpt@PAUTRule_WallSplat@TCharScript_Navigation@@@detail@opt@@YAXPAUTRule_WallSplat@TCharScript_Navigation@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x825427b0 ??$Move@PAUTImmunityEntry@@PAU1@@opt@@YAXPAUTImmunityEntry@@00@Z
// FUNCTION: SHH360 0x82542800 ??$Move@PAUTObjectTriggerSeqBind@ICharacter@@PAU12@@opt@@YAXPAUTObjectTriggerSeqBind@ICharacter@@00@Z
// FUNCTION: SHH360 0x825428b0 ??$Move@PAUTBoneMap@TXML@ICharacterVariationManager@@PAU123@@opt@@YAXPAUTBoneMap@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x825428e0 ??$UninitializedCopy@PAUTIKTuningParameters@TXML@ICharacterVariationManager@@PAU123@@opt@@YAXPAUTIKTuningParameters@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x82542930 ??$Move@PAUTIKTuningParameters@TXML@ICharacterVariationManager@@PAU123@@opt@@YAXPAUTIKTuningParameters@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x82542be0 ??$Move@PAUTCharacterModification@IModifyCharacter@@PAU12@@opt@@YAXPAUTCharacterModification@IModifyCharacter@@00@Z
// FUNCTION: SHH360 0x82542d08 ??1?$TDataCache@UTCharacterLoadInfo@@@@QAA@XZ
// FUNCTION: SHH360 0x82542d78 ??1?$TDataCache@UTCharacterBoneInfo@@@@QAA@XZ
// FUNCTION: SHH360 0x82543398 ??1TTargetSelector@@QAA@XZ
// FUNCTION: SHH360 0x82544718 ??$Destroy@PAU?$IInstancePtr@UITeleportTarget@@@@@opt@@YAXPAU?$IInstancePtr@UITeleportTarget@@@@0@Z
// FUNCTION: SHH360 0x82544948 ??0TRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAA@XZ
// FUNCTION: SHH360 0x825449a8 ??0TRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAA@XZ
// FUNCTION: SHH360 0x82544a08 ?Reserve@?$TArray@PAUTAttackTable@@@@QAAXH@Z
// FUNCTION: SHH360 0x82544a20 ?Reserve@?$TArray@PAUTDodgeTable@@@@QAAXH@Z
// FUNCTION: SHH360 0x82544ee0 ?Reserve@?$TArray@PAUTReactionTable@@@@QAAXH@Z
// FUNCTION: SHH360 0x82544ef8 ??_GTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82544f48 ??_GTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82547258 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@UAA@XZ
// FUNCTION: SHH360 0x825472b0 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@UTCharacterModification@IModifyCharacter@@UTProperty_GroupInterface@@PAU23@@@QAA@XZ
// FUNCTION: SHH360 0x825474c8 ?GetRTTIName@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@SAPBDXZ
// FUNCTION: SHH360 0x82547558 ?GetRTTI@?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82547818 ??$DestroyOpt@PAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82547868 ??$DestroyOpt@PAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82547960 ?Reserve@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x82547a28 ?Reserve@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x82547c10 ??_GTLod@TCharacter@TXML@ICharacterVariationManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82548fa8 ?AccumulateData@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QBAXAAU?$TArray@PBUTCharacterLoadInfo@@@@@Z
// FUNCTION: SHH360 0x82549000 ?AccumulateData@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QBAXAAU?$TArray@PBUTCharacterBoneInfo@@@@@Z
// FUNCTION: SHH360 0x82549498 ??$Prop_AddInstPtrList@UITeleportTarget@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@FGUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x82549970 ??0?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x82549db0 ??0?$TProperty_GroupList@UTCharacterModification@IModifyCharacter@@@@QAA@XZ
// FUNCTION: SHH360 0x8254a020 ?AddAndGet@?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@QAAAAUTBoneMap@TXML@ICharacterVariationManager@@ABU234@@Z
// FUNCTION: SHH360 0x8254a060 ?AddAndGet@?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@QAAAAUTIKTuningParameters@TXML@ICharacterVariationManager@@ABU234@@Z
// FUNCTION: SHH360 0x8254a0a0 ??$DestroyOpt@PAUTLod@TCharacter@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTLod@TCharacter@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8254e048 ??_GTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x8254e2d8 ??4TLod@TCharacter@TXML@ICharacterVariationManager@@QAAAAU0123@ABU0123@@Z
// FUNCTION: SHH360 0x8254e3b0 ?InitState@TCharScriptData@@QAAXPAUTCharState@@PAUTReactionTable@@AAU?$TArray@PAUTReactionTable@@@@1AAU?$TArray@PAUTAttackTable@@@@AAU?$TArray@PAUTDodgeTable@@@@@Z
// FUNCTION: SHH360 0x825512a0 ??$Prop_AddGrpList_@UTCharacterModification@IModifyCharacter@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTCharacterModification@IModifyCharacter@@@@FG0H@Z
// FUNCTION: SHH360 0x825522a8 ??$DestroyOpt@PAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82552330 ??$XML_SerializationDelegate@UTBoneMap@TXML@ICharacterVariationManager@@@@YAXAAUTBoneMap@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82552338 ??$XML_SerializationDelegate@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@YAXAAUTIKTuningParameters@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82552340 ??$XML_SerializationDelegate@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@YAXAAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82552358 ??$XML_SerializationDelegate@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@YAXAAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82552370 ??0TRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAA@ABU01234@@Z
// FUNCTION: SHH360 0x825523e0 ??0TRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAA@ABU01234@@Z
// FUNCTION: SHH360 0x82552450 ??4TRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAAAAU01234@ABU01234@@Z
// FUNCTION: SHH360 0x82552480 ??4TRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAAAAU01234@ABU01234@@Z
// FUNCTION: SHH360 0x82552588 ??$placement_new@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@U12345@@@YAPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAXABU01234@@Z
// FUNCTION: SHH360 0x825525a0 ??$placement_new@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@U12345@@@YAPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAXABU01234@@Z
// FUNCTION: SHH360 0x82554660 ??$XML_ElementList@UTBoneMap@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneMap@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x82554738 ??$XML_Element@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTIKTuningParameters@TXML@ICharacterVariationManager@@11@Z
// FUNCTION: SHH360 0x82554790 ??$XML_Element@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTIKTuningParameters@TXML@ICharacterVariationManager@@11@Z
// FUNCTION: SHH360 0x82554948 ??$XML_Element@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTIKTuningParameters@TXML@ICharacterVariationManager@@11@Z
// FUNCTION: SHH360 0x82554e28 ??$XML_ElementList@UTIKTuningParameters@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIKTuningParameters@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x825550f8 ??$XML_ElementList@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x82555470 ??$XML_ElementList@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x825555f0 ??0TLod@TCharacter@TXML@ICharacterVariationManager@@QAA@ABU0123@@Z
// FUNCTION: SHH360 0x825557f8 ??$UninitializedCopyOpt@PAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82555980 ??$UninitializedCopyOpt@PAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82555b98 ??$placement_new@UTLod@TCharacter@TXML@ICharacterVariationManager@@U1234@@@YAPAUTLod@TCharacter@TXML@ICharacterVariationManager@@PAXABU0123@@Z
// FUNCTION: SHH360 0x825578f8 ??_GTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x825579b8 ??$Move@PAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x82557a18 ??$Move@PAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x82557a48 ??$UninitializedCopyOpt@PAUTLod@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@detail@opt@@YAXPAUTLod@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82557c28 ??$DestroyOpt@PAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82558140 ??$Move@PAUTLod@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@opt@@YAXPAUTLod@TCharacter@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x82558298 ?Reserve@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x82558358 ?Reserve@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x825587a8 ?Reserve@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x825591a0 ?AddAndGet@?$TArray@UTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTRandomPickPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@ABU23456@@Z
// FUNCTION: SHH360 0x825591e0 ?AddAndGet@?$TArray@UTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTRandomPickPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@ABU23456@@Z
// FUNCTION: SHH360 0x825592c8 ??_GTVariation@TCharacter@TXML@ICharacterVariationManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x82559950 ??$DestroyOpt@PAUTVariation@TCharacter@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82559c18 ?AddAndGet@?$TArray@UTLod@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTLod@TCharacter@TXML@ICharacterVariationManager@@ABU2345@@Z
// FUNCTION: SHH360 0x8255a030 ??$placement_new@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@U12345@@@YAPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAXABU01234@@Z
// FUNCTION: SHH360 0x8255a8e0 ??$XML_SerializationDelegate@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@YAXAAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8255a8e8 ??_GTCharacter@TXML@ICharacterVariationManager@@QAAPAXI@Z
// FUNCTION: SHH360 0x8255aa38 ??$UninitializedCopyOpt@PAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8255ae48 ??$XML_ElementList@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x8255af20 ??$DestroyOpt@PAUTCharacter@TXML@ICharacterVariationManager@@@detail@opt@@YAXPAUTCharacter@TXML@ICharacterVariationManager@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8255afc0 ??$Move@PAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x8255b3d0 ??0TXML@ICharacterVariationManager@@QAA@XZ
// FUNCTION: SHH360 0x8255b450 ??1TXML@ICharacterVariationManager@@QAA@XZ
// FUNCTION: SHH360 0x8255b5f8 ?AddAndGet@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@ABU23456@@Z
// FUNCTION: SHH360 0x8255bb30 ?Reserve@?$TArray@UTIfPartOn@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x8255c130 ??$placement_new@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@U12345@@@YAPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAXABU01234@@Z
// FUNCTION: SHH360 0x8255c220 ??$XML_SerializationDelegate@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@YAXAAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8255c228 ??$UninitializedCopyOpt@PAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@detail@opt@@YAXPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8255c4f0 ??$XML_ElementList@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x8255c618 ??$Move@PAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@PAU12345@@opt@@YAXPAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x8255c878 ?AddAndGet@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@ABU23456@@Z
// FUNCTION: SHH360 0x8255cd38 ?Reserve@?$TArray@UTIfPartOff@TVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x8255d368 ??$placement_new@UTVariation@TCharacter@TXML@ICharacterVariationManager@@U1234@@@YAPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@PAXABU0123@@Z
// FUNCTION: SHH360 0x8255d458 ??$XML_SerializationDelegate@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@YAXAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8255d460 ??$UninitializedCopyOpt@PAUTVariation@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@detail@opt@@YAXPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8255d540 ??$XML_Element@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@11@Z
// FUNCTION: SHH360 0x8255d598 ??$XML_Element@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@11@Z
// FUNCTION: SHH360 0x8255d750 ??$XML_Element@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@11@Z
// FUNCTION: SHH360 0x8255d940 ??$XML_ElementList@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x8255da68 ??$Move@PAUTVariation@TCharacter@TXML@ICharacterVariationManager@@PAU1234@@opt@@YAXPAUTVariation@TCharacter@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x8255de70 ?Reserve@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x8255e0e8 ?AddAndGet@?$TArray@UTVariation@TCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTVariation@TCharacter@TXML@ICharacterVariationManager@@ABU2345@@Z
// FUNCTION: SHH360 0x8255e6b0 ??$placement_new@UTCharacter@TXML@ICharacterVariationManager@@U123@@@YAPAUTCharacter@TXML@ICharacterVariationManager@@PAXABU012@@Z
// FUNCTION: SHH360 0x8255e768 ??$XML_SerializationDelegate@UTCharacter@TXML@ICharacterVariationManager@@@@YAXAAUTCharacter@TXML@ICharacterVariationManager@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8255e888 ??$UninitializedCopyOpt@PAUTCharacter@TXML@ICharacterVariationManager@@PAU123@@detail@opt@@YAXPAUTCharacter@TXML@ICharacterVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8255eb18 ??$XML_ElementList@UTCharacter@TXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@H@Z
// FUNCTION: SHH360 0x8255ec40 ??$Move@PAUTCharacter@TXML@ICharacterVariationManager@@PAU123@@opt@@YAXPAUTCharacter@TXML@ICharacterVariationManager@@00@Z
// FUNCTION: SHH360 0x8255ef68 ?Reserve@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAAXH@Z
// FUNCTION: SHH360 0x8255f168 ?AddAndGet@?$TArray@UTCharacter@TXML@ICharacterVariationManager@@@@QAAAAUTCharacter@TXML@ICharacterVariationManager@@ABU234@@Z
// FUNCTION: SHH360 0x8255f420 ??$Serialize@UTXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8255f500 ??$Serialize@UTXML@ICharacterVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8255f508 ??$Deserialize@UTXML@ICharacterVariationManager@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTXML@ICharacterVariationManager@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH360 0x83191100 static ??__E?g_initialCharacterBoundOffset@ICharacter@@2UTVector@@A@@YAXXZ
// FUNCTION: SHH360 0x83191130 static ??__Eg_CharacterLoadInfoCache@@YAXXZ
// FUNCTION: SHH360 0x83191188 static ??__Eg_CharacterBoneInfoCache@@YAXXZ
// FUNCTION: SHH360 0x831911e0 static ??__E__s_IModifyCharacterScriptDef@@YAXXZ
// FUNCTION: SHH360 0x83191250 static ??__E__s_ICharacterVariationManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x831912c0 static ??__Eg_idsDefault@@YAXXZ
// FUNCTION: SHH360 0x83191300 static ??__E__s_ICharacterScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832debe0 static ??__FidsError2@?1??GetMappedBoneName@ICharacterVariationManager@@QAAXAAUTIDString@@U2@1@Z@YAXXZ
// FUNCTION: SHH360 0x832debf0 static ??__FidsError1@?1??GetMappedBoneName@ICharacterVariationManager@@QAAXAAUTIDString@@U2@1@Z@YAXXZ
// FUNCTION: SHH360 0x832dec00 static ??__F__s_IModifyCharacterScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dec10 static ??__F__s_ICharacterVariationManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dec20 static ??__F__s_ICharacterScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832dec30 static ??__Fg_CharacterLoadInfoCache@@YAXXZ
// FUNCTION: SHH360 0x832dec40 static ??__Fg_CharacterBoneInfoCache@@YAXXZ
// FUNCTION: SHH360 0x8252f798 static ValidateName

#ifdef _XBOX
// FUNCTION: SHH360 0x825396c0 ??A?$TArray@UTScrWatch@@@@QBAABUTScrWatch@@H@Z
template TScrWatch const& TArray<TScrWatch>::operator[](int) const;
// FUNCTION: SHH360 0x82539760 ??A?$TArray@UTRule_LayerRuleData@@@@QAAAAUTRule_LayerRuleData@@H@Z
template TRule_LayerRuleData& TArray<TRule_LayerRuleData>::operator[](int);
#endif
