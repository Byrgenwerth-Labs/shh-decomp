#include "RigidBodyDynamics.h"
#include "InstanceManager.h"
#include "GO.h"
#include "TInstRenderData.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokPhantom.h"
INSTANCE_IMPLEMENT(IPhysicsEnabler, IEntity) // FUNCTION: SHH 0x10309b10 // FUNCTION: SHH 0x10309b20 // FUNCTION: SHH 0x10309b30 // FUNCTION: SHH 0x10309b40 // FUNCTION: SHH 0x10309b50 // FUNCTION: SHH360 0x823d2280 // FUNCTION: SHH360 0x823d2290 // FUNCTION: SHH360 0x823d22a0 // FUNCTION: SHH360 0x823d22a8 // FUNCTION: SHH360 0x823d22b8
IPhysicsEnabler::IPhysicsEnabler() : m_initiallyEnabled(true) // FUNCTION: SHH 0x10309b90 // FUNCTION: SHH360 0x823d4180
{
}

void IPhysicsEnabler::Prop_Serialize() // FUNCTION: SHH 0x10309c00 // FUNCTION: SHH360 0x823d5098
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Initially Enabled?", m_initiallyEnabled, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Entities", m_objects, 128, 0)->nSlayEdPropType = 2;
}
void IPhysicsEnabler::InitInLevel() // FUNCTION: SHH 0x10309c70 // FUNCTION: SHH360 0x823d3d98
{
	Parent::InitInLevel();
	if (!m_initiallyEnabled)
	{
		for (int i = 0; i < m_objects.Length(); i++)
		{
			if (m_objects.At(i) && m_objects.At(i)->GetPhysics())
				m_objects.At(i)->GetPhysics()->EnableAllCollision(false);
		}
	}
}
void IPhysicsEnabler::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderData) // FUNCTION: SHH 0x10309d70 // FUNCTION: SHH360 0x823d4778
{
	renderData.Add(new TInstRenderDataSprite("TriggerActivate", 32.0f));
	for (int i = 0; i < m_objects.Length(); i++)
		renderData.Add(new TInstRenderDataLink(this, m_objects.At(i), TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
}
void IPhysicsEnabler::Trigger() // FUNCTION: SHH 0x10309fd0 // FUNCTION: SHH360 0x823d3ea8
{
	for (int i = 0; i < m_objects.Length(); i++)
		m_objects.At(i)->GetPhysics()->EnableAllCollision(true);
}
void IPhysicsEnabler::UnTrigger() // FUNCTION: SHH 0x1030a050 // FUNCTION: SHH360 0x823d3f68
{
	for (int i = 0; i < m_objects.Length(); i++)
		m_objects.At(i)->GetPhysics()->EnableAllCollision(false);
}

INSTANCE_IMPLEMENT(IRigidBodyRadialImpulse, IEntity) // FUNCTION: SHH 0x1030a0d0 // FUNCTION: SHH 0x1030a0e0 // FUNCTION: SHH 0x1030a0f0 // FUNCTION: SHH 0x1030a100 // FUNCTION: SHH 0x1030a110 // FUNCTION: SHH360 0x823d22f0 // FUNCTION: SHH360 0x823d2300 // FUNCTION: SHH360 0x823d2310 // FUNCTION: SHH360 0x823d2318 // FUNCTION: SHH360 0x823d2328
IRigidBodyRadialImpulse::IRigidBodyRadialImpulse() : m_strength(4000.0f), m_radius(256.0f), m_attenuate(true), m_impulseAtImpact(true), m_triggered(false) // FUNCTION: SHH 0x1030a150 // FUNCTION: SHH360 0x823d2358
{
	managerFlags |= MANAGERFLAG_UNK8;

	m_CollisionFlags = 0x6001c;
}

void IRigidBodyRadialImpulse::Prop_Serialize() // FUNCTION: SHH 0x1030a1d0 // FUNCTION: SHH360 0x823d2408
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Strength", m_strength, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Radius", m_radius, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Attenuate?", m_attenuate, 0);
	GetClassScriptDef()->Prop_AddBool("Apply Impulse At Impact Point?", m_impulseAtImpact, 0);

	GetClassScriptDef()->Prop_AddFlg_Begin_("Collision Flags", m_CollisionFlags, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddFlgBit("Scene", m_CollisionFlags, 0, 0x4);
	GetClassScriptDef()->Prop_AddFlgBit("Keyframed", m_CollisionFlags, 0, 0x8);
	GetClassScriptDef()->Prop_AddFlgBit("Dynamic", m_CollisionFlags, 0, 0x10);
	GetClassScriptDef()->Prop_AddFlgBit("Player", m_CollisionFlags, 0, 0x20);
	GetClassScriptDef()->Prop_AddFlgBit("AI", m_CollisionFlags, 0, 0x40);
	GetClassScriptDef()->Prop_AddFlgBit("Projectile Blocker", m_CollisionFlags, 0, 0x400);
	GetClassScriptDef()->Prop_AddFlgBit("Camera Blocker", m_CollisionFlags, 0, 0x800);
	GetClassScriptDef()->Prop_AddFlgBit("Ragdoll", m_CollisionFlags, 0, 0x4000);
	GetClassScriptDef()->Prop_AddFlgBit("Debris", m_CollisionFlags, 0, 0x8000);
	GetClassScriptDef()->Prop_AddFlgBit("Character Blocker", m_CollisionFlags, 0, 0x20000);

	GetClassScriptDef()->Prop_AddFlg_End();
}

void IRigidBodyRadialImpulse::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList) // FUNCTION: SHH 0x1030a4a0 // FUNCTION: SHH360 0x823d49a8
{
	renderList.Add(new TInstRenderDataSprite("p_radialimpulse", 32.0f));
	renderList.Add(new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_radius, TRGB(1.0f, 0.0f, 0.0f)));
}

void IRigidBodyRadialImpulse::Trigger() // FUNCTION: SHH 0x1030a710 // FUNCTION: SHH360 0x823d39f8
{
	physics::InitPhysics(this);
	physics::TPhantomProps props;
	props.m_myClass = PHYSICS_CLASS_PROJECTILE;
	m_sphere = physics::collision::CreatePhantom(this, props, physics::CreateShape(physics::TSphereProps(m_radius)));
	m_sphere->Enable();
	m_triggered = true;
}

void IRigidBodyRadialImpulse::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x1030a830 // STUB: SHH360 0x823d4af0
{




	TCollision testOutput;
	TVector p1 = Mtx_GetPosition();
	TVector p2 = params.m_pObject->Mtx_GetPosition();
	TArray<IObject*> ignoreList;


	ignoreList.Add(params.m_pObject);



	if (TGO::TestCollision_LineTrace(testOutput, p1, p2, 0.0f, m_CollisionFlags, 0, &ignoreList))

		return;
	TVector impulseVec = Normal(p2 - p1) * m_strength;
	physics::sim::ApplyPointImpulse(params.m_pObject, impulseVec, p2);
}

void IRigidBodyRadialImpulse::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1030aad0 // FUNCTION: SHH360 0x823d26e8
{
	if (m_triggered)
	{

		physics::collision::DeletePhysicsEntity(m_sphere);
		m_triggered = false;
	}
}

INSTANCE_IMPLEMENT(IRigidBodyLineImpulse, IEntity) // FUNCTION: SHH 0x1030ab10 // FUNCTION: SHH 0x1030ab20 // FUNCTION: SHH 0x1030ab30 // FUNCTION: SHH 0x1030ab40 // FUNCTION: SHH 0x1030ab50 // FUNCTION: SHH360 0x823d2738 // FUNCTION: SHH360 0x823d2748 // FUNCTION: SHH360 0x823d2758 // FUNCTION: SHH360 0x823d2760 // FUNCTION: SHH360 0x823d2770
IRigidBodyLineImpulse::IRigidBodyLineImpulse() : m_strength(4000.0f), m_range(256.0f), m_impulseAtImpact(true), m_stopAtFirstHit(false), m_CollisionFlags(0x28c018) // FUNCTION: SHH 0x1030ab90 // FUNCTION: SHH360 0x823d27a0
{

}

void IRigidBodyLineImpulse::Prop_Serialize() // FUNCTION: SHH 0x1030ac00 // FUNCTION: SHH360 0x823d2840
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Strength", m_strength, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Range", m_range, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Apply Impulse At Impact Point?", m_impulseAtImpact, 0);

	GetClassScriptDef()->Prop_AddFlg_Begin_("Collision Flags", m_CollisionFlags, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddFlgBit("Scene", m_CollisionFlags, 0, 0x4);
	GetClassScriptDef()->Prop_AddFlgBit("Keyframed", m_CollisionFlags, 0, 0x8);
	GetClassScriptDef()->Prop_AddFlgBit("Dynamic", m_CollisionFlags, 0, 0x10);
	GetClassScriptDef()->Prop_AddFlgBit("Player", m_CollisionFlags, 0, 0x20);
	GetClassScriptDef()->Prop_AddFlgBit("AI", m_CollisionFlags, 0, 0x40);
	GetClassScriptDef()->Prop_AddFlgBit("Projectile Blocker", m_CollisionFlags, 0, 0x400);
	GetClassScriptDef()->Prop_AddFlgBit("Camera Blocker", m_CollisionFlags, 0, 0x800);
	GetClassScriptDef()->Prop_AddFlgBit("Ragdoll", m_CollisionFlags, 0, 0x4000);
	GetClassScriptDef()->Prop_AddFlgBit("Debris", m_CollisionFlags, 0, 0x8000);
	GetClassScriptDef()->Prop_AddFlgBit("Character Blocker", m_CollisionFlags, 0, 0x20000);

	GetClassScriptDef()->Prop_AddFlg_End();
}

void IRigidBodyLineImpulse::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList) // FUNCTION: SHH 0x1030aeb0 // FUNCTION: SHH360 0x823d4c80
{
	renderList.Add(new TInstRenderDataSprite("p_lineimpulse", 32.0f));
	renderList.Add(new TInstRenderDataLine(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, 0.0f, m_range)));
}

void IRigidBodyLineImpulse::Trigger() // FUNCTION: SHH 0x1030b100 // FUNCTION: SHH360 0x823d3b20
{




	if (true)
	{
		physics::tests::TWorldTraceOutput output;
		TVector from = Mtx_GetWorld().rl;
		TVector to = Mtx_GetWorld().rl + (Mtx_GetWorld().rz * m_range);
		physics::tests::LineTrace(output, from, to, m_CollisionFlags);
		if (output.m_hitObject)
			physics::sim::ApplyPointImpulse(output.m_hitObject, Mtx_GetWorld().rz * m_strength, m_impulseAtImpact ? output.m_details.contactPoint : output.m_hitObject->Mtx_GetWorld().rl);
	}
}

INSTANCE_IMPLEMENT(IRigidBodyObjectImpulse, IEntity) // FUNCTION: SHH 0x1030b280 // FUNCTION: SHH 0x1030b290 // FUNCTION: SHH 0x1030b2a0 // FUNCTION: SHH 0x1030b2b0 // FUNCTION: SHH 0x1030b2c0 // FUNCTION: SHH360 0x823d2b08 // FUNCTION: SHH360 0x823d2b18 // FUNCTION: SHH360 0x823d2b28 // FUNCTION: SHH360 0x823d2b30 // FUNCTION: SHH360 0x823d2b40

IRigidBodyObjectImpulse::IRigidBodyObjectImpulse() : m_strength(0.0f) // FUNCTION: SHH 0x1030b300 // FUNCTION: SHH360 0x823d4350
{
	m_dpObjects.Clear();
}

void IRigidBodyObjectImpulse::Prop_Serialize() // FUNCTION: SHH 0x1030b390 // FUNCTION: SHH360 0x823d5120
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtrList("Hit Object", m_dpObjects, 256, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Strength", m_strength, 0, -1.0e38f, 1.0e38f);
}

void IRigidBodyObjectImpulse::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList) // FUNCTION: SHH 0x1030b410 // FUNCTION: SHH360 0x823d4e60
{
	renderList.Add(new TInstRenderDataSprite("p_lineimpulse", 32.0f));
	for (int i = 0, iEnd = m_dpObjects.Length(); i < iEnd; i++)
	{
		renderList.Add(new TInstRenderDataLink(this, m_dpObjects.At(i), g_colorRed, true, 1.0f, false));
	}
	Parent::SlayEd_QueryDrawInfo(renderList);
}

void IRigidBodyObjectImpulse::Trigger() // FUNCTION: SHH 0x1030b680 // FUNCTION: SHH360 0x823d4028
{
	Parent::Trigger();
	const TMatrix4& mtx = Mtx_GetWorld();
	for (int i = 0, iEnd = m_dpObjects.Length(); i < iEnd; i++)
	{
		IObject* pObj = m_dpObjects.At(i);
		TVector dir = pObj->Mtx_GetWorld().rl - mtx.rl;
		dir.Normalize();
		physics::sim::ApplyLinearImpulse(pObj, dir * m_strength);
	}
}


// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x1030bf90 ??_GIPhysicsEnabler@@UAEPAXI@Z // FUNCTION: SHH360 0x823d4718
// FUNCTION: SHH 0x1030c140 ??_GIRigidBodyRadialImpulse@@UAEPAXI@Z // FUNCTION: SHH360 0x823d39a8
// FUNCTION: SHH 0x1030c2a0 ??_GIRigidBodyLineImpulse@@UAEPAXI@Z // FUNCTION: SHH360 0x823d3ad0
// FUNCTION: SHH 0x1030c3e0 ??_GTInstRenderDataLine@@UAEPAXI@Z // FUNCTION: SHH360 0x823d2218
// FUNCTION: SHH 0x1030c550 ??_EIRigidBodyObjectImpulse@@UAEPAXI@Z // FUNCTION: SHH360 0x823d4e00
// FUNCTION: SHH 0x1030c5e0 ?CreateInstance@?$TScriptDefTemplate@UIPhysicsEnabler@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d2bc8
// FUNCTION: SHH 0x1030c760 ?GetTypeInfo@?$TScriptDefTemplate@UIPhysicsEnabler@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823d3cb8
// FUNCTION: SHH 0x1030c790 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPhysicsEnabler@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d4528
// FUNCTION: SHH 0x1030c930 ??_G?$TScriptDefTemplate@UIPhysicsEnabler@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d3200
// FUNCTION: SHH 0x1030c980 ?CreateInstance@?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d2ce8
// FUNCTION: SHH 0x1030cb00 ?GetTypeInfo@?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823d3cf0
// FUNCTION: SHH 0x1030cb30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d2dc0
// FUNCTION: SHH 0x1030ccd0 ??_G?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d3250
// FUNCTION: SHH 0x1030cd20 ?CreateInstance@?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d2f00
// FUNCTION: SHH 0x1030cea0 ?GetTypeInfo@?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823d3d28
// FUNCTION: SHH 0x1030ced0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d2fd8
// FUNCTION: SHH 0x1030d070 ??_E?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d32a0
// FUNCTION: SHH 0x1030d0c0 ?CreateInstance@?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d3128
// FUNCTION: SHH 0x1030d240 ?GetTypeInfo@?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x823d3d60
// FUNCTION: SHH 0x1030d270 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x823d4620
// FUNCTION: SHH 0x1030d410 ??_E?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@UAEPAXI@Z // FUNCTION: SHH360 0x823d32f0

// FUNCTION: SHH360 0x823d2180 ??0TInstRenderDataLine@@QAA@ABUTVector@@0@Z
// FUNCTION: SHH360 0x823d21e8 ?GetRTTIName@TInstRenderDataLine@@SAPBDXZ
// FUNCTION: SHH360 0x823d2208 ??1TInstRenderDataLine@@UAA@XZ
// FUNCTION: SHH360 0x823d2278 ??1?$TScriptDefTemplate@UIPhysicsEnabler@@@@UAA@XZ
// FUNCTION: SHH360 0x823d22e8 ??1?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@UAA@XZ
// FUNCTION: SHH360 0x823d23d8 ?GetRTTIName@IRigidBodyRadialImpulse@@SAPBDXZ
// FUNCTION: SHH360 0x823d2400 ??1IRigidBodyRadialImpulse@@UAA@XZ
// FUNCTION: SHH360 0x823d2730 ??1?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@UAA@XZ
// FUNCTION: SHH360 0x823d2810 ?GetRTTIName@IRigidBodyLineImpulse@@SAPBDXZ
// FUNCTION: SHH360 0x823d2838 ??1IRigidBodyLineImpulse@@UAA@XZ
// FUNCTION: SHH360 0x823d2b00 ??1?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@UAA@XZ
// FUNCTION: SHH360 0x823d2b70 ??0?$TScriptDefTemplate@UIPhysicsEnabler@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x823d2bb8 ?GetRTTIName@IPhysicsEnabler@@SAPBDXZ
// FUNCTION: SHH360 0x823d2ca0 ??0?$TScriptDefTemplate@UIRigidBodyRadialImpulse@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x823d2eb8 ??0?$TScriptDefTemplate@UIRigidBodyLineImpulse@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x823d30d0 ??0?$TScriptDefTemplate@UIRigidBodyObjectImpulse@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x823d3118 ?GetRTTIName@IRigidBodyObjectImpulse@@SAPBDXZ
// FUNCTION: SHH360 0x823d3340 ??0TInstRenderDataSphere@@QAA@ABUTVector@@MABUTRGB@@@Z
// FUNCTION: SHH360 0x823d33c8 ?GetRTTIName@TInstRenderDataSphere@@SAPBDXZ
// FUNCTION: SHH360 0x823d33d8 ?GetTypeName@TInstRenderDataSphere@@UAAPBDXZ
// FUNCTION: SHH360 0x823d33e8 ??1TInstRenderDataSphere@@UAA@XZ
// FUNCTION: SHH360 0x823d33f8 ??_ETInstRenderDataSphere@@UAAPAXI@Z
// FUNCTION: SHH360 0x823d3458 ?GetRTTI@TInstRenderDataSphere@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d3490 ?GetTypeInfo@TInstRenderDataSphere@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d34c8 ?IsTypeOf@TInstRenderDataSphere@@UBA_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH360 0x823d3558 ?GetParentTypeInfo@TInstRenderDataSphere@@UBA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d3590 ?GetRTTI@TInstRenderDataLine@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d36c8 ?GetRTTI@IPhysicsEnabler@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d3700 ?GetRTTI@IRigidBodyRadialImpulse@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d3838 ?GetRTTI@IRigidBodyLineImpulse@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d3970 ?GetRTTI@IRigidBodyObjectImpulse@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x823d4318 ??1IPhysicsEnabler@@UAA@XZ
// FUNCTION: SHH360 0x823d44f0 ??1IRigidBodyObjectImpulse@@UAA@XZ

// FUNCTION: SHH360 0x8318e038 static ??__E__s_IPhysicsEnablerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318e0a8 static ??__E__s_IRigidBodyRadialImpulseScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318e118 static ??__E__s_IRigidBodyLineImpulseScriptDef@@YAXXZ
// FUNCTION: SHH360 0x8318e188 static ??__E__s_IRigidBodyObjectImpulseScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de140 static ??__F__s_IPhysicsEnablerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de150 static ??__F__s_IRigidBodyRadialImpulseScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de160 static ??__F__s_IRigidBodyLineImpulseScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de170 static ??__F__s_IRigidBodyObjectImpulseScriptDef@@YAXXZ
