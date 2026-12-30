#include "ICollisionPrimitive.h"
#include "InstanceManager.h"
#include "GWatchState.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/StdGlobal/EGlobalPhysicsClasses.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "StdArchive.h"
#include "StdMathMatrix.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GHavokPhysics/HavokCharacterProxyApi.h"
#include "GO.h"
#include "../../GHavokPhysics/HavokShapes.h"


INSTANCE_IMPLEMENT(ICollisionPrimitive, IEntity) // FUNCTION: SHH 0x10280110 // FUNCTION: SHH 0x10280120 // FUNCTION: SHH 0x10280130 // FUNCTION: SHH 0x10280140 // FUNCTION: SHH 0x10280150 // FUNCTION: SHH360 0x8236a398 // FUNCTION: SHH360 0x8236a3a8 // FUNCTION: SHH360 0x8236a3b8 // FUNCTION: SHH360 0x8236a3c0 // FUNCTION: SHH360 0x8236a3d0







































ICollisionPrimitive::ICollisionPrimitive() // FUNCTION: SHH 0x10280190 // FUNCTION: SHH360 0x8236aa80
	: m_Invulnerable(true)
	, m_BoundRadius(16.0f)
	, m_BoundWidth(64.0f)
	, m_BoundDepth(64.0f)
	, m_BoundHeight(64.0f)
	, m_BoundType(BOUND_TYPE_CYLINDER)
	, m_MyClassName(g_CollisionFilterMapName[PHYSICS_CLASS_SCENE])
	, m_MyClass(PHYSICS_CLASS_SCENE)
	, m_SurfaceMaterialName("Default")
	, m_pSurfaceMaterial(0)
{
	managerFlags |= MANAGERFLAG_UNK40;
	managerFlags |= MANAGERFLAG_UNK80;
}




const char* ICollisionPrimitive::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x102802f0 // FUNCTION: SHH360 0x8236a400
{
	return "CollisionPrimitive";
}





void ICollisionPrimitive::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10280300 // FUNCTION: SHH360 0x8236c898
{
	dList.Add(new TCollisionPrimitiveShapeHandler(this));

	IEntity::SlayEd_QueryDrawInfo(dList);
}






void ICollisionPrimitive::Prop_Serialize() // FUNCTION: SHH 0x102803a0 // FUNCTION: SHH360 0x8236ca00
{
	IObject::Prop_Serialize();

	TScriptDef* pSD = GetClassScriptDef();

	pSD->Prop_AddBool("Is Invulnerable", m_Invulnerable, 0)->SetHelpText("If TRUE it will not take any damage");





























	TArray<const char*> BoundsType;
	BoundsType.Add("Sphere");
	BoundsType.Add("Cylinder");
	BoundsType.Add("Box");

	pSD->Prop_AddDrp("Primitive", reinterpret_cast<unsigned int&>(m_BoundType), 0, BoundsType)->nSlayEdPropType = 2;




	pSD->Prop_AddFlt("Radius", m_BoundRadius, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Width", m_BoundDepth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2; // R36: retail binds Width to m_BoundDepth and Depth to m_BoundWidth.
	pSD->Prop_AddFlt("Height", m_BoundHeight, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Depth", m_BoundWidth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;











#ifdef _XBOX
	pSD->Prop_AddStr("Collision Filter Name", m_MyClassName, 0)->SetHelpText("Refer to the wiki page http://wiki/index.php/CollisionFilters for info.");
#else
	pSD->Prop_AddDrpStr("Collision Filter Name", m_MyClassName, 0, g_CollisionFilterMapName, PHYSICS_CLASS_MAX)->SetHelpText("Refer to the wiki page http://wiki/index.php/CollisionFilters for info.");
#endif
#ifndef _XBOX
	if (TGO::RunningEditor())
	{
		TSurfaceEdgePropertyManager* pSurfaceManager = TSurfaceEdgePropertyManager::GetToolInstance();
		pSD->Prop_AddDrpStr("Collision Material Name", m_SurfaceMaterialName, 0, pSurfaceManager->unk54);
	}
	else
#endif
		pSD->Prop_AddStr("Collision Material Name", m_SurfaceMaterialName, 0);
	pSD->Prop_AddInstPtr("Trigger When Hit", m_pTriggerWhenHit, 0);
	pSD->Prop_AddInstPtr("Trigger When Take Damage", m_pTriggerWhenTakeDamage, 0);
	pSD->Prop_AddInstPtr("Trigger When Die", m_pTriggerWhenDie, 0);
}




bool ICollisionPrimitive::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10280670 // FUNCTION: SHH360 0x8236ac98
{
	IEntity::SerializePersistentData(aArchive);

	if (aArchive.IsReading())
	{
		TMatrix4 matrix;
		matrix.Serialize(aArchive);
		Mtx_SetWorld(matrix, true);
	}
	else
	{
		TMatrix4 matrix(Mtx_GetWorld());

		switch (m_BoundType)
		{
		case BOUND_TYPE_SPHERE:
			matrix.rl.y -= m_BoundRadius;
			break;

		case BOUND_TYPE_CYLINDER:
			matrix.rl.y -= m_BoundHeight * 0.5f;
			break;
		}

		matrix.Serialize(aArchive);
	}

	return aArchive.errorMessage == 0;
}
bool ICollisionPrimitive::Init() // FUNCTION: SHH 0x10280780 // FUNCTION: SHH360 0x8236b150
{
	if (!IObject::Init())
		return false;

	physics::InitPhysics(this, physics::TObjectParams());

	physics::TRigidBodyProps props;

	TSurfaceEdgePropertyManager* pSurfaceManager = TSurfaceEdgePropertyManager::GetInstance();
	m_pSurfaceMaterial = pSurfaceManager->Find(TIDString(m_SurfaceMaterialName));
	m_MyClass = (PHYSICS_CLASS)GetCollisionFilterIndex(m_MyClassName.GetBufPtr());
	props.m_myClass = m_MyClass;

	if (Hier_GetParent())
		props.m_motionType = physics::TRigidBodyProps::Keyframed;
	else
		props.m_motionType = physics::TRigidBodyProps::Fixed;

	switch (m_BoundType)
	{
	case 1:
		{
			TMatrix4 mtx(Mtx_GetWorld());
			mtx.ry.Set(0.0f, 1.0f, 0.0f);
			mtx.rx = mtx.ry % mtx.rz;
			mtx.rx.Normalize();
			mtx.rz = mtx.rx % mtx.ry;
			Mtx_SetWorld(mtx, true);

			if (m_BoundHeight <= 0.0f && m_BoundRadius <= 0.0f)
			{
				Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, and radius less than or equal to 0. This is invalid.", m_instanceName.ToString().GetBufPtr()));
				return false;
			}
			physics::collision::CreateRigidBody(this, props, physics::CreateShape(physics::TCylinderProps(m_BoundRadius, m_BoundHeight)));
		}
		break;

	case 0:
		{
			if (m_BoundRadius <= 0.0f)
			{
				Warning(WARNING_LevelDesign, TString("Object %s has collision with a radius less than or equal to 0. This is invalid.", m_instanceName.ToString().GetBufPtr()));
				return false;
			}
			TMatrix4 mtx(Mtx_GetWorld());
			mtx.rl.y += m_BoundRadius;
			Mtx_SetWorld(mtx, true);

			physics::collision::CreateRigidBody(this, props, physics::CreateShape(physics::TSphereProps(m_BoundRadius)));
		}
		break;

	case 2:
		{
			if (m_BoundHeight <= 0.0f && m_BoundWidth <= 0.0f && m_BoundDepth <= 0.0f)
			{
				Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, width, and depth less than or equal to 0. This is invalid.", m_instanceName.ToString().GetBufPtr()));
				return false;
			}
			TMatrix4 mtx(Mtx_GetWorld());
			mtx.rl.y += m_BoundHeight * 0.5f;
			Mtx_SetWorld(mtx, true);

			physics::collision::CreateRigidBody(this, props, physics::CreateShape(physics::TBoxProps(TVector(m_BoundDepth * 0.5f, m_BoundHeight * 0.5f, m_BoundWidth * 0.5f))));
		}
		break;

	default:
		Warning(WARNING_LevelDesign, TString("ICollisionPrimitive: Unknown primitive type for %s id %d", m_instanceName.ToString().GetBufPtr(), GetID()));
		return false;
	}

	return true;
}

void ICollisionPrimitive::Ghost() // FUNCTION: SHH 0x102814c0 // FUNCTION: SHH360 0x8236a410
{
	IEntity::Ghost();
	if (m_physicsRep)
	{
		GetPhysics()->EnableAllCollision(false);
	}
}





void ICollisionPrimitive::UnGhost() // FUNCTION: SHH 0x10281500 // FUNCTION: SHH360 0x8236a450
{
	IEntity::UnGhost();
	if (m_physicsRep)
	{
		GetPhysics()->EnableAllCollision(true);
	}
}





void ICollisionPrimitive::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10281540 // FUNCTION: SHH360 0x8236b828
{
	IEntity::Event_Bump(params, output);

	if (m_pTriggerWhenHit)
		SendTrigger(m_pTriggerWhenHit, false);
}





void ICollisionPrimitive::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x102815a0 // FUNCTION: SHH360 0x8236b888
{


	if (m_Invulnerable)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}
	else
	{
		if (params.m_pDamage->damage > 0.0)
		{
			if (m_pTriggerWhenHit)
				SendTrigger(m_pTriggerWhenHit, false);

			if (params.m_healthAfter->current <= 0.0)
			{
				if (m_pTriggerWhenHit) // R36: the original tests the hit trigger before sending the death trigger.
					SendTrigger(m_pTriggerWhenDie, false);
			}
		}
	}
}






bool ICollisionPrimitive::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x102816c0 // FUNCTION: SHH360 0x8236cc68
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);

	if (GetPhysics())
	{
		TArray<physics::TRigidBody*>& dRigidBodyList = GetPhysics()->GetRigidBodies();

		bool PrintDefaultPhysClass = true;

		if (!dRigidBodyList.IsEmpty())
		{
			PHYSICS_CLASS ActualPhysClass = (PHYSICS_CLASS)dRigidBodyList[0]->GetActualPhysClass();
			if (ActualPhysClass != m_MyClass)
			{
				dList.Add(TWatchText(TString("Physics Class = %s Actual = %s", GetCollisionFilterMapName(m_MyClass), GetCollisionFilterMapName(ActualPhysClass)), TColor(0xffff0000)));
				PrintDefaultPhysClass = false;
			}
		}

		if (PrintDefaultPhysClass)
		{
			dList.Add(TWatchText(TString("Physics Class = %s", GetCollisionFilterMapName(m_MyClass)), TColor(0xffffffff)));
		}

		dList.Add(TWatchText(TString("Material = %s", m_SurfaceMaterialName.GetBufPtr()), TColor(0xffffffff)));

		if (!dRigidBodyList.IsEmpty())
		{
			if (dRigidBodyList[0]->GetRigidBody()->isActive())
			{
				TWatchText aText;
				aText.color.a = 255;
				aText.color.r = 255;
				aText.color.g = 85;
				aText.color.b = 85;
				aText.string.Set("Collision = Active   Shape = %s", hkGetShapeTypeName(dRigidBodyList[0]->GetRigidBody()->getCollidable()->getShape()->getType()));
				dList.Add(aText);
			}
			else
			{
				TWatchText aText;
				aText.color.a = 255;
				aText.color.r = 85;
				aText.color.g = 255;
				aText.color.b = 85;
				aText.string.Set("Collision = Inactive   Shape = %s", hkGetShapeTypeName(dRigidBodyList[0]->GetRigidBody()->getCollidable()->getShape()->getType()));
				dList.Add(aText);
			}
		}
	}

	return true;
}

// FUNCTION: SHH 0x10283b80 ?GetTypeInfo@ICollisionPrimitive@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8236ab58
// FUNCTION: SHH 0x10283bb0 ?IsTypeOf@ICollisionPrimitive@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH360 0x8236ab90
// FUNCTION: SHH 0x10283c40 ?GetParentTypeInfo@ICollisionPrimitive@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8236ac20
// FUNCTION: SHH 0x10283c70 ?GetTypeName@ICollisionPrimitive@@UAEPBDXZ // FUNCTION: SHH360 0x8236ab40
// FUNCTION: SHH 0x10283c90 ?IsEditorType@ICollisionPrimitive@@UBE_NXZ // FUNCTION: SHH360 0x8236ab50
// FUNCTION: SHH 0x10283ca0 ??_EICollisionPrimitive@@UAEPAXI@Z // FUNCTION: SHH360 0x8236b0e8



struct TWatchText;

// FUNCTION: SHH 0x10283d40 ??1TWatchText@@QAE@XZ
// FUNCTION: SHH 0x10284030 ?Expand@?$TArray@UTWatchText@@@@AAEXH@Z // FUNCTION: SHH360 0x8236c7f0
// FUNCTION: SHH 0x102842c0 ?Allocate@?$TArray@UTWatchText@@@@CAPAUTWatchText@@H@Z // FUNCTION: SHH360 0x8236a910
// FUNCTION: SHH 0x10284310 ??$UninitializedCopy@PAUTWatchText@@PAU1@@opt@@YAXPAUTWatchText@@00@Z // FUNCTION: SHH360 0x8236bd98
// FUNCTION: SHH 0x102843f0 ?Erase@?$TArray@UTWatchText@@@@QAEXPAUTWatchText@@0@Z // FUNCTION: SHH360 0x8236bdc8
// FUNCTION: SHH 0x102844e0 ??$MoveOpt@PAUTWatchText@@PAU1@@detail@opt@@YAXPAUTWatchText@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x8236b088

template void TArray<TWatchText>::Expand(int);
template TWatchText* TArray<TWatchText>::Allocate(int);
template void TArray<TWatchText>::Erase(TWatchText*, TWatchText*);

// FUNCTION: SHH 0x10283e00 ?Add@?$TArray@UTWatchText@@@@QAEHABUTWatchText@@@Z // FUNCTION: SHH360 0x8236c918
template int TArray<TWatchText>::Add(TWatchText const&);
// FUNCTION: SHH 0x102840d0 ?MoveToNewBuffer@?$TArray@UTWatchText@@@@AAEXXZ // FUNCTION: SHH360 0x8236c538
template void TArray<TWatchText>::MoveToNewBuffer();
// FUNCTION: SHH 0x10284150 ?SetAllocLength@?$TArray@UTWatchText@@@@QAEXH@Z // FUNCTION: SHH360 0x8236c5c8
template void TArray<TWatchText>::SetAllocLength(int);
// FUNCTION: SHH 0x102845d0 ?CreateInstance@?$TScriptDefTemplate@UICollisionPrimitive@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8236a4f8
// FUNCTION: SHH 0x10284750 ?GetTypeInfo@?$TScriptDefTemplate@UICollisionPrimitive@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x8236add0
// FUNCTION: SHH 0x10284780 ?CreateDefaultInstance@?$TScriptDefTemplate@UICollisionPrimitive@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x8236ae08
// FUNCTION: SHH 0x10284920 ??_G?$TScriptDefTemplate@UICollisionPrimitive@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8236a5d0
// FUNCTION: SHH 0x10283d60 ??0TInstHandleData@@QAE@XZ
// FUNCTION: SHH 0x10283dc0 ??_GTCollisionPrimitiveShapeHandler@@UAEPAXI@Z // FUNCTION: SHH360 0x8236c6c0

TCollisionPrimitiveShapeHandler::TCollisionPrimitiveShapeHandler(ICollisionPrimitive* pBound) // FUNCTION: SHH 0x10281b30 // FUNCTION: SHH360 0x8236c438
{
	m_pBound = pBound;
#ifndef _XBOX
	switch (m_pBound->GetBoundType())
	{
	case 1:
		{
			TInstRenderDataCylinder* pCylinder = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_pBound->GetHeight(), 0.0f), m_pBound->GetRadius(), 4, false);
			pCylinder->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pCylinder);

			TInstHandleDataPosition* pHandle = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
			pHandle->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle);

			TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_pBound->GetHeight(), 0.0f));
			pHandle2->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandle2);
		}
		break;

	case 0:
		{
			TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_pBound->GetRadius());
			pSphere->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pSphere);

			TInstHandleDataPosition* pHandle = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
			pHandle->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle);
		}
		break;

	case 2:
		{
			TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_pBound->GetDepth(), m_pBound->GetHeight(), m_pBound->GetWidth()), false, TVector(0.0f, 0.0f, 0.0f));
			pBox->originaAtBase = true;
			pBox->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pBox);

			TInstHandleDataPosition* pHandle = new TInstHandleDataPosition(TVector(m_pBound->GetDepth() * 0.5f, 0.0f, 0.0f));
			pHandle->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle);

			TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_pBound->GetHeight(), 0.0f));
			pHandle2->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandle2);

			TInstHandleDataPosition* pHandle3 = new TInstHandleDataPosition(TVector(0.0f, 0.0f, m_pBound->GetWidth() * 0.5f));
			pHandle3->m_nHandleAxis = 4;
			m_aInstHandleDataArray.Add(pHandle3);
		}
		break;
	}
#endif
}

bool TCollisionPrimitiveShapeHandler::OnHandleUpdate(TInstHandleData* pInstHandleData) // FUNCTION: SHH 0x10282950 // FUNCTION: SHH360 0x8236a490
{
#ifndef _XBOX
	switch (m_pBound->GetBoundType())
	{
	case 1:
		{
			TInstRenderDataCylinder* pCylinder = rtti_cast<TInstRenderDataCylinder>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pBound->SetRadius(MathRange(1.0f, pPos->m_vPosition.Length(), 1e19f));
					pCylinder->radius = m_pBound->GetRadius();
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pBound->SetHeight(MathRange(1.0f, pPos->m_vPosition.y, 1e38f));
					pCylinder->v2.y = m_pBound->GetHeight();
				}
				break;
			}
		}
		break;

	case 0:
		{
			TInstRenderDataSphere* pSphere = rtti_cast<TInstRenderDataSphere>(m_aInstRenderDataArray[0]);
			TInstHandleDataPosition* pPosition = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetRadius(MathRange(1.0f, pPosition->m_vPosition.Length(), 1e19f));
			pSphere->radius = m_pBound->GetRadius();
		}
		break;

	case 2:
		{
			TInstRenderDataBox* pBox = rtti_cast<TInstRenderDataBox>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pBound->SetDepth(MathRange(1.0f, pPos->m_vPosition.x * 2.0f, 1e38f));
					pBox->vSize.x = m_pBound->GetDepth();
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pBound->SetHeight(MathRange(1.0f, pPos->m_vPosition.y, 1e38f));
					pBox->vSize.y = m_pBound->GetHeight();
				}
				break;
			case 4:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_pBound->SetWidth(MathRange(1.0f, pPos->m_vPosition.z * 2.0f, 1e38f));
					pBox->vSize.z = m_pBound->GetWidth();
				}
				break;
			}
		}
		break;
	}
#endif
	return true;
}

// FUNCTION: SHH360 0x8236a260 ??0TWatchText@@QAA@XZ
// FUNCTION: SHH360 0x8236a290 ??0TWatchText@@QAA@ABUTString@@ABUTColor@@@Z
// FUNCTION: SHH360 0x8236a378 ?Find@TSurfaceEdgePropertyManager@@QBAPBUTBaseProperty@@ABUTIDString@@@Z
// FUNCTION: SHH360 0x8236a388 ?getCollidable@hkpWorldObject@@QBAPBVhkpCollidable@@XZ
// FUNCTION: SHH360 0x8236a390 ??1?$TScriptDefTemplate@UICollisionPrimitive@@@@UAA@XZ
// FUNCTION: SHH360 0x8236a498 ??B?$hkEnum@W4hkpShapeType@@I@@QBA?AW4hkpShapeType@@XZ
// FUNCTION: SHH360 0x8236a4a0 ??0?$TScriptDefTemplate@UICollisionPrimitive@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x8236a4e8 ?GetRTTIName@ICollisionPrimitive@@SAPBDXZ
// FUNCTION: SHH360 0x8236a620 ??0?$TArray@PAUTInstRenderData@@@@QAA@XZ
// FUNCTION: SHH360 0x8236a678 ?OnHeapSwitch@?$TArray@PAUTInstRenderData@@@@UAAXXZ
// FUNCTION: SHH360 0x8236a698 ?Length@?$TArray@PAUTInstRenderData@@@@QBAHXZ
// FUNCTION: SHH360 0x8236a6a0 ??0?$TArray@PAUTInstHandleData@@@@QAA@XZ
// FUNCTION: SHH360 0x8236a6f8 ?OnHeapSwitch@?$TArray@PAUTInstHandleData@@@@UAAXXZ
// FUNCTION: SHH360 0x8236a718 ?Length@?$TArray@PAUTInstHandleData@@@@QBAHXZ
// FUNCTION: SHH360 0x8236a720 ??0TWatchText@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x8236a768 ?IsPtrType@?$type_utils@PAUTInstRenderData@@@@SA_NXZ
// FUNCTION: SHH360 0x8236a770 ?IsInGlobalHeap@?$type_utils@PAUTInstRenderData@@@@SA_NPBUTInstRenderData@@@Z
// FUNCTION: SHH360 0x8236a778 ?IsPtrType@?$type_utils@UTWatchText@@@@SA_NXZ
// FUNCTION: SHH360 0x8236a780 ?IsInGlobalHeap@?$type_utils@UTWatchText@@@@SA_NABUTWatchText@@@Z
// FUNCTION: SHH360 0x8236a788 ?Begin@?$TArray@PAUTInstRenderData@@@@QAAPAPAUTInstRenderData@@XZ
// FUNCTION: SHH360 0x8236a790 ?End@?$TArray@PAUTInstRenderData@@@@QAAPAPAUTInstRenderData@@XZ
// FUNCTION: SHH360 0x8236a7a8 ?At@?$TArray@PAUTInstRenderData@@@@QAAAAPAUTInstRenderData@@H@Z
// FUNCTION: SHH360 0x8236a830 ?Begin@?$TArray@PAUTInstHandleData@@@@QAAPAPAUTInstHandleData@@XZ
// FUNCTION: SHH360 0x8236a838 ?End@?$TArray@PAUTInstHandleData@@@@QAAPAPAUTInstHandleData@@XZ
// FUNCTION: SHH360 0x8236a850 ?At@?$TArray@PAUTInstHandleData@@@@QAAAAPAUTInstHandleData@@H@Z
// FUNCTION: SHH360 0x8236a8d8 ?Allocate@?$TArray@PAUTInstRenderData@@@@CAPAPAUTInstRenderData@@H@Z
// FUNCTION: SHH360 0x8236a900 ??$DestroyOpt@PAPAUTInstRenderData@@@detail@opt@@YAXPAPAUTInstRenderData@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8236a908 ??$DestroyOpt@PAPAUTInstHandleData@@@detail@opt@@YAXPAPAUTInstHandleData@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8236a938 ??$UninitializedCopyOpt@PAPAUTInstRenderData@@PAPAU1@@detail@opt@@YAXPAPAUTInstRenderData@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8236a960 ??4TWatchText@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x8236a9c8 ??$MoveOpt@PAUTInstRenderData@@@detail@opt@@YAXPAPAUTInstRenderData@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x8236a9e8 ??$placement_new@UTWatchText@@U1@@@YAPAUTWatchText@@PAXABU0@@Z
// FUNCTION: SHH360 0x8236aa40 ?GetRTTI@ICollisionPrimitive@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236aa78 ?getType@hkpShape@@QBA?AW4hkpShapeType@@XZ
// FUNCTION: SHH360 0x8236ac58 ??1ICollisionPrimitive@@UAA@XZ
// FUNCTION: SHH360 0x8236af00 ??A?$TArray@PAUTInstRenderData@@@@QAAAAPAUTInstRenderData@@H@Z
#ifdef _XBOX
template TInstRenderData*& TArray<TInstRenderData*>::operator[](int);
#endif
// FUNCTION: SHH360 0x8236af10 ?IsEmpty@?$TArray@PAUTRigidBody@physics@@@@QBA_NXZ
// FUNCTION: SHH360 0x8236af30 ??$Destroy@PAPAUTInstRenderData@@@opt@@YAXPAPAUTInstRenderData@@0@Z
// FUNCTION: SHH360 0x8236af38 ??$Destroy@PAPAUTInstHandleData@@@opt@@YAXPAPAUTInstHandleData@@0@Z
// FUNCTION: SHH360 0x8236af40 ??$UninitializedCopy@PAPAUTInstRenderData@@PAPAU1@@opt@@YAXPAPAUTInstRenderData@@00@Z
// FUNCTION: SHH360 0x8236af68 ?Erase@?$TArray@PAUTInstRenderData@@@@QAAXPAPAUTInstRenderData@@0@Z
// FUNCTION: SHH360 0x8236b010 ??$Move@PAPAUTInstRenderData@@PAPAU1@@opt@@YAXPAPAUTInstRenderData@@00@Z
// FUNCTION: SHH360 0x8236b030 ??$UninitializedCopyOpt@PAUTWatchText@@PAU1@@detail@opt@@YAXPAUTWatchText@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8236b990 ??1?$TArray@PAUTInstRenderData@@@@UAA@XZ
// FUNCTION: SHH360 0x8236ba08 ?OnHeapReset@?$TArray@PAUTInstRenderData@@@@UAAXXZ
// FUNCTION: SHH360 0x8236ba70 ??1?$TArray@PAUTInstHandleData@@@@UAA@XZ
// FUNCTION: SHH360 0x8236bae8 ?OnHeapReset@?$TArray@PAUTInstHandleData@@@@UAAXXZ
// FUNCTION: SHH360 0x8236bb50 ??_G?$TArray@PAUTInstRenderData@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x8236bba0 ??_E?$TArray@PAUTInstHandleData@@@@UAAPAXI@Z
// FUNCTION: SHH360 0x8236bbf0 ?MoveToNewBuffer@?$TArray@PAUTInstRenderData@@@@AAAXXZ
// FUNCTION: SHH360 0x8236bc80 ?SetAllocLength@?$TArray@PAUTInstRenderData@@@@QAAXH@Z
// FUNCTION: SHH360 0x8236bec8 ??$Move@PAUTWatchText@@PAU1@@opt@@YAXPAUTWatchText@@00@Z
// FUNCTION: SHH360 0x8236bf90 ?GetRTTIName@TInstRenderData@@SAPBDXZ
// FUNCTION: SHH360 0x8236bfa0 ?GetRTTIName@TInstRenderDataHandler@@SAPBDXZ
// FUNCTION: SHH360 0x8236bfb0 ?GetTypeName@TInstRenderDataHandler@@UAAPBDXZ
// FUNCTION: SHH360 0x8236bfc0 ?OnHandleUpdate@TInstRenderDataHandler@@UAA_NPAUTInstHandleData@@@Z
// FUNCTION: SHH360 0x8236bfc8 ?GetRTTI@TInstRenderData@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236c000 ?IsTypeOf@TInstRenderData@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x8236c098 ?GetRTTI@TInstRenderDataHandler@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236c0d0 ?GetTypeInfo@TInstRenderDataHandler@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236c108 ?IsTypeOf@TInstRenderDataHandler@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x8236c198 ?GetParentTypeInfo@TInstRenderDataHandler@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x8236c1d0 ??1TInstRenderDataHandler@@UAA@XZ
// FUNCTION: SHH360 0x8236c3e8 ??_ETInstRenderDataHandler@@UAAPAXI@Z
// FUNCTION: SHH360 0x8236c488 ??1TCollisionPrimitiveShapeHandler@@UAA@XZ
// FUNCTION: SHH360 0x8236c490 ?Expand@?$TArray@PAUTInstRenderData@@@@AAAXH@Z
// FUNCTION: SHH360 0x8236c710 ?Add@?$TArray@PAUTInstRenderData@@@@QAAHABQAUTInstRenderData@@@Z

// FUNCTION: SHH360 0x8318d778 static ??__E__s_ICollisionPrimitiveScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de000 static ??__F__s_ICollisionPrimitiveScriptDef@@YAXXZ

#ifdef _XBOX
// FUNCTION: SHH360 0x8236af08 ??A?$TArray@PAUTInstHandleData@@@@QAAAAPAUTInstHandleData@@H@Z
template TInstHandleData*& TArray<TInstHandleData*>::operator[](int);
#endif
