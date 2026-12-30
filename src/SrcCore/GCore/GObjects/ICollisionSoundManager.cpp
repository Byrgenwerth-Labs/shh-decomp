#include "ICollisionSoundManager.h"
#include "IDynamicMesh.h"
#include "InstanceManager.h"
#include "GO.h"
#include "GOTypes.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.h"
#include "StdMathTrig.h"
#include "StdMathInclude.h"
#include "StdMathMatrix.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#undef PlaySound // windows.h (TXMLPropertyFormatter.hpp) maps PlaySound to PlaySoundA; the member keeps its name
#include "GCoreReal.h"
INSTANCE_IMPLEMENT(ICollisionSoundManager, IEntity) // FUNCTION: SHH 0x1083b320 // FUNCTION: SHH 0x1083b330 // FUNCTION: SHH 0x1083b340 // FUNCTION: SHH 0x1083b350 // FUNCTION: SHH 0x1083b360 // FUNCTION: SHH360 0x82766010 // FUNCTION: SHH360 0x82766020 // FUNCTION: SHH360 0x82766030 // FUNCTION: SHH360 0x82766038 // FUNCTION: SHH360 0x82766048

// GLOBAL: SHH 0x118e9298
const char* COLLISION_EVENT_TYPES[] = {
	"None",
	"Bounce",
	"Slide",
	"Crash",
	"Roll",
	0
};

TActiveCollisionSound::TActiveCollisionSound(int objectID, TCollisionEventType eEventType, const TString& soundBankName, const TString& soundCueName) // FUNCTION: SHH 0x1083b3a0 // FUNCTION: SHH360 0x82767060
{
	m_sound.Init(*soundBankName, *soundCueName);
	m_objectID = objectID;
	m_eEventType = eEventType;
}
#ifdef _XBOX
void TActiveCollisionSound::Play(const TMatrix4& position, float volume) // FUNCTION: SHH360 0x82766078
{
	m_sound.Set3DPosition(position);
	m_sound.Play(MMin(MMax(volume, GCORE_REAL(0.25)), GCORE_REAL(0.75)));
}
#else
void TActiveCollisionSound::Play(const TMatrix4& position, float volume, int objectID) // FUNCTION: SHH 0x1083b420
{
	m_sound.LinkToObject(objectID);
	m_sound.Play(MMin(MMax(volume, GCORE_REAL(0.25)), GCORE_REAL(0.75)));
}
#endif
bool TActiveCollisionSound::IsPlaying() // FUNCTION: SHH 0x1083b4b0 // FUNCTION: SHH360 0x827660f0
{
	return m_sound.IsPlaying();
}




void TCollisionSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b4d0 // The shared XML formatter helpers leave different inline stack reservations. // FUNCTION: SHH360 0x82769978
{
	f.XML_Attr("SoundBankName", m_soundBankName);
	f.XML_Attr("SoundCueName", m_soundCueName);
}

void TCollisionSound::DetermineSoundName(TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b510 // FUNCTION: SHH360 0x827660f8
{
	soundBankName = m_soundBankName;
	soundCueName = m_soundCueName;
}





void TCollisionEvent::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b540 // FUNCTION: SHH360 0x8276a710
{
	f.XML_EnumAttr("EventName", reinterpret_cast<int&>(m_eEventType), COLLISION_EVENT_TYPES);
	f.XML_ElementList("CollisionSound", m_dSoundList, 0x7fffffff);
}

void TCollisionEvent::DetermineSoundName(TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b5a0 // FUNCTION: SHH360 0x82767528
{
	int index = TGO::RandInt(m_dSoundList.Length());
	m_dSoundList[index].DetermineSoundName(soundBankName, soundCueName);
}




void TCollisionMaterial::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b5f0 // FUNCTION: SHH360 0x8276b988
{
	f.XML_Attr("MaterialName", m_materialName);
	f.XML_ElementList("CollisionEvent", m_dEventList, 0x7fffffff);
}

void TCollisionMaterial::DetermineSoundName(TCollisionEventType eEventType, TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b640 // FUNCTION: SHH360 0x82767578
{
	for (int i = 0, numEvents = m_dEventList.Length(); i < numEvents; ++i)
	{
		if (m_dEventList[i].GetEventType() == eEventType)
			m_dEventList[i].DetermineSoundName(soundBankName, soundCueName);
	}
}




void TCollisionSoundEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1083b6b0 // FUNCTION: SHH360 0x8276c770
{
	f.XML_ElementList("CollisionMaterial", m_dMaterialList, 0x7fffffff);
}

void TCollisionSoundEntry::DetermineSoundName(const TIDString& materialName, TCollisionEventType eEventType, TString& soundBankName, TString& soundCueName) // FUNCTION: SHH 0x1083b6f0 // The material-name comparison emits more instructions than retail. // FUNCTION: SHH360 0x827676c8
{
	for (int i = 0, numMaterials = m_dMaterialList.Length(); i < numMaterials; ++i)
	{
		if (m_dMaterialList[i].GetMaterialName() == materialName || (materialName.IsEmpty() && m_dMaterialList[i].GetMaterialName() == TIDStringLiteral("default")))
		{
			m_dMaterialList[i].DetermineSoundName(eEventType, soundBankName, soundCueName);
			break;
		}
	}
}





ICollisionSoundManager::ICollisionSoundManager() // FUNCTION: SHH 0x1083b930 // FUNCTION: SHH360 0x827683d8
{
	m_TimeActive = 0.0f;
	managerFlags |= MANAGERFLAG_SINGLETON;
}

ICollisionSoundManager::~ICollisionSoundManager() // FUNCTION: SHH 0x1083b9c0 // FUNCTION: SHH360 0x8276b468
{
	CleanupSingleton();
}

void ICollisionSoundManager::CleanupSingleton() // FUNCTION: SHH 0x1083ba40 // FUNCTION: SHH360 0x8276b200
{
	CleanupStoppedSounds();
	ClearAndDelete(m_dEntryList);
}

TCollisionSoundEntry* ICollisionSoundManager::FindEntry(const TString& entryName) const // FUNCTION: SHH 0x1083ba70 // FUNCTION: SHH360 0x827678e0
{
	for (int i = 0, numEntries = m_dEntryList.Length(); i < numEntries; ++i)
	{
		if (StrICmp(m_dEntryList[i]->GetName(), *entryName) == 0)
		{
			return m_dEntryList[i];
		}
	}

	return 0;
}

TActiveCollisionSound* ICollisionSoundManager::FindActiveSound(int objectID, TCollisionEventType eEventType) const // FUNCTION: SHH 0x1083bb00 // FUNCTION: SHH360 0x82767a08
{
	for (int i = 0, numActive = m_dActiveSoundList.Length(); i < numActive; ++i)
	{
		if (m_dActiveSoundList[i]->GetObjectID() == objectID &&
			m_dActiveSoundList[i]->GetCollisionEventType() == eEventType)
			return m_dActiveSoundList[i];
	}

	return 0;
}

void ICollisionSoundManager::PreCacheSoundEntry(const TString& entryName) // FUNCTION: SHH 0x1083bbb0 // FUNCTION: SHH360 0x8276a780
{
	if (FindEntry(entryName))
		return;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(entryName, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(entryName, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(entryName, RESOURCETYPE_XML, 0);

	TCollisionSoundEntry* pSoundEntry = new TCollisionSoundEntry(entryName);
	m_dEntryList.Add(pSoundEntry);
}

bool ICollisionSoundManager::LoadCollisionEntryList() // FUNCTION: SHH 0x1083bdd0 // FUNCTION: SHH360 0x8276db00
{
	for (int i = 0, num = m_dEntryList.Length(); i < num; ++i)
	{
		TCollisionSoundEntry* pEntry = m_dEntryList[i];
		TXMLDataLoader::XML_Deserialize("CollisionSoundEntry", *pEntry, pEntry->GetName(), true);
	}

	return true;
}

bool ICollisionSoundManager::Init() // FUNCTION: SHH 0x1083be80 // FUNCTION: SHH360 0x82766148
{
	if (!IEntity::Init())
		return false;

	return true;
}


void ICollisionSoundManager::InitInLevel() // FUNCTION: SHH 0x1083bea0 // FUNCTION: SHH360 0x8276dbd8
{
	TArray<IDynamicMesh*> dList;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dList), TProximity(),
		IDynamicMesh::GetClassScriptDef(), true, -1, true);

	for (int i = 0, count = dList.Length(); i < count; ++i)
	{
		IDynamicMesh* pMesh = dList[i];
		if (!pMesh->GetCollisionSoundEntry().IsEmpty())
			PreCacheSoundEntry(pMesh->GetCollisionSoundEntry());
	}

	if (!LoadCollisionEntryList())
		return;
}

void ICollisionSoundManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1083bff0 // The active-list check and time update need original-path comparison. // FUNCTION: SHH360 0x82769200
{
	CleanupStoppedSounds();

	if (m_dActiveSoundList.IsEmpty())
	{
		m_TimeActive -= params.elapsed;
		if (m_TimeActive <= 0.0)
			SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}

void ICollisionSoundManager::CleanupStoppedSounds() // FUNCTION: SHH 0x1083c080 // FUNCTION: SHH360 0x82768ca0
{
	for (int i = m_dActiveSoundList.Length() - 1; i >= 0; --i)
	{
		if (!m_dActiveSoundList[i]->IsPlaying())
		{
			TActiveCollisionSound* pSound = m_dActiveSoundList[i];
			m_dActiveSoundList.Remove(i);
			delete pSound;
		}
	}
}

void ICollisionSoundManager::DetermineEventType(const TEventParams_Bump& params, TCollisionEventType& eEventType) // FUNCTION: SHH 0x1083c150 // FUNCTION: SHH360 0x82767108
{
	eEventType = CollisionEventType_None;

	if (params.m_incomingVelocity.Length() < 2.0)
		return;

	float fNormalSpeed = MAbs(params.m_incomingVelocity ^ params.m_normal);

	if (fNormalSpeed > 40.0)
	{
		if (fNormalSpeed < 100.0)
		{
			eEventType = CollisionEventType_Crash;
			return;
		}
		else
		{
			eEventType = CollisionEventType_Bounce;
			return;
		}
	}

	float fNormal = MAbs(params.m_incomingVelocity ^ params.m_normal);
	float fTangent = (params.m_incomingVelocity - params.m_normal * fNormal).Length();

	if (fNormal < 5.0 && fTangent > 5.0)
	{
		eEventType = CollisionEventType_Slide;
		return;
	}

	// Original dead store (kept under /Od; retail writes 1 to [esp+0xb]).
	bool bNoEvent = true;
}

void ICollisionSoundManager::DetermineSoundPosition(const TEventParams_Bump& params, TMatrix4& matrix) // FUNCTION: SHH 0x1083c2f0 // FUNCTION: SHH360 0x82766180
{
	matrix.Identity();
	matrix.rl = params.m_contactPoint;
}

void ICollisionSoundManager::DetermineSoundVolume(const TEventParams_Bump& params, float& volume) // FUNCTION: SHH 0x1083c330 // FUNCTION: SHH360 0x827661d8
{
	volume = params.m_incomingVelocity.Length() / GCORE_REAL(200.0);
}

void ICollisionSoundManager::PlaySound(int objectID, const TEventParams_Bump& params, const TString& entryName) // FUNCTION: SHH 0x1083c360 // FUNCTION: SHH360 0x82769288
{
	if (TGO::GetTotalElapsedGameTime() < 5.0f)
		return;

	if (TGO::Cine_IsCutsceneRunning())
		return;

	TCollisionEventType eEventType;
	DetermineEventType(params, eEventType);

	if (eEventType == CollisionEventType_None)
		return;

	TString soundBankName;
	TString soundCueName;

	TMatrix4 position;
	DetermineSoundPosition(params, position);

	float volume;
	DetermineSoundVolume(params, volume);

	TCollisionSoundEntry* pEntry = FindEntry(entryName);
	if (!pEntry)
		return;

	const TBaseProperty* pProp = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(params.m_surfaceMaterialId);
	pEntry->DetermineSoundName(pProp->m_name, eEventType, soundBankName, soundCueName);

	TActiveCollisionSound* pActiveSound = FindActiveSound(objectID, eEventType);
	if (pActiveSound)
		return;
	if (!soundCueName.Length())
		return;
	pActiveSound = new TActiveCollisionSound(objectID, eEventType, soundBankName, soundCueName);
#ifdef _XBOX
	pActiveSound->Play(position, volume);
#else
	pActiveSound->Play(position, volume, objectID);
#endif
	m_dActiveSoundList.Add(pActiveSound);
	m_TimeActive = 2.0f;
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}
// Header-owned RTTI and compiler-generated functions in ICollisionSoundManager.obj:
// FUNCTION: SHH 0x1083cc00 ?GetTypeInfo@ICollisionSoundManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82768498
// FUNCTION: SHH 0x1083cc30 ?IsTypeOf@ICollisionSoundManager@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x827684d0
// FUNCTION: SHH 0x1083ccc0 ?GetParentTypeInfo@ICollisionSoundManager@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82768560
// FUNCTION: SHH 0x1083ccf0 ?GetTypeName@ICollisionSoundManager@@UAEPBDXZ // FUNCTION: SHH360 0x82768480
// FUNCTION: SHH 0x1083cd10 ?IsEditorType@ICollisionSoundManager@@UBE_NXZ // FUNCTION: SHH360 0x82768490
// FUNCTION: SHH 0x1083cd20 ??_GICollisionSoundManager@@UAEPAXI@Z // FUNCTION: SHH360 0x8276b790
// FUNCTION: SHH 0x10841730 ??1TCollisionSound@@QAE@XZ // FUNCTION: SHH360 0x82766b38
// FUNCTION: SHH 0x10841790 ??1TCollisionEvent@@QAE@XZ // FUNCTION: SHH360 0x82768a18
// FUNCTION: SHH 0x108417b0 ??1TCollisionMaterial@@QAE@XZ // FUNCTION: SHH360 0x827697e0
// FUNCTION: SHH 0x10844ff0 ??_G?$TScriptDefTemplate@UICollisionSoundManager@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82766338

// FUNCTION: SHH 0x1083cff0 ??0?$TArray@PAUTCollisionSoundEntry@@@@QAE@XZ // FUNCTION: SHH360 0x82766418
// FUNCTION: SHH 0x1083d070 ??1?$TArray@PAUTCollisionSoundEntry@@@@UAE@XZ // FUNCTION: SHH360 0x82767b40
// FUNCTION: SHH 0x1083d160 ?OnHeapSwitch@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82766470
// FUNCTION: SHH 0x1083d1a0 ?OnHeapReset@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ // FUNCTION: SHH360 0x82767bb8
// FUNCTION: SHH 0x1083d260 ?Add@?$TArray@PAUTCollisionSoundEntry@@@@QAEHABQAUTCollisionSoundEntry@@@Z // FUNCTION: SHH360 0x82768de8
// FUNCTION: SHH 0x1083d3c0 ??0?$TArray@PAUTActiveCollisionSound@@@@QAE@XZ // FUNCTION: SHH360 0x82766498
// FUNCTION: SHH 0x1083d440 ??1?$TArray@PAUTActiveCollisionSound@@@@UAE@XZ // FUNCTION: SHH360 0x82767c20
// FUNCTION: SHH 0x1083d530 ?OnHeapSwitch@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ // FUNCTION: SHH360 0x827664f0
// FUNCTION: SHH 0x1083d570 ?OnHeapReset@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ // FUNCTION: SHH360 0x82767c98
// FUNCTION: SHH 0x1083d630 ?Add@?$TArray@PAUTActiveCollisionSound@@@@QAEHABQAUTActiveCollisionSound@@@Z // FUNCTION: SHH360 0x82768ec8
// FUNCTION: SHH 0x1083d790 ?Remove@?$TArray@PAUTActiveCollisionSound@@@@QAE_NH@Z // FUNCTION: SHH360 0x827687c0
// FUNCTION: SHH 0x1083ed00 ??_G?$TArray@PAUTCollisionSoundEntry@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82767d00
// FUNCTION: SHH 0x1083ed40 ??_G?$TArray@PAUTActiveCollisionSound@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82767d50
// FUNCTION: SHH 0x1083f6b0 ?Clear@?$TArray@PAUTCollisionSoundEntry@@@@QAEXXZ // FUNCTION: SHH360 0x82767dd0
// FUNCTION: SHH 0x1083f730 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QAEAAPAUTCollisionSoundEntry@@H@Z // FUNCTION: SHH360 0x82766760
// FUNCTION: SHH 0x1083f820 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QBEABQAUTCollisionSoundEntry@@H@Z // FUNCTION: SHH360 0x827667e8
// FUNCTION: SHH 0x1083f910 ?Expand@?$TArray@PAUTCollisionSoundEntry@@@@AAEXH@Z // FUNCTION: SHH360 0x82768870
// FUNCTION: SHH 0x1083f9b0 ?MoveToNewBuffer@?$TArray@PAUTCollisionSoundEntry@@@@AAEXXZ // FUNCTION: SHH360 0x82767e18
// FUNCTION: SHH 0x1083fa60 ?At@?$TArray@PAUTActiveCollisionSound@@@@QAEAAPAUTActiveCollisionSound@@H@Z // FUNCTION: SHH360 0x82766890
// FUNCTION: SHH 0x1083fb50 ?At@?$TArray@PAUTActiveCollisionSound@@@@QBEABQAUTActiveCollisionSound@@H@Z // FUNCTION: SHH360 0x82766918
// FUNCTION: SHH 0x1083fc40 ?Erase@?$TArray@PAUTActiveCollisionSound@@@@QAEXPAPAUTActiveCollisionSound@@0@Z // FUNCTION: SHH360 0x82767ea8
// FUNCTION: SHH 0x1083fd20 ?Expand@?$TArray@PAUTActiveCollisionSound@@@@AAEXH@Z // FUNCTION: SHH360 0x82768918
// FUNCTION: SHH 0x1083fdc0 ?MoveToNewBuffer@?$TArray@PAUTActiveCollisionSound@@@@AAEXXZ // FUNCTION: SHH360 0x82767f50
// FUNCTION: SHH 0x10841e30 ?SetAllocLength@?$TArray@PAUTCollisionSoundEntry@@@@QAEXH@Z // FUNCTION: SHH360 0x82767fe0
// FUNCTION: SHH 0x10841fe0 ?Allocate@?$TArray@PAUTCollisionSoundEntry@@@@CAPAPAUTCollisionSoundEntry@@H@Z // FUNCTION: SHH360 0x82766c60
// FUNCTION: SHH 0x10842030 ?SetAllocLength@?$TArray@PAUTActiveCollisionSound@@@@QAEXH@Z // FUNCTION: SHH360 0x827680f8
// FUNCTION: SHH 0x108421e0 ?Allocate@?$TArray@PAUTActiveCollisionSound@@@@CAPAPAUTActiveCollisionSound@@H@Z // FUNCTION: SHH360 0x82766c90
// FUNCTION: SHH 0x10843950 ?Erase@?$TArray@PAUTCollisionSoundEntry@@@@QAEXPAPAUTCollisionSoundEntry@@0@Z // FUNCTION: SHH360 0x82767378

template TArray<TCollisionSoundEntry*>::TArray();
template TArray<TCollisionSoundEntry*>::~TArray();
template void TArray<TCollisionSoundEntry*>::OnHeapSwitch();
template void TArray<TCollisionSoundEntry*>::OnHeapReset();
template int TArray<TCollisionSoundEntry*>::Add(TCollisionSoundEntry* const&);
template TArray<TActiveCollisionSound*>::TArray();
template TArray<TActiveCollisionSound*>::~TArray();
template void TArray<TActiveCollisionSound*>::OnHeapSwitch();
template void TArray<TActiveCollisionSound*>::OnHeapReset();
template int TArray<TActiveCollisionSound*>::Add(TActiveCollisionSound* const&);
template bool TArray<TActiveCollisionSound*>::Remove(int);
template void TArray<TCollisionSoundEntry*>::Clear();
template TCollisionSoundEntry*& TArray<TCollisionSoundEntry*>::At(int);
template TCollisionSoundEntry* const& TArray<TCollisionSoundEntry*>::At(int)const ;
template void TArray<TCollisionSoundEntry*>::Expand(int);
template void TArray<TCollisionSoundEntry*>::MoveToNewBuffer();
template TActiveCollisionSound*& TArray<TActiveCollisionSound*>::At(int);
template TActiveCollisionSound* const& TArray<TActiveCollisionSound*>::At(int)const ;
template void TArray<TActiveCollisionSound*>::Erase(TActiveCollisionSound**, TActiveCollisionSound**);
template void TArray<TActiveCollisionSound*>::Expand(int);
template void TArray<TActiveCollisionSound*>::MoveToNewBuffer();
template void TArray<TCollisionSoundEntry*>::SetAllocLength(int);
template TCollisionSoundEntry** TArray<TCollisionSoundEntry*>::Allocate(int);
template void TArray<TActiveCollisionSound*>::SetAllocLength(int);
template TActiveCollisionSound** TArray<TActiveCollisionSound*>::Allocate(int);
template void TArray<TCollisionSoundEntry*>::Erase(TCollisionSoundEntry**, TCollisionSoundEntry**);
// FUNCTION: SHH 0x1083ed80 ?At@?$TArray@UTCollisionSound@@@@QAEAAUTCollisionSound@@H@Z // FUNCTION: SHH360 0x82766558
template TCollisionSound& TArray<TCollisionSound>::At(int);
// FUNCTION: SHH 0x1083f3b0 ??1?$TArray@UTCollisionSound@@@@UAE@XZ // FUNCTION: SHH360 0x82768690
template TArray<TCollisionSound>::~TArray();
// FUNCTION: SHH 0x1083f4b0 ?OnHeapSwitch@?$TArray@UTCollisionSound@@@@UAEXXZ // FUNCTION: SHH360 0x82766bc8
template void TArray<TCollisionSound>::OnHeapSwitch();
// FUNCTION: SHH 0x1083f4f0 ?OnHeapReset@?$TArray@UTCollisionSound@@@@UAEXXZ // FUNCTION: SHH360 0x82768730
template void TArray<TCollisionSound>::OnHeapReset();
// FUNCTION: SHH 0x1083f600 ??$Destroy@PAUTCollisionSound@@@opt@@YAXPAUTCollisionSound@@0@Z // FUNCTION: SHH360 0x82767da0
template void opt::Destroy<TCollisionSound*>(TCollisionSound*, TCollisionSound*);
// FUNCTION: SHH 0x10841810 ??0?$TArray@UTCollisionSound@@@@QAE@XZ // FUNCTION: SHH360 0x82766b70
template TArray<TCollisionSound>::TArray();
// FUNCTION: SHH 0x10841890 ?SetLength@?$TArray@UTCollisionSound@@@@QAEXHABUTCollisionSound@@@Z // FUNCTION: SHH360 0x82768fa8
template void TArray<TCollisionSound>::SetLength(int, TCollisionSound const&);
// FUNCTION: SHH 0x108426b0 ??0?$TArray@UTCollisionSound@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82769878
template TArray<TCollisionSound>::TArray(TArray<TCollisionSound> const&);
// FUNCTION: SHH 0x10842780 ?Add@?$TArray@UTCollisionSound@@@@QAEHABUTCollisionSound@@@Z // FUNCTION: SHH360 0x827690c8
template int TArray<TCollisionSound>::Add(TCollisionSound const&);
// FUNCTION: SHH 0x108429c0 ?Erase@?$TArray@UTCollisionSound@@@@QAEXPAUTCollisionSound@@0@Z // FUNCTION: SHH360 0x82768210
template void TArray<TCollisionSound>::Erase(TCollisionSound*, TCollisionSound*);
// FUNCTION: SHH 0x10842ac0 ?SetAllocLength@?$TArray@UTCollisionSound@@@@QAEXH@Z // FUNCTION: SHH360 0x82768a70
template void TArray<TCollisionSound>::SetAllocLength(int);
// FUNCTION: SHH 0x10842c30 ?Expand@?$TArray@UTCollisionSound@@@@AAEXH@Z // FUNCTION: SHH360 0x82768b68
template void TArray<TCollisionSound>::Expand(int);
// FUNCTION: SHH 0x10843da0 ?Allocate@?$TArray@UTCollisionSound@@@@CAPAUTCollisionSound@@H@Z // FUNCTION: SHH360 0x82766e60
template TCollisionSound* TArray<TCollisionSound>::Allocate(int);
// FUNCTION: SHH 0x10843df0 ?MoveToNewBuffer@?$TArray@UTCollisionSound@@@@AAEXXZ // FUNCTION: SHH360 0x82768c10
template void TArray<TCollisionSound>::MoveToNewBuffer();
// FUNCTION: SHH 0x108447a0 ?Reset@?$TArray@UTCollisionSound@@@@QAEXXZ // FUNCTION: SHH360 0x82768348
template void TArray<TCollisionSound>::Reset();
// FUNCTION: SHH 0x10844860 ??$Add@PBUTCollisionSound@@@?$TArray@UTCollisionSound@@@@QAEXPBUTCollisionSound@@0@Z // FUNCTION: SHH360 0x827691c0
template void TArray<TCollisionSound>::Add<TCollisionSound const*>(TCollisionSound const*, TCollisionSound const*);
// FUNCTION: SHH 0x1083f5c0 ??_E?$TArray@UTCollisionSound@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82768820
// FUNCTION: SHH 0x10843d10 ?Add@?$TArray@UTCollisionSound@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x827694f0
template void TArray<TCollisionSound>::Add(TArray<TCollisionSound> const&);
// FUNCTION: SHH 0x10843c30 ??4?$TArray@UTCollisionSound@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x827698e8
template TArray<TCollisionSound>& TArray<TCollisionSound>::operator=(TArray<TCollisionSound> const&);
// FUNCTION: SHH 0x1083fe70 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z // FUNCTION: SHH360 0x82769b98
template void TXMLPropertyTextStreamReader::XML_ElementList<TCollisionSound>(TXMLPropertyFormatter&, char const*, TArray<TCollisionSound>&, int);
// FUNCTION: SHH 0x10840030 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z // FUNCTION: SHH360 0x82769d18
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCollisionSound>(TXMLPropertyFormatter&, char const*, TArray<TCollisionSound>&, int);
// FUNCTION: SHH 0x10840180 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z // FUNCTION: SHH360 0x82769e68
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCollisionSound>(TXMLPropertyFormatter&, char const*, TArray<TCollisionSound>&, int);

// FUNCTION: SHH 0x1083cd60 ??0?$TArray@UTCollisionMaterial@@@@QAE@XZ // FUNCTION: SHH360 0x82766398
template TArray<TCollisionMaterial>::TArray();
// FUNCTION: SHH 0x1083cde0 ??1?$TArray@UTCollisionMaterial@@@@UAE@XZ // FUNCTION: SHH360 0x8276a3f0
template TArray<TCollisionMaterial>::~TArray();
// FUNCTION: SHH 0x1083cee0 ?OnHeapSwitch@?$TArray@UTCollisionMaterial@@@@UAEXXZ // FUNCTION: SHH360 0x827663f0
template void TArray<TCollisionMaterial>::OnHeapSwitch();
// FUNCTION: SHH 0x1083cf20 ?OnHeapReset@?$TArray@UTCollisionMaterial@@@@UAEXXZ // FUNCTION: SHH360 0x8276a490
template void TArray<TCollisionMaterial>::OnHeapReset();
// FUNCTION: SHH 0x1083dde0 ??$ClearAndDelete@U?$TArray@PAUTCollisionSoundEntry@@@@@@YAXAAU?$TArray@PAUTCollisionSoundEntry@@@@@Z // FUNCTION: SHH360 0x8276abe0
template void ClearAndDelete<TArray<TCollisionSoundEntry*> >(TArray<TCollisionSoundEntry*>&);
// FUNCTION: SHH 0x1083ee70 ?At@?$TArray@UTCollisionEvent@@@@QAEAAUTCollisionEvent@@H@Z // FUNCTION: SHH360 0x82766608
template TCollisionEvent& TArray<TCollisionEvent>::At(int);
// FUNCTION: SHH 0x1083ef60 ?At@?$TArray@UTCollisionMaterial@@@@QAEAAUTCollisionMaterial@@H@Z // FUNCTION: SHH360 0x827666b8
template TCollisionMaterial& TArray<TCollisionMaterial>::At(int);
// FUNCTION: SHH 0x1083f050 ??$Destroy@PAUTCollisionMaterial@@@opt@@YAXPAUTCollisionMaterial@@0@Z // FUNCTION: SHH360 0x82769b68
template void opt::Destroy<TCollisionMaterial*>(TCollisionMaterial*, TCollisionMaterial*);
// FUNCTION: SHH 0x1083f100 ??1?$TArray@UTCollisionEvent@@@@UAE@XZ // FUNCTION: SHH360 0x827695f0
template TArray<TCollisionEvent>::~TArray();
// FUNCTION: SHH 0x1083f200 ?OnHeapSwitch@?$TArray@UTCollisionEvent@@@@UAEXXZ // FUNCTION: SHH360 0x82766c40
template void TArray<TCollisionEvent>::OnHeapSwitch();
// FUNCTION: SHH 0x1083f240 ?OnHeapReset@?$TArray@UTCollisionEvent@@@@UAEXXZ // FUNCTION: SHH360 0x82769698
template void TArray<TCollisionEvent>::OnHeapReset();
// FUNCTION: SHH 0x1083f350 ??$Destroy@PAUTCollisionEvent@@@opt@@YAXPAUTCollisionEvent@@0@Z // FUNCTION: SHH360 0x82769480
template void opt::Destroy<TCollisionEvent*>(TCollisionEvent*, TCollisionEvent*);
// FUNCTION: SHH 0x10840350 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionEvent@@@@H@Z // FUNCTION: SHH360 0x8276b4d0
template void TXMLPropertyTextStreamReader::XML_ElementList<TCollisionEvent>(TXMLPropertyFormatter&, char const*, TArray<TCollisionEvent>&, int);
// FUNCTION: SHH 0x108404e0 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionEvent@@@@H@Z // FUNCTION: SHH360 0x8276b238
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCollisionEvent>(TXMLPropertyFormatter&, char const*, TArray<TCollisionEvent>&, int);
// FUNCTION: SHH 0x10840600 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionEvent@@@@H@Z // FUNCTION: SHH360 0x8276ad30
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCollisionEvent>(TXMLPropertyFormatter&, char const*, TArray<TCollisionEvent>&, int);
// FUNCTION: SHH 0x108407d0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionMaterial@@@@H@Z // FUNCTION: SHH360 0x8276c520
template void TXMLPropertyTextStreamReader::XML_ElementList<TCollisionMaterial>(TXMLPropertyFormatter&, char const*, TArray<TCollisionMaterial>&, int);
// FUNCTION: SHH 0x108409a0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionMaterial@@@@H@Z // FUNCTION: SHH360 0x8276c368
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCollisionMaterial>(TXMLPropertyFormatter&, char const*, TArray<TCollisionMaterial>&, int);
// FUNCTION: SHH 0x10840af0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionMaterial@@@@H@Z // FUNCTION: SHH360 0x8276bbe0
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCollisionMaterial>(TXMLPropertyFormatter&, char const*, TArray<TCollisionMaterial>&, int);
// FUNCTION: SHH 0x10841a00 ??0?$TArray@UTCollisionEvent@@@@QAE@XZ // FUNCTION: SHH360 0x82766be8
template TArray<TCollisionEvent>::TArray();
// FUNCTION: SHH 0x10841a80 ?SetLength@?$TArray@UTCollisionEvent@@@@QAEXHABUTCollisionEvent@@@Z // FUNCTION: SHH360 0x8276b008
template void TArray<TCollisionEvent>::SetLength(int, TCollisionEvent const&);
// FUNCTION: SHH 0x10841be0 ??4?$TArray@UTCollisionMaterial@@@@QAEAAU0@ABU0@@Z
template TArray<TCollisionMaterial>& TArray<TCollisionMaterial>::operator=(TArray<TCollisionMaterial> const&);
// FUNCTION: SHH 0x10841cc0 ?SetLength@?$TArray@UTCollisionMaterial@@@@QAEXHABUTCollisionMaterial@@@Z // FUNCTION: SHH360 0x8276c1d0
template void TArray<TCollisionMaterial>::SetLength(int, TCollisionMaterial const&);
// FUNCTION: SHH 0x10842cd0 ??0?$TArray@UTCollisionEvent@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x8276b680
template TArray<TCollisionEvent>::TArray(TArray<TCollisionEvent> const&);
// FUNCTION: SHH 0x10842da0 ?Add@?$TArray@UTCollisionEvent@@@@QAEHABUTCollisionEvent@@@Z // FUNCTION: SHH360 0x8276b0e0
template int TArray<TCollisionEvent>::Add(TCollisionEvent const&);
// FUNCTION: SHH 0x10842f90 ?Erase@?$TArray@UTCollisionEvent@@@@QAEXPAUTCollisionEvent@@0@Z // FUNCTION: SHH360 0x8276a178
template void TArray<TCollisionEvent>::Erase(TCollisionEvent*, TCollisionEvent*);
// FUNCTION: SHH 0x10843090 ?SetAllocLength@?$TArray@UTCollisionEvent@@@@QAEXH@Z // FUNCTION: SHH360 0x8276a978
template void TArray<TCollisionEvent>::SetAllocLength(int);
// FUNCTION: SHH 0x10843200 ?Expand@?$TArray@UTCollisionEvent@@@@AAEXH@Z // FUNCTION: SHH360 0x8276aa98
template void TArray<TCollisionEvent>::Expand(int);
// FUNCTION: SHH 0x108432a0 ?Reset@?$TArray@UTCollisionMaterial@@@@QAEXXZ
template void TArray<TCollisionMaterial>::Reset();
// FUNCTION: SHH 0x10843360 ?Add@?$TArray@UTCollisionMaterial@@@@QAEXABU1@@Z
template void TArray<TCollisionMaterial>::Add(TArray<TCollisionMaterial> const&);
// FUNCTION: SHH 0x108433f0 ?Add@?$TArray@UTCollisionMaterial@@@@QAEHABUTCollisionMaterial@@@Z // FUNCTION: SHH360 0x8276c290
template int TArray<TCollisionMaterial>::Add(TCollisionMaterial const&);
// FUNCTION: SHH 0x10843640 ?Erase@?$TArray@UTCollisionMaterial@@@@QAEXPAUTCollisionMaterial@@0@Z // FUNCTION: SHH360 0x8276ba58
template void TArray<TCollisionMaterial>::Erase(TCollisionMaterial*, TCollisionMaterial*);
// FUNCTION: SHH 0x10843740 ?SetAllocLength@?$TArray@UTCollisionMaterial@@@@QAEXH@Z // FUNCTION: SHH360 0x8276bf80
template void TArray<TCollisionMaterial>::SetAllocLength(int);
// FUNCTION: SHH 0x108438b0 ?Expand@?$TArray@UTCollisionMaterial@@@@AAEXH@Z // FUNCTION: SHH360 0x8276c098
template void TArray<TCollisionMaterial>::Expand(int);
// FUNCTION: SHH 0x10843f50 ??4?$TArray@UTCollisionEvent@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x8276b6f0
template TArray<TCollisionEvent>& TArray<TCollisionEvent>::operator=(TArray<TCollisionEvent> const&);
// FUNCTION: SHH 0x10844030 ?Add@?$TArray@UTCollisionEvent@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x8276b3f8
template void TArray<TCollisionEvent>::Add(TArray<TCollisionEvent> const&);
// FUNCTION: SHH 0x108440c0 ?Allocate@?$TArray@UTCollisionEvent@@@@CAPAUTCollisionEvent@@H@Z // FUNCTION: SHH360 0x82766e88
template TCollisionEvent* TArray<TCollisionEvent>::Allocate(int);
// FUNCTION: SHH 0x10844110 ?MoveToNewBuffer@?$TArray@UTCollisionEvent@@@@AAEXXZ // FUNCTION: SHH360 0x8276ab40
template void TArray<TCollisionEvent>::MoveToNewBuffer();
// FUNCTION: SHH 0x10844260 ?Allocate@?$TArray@UTCollisionMaterial@@@@CAPAUTCollisionMaterial@@H@Z // FUNCTION: SHH360 0x82766eb8
template TCollisionMaterial* TArray<TCollisionMaterial>::Allocate(int);
// FUNCTION: SHH 0x108442b0 ?MoveToNewBuffer@?$TArray@UTCollisionMaterial@@@@AAEXXZ // FUNCTION: SHH360 0x8276c140
template void TArray<TCollisionMaterial>::MoveToNewBuffer();
// FUNCTION: SHH 0x10844330 ??$Add@PBUTCollisionMaterial@@@?$TArray@UTCollisionMaterial@@@@QAEXPBUTCollisionMaterial@@0@Z
template void TArray<TCollisionMaterial>::Add<TCollisionMaterial const*>(TCollisionMaterial const*, TCollisionMaterial const*);
// FUNCTION: SHH 0x108449b0 ?Reset@?$TArray@UTCollisionEvent@@@@QAEXXZ // FUNCTION: SHH360 0x82769558
template void TArray<TCollisionEvent>::Reset();
// FUNCTION: SHH 0x10844a70 ??$Add@PBUTCollisionEvent@@@?$TArray@UTCollisionEvent@@@@QAEXPBUTCollisionEvent@@0@Z // FUNCTION: SHH360 0x8276b1c0
template void TArray<TCollisionEvent>::Add<TCollisionEvent const*>(TCollisionEvent const*, TCollisionEvent const*);
// FUNCTION: SHH 0x10844ca0 ?CreateInstance@?$TScriptDefTemplate@UICollisionSoundManager@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82766260
template IInstance* TScriptDefTemplate<ICollisionSoundManager>::CreateInstance();
// FUNCTION: SHH 0x10844e20 ?GetTypeInfo@?$TScriptDefTemplate@UICollisionSoundManager@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82767230
template TTypeInfoPrim TScriptDefTemplate<ICollisionSoundManager>::GetTypeInfo();
// FUNCTION: SHH 0x10844e50 ?CreateDefaultInstance@?$TScriptDefTemplate@UICollisionSoundManager@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82768598
template IInstance* TScriptDefTemplate<ICollisionSoundManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x1083ecc0 ??_E?$TArray@UTCollisionMaterial@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8276a5c0
// FUNCTION: SHH 0x1083f310 ??_G?$TArray@UTCollisionEvent@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82769730

// Template instances and helpers this unit emits (claimed by their names; they match only with their owners' headers).
// FUNCTION: SHH 0x10843e70 ??$UninitializedCopy@PAUTCollisionSound@@PAU1@@opt@@YAXPAUTCollisionSound@@00@Z // FUNCTION: SHH360 0x827682e8
// FUNCTION: SHH 0x10844190 ??$UninitializedCopy@PAUTCollisionEvent@@PAU1@@opt@@YAXPAUTCollisionEvent@@00@Z // FUNCTION: SHH360 0x8276a648
// FUNCTION: SHH 0x10844370 ??$UninitializedCopy@PAUTCollisionMaterial@@PAU1@@opt@@YAXPAUTCollisionMaterial@@00@Z // FUNCTION: SHH360 0x8276bf00
// FUNCTION: SHH 0x108448a0 ??$MoveOpt@PAUTCollisionSound@@PAU1@@detail@opt@@YAXPAUTCollisionSound@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x827674b8
// FUNCTION: SHH 0x10844ab0 ??$MoveOpt@PAUTCollisionEvent@@PAU1@@detail@opt@@YAXPAUTCollisionEvent@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8276a328
// FUNCTION: SHH 0x10844b90 ??$MoveOpt@PAUTCollisionMaterial@@PAU1@@detail@opt@@YAXPAUTCollisionMaterial@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8276bb80

// FUNCTION: SHH 0x10844460 ??$Serialize@UTCollisionSoundEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8276c7b0
template void TXMLPropertyTextStreamWriter::Serialize<TCollisionSoundEntry>(TXMLPropertyFormatter&, const char*, TCollisionSoundEntry&, TArchive&);
// FUNCTION: SHH 0x1083d800 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCollisionSound@@@@H@Z // FUNCTION: SHH360 0x8276a520
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCollisionSound>(char const*, TArray<TCollisionSound>&, int);
// FUNCTION: SHH 0x1083d9e0 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCollisionEvent@@@@H@Z // FUNCTION: SHH360 0x8276b7f8
template void TXMLPropertyFormatter::XML_ElementList<TCollisionEvent>(char const*, TArray<TCollisionEvent>&, int);
// FUNCTION: SHH 0x1083dbe0 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCollisionMaterial@@@@H@Z // FUNCTION: SHH360 0x8276c6d0
template void TXMLPropertyFormatter::XML_ElementList<TCollisionMaterial>(char const*, TArray<TCollisionMaterial>&, int);
// FUNCTION: SHH 0x10840cc0 ??$Res_DeserializeBinary@UTCollisionSoundEntry@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8276ce30
template void* TXMLDataLoader::Res_DeserializeBinary<TCollisionSoundEntry>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10841200 ??$Res_DeserializeText@UTCollisionSoundEntry@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // FUNCTION: SHH360 0x8276d208
template void* TXMLDataLoader::Res_DeserializeText<TCollisionSoundEntry>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10842230 ??$XML_DeserializeBinary@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCollisionSoundEntry@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8276cb08
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TCollisionSoundEntry>(TCollisionSoundEntry&, TArchive&);
// FUNCTION: SHH 0x10842480 ??$XML_DeserializeText@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCollisionSoundEntry@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8276d140
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCollisionSoundEntry>(char const*, TCollisionSoundEntry&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x108425b0 ??$XML_SerializeBinary@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCollisionSoundEntry@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8276cc90
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TCollisionSoundEntry>(TCollisionSoundEntry&, TArchive&);
// FUNCTION: SHH 0x10843a30 ??$Serialize@UTCollisionSoundEntry@@@TXMLPropertyFormatter@@AAEXPBDAAUTCollisionSoundEntry@@AAUTArchive@@@Z // FUNCTION: SHH360 0x8276c930
template void TXMLPropertyFormatter::Serialize<TCollisionSoundEntry>(char const*, TCollisionSoundEntry&, TArchive&);
// FUNCTION: SHH 0x10843b40 ??$XML_DeserializeText@UTCollisionSoundEntry@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCollisionSoundEntry@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // FUNCTION: SHH360 0x8276cd70
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCollisionSoundEntry>(char const*, TCollisionSoundEntry&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x108445c0 ??$Deserialize@UTCollisionSoundEntry@@@TXMLPropertyFormatter@@AAEXPBDAAUTCollisionSoundEntry@@PBUTXMLPropNodeLink@@@Z // FUNCTION: SHH360 0x8276c9d8
template void TXMLPropertyFormatter::Deserialize<TCollisionSoundEntry>(char const*, TCollisionSoundEntry&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1083df00 ??$XML_Deserialize@UTCollisionSoundEntry@@@TXMLDataLoader@@SA_NPBDAAUTCollisionSoundEntry@@ABUTFileName@@_N@Z // FUNCTION: SHH360 0x8276d328
template bool TXMLDataLoader::XML_Deserialize<TCollisionSoundEntry>(const char*, TCollisionSoundEntry&, const TFileName&, bool);
// FUNCTION: SHH 0x10840e60 ??$XML_DeserializeDelegate@UTCollisionSoundEntry@@@TXMLDataLoader@@SA_NPBDAAUTCollisionSoundEntry@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // FUNCTION: SHH360 0x827669a0
template bool TXMLDataLoader::XML_DeserializeDelegate<TCollisionSoundEntry>(const char*, TCollisionSoundEntry&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x108413c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTCollisionSoundEntry@@@TXMLDataLoader@@SAXAAUTCollisionSoundEntry@@ABUTFileName@@I@Z // FUNCTION: SHH360 0x8276cf30
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TCollisionSoundEntry>(TCollisionSoundEntry&, const TFileName&, unsigned int);

// FUNCTION: SHH360 0x82765fe0 ?GetObjectID@TActiveCollisionSound@@QBAHXZ
// FUNCTION: SHH360 0x82765fe8 ?GetCollisionEventType@TActiveCollisionSound@@QBA?AW4TCollisionEventType@@XZ
// FUNCTION: SHH360 0x82765ff0 ?GetEventType@TCollisionEvent@@QBA?AW4TCollisionEventType@@XZ
// FUNCTION: SHH360 0x82765ff8 ?GetMaterialName@TCollisionMaterial@@QBAABUTIDString@@XZ
// FUNCTION: SHH360 0x82766000 ?GetCollisionSoundEntry@IDynamicMesh@@QBAABUTString@@XZ
// FUNCTION: SHH360 0x82766008 ??1?$TScriptDefTemplate@UICollisionSoundManager@@@@UAA@XZ
// FUNCTION: SHH360 0x82766178 ??1TActiveCollisionSound@@QAA@XZ
// FUNCTION: SHH360 0x82766208 ??0?$TScriptDefTemplate@UICollisionSoundManager@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82766250 ?GetRTTIName@ICollisionSoundManager@@SAPBDXZ
// FUNCTION: SHH360 0x82766388 ?Length@?$TArray@UTCollisionSound@@@@QBAHXZ
// FUNCTION: SHH360 0x82766390 ?Length@?$TArray@UTCollisionEvent@@@@QBAHXZ
// FUNCTION: SHH360 0x82766410 ?Length@?$TArray@UTCollisionMaterial@@@@QBAHXZ
// FUNCTION: SHH360 0x82766490 ?Length@?$TArray@PAUTCollisionSoundEntry@@@@QBAHXZ
// FUNCTION: SHH360 0x82766510 ?Length@?$TArray@PAUTActiveCollisionSound@@@@QBAHXZ
// FUNCTION: SHH360 0x82766518 ?IsPtrType@?$type_utils@PAUTCollisionSoundEntry@@@@SA_NXZ
// FUNCTION: SHH360 0x82766520 ?IsInGlobalHeap@?$type_utils@PAUTCollisionSoundEntry@@@@SA_NPBUTCollisionSoundEntry@@@Z
// FUNCTION: SHH360 0x82766528 ?IsPtrType@?$type_utils@PAUTActiveCollisionSound@@@@SA_NXZ
// FUNCTION: SHH360 0x82766530 ?IsInGlobalHeap@?$type_utils@PAUTActiveCollisionSound@@@@SA_NPBUTActiveCollisionSound@@@Z
// FUNCTION: SHH360 0x82766538 ?Begin@?$TArray@UTCollisionSound@@@@QAAPAUTCollisionSound@@XZ
// FUNCTION: SHH360 0x82766540 ?End@?$TArray@UTCollisionSound@@@@QAAPAUTCollisionSound@@XZ
// FUNCTION: SHH360 0x827665e0 ?Begin@?$TArray@UTCollisionEvent@@@@QAAPAUTCollisionEvent@@XZ
// FUNCTION: SHH360 0x827665e8 ?End@?$TArray@UTCollisionEvent@@@@QAAPAUTCollisionEvent@@XZ
// FUNCTION: SHH360 0x82766698 ?Begin@?$TArray@UTCollisionMaterial@@@@QAAPAUTCollisionMaterial@@XZ
// FUNCTION: SHH360 0x827666a0 ?End@?$TArray@UTCollisionMaterial@@@@QAAPAUTCollisionMaterial@@XZ
// FUNCTION: SHH360 0x82766740 ?Begin@?$TArray@PAUTCollisionSoundEntry@@@@QAAPAPAUTCollisionSoundEntry@@XZ
// FUNCTION: SHH360 0x82766748 ?End@?$TArray@PAUTCollisionSoundEntry@@@@QAAPAPAUTCollisionSoundEntry@@XZ
// FUNCTION: SHH360 0x82766870 ?Begin@?$TArray@PAUTActiveCollisionSound@@@@QAAPAPAUTActiveCollisionSound@@XZ
// FUNCTION: SHH360 0x82766878 ?End@?$TArray@PAUTActiveCollisionSound@@@@QAAPAPAUTActiveCollisionSound@@XZ
// FUNCTION: SHH360 0x82766b00 ??0TCollisionSound@@QAA@XZ
// FUNCTION: SHH360 0x82766c88 ??$DestroyOpt@PAPAUTCollisionSoundEntry@@@detail@opt@@YAXPAPAUTCollisionSoundEntry@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82766cb8 ??$DestroyOpt@PAPAUTActiveCollisionSound@@@detail@opt@@YAXPAPAUTActiveCollisionSound@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82766cc0 ??0TCollisionSound@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82766d08 ??_GTCollisionSound@@QAAPAXI@Z
// FUNCTION: SHH360 0x82766d68 ?Back@?$TArray@UTCollisionSound@@@@QAAAAUTCollisionSound@@XZ
// FUNCTION: SHH360 0x82766d78 ?Back@?$TArray@UTCollisionEvent@@@@QAAAAUTCollisionEvent@@XZ
// FUNCTION: SHH360 0x82766d88 ?Back@?$TArray@UTCollisionMaterial@@@@QAAAAUTCollisionMaterial@@XZ
// FUNCTION: SHH360 0x82766d98 ??$UninitializedCopyOpt@PAPAUTCollisionSoundEntry@@PAPAU1@@detail@opt@@YAXPAPAUTCollisionSoundEntry@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82766dc0 ??$UninitializedCopyOpt@PAPAUTActiveCollisionSound@@PAPAU1@@detail@opt@@YAXPAPAUTActiveCollisionSound@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82766de8 ??4TCollisionSound@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82766e30 ?IsPtrType@?$type_utils@UTCollisionSound@@@@SA_NXZ
// FUNCTION: SHH360 0x82766e38 ?IsInGlobalHeap@?$type_utils@UTCollisionSound@@@@SA_NABUTCollisionSound@@@Z
// FUNCTION: SHH360 0x82766e40 ?IsPtrType@?$type_utils@UTCollisionEvent@@@@SA_NXZ
// FUNCTION: SHH360 0x82766e48 ?IsInGlobalHeap@?$type_utils@UTCollisionEvent@@@@SA_NABUTCollisionEvent@@@Z
// FUNCTION: SHH360 0x82766e50 ?IsPtrType@?$type_utils@UTCollisionMaterial@@@@SA_NXZ
// FUNCTION: SHH360 0x82766e58 ?IsInGlobalHeap@?$type_utils@UTCollisionMaterial@@@@SA_NABUTCollisionMaterial@@@Z
// FUNCTION: SHH360 0x82766ee0 ??$MoveOpt@PAUTCollisionSoundEntry@@@detail@opt@@YAXPAPAUTCollisionSoundEntry@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82766f00 ??$MoveOpt@PAUTActiveCollisionSound@@@detail@opt@@YAXPAPAUTActiveCollisionSound@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82766f20 ??$Serialize@UTCollisionSoundEntry@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x82766f38 ?Begin@?$TArray@UTCollisionSound@@@@QBAPBUTCollisionSound@@XZ
// FUNCTION: SHH360 0x82766f40 ?End@?$TArray@UTCollisionSound@@@@QBAPBUTCollisionSound@@XZ
// FUNCTION: SHH360 0x82766f58 ?Begin@?$TArray@UTCollisionEvent@@@@QBAPBUTCollisionEvent@@XZ
// FUNCTION: SHH360 0x82766f60 ?End@?$TArray@UTCollisionEvent@@@@QBAPBUTCollisionEvent@@XZ
// FUNCTION: SHH360 0x82766f80 ??$Deserialize@UTCollisionSoundEntry@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82766f98 ??$Deserialize@UTCollisionSoundEntry@@@TXMLPropertyTextStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82766fb0 ??$Deserialize@UTCollisionSoundEntry@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82766fc8 ??$placement_new@UTCollisionSound@@U1@@@YAPAUTCollisionSound@@PAXABU0@@Z
// FUNCTION: SHH360 0x82767020 ?GetName@TCollisionSoundEntry@@QBAPBDXZ
// FUNCTION: SHH360 0x82767028 ?GetRTTI@ICollisionSoundManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x827670b0 ??_GTActiveCollisionSound@@QAAPAXI@Z
// FUNCTION: SHH360 0x82767268 ??A?$TArray@UTCollisionSound@@@@QAAAAUTCollisionSound@@H@Z
// FUNCTION: SHH360 0x82767270 ??A?$TArray@UTCollisionEvent@@@@QAAAAUTCollisionEvent@@H@Z
// FUNCTION: SHH360 0x82767278 ??A?$TArray@UTCollisionMaterial@@@@QAAAAUTCollisionMaterial@@H@Z
// FUNCTION: SHH360 0x82767280 ??A?$TArray@PAUTCollisionSoundEntry@@@@QAAAAPAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH360 0x82767288 ??A?$TArray@PAUTCollisionSoundEntry@@@@QBAABQAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH360 0x82767290 ?IsEmpty@?$TArray@PAUTActiveCollisionSound@@@@QBA_NXZ
// FUNCTION: SHH360 0x827672b0 ??A?$TArray@PAUTActiveCollisionSound@@@@QAAAAPAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH360 0x827672b8 ??A?$TArray@PAUTActiveCollisionSound@@@@QBAABQAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH360 0x827672c0 ??$Destroy@PAPAUTCollisionSoundEntry@@@opt@@YAXPAPAUTCollisionSoundEntry@@0@Z
// FUNCTION: SHH360 0x827672c8 ??$Destroy@PAPAUTActiveCollisionSound@@@opt@@YAXPAPAUTActiveCollisionSound@@0@Z
// FUNCTION: SHH360 0x827672d0 ??$DestroyOpt@PAUTCollisionSound@@@detail@opt@@YAXPAUTCollisionSound@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82767328 ??$UninitializedCopy@PAPAUTCollisionSoundEntry@@PAPAU1@@opt@@YAXPAPAUTCollisionSoundEntry@@00@Z
// FUNCTION: SHH360 0x82767350 ??$UninitializedCopy@PAPAUTActiveCollisionSound@@PAPAU1@@opt@@YAXPAPAUTActiveCollisionSound@@00@Z
// FUNCTION: SHH360 0x82767420 ??$Move@PAPAUTCollisionSoundEntry@@PAPAU1@@opt@@YAXPAPAUTCollisionSoundEntry@@00@Z
// FUNCTION: SHH360 0x82767440 ??$Move@PAPAUTActiveCollisionSound@@PAPAU1@@opt@@YAXPAPAUTActiveCollisionSound@@00@Z
// FUNCTION: SHH360 0x82767460 ??$UninitializedCopyOpt@PAUTCollisionSound@@PAU1@@detail@opt@@YAXPAUTCollisionSound@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82768318 ??$Move@PAUTCollisionSound@@PAU1@@opt@@YAXPAUTCollisionSound@@00@Z
// FUNCTION: SHH360 0x827689c0 ??0TCollisionEvent@@QAA@XZ
// FUNCTION: SHH360 0x82768a20 ??_GTCollisionEvent@@QAAPAXI@Z
// FUNCTION: SHH360 0x82769060 ?Reserve@?$TArray@UTCollisionSound@@@@QAAXH@Z
// FUNCTION: SHH360 0x82769078 ??$DestroyOpt@PAUTCollisionEvent@@@detail@opt@@YAXPAUTCollisionEvent@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x827694b0 ?AddAndGet@?$TArray@UTCollisionSound@@@@QAAAAUTCollisionSound@@ABU2@@Z
// FUNCTION: SHH360 0x82769780 ??0TCollisionMaterial@@QAA@XZ
// FUNCTION: SHH360 0x82769818 ??_GTCollisionMaterial@@QAAPAXI@Z
// FUNCTION: SHH360 0x827699d8 ??$DestroyOpt@PAUTCollisionMaterial@@@detail@opt@@YAXPAUTCollisionMaterial@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82769a30 ??$XML_SerializationDelegate@UTCollisionSound@@@@YAXAAUTCollisionSound@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82769a90 ??0TCollisionEvent@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82769b08 ??4TCollisionEvent@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82769b50 ??$placement_new@UTCollisionEvent@@U1@@@YAPAUTCollisionEvent@@PAXABU0@@Z
// FUNCTION: SHH360 0x8276a078 ??$XML_ElementList@UTCollisionSound@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionSound@@@@H@Z
// FUNCTION: SHH360 0x8276a268 ??$UninitializedCopyOpt@PAUTCollisionEvent@@PAU1@@detail@opt@@YAXPAUTCollisionEvent@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8276a610 ??1TCollisionSoundEntry@@QAA@XZ
// FUNCTION: SHH360 0x8276a678 ??$Move@PAUTCollisionEvent@@PAU1@@opt@@YAXPAUTCollisionEvent@@00@Z
// FUNCTION: SHH360 0x8276a6a8 ??0TCollisionSoundEntry@@QAA@ABUTString@@@Z
// FUNCTION: SHH360 0x8276a8a8 ??_GTCollisionSoundEntry@@QAAPAXI@Z
// FUNCTION: SHH360 0x8276a908 ??$XML_SerializationDelegate@UTCollisionEvent@@@@YAXAAUTCollisionEvent@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8276aef0 ??$XML_ElementList@UTCollisionEvent@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionEvent@@@@H@Z
// FUNCTION: SHH360 0x8276b0c8 ?Reserve@?$TArray@UTCollisionEvent@@@@QAAXH@Z
// FUNCTION: SHH360 0x8276b3b8 ?AddAndGet@?$TArray@UTCollisionEvent@@@@QAAAAUTCollisionEvent@@ABU2@@Z
// FUNCTION: SHH360 0x8276b898 ??0TCollisionMaterial@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x8276b928 ??4TCollisionMaterial@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8276b970 ??$placement_new@UTCollisionMaterial@@U1@@@YAPAUTCollisionMaterial@@PAXABU0@@Z
// FUNCTION: SHH360 0x8276b9f0 ??$XML_SerializationDelegate@UTCollisionMaterial@@@@YAXAAUTCollisionMaterial@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x8276bb30 ??$UninitializedCopyOpt@PAUTCollisionMaterial@@PAU1@@detail@opt@@YAXPAUTCollisionMaterial@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8276bdf8 ??$XML_ElementList@UTCollisionMaterial@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCollisionMaterial@@@@H@Z
// FUNCTION: SHH360 0x8276bf50 ??$Move@PAUTCollisionMaterial@@PAU1@@opt@@YAXPAUTCollisionMaterial@@00@Z
// FUNCTION: SHH360 0x8276c278 ?Reserve@?$TArray@UTCollisionMaterial@@@@QAAXH@Z
// FUNCTION: SHH360 0x8276c4e0 ?AddAndGet@?$TArray@UTCollisionMaterial@@@@QAAAAUTCollisionMaterial@@ABU2@@Z
// FUNCTION: SHH360 0x8276c790 ??$Serialize@UTCollisionSoundEntry@@@TXMLPropertyBinaryStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8276c898 ??$Serialize@UTCollisionSoundEntry@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@AAUTArchive@@@Z
// FUNCTION: SHH360 0x8276c8b8 ??$Deserialize@UTCollisionSoundEntry@@@TXMLPropertyTextStreamReader@@QAAXAAUTXMLPropertyFormatter@@PBDAAUTCollisionSoundEntry@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH360 0x82765f10 static ValidateName

// FUNCTION: SHH360 0x83193580 static ??__E__s_ICollisionSoundManagerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df550 static ??__F__s_ICollisionSoundManagerScriptDef@@YAXXZ
