// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "IBreakable.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GMesh/GMMesh.h"
#include "TargetFinder.h"
// include: c:\slayer\PC
#include "StdMathBound.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"

#include "IWeapon.h"
#include "StdTimer.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "IProjectileManager.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/rndScene.h"
#include "ICharacter.h"






void TBreakableInclusionItem::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10352d50 // Verify the property helper and editor type store. // FUNCTION: SHH360 0x824146d8
{
	pScriptDef->Prop_AddInstPtr("Linked Object", m_pObject, 0)->SetHelpText("Use this to link to a placed object in the world.");
	pScriptDef->Prop_AddRes("Weapon", ".", "gameinfo\\weapons", ".xml", m_weaponFileName, 0)->SetHelpText("Use this to specify the file name of a certain type of weapon.")->nSlayEdPropType = 3;
}
bool TBreakableInclusionItem::Compare(IInstancePtr<IObject> pObject) // FUNCTION: SHH 0x10352dc0 // FUNCTION: SHH360 0x82412aa8
{
	if (m_pObject == pObject)
		return true;
	if (!m_weaponFileName.IsEmpty())
	{
#ifdef _XBOX
		IWeapon* pWeapon = rtti_cast<IWeapon>(pObject);
#else
		IWeapon* pWeapon = rtti_cast<IWeapon>(pObject.GetPtr());
#endif
		if (pWeapon)
		{
			if (pWeapon->m_fileName == m_weaponFileName)
				return true;
		}
	}
	return false;
}






INSTANCE_IMPLEMENT(IBreakable, IDynamicMesh) // FUNCTION: SHH 0x10352f00 // FUNCTION: SHH 0x10352f10 // FUNCTION: SHH 0x10352f20 // FUNCTION: SHH 0x10352f30 // FUNCTION: SHH 0x10352f40 // FUNCTION: SHH360 0x82411670 // FUNCTION: SHH360 0x82411680 // FUNCTION: SHH360 0x82411690 // FUNCTION: SHH360 0x82411698 // FUNCTION: SHH360 0x824116a8





IBreakable::IBreakable() // FUNCTION: SHH 0x10352f80 // FUNCTION: SHH360 0x82414768
	: m_offsetToCenter(0.0f, 0.0f, 0.0f), m_pOriginalMesh(0), m_pDestroyedMesh(0), m_destroyedStatic(0), m_triggerWhenHit(0),
	  m_damageFlags(0), m_useDestroyedMesh(true), m_dead(false), m_IsFixed(false), m_explosionOnlyDamageAttacker(false),
	  m_destroyedCollisionInit(false), m_enableExplosion(true), m_damageThreshold(0.0f), m_bHandledStreamUnload(false)
{
	managerFlags |= 0x200;
	mesh.m_file.SetPath("");
}

IBreakable::~IBreakable() // FUNCTION: SHH 0x10353140 // FUNCTION: SHH360 0x82413ec8
{
}


void IBreakable::Object_Remove() // FUNCTION: SHH 0x10353230 // Verify the temporary mesh ownership and deleting destructor. // FUNCTION: SHH360 0x82411710
{
	if (m_pOriginalMesh != m_pMesh && m_pOriginalMesh != m_pDestroyedMesh)
	{
		delete m_pOriginalMesh;
		m_pOriginalMesh = 0;
	}

	if (m_pDestroyedMesh != m_pMesh)
	{
		delete m_pDestroyedMesh;
		m_pDestroyedMesh = 0;
	}

	Parent::Object_Remove();
}





void IBreakable::PreCache() // FUNCTION: SHH 0x10353310 // FUNCTION: SHH360 0x824117b8
{
	Parent::PreCache();
	IStandard->base.pIF->pRes->PreCache(m_destroyedMeshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
	m_explosionProps.PreCache(this);
}




bool IBreakable::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x103533a0 // FUNCTION: SHH360 0x82411830
{
	Parent::SerializePersistentData(aArchive);
	aArchive << m_dead;
	return aArchive.errorMessage == 0;
}




bool IBreakable::Init() // FUNCTION: SHH 0x103533e0 // FUNCTION: SHH360 0x82412320
{
	Mem_PushCategory("Breakable", MEMORYGROUP_LEVEL_DESIGN);
	if (!IDynamicMesh::Init())
	{
		Mem_PopCategory("Breakable");
		return false;
	}
	if (StrLen(m_destroyedMeshSpec.m_file.GetFilePath(KEEP_EXT)))
	{
		m_pDestroyedMesh = new TGMMesh();
		if (!m_pDestroyedMesh->Load(m_destroyedMeshSpec))
		{
			Mem_PopCategory("Breakable");
			Warning(WARNING_LevelDesign, TString("IBreakable could not load specified destroyed mesh '%s'", m_destroyedMeshSpec.m_file.GetFilePath(KEEP_EXT)));
			return false;
		}
	}
	m_explosionProps.Init(this);
	if (!m_pMesh->m_pModel.CanBeStreamed())
	{
		TBoundBox box;
		m_pMesh->GetLocalBounds(m_pMesh->m_baseMesh, box);
		m_offsetToCenter = box.GetCenter();
	}
	Mem_PopCategory("Breakable");
	for (int iWeapon = 0; iWeapon < m_weaponsSpawned.Length(); ++iWeapon)
	{
		if (!m_weaponsSpawned[iWeapon]->Ghosted())
		{
			m_weaponsSpawned[iWeapon]->Ghost();
		}
	}
	if (m_dead)
	{
		if (m_pMesh)
			m_pMesh->m_pModel->SetVisible(false);
		if (m_pTemplate.CanBeStreamed()) {} // R36: retail evaluates the test and drops it; the X360 line table leaves the block after it empty (body compiled out of this build).
		m_pOriginalMesh = m_pMesh;
		m_pMesh = 0;
		if (m_destroyedStatic.GetPtr())
			m_destroyedStatic.GetPtr()->UnGhost();
		if (m_pDestroyedMesh)
		{
			m_pMesh = m_pDestroyedMesh;
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
			m_destroyedCollisionInit = true;
		}
	}
	return true;
}





















void IBreakable::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10353a20 // FUNCTION: SHH360 0x82411fe8
{
	TScopeTimer timer(__FILE__, __LINE__, "IBreakableTick");
	if (m_pMesh == m_pDestroyedMesh && !m_keepCollisionAfterDeath && m_destroyedCollisionInit)
	{
		delete m_physicsRep;
		m_physicsRep = 0;
		InitBounds();
		GetPhysics()->EnableAllCollision(true);
		m_destroyedCollisionInit = false;
	}
	IDynamicMesh::Tick(params);
	SetVelocityZero();
}









void IBreakable::Prop_Serialize() // FUNCTION: SHH 0x10353bc0 // FUNCTION: SHH360 0x82414e00
{
	IDynamicMesh::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Damage Threshold", m_damageThreshold, 0, 0.0f, 1e38f);
	GetClassScriptDef()->Prop_AddMesh("Destroyed Mesh", "", m_destroyedMeshSpec, 0);
	GetClassScriptDef()->Prop_AddBool("Keep Undestroyed Collision", m_keepCollisionAfterDeath, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Destroyed Static", m_destroyedStatic, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Take Damage", m_triggerWhenHit, 0);
	GetClassScriptDef()->Prop_AddFlg_Begin_("Damage Options", m_damageFlags, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Player?", m_damageFlags, 0, 1);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Melee Attacks?", m_damageFlags, 0, 2);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Projectile Attacks?", m_damageFlags, 0, 4);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Characters?", m_damageFlags, 0, 8)->SetHelpText("Only by NPC physical attacks (or throwing them into one)");
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Inclusion List?", m_damageFlags, 0, 16)->SetHelpText("Only the specified list of items can damage the breakable.  Use this with the 'Inclusion List' property");
	GetClassScriptDef()->Prop_AddFlg_End();
	GetClassScriptDef()->Prop_AddBool("Explosion Enabled?", m_enableExplosion, 0);
	GetClassScriptDef()->Prop_AddGrp_("Explosion", m_explosionProps, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Explosion only damages attacker", m_explosionOnlyDamageAttacker, 0)->SetHelpText("The explosion only damages what caused the explosion.");
	GetClassScriptDef()->Prop_AddBool("Is Fixed", m_IsFixed, 0)->SetHelpText("If true this object will not move when collided with.");
	GetClassScriptDef()->Prop_AddInstPtrList("Weapons Spawned", m_weaponsSpawned, 16, 0);

	GetClassScriptDef()->Prop_AddGrpList_("Inclusion List", m_dInclusionList, 256, 0, __FILE__, __LINE__)->SetHelpText("A list of items that can damage the breakable.  Use this with the 'Damaged only by Inclusion List' Flag.");
}

void IBreakable::Trigger() // FUNCTION: SHH 0x10354020 // FUNCTION: SHH360 0x82411890
{
	TGDamage damage = m_breakController.CreateBreakDamage(this, 0);
	TEventParams_Die params;
	params.m_pKilledBy = 0;
	params.m_pDamage = &damage;
	params.m_allowDeath = true;
	Event_Die(params);
}



void IBreakable::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x10354080 // FUNCTION: SHH360 0x82413430
{
	if (m_dead)
	{
		params.m_allowDeath = false;
		return;
	}
	IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(this));
	IMesh::Event_Die(params);
	IExplosion* pExplosion = 0;
	if (m_enableExplosion)
	{
		pExplosion = static_cast<IExplosion*>(TGO::Object_SpawnBegin(IExplosion::GetClassScriptDef()));
	}
	if (pExplosion)
	{
		pExplosion->m_props = m_explosionProps;
		if (m_explosionOnlyDamageAttacker)
		{
			IPickup* pPickup = rtti_cast<IPickup>(params.m_pDamage->pObjectAttacker);
			if (pPickup)
				pExplosion->OnlyCauseDamageTo(pPickup->Owner());
			else
				pExplosion->OnlyCauseDamageTo(params.m_pDamage->pObjectAttacker);
		}
		else
		{
			pExplosion->OnlyCauseDamageTo(0);
		}
		if (TGO::Object_SpawnEnd(pExplosion, 0, m4Identity, true))
		{
			TMatrix4 world(Mtx_GetWorld());
#ifdef _XBOX
			world.rl = world * m_offsetToCenter;
#else
			TVector center;
			Matrix4Transform(&center, &world, &m_offsetToCenter);
			world.rl = TVector(center);
#endif
			pExplosion->Mtx_SetWorld(world, true);
			pExplosion->Trigger();
		}
	}
	IStandard->base.pIF->pRes->EndStreamGroup();
	m_pMesh->m_pModel->SetVisible(false);
#ifdef _XBOX
	// The prototype passes the %d format to printf without an object ID.
	printf(TErrorString("Breakable %d died\n").GetBuffer());
#endif
	m_pOriginalMesh = m_pMesh;
	m_pMesh = 0;
	m_dead = true;
	GetPhysics()->EnableAllCollision(false);
	if (m_useDestroyedMesh)
	{
		if (m_destroyedStatic.GetPtr())
		{
			m_destroyedStatic.GetPtr()->UnGhost();
		}
		else if (m_pDestroyedMesh)
		{
			m_pMesh = m_pDestroyedMesh;
			params.m_allowDeath = false;
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
			m_destroyedCollisionInit = true;
			params.m_allowDeath = false;
		}
		else
		{
			params.m_allowDeath = true;
		}
	}
	else
	{
		params.m_allowDeath = true;
	}
	for (int i = 0; i < m_weaponsSpawned.Length(); ++i)
	{
		if (m_weaponsSpawned[i].GetPtr())
		{
			m_weaponsSpawned[i].GetPtr()->Mtx_SetWorld(Mtx_GetWorld(), true);
			m_weaponsSpawned[i].GetPtr()->UnGhost();
		}
	}
}









bool IBreakable::IsObjectInInclusionList(IInstancePtr<IObject> pObject) // FUNCTION: SHH 0x103545d0 // Verify by-value instance pointer copying and cleanup. // FUNCTION: SHH360 0x82412c38
{
	for (int i = 0; i < m_dInclusionList.Length(); ++i)
	{
		if (m_dInclusionList[i].Compare(pObject))
			return true;
	}

	return false;
}



void IBreakable::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x103546a0 // FUNCTION: SHH360 0x82412d18
{
	m_breakController.TakeDamage(*params.m_pDamage);
	bool ignore = false;
	IPickup* weapon = rtti_cast<IPickup>(params.m_pAttacker);
	if (m_damageFlags & 1)
	{
		IObject* p = TGO::GetPlayer();
		if (weapon && weapon->Owner() != p)
			ignore = true;
		else if (!weapon && params.m_pAttacker != p)
			ignore = true;
	}
	if (m_damageFlags & 8)
	{
		if (weapon && !weapon->Owner())
			ignore = true;
		else if (!rtti_cast<ICharacter>(params.m_pAttacker))
			ignore = true;
	}
	TProjectileManager* projManager = rtti_cast<TProjectileManager>(params.m_pAttacker);
	const TWeaponProjectile* proj = 0;
	if (projManager)
		proj = projManager->GetCollidingProjectile();
	if ((m_damageFlags & 2) && proj)
		ignore = true;
	else if ((m_damageFlags & 4) && !proj && (!weapon || weapon->m_moveMode != 1))
		ignore = true;
	if (m_damageFlags & 16)
		ignore = !IsObjectInInclusionList(params.m_pAttacker);
	if (!EnablerEnabled())
		ignore = true;
	if (params.m_healthBefore->current - params.m_healthAfter->current < m_damageThreshold)
		ignore = true;
	if (ignore)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}
	else if (params.m_healthAfter->current < params.m_healthBefore->current)
	{
		SendTrigger(m_triggerWhenHit.GetPtr(), false);
	}
}

























void IBreakable::GetAsTarget(TGTargetProspect& prospect, const IObject* triggerer, const TGTargeterTransform& transform) const // FUNCTION: SHH 0x10354950 // Verify delegation to the inherited mesh target implementation. // FUNCTION: SHH360 0x82411900
{
	Parent::GetAsTarget(prospect, triggerer, transform);
	prospect.type = GTARGETTYPE_BREAKABLE;
}



void IBreakable::RegisterStreamingMesh() // FUNCTION: SHH 0x10354980 // FUNCTION: SHH360 0x82412fa0
{
	TFileName meshName;
	mesh.GetResourceLockName(meshName);
	IStandard->base.pIF->pRes->GetResource(m_pTemplate, meshName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);
	if (m_pTemplate.CanBeStreamed())
	{
		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(m_pTemplate.GetResourceBase(), this, 0, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
	}
}












void IBreakable::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354b10 // FUNCTION: SHH360 0x82412788
{
	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);
	if (!pThis || pThis->IsDead())
		return;

	pThis->m_bHandledStreamUnload = false;
#ifdef _XBOX
	// The prototype passes the %d format to printf without an object ID.
	printf(TErrorString("Breakable %d loaded\n").GetBuffer());
#endif
	IMesh::StreamingCallbackLoad(pMasterResource, pThisInstance, pData);
	Mem_PushCategory("Stream_BreakableLoad", MEMORYGROUP_PROGRAMMING);
	if (pThis->m_pMesh->m_pModel->GetNumMeshes())
	{
		TBoundBox box;
		pThis->m_pMesh->GetLocalBounds(pThis->m_pMesh->m_baseMesh, box);
		pThis->m_offsetToCenter = box.GetCenter();
	}
	Mem_PopCategory("Stream_BreakableLoad");
}

void IBreakable::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354c10 // FUNCTION: SHH360 0x82411938
{

	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);
	if (!pThis || pThis->IsDead())
		return;

	TGMMesh* pPrevMesh = pThis->m_pMesh;
	pThis->m_pMesh = pThis->m_pOriginalMesh ? pThis->m_pOriginalMesh : pThis->m_pMesh;
	IMesh::StreamingCallbackActivate(pMasterResource, pThisInstance, pData);
	pThis->m_pMesh = pPrevMesh;
}
void IBreakable::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354ca0 // FUNCTION: SHH360 0x824119a0
{

	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);

	if (!pThis || (pThis->m_bHandledStreamUnload && pThis->IsDead()))
		return;

	TGMMesh* pPrevMesh = pThis->m_pMesh;
	pThis->m_pMesh = pThis->m_pOriginalMesh ? pThis->m_pOriginalMesh : pThis->m_pMesh;
	IMesh::StreamingCallbackDeactivate(pMasterResource, pThisInstance, pData);
	pThis->m_pMesh = pPrevMesh;
}
void IBreakable::StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354d40 // FUNCTION: SHH360 0x82411a18
{
	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);

	if (!pThis || (pThis->m_bHandledStreamUnload && pThis->IsDead()))
		return;
#ifdef _XBOX
	// The prototype passes the %d format to printf without an object ID.
	printf(TErrorString("Breakable %d unload handled\n").GetBuffer());
#endif
	TGMMesh* pPrevMesh = pThis->m_pMesh;
	pThis->m_pMesh = pThis->m_pOriginalMesh ? pThis->m_pOriginalMesh : pThis->m_pMesh;
	IMesh::StreamingCallbackUnload(pMasterResource, pThisInstance, pData);
	pThis->m_pMesh = pPrevMesh;
	pThis->m_bHandledStreamUnload = true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10355740 ??_GIBreakable@@UAEPAXI@Z // FUNCTION: SHH360 0x824148a8
// FUNCTION: SHH 0x10355780 ??1IDynamicMesh@@UAE@XZ
// FUNCTION: SHH 0x10355800 ??1TExplosionProperties@@QAE@XZ // FUNCTION: SHH360 0x824116d8
// FUNCTION: SHH 0x10355870 ??4TExplosionProperties@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82412b58
// FUNCTION: SHH 0x103559d0 ??4GSound@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x824126f0


// FUNCTION: SHH 0x103562b0 ??1TBreakableInclusionItem@@QAE@XZ // FUNCTION: SHH360 0x82411df0

// FUNCTION: SHH 0x10356e50 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z // FUNCTION: SHH360 0x82413da0
// FUNCTION: SHH 0x10357c00 ??_E?$TScriptDefTemplate@UIBreakable@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82411be8

struct TArchive;
struct TProperty;
struct TRTTI;

struct TBreakableInclusionItem;

// FUNCTION: SHH 0x10355aa0 ??0?$TArray@UTBreakableInclusionItem@@@@QAE@XZ // FUNCTION: SHH360 0x82411c38
template TArray<TBreakableInclusionItem>::TArray();
// FUNCTION: SHH 0x10355b20 ??1?$TArray@UTBreakableInclusionItem@@@@UAE@XZ // FUNCTION: SHH360 0x824130c8
template TArray<TBreakableInclusionItem>::~TArray();
// FUNCTION: SHH 0x10355c20 ?OnHeapSwitch@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ // FUNCTION: SHH360 0x82411c90
template void TArray<TBreakableInclusionItem>::OnHeapSwitch();
// FUNCTION: SHH 0x10355c60 ?OnHeapReset@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ // FUNCTION: SHH360 0x82413168
template void TArray<TBreakableInclusionItem>::OnHeapReset();
// FUNCTION: SHH 0x10355de0 ?At@?$TArray@UTBreakableInclusionItem@@@@QAEAAUTBreakableInclusionItem@@H@Z // FUNCTION: SHH360 0x82411cd8
template TBreakableInclusionItem& TArray<TBreakableInclusionItem>::At(int);
// FUNCTION: SHH 0x10355ed0 ??$Destroy@PAUTBreakableInclusionItem@@@opt@@YAXPAUTBreakableInclusionItem@@0@Z // FUNCTION: SHH360 0x82412948
template void opt::Destroy<TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x10357220 ?Remove@?$TArray@UTBreakableInclusionItem@@@@QAE_NH@Z // FUNCTION: SHH360 0x82413248
template bool TArray<TBreakableInclusionItem>::Remove(int);
// FUNCTION: SHH 0x10357300 ?Erase@?$TArray@UTBreakableInclusionItem@@@@QAEXPAUTBreakableInclusionItem@@0@Z // FUNCTION: SHH360 0x82412978
template void TArray<TBreakableInclusionItem>::Erase(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x103573f0 ?Expand@?$TArray@UTBreakableInclusionItem@@@@AAEXH@Z // FUNCTION: SHH360 0x82413e20
template void TArray<TBreakableInclusionItem>::Expand(int);
// FUNCTION: SHH 0x10357490 ?MoveToNewBuffer@?$TArray@UTBreakableInclusionItem@@@@AAEXXZ // FUNCTION: SHH360 0x824132a8
template void TArray<TBreakableInclusionItem>::MoveToNewBuffer();
// FUNCTION: SHH 0x10357510 ?SetAllocLength@?$TArray@UTBreakableInclusionItem@@@@QAEXH@Z // FUNCTION: SHH360 0x82413338
template void TArray<TBreakableInclusionItem>::SetAllocLength(int);
// FUNCTION: SHH 0x10357680 ?Allocate@?$TArray@UTBreakableInclusionItem@@@@CAPAUTBreakableInclusionItem@@H@Z // FUNCTION: SHH360 0x82411f28
template TBreakableInclusionItem* TArray<TBreakableInclusionItem>::Allocate(int);
// FUNCTION: SHH 0x10355da0 ??_G?$TArray@UTBreakableInclusionItem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x824131f8

// FUNCTION: SHH 0x10356290 ??1?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAE@XZ // FUNCTION: SHH360 0x82414060
template TProperty_GroupList<TBreakableInclusionItem>::~TProperty_GroupList();
// FUNCTION: SHH 0x10356310 ?GetTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824142a0
template TTypeInfoPrim TProperty_GroupList<TBreakableInclusionItem>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10356340 ?IsTypeOf@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x824142d8
template bool TProperty_GroupList<TBreakableInclusionItem>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103563c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82414268
template TTypeInfoPrim TProperty_GroupList<TBreakableInclusionItem>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103563f0 ?GetTypeName@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPBDXZ // FUNCTION: SHH360 0x824140f8
template char const* TProperty_GroupList<TBreakableInclusionItem>::GetTypeName();
// FUNCTION: SHH 0x10356410 ?NewProperty@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82414400
template TProperty* TProperty_GroupList<TBreakableInclusionItem>::NewProperty()const ;
// FUNCTION: SHH 0x103564f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAXQAXF@Z // FUNCTION: SHH360 0x82414108
template void* TProperty_GroupList<TBreakableInclusionItem>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10356520 ?GetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTBreakableInclusionItem@@QAXF@Z // FUNCTION: SHH360 0x82414118
template TBreakableInclusionItem* TProperty_GroupList<TBreakableInclusionItem>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103565c0 ?SetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEXPAXABQAUTBreakableInclusionItem@@F@Z // FUNCTION: SHH360 0x82414368
template void TProperty_GroupList<TBreakableInclusionItem>::SetValue(void*, TBreakableInclusionItem* const&, short);
// FUNCTION: SHH 0x103566e0 ?SerializeList@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1@Z // FUNCTION: SHH360 0x82414bf8
template void TProperty_GroupList<TBreakableInclusionItem>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10356830 ?SerializeItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x824141b0
template void TProperty_GroupList<TBreakableInclusionItem>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10356890 ?ConstrainItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXPAXF@Z // FUNCTION: SHH360 0x82414220
template void TProperty_GroupList<TBreakableInclusionItem>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103568d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ // FUNCTION: SHH360 0x82414cf8
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::NewProperty()const ;
// FUNCTION: SHH 0x10356980 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z // FUNCTION: SHH360 0x82414d70
template int TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10356a60 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z // FUNCTION: SHH360 0x82413d40
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10356aa0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z // FUNCTION: SHH360 0x82413980
template int TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10356ae0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z // FUNCTION: SHH360 0x824139b0
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10356b40 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z // FUNCTION: SHH360 0x82413a10
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10356bc0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z // FUNCTION: SHH360 0x82413a48
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::Constrain(void*, short);
// FUNCTION: SHH 0x10356c70 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTBreakableInclusionItem@@@@QAX@Z // FUNCTION: SHH360 0x82413ae8
template TArray<TBreakableInclusionItem>& TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10356cd0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTBreakableInclusionItem@@QAXF@Z // FUNCTION: SHH360 0x82413b68
template TBreakableInclusionItem& TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10356d90 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z // FUNCTION: SHH360 0x82413c90
template bool TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10357290 ??$rtti_cast@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@@@YAPAU?$TProperty_GroupList@UTBreakableInclusionItem@@@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82413c20
template TProperty_GroupList<TBreakableInclusionItem>* rtti_cast<TProperty_GroupList<TBreakableInclusionItem> >(TRTTI*);
// FUNCTION: SHH 0x10356e10 ??_E?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82414470

// FUNCTION: SHH 0x10356e90 ?SetLength@?$TArray@UTBreakableInclusionItem@@@@QAEXHABUTBreakableInclusionItem@@@Z // FUNCTION: SHH360 0x82414530
template void TArray<TBreakableInclusionItem>::SetLength(int, TBreakableInclusionItem const&);
// FUNCTION: SHH 0x10357000 ?Add@?$TArray@UTBreakableInclusionItem@@@@QAEHABUTBreakableInclusionItem@@@Z // FUNCTION: SHH360 0x824145e8
template int TArray<TBreakableInclusionItem>::Add(TBreakableInclusionItem const&);
// FUNCTION: SHH 0x10355610 ?GetTypeInfo@IBreakable@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82413f60
// FUNCTION: SHH 0x10355640 ?IsTypeOf@IBreakable@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x82413f98
// FUNCTION: SHH 0x103556e0 ?GetParentTypeInfo@IBreakable@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x82414028
// FUNCTION: SHH 0x10355710 ?GetTypeName@IBreakable@@UAEPBDXZ // FUNCTION: SHH360 0x82413f48
// FUNCTION: SHH 0x10355730 ?IsEditorType@IBreakable@@UBE_NXZ // FUNCTION: SHH360 0x82413f58
// FUNCTION: SHH 0x103578b0 ?CreateInstance@?$TScriptDefTemplate@UIBreakable@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x82411b10
// FUNCTION: SHH 0x10357a30 ?GetTypeInfo@?$TScriptDefTemplate@UIBreakable@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x824120d8
// FUNCTION: SHH 0x10357a60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBreakable@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x824148f8

// FUNCTION: SHH 0x10354920
void IBreakable::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
{
	Parent::SlayEd_QueryDrawInfo(dList);
	m_explosionProps.SlayEd_QueryDrawInfo(this, dList);
}

// FUNCTION: SHH 0x103576d0 ??$UninitializedCopy@PAUTBreakableInclusionItem@@PAU1@@opt@@YAXPAUTBreakableInclusionItem@@00@Z // FUNCTION: SHH360 0x82412a48
template void opt::UninitializedCopy<TBreakableInclusionItem*, TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x103577b0 ??$MoveOpt@PAUTBreakableInclusionItem@@PAU1@@detail@opt@@YAXPAUTBreakableInclusionItem@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x824122b8
template void opt::detail::MoveOpt<TBreakableInclusionItem*, TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*, TBreakableInclusionItem*, opt::detail::IsPODTag<false>);
#include "IProjectileManager.h"
// FUNCTION: SHH 0x10355d30 ??$rtti_cast@UTProjectileManager@@@@YAPAUTProjectileManager@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x82412120
template TProjectileManager* rtti_cast<TProjectileManager>(TRTTI*);
// FUNCTION: SHH 0x10355f70 ??$Prop_AddGrpList__@UTBreakableInclusionItem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTBreakableInclusionItem@@@@FG0H@Z // Bytes match; the referent at +0xca is a __FILE__ string (c:\slayer\pc\srccore\gcore\gobje...) that the unit's path spelling must reproduce. // FUNCTION: SHH360 0x824149f0
template TProperty* TPropertySystem::Prop_AddGrpList__<TBreakableInclusionItem, TScriptDef>(const char*, TArray<TBreakableInclusionItem>&, short, unsigned short, const char*, int);

// FUNCTION: SHH360 0x82411648 ?IsDead@IBreakable@@QBA_NXZ
// FUNCTION: SHH360 0x82411650 ?GetRTTIName@TProjectileManager@@SAPBDXZ
// FUNCTION: SHH360 0x82411660 ?GetCollidingProjectile@TProjectileManager@@QBAPBUTWeaponProjectile@@XZ
// FUNCTION: SHH360 0x82411668 ??1?$TScriptDefTemplate@UIBreakable@@@@UAA@XZ
// FUNCTION: SHH360 0x82411ac8 ??0?$TScriptDefTemplate@UIBreakable@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x82411cb0 ?Length@?$TArray@UTBreakableInclusionItem@@@@QBAHXZ
// FUNCTION: SHH360 0x82411cb8 ?Begin@?$TArray@UTBreakableInclusionItem@@@@QAAPAUTBreakableInclusionItem@@XZ
// FUNCTION: SHH360 0x82411cc0 ?End@?$TArray@UTBreakableInclusionItem@@@@QAAPAUTBreakableInclusionItem@@XZ
// FUNCTION: SHH360 0x82411d60 ??$Prop_AddGrp__@UTExplosionProperties@@UTScriptDef@@@TPropertySystem@@IAAPAUTProperty@@PBDAAUTExplosionProperties@@G0H@Z
// FUNCTION: SHH360 0x82411e80 ??0TBreakableInclusionItem@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82411ec0 ??_GTBreakableInclusionItem@@QAAPAXI@Z
// FUNCTION: SHH360 0x82411f18 ?IsPtrType@?$type_utils@UTBreakableInclusionItem@@@@SA_NXZ
// FUNCTION: SHH360 0x82411f20 ?IsInGlobalHeap@?$type_utils@UTBreakableInclusionItem@@@@SA_NABUTBreakableInclusionItem@@@Z
// FUNCTION: SHH360 0x82411f50 ??$placement_new@UTBreakableInclusionItem@@U1@@@YAPAUTBreakableInclusionItem@@PAXABU0@@Z
// FUNCTION: SHH360 0x82411fb0 ?GetRTTI@TProjectileManager@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824120c8 ??4TSoundEmitterParams@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82412110 ??A?$TArray@UTBreakableInclusionItem@@@@QAAAAUTBreakableInclusionItem@@H@Z
// FUNCTION: SHH360 0x82412118 ??$Prop_AddGrp_@UTExplosionProperties@@@TScriptDef@@QAAPAUTProperty@@PBDAAUTExplosionProperties@@G0H@Z
// FUNCTION: SHH360 0x82412190 ??0TBreakableInclusionItem@@QAA@XZ
// FUNCTION: SHH360 0x824121d0 ??4TBreakableInclusionItem@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82412210 ??$DestroyOpt@PAUTBreakableInclusionItem@@@detail@opt@@YAXPAUTBreakableInclusionItem@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82412260 ??$UninitializedCopyOpt@PAUTBreakableInclusionItem@@PAU1@@detail@opt@@YAXPAUTBreakableInclusionItem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82412a78 ??$Move@PAUTBreakableInclusionItem@@PAU1@@opt@@YAXPAUTBreakableInclusionItem@@00@Z
// FUNCTION: SHH360 0x824138e8 ??1?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAA@XZ
// FUNCTION: SHH360 0x82413940 ??0?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@QAA@XZ
// FUNCTION: SHH360 0x82413b58 ?GetRTTIName@?$TProperty_GroupList@UTBreakableInclusionItem@@@@SAPBDXZ
// FUNCTION: SHH360 0x82413be8 ?GetRTTI@?$TProperty_GroupList@UTBreakableInclusionItem@@@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x824140b8 ??0?$TProperty_GroupList@UTBreakableInclusionItem@@@@QAA@PBDH@Z
// FUNCTION: SHH360 0x824144f0 ??0?$TProperty_GroupList@UTBreakableInclusionItem@@@@QAA@XZ
// FUNCTION: SHH360 0x82414df8 ??$Prop_AddGrpList_@UTBreakableInclusionItem@@@TScriptDef@@QAAPAUTProperty@@PBDAAU?$TArray@UTBreakableInclusionItem@@@@FG0H@Z

// FUNCTION: SHH360 0x824128d0 ??$rtti_cast@UIWeapon@@UIObject@@@@YAPAUIWeapon@@AAU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH360 0x8318f588 static ??__E__s_IBreakableScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de6d0 static ??__F__s_IBreakableScriptDef@@YAXXZ
